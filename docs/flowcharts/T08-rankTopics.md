# T08 – rankTopics (rank topics and pain points)

Owner: Sanh Thành · Reviewer: Bảo Nam

## Flowchart

![rankTopics flowchart](T08-rankTopics.png)

*Flowchart drawn with Graphviz from [`T08-rankTopics.dot`](T08-rankTopics.dot). Regenerate with `dot -Tpng -Gdpi=150 T08-rankTopics.dot -o T08-rankTopics.png`.*

## Pseudocode

```
STRUCT TopicEntry:    feedbackId, symbol
STRUCT ProductCount:  productId, count
STRUCT TopicStat:     name, entries (list of TopicEntry), detractorCount, products (list of ProductCount)

FUNCTION groupSymbol(score) -> char
    group <- npsGroup(score)
    IF group = Promoter THEN RETURN '+'
    IF group = Passive  THEN RETURN '~'
    RETURN '-'

FUNCTION addProduct(products, productId)
    FOR each item in products:
        IF item.productId = productId THEN item.count <- item.count + 1; RETURN
    add (productId, 1) to products

FUNCTION sortProductCounts(list)            // bubble sort, ascending by productId
    FOR i <- 0 TO n - 2:
        FOR j <- 0 TO n - 2 - i:
            IF list[j].productId > list[j+1].productId THEN swap list[j], list[j+1]

FUNCTION bubbleSortTopics(list, detractorsOnly)   // descending
    value(x) <- x.detractorCount IF detractorsOnly ELSE number of entries of x
    FOR i <- 0 TO n - 2:
        FOR j <- 0 TO n - 2 - i:
            IF value(list[j]) < value(list[j+1]) THEN swap list[j], list[j+1]   // strictly smaller: ties keep their order

FUNCTION rankTopics(feedbacks, topics) -> topicTable, painPoints
    stats <- one TopicStat per topic, in table order, detractorCount = 0
    FOR each feedback f:
        tags   <- tagTopics(f.comment, topics)
        symbol <- groupSymbol(f.score)
        FOR each tag in tags:
            s <- the stat whose name = tag
            add (f.id, symbol) to s.entries
            IF symbol = '-' THEN
                s.detractorCount <- s.detractorCount + 1
                IF f.productId != "-" THEN addProduct(s.products, f.productId)
    topicTable <- empty;  painPoints <- empty
    FOR each stat s in table order:
        sortProductCounts(s.products)
        IF s.entries is not empty   THEN add s to topicTable
        IF s.detractorCount > 0     THEN add s to painPoints
    bubbleSortTopics(topicTable, false)    // by number of entries
    bubbleSortTopics(painPoints, true)     // by detractors only
    RETURN topicTable, painPoints
```

## Notes
- No printing inside the function: `printReport` (T10) prints the two lists.
- Ties keep the order of the topic table because both lists are built in table order and the bubble sort swaps only when the left value is strictly smaller (so it is stable).
- A topic with only praise (e.g. PRICE) is in `topicTable` but not in `painPoints`.
- General feedback (`productId = "-"`) still counts for the topic but is not added to the product list.
- Products of a pain point come out sorted by product id with a count; the report writes `P003 x2` when count > 1 and `P001` when count = 1.
- Empty data: both lists are empty, nothing is ranked, no crash.
- `topicTable` only contains topics that have at least one feedback entry.
