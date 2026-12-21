#include "validation.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define FIELD_SEPARATOR '|'

ResultCode validateId(const char *id)
{
    if (id == NULL) {
        return RC_ERR_NULL;
    }
    size_t length = strlen(id);

    if (length < MIN_ID_CHARS || length >= MAX_ID_LEN) {
        return RC_ERR_INVALID;
    }
    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)id[i]) && id[i] != '-') {
            return RC_ERR_INVALID;
        }
    }
    return RC_OK;
}

ResultCode validateName(const char *name)
{
    if (name == NULL) {
        return RC_ERR_NULL;
    }
    size_t length = strlen(name);
    int hasVisibleChar = 0;

    if (length == 0 || length >= MAX_NAME_LEN) {
        return RC_ERR_INVALID;
    }
    for (size_t i = 0; i < length; i++) {
        if (name[i] == FIELD_SEPARATOR || iscntrl((unsigned char)name[i])) {
            return RC_ERR_INVALID;
        }
        if (!isspace((unsigned char)name[i])) {
            hasVisibleChar = 1;
        }
    }
    return hasVisibleChar ? RC_OK : RC_ERR_INVALID;
}

ResultCode validateQuantity(int quantity)
{
    if (quantity < MIN_QUANTITY || quantity > MAX_QUANTITY) {
        return RC_ERR_INVALID;
    }
    return RC_OK;
}

ResultCode validatePrice(double price)
{
    if (!isfinite(price) || price < MIN_PRICE || price > MAX_PRICE) {
        return RC_ERR_INVALID;
    }
    return RC_OK;
}

ResultCode validateCategory(int category)
{
    if (category < 0 || category >= CAT_COUNT) {
        return RC_ERR_INVALID;
    }
    return RC_OK;
}

ResultCode validateDatePair(Date purchaseDate, Date expiryDate)
{
    if (!isValidDate(purchaseDate) || !isValidDate(expiryDate)) {
        return RC_ERR_INVALID;
    }
    if (compareDates(expiryDate, purchaseDate) < 0) {
        return RC_ERR_INVALID;
    }
    return RC_OK;
}

ResultCode validateFoodItem(const FoodItem *item)
{
    ResultCode code;

    if (item == NULL) {
        return RC_ERR_NULL;
    }
    code = validateId(item->id);
    if (code != RC_OK) {
        return code;
    }
    code = validateName(item->name);
    if (code != RC_OK) {
        return code;
    }
    code = validateCategory((int)item->category);
    if (code != RC_OK) {
        return code;
    }
    code = validateQuantity(item->quantity);
    if (code != RC_OK) {
        return code;
    }
    code = validatePrice(item->unitPrice);
    if (code != RC_OK) {
        return code;
    }
    return validateDatePair(item->purchaseDate, item->expiryDate);
}

ResultCode parseIntStrict(const char *text, long *out)
{
    char *end = NULL;

    if (text == NULL || out == NULL) {
        return RC_ERR_NULL;
    }
    if (text[0] == '\0' || isspace((unsigned char)text[0])) {
        return RC_ERR_INVALID;
    }
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno != 0 || *end != '\0') {
        return RC_ERR_INVALID;
    }
    *out = value;
    return RC_OK;
}

ResultCode parseDoubleStrict(const char *text, double *out)
{
    char *end = NULL;

    if (text == NULL || out == NULL) {
        return RC_ERR_NULL;
    }
    if (text[0] == '\0' || isspace((unsigned char)text[0])) {
        return RC_ERR_INVALID;
    }
    errno = 0;
    double value = strtod(text, &end);
    if (errno != 0 || *end != '\0' || !isfinite(value)) {
        return RC_ERR_INVALID;
    }
    *out = value;
    return RC_OK;
}
