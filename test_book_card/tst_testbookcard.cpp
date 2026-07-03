#include <QtTest>
#include "../book_card/book.h"
#include <QFile>
#include <QTextStream>
#include <QTemporaryFile>

class TestBookCard : public QObject
{
    Q_OBJECT

private slots:
    void testCreateRecord();
    void testEditData();
    void testSaveToTextFile();
    void testLoadFromTextFile();
    void testInvalidData();
};

void TestBookCard::testCreateRecord()
{
    Book book("Война и мир", "Толстой Л.Н.", 1869, 1225, "Роман");

    QCOMPARE(book.title, QString("Война и мир"));
    QCOMPARE(book.author, QString("Толстой Л.Н."));
    QCOMPARE(book.year, 1869);
    QCOMPARE(book.pages, 1225);
    QCOMPARE(book.genre, QString("Роман"));
}

void TestBookCard::testEditData()
{
    Book book("Война и мир", "Толстой Л.Н.", 1869, 1225, "Роман");

    book.title = "Анна Каренина";
    book.author = "Толстой Л.Н.";
    book.year = 1877;
    book.pages = 864;
    book.genre = "Роман";

    QCOMPARE(book.title, QString("Анна Каренина"));
    QCOMPARE(book.author, QString("Толстой Л.Н."));
    QCOMPARE(book.year, 1877);
    QCOMPARE(book.pages, 864);
}

void TestBookCard::testSaveToTextFile()
{
    Book book("Тестовая книга", "Тестовый автор", 2000, 100, "Роман");

    QTemporaryFile file;
    QVERIFY(file.open());
    QString fileName = file.fileName();

    QTextStream out(&file);
    out << "Название: " << book.title << "\n";
    out << "Автор: " << book.author << "\n";
    out << "Год: " << book.year << "\n";
    out << "Страниц: " << book.pages << "\n";
    out << "Жанр: " << book.genre << "\n";
    file.close();

    QFile readFile(fileName);
    QVERIFY(readFile.open(QIODevice::ReadOnly | QIODevice::Text));
    QTextStream in(&readFile);

    QStringList lines;
    while (!in.atEnd()) {
        lines << in.readLine().trimmed();
    }
    readFile.close();

    QCOMPARE(lines.size(), 5);
    QVERIFY(lines[0].contains("Тестовая книга"));
    QVERIFY(lines[1].contains("Тестовый автор"));
    QVERIFY(lines[2].contains("2000"));
    QVERIFY(lines[3].contains("100"));
}

void TestBookCard::testLoadFromTextFile()
{
    QTemporaryFile file;
    QVERIFY(file.open());
    QString fileName = file.fileName();

    QTextStream out(&file);
    out << "Название: Загруженная книга\n";
    out << "Автор: Загруженный автор\n";
    out << "Год: 2020\n";
    out << "Страниц: 300\n";
    out << "Жанр: Фэнтези\n";
    file.close();

    Book book;
    QFile readFile(fileName);
    QVERIFY(readFile.open(QIODevice::ReadOnly | QIODevice::Text));
    QTextStream in(&readFile);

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
    readFile.close();

    QCOMPARE(book.title, QString("Загруженная книга"));
    QCOMPARE(book.author, QString("Загруженный автор"));
    QCOMPARE(book.year, 2020);
    QCOMPARE(book.pages, 300);
    QCOMPARE(book.genre, QString("Фэнтези"));
}

void TestBookCard::testInvalidData()
{
    Book book;

    bool titleEmpty = book.title.trimmed().isEmpty();
    QVERIFY(titleEmpty);

    book.title = "   ";
    titleEmpty = book.title.trimmed().isEmpty();
    QVERIFY(titleEmpty);

    book.title = "Книга";
    titleEmpty = book.title.trimmed().isEmpty();
    QVERIFY(!titleEmpty);
}

QTEST_APPLESS_MAIN(TestBookCard)

#include "tst_testbookcard.moc"