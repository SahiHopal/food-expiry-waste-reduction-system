#ifndef INVENTORY_H
#define INVENTORY_H

#include "food_item.h"
#include "status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_ITEMS 200

typedef enum {
    DISPOSE_CONSUMED = 0,
    DISPOSE_WASTED
} DisposalReason;

/* Stock list plus running totals used for waste analysis. */
typedef struct {
    FoodItem items[MAX_ITEMS];
    int count;
    int consumedUnits;
    int wastedUnits;
    double consumedValue;
    double wastedValue;
} Inventory;

void initInventory(Inventory *inventory);
/* Validates and appends an item. Rejects duplicates and a full inventory. */
ResultCode addItem(Inventory *inventory, const FoodItem *item);
/* Returns the index of the item with this ID, or -1 when not found. */
int findItemIndexById(const Inventory *inventory, const char *id);
/* Removes 'quantity' units, recording them as consumed or wasted. */
ResultCode removeQuantity(Inventory *inventory, const char *id, int quantity,
                          DisposalReason reason);
long daysUntilExpiry(const FoodItem *item, Date today);
ResultCode determineStatus(const FoodItem *item, Date today, FoodStatus *status);
/* Sorts so that the earliest expiry date comes first. */
void sortByExpiry(Inventory *inventory);
/* Moves every expired item to the wasted totals. */
ResultCode discardExpiredItems(Inventory *inventory, Date today, int *removedCount);

#ifdef __cplusplus
}
#endif

#endif
