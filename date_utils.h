#ifndef DATE_UTILS_H
#define DATE_UTILS_H

#include <stdbool.h>
#include <stddef.h>
#include "status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MIN_YEAR 1970
#define MAX_YEAR 2200
#define DATE_TEXT_LEN 11 /* "YYYY-MM-DD" plus terminator */

typedef struct {
    int year;
    int month;
    int day;
} Date;

bool isLeapYear(int year);
int daysInMonth(int year, int month);
bool isValidDate(Date date);
/* Number of days since 1970-01-01 (date must be valid). */
long dateToDays(Date date);
/* Returns <0, 0, >0 like strcmp. */
int compareDates(Date first, Date second);
/* Days from 'from' to 'to'; negative if 'to' is earlier. */
long daysBetween(Date from, Date to);
/* Parses strict "YYYY-MM-DD" and checks the calendar date. */
ResultCode parseDate(const char *text, Date *out);
void formatDate(Date date, char *buffer, size_t size);
Date getToday(void);

#ifdef __cplusplus
}
#endif

#endif
