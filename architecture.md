# Architecture Diagram

```mermaid
flowchart TD
    U[User] --> UI["ui.c<br/>menu + safe input"]
    M["main.c<br/>init, load, loop, save"] --> UI
    UI --> V["validation.c<br/>field rules, strict parsing"]
    UI --> INV["inventory.c<br/>add, find, remove, sort,<br/>status, discard expired"]
    UI --> REP["report.c<br/>summary, waste %, tables"]
    INV --> V
    INV --> FI["food_item.c<br/>names, item value"]
    INV --> DU["date_utils.c<br/>calendar maths"]
    M --> FH["file_handler.c<br/>save / load text file"]
    FH --> INV
    FH --> V
    FH <--> DF[("data/inventory.txt")]
    REP --> OUT[("data/report.txt<br/>+ console output")]
    ST["status.c<br/>ResultCode messages"] -.used by all.-> INV
```

Paste the Mermaid block into https://mermaid.live to export `architecture.png`.

## Workflow

```
Start -> parse arguments -> load data file -> show menu -> read choice
   -> validate -> call module -> show result/error -> save if data changed
   -> (repeat) -> Save and exit
```
