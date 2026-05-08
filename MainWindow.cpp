#include "MainWindow.h"
#include <QDebug>
#include <QHeaderView>
#include <QMessageBox>
#include <QPainter>

MemoryDrawingWidget::MemoryDrawingWidget(QWidget *parent)
    : QWidget(parent), m_totalSize(0) {
  setMinimumHeight(150);
}

void MemoryDrawingWidget::setBlocks(const QList<Block> &blocks, int totalSize) {
  m_blocks = blocks;
  m_totalSize = totalSize;
  update();
}

void MemoryDrawingWidget::paintEvent(QPaintEvent *) {
  QPainter painter(this);
  if (m_totalSize <= 0)
    return;

  int w = width();
  int h = height();
  double scale = (double)w / m_totalSize;

  painter.setPen(Qt::black);

  for (int i = 0; i < m_blocks.size(); i++) {
    Block b = m_blocks[i];
    int x = b.startAddress * scale;
    int rectWidth = b.size * scale;

    QRect rect(x, 0, rectWidth, h - 20);

    if (b.isFree) {
      painter.setBrush(Qt::lightGray);
    } else if (b.processName == "Old Process") {
      painter.setBrush(Qt::darkGray);
    } else {
      // Pick a basic color based on process name to look simpler
      QColor colors[] = {Qt::cyan,  Qt::magenta, Qt::yellow,
                         Qt::green, Qt::red,     Qt::blue};
      int index = b.processName.length() % 6;
      painter.setBrush(colors[index]);
    }

    painter.drawRect(rect);

    QString text =
        b.isFree ? "Hole" : QString("%1\n%2").arg(b.processName, b.segmentName);
    painter.drawText(rect, Qt::AlignCenter, text);

    painter.drawText(x, h, QString::number(b.startAddress));
  }
  painter.drawText(w - 20, h, QString::number(m_totalSize));
}

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
  QHBoxLayout *mainLayout = new QHBoxLayout(this);
  mainLayout->setSpacing(20);

  // --- Left Sidebar (Controls) ---
  QScrollArea *scrollArea = new QScrollArea;
  scrollArea->setFixedWidth(420);
  scrollArea->setWidgetResizable(true);
  scrollArea->setFrameShape(QFrame::NoFrame);
  scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

  QWidget *sidebar = new QWidget;
  QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);
  sidebarLayout->setContentsMargins(10, 10, 10, 10);
  sidebarLayout->setSpacing(15);

  // 1. Setup Memory
  QGroupBox *gbSetup = new QGroupBox("1. Setup Memory");
  QVBoxLayout *lSetup = new QVBoxLayout;
  m_totalSizeInput = new QLineEdit;
  m_totalSizeInput->setPlaceholderText("Total Memory Size");
  m_setupMemoryBtn = new QPushButton("Set Size & Finish Setup");
  lSetup->addWidget(new QLabel("Total Size:"));
  lSetup->addWidget(m_totalSizeInput);
  lSetup->addWidget(m_setupMemoryBtn);
  gbSetup->setLayout(lSetup);

  // 2. Add Holes
  QGroupBox *gbHoles = new QGroupBox("2. Add Holes (Before Setup)");
  QVBoxLayout *lHoles = new QVBoxLayout;
  m_holeStartInput = new QLineEdit;
  m_holeStartInput->setPlaceholderText("Start Address");
  m_holeSizeInput = new QLineEdit;
  m_holeSizeInput->setPlaceholderText("Size");
  m_addHoleBtn = new QPushButton("Add Hole");
  lHoles->addWidget(new QLabel("Hole Start:"));
  lHoles->addWidget(m_holeStartInput);
  lHoles->addWidget(new QLabel("Hole Size:"));
  lHoles->addWidget(m_holeSizeInput);
  lHoles->addWidget(m_addHoleBtn);
  gbHoles->setLayout(lHoles);

  // 3. Process Builder
  QGroupBox *gbProcess = new QGroupBox("3. Allocate Process");
  QVBoxLayout *lProcess = new QVBoxLayout;
  m_processNameInput = new QLineEdit;
  m_processNameInput->setPlaceholderText("Process Name (e.g. P1)");
  m_numSegmentsInput = new QLineEdit;
  m_numSegmentsInput->setPlaceholderText("Number of Segments");
  m_setSegmentsBtn = new QPushButton("Set Segments");
  lProcess->addWidget(new QLabel("Process Name:"));
  lProcess->addWidget(m_processNameInput);
  lProcess->addWidget(new QLabel("Num Segments:"));
  lProcess->addWidget(m_numSegmentsInput);
  lProcess->addWidget(m_setSegmentsBtn);

  m_inputSegmentsTable = new QTableWidget(0, 2);
  m_inputSegmentsTable->setHorizontalHeaderLabels({"Segment", "Size"});
  m_inputSegmentsTable->horizontalHeader()->setStretchLastSection(true);
  m_inputSegmentsTable->setFixedHeight(250);
  lProcess->addWidget(new QLabel("Segment Details:"));
  lProcess->addWidget(m_inputSegmentsTable);

  m_allocationMethodCombo = new QComboBox;
  m_allocationMethodCombo->addItems({"First Fit", "Best Fit"});
  m_allocateBtn = new QPushButton("Allocate Process");
  lProcess->addWidget(new QLabel("Method:"));
  lProcess->addWidget(m_allocationMethodCombo);
  lProcess->addWidget(m_allocateBtn);
  gbProcess->setLayout(lProcess);

  // 4. Deallocation
  QGroupBox *gbDealloc = new QGroupBox("4. Deallocate Process");
  QVBoxLayout *lDealloc = new QVBoxLayout;
  m_deallocateProcessInput = new QLineEdit;
  m_deallocateProcessInput->setPlaceholderText("Process Name");
  m_deallocateBtn = new QPushButton("Deallocate");
  lDealloc->addWidget(m_deallocateProcessInput);
  lDealloc->addWidget(m_deallocateBtn);
  gbDealloc->setLayout(lDealloc);

  sidebarLayout->addWidget(gbSetup);
  sidebarLayout->addWidget(gbHoles);
  sidebarLayout->addWidget(gbProcess);
  sidebarLayout->addWidget(gbDealloc);
  sidebarLayout->addStretch();

  scrollArea->setWidget(sidebar);

  // --- Right Content Area (Visualization) ---
  QWidget *content = new QWidget;
  QVBoxLayout *contentLayout = new QVBoxLayout(content);

  contentLayout->addWidget(new QLabel("<h3>Memory Layout</h3>"));
  m_memoryDrawingArea = new MemoryDrawingWidget;
  m_memoryDrawingArea->setMinimumHeight(200);
  contentLayout->addWidget(m_memoryDrawingArea);

  contentLayout->addWidget(new QLabel("<h3>Process Segment Table</h3>"));
  m_segmentTableWidget = new QTableWidget(0, 3);
  m_segmentTableWidget->setHorizontalHeaderLabels(
      {"Segment Name", "Start Address", "Size"});
  m_segmentTableWidget->horizontalHeader()->setStretchLastSection(true);
  contentLayout->addWidget(m_segmentTableWidget);

  mainLayout->addWidget(scrollArea);
  mainLayout->addWidget(content, 1); // Content area stretches

  // Connections
  connect(m_setupMemoryBtn, &QPushButton::clicked, this,
          &MainWindow::onSetupMemoryClicked);
  connect(m_addHoleBtn, &QPushButton::clicked, this,
          &MainWindow::onAddHoleClicked);
  connect(m_setSegmentsBtn, &QPushButton::clicked, this,
          &MainWindow::onSetSegmentsClicked);
  connect(m_allocateBtn, &QPushButton::clicked, this,
          &MainWindow::onAllocateClicked);
  connect(m_deallocateBtn, &QPushButton::clicked, this,
          &MainWindow::onDeallocateClicked);

  // Styling
  this->setStyleSheet(
      "QWidget { background-color: #f8f9fa; color: #212529; font-family: 'Segoe "
      "UI', Arial; font-size: 13px; }"
      "QGroupBox { font-weight: bold; border: 2px solid #dee2e6; border-radius: "
      "10px; margin-top: 10px; padding: 15px; background-color: white; }"
      "QGroupBox::title { subcontrol-origin: margin; left: 15px; padding: 0 "
      "8px; color: #0078d7; font-size: 14px; }"
      "QPushButton { background-color: #0078d7; color: white; border-radius: "
      "6px; padding: 10px; font-weight: bold; border: none; }"
      "QPushButton:hover { background-color: #005a9e; }"
      "QPushButton:pressed { background-color: #004578; }"
      "QPushButton:disabled { background-color: #e9ecef; color: #adb5bd; }"
      "QLineEdit { border: 1px solid #ced4da; border-radius: 6px; padding: 8px; "
      "background-color: #fff; }"
      "QLineEdit:focus { border: 2px solid #0078d7; }"
      "QTableWidget { gridline-color: #e9ecef; border: 1px solid #dee2e6; "
      "background-color: white; border-radius: 6px; }"
      "QHeaderView::section { background-color: #f8f9fa; padding: 8px; border: "
      "1px solid #dee2e6; font-weight: bold; }"
      "QLabel { color: #495057; }");

  resize(1300, 950);
}

