# T05 - containsWord (whole-word keyword match)

Owner: Bảo Nam · Reviewer: Sanh Thành

## Pseudocode
```
FUNCTION toLower(s) -> string
    result <- copy of s
    FOR each character c in result:
        c <- lowercase of c
    RETURN result

FUNCTION isLetter(c) -> bool
    RETURN c is between 'a' and 'z' OR between 'A' and 'Z'

FUNCTION containsWord(text, keyword) -> bool
    t <- toLower(text)
    k <- toLower(keyword)
    IF k is empty THEN RETURN false
    pos <- position of first k in t (or NOT_FOUND)
    WHILE pos != NOT_FOUND:
        leftOk  <- (pos = 0) OR t[pos - 1] is not a letter
        end     <- pos + length of k
        rightOk <- (end >= length of t) OR t[end] is not a letter
        IF leftOk AND rightOk THEN RETURN true
        pos <- position of next k in t, starting from pos + 1
    RETURN false
```
## Flowchart
![containsWord flowchart](T05-containsWord.png)