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