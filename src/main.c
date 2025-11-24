#include <stdio.h>
#include <stdlib.h> 
#include "../include/menu.h"
#include "../include/book.h"
#include "../include/user.h"
#include "../include/loan.h"

void createDataFolder() {
    #ifdef _WIN32
        // Changed 'dados' to 'data'
        system("if not exist data mkdir data");
    #else
        // Changed 'dados' to 'data'
        system("mkdir -p data");
    #endif
}

int main() {
    Book books[MAX_BOOKS];
    int book_count = 0;

    User users[MAX_USERS];
    int user_count = 0;

    Loan loans[MAX_LOANS];
    int loan_count = 0;

    int option = -1;
    int subOption = 0;

    createDataFolder(); // Creates 'data' folder
    loadBooks(books, &book_count);
    loadUsers(users, &user_count);
    loadLoans(loans, &loan_count);

    while (option != 0) {
        displayMainMenu();
        option = readOption();

        switch (option) {
            case 1: // BOOK MENU
                do {
                    displayHeader();
                    printf("   BOOK MANAGEMENT\n");
                    printf("------------------------\n");
                    printf("[1] Register Book\n");
                    printf("[2] List Books\n");
                    printf("[3] Simple Search (Title/Author)\n");
                    printf("[4] Advanced Search (Multiple Criteria)\n");
                    printf("[0] Back\n");
                    printf("------------------------\n");
                    subOption = readOption();
                    
                    if (subOption == 1) registerBook(books, &book_count);
                    else if (subOption == 2) listBooks(books, book_count);
                    else if (subOption == 3) searchBook(books, book_count);
                    else if (subOption == 4) advancedBookSearch(books, book_count);
                    
                    if (subOption != 0) pauseSystem(); 
                } while (subOption != 0);
                break;

            case 2: // USER MENU
                do {
                    displayHeader();
                    printf("   USER MANAGEMENT\n");
                    printf("------------------------\n");
                    printf("[1] Register User\n");
                    printf("[2] List Users\n");
                    printf("[3] Search User\n");
                    printf("[0] Back\n");
                    printf("------------------------\n");
                    subOption = readOption();

                    if (subOption == 1) registerUser(users, &user_count);
                    else if (subOption == 2) listUsers(users, user_count);
                    else if (subOption == 3) searchUser(users, user_count);
                    
                    if (subOption != 0) pauseSystem();
                } while (subOption != 0);
                break;

            case 3: // LOAN MENU
                do {
                    displayHeader();
                    printf(" LOANS AND RETURNS\n");
                    printf("------------------------\n");
                    printf("[1] New Loan\n");
                    printf("[2] Return Book\n");
                    printf("[3] List Active Loans\n");
                    printf("[4] Renew Loan\n");
                    printf("[0] Back\n");
                    printf("------------------------\n");
                    subOption = readOption();

                    if (subOption == 1) performLoan(loans, &loan_count, books, book_count, users, user_count);
                    else if (subOption == 2) performReturn(loans, loan_count, books, book_count);
                    else if (subOption == 3) listActiveLoans(loans, loan_count, books, book_count, users, user_count);
                    else if (subOption == 4) renewLoan(loans, loan_count);
                    
                    if (subOption != 0) pauseSystem();
                } while (subOption != 0);
                break;

            case 4: // REPORT MENU
                do {
                    displayHeader();
                    printf("       REPORTS\n");
                    printf("------------------------\n");
                    printf("[1] Most Popular Books\n");
                    printf("[2] Overdue Loans\n");
                    printf("[0] Back\n");
                    printf("------------------------\n");
                    subOption = readOption();

                    if (subOption == 1) reportPopularBooks(books, book_count);
                    else if (subOption == 2) reportOverdueLoans(loans, loan_count, users, user_count);
                    
                    if (subOption != 0) pauseSystem();
                } while (subOption != 0);
                break;

            case 0:
                printf("Saving data and exiting...\n");
                saveBooks(books, book_count);
                saveUsers(users, user_count);
                saveLoans(loans, loan_count);
                break;

            default:
                printf("Invalid option!\n");
                pauseSystem();
        }
    }

    return 0;
}
