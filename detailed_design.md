# Detailed Software Design

## 1. Architecture
Layers: **UI** (`ui`) -> **business logic** (`inventory`, `report`) -> **validation** (`validation`, `date_utils`)
-> **storage** (`file_handler`). `main.c` only initialises, loads, loops over the menu, saves and exits.
Diagram: `docs/architecture.md`.

## 2. Module Design
| Module (src / header) | Purpose | Public functions | Depends on | Returns |
|---|---|---|---|---|
| status | Result codes | `resultMessage` | - | message text |
| date_utils | Date maths | `isLeapYear, daysInMonth, isValidDate, dateToDays, compareDates, daysBetween, parseDate, formatDate, getToday` | status | `ResultCode` / values |
| food_item | Item data and names | `categoryName, statusName, calculateItemValue` | date_utils | text / value |
| validation | Rules and strict parsing | `validateId, validateName, validateQuantity, validatePrice, validateCategory, validateDatePair, validateFoodItem, parseIntStrict, parseDoubleStrict` | food_item | `RC_OK, RC_ERR_NULL, RC_ERR_INVALID` |
| inventory | Stock operations | `initInventory, addItem, findItemIndexById, removeQuantity, daysUntilExpiry, determineStatus, sortByExpiry, discardExpiredItems` | validation | `RC_ERR_DUPLICATE, FULL, NOT_FOUND, EMPTY...` |
| file_handler | Persistence | `saveInventory, loadInventory` | inventory, validation | `RC_ERR_FILE_OPEN, FILE_IO, FILE_FORMAT` |
| report | Analysis and output | `calculateStockSummary, calculateWastePercentage, wasteRatingMessage, printStockTable, printExpiringReport, printWasteReport, exportReportToFile` | inventory | `ResultCode` |
| ui | Menu and prompts | `readLine, displayMenu, handleMenuChoice` | all above | `ResultCode` / bool |

## 3. Data Design (Data Dictionary)
| Item | C type | Valid range / size | Description | Validation rule |
|---|---|---|---|---|
| id | `char[16]` | 3-15 chars | Unique item ID | letters, digits, `-` only |
| name | `char[50]` | 1-49 chars | Food name | not blank, no `\|`, no control chars |
| category | `FoodCategory` | 0 - 7 | Dairy, Meat, Vegetable, Fruit, Bakery, Beverage, Packaged, Other | within enum range |
| quantity | `int` | 1 - 10000 | Units in stock | range check |
| unitPrice | `double` | 0.0 - 100000.0 | Price per unit | finite, in range |
| purchaseDate | `Date` | 1970-2200 | Date bought | real calendar date |
| expiryDate | `Date` | 1970-2200 | Best-before date | real date, >= purchase date |
| consumedUnits / wastedUnits | `int` | >= 0 | Running totals | non-negative on load |
| consumedValue / wastedValue | `double` | >= 0 | Money totals | non-negative on load |

Constants: `MAX_ITEMS 200`, `MAX_ID_LEN 16`, `MAX_NAME_LEN 50`, `EXPIRING_SOON_DAYS 3`, `WASTE_LOW_PERCENT 10`, `WASTE_HIGH_PERCENT 30`.
Relationships: `Inventory` owns an array of `FoodItem`; each item holds two `Date` values.

