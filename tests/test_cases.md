# Test cases

## T04 – findProduct (recursive binary search)

`findProduct` searches a vector sorted by id (`sortProductsById` is called in `main` after `loadProducts`). It returns the index, or -1 if the list is empty or the id is not found.

| ID | Case | Data | Search id | Expected | Result |
|---|---|---|---|---|---|
| T04-01 | First id | data/sample | `products[0].id` | `0` | `0` |
| T04-02 | Last id | data/sample | last id | `7` | `7` |
| T04-03 | Id not found | data/sample, data/full | `P999` | `-1` | `-1` |
| T04-04 | Empty data | data/edge/empty | `P999` | `-1`, no crash | `-1` |

## T05 - Test cases (containsWord)

| ID | Text | Keyword | Expected | Actual | Pass? |
|----|------|---------|----------|--------|-------|
| T05-01 | giay tot | gia | false | false | Pass |
| T05-02 | chatbot rat hay | chat | false | false | Pass |
| T05-03 | chat qua | chat | true | true | Pass |
| T05-04 | HET HANG SIZE 43 THAT VONG | het hang | true | true | Pass |
| T05-05 | het hang size 42 | het hang | true | true | Pass |
| T05-06 | het hangg | het hang | false | false | Pass |
| T05-07 | phai doi lau o quay tinh tien | doi lau | true | true | Pass |
| T05-08 | phai doi lau o quay tinh tien | tinh tien | true | true | Pass |
| T05-09 | (empty text) | chat | false | false | Pass |
| T05-10 | giay gia tot | gia | true | — | Pending |
| T05-11 | qua chat | chat | true | — | Pending |
| T05-12 | het hang. | het hang | true | — | Pending |
| T05-13 | chat qua | (empty keyword) | false | — | Pending |
| T05-14 | ab | abc | false | — | Pending |
| T05-15 | cho minh xin them tui | cho | true | — | Pending |

Extra check on data/full: first id → `0`, last id → `42`.

How it was checked: `findProduct` is not called from `main` yet, so the results come from a temporary debug print that was removed before commit.
## T10 - printReport

| ID | Case | Data | Expected | Actual | Pass? |
|----|------|------|----------|--------|-------|
| T10-01 | Runs correctly on sample (TC01) | data/sample | Report matches section 6: 3/1/4, NPS = -12.5, 6 topics, 4 pain points | Matches section 6 | Pass |
| T10-02 | Empty data (TC05) | data/edge/empty | No crash, all percentages 0.00%, NPS 0.0 | No crash, NPS 0.0 | Pass |
| T10-03 | Topic with only positive feedback (TC06) | data/sample | PRICE (only F004, score 9) is in TOPIC BREAKDOWN but not in TOP PAIN POINTS | PRICE listed in the topic table only | Pass |
| T10-04 | Large data | data/full | No crash, ties keep table order, NPS = -7.0 for S001 | 25/3/29 of 57, NPS -7.0, no crash | Pass |
| T10-05 | Capitals in the comment (TC03, F047 of store S003) | data/full S003 | F047 is tagged STOCKOUT with symbol (-) | STOCKOUT lists F047(-) | Pass |

## T06 – tagTopics

| ID | Comment | Expected topics | Actual | Pass? |
|----|---------|-----------------|--------|-------|
| T06-01 | phai doi lau o quay tinh tien (F002) | WAITING, CHECKOUT | WAITING, CHECKOUT | Pass |
| T06-02 | het hang size 42 den lan thu hai roi (F003) | STOCKOUT | STOCKOUT | Pass |
| T06-03 | cho thu giay hoi chat (F006) | STORE_ENV | STORE_ENV | Pass |
| T06-04 | HET HANG SIZE 43 THAT VONG (F047, capitals) | STOCKOUT | STOCKOUT | Pass |
| T06-05 | giay rat dep | (none) | (none) | Pass |
| T06-06 | chatbot rat hay | (none) | (none) | Pass |
| T06-07 | giay gia tot | PRICE | PRICE | Pass |
| T06-08 | doi lau xep hang qua (two keywords, one topic) | WAITING (once) | WAITING | Pass |
| T06-09 | tinh tien roi doi lau (table order, not text order) | WAITING, CHECKOUT | WAITING, CHECKOUT | Pass |
| T06-10 | (empty comment) | (none) | (none) | Pass |

## T08 – rankTopics

