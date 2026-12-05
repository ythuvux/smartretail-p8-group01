# T09 - validFeedback and addFeedback

**Input (`--add`):** product id, score and comment typed by the user; the timestamp is the current time.

**Output:** a new line appended to `feedback.csv`, or a rejection message and the file stays unchanged.

## Pseudocode

```
FUNCTION validFeedback(products, productId, scoreText, comment) -> bool
    IF productId != "-" AND findProduct(products, productId) = -1 THEN
        reason <- "unknown product"; RETURN false
    IF NOT parseScore(scoreText, score) THEN
        reason <- "score must be a number from 0 to 10"; RETURN false
    IF comment contains ',' THEN reason <- "comment must not contain a comma"; RETURN false
    RETURN true

FUNCTION nextFeedbackId(path) -> string
    maxNumber <- 0
    skip the header line
    FOR each line in the file (including lines skipped when loading):
        number <- digits of the id before the first ','
        IF number > maxNumber THEN maxNumber <- number
    RETURN "F" + (maxNumber + 1) padded to 3 digits

FUNCTION addFeedback(path, storeId, productId, score, comment, feedbacks) -> bool
    id <- nextFeedbackId(path)
    timestamp <- current local time as "YYYY-MM-DD HH:MM"
    text <- toLower(comment)
    needNewline <- the file does not end with a newline
    open path in append mode
    IF cannot open THEN print error; RETURN false
    IF needNewline THEN write a newline
    write "id,timestamp,storeId,productId,score,text" and a newline
    close the file
    add the new entry to feedbacks
    RETURN true
```

## Flowcharts

![validFeedback](T09-validFeedback.drawio.png)

![addFeedback](T09-addFeedback.drawio.png)