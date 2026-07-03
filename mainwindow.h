#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QSettings>
#include <QCloseEvent>
#include "book.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onNew();
    void onOpen();
    void onSave();
    void onSaveAs();
    void onExit();
    void onClear();
    void onAbout();

private:
    void setupUI();
    void createMenu();
    void loadFromFile(const QString& fileName);
    void saveToFile(const QString& fileName);
    void updateStatus(const QString& message);
    void logAction(const QString& action);
    void setCurrentFile(const QString& fileName);
    bool isDataModified() const;
    bool confirmSave();

    QLineEdit *titleEdit;
    QLineEdit *authorEdit;
    QSpinBox *yearSpin;
    QSpinBox *pagesSpin;
    QComboBox *genreCombo;
    QPushButton *saveButton;
    QPushButton *loadButton;
    QPushButton *clearButton;
    QLabel *statusLabel;

    Book currentBook;
    QString currentFile;
    bool modified;

    QSettings settings;
};

#endif