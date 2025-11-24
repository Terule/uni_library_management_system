#include "../include/user.h"

void registerUser(User users[], int *count) {
    User u;

    if (*count >= MAX_USERS) {
        printf("User limit reached.\n");
        return;
    }

    printf("\n--- USER REGISTRATION ---\n");

    printf("ID (Matricula): ");
    scanf("%d", &u.id);
    clearBuffer();

    if (searchUserById(users, *count, u.id) != -1) {
        printf("ID already registered!\n");
        return;
    }

    printf("Full Name: ");
    fgets(u.name, MAX_NAME, stdin);
    removeNewLine(u.name);

    printf("Course: ");
    fgets(u.course, MAX_COURSE, stdin);
    removeNewLine(u.course);

    printf("Phone: ");
    fgets(u.phone, 15, stdin);
    removeNewLine(u.phone);

    printf("Registration Date (dd mm yyyy): ");
    scanf("%d %d %d", &u.registration_date.day, &u.registration_date.month, &u.registration_date.year);
    clearBuffer();

    users[*count] = u;
    (*count)++;
    printf("User registered successfully!\n");
    saveUsers(users, *count);
}

void listUsers(const User users[], int count) {
    int i;
    printf("\n--- USER LIST ---\n");
    if (count == 0) {
        printf("No users registered.\n");
        return;
    }
    for(i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Course: %s\n", 
               users[i].id, users[i].name, users[i].course);
    }
}

int searchUserById(const User users[], int count, int id) {
    int i;
    for(i = 0; i < count; i++) {
        if(users[i].id == id) return i;
    }
    return -1;
}

void searchUser(const User users[], int count) {
    char term[MAX_NAME];
    int id;
    int i;

    printf("Enter Name or ID: ");
    fgets(term, MAX_NAME, stdin);
    removeNewLine(term);
    
    id = atoi(term);

    for(i = 0; i < count; i++) {
        if(strstr(users[i].name, term) || users[i].id == id) {
            printf("Found: %s (ID: %d)\n", users[i].name, users[i].id);
        }
    }
}

void saveUsers(const User users[], int count) {
    FILE *f = fopen("data/users.txt", "w"); // Changed dados -> data
    int i;
    if (!f) return;
    
    fprintf(f, "%d\n", count);
    for(i = 0; i < count; i++) {
        fprintf(f, "%d\n%s\n%s\n%s\n%d %d %d\n",
                users[i].id, users[i].name, users[i].course, users[i].phone,
                users[i].registration_date.day, users[i].registration_date.month, users[i].registration_date.year);
    }
    fclose(f);
}

void loadUsers(User users[], int *count) {
    char buf[5];
    int i;
    FILE *f = fopen("data/users.txt", "r"); // Changed dados -> data
    
    if (!f) { *count = 0; return; }
    
    if(fscanf(f, "%d", count) != 1) { *count=0; fclose(f); return; }
    fgets(buf, 5, f);

    for(i = 0; i < *count; i++) {
        fscanf(f, "%d", &users[i].id); fgets(buf, 5, f);
        fgets(users[i].name, MAX_NAME, f); removeNewLine(users[i].name);
        fgets(users[i].course, MAX_COURSE, f); removeNewLine(users[i].course);
        fgets(users[i].phone, 15, f); removeNewLine(users[i].phone);
        fscanf(f, "%d %d %d", &users[i].registration_date.day, &users[i].registration_date.month, &users[i].registration_date.year);
        fgets(buf, 5, f);
    }
    fclose(f);
}
