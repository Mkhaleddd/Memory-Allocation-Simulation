#include "MemoryManager.h"
#include <algorithm>

MemoryManager::MemoryManager() : m_totalSize(0), m_isSetup(false) {}

void MemoryManager::setTotalSize(int size) { m_totalSize = size; }

int MemoryManager::getTotalSize() const { return m_totalSize; }

void MemoryManager::clear() {
  m_blocks.clear();
  m_isSetup = false;
}

void MemoryManager::addHole(int startAddress, int size) {
  Block hole;
  hole.startAddress = startAddress;
  hole.size = size;
  hole.isFree = true;
  m_blocks.append(hole);
}

void MemoryManager::setupInitialMemory() {
  // Sort holes by start address
  std::sort(m_blocks.begin(), m_blocks.end(),
            [](const Block &a, const Block &b) {
              return a.startAddress < b.startAddress;
            });

  // Validate and clamp holes that exceed total memory
  for (int i = m_blocks.size() - 1; i >= 0; --i) {
    if (m_blocks[i].startAddress >= m_totalSize) {
      m_blocks.removeAt(i);
    } else if (m_blocks[i].startAddress + m_blocks[i].size > m_totalSize) {
      m_blocks[i].size = m_totalSize - m_blocks[i].startAddress;
    }
  }

  QList<Block> finalBlocks;
  int currentAddr = 0;

  for (int i = 0; i < m_blocks.size(); i++) {
    Block hole = m_blocks[i];

    // Skip holes that overlap with already-processed region
    if (hole.startAddress < currentAddr) {
      // Partial overlap: trim the hole
      int overlap = currentAddr - hole.startAddress;
      hole.startAddress = currentAddr;
      hole.size -= overlap;
      if (hole.size <= 0)
        continue;
    }

    if (hole.startAddress > currentAddr) {
      // There is allocated space before this hole
      Block allocated;
      allocated.startAddress = currentAddr;
      allocated.size = hole.startAddress - currentAddr;
      allocated.isFree = false;
      allocated.processName = "Old Process";
      allocated.segmentName = "Unknown";
      finalBlocks.append(allocated);
    }
    finalBlocks.append(hole);
    currentAddr = hole.startAddress + hole.size;
  }

  if (currentAddr < m_totalSize) {
    Block allocated;
    allocated.startAddress = currentAddr;
    allocated.size = m_totalSize - currentAddr;
    allocated.isFree = false;
    allocated.processName = "Old Process";
    allocated.segmentName = "Unknown";
    finalBlocks.append(allocated);
  }

  m_blocks = finalBlocks;
  m_isSetup = true;
}

bool MemoryManager::allocateProcess(const Process &p, bool isBestFit,
                                    QString &errorMessage) {
  // Prevent duplicate process names
  for (const Block &b : m_blocks) {
    if (!b.isFree && b.processName == p.name) {
      errorMessage = "Process name already exists.";
      return false;
    }
  }

  QList<Block> tempBlocks = m_blocks;

  for (const Segment &seg : p.segments) {
    bool allocated = false;
    int targetIndex = -1;

    if (!isBestFit) {
      // First Fit
      for (int i = 0; i < tempBlocks.size(); ++i) {
        if (tempBlocks[i].isFree && tempBlocks[i].size >= seg.size) {
          targetIndex = i;
          break;
        }
      }
    } else {
      // Best Fit
      int minSizeDiff = -1;
      for (int i = 0; i < tempBlocks.size(); ++i) {
        if (tempBlocks[i].isFree && tempBlocks[i].size >= seg.size) {
          int diff = tempBlocks[i].size - seg.size;
          if (minSizeDiff == -1 || diff < minSizeDiff) {
            minSizeDiff = diff;
            targetIndex = i;
          }
        }
      }
    }

    if (targetIndex != -1) {
      Block freeBlock = tempBlocks[targetIndex];
      Block allocatedBlock;
      allocatedBlock.startAddress = freeBlock.startAddress;
      allocatedBlock.size = seg.size;
      allocatedBlock.isFree = false;
      allocatedBlock.processName = p.name;
      allocatedBlock.segmentName = seg.name;

      tempBlocks.removeAt(targetIndex);
      tempBlocks.insert(targetIndex, allocatedBlock);

      if (freeBlock.size > seg.size) {
        Block remainingHole;
        remainingHole.startAddress = freeBlock.startAddress + seg.size;
        remainingHole.size = freeBlock.size - seg.size;
        remainingHole.isFree = true;
        tempBlocks.insert(targetIndex + 1, remainingHole);
      }
      allocated = true;
    }

    if (!allocated) {
      errorMessage = QString("Process %1 does not fit! Segment '%2' of size %3 "
                             "cannot be allocated.")
                         .arg(p.name)
                         .arg(seg.name)
                         .arg(seg.size);
      return false;
    }
  }

  m_blocks = tempBlocks;
  return true;
}

bool MemoryManager::deallocateProcess(const QString &processName,
                                      QString &errorMessage) {
  bool found = false;
  for (int i = 0; i < m_blocks.size(); ++i) {
    if (!m_blocks[i].isFree && m_blocks[i].processName == processName) {
      m_blocks[i].isFree = true;
      m_blocks[i].processName = "";
      m_blocks[i].segmentName = "";
      found = true;
    }
  }
  if (found) {
    mergeAdjacentHoles();
    return true;
  }
  errorMessage = "Process not found.";
  return false;
}

void MemoryManager::mergeAdjacentHoles() {
  if (m_blocks.size() < 2)
    return;
  for (int i = 0; i < m_blocks.size() - 1; ++i) {
    if (m_blocks[i].isFree && m_blocks[i + 1].isFree) {
      m_blocks[i].size += m_blocks[i + 1].size;
      m_blocks.removeAt(i + 1);
      i--;
    }
  }
}

bool MemoryManager::isSetup() const { return m_isSetup; }

QList<Block> MemoryManager::getMemoryLayout() const { return m_blocks; }

QList<Block> MemoryManager::getSegmentTable(const QString &processName) const {
  QList<Block> segments;
  for (int i = 0; i < m_blocks.size(); i++) {
    if (!m_blocks[i].isFree && m_blocks[i].processName == processName) {
      segments.append(m_blocks[i]);
    }
  }
  return segments;
}
