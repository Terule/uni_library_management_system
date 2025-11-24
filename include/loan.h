#ifndef LOAN_H
#define LOAN_H

#include "utils.h"
#include "book.h"
#include "user.h"

typedef struct {
    int code;
    int user_id;
    int book_code;
    Date loan_date;
    Date expected_return_date;
    Date actual_return_date;
    int status; // 1 = Active, 0 = Returned
} Loan;

void performLoan(Loan loans[], int *loan_count, Book books[], int book_count, User users[], int user_count);
void performReturn(Loan loans[], int loan_count, Book books[], int book_count);
void renewLoan(Loan loans[], int loan_count);
void listActiveLoans(const Loan loans[], int loan_count, const Book books[], int book_count, const User users[], int user_count);
void reportOverdueLoans(const Loan loans[], int loan_count, const User users[], int user_count);
void saveLoans(const Loan loans[], int count);
void loadLoans(Loan loans[], int *count);

#endif
