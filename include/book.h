#ifndef BOOK_H
#define BOOK_H

#include "utils.h"

typedef struct {
    int code;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char publisher[60];
    int publication_year;
    int total_copies;
    int available_copies;
    int total_loans; 
} Book;

void registerBook(Book books[], int *count);
void listBooks(const Book books[], int count);
void searchBook(const Book books[], int count);
int searchBookByCode(const Book books[], int count, int code);
void saveBooks(const Book books[], int count);
void loadBooks(Book books[], int *count);
void reportPopularBooks(const Book books[], int count);
void advancedBookSearch(const Book books[], int count);

#endif
