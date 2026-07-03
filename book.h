#ifndef BOOK_H
#define BOOK_H

#include <QString>

struct Book
{
    QString title;
    QString author;
    int year;
    int pages;
    QString genre;

    Book() : year(0), pages(0), genre("Роман") {}
    Book(const QString& t, const QString& a, int y, int p, const QString& g)
        : title(t), author(a), year(y), pages(p), genre(g) {}
};

#endif