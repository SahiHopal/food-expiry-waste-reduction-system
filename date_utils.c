#include "date_utils.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define DATE_TEXT_LENGTH 10
#define YEAR_SEPARATOR_POS 4
#define MONTH_SEPARATOR_POS 7
#define FALLBACK_YEAR 2000

bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month)
{
    static const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return DAYS[month - 1];
}

bool isValidDate(Date date)
{
    if (date.year < MIN_YEAR || date.year > MAX_YEAR) {
        return false;
    }
    if (date.month < 1 || date.month > 12) {
        return false;
    }
    return date.day >= 1 && date.day <= daysInMonth(date.year, date.month);
}

long dateToDays(Date date)
{
    /* Civil-calendar day count (valid for years >= 1). */
    int year = date.year - (date.month <= 2 ? 1 : 0);
    long era = year / 400;
    long yearOfEra = year - era * 400;
    long monthShift = date.month + (date.month > 2 ? -3 : 9);
    long dayOfYear = (153 * monthShift + 2) / 5 + date.day - 1;
    long dayOfEra = yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear;

    return era * 146097 + dayOfEra - 719468;
}

int compareDates(Date first, Date second)
{
    if (first.year != second.year) {
        return first.year - second.year;
    }
    if (first.month != second.month) {
        return first.month - second.month;
    }
    return first.day - second.day;
}

long daysBetween(Date from, Date to)
{
    return dateToDays(to) - dateToDays(from);
}

ResultCode parseDate(const char *text, Date *out)
{
    if (text == NULL || out == NULL) {
        return RC_ERR_NULL;
    }
    if (strlen(text) != DATE_TEXT_LENGTH) {
        return RC_ERR_INVALID;
    }
    for (int i = 0; i < DATE_TEXT_LENGTH; i++) {
        if (i == YEAR_SEPARATOR_POS || i == MONTH_SEPARATOR_POS) {
            if (text[i] != '-') {
                return RC_ERR_INVALID;
            }
        } else if (!isdigit((unsigned char)text[i])) {
            return RC_ERR_INVALID;
        }
    }

    Date parsed;
    parsed.year = (text[0] - '0') * 1000 + (text[1] - '0') * 100 +
                  (text[2] - '0') * 10 + (text[3] - '0');
    parsed.month = (text[5] - '0') * 10 + (text[6] - '0');
    parsed.day = (text[8] - '0') * 10 + (text[9] - '0');

    if (!isValidDate(parsed)) {
        return RC_ERR_INVALID;
    }
    *out = parsed;
    return RC_OK;
}

void formatDate(Date date, char *buffer, size_t size)
{
    if (buffer == NULL || size == 0) {
        return;
    }
    snprintf(buffer, size, "%04d-%02d-%02d", date.year, date.month, date.day);
}

Date getToday(void)
{
    Date today = {FALLBACK_YEAR, 1, 1};
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    if (local != NULL) {
        today.year = local->tm_year + 1900;
        today.month = local->tm_mon + 1;
        today.day = local->tm_mday;
    }
    return today;
}
