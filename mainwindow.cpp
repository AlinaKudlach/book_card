#include "mainwindow.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include <QDataStream>
#include <QFile>
#include <QDateTime>
#include <QCloseEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , modified(false)
    , settings("MyCompany", "BookCard")
{
    setupUI();
    createMenu();
    updateStatus("Готов к работе");

    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());

    QString lastFile = settings.value("lastFile").toString();
    if (!lastFile.isEmpty() && QFile::exists(lastFile)) {
        loadFromFile(lastFile);
    }
}

MainWindow::~MainWindow()
{
    settings.setValue("geometry", saveGeometry());
    settings.setValue("windowState", saveState());
    settings.setValue("lastFile", currentFile);
}

void MainWindow::setupUI()
{
    setWindowTitle("Информация о книге");
    resize(500, 350);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    QFormLayout *formLayout = new QFormLayout();

    titleEdit = new QLineEdit(this);
    formLayout->addRow("Название:", titleEdit);

    authorEdit = new QLineEdit(this);
    formLayout->addRow("Автор:", authorEdit);

    yearSpin = new QSpinBox(this);
    yearSpin->setRange(1000, 2030);
    yearSpin->setValue(2000);
    formLayout->addRow("Год:", yearSpin);

    pagesSpin = new QSpinBox(this);
    pagesSpin->setRange(1, 10000);
    pagesSpin->setValue(100);
    formLayout->addRow("Страниц:", pagesSpin);

    genreCombo = new QComboBox(this);
    genreCombo->addItems({"Роман", "Поэзия", "Драма", "Научная литература", "Детектив", "Фэнтези", "Другое"});
    formLayout->addRow("Жанр:", genreCombo);

    mainLayout->addLayout(formLayout);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    saveButton = new QPushButton("Сохранить", this);
    loadButton = new QPushButton("Загрузить", this);
    clearButton = new QPushButton("Очистить", this);

    buttonLayout->addWidget(saveButton);
    buttonLayout->addWidget(loadButton);
    buttonLayout->addWidget(clearButton);
    mainLayout->addLayout(buttonLayout);

    statusLabel = new QLabel(this);
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);

    setCentralWidget(centralWidget);

    connect(saveButton, &QPushButton::clicked, this, &MainWindow::onSave);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::onOpen);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::onClear);
    connect(titleEdit, &QLineEdit::textChanged, this, [this]() { modified = true; });
    connect(authorEdit, &QLineEdit::textChanged, this, [this]() { modified = true; });
    connect(yearSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { modified = true; });
    connect(pagesSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { modified = true; });
    connect(genreCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() { modified = true; });
}

void MainWindow::createMenu()
{
    QMenuBar *menuBar = new QMenuBar(this);

    QMenu *fileMenu = menuBar->addMenu("Файл");
    QAction *newAction = new QAction("Новый", this);
    QAction *openAction = new QAction("Открыть", this);
    QAction *saveAction = new QAction("Сохранить", this);
    QAction *saveAsAction = new QAction("Сохранить как", this);
    QAction *exitAction = new QAction("Выход", this);

    fileMenu->addAction(newAction);
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    QMenu *editMenu = menuBar->addMenu("Правка");
    QAction *clearAction = new QAction("Очистить", this);
    editMenu->addAction(clearAction);

    QMenu *helpMenu = menuBar->addMenu("Справка");
    QAction *aboutAction = new QAction("О программе", this);
    helpMenu->addAction(aboutAction);

    connect(newAction, &QAction::triggered, this, &MainWindow::onNew);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpen);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSave);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::onSaveAs);
    connect(exitAction, &QAction::triggered, this, &MainWindow::onExit);
    connect(clearAction, &QAction::triggered, this, &MainWindow::onClear);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);

    setMenuBar(menuBar);
}

bool MainWindow::isDataModified() const
{
    return modified;
}

bool MainWindow::confirmSave()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Сохранение", "Сохранить изменения?", QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    if (reply == QMessageBox::Yes) {
        onSave();
        return true;
    } else if (reply == QMessageBox::Cancel) {
        return false;
    }
    return true;
}

void MainWindow::setCurrentFile(const QString& fileName)
{
    currentFile = fileName;
    settings.setValue("lastFile", fileName);
    setWindowTitle("Информация о книге - " + QFileInfo(fileName).fileName());
}

void MainWindow::updateStatus(const QString& message)
{
    statusLabel->setText(message);
}

void MainWindow::logAction(const QString& action)
{
    QFile file("log.txt");
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        return;
    }
    QTextStream out(&file);
    out << QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss") << " - " << action << "\n";
    file.close();
}

void MainWindow::loadFromFile(const QString& fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл!");
        return;
    }

    QTextStream in(&file);
    Book book;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.startsWith("Название:")) {
            book.title = line.mid(10).trimmed();
        } else if (line.startsWith("Автор:")) {
            book.author = line.mid(7).trimmed();
        } else if (line.startsWith("Год:")) {
            book.year = line.mid(5).trimmed().toInt();
        } else if (line.startsWith("Страниц:")) {
            book.pages = line.mid(9).trimmed().toInt();
        } else if (line.startsWith("Жанр:")) {
            book.genre = line.mid(6).trimmed();
        }
    }

    titleEdit->setText(book.title);
    authorEdit->setText(book.author);
    yearSpin->setValue(book.year);
    pagesSpin->setValue(book.pages);
    genreCombo->setCurrentText(book.genre);

    currentBook = book;
    setCurrentFile(fileName);
    modified = false;
    updateStatus("Загружено: " + QFileInfo(fileName).fileName());
    logAction("Загружен файл: " + fileName);
}