| ID | Input (feedback id: product, score, comment) | Expected | Actual | Pass? |
|----|----------------------------------------------|----------|--------|-------|
| T08-01 | `data/sample` (8 feedback, section 6 of the brief) | TOPIC BREAKDOWN: STOCKOUT 2 F003(-) F007(-); STAFF 2 F001(+) F005(-); CHECKOUT 2 F002(-) F008(+); WAITING 1 F002(-); PRICE 1 F004(+); STORE_ENV 1 F006(~) | same | Pass |
| T08-02 | `data/sample` | TOP PAIN POINTS: 1. STOCKOUT 2 (P003 x2); 2. WAITING 1 (P001); 3. STAFF 1 (P008); 4. CHECKOUT 1 (P001) | same | Pass |
| T08-03 | Empty feedback list (`data/edge/empty`) | both lists empty, no crash | same | Pass |
| T08-04 | F010: P001, 10, "khuyen mai gia tot" (only praise, like TC06) | PRICE is in the topic table, pain points are empty | same | Pass |
| T08-05 | 4 detractors "het hang" with products -, P010, P002, P010 | STOCKOUT 4, products: P002, P010 x2 (general feedback skipped, sorted by id) | same | Pass |
| T08-06 | 3 detractors, one topic each: CHECKOUT, WAITING, STAFF (all 1) | tie keeps table order: WAITING, STAFF, CHECKOUT | same | Pass |
| T08-07 | 2 promoters "het hang" + 1 detractor "doi lau" | topic table: STOCKOUT 2, WAITING 1; pain points: WAITING 1 only | same | Pass |

How it was checked: `rankTopics` is not called from `main` yet (the report is T10). T08-01 and T08-02 were checked with a temporary debug print of the two lists on `data/sample` (removed before commit). T08-03 to T08-07 were checked by calling `rankTopics` on the given feedback in a small separate test.

## T09 - validFeedback and addFeedback (TC07)

All cases run on a copy of the data: `cp -r data/sample /tmp/t09/sample`, then `bin/p8 /tmp/t09/sample S001 --add`. "File unchanged" is checked with `wc -l`.

| ID | Case | Input (product, score, comment) | Expected | Actual | Pass? |
|----|------|---------------------------------|----------|--------|-------|
| T09-01 | Valid entry (TC07) | P003, 9, rat tot | Added; new line `F009,<now>,S001,P003,9,rat tot`; report shows 9 feedback | Added F009; report shows 9 feedback, NPS 0.0 | Pass |
| T09-02 | Uppercase comment | P003, 2, HET HANG SIZE 42 | Stored as `het hang size 42` | File line is `F010,2026-12-05 22:06,S001,P003,2,het hang size 42` | Pass |
| T09-03 | Comma in comment | P003, 9, xin chao, ban | Rejected, file unchanged | `Rejected: comment must not contain a comma`; file still 11 lines | Pass |
| T09-04 | Score 11 | P003, 11, ok | Rejected, file unchanged | `Rejected: score must be a number from 0 to 10`; file still 11 lines | Pass |
| T09-05 | Unknown product | P999, 5, ok | Rejected, file unchanged | `Rejected: unknown product P999`; file still 11 lines | Pass |
| T09-06 | File without final newline | -, 7, ok | New entry on its own line | F009 on its own line after F008 | Pass |
| T09-07 | Default store (no store_id) | `p8 /tmp/t09/sample --add`: P003, 9, rat tot | Added with store S001; report is for S001 and shows 9 feedback | Added F009 with S001; report shows 9 feedback | Pass |

## T11 – Required tests TC01-TC07 of the brief

How to run all of them: `bash tests/run_tests.sh` (from the repository root). The script builds `bin/p8`, runs each case and prints PASS or FAIL. `--add` is always run on a copy of the data, so the grading set is not changed. The expected report of TC01 is in `tests/expected/sample_report.txt` (section 6 of the brief; the first output line `Loaded ...` is skipped and spaces are ignored with `diff -w -B`).

