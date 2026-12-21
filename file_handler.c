#include "file_handler.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "validation.h"

#define LINE_BUFFER_SIZE 256
#define FIELD_SEPARATOR '|'
#define STATS_TAG "STATS"
#define STATS_FIELD_COUNT 5
#define ITEM_FIELD_COUNT 7
#define MAX_FIELDS 8

/* Splits 'line' in place; returns the number of fields or -1 if too many. */
static int splitFields(char *line, char *fields[], int maxFields)
{
    int count = 0;
    char *start = line;

    for (char *p = line;; p++) {
        if (*p == FIELD_SEPARATOR || *p == '\0') {
            int atEnd = (*p == '\0');

            *p = '\0';
            if (count >= maxFields) {
                return -1;
            }
            fields[count++] = start;
            if (atEnd) {
                break;
            }
            start = p + 1;
        }
    }
    return count;
}

static ResultCode parseStatsLine(char *line, Inventory *inventory)
{
    char *fields[MAX_FIELDS];
    long consumed;
    long wasted;
    double consumedValue;
    double wastedValue;

    if (splitFields(line, fields, MAX_FIELDS) != STATS_FIELD_COUNT ||
        strcmp(fields[0], STATS_TAG) != 0) {
        return RC_ERR_FILE_FORMAT;
    }
    if (parseIntStrict(fields[1], &consumed) != RC_OK ||
        parseIntStrict(fields[2], &wasted) != RC_OK ||
        parseDoubleStrict(fields[3], &consumedValue) != RC_OK ||
        parseDoubleStrict(fields[4], &wastedValue) != RC_OK) {
        return RC_ERR_FILE_FORMAT;
    }
    if (consumed < 0 || consumed > INT_MAX || wasted < 0 || wasted > INT_MAX ||
        consumedValue < 0.0 || wastedValue < 0.0) {
        return RC_ERR_FILE_FORMAT;
    }
    inventory->consumedUnits = (int)consumed;
    inventory->wastedUnits = (int)wasted;
    inventory->consumedValue = consumedValue;
    inventory->wastedValue = wastedValue;
    return RC_OK;
}

static ResultCode parseItemLine(char *line, FoodItem *item)
{
    char *fields[MAX_FIELDS];
    long category;
    long quantity;
    double price;

    if (splitFields(line, fields, MAX_FIELDS) != ITEM_FIELD_COUNT) {
        return RC_ERR_FILE_FORMAT;
    }
    if (validateId(fields[0]) != RC_OK || validateName(fields[1]) != RC_OK) {
        return RC_ERR_FILE_FORMAT;
    }
    if (parseIntStrict(fields[2], &category) != RC_OK ||
        parseIntStrict(fields[3], &quantity) != RC_OK ||
        parseDoubleStrict(fields[4], &price) != RC_OK) {
        return RC_ERR_FILE_FORMAT;
    }
    if (category < 0 || category >= CAT_COUNT || quantity < MIN_QUANTITY ||
        quantity > MAX_QUANTITY) {
        return RC_ERR_FILE_FORMAT;
    }
    if (parseDate(fields[5], &item->purchaseDate) != RC_OK ||
        parseDate(fields[6], &item->expiryDate) != RC_OK) {
        return RC_ERR_FILE_FORMAT;
    }
    snprintf(item->id, sizeof(item->id), "%s", fields[0]);
    snprintf(item->name, sizeof(item->name), "%s", fields[1]);
    item->category = (FoodCategory)category;
    item->quantity = (int)quantity;
    item->unitPrice = price;
    return RC_OK;
}

static ResultCode writeInventory(FILE *file, const Inventory *inventory)
{
    char purchase[DATE_TEXT_LEN];
    char expiry[DATE_TEXT_LEN];

    if (fprintf(file, "%s|%d|%d|%.2f|%.2f\n", STATS_TAG, inventory->consumedUnits,
                inventory->wastedUnits, inventory->consumedValue,
                inventory->wastedValue) < 0) {
        return RC_ERR_FILE_IO;
    }
    for (int i = 0; i < inventory->count; i++) {
        const FoodItem *item = &inventory->items[i];

        formatDate(item->purchaseDate, purchase, sizeof(purchase));
        formatDate(item->expiryDate, expiry, sizeof(expiry));
        if (fprintf(file, "%s|%s|%d|%d|%.2f|%s|%s\n", item->id, item->name,
                    (int)item->category, item->quantity, item->unitPrice, purchase,
                    expiry) < 0) {
            return RC_ERR_FILE_IO;
        }
    }
    return RC_OK;
}

ResultCode saveInventory(const char *path, const Inventory *inventory)
{
    if (path == NULL || inventory == NULL) {
        return RC_ERR_NULL;
    }
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return RC_ERR_FILE_OPEN;
    }
    ResultCode code = writeInventory(file, inventory);
    if (fclose(file) != 0 && code == RC_OK) {
        code = RC_ERR_FILE_IO;
    }
    return code;
}

ResultCode loadInventory(const char *path, Inventory *inventory)
{
    if (path == NULL || inventory == NULL) {
        return RC_ERR_NULL;
    }
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return RC_ERR_FILE_OPEN;
    }

    Inventory loaded;
    char line[LINE_BUFFER_SIZE];
    int statsSeen = 0;
    ResultCode code = RC_OK;

    initInventory(&loaded);
    while (code == RC_OK && fgets(line, sizeof(line), file) != NULL) {
        size_t length = strlen(line);

        if (length > 0 && line[length - 1] == '\n') {
            line[--length] = '\0';
        } else if (!feof(file)) {
            code = RC_ERR_FILE_FORMAT; /* line longer than the buffer */
            break;
        }
        if (length > 0 && line[length - 1] == '\r') {
            line[--length] = '\0';
        }
        if (length == 0) {
            continue;
        }
        if (!statsSeen) {
            code = parseStatsLine(line, &loaded);
            statsSeen = 1;
        } else {
            FoodItem item;

            code = parseItemLine(line, &item);
            if (code == RC_OK && addItem(&loaded, &item) != RC_OK) {
                code = RC_ERR_FILE_FORMAT;
            }
        }
    }
    if (code == RC_OK && ferror(file)) {
        code = RC_ERR_FILE_IO;
    }
    if (fclose(file) != 0 && code == RC_OK) {
        code = RC_ERR_FILE_IO;
    }
    if (code == RC_OK) {
        *inventory = loaded;
    }
    return code;
}
