#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include <stddef.h>

#include "date_utils.h"
#include "inventory.h"
#include "status.h"

#ifdef __cplusplus
extern "C" {
#endif

#define INPUT_BUFFER_SIZE 128
#define REPORT_FILE_PATH "data/report.txt"

typedef enum {
    MENU_ADD_ITEM = 1,
    MENU_VIEW_STOCK,
    MENU_SEARCH_ITEM,
    MENU_USE_OR_DISCARD,
    MENU_EXPIRING_REPORT,
    MENU_DISCARD_EXPIRED,
    MENU_WASTE_REPORT,
    MENU_EXPORT_REPORT,
    MENU_EXIT
} MenuChoice;

/* Safe line input: strips the newline, rejects over-long lines. */
ResultCode readLine(const char *prompt, char *buffer, size_t size);
void displayMenu(void);
/* Runs one menu action. Returns true when stored data was changed. */
bool handleMenuChoice(Inventory *inventory, int choice, Date today);

#ifdef __cplusplus
}
#endif

#endif
