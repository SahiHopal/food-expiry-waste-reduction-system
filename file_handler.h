#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "inventory.h"
#include "status.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Text format, one record per line, fields separated by '|':
 *   STATS|consumedUnits|wastedUnits|consumedValue|wastedValue
 *   ID|NAME|CATEGORY_INDEX|QUANTITY|UNIT_PRICE|PURCHASE_DATE|EXPIRY_DATE
 */
ResultCode saveInventory(const char *path, const Inventory *inventory);
/* Loads into a temporary inventory; 'inventory' changes only on success. */
ResultCode loadInventory(const char *path, Inventory *inventory);

#ifdef __cplusplus
}
#endif

#endif
