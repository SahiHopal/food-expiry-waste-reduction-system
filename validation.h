#ifndef VALIDATION_H
#define VALIDATION_H

#include "food_item.h"
#include "status.h"

#ifdef __cplusplus
extern "C" {
#endif

ResultCode validateId(const char *id);
ResultCode validateName(const char *name);
ResultCode validateQuantity(int quantity);
ResultCode validatePrice(double price);
ResultCode validateCategory(int category);
/* Both dates must be real calendar dates and expiry >= purchase. */
ResultCode validateDatePair(Date purchaseDate, Date expiryDate);
/* Runs every field check on a complete record. */
ResultCode validateFoodItem(const FoodItem *item);

/* Strict number parsing: whole text must be a number, no spaces. */
ResultCode parseIntStrict(const char *text, long *out);
ResultCode parseDoubleStrict(const char *text, double *out);

#ifdef __cplusplus
}
#endif

#endif
