#include "MainWidow.hpp"

#include <QGridLayout>
#include <QLineEdit>
#include <QListView>
#include <QPushButton>
#include <QStringListModel>
#include <QVBoxLayout>

constexpr size_t kMaxColCount = 3;

MainWindow::MainWindow() : QMainWindow(), m_data{"One", "Two", "Three"} {
    setWindowTitle("ToDo App");
    setupUI();

    m_model = new QStringListModel(m_data, this);
    m_listView->setModel(m_model);
    m_addBtn->setEnabled(false);
}

void MainWindow::setupUI() {
    setMinimumSize(800, 600);

    auto centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto layout = new QGridLayout(this);
    centralWidget->setLayout(layout);

    m_listView = new QListView(this);
    layout->addWidget(m_listView, 0, 0, 1, kMaxColCount);

    auto closeBtn = new QPushButton("Close", this);
    closeBtn->setDefault(true);
    connect(closeBtn, &QPushButton::clicked, this, &MainWindow::onCloseClicked);

    m_addBtn = new QPushButton("Add", this);
    connect(m_addBtn, &QPushButton::clicked, this, &MainWindow::onAddClicked);

    m_delBtn = new QPushButton("Delete", this);
    connect(m_delBtn, &QPushButton::clicked, this, &MainWindow::onDelClicked);

    m_inputEdit = new QLineEdit(this);
    connect(m_inputEdit, &QLineEdit::textChanged, this,
            &MainWindow::onTextChanged);

    layout->addWidget(m_inputEdit, 1, 0, 1, 1);
    layout->addWidget(m_addBtn, 1, 1, 1, 1);
    layout->addWidget(m_delBtn, 1, 2, 1, 1);

    layout->addWidget(closeBtn, 2, 2, 1, 1,
                      Qt::AlignmentFlag::AlignRight |
                          Qt::AlignmentFlag::AlignHCenter);
}

void MainWindow::onCloseClicked() { this->close(); }

void MainWindow::onAddClicked() {
    const auto &taskText = m_inputEdit->text();
    if (taskText.isEmpty()) {
        return;
    }
    m_data.append(taskText);
    m_model->setStringList(m_data);
    m_inputEdit->clear();
}

void MainWindow::onDelClicked() {
    auto currentIdx = m_listView->currentIndex();
    if (currentIdx.isValid() == false)
        return;
    m_data.removeAt(currentIdx.row());
    m_model->setStringList(m_data);
}

void MainWindow::onTextChanged(const QString &str) {
    m_addBtn->setEnabled(str.isEmpty() == false);
}
