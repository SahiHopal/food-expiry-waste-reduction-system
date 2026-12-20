#ifndef FOOD_ITEM_H
#define FOOD_ITEM_H

#include "date_utils.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_ID_LEN 16        /* buffer size, 15 usable characters */
#define MIN_ID_CHARS 3
#define MAX_NAME_LEN 50      /* buffer size, 49 usable characters */
#define MIN_QUANTITY 1
#define MAX_QUANTITY 10000
#define MIN_PRICE 0.0
#define MAX_PRICE 100000.0
#define EXPIRING_SOON_DAYS 3 /* items expiring within this many days are "at risk" */

typedef enum {
    CAT_DAIRY = 0,
    CAT_MEAT,
    CAT_VEGETABLE,
    CAT_FRUIT,
    CAT_BAKERY,
    CAT_BEVERAGE,
    CAT_PACKAGED,
    CAT_OTHER,
    CAT_COUNT
} FoodCategory;

typedef enum {
    FOOD_FRESH = 0,
    FOOD_EXPIRING_SOON,
    FOOD_EXPIRED
} FoodStatus;

typedef struct {
    char id[MAX_ID_LEN];
    char name[MAX_NAME_LEN];
    FoodCategory category;
    int quantity;
    double unitPrice;
    Date purchaseDate;
    Date expiryDate;
} FoodItem;

const char *categoryName(FoodCategory category);
const char *statusName(FoodStatus status);
/* quantity * unitPrice; returns 0.0 for a NULL item. */
double calculateItemValue(const FoodItem *item);

#ifdef __cplusplus
}
#endif

#endif
