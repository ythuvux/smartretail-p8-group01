# smartretail-p8-group01

**Project P8 - Customer Feedback Logger & Experience Monitor**
Fundamentals of Programming (C++), MiiN-SmartRetail.

## 1. Team

| Name | GitHub |
|---|---|
| Yến Thư (team leader) | ythuvux |
| Bảo Nam | baoonammnguyenn |
| Sanh Thành | sthanh-1301 |

Lecturer: vvvanthe

## 2. Specification

**Input**
- `feedback.csv`: feedback_id, timestamp, store_id, product_id, nps_score, comment
- `products.csv`: product_id, name, category, brand, price, rating
- `inventory.csv` (Extension only): store_id, product_id, stock

**Processing**
- Skip invalid lines (score outside 0-10 or not a number, unknown product code) and print a warning with the line number to `cerr`.
- Classify each feedback: Promoter (9-10), Passive (7-8), Detractor (0-6). NPS = %Promoter - %Detractor.
- Tag each comment with topics (STOCKOUT, WAITING, STAFF, PRICE, STORE_ENV, CHECKOUT) by whole-word, case-insensitive keyword matching.
- Rank topics by number of feedback entries, and rank pain points using Detractor entries only.
- With `--add`: validate and append one new feedback entry to `feedback.csv`.

**Output**
- Experience report: group counts, percentages and IDs, NPS, topic breakdown, top pain points (and the stock cross-check for the Extension).

## 3. Build and run

```
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p8
bin/p8 data/sample
bin/p8 data/sample S001 --add
```

Usage: `p8 <data_folder> [store_id] [--add]` (default store_id = S001).

### Tests

```bash
bash tests/run_tests.sh        # TC01-TC07: 17 checks
bash tests/run_tests_t14.sh    # extension: build + 8 tests, 9 checks
```
Test cases are described in `tests/test_cases.md`; the expected report for
`data/sample` is `tests/expected/sample_report.txt`.

### Documentation

- `docs/architecture.md`: modules, structs, call order, error handling
- `docs/flowcharts/`: flowcharts of the main functions
- `docs/slides.pdf`: final presentation (10 pages)

## 4. Assumptions and limitations

- CSV fields contain no commas and no Vietnamese diacritics.
- The first line of each CSV file is a header.
- Only C++ topics from sessions 1-7 are used (no classes, pointers, `std::sort`, map/set, lambdas).
- `feedback.csv` may or may not end with a newline; `addFeedback` writes one first if it is missing.
- With `--add` the timestamp is the machine's current local time (`YYYY-MM-DD HH:MM`) and the comment is stored in lowercase.
- `inventory.csv` is optional (Extension). Without it, or without an out-of-stock complaint from a detractor, no STOCK CROSS-CHECK is printed.
- A product is MATCH only when the inventory row of the chosen store has stock = 0; a row with more stock, or no row, is NO MATCH. An invalid inventory line (for example a negative stock) is skipped with a warning.

## 5. What this project does NOT do

P8 only listens to and classifies customer feedback. It does not compute orders, replenishment or any other topic that belongs to a different project brief.

## 6. Task assignment table

| ID | Task | Function / file | Assignee | Reviewer | Flowchart | PR |
|---|---|---|---|---|---|---|
| T01 | Repo skeleton | `.gitignore`, PR template | Yến Thư | Bảo Nam | not needed | #1, #3 |
| T02 | README and task table | `README.md` | Yến Thư | Sanh Thành | not needed | #2 |
| T03 | Structs, read CSV, skip bad lines | `loadFeedback()`, `loadProducts()` | Bảo Nam | Yến Thư | yes | #4 |
| T04 | Recursive binary search | `findProduct()` | Sanh Thành | Bảo Nam | yes | #6 |
| T05 | **Core function: whole-word match** | `toLower()`, `containsWord()` | Bảo Nam | Sanh Thành | yes | #8, #20 |
| T06 | Topic tagging | `tagTopics()` | Sanh Thành | Yến Thư | yes | #12 |
| T07 | Grouping and NPS | `npsGroup()`, NPS calculation | Yến Thư | Bảo Nam | yes | #5 |
| T08 | Rank topics and pain points | `rankTopics()` | Sanh Thành | Bảo Nam | yes | #14 |
| T09 | Validate and add feedback | `validFeedback()`, `addFeedback()` | Yến Thư | Sanh Thành | yes | #11 |
| T10 | Print report | `printReport()` | Bảo Nam | Yến Thư | yes | #10 |
| T11 | Test cases TC01-TC07 | `tests/` | Sanh Thành | Yến Thư | not needed | #15 |
| T12 | Architecture | `docs/architecture.md` | Bảo Nam | Sanh Thành | not needed | #9, #17 |
| T13 | Slides | `docs/slides.pdf` | Yến Thư | Bảo Nam | not needed | #18 |
| T14 | Extension: stock cross-check (optional) | `inventory.csv` | Sanh Thành | Yến Thư | yes | #16 |
| T15 | Tag `final` | `git tag final` | Yến Thư | none | not needed | none |

The core function (`containsWord`) is done by **Bảo Nam** (T05).

## 7. AI use and references

- Claude (Anthropic): used to explain the Git/GitHub workflow and to draft the repo skeleton, PR template, this README, and give suggestions when reviewing pull requests and checking test numbers. Every team member reviewed and understands the content.
- References: course briefs (P8 project brief, GitHub guide, submission guide).