| ID | Case | Input / command | Expected | Actual | Pass? |
|----|------|-----------------|----------|--------|-------|
| TC01 | Runs correctly on sample | `bin/p8 data/sample` | Report of section 6: Promoters 3 (37.50%), Passives 1 (12.50%), Detractors 4 (50.00%), NPS = -12.5, 6 topics, 4 pain points | `diff -w -B` with `tests/expected/sample_report.txt` is empty | Pass |
| TC02 | Word boundaries | Small folder made by the script with the comments `giay rat dep`, `chatbot rat hay`, `cho minh hoi them` | No topic for these three feedback, no PRICE and no STORE_ENV line | F003, F004 and F005 are in no topic line; no PRICE or STORE_ENV line | Pass |
| TC03a | Comment in capitals | `HET HANG SIZE 43 THAT VONG` (like F047), run with the script and on `data/full S003` | Tagged STOCKOUT | STOCKOUT lists the feedback with its symbol (F047 in `data/full`) | Pass |
| TC03b | Several topics | `phai doi lau o quay tinh tien` (like F002) | In WAITING and in CHECKOUT, counted once in each | F002(-) is in the WAITING line and in the CHECKOUT line | Pass |
| TC04a | Bad lines in `data/full` | `bin/p8 data/full` | 4 warnings with line numbers (products line 43: column count; feedback lines 124, 125, 126: score 11, score abc, unknown product P999), the program goes on | 4 Warning lines for products.csv and feedback.csv (T14 adds a 5th one for inventory.csv) | Pass |
| TC04b | `data/edge/dirty` | `bin/p8 data/edge/dirty` | A warning for every bad line, no crash | Warnings on cerr, report printed, exit code 0 | Pass |
| TC05 | Empty data | `bin/p8 data/edge/empty` | No crash, percentages 0.00%, NPS 0.0 (no division by 0) | `NPS = 0.00% - 0.00% = 0.0`, exit code 0 | Pass |
| TC06 | Topic with only positive feedback | `bin/p8 data/sample` | PRICE (only F004, score 9) is in TOPIC BREAKDOWN and not in TOP PAIN POINTS | `PRICE 1 F004(+)` appears once; the 4 pain points are STOCKOUT, WAITING, STAFF, CHECKOUT | Pass |
| TC07a | `--add` valid | Copy of `data/sample`, `bin/p8 <copy> S001 --add`, answers `P003`, `9`, `rat tot` | New last line `F009,<current time>,S001,P003,9,rat tot`; report shows 9 feedback | Same; `(9 feedback)` in the report | Pass |
| TC07b | `--add` lowercase | Answers `P003`, `2`, `HET HANG SIZE 42` | Stored as `het hang size 42`, id F010 | Last line `F010,<time>,S001,P003,2,het hang size 42` | Pass |
| TC07c | `--add` comma | Answers `P003`, `9`, `xin chao, ban` | Rejected, file unchanged | `Rejected: comment must not contain a comma`; same number of lines | Pass |
| TC07d | `--add` score 11 | Answers `P003`, `11`, `ok` | Rejected, file unchanged | `Rejected: score must be a number from 0 to 10`; same number of lines | Pass |
| TC07e | `--add` unknown product | Answers `P999`, `5`, `ok` | Rejected, file unchanged | `Rejected: unknown product P999`; same number of lines | Pass |

## T14 – Stock cross-check (Extension)

How to run: `bash tests/run_tests_t14.sh` (small folders made in a temporary directory, no data folder is changed). The sample case (T14-09) is checked by TC01 of `bash tests/run_tests.sh`, whose expected file `tests/expected/sample_report.txt` now ends with the three STOCK CROSS-CHECK lines of section 6 of the brief.

| ID | Case | Input | Expected | Actual | Pass? |
|----|------|-------|----------|--------|-------|
| T14-01 | MATCH and NO MATCH | Two products with a STOCKOUT detractor; inventory: P001 stock 0, P002 stock 7 | `P001 Shoe A - stock = 0 -> MATCH`, `P002 Shoe B - stock = 7 -> NO MATCH`, `=> 1/2 products ...`, STOCKOUT is first so the sentence says the top pain point is only partly confirmed | Same | Pass |
| T14-02 | Rows of another store | Inventory has rows for S002 only, report of S001 | `no inventory row -> NO MATCH` for both products, `=> 0/2 ...` | Same | Pass |
| T14-03 | No `inventory.csv` | Same data without the file | Cross-check skipped, report printed, exit code 0 | Same | Pass |
| T14-04 | Bad lines in `inventory.csv` | Lines `S001,P002` (2 columns) and `S001,P002,abc` (stock not a number) | 2 warnings (lines 3 and 4), valid lines kept | Same | Pass |
| T14-05 | STOCKOUT is not the top pain point | WAITING has 2 detractors, STOCKOUT has 1 | `=> 1/1 products reported out of stock have stock = 0.` (no top pain point sentence) | Same | Pass |
| T14-06 | No detractor complaint about stock | A promoter says `het hang`; a detractor on general feedback (`-`) says `het hang` | No STOCK CROSS-CHECK section, exit code 0 | Same | Pass |
| T14-07 | Empty data with an inventory file | Header-only files | No crash, no section | Same | Pass |
| T14-08 | Invalid line in `data/full/inventory.csv` | `bin/p8 data/full` (the file has the line `S003,P010,-2`, a negative stock) | The line is skipped with one `Warning ... inventory.csv line N: invalid inventory line -> skipped` per invalid line, the program goes on | One warning for the one invalid line; the 4 warnings of `products.csv` and `feedback.csv` (TC04) are unchanged | Pass |
| T14-09 | `data/sample` (section 6 of the brief) | `bin/p8 data/sample` | Ends with `STOCK CROSS-CHECK (STOCKOUT, inventory.csv S001)`, `P003 Nike Vomero 18 - stock = 0 -> MATCH`, `=> 1/1 products reported out of stock have stock = 0; the top pain point matches the stock data.` | TC01 of `tests/run_tests.sh` is PASS with the extended expected file | Pass |
