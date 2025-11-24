#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global Constants
#define MAX_BOOKS 100
#define MAX_USERS 100
#define MAX_LOANS 200

// String Sizes
#define MAX_TITLE 100
#define MAX_AUTHOR 80
#define MAX_NAME 100
#define MAX_COURSE 50

// Date Structure
typedef struct {
    int day;
    int month;
    int year;
} Date;

// Utility Function Prototypes
void clearBuffer();
void removeNewLine(char *str);
int compareDates(Date d1, Date d2); 

#endif
