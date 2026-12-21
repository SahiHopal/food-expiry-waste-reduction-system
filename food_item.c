#include "food_item.h"

#include <stddef.h>

static const char *const CATEGORY_NAMES[CAT_COUNT] = {
    "Dairy", "Meat", "Vegetable", "Fruit", "Bakery", "Beverage", "Packaged", "Other"
};

static const char *const STATUS_NAMES[] = {"Fresh", "Expiring soon", "Expired"};

const char *categoryName(FoodCategory category)
{
    if ((int)category < 0 || (int)category >= CAT_COUNT) {
        return "Unknown";
    }
    return CATEGORY_NAMES[category];
}

const char *statusName(FoodStatus status)
{
    if ((int)status < FOOD_FRESH || (int)status > FOOD_EXPIRED) {
        return "Unknown";
    }
    return STATUS_NAMES[status];
}

double calculateItemValue(const FoodItem *item)
{
    if (item == NULL) {
        return 0.0;
    }
    return item->quantity * item->unitPrice;
}
