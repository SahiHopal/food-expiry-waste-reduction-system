#ifndef REPORT_H
#define REPORT_H

#include <stdio.h>

#include "inventory.h"
#include "status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WASTE_LOW_PERCENT 10.0
#define WASTE_HIGH_PERCENT 30.0

typedef struct {
    int totalItems;
    int freshItems;
    int expiringSoonItems;
    int expiredItems;
    double totalValue;
    double atRiskValue;  /* value of items expiring soon */
    double expiredValue; /* value of items already expired */
} StockSummary;

ResultCode calculateStockSummary(const Inventory *inventory, Date today,
                                 StockSummary *summary);
/* wasted units / (consumed + wasted units) * 100; 0 when nothing recorded. */
double calculateWastePercentage(const Inventory *inventory);
const char *wasteRatingMessage(double wastePercent);

void printStockTable(const Inventory *inventory, Date today, FILE *out);
/* Prints items expiring within 'withinDays'; returns how many were printed. */
int printExpiringReport(const Inventory *inventory, Date today, int withinDays, FILE *out);
void printWasteReport(const Inventory *inventory, FILE *out);
ResultCode exportReportToFile(const Inventory *inventory, Date today, const char *path);

#ifdef __cplusplus
}
#endif

#endif
