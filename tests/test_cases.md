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
