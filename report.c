#include "report.h"

#include <stddef.h>

#define PERCENT_FACTOR 100.0

ResultCode calculateStockSummary(const Inventory *inventory, Date today,
                                 StockSummary *summary)
{
    if (inventory == NULL || summary == NULL) {
        return RC_ERR_NULL;
    }
    StockSummary result = {0, 0, 0, 0, 0.0, 0.0, 0.0};

    for (int i = 0; i < inventory->count; i++) {
        const FoodItem *item = &inventory->items[i];
        FoodStatus status;
        double value = calculateItemValue(item);

        if (determineStatus(item, today, &status) != RC_OK) {
            return RC_ERR_INVALID;
        }
        result.totalItems++;
        result.totalValue += value;
        if (status == FOOD_FRESH) {
            result.freshItems++;
        } else if (status == FOOD_EXPIRING_SOON) {
            result.expiringSoonItems++;
            result.atRiskValue += value;
        } else {
            result.expiredItems++;
            result.expiredValue += value;
        }
    }
    *summary = result;
    return RC_OK;
}

double calculateWastePercentage(const Inventory *inventory)
{
    if (inventory == NULL) {
        return 0.0;
    }
    int total = inventory->consumedUnits + inventory->wastedUnits;

    if (total <= 0) {
        return 0.0;
    }
    return (double)inventory->wastedUnits * PERCENT_FACTOR / total;
}

const char *wasteRatingMessage(double wastePercent)
{
    if (wastePercent < WASTE_LOW_PERCENT) {
        return "Excellent: very little food is being wasted.";
    }
    if (wastePercent < WASTE_HIGH_PERCENT) {
        return "Moderate: use items that expire soon first and buy smaller amounts.";
    }
    return "High: review purchase quantities and storage to reduce waste.";
}

void printStockTable(const Inventory *inventory, Date today, FILE *out)
{
    char expiry[DATE_TEXT_LEN];

    if (inventory == NULL || out == NULL) {
        return;
    }
    if (inventory->count == 0) {
        fprintf(out, "No items in stock.\n");
        return;
    }
    fprintf(out, "%-16s %-22s %-10s %5s %-10s %6s  %s\n", "ID", "Name", "Category",
            "Qty", "Expiry", "Days", "Status");
    for (int i = 0; i < inventory->count; i++) {
        const FoodItem *item = &inventory->items[i];
        FoodStatus status = FOOD_FRESH;

        determineStatus(item, today, &status);
        formatDate(item->expiryDate, expiry, sizeof(expiry));
        fprintf(out, "%-16s %-22.22s %-10s %5d %-10s %6ld  %s\n", item->id, item->name,
                categoryName(item->category), item->quantity, expiry,
                daysUntilExpiry(item, today), statusName(status));
    }
}

int printExpiringReport(const Inventory *inventory, Date today, int withinDays, FILE *out)
{
    int printed = 0;

    if (inventory == NULL || out == NULL) {
        return 0;
    }
    for (int i = 0; i < inventory->count; i++) {
        const FoodItem *item = &inventory->items[i];
        long daysLeft = daysUntilExpiry(item, today);

        if (daysLeft >= 0 && daysLeft <= withinDays) {
            fprintf(out, "  %s (%s) x%d - %ld day(s) left, value %.2f\n", item->name,
                    item->id, item->quantity, daysLeft, calculateItemValue(item));
            printed++;
        }
    }
    if (printed == 0) {
        fprintf(out, "  Nothing expires within %d day(s).\n", withinDays);
    }
    return printed;
}

void printWasteReport(const Inventory *inventory, FILE *out)
{
    if (inventory == NULL || out == NULL) {
        return;
    }
    double percent = calculateWastePercentage(inventory);

    fprintf(out, "Consumed: %d units (value %.2f)\n", inventory->consumedUnits,
            inventory->consumedValue);
    fprintf(out, "Wasted:   %d units (value %.2f)\n", inventory->wastedUnits,
            inventory->wastedValue);
    fprintf(out, "Waste percentage: %.1f%%\n", percent);
    fprintf(out, "%s\n", wasteRatingMessage(percent));
}

ResultCode exportReportToFile(const Inventory *inventory, Date today, const char *path)
{
    char todayText[DATE_TEXT_LEN];
    StockSummary summary;

    if (inventory == NULL || path == NULL) {
        return RC_ERR_NULL;
    }
    ResultCode code = calculateStockSummary(inventory, today, &summary);
    if (code != RC_OK) {
        return code;
    }
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return RC_ERR_FILE_OPEN;
    }
    formatDate(today, todayText, sizeof(todayText));
    fprintf(file, "FOOD EXPIRY REPORT - %s\n\n", todayText);
    printStockTable(inventory, today, file);
    fprintf(file, "\nSummary: %d item(s): %d fresh, %d expiring soon, %d expired\n",
            summary.totalItems, summary.freshItems, summary.expiringSoonItems,
            summary.expiredItems);
    fprintf(file, "Stock value %.2f, at risk %.2f, expired %.2f\n\n", summary.totalValue,
            summary.atRiskValue, summary.expiredValue);
    printWasteReport(inventory, file);

    if (ferror(file)) {
        code = RC_ERR_FILE_IO;
    }
    if (fclose(file) != 0 && code == RC_OK) {
        code = RC_ERR_FILE_IO;
    }
    return code;
}
