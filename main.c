/*
 * Food Expiry and Waste Reduction System - application entry point.
 * Usage: food_waste_manager [data_file] [YYYY-MM-DD]
 * The optional date overrides "today" (useful for demos and testing).
 */
#include <stdio.h>
#include <stdlib.h>

#include "file_handler.h"
#include "inventory.h"
#include "ui.h"
#include "validation.h"

#define DEFAULT_DATA_FILE "data/inventory.txt"
#define ARG_DATA_FILE 1
#define ARG_TODAY 2

static ResultCode saveData(const char *path, const Inventory *inventory)
{
    ResultCode code = saveInventory(path, inventory);

    if (code != RC_OK) {
        printf("Could not save data: %s\n", resultMessage(code));
    }
    return code;
}

int main(int argc, char *argv[])
{
    static Inventory inventory;
    const char *dataFile = (argc > ARG_DATA_FILE) ? argv[ARG_DATA_FILE] : DEFAULT_DATA_FILE;
    Date today = getToday();
    int running = 1;

    if (argc > ARG_TODAY && parseDate(argv[ARG_TODAY], &today) != RC_OK) {
        printf("Invalid date '%s'. Use YYYY-MM-DD.\n", argv[ARG_TODAY]);
        return EXIT_FAILURE;
    }

    initInventory(&inventory);
    ResultCode code = loadInventory(dataFile, &inventory);
    if (code == RC_ERR_FILE_OPEN) {
        printf("No saved data found. Starting with an empty inventory.\n");
    } else if (code != RC_OK) {
        printf("Cannot load '%s': %s\n", dataFile, resultMessage(code));
        return EXIT_FAILURE;
    }

    while (running) {
        long choice = 0;
        char buffer[INPUT_BUFFER_SIZE];

        displayMenu();
        if (readLine("Choose an option: ", buffer, sizeof(buffer)) == RC_ERR_INPUT) {
            break;
        }
        if (parseIntStrict(buffer, &choice) != RC_OK) {
            printf("Please enter a number from %d to %d.\n", MENU_ADD_ITEM, MENU_EXIT);
            continue;
        }
        if (choice == MENU_EXIT) {
            running = 0;
        } else if (handleMenuChoice(&inventory, (int)choice, today)) {
            saveData(dataFile, &inventory);
        }
    }

    if (saveData(dataFile, &inventory) != RC_OK) {
        return EXIT_FAILURE;
    }
    printf("Goodbye!\n");
    return EXIT_SUCCESS;
}
