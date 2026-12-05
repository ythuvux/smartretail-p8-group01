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

    topics <- makeTopics()
    rankTopics(list, topics, topicTable, painPoints)     

    print TOPIC BREAKDOWN:
    FOR each stat in topicTable:
        print name, number of entries, then each entry as id + "(" + symbol + ")"

    print TOP PAIN POINTS:
    FOR each stat in painPoints:
        print rank, name, detractor count,
        products (already sorted by product_id, "xN" when N > 1, "-" if none)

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
- Topic tagging, counting and sorting are done by `rankTopics` (T08), which uses `tagTopics` (T06). A topic with no feedback is not in `topicTable`; a topic with only Promoter/Passive feedback is in `topicTable` but not in `painPoints`.
- Ties keep the topic table order because `rankTopics` only swaps when a count is strictly smaller.
