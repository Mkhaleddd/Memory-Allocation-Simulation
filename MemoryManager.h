#ifndef MEMORYMANAGER_H
#define MEMORYMANAGER_H

#include <QString>
#include <QVector>
#include <QList>

struct Segment {
    QString name;
    int size;
};

struct Process {
    QString name;
    QVector<Segment> segments;
};

struct Block {
    int startAddress;
    int size;
    bool isFree;
    QString processName;
    QString segmentName;
};

class MemoryManager {
public:
    MemoryManager();
    
    void setTotalSize(int size);
    int getTotalSize() const;

    void clear();
    void addHole(int startAddress, int size);
    void setupInitialMemory();

    bool allocateProcess(const Process& p, bool isBestFit, QString& errorMessage);
    bool isSetup() const;
    bool deallocateProcess(const QString& processName, QString& errorMessage);

    QList<Block> getMemoryLayout() const;
    QList<Block> getSegmentTable(const QString& processName) const;

private:
    int m_totalSize;
    bool m_isSetup;
    QList<Block> m_blocks; 

    void mergeAdjacentHoles();
};

#endif // MEMORYMANAGER_H
