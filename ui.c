#include "ui.h"

#include <stdio.h>
#include <string.h>

#include "report.h"
#include "validation.h"

#define EXPIRING_REPORT_DAYS 7
#define REASON_CONSUMED 1
#define REASON_WASTED 2

typedef ResultCode (*TextValidator)(const char *);

static void printError(ResultCode code)
{
    printf("Error: %s\n", resultMessage(code));
}

ResultCode readLine(const char *prompt, char *buffer, size_t size)
{
    if (buffer == NULL || size < 2) {
        return RC_ERR_NULL;
    }
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return RC_ERR_INPUT;
    }
    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
        return RC_OK;
    }
    if (feof(stdin)) {
        return RC_OK; /* last line without newline */
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard the rest of an over-long line */
    }
    return RC_ERR_INVALID;
}

static ResultCode promptText(const char *prompt, char *buffer, size_t size,
                             TextValidator validator)
{
    for (;;) {
        ResultCode code = readLine(prompt, buffer, size);

        if (code == RC_ERR_INPUT) {
            return code;
        }
        if (code == RC_OK) {
            code = validator(buffer);
        }
        if (code == RC_OK) {
            return RC_OK;
        }
        printError(code);
    }
}

static ResultCode promptInt(const char *prompt, long minValue, long maxValue, long *out)
{
    char buffer[INPUT_BUFFER_SIZE];

    for (;;) {
        ResultCode code = readLine(prompt, buffer, sizeof(buffer));

        if (code == RC_ERR_INPUT) {
            return code;
        }
        if (code == RC_OK) {
            code = parseIntStrict(buffer, out);
        }
        if (code == RC_OK && (*out < minValue || *out > maxValue)) {
            code = RC_ERR_INVALID;
        }
        if (code == RC_OK) {
            return RC_OK;
        }
        printf("Enter a whole number from %ld to %ld.\n", minValue, maxValue);
    }
}

static ResultCode promptDouble(const char *prompt, double minValue, double maxValue,
                               double *out)
{
    char buffer[INPUT_BUFFER_SIZE];

    for (;;) {
        ResultCode code = readLine(prompt, buffer, sizeof(buffer));

        if (code == RC_ERR_INPUT) {
            return code;
        }
        if (code == RC_OK) {
            code = parseDoubleStrict(buffer, out);
        }
        if (code == RC_OK && (*out < minValue || *out > maxValue)) {
            code = RC_ERR_INVALID;
        }
        if (code == RC_OK) {
            return RC_OK;
        }
        printf("Enter a number from %.2f to %.2f.\n", minValue, maxValue);
    }
}

static ResultCode promptDate(const char *prompt, Date *out)
{
    char buffer[INPUT_BUFFER_SIZE];

    for (;;) {
        ResultCode code = readLine(prompt, buffer, sizeof(buffer));

        if (code == RC_ERR_INPUT) {
            return code;
        }
        if (code == RC_OK) {
            code = parseDate(buffer, out);
        }
        if (code == RC_OK) {
            return RC_OK;
        }
        printf("Enter a valid date as YYYY-MM-DD.\n");
    }
}

static void printItemDetails(const FoodItem *item, Date today)
{
    char purchase[DATE_TEXT_LEN];
    char expiry[DATE_TEXT_LEN];
    FoodStatus status = FOOD_FRESH;

    determineStatus(item, today, &status);
    formatDate(item->purchaseDate, purchase, sizeof(purchase));
    formatDate(item->expiryDate, expiry, sizeof(expiry));
    printf("ID: %s\nName: %s\nCategory: %s\nQuantity: %d\nUnit price: %.2f\n", item->id,
           item->name, categoryName(item->category), item->quantity, item->unitPrice);
    printf("Purchased: %s\nExpires: %s (%ld day(s) left)\nStatus: %s\n", purchase, expiry,
           daysUntilExpiry(item, today), statusName(status));
}

static bool handleAddItem(Inventory *inventory)
{
    FoodItem item;
    long number;

    memset(&item, 0, sizeof(item));
    if (promptText("Item ID (3-15 letters/digits/'-'): ", item.id, sizeof(item.id),
                   validateId) != RC_OK) {
        return false;
    }
    if (promptText("Name: ", item.name, sizeof(item.name), validateName) != RC_OK) {
        return false;
    }
    for (int i = 0; i < CAT_COUNT; i++) {
        printf("  %d. %s\n", i, categoryName((FoodCategory)i));
    }
    if (promptInt("Category number: ", 0, CAT_COUNT - 1, &number) != RC_OK) {
        return false;
    }
    item.category = (FoodCategory)number;
    if (promptInt("Quantity: ", MIN_QUANTITY, MAX_QUANTITY, &number) != RC_OK) {
        return false;
    }
    item.quantity = (int)number;
    if (promptDouble("Unit price: ", MIN_PRICE, MAX_PRICE, &item.unitPrice) != RC_OK) {
        return false;
    }
    if (promptDate("Purchase date (YYYY-MM-DD): ", &item.purchaseDate) != RC_OK ||
        promptDate("Expiry date (YYYY-MM-DD): ", &item.expiryDate) != RC_OK) {
        return false;
    }

    ResultCode code = addItem(inventory, &item);
    if (code != RC_OK) {
        printError(code);
        return false;
    }
    printf("Item added.\n");
    return true;
}

