# Food Expiry and Waste Reduction System

**Domain:** Inventory management / food sustainability  
**Language:** C11 (tests in C++17 with Google Test)

## Problem Statement
Food is often thrown away because nobody noticed it was about to expire. Paper lists and memory do not warn users,
sort by expiry or measure waste.

## Proposed Solution
A menu-driven program that stores food items in a file, labels each as **Fresh**, **Expiring soon** (within 3 days)
or **Expired**, lists what to use first, records consumption versus waste, and reports waste percentage and wasted value.

## Features
- Add, search and view food items (sorted by expiry date)
- Automatic status: Fresh / Expiring soon / Expired
- Use or discard part of an item (consumed vs wasted)
- Expiring-in-7-days list and "discard all expired"
- Waste percentage, wasted value and feedback message
- Report export to `data/report.txt`
- Persistent text-file storage with full validation

## Functional Requirements Summary
FR-01 to FR-13 in `docs/project_proposal.md`.

## Software Architecture
See `docs/architecture.md` and `docs/detailed_design.md`.

| Module | Responsibility |
|---|---|
| `main` | Start-up, load, menu loop, save, exit |
| `ui` | Menu and safe input prompts |
| `validation` | Field validation, strict number parsing |
| `date_utils` | Calendar validation and date arithmetic |
| `food_item` | Item types, names, item value |
| `inventory` | Add, find, remove, sort, status, discard expired |
| `file_handler` | Save/load data file |
| `report` | Summaries, waste statistics, report output |
| `status` | Shared result codes |

## Folder Structure
```
food-expiry-waste-system/
|-- src/        main.c, ui.c, validation.c, date_utils.c, food_item.c,
|               inventory.c, file_handler.c, report.c, status.c
|-- include/    matching .h files
|-- tests/      test_date_utils.cpp, test_validation.cpp, test_inventory.cpp,
|               test_report.cpp, test_file_handler.cpp
|-- data/       sample_data.txt
|-- docs/       project_proposal.md, detailed_design.md, architecture.md
|-- Makefile  README.md  .gitignore  LICENSE
```

## C Concepts Used
Functions, structures, enumerations, arrays, bounded strings, pointers (output parameters), constants,
function pointers (validators), `qsort`, file handling, status codes.

## Coding Standards Followed
Four-space indentation, one statement per line, meaningful verb-based function names, UPPER_CASE constants, header guards,
no magic numbers, return values checked, no unsafe input functions (`gets`, `scanf`), compiled with `-Wall -Wextra -Wpedantic` with zero warnings.

## Prerequisites
`gcc`, `g++`, `make`, Google Test.
- Ubuntu/Debian: `sudo apt install build-essential libgtest-dev`
- macOS: `brew install googletest`
- Windows: use WSL (Ubuntu) and the Ubuntu command above.

## Build, Run, Test
```bash
make all     # build build/food_waste_manager
make run     # run (copies data/sample_data.txt to data/inventory.txt on first run)
make test    # build and run gTest suite
make clean   # remove generated files
```
Optional arguments: `./build/food_waste_manager <data_file> <YYYY-MM-DD>` (second argument overrides today's date, handy for demos).
The sample data was made around 2026-12-20, so run `./build/food_waste_manager data/sample_data.txt 2026-12-20` to see all statuses.

## Sample Input
```
Choose an option: 5
```

## Sample Output
```
Items expiring within 7 days - use these first:
  Chicken Breast 500g (CHK-003) x3 - 1 day(s) left, value 13.50
  Full Cream Milk 1L (MLK-001) x4 - 2 day(s) left, value 4.80
  Whole Wheat Bread (BRD-006) x2 - 3 day(s) left, value 3.60
  Fresh Spinach (SPN-004) x5 - 4 day(s) left, value 5.50
```
```
Consumed: 12 units (value 45.50)
Wasted:   9 units (value 15.15)
Waste percentage: 42.9%
High: review purchase quantities and storage to reduce waste.
```

## Unit-Testing Summary
Google Test, 51 tests in 5 suites (dates, validation, inventory, report, file handling) covering positive, negative and boundary cases.
Tests are independent; the file tests create and delete a temporary file.

## Error-Handling Summary
Every function returns a `ResultCode`. Invalid input is re-prompted, a corrupt data file stops start-up with a message
(data is never overwritten), and all file operations are checked.

## Known Limitations
Maximum 200 items; no GUI; no notifications; item names cannot contain `|`; one data file per run.

## Future Enhancements
Dynamic storage, search by name, category filters, shopping-list suggestions, CSV export, reminders.

## Student Information
Name: `<Your Name>` | Roll No: `<Roll No>` | Division: `<Div/Batch>`

## GitHub Repository
`https://github.com/<your-username>/food-expiry-waste-system`
