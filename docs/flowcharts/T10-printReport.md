# T10 - printReport

Owner: Bảo Nam · Reviewer: Yến Thư

## Pseudocode
```
FUNCTION printReport(storeId, feedbacks)
    list <- feedbacks whose storeId equals storeId
    total <- number of entries in list

    FOR each entry in list:
        group <- npsGroup(entry.score)
        add entry.id to the Promoter, Passive or Detractor id list

    pPromoter  <- percent(number of Promoters, total)
    pDetractor <- percent(number of Detractors, total)
    nps <- pPromoter - pDetractor

    print header with storeId and total
    print the three group lines: count, percentage, ids
    print "NPS = pPromoter - pDetractor = nps"

    FOR each entry in list:
        group <- npsGroup(entry.score)
        FOR each topic name in tagTopics(entry.comment):
            counts[topic] <- counts[topic] + 1
            add entry.id + "(" + symbol of group + ")" to topicIds[topic]
            IF group = Detractor THEN
                painCounts[topic] <- painCounts[topic] + 1
                IF entry.productId != "-" THEN add entry.productId to painProducts[topic]

    order <- rankTopics(counts)
    print TOPIC BREAKDOWN: for each topic in order with counts > 0:
        name, count, ids with symbols

    painOrder <- rankTopics(painCounts)
    print TOP PAIN POINTS: for each topic in painOrder with painCounts > 0:
        rank, name, count, products sorted by product_id ("xN" when N > 1)

FUNCTION percent(part, total)
    IF total = 0 THEN RETURN 0
    RETURN 100.0 * part / total
```

## Flowchart
![printReport flowchart](T10-printReport.png)

## Notes
- Percentages and NPS are printed with `fixed` + `setprecision` (2 decimals for percentages, 1 decimal for NPS).
- Division by zero is avoided: with no feedback every percentage and the NPS are 0.
- Symbols: `+` Promoter, `~` Passive, `-` Detractor.
- A topic with no feedback is not printed in the topic table; a topic with only Promoter/Passive feedback appears in TOPIC BREAKDOWN but not in TOP PAIN POINTS.
- Ties keep the topic table order because `rankTopics` only swaps when a count is strictly smaller.
