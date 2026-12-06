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