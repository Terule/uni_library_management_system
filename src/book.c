#include "../include/book.h"
#include <ctype.h>

void registerBook(Book books[], int *count) {
    Book b;

    if (*count >= MAX_BOOKS) {
        printf("Error: Maximum book capacity reached.\n");
        return;
    }

    printf("\n--- BOOK REGISTRATION ---\n");
    
    printf("Code: ");
    scanf("%d", &b.code);
    clearBuffer();

    if (searchBookByCode(books, *count, b.code) != -1) {
        printf("Error: A book with this code already exists.\n");
        return;
    }

    printf("Title: ");
    fgets(b.title, MAX_TITLE, stdin);
    removeNewLine(b.title);

    printf("Author: ");
    fgets(b.author, MAX_AUTHOR, stdin);
    removeNewLine(b.author);

    printf("Publisher: ");
    fgets(b.publisher, 60, stdin);
    removeNewLine(b.publisher);

    printf("Publication Year: ");
    scanf("%d", &b.publication_year);

    printf("Number of Copies: ");
    scanf("%d", &b.total_copies);
    clearBuffer();

    b.available_copies = b.total_copies;
    b.total_loans = 0;

    books[*count] = b;
    (*count)++;
    printf("Book registered successfully!\n");
    saveBooks(books, *count);
}

void listBooks(const Book books[], int count) {
    int i;
    printf("\n--- BOOK COLLECTION ---\n");
    if (count == 0) {
        printf("No books registered.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        printf("Code: %d | Title: %s | Author: %s | Avail: %d/%d\n",
               books[i].code, books[i].title, books[i].author,
               books[i].available_copies, books[i].total_copies);
    }
}

void searchBook(const Book books[], int count) {
    char term[MAX_TITLE];
    int found = 0;
    int i;

    printf("Enter Title or Author to search: ");
    fgets(term, MAX_TITLE, stdin);
    removeNewLine(term);

    printf("\nSimple Search Results:\n");
    for (i = 0; i < count; i++) {
        if (strstr(books[i].title, term) || strstr(books[i].author, term)) {
            printf("- %s (Code: %d, Author: %s)\n", books[i].title, books[i].code, books[i].author);
            found = 1;
        }
    }
    if (!found) printf("No books found.\n");
}

void advancedBookSearch(const Book books[], int count) {
    char fTitle[MAX_TITLE];
    char fAuthor[MAX_AUTHOR];
    char fPublisher[60];
    char bufYear[10];
    int fYear = 0;
    int found_count = 0;
    int i;

    printf("\n--- ADVANCED BOOK SEARCH ---\n");
    printf("Leave blank (Enter) to ignore a criteria.\n");

    printf("Filter - Title: ");
    fgets(fTitle, MAX_TITLE, stdin);
    removeNewLine(fTitle);

    printf("Filter - Author: ");
    fgets(fAuthor, MAX_AUTHOR, stdin);
    removeNewLine(fAuthor);

    printf("Filter - Publisher: ");
    fgets(fPublisher, 60, stdin);
    removeNewLine(fPublisher);

    printf("Filter - Exact Year (0 to ignore): ");
    fgets(bufYear, 10, stdin);
    fYear = atoi(bufYear);

    printf("\nSEARCH RESULTS:\n");
    printf("-------------------------------------------------------\n");
    
    for(i = 0; i < count; i++) {
        int match = 1;

        if (strlen(fTitle) > 0 && strstr(books[i].title, fTitle) == NULL) match = 0;
        if (match && strlen(fAuthor) > 0 && strstr(books[i].author, fAuthor) == NULL) match = 0;
        if (match && strlen(fPublisher) > 0 && strstr(books[i].publisher, fPublisher) == NULL) match = 0;
        if (match && fYear > 0 && books[i].publication_year != fYear) match = 0;

        if (match) {
            printf("Code: %d | Title: %s\n", books[i].code, books[i].title);
            printf("       | Author: %s | Publisher: %s | Year: %d\n", books[i].author, books[i].publisher, books[i].publication_year);
            printf("       | Available: %d\n", books[i].available_copies);
            printf("-------------------------------------------------------\n");
            found_count++;
        }
    }

    if (found_count == 0) {
        printf("No books found matching the criteria.\n");
    } else {
        printf("Total found: %d books.\n", found_count);
    }
}

int searchBookByCode(const Book books[], int count, int code) {
    int i;
    for (i = 0; i < count; i++) {
        if (books[i].code == code) return i;
    }
    return -1;
}

void reportPopularBooks(const Book books[], int count) {
    Book temp[MAX_BOOKS];
    int i, j;

    printf("\n--- REPORT: MOST BORROWED BOOKS ---\n");
    if (count == 0) { printf("No data available.\n"); return; }
    
    for(i = 0; i < count; i++) temp[i] = books[i];

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (temp[j].total_loans < temp[j + 1].total_loans) {
                Book aux = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = aux;
            }
        }
    }

    for (i = 0; i < count && i < 5; i++) {
        printf("%d. %s - %d loans\n", i+1, temp[i].title, temp[i].total_loans);
    }
}

void saveBooks(const Book books[], int count) {
    FILE *f = fopen("data/books.txt", "w"); // Changed dados -> data
    int i;
    if (!f) { printf("Error saving books.\n"); return; }
    
    fprintf(f, "%d\n", count);
    for (i = 0; i < count; i++) {
        fprintf(f, "%d\n%s\n%s\n%s\n%d\n%d\n%d\n%d\n",
                books[i].code, books[i].title, books[i].author,
                books[i].publisher, books[i].publication_year,
                books[i].total_copies, books[i].available_copies,
                books[i].total_loans);
    }
    fclose(f);
}

void loadBooks(Book books[], int *count) {
    char buffer[5]; 
    int i;
    FILE *f = fopen("data/books.txt", "r"); // Changed dados -> data
    
    if (!f) { *count = 0; return; }

    if (fscanf(f, "%d", count) != 1) { *count = 0; fclose(f); return; }
    
    fgets(buffer, 5, f); 

    for (i = 0; i < *count; i++) {
        fscanf(f, "%d", &books[i].code); fgets(buffer, 5, f);
        fgets(books[i].title, MAX_TITLE, f); removeNewLine(books[i].title);
        fgets(books[i].author, MAX_AUTHOR, f); removeNewLine(books[i].author);
        fgets(books[i].publisher, 60, f); removeNewLine(books[i].publisher);
        fscanf(f, "%d", &books[i].publication_year);
        fscanf(f, "%d", &books[i].total_copies);
        fscanf(f, "%d", &books[i].available_copies);
        fscanf(f, "%d", &books[i].total_loans); fgets(buffer, 5, f);
    }
    fclose(f);
}
