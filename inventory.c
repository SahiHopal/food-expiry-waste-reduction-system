#include "inventory.h"

#include <stdlib.h>
#include <string.h>

#include "validation.h"

static int compareByExpiry(const void *left, const void *right)
{
    const FoodItem *first = (const FoodItem *)left;
    const FoodItem *second = (const FoodItem *)right;
    int dateOrder = compareDates(first->expiryDate, second->expiryDate);

    if (dateOrder != 0) {
        return dateOrder;
    }
    return strcmp(first->id, second->id);
}

static void removeAtIndex(Inventory *inventory, int index)
{
    int itemsAfter = inventory->count - index - 1;

    if (itemsAfter > 0) {
        memmove(&inventory->items[index], &inventory->items[index + 1],
                (size_t)itemsAfter * sizeof(FoodItem));
    }
    inventory->count--;
}

static void recordDisposal(Inventory *inventory, const FoodItem *item, int quantity,
                           DisposalReason reason)
{
    double value = quantity * item->unitPrice;

    if (reason == DISPOSE_CONSUMED) {
        inventory->consumedUnits += quantity;
        inventory->consumedValue += value;
    } else {
        inventory->wastedUnits += quantity;
        inventory->wastedValue += value;
    }
}

void initInventory(Inventory *inventory)
{
    if (inventory != NULL) {
        memset(inventory, 0, sizeof(*inventory));
    }
}

ResultCode addItem(Inventory *inventory, const FoodItem *item)
{
    if (inventory == NULL || item == NULL) {
        return RC_ERR_NULL;
    }
    ResultCode code = validateFoodItem(item);
    if (code != RC_OK) {
        return code;
    }
    if (inventory->count >= MAX_ITEMS) {
        return RC_ERR_FULL;
    }
    if (findItemIndexById(inventory, item->id) >= 0) {
        return RC_ERR_DUPLICATE;
    }
    inventory->items[inventory->count] = *item;
    inventory->count++;
    return RC_OK;
}

int findItemIndexById(const Inventory *inventory, const char *id)
{
    if (inventory == NULL || id == NULL) {
        return -1;
    }
    for (int i = 0; i < inventory->count; i++) {
        if (strcmp(inventory->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

ResultCode removeQuantity(Inventory *inventory, const char *id, int quantity,
                          DisposalReason reason)
{
    if (inventory == NULL || id == NULL) {
        return RC_ERR_NULL;
    }
    if (reason != DISPOSE_CONSUMED && reason != DISPOSE_WASTED) {
        return RC_ERR_INVALID;
    }
    if (inventory->count == 0) {
        return RC_ERR_EMPTY;
    }
    int index = findItemIndexById(inventory, id);
    if (index < 0) {
        return RC_ERR_NOT_FOUND;
    }
    FoodItem *item = &inventory->items[index];
    if (quantity < MIN_QUANTITY || quantity > item->quantity) {
        return RC_ERR_INVALID;
    }

    recordDisposal(inventory, item, quantity, reason);
    item->quantity -= quantity;
    if (item->quantity == 0) {
        removeAtIndex(inventory, index);
    }
    return RC_OK;
}

long daysUntilExpiry(const FoodItem *item, Date today)
{
    if (item == NULL) {
        return 0;
    }
    return daysBetween(today, item->expiryDate);
}

ResultCode determineStatus(const FoodItem *item, Date today, FoodStatus *status)
{
    if (item == NULL || status == NULL) {
        return RC_ERR_NULL;
    }
    long daysLeft = daysUntilExpiry(item, today);

    if (daysLeft < 0) {
        *status = FOOD_EXPIRED;
    } else if (daysLeft <= EXPIRING_SOON_DAYS) {
        *status = FOOD_EXPIRING_SOON;
    } else {
        *status = FOOD_FRESH;
    }
    return RC_OK;
}

void sortByExpiry(Inventory *inventory)
{
    if (inventory == NULL || inventory->count < 2) {
        return;
    }
    qsort(inventory->items, (size_t)inventory->count, sizeof(FoodItem), compareByExpiry);
}

ResultCode discardExpiredItems(Inventory *inventory, Date today, int *removedCount)
{
    if (inventory == NULL || removedCount == NULL) {
        return RC_ERR_NULL;
    }
    *removedCount = 0;
    for (int i = inventory->count - 1; i >= 0; i--) {
        if (daysUntilExpiry(&inventory->items[i], today) < 0) {
            recordDisposal(inventory, &inventory->items[i], inventory->items[i].quantity,
                           DISPOSE_WASTED);
            removeAtIndex(inventory, i);
            (*removedCount)++;
        }
    }
    return RC_OK;
}