## 4. Key Function Specifications
| Function | Prototype | Pre / Post-conditions | Errors |
|---|---|---|---|
| addItem | `ResultCode addItem(Inventory*, const FoodItem*)` | Pre: pointers non-null. Post: item appended, `count+1` | NULL, INVALID, FULL, DUPLICATE |
| removeQuantity | `ResultCode removeQuantity(Inventory*, const char*, int, DisposalReason)` | Post: quantity reduced, totals updated, item deleted at 0 | NULL, INVALID, EMPTY, NOT_FOUND |
| determineStatus | `ResultCode determineStatus(const FoodItem*, Date, FoodStatus*)` | Expired if days < 0; soon if 0..3; else fresh | NULL |
| discardExpiredItems | `ResultCode discardExpiredItems(Inventory*, Date, int*)` | Post: expired items removed and counted wasted | NULL |
| sortByExpiry | `void sortByExpiry(Inventory*)` | Post: ascending expiry date, ties by ID | - |
| calculateWastePercentage | `double calculateWastePercentage(const Inventory*)` | wasted / (consumed + wasted) * 100, 0 if none | - |
| loadInventory | `ResultCode loadInventory(const char*, Inventory*)` | Post: inventory changed only on success | NULL, FILE_OPEN, FILE_IO, FILE_FORMAT |
| saveInventory | `ResultCode saveInventory(const char*, const Inventory*)` | Post: whole inventory written | NULL, FILE_OPEN, FILE_IO |
| validateId | `ResultCode validateId(const char*)` | 3-15 chars of letters/digits/`-` | NULL, INVALID |
| parseDate | `ResultCode parseDate(const char*, Date*)` | strict `YYYY-MM-DD`, real date | NULL, INVALID |

## 5. Input-Validation Plan
| Input | Rules |
|---|---|
| Menu choice | whole number 1-9, otherwise message and re-prompt |
| Integers | `strtol` with full-string check, range check, overflow check |
| Floating point | `strtod`, finite, 0 - 100000 |
| Text (name) | non-empty, not only spaces, max 49 chars, no `\|` |
| ID | 3-15 chars, allowed characters, unique |
| Category | 0-7 |
| Dates | `YYYY-MM-DD`, real calendar date, expiry >= purchase |
| Over-long line | rest of line discarded, input rejected |
| Duplicate / full | rejected with message |
| File data | every field re-validated; one bad line rejects the load |

## 6. File-Handling Plan
| File | Format | Content | Created | Read | Updated |
|---|---|---|---|---|---|
| `data/inventory.txt` | text, `\|` separated | `STATS` line + one line per item | first save (or copied from sample by `make run`) | at start-up | after every change and on exit |
| `data/sample_data.txt` | same | demo data | shipped with repo | copied by `make run` | never |
| `data/report.txt` | text | full report | on menu option 8 | - | overwritten each export |

Every `fopen`, `fprintf`, `fgets` (via `ferror`) and `fclose` result is checked. Load goes to a temporary inventory first.

## 7. Error-Handling Strategy
All functions return `ResultCode`; the UI converts them with `resultMessage()`. Covered: NULL arguments, invalid values,
duplicate and missing records, empty and full storage, file-open/IO failures, invalid file content. Return values are never ignored.
No dynamic memory is used, so there is no allocation failure.

## 8. Application Flow
```
START -> read args (file, optional date) -> initInventory -> loadInventory
  |-- FILE_OPEN: start empty      |-- other error: print message, exit
  v
LOOP: displayMenu -> readLine -> parseIntStrict
  invalid -> message -> LOOP
  9 -> save -> EXIT
  1-8 -> handleMenuChoice -> message
         changed? -> saveInventory -> LOOP
```

## 9. Unit-Test Plan
| Function | Positive | Negative | Boundary |
|---|---|---|---|
| validateId | `MLK-001` | `AB`, `AB C-1`, NULL | 3 and 15 chars OK, 16 rejected |
| validateQuantity | 5 | -5 | 0, 1, 10000, 10001 |
| validatePrice | 2.5 | -0.01 | 0.0, 100000, 100001 |
| parseDate | `2026-12-20` | `2026/12/20`, `2026-02-30` | leap day 2024-02-29 vs 2023-02-29 |
| daysBetween | 11 days in month | target earlier -> negative | same day = 0, leap day |
| addItem | valid item | duplicate, invalid, NULL | 200 items then FULL |
| removeQuantity | partial consume | too many, unknown ID, empty | full removal deletes item |
| determineStatus | fresh | expired | today, +3 (soon), +4 (fresh), -1 |
| sortByExpiry | 3 items ordered | - | - |
| discardExpiredItems | removes only expired | - | counts waste |
| calculateWastePercentage | 25% | NULL | no data = 0 |
| save/loadInventory | round trip | corrupt line, bad date, duplicate, missing file | empty file |