void MainWindow::onSetupMemoryClicked() {
  bool ok;
  int size = m_totalSizeInput->text().toInt(&ok);
  if (!ok || size <= 0) {
    QMessageBox::warning(this, "Error", "Invalid total size.");
    return;
  }
  m_manager.setTotalSize(size);
  m_manager.setupInitialMemory();
  drawMemoryLayout();
  QMessageBox::information(
      this, "Success",
      "Memory setup complete. Unassigned spaces are marked as 'Old Process'.");
  m_setupMemoryBtn->setEnabled(false); // Can only setup once
  m_addHoleBtn->setEnabled(false);
}

void MainWindow::onAddHoleClicked() {
  bool ok1, ok2;
  int start = m_holeStartInput->text().toInt(&ok1);
  int size = m_holeSizeInput->text().toInt(&ok2);
  if (ok1 && ok2 && size > 0 && start >= 0) {
    m_manager.addHole(start, size);
    QMessageBox::information(
        this, "Success",
        QString("Hole added at %1 with size %2.").arg(start).arg(size));
    m_holeStartInput->clear();
    m_holeSizeInput->clear();
  } else {
    QMessageBox::warning(this, "Error", "Invalid hole inputs.");
  }
}

void MainWindow::onSetSegmentsClicked() {
  bool ok;
  int num = m_numSegmentsInput->text().toInt(&ok);
  if (ok && num > 0) {
    m_inputSegmentsTable->setRowCount(num);
    for (int i = 0; i < num; ++i) {
      if (!m_inputSegmentsTable->item(i, 0))
        m_inputSegmentsTable->setItem(
            i, 0, new QTableWidgetItem(QString("Seg%1").arg(i + 1)));
      if (!m_inputSegmentsTable->item(i, 1))
        m_inputSegmentsTable->setItem(i, 1, new QTableWidgetItem(""));
    }
  } else {
    QMessageBox::warning(this, "Error",
                         "Please enter a valid number of segments.");
  }
}

