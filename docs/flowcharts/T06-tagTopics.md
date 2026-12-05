# T06 – tagTopics (topic tagging)

Owner: Sanh Thành · Reviewer: Yến Thư

## Flowchart

![tagTopics flowchart](T06-tagTopics.png)

*Flowchart drawn with Graphviz from [`T06-tagTopics.dot`](T06-tagTopics.dot). Regenerate with `dot -Tpng -Gdpi=150 T06-tagTopics.dot -o T06-tagTopics.png`.*

## Pseudocode

```
STRUCT Topic: name, keywords (list of strings)

FUNCTION makeTopics() -> list of Topic
    RETURN the 6 topics of the brief, in this order:
        STOCKOUT  : "het hang", "khong con size"
        WAITING   : "doi lau", "xep hang"
        STAFF     : "nhan vien", "tu van"
        PRICE     : "khuyen mai", "gia tot"
        STORE_ENV : "chat", "sach se", "ban"
        CHECKOUT  : "thanh toan", "tinh tien"

FUNCTION tagTopics(comment, topics) -> list of topic names
    tags <- empty list
    FOR i <- 0 TO number of topics - 1:
        matched <- false
        j <- 0
        WHILE j < number of keywords of topic i AND NOT matched:
            IF containsWord(comment, keyword j of topic i) THEN matched <- true
            j <- j + 1
        IF matched THEN add name of topic i to tags      // at most once per topic
    RETURN tags
```

## Notes
- Matching is delegated to `containsWord` (T05): whole word, case-insensitive.
- One comment can get several topics (e.g. F002: WAITING and CHECKOUT).
- A topic is added once even if several of its keywords appear (the inner loop stops at the first match).
- Tags come out in the order of the topic table, not in the order they appear in the text.
- `makeTopics()` builds the table inside a function, so there is no global variable.
- A comment with no keyword returns an empty list.
