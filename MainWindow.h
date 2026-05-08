#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QComboBox>
#include <QLabel>
#include <QSpinBox>
#include <QGroupBox>
#include <QScrollArea>
#include "MemoryManager.h"

class MemoryDrawingWidget : public QWidget {
public:
    explicit MemoryDrawingWidget(QWidget* parent = nullptr);
    void setBlocks(const QList<Block>& blocks, int totalSize);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QList<Block> m_blocks;
    int m_totalSize;
};

class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onSetupMemoryClicked();
    void onAddHoleClicked();
    void onSetSegmentsClicked();
    void onAllocateClicked();
    void onDeallocateClicked();

private:
    void drawMemoryLayout();
    void updateSegmentTable(const QString& processName);

    MemoryManager m_manager;

    // UI Elements
    QLineEdit* m_totalSizeInput;
    QPushButton* m_setupMemoryBtn;

    QLineEdit* m_holeStartInput;
    QLineEdit* m_holeSizeInput;
    QPushButton* m_addHoleBtn;

    QLineEdit* m_processNameInput;
    QLineEdit* m_numSegmentsInput;
    QPushButton* m_setSegmentsBtn;
    QTableWidget* m_inputSegmentsTable;

    QComboBox* m_allocationMethodCombo;
    QPushButton* m_allocateBtn;

    QLineEdit* m_deallocateProcessInput;
    QPushButton* m_deallocateBtn;

    QTableWidget* m_segmentTableWidget; // For results
    MemoryDrawingWidget* m_memoryDrawingArea;
};

#endif // MAINWINDOW_H
