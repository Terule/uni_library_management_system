#ifndef USER_H
#define USER_H

#include "utils.h"

typedef struct {
    int id;
    char name[MAX_NAME];
    char course[MAX_COURSE];
    char phone[15];
    Date registration_date;
} User;

void registerUser(User users[], int *count);
void listUsers(const User users[], int count);
void searchUser(const User users[], int count);
int searchUserById(const User users[], int count, int id);
void saveUsers(const User users[], int count);
void loadUsers(User users[], int *count);

#endif
