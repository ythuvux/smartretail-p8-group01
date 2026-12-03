# T09 - validFeedback and addFeedback

**Input (`--add`):** timestamp, product id, score and comment typed by the user.

**Output:** a new line appended to `feedback.csv`, or a rejection message and the file stays unchanged.

## Pseudocode

```
FUNCTION validFeedback(products, timestamp, productId, scoreText, comment) -> bool
    IF timestamp is empty OR contains ',' THEN reason <- "invalid timestamp"; RETURN false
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

FUNCTION addFeedback(path, storeId, timestamp, productId, score, comment, feedbacks) -> bool
    id <- nextFeedbackId(path)
    open path in append mode
    IF cannot open THEN print error; RETURN false
    write "id,timestamp,storeId,productId,score,comment" and a newline
    close the file
    add the new entry to feedbacks
    RETURN true
```

## Flowcharts

![validFeedback](T09-validFeedback.drawio.png)

![addFeedback](T09-addFeedback.drawio.png)