void MainWindow::onAllocateClicked() {
  if (!m_manager.isSetup()) {
    QMessageBox::warning(this, "Error", "Please set up memory first.");
    return;
  }

  QString pName = m_processNameInput->text();
  if (pName.isEmpty()) {
    QMessageBox::warning(this, "Error", "Process name cannot be empty.");
    return;
  }

  Process p;
  p.name = pName;
  int numRows = m_inputSegmentsTable->rowCount();
  if (numRows <= 0) {
    QMessageBox::warning(this, "Error",
                         "No segments to allocate. Set number of segments first.");
    return;
  }

  for (int i = 0; i < numRows; ++i) {
    QTableWidgetItem *nameItem = m_inputSegmentsTable->item(i, 0);
    QTableWidgetItem *sizeItem = m_inputSegmentsTable->item(i, 1);

    if (!nameItem || !sizeItem || nameItem->text().isEmpty() ||
        sizeItem->text().isEmpty()) {
      QMessageBox::warning(this, "Error",
                           QString("Segment at row %1 is incomplete.").arg(i + 1));
      return;
    }

    bool ok;
    int size = sizeItem->text().toInt(&ok);
    if (!ok || size <= 0) {
      QMessageBox::warning(this, "Error",
                           QString("Invalid size for segment at row %1.").arg(i + 1));
      return;
    }

    Segment seg;
    seg.name = nameItem->text();
    seg.size = size;
    p.segments.append(seg);
  }

  bool isBestFit = m_allocationMethodCombo->currentText() == "Best Fit";
  QString errorMsg;

  if (m_manager.allocateProcess(p, isBestFit, errorMsg)) {
    QMessageBox::information(this, "Success", "Process allocated successfully.");
    updateSegmentTable(p.name);
    // Clear inputs for next process
    m_processNameInput->clear();
    m_numSegmentsInput->clear();
    m_inputSegmentsTable->setRowCount(0);
  } else {
    QMessageBox::critical(this, "Allocation Failed", errorMsg);
  }

  drawMemoryLayout();
}

void MainWindow::onDeallocateClicked() {
  if (!m_manager.isSetup()) {
    QMessageBox::warning(this, "Error", "Please set up memory first.");
    return;
  }
  QString pName = m_deallocateProcessInput->text();
  if (pName.isEmpty())
    return;

  QString errorMsg;
  if (m_manager.deallocateProcess(pName, errorMsg)) {
    QMessageBox::information(this, "Success",
                             QString("Process %1 deallocated.").arg(pName));
    m_deallocateProcessInput->clear();
    drawMemoryLayout();
    m_segmentTableWidget->setRowCount(0); // clear table
  } else {
    QMessageBox::warning(this, "Error", errorMsg);
  }
}

void MainWindow::drawMemoryLayout() {
  m_memoryDrawingArea->setBlocks(m_manager.getMemoryLayout(),
                                 m_manager.getTotalSize());
}

void MainWindow::updateSegmentTable(const QString &processName) {
  QList<Block> segments = m_manager.getSegmentTable(processName);
  m_segmentTableWidget->setRowCount(segments.size());
  for (int i = 0; i < segments.size(); ++i) {
    m_segmentTableWidget->setItem(
        i, 0, new QTableWidgetItem(segments[i].segmentName));
    m_segmentTableWidget->setItem(
        i, 1, new QTableWidgetItem(QString::number(segments[i].startAddress)));
    m_segmentTableWidget->setItem(
        i, 2, new QTableWidgetItem(QString::number(segments[i].size)));
  }
}
