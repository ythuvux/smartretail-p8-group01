# Architecture - P8 Feedback Logger & Experience Monitor

## 1. Purpose

The program reads customer feedback, computes NPS, tags each comment with topics, ranks the pain points and prints an experience report for one store. It only listens to and classifies feedback; it does not compute orders. With `--add` it appends one new feedback entry to `feedback.csv` before printing the report.

After the report, an extension (stock cross-check) compares the out-of-stock complaints with `inventory.csv`.

Command: `p8 <data_folder> [store_id] [--add]` (default `store_id` = `S001`).

Examples: `p8 data/sample`, `p8 data/sample S001 --add`.

## 2. Data flow

1. Read `products.csv` and `feedback.csv` (`loadProducts`, `loadFeedback`).
2. Sort products by id (`sortProductsById`) so that binary search (`findProduct`) works.
3. With `--add`: ask for the new entry, validate it and append it to `feedback.csv` (`askAndAddFeedback`, which uses `validFeedback`, `nextFeedbackId`, `currentTimestamp` and `addFeedback`). This happens before the report, so the new entry is part of it.
4. Keep only the feedback of the chosen store.
5. Put each score into a group and compute NPS (`npsGroup`).
6. Tag each comment with topics (`tagTopics`, which uses `containsWord`).
7. Rank topics and pain points (`rankTopics`).
8. Print the report (`printReport`).
9. Extension: `printStockCrossCheck` reads `inventory.csv` (`loadInventory`) and checks each product of the STOCKOUT pain point (`crossCheckStock`, `findStock`). It runs after the report is printed.

The new entry of `--add` gets the next feedback id and the current time of the computer (`currentTimestamp`, standard time library).

## 3. Data structures

| Struct | Fields |
|--------|--------|
| Product | id, name, category, brand, price, rating |
| Feedback | id, timestamp, storeId, productId, score, comment |
| Topic | name, keywords |
| TopicEntry | feedbackId, symbol |
| ProductCount | productId, count |
| TopicStat | name, entries, detractorCount, products |
| InventoryItem | storeId, productId, stock |
| StockCheck | productId, name, found, stock, match |

All records are structs stored in `vector`. Only sessions 1-7 are used: functions, struct, vector, strings, file reading, hand-written sorting and searching.

## 4. Business rules

NPS groups (checked with `if / else if`):

| Group | Score | Symbol |
|-------|-------|--------|
| Promoter | 9-10 | + |
| Passive | 7-8 | ~ |
| Detractor | 0-6 | - |

NPS = % Promoter - % Detractor.

Topics and keywords (checked in this order, names and keywords exactly as in the brief):

| Topic | Keywords |
|-------|----------|
| STOCKOUT | het hang, khong con size |
| WAITING | doi lau, xep hang |
| STAFF | nhan vien, tu van |
| PRICE | khuyen mai, gia tot |
| STORE_ENV | chat, sach se, ban |
| CHECKOUT | thanh toan, tinh tien |

- A keyword matches only as a whole word (no letters attached on either side) and matching is case-insensitive.
- One feedback entry can belong to several topics; each topic is counted at most once per entry.
- Topic table: entry count descending, ties keep the order above.
- Pain points: only Detractor entries, sorted descending, ties keep the topic table order; each pain point lists the products mentioned (sorted by product id, general feedback `-` skipped).

Stock cross-check (extension):

- MATCH: the inventory row of the chosen store has `stock = 0`.
- NO MATCH: stock above 0, or no inventory row for that store.
- Only products in the STOCKOUT pain point are checked (general feedback `-` has no product).
- If a store and product appear twice in `inventory.csv`, the first row is used.

## 5. Modules and functions

| Task | Functions | Owner | Role |
|------|-----------|-------|------|
| T03 | `Product`, `Feedback`, `loadProducts`, `loadFeedback` | Bảo Nam | Structs, read CSV, skip bad lines with a warning on cerr |
| T04 | `sortProductsById`, `findProduct` | Sanh Thành | Selection sort and recursive binary search by product id |
| T05 | `toLower`, `containsWord` | Bảo Nam | Case-insensitive whole-word keyword match |
| T06 | `tagTopics` | Sanh Thành | Tag each comment with topics |
| T07 | `npsGroup`, percentages, NPS | Yến Thư | Grouping and NPS calculation |
| T08 | `rankTopics` | Sanh Thành | Bubble sort of topics and pain points |
| T09 | `validFeedback`, `nextFeedbackId`, `addFeedback`, `askAndAddFeedback`, `currentTimestamp`, `endsWithNewline` | Yến Thư | Ask for, validate and append a new entry (next id, current time, newline check) |
| T10 | `printReport` | Bảo Nam | Print the full report |
| T14 | `InventoryItem`, `StockCheck`, `parseStock`, `loadInventory`, `findStock`, `crossCheckStock`, `printStockCrossCheck` | Sanh Thành | Extension: compare STOCKOUT complaints with `inventory.csv` |

## 6. Call order in main

1. `loadProducts`, then `sortProductsById`.
2. `loadFeedback` (uses `productExists` to check product codes).
3. If `--add`: `askAndAddFeedback` (uses `validFeedback`, which calls `findProduct`, then `nextFeedbackId`, `currentTimestamp` and `addFeedback`).
4. `printReport` (uses `npsGroup`, `tagTopics`, `rankTopics`).
5. `printStockCrossCheck` (uses `loadInventory`, `rankTopics`, `crossCheckStock`, `findStock`, `findProduct`).

## 7. Error handling

- Invalid line (score outside 0-10 or not a number, unknown product code, wrong column count): skip the line and print a warning with the line number to cerr. The program does not stop.
- Missing file: print a clear error message, no crash.
- Empty data: NPS is 0.0, no division by zero.
- `--add`: a rejected entry (score outside 0-10, comma in the comment, unknown product) prints the reason and leaves the file unchanged.
- `inventory.csv` is optional: if it is missing, the cross-check is skipped and the report is unchanged.
- Invalid inventory line (wrong column count, stock not a number): skip it and print a warning with the line number to cerr.
- No STOCKOUT detractor complaint: nothing is printed.

## 8. Where each session appears in the code

| Session | Where |
|---------|-------|
| 1 | Pseudocode and flowcharts in `docs/flowcharts/` |
| 2 | `fixed` + `setprecision` for percentages and NPS |
| 3 | `if / else if` in `npsGroup`, boundaries 6/7 and 8/9 |
| 4 | `ifstream` + `getline` in the loaders (`loadInventory` also uses `ifstream` and `getline`); `ofstream` with `ios::app` in `addFeedback` |
| 5 | Functions with `&` references; recursive `binarySearchById` |
| 6 | `vector<struct>`; own selection sort and bubble sort (no `std::sort`) |
| 7 | `struct` for every record; string processing (`find`, `tolower`, checking both sides) in `containsWord` |