void MainWindow::saveToFile(const QString& fileName)
{
    if (titleEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Название не может быть пустым!");
        return;
    }

    if (authorEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Автор не может быть пустым!");
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить файл!");
        return;
    }

    QTextStream out(&file);
    out << "Название: " << titleEdit->text().trimmed() << "\n";
    out << "Автор: " << authorEdit->text().trimmed() << "\n";
    out << "Год: " << yearSpin->value() << "\n";
    out << "Страниц: " << pagesSpin->value() << "\n";
    out << "Жанр: " << genreCombo->currentText() << "\n";

    file.close();

    currentBook.title = titleEdit->text().trimmed();
    currentBook.author = authorEdit->text().trimmed();
    currentBook.year = yearSpin->value();
    currentBook.pages = pagesSpin->value();
    currentBook.genre = genreCombo->currentText();

    setCurrentFile(fileName);
    modified = false;
    updateStatus("Сохранено: " + QFileInfo(fileName).fileName());
    logAction("Сохранён файл: " + fileName);
}

void MainWindow::onNew()
{
    if (modified) {
        if (!confirmSave()) return;
    }
    titleEdit->clear();
    authorEdit->clear();
    yearSpin->setValue(2000);
    pagesSpin->setValue(100);
    genreCombo->setCurrentIndex(0);
    currentFile.clear();
    modified = false;
    setWindowTitle("Информация о книге");
    updateStatus("Новая запись");
    logAction("Создана новая запись");
}

void MainWindow::onOpen()
{
    if (modified) {
        if (!confirmSave()) return;
    }

    QString fileName = QFileDialog::getOpenFileName(this, "Открыть файл", "", "Текстовые файлы (*.txt);;Бинарные файлы (*.dat)");
    if (fileName.isEmpty()) return;

    if (fileName.endsWith(".txt")) {
        loadFromFile(fileName);
    } else if (fileName.endsWith(".dat")) {
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(this, "Ошибка", "Не удалось открыть бинарный файл!");
            return;
        }
        QDataStream in(&file);
        Book book;
        in >> book.title >> book.author >> book.year >> book.pages >> book.genre;

        titleEdit->setText(book.title);
        authorEdit->setText(book.author);
        yearSpin->setValue(book.year);
        pagesSpin->setValue(book.pages);
        genreCombo->setCurrentText(book.genre);

        currentBook = book;
        setCurrentFile(fileName);
        modified = false;
        updateStatus("Загружено: " + QFileInfo(fileName).fileName());
        logAction("Загружен бинарный файл: " + fileName);
    }
}

void MainWindow::onSave()
{
    if (currentFile.isEmpty()) {
        onSaveAs();
        return;
    }

    if (currentFile.endsWith(".txt")) {
        saveToFile(currentFile);
    } else if (currentFile.endsWith(".dat")) {
        if (titleEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Название не может быть пустым!");
            return;
        }
        if (authorEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Автор не может быть пустым!");
            return;
        }

        QFile file(currentFile);
        if (!file.open(QIODevice::WriteOnly)) {
            QMessageBox::warning(this, "Ошибка", "Не удалось сохранить бинарный файл!");
            return;
        }
        QDataStream out(&file);
        out << titleEdit->text().trimmed()
            << authorEdit->text().trimmed()
            << yearSpin->value()
            << pagesSpin->value()
            << genreCombo->currentText();

        currentBook.title = titleEdit->text().trimmed();
        currentBook.author = authorEdit->text().trimmed();
        currentBook.year = yearSpin->value();
        currentBook.pages = pagesSpin->value();
        currentBook.genre = genreCombo->currentText();

        modified = false;
        updateStatus("Сохранено: " + QFileInfo(currentFile).fileName());
        logAction("Сохранён бинарный файл: " + currentFile);
    }
}

void MainWindow::onSaveAs()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить как", "", "Текстовые файлы (*.txt);;Бинарные файлы (*.dat)");
    if (fileName.isEmpty()) return;

    if (fileName.endsWith(".txt")) {
        saveToFile(fileName);
    } else if (fileName.endsWith(".dat")) {
        if (titleEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Название не может быть пустым!");
            return;
        }
        if (authorEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Автор не может быть пустым!");
            return;
        }

        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly)) {
            QMessageBox::warning(this, "Ошибка", "Не удалось сохранить бинарный файл!");
            return;
        }
        QDataStream out(&file);
        out << titleEdit->text().trimmed()
            << authorEdit->text().trimmed()
            << yearSpin->value()
            << pagesSpin->value()
            << genreCombo->currentText();

        currentBook.title = titleEdit->text().trimmed();
        currentBook.author = authorEdit->text().trimmed();
        currentBook.year = yearSpin->value();
        currentBook.pages = pagesSpin->value();
        currentBook.genre = genreCombo->currentText();

        setCurrentFile(fileName);
        modified = false;
        updateStatus("Сохранено: " + QFileInfo(fileName).fileName());
        logAction("Сохранён бинарный файл: " + fileName);
    }
}

void MainWindow::onClear()
{
    if (modified) {
        if (!confirmSave()) return;
    }

    titleEdit->clear();
    authorEdit->clear();
    yearSpin->setValue(2000);
    pagesSpin->setValue(100);
    genreCombo->setCurrentIndex(0);
    modified = false;
    updateStatus("Поля очищены");
    logAction("Очищены поля");
}

void MainWindow::onExit()
{
    if (modified) {
        if (!confirmSave()) return;
    }
    close();
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, "О программе", "Информация о книге\nВерсия 1.0\n\nПриложение для работы с данными о книгах.\nСохранение в текстовом и бинарном форматах.");
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (modified) {
        if (!confirmSave()) {
            event->ignore();
            return;
        }
    }
    event->accept();
}