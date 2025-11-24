#include "../include/loan.h"

Date calculateReturnDate(Date loanDate) {
    Date returnDate = loanDate;
    returnDate.day += 7;
    if (returnDate.day > 30) {
        returnDate.day -= 30;
        returnDate.month++;
        if (returnDate.month > 12) {
            returnDate.month = 1;
            returnDate.year++;
        }
    }
    return returnDate;
}

void performLoan(Loan loans[], int *loan_count, Book books[], int book_count, User users[], int user_count) {
    int userId, bookCode;
    int idxUser, idxBook;
    Loan l;

    if (*loan_count >= MAX_LOANS) { printf("Loan limit reached.\n"); return; }

    printf("\n--- NEW LOAN ---\n");

    printf("User ID: ");
    scanf("%d", &userId);
    
    idxUser = searchUserById(users, user_count, userId);
    if (idxUser == -1) { printf("User not found.\n"); return; }

    printf("Book Code: ");
    scanf("%d", &bookCode);
    idxBook = searchBookByCode(books, book_count, bookCode);
    
    if (idxBook == -1) { printf("Book not found.\n"); return; }
    if (books[idxBook].available_copies <= 0) { printf("Book unavailable at the moment.\n"); return; }

    l.code = *loan_count + 1000;
    l.user_id = userId;
    l.book_code = bookCode;
    l.status = 1; // Active

    printf("Loan Date (dd mm yyyy): ");
    scanf("%d %d %d", &l.loan_date.day, &l.loan_date.month, &l.loan_date.year);
    clearBuffer(); 

    l.expected_return_date = calculateReturnDate(l.loan_date);
    
    loans[*loan_count] = l;
    (*loan_count)++;
    books[idxBook].available_copies--;
    books[idxBook].total_loans++;

    printf("Loan successful! Expected return: %02d/%02d/%04d\n", 
           l.expected_return_date.day, l.expected_return_date.month, l.expected_return_date.year);
    
    saveLoans(loans, *loan_count);
    saveBooks(books, book_count); 
}

void performReturn(Loan loans[], int loan_count, Book books[], int book_count) {
    int loanCode;
    int found = 0;
    int idxBook;
    int i;

    printf("\n--- RETURN BOOK ---\n");
    printf("Loan Code: ");
    scanf("%d", &loanCode);
    clearBuffer();

    for(i = 0; i < loan_count; i++) {
        if (loans[i].code == loanCode && loans[i].status == 1) {
            
            printf("Return Date (dd mm yyyy): ");
            scanf("%d %d %d", &loans[i].actual_return_date.day, 
                              &loans[i].actual_return_date.month, 
                              &loans[i].actual_return_date.year);
            clearBuffer(); 

            loans[i].status = 0; // Finalized

            idxBook = searchBookByCode(books, book_count, loans[i].book_code);
            if (idxBook != -1) {
                books[idxBook].available_copies++;
            }

            printf("Return registered successfully.\n");
            saveLoans(loans, loan_count);
            saveBooks(books, book_count);
            found = 1;
            break;
        }
    }
    if (!found) printf("Loan not found or already returned.\n");
}

void renewLoan(Loan loans[], int loan_count) {
    int loanCode;
    int found = 0;
    int i;

    printf("\n--- RENEWAL ---\n");
    printf("Loan Code: ");
    scanf("%d", &loanCode);
    clearBuffer();

    for(i = 0; i < loan_count; i++) {
        if (loans[i].code == loanCode && loans[i].status == 1) {
            loans[i].expected_return_date = calculateReturnDate(loans[i].expected_return_date);
            
            printf("Loan renewed for another 7 days!\n");
            printf("New return date: %02d/%02d/%04d\n", 
                   loans[i].expected_return_date.day, 
                   loans[i].expected_return_date.month, 
                   loans[i].expected_return_date.year);
            
            saveLoans(loans, loan_count);
            found = 1;
            break;
        }
    }
    if (!found) printf("Loan not found or already returned (cannot renew returned items).\n");
}

void listActiveLoans(const Loan loans[], int loan_count, const Book books[], int book_count, const User users[], int user_count) {
    int active = 0;
    int i;
    printf("\n--- ACTIVE LOANS ---\n");
    
    for(i = 0; i < loan_count; i++) {
        if(loans[i].status == 1) {
            int idxU = searchUserById(users, user_count, loans[i].user_id);
            int idxB = searchBookByCode(books, book_count, loans[i].book_code);
            
            const char *userName = (idxU != -1) ? users[idxU].name : "Unknown";
            const char *bookTitle = (idxB != -1) ? books[idxB].title : "Unknown";

            active++;
            printf("Code: %d | %s has '%s' | Return: %02d/%02d/%04d\n",
                   loans[i].code, userName, bookTitle,
                   loans[i].expected_return_date.day,
                   loans[i].expected_return_date.month,
                   loans[i].expected_return_date.year);
        }
    }
    if(active == 0) printf("No active loans.\n");
}

void reportOverdueLoans(const Loan loans[], int loan_count, const User users[], int user_count) {
    Date today;
    int overdue = 0;
    int i;

    printf("\n--- OVERDUE REPORT ---\n");
    printf("Enter today's date (dd mm yyyy): ");
    scanf("%d %d %d", &today.day, &today.month, &today.year);
    clearBuffer();

    printf("\nUsers with overdue items:\n");
    
    for(i = 0; i < loan_count; i++) {
        if (loans[i].status == 1 && compareDates(loans[i].expected_return_date, today) == -1) {
            int idxU = searchUserById(users, user_count, loans[i].user_id);
            if(idxU != -1) {
                printf("- %s (ID: %d) | Due: %02d/%02d/%04d\n",
                       users[idxU].name, users[idxU].id,
                       loans[i].expected_return_date.day,
                       loans[i].expected_return_date.month,
                       loans[i].expected_return_date.year);
                overdue++;
            }
        }
    }
    if(overdue == 0) printf("No users with overdue items.\n");
}

void saveLoans(const Loan loans[], int count) {
    FILE *f = fopen("data/loans.txt", "w"); // Changed dados -> data
    int i;
    if (!f) return;
    fprintf(f, "%d\n", count);
    for(i = 0; i < count; i++) {
        fprintf(f, "%d %d %d %d %d %d %d %d %d %d %d %d %d\n",
            loans[i].code, loans[i].user_id, loans[i].book_code,
            loans[i].loan_date.day, loans[i].loan_date.month, loans[i].loan_date.year,
            loans[i].expected_return_date.day, loans[i].expected_return_date.month, loans[i].expected_return_date.year,
            loans[i].actual_return_date.day, loans[i].actual_return_date.month, loans[i].actual_return_date.year,
            loans[i].status);
    }
    fclose(f);
}

void loadLoans(Loan loans[], int *count) {
    int i;
    FILE *f = fopen("data/loans.txt", "r"); // Changed dados -> data
    if (!f) { *count = 0; return; }
    if(fscanf(f, "%d", count) != 1) { *count=0; fclose(f); return; }
    
    for(i = 0; i < *count; i++) {
        fscanf(f, "%d %d %d %d %d %d %d %d %d %d %d %d %d",
            &loans[i].code, &loans[i].user_id, &loans[i].book_code,
            &loans[i].loan_date.day, &loans[i].loan_date.month, &loans[i].loan_date.year,
            &loans[i].expected_return_date.day, &loans[i].expected_return_date.month, &loans[i].expected_return_date.year,
            &loans[i].actual_return_date.day, &loans[i].actual_return_date.month, &loans[i].actual_return_date.year,
            &loans[i].status);
    }
    fclose(f);
}
