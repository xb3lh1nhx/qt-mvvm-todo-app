#pragma once

#include <QMainWindow>
#include <QStringList>

class QLineEdit;
class QListView;
class QMainWindow;
class QPushButton;
class QStringListModel;

class MainWindow : public QMainWindow {
  public:
    explicit MainWindow();

  private:
    void setupUI();

  private slots:
    void onCloseClicked();
    void onAddClicked();
    void onDelClicked();
    void onTextChanged(const QString &str);

  private:
    QStringList m_data;
    QLineEdit *m_inputEdit;
    QListView *m_listView;
    QStringListModel *m_model;
    QPushButton *m_addBtn;
    QPushButton *m_delBtn;
};
