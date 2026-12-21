# Project Proposal - Food Expiry and Waste Reduction System

## 1. Student Information
| Field | Value |
|---|---|
| Name | <Your Name> |
| Roll number | <Roll No> |
| Division / Batch | <Div / Batch> |
| Project title | Food Expiry and Waste Reduction System |
| GitHub link | <https://github.com/your-username/food-expiry-waste-system> |

## 2. Engineering Scenario
**Domain:** Inventory and warehouse management / food and environmental sustainability.
Households, canteens, hostel mess halls, small grocery shops and cloud kitchens buy food in bulk.
Items reach their expiry date unnoticed and are thrown away, wasting money and food.
A software tool that tracks stock, flags items about to expire and measures waste helps users act early.

## 3. Problem Statement
- **Existing problem:** Expiry dates are tracked on paper or from memory, so food is forgotten and discarded.
- **Limitations:** No sorted view by expiry, no warnings, no waste statistics, easy to make mistakes.
- **Information to manage:** item ID, name, category, quantity, unit price, purchase date, expiry date, consumed and wasted totals.
- **Expected result:** An organised, persistent inventory with expiry alerts and a waste report.

## 4. Proposed Solution
A menu-driven C application that stores food items in a file, classifies each as Fresh, Expiring soon (<= 3 days) or Expired,
sorts stock by expiry, records consumption versus waste, and generates stock and waste reports (console and text file).

## 5. Target Users
| User | How they use the system |
|---|---|
| Household cook | Adds groceries, checks what to use first |
| Canteen / mess manager | Tracks bulk stock, discards expired items, reviews waste |
| Shop owner | Finds items to discount or sell first, reviews financial loss |

## 6. Scope
**In scope:** add item, view sorted stock, search by ID, consume/discard quantity, expiry-soon list,
discard all expired items, waste statistics, report export, file persistence, input validation, unit tests.

**Out of scope:** GUI, barcode scanning, networking/cloud sync, multi-user login, notifications, database.

## 7. Functional Requirements
- FR-01: The system shall add a new food item record.
- FR-02: The system shall validate item ID, name, category, quantity, price and dates.
- FR-03: The system shall reject duplicate item IDs.
- FR-04: The system shall search for an item by its ID.
- FR-05: The system shall determine the status (Fresh, Expiring soon, Expired) of each item for a given date.
- FR-06: The system shall display stock sorted by earliest expiry date.
- FR-07: The system shall remove a quantity of an item as consumed or wasted.
- FR-08: The system shall list items expiring within the next 7 days.
- FR-09: The system shall discard all expired items and count them as waste.
- FR-10: The system shall calculate waste percentage and the value of wasted food.
- FR-11: The system shall save data to and load data from a file.
- FR-12: The system shall export a full stock and waste report to a text file.
- FR-13: The system shall report errors without crashing for invalid input or invalid file content.

## 8. Non-Functional Requirements
Readable code with consistent naming and four-space indentation; modular design (no logic in `main.c`);
validation of all user and file input; consistent error codes; warning-free compilation with
`-Wall -Wextra -Wpedantic`; automated gTest unit tests via `make test`; Makefile build automation; README and design
documents; Git version control with meaningful commits.

## 9. Initial Modules
| Module | Responsibility |
|---|---|
| main | Initialise, load, menu loop, save, exit |
| ui | Menu display, safe input prompts, calls other modules |
| validation | Field validation and strict number parsing |
| date_utils | Calendar validation, date arithmetic, parsing/formatting |
| food_item | Item type, category/status names, item value |
| inventory | Add, find, remove, sort, status, discard expired |
| file_handler | Save and load the inventory file |
| report | Summaries, waste statistics, report output |
| status | Shared result codes and messages |

## 10. Architecture and Workflow
See `docs/architecture.md`.

## 11. Planned C Concepts
Functions (single responsibility); `struct` (`FoodItem`, `Inventory`, `Date`, `StockSummary`); `enum` (category, status, result codes,
menu); arrays with fixed limits; strings with bounded copies (`snprintf`); pointers for output parameters; `#define` constants;
file handling (`fopen/fgets/fprintf/fclose`); function pointers (input validators); `qsort` for sorting; no dynamic memory
because the capacity is a fixed, justified constant (`MAX_ITEMS`).