static void handleSearch(const Inventory *inventory, Date today)
{
    char id[INPUT_BUFFER_SIZE];

    if (readLine("Item ID to search: ", id, sizeof(id)) == RC_ERR_INPUT) {
        return;
    }
    int index = findItemIndexById(inventory, id);
    if (index < 0) {
        printError(RC_ERR_NOT_FOUND);
        return;
    }
    printItemDetails(&inventory->items[index], today);
}

static bool handleUseOrDiscard(Inventory *inventory, Date today)
{
    char id[INPUT_BUFFER_SIZE];
    long quantity;
    long reason;

    if (inventory->count == 0) {
        printError(RC_ERR_EMPTY);
        return false;
    }
    if (readLine("Item ID: ", id, sizeof(id)) == RC_ERR_INPUT) {
        return false;
    }
    int index = findItemIndexById(inventory, id);
    if (index < 0) {
        printError(RC_ERR_NOT_FOUND);
        return false;
    }
    printItemDetails(&inventory->items[index], today);
    if (promptInt("Quantity to remove: ", MIN_QUANTITY, inventory->items[index].quantity,
                  &quantity) != RC_OK) {
        return false;
    }
    if (promptInt("Reason (1 = consumed, 2 = wasted/thrown away): ", REASON_CONSUMED,
                  REASON_WASTED, &reason) != RC_OK) {
        return false;
    }
    ResultCode code = removeQuantity(inventory, id, (int)quantity,
                                     reason == REASON_CONSUMED ? DISPOSE_CONSUMED
                                                               : DISPOSE_WASTED);
    if (code != RC_OK) {
        printError(code);
        return false;
    }
    printf("Stock updated.\n");
    return true;
}

static bool handleDiscardExpired(Inventory *inventory, Date today)
{
    int removed = 0;
    ResultCode code = discardExpiredItems(inventory, today, &removed);

    if (code != RC_OK) {
        printError(code);
        return false;
    }
    printf("%d expired item(s) discarded and counted as waste.\n", removed);
    return removed > 0;
}

void displayMenu(void)
{
    printf("\n===== Food Expiry & Waste Reduction System =====\n");
    printf("%d. Add food item\n", MENU_ADD_ITEM);
    printf("%d. View stock (sorted by expiry)\n", MENU_VIEW_STOCK);
    printf("%d. Search item by ID\n", MENU_SEARCH_ITEM);
    printf("%d. Use or discard quantity\n", MENU_USE_OR_DISCARD);
    printf("%d. Items expiring in the next %d days\n", MENU_EXPIRING_REPORT,
           EXPIRING_REPORT_DAYS);
    printf("%d. Discard all expired items\n", MENU_DISCARD_EXPIRED);
    printf("%d. Waste report\n", MENU_WASTE_REPORT);
    printf("%d. Export full report to file\n", MENU_EXPORT_REPORT);
    printf("%d. Save and exit\n", MENU_EXIT);
}

bool handleMenuChoice(Inventory *inventory, int choice, Date today)
{
    StockSummary summary;
    ResultCode code;

    switch (choice) {
    case MENU_ADD_ITEM:
        return handleAddItem(inventory);
    case MENU_VIEW_STOCK:
        sortByExpiry(inventory);
        printStockTable(inventory, today, stdout);
        if (calculateStockSummary(inventory, today, &summary) == RC_OK) {
            printf("\n%d fresh, %d expiring soon, %d expired (at-risk value %.2f)\n",
                   summary.freshItems, summary.expiringSoonItems, summary.expiredItems,
                   summary.atRiskValue + summary.expiredValue);
        }
        return false;
    case MENU_SEARCH_ITEM:
        handleSearch(inventory, today);
        return false;
    case MENU_USE_OR_DISCARD:
        return handleUseOrDiscard(inventory, today);
    case MENU_EXPIRING_REPORT:
        sortByExpiry(inventory);
        printf("Items expiring within %d days - use these first:\n", EXPIRING_REPORT_DAYS);
        printExpiringReport(inventory, today, EXPIRING_REPORT_DAYS, stdout);
        return false;
    case MENU_DISCARD_EXPIRED:
        return handleDiscardExpired(inventory, today);
    case MENU_WASTE_REPORT:
        printWasteReport(inventory, stdout);
        return false;
    case MENU_EXPORT_REPORT:
        code = exportReportToFile(inventory, today, REPORT_FILE_PATH);
        if (code == RC_OK) {
            printf("Report written to %s\n", REPORT_FILE_PATH);
        } else {
            printError(code);
        }
        return false;
    default:
        printf("Unsupported menu choice.\n");
        return false;
    }
}
