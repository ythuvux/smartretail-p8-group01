# T14 – Stock cross-check (Extension)

Owner: Sanh Thành · Reviewer: Yến Thư

## Flowchart

![stock cross-check flowchart](T14-stockCrossCheck.png)

*Flowchart drawn with Graphviz from [`T14-stockCrossCheck.dot`](T14-stockCrossCheck.dot). Regenerate with `dot -Tpng -Gdpi=150 T14-stockCrossCheck.dot -o T14-stockCrossCheck.png`.*

## Pseudocode

```
STRUCT InventoryItem: storeId, productId, stock
STRUCT StockCheck:    productId, name, found, stock, match

FUNCTION loadInventory(path, items) -> bool
    IF the file cannot be opened THEN RETURN false          // the extension is optional
    skip the header line
    FOR each line (line number n):
        IF the line does not have 3 columns OR stock is not a number THEN
            print "Warning path line n: invalid inventory line -> skipped"; CONTINUE
        add (storeId, productId, stock) to items
    RETURN true

FUNCTION findStock(items, storeId, productId) -> found, stock
    FOR each item in items:
        IF item.storeId = storeId AND item.productId = productId THEN RETURN found, item.stock
    RETURN not found

FUNCTION crossCheckStock(painPoints, inventory, products, storeId) -> checks, stockoutIsTop
    checks <- empty;  stockoutIsTop <- false
    FOR k <- 0 TO number of painPoints - 1:
        IF painPoints[k].name = "STOCKOUT" THEN
            stockoutIsTop <- (k = 0)
            FOR each product p of painPoints[k]:
                name  <- name of p found with findProduct (binary search, T04)
                found, stock <- findStock(inventory, storeId, p.productId)
                match <- found AND stock = 0
                add (p.productId, name, found, stock, match) to checks
    RETURN checks, stockoutIsTop

FUNCTION printStockCrossCheck(inventoryPath, storeId, products, feedbacks)
    IF NOT loadInventory(inventoryPath, inventory) THEN RETURN
    list <- feedbacks of storeId
    rankTopics(list, topics, topicTable, painPoints)             // T08
    checks, stockoutIsTop <- crossCheckStock(painPoints, inventory, products, storeId)
    IF checks is empty THEN RETURN
    print "STOCK CROSS-CHECK (STOCKOUT, inventory.csv storeId)"
    matches <- 0
    FOR each check:
        print productId, name, "- stock = ..." (or "no inventory row"), then "-> MATCH" or "-> NO MATCH"
        IF check.match THEN matches <- matches + 1
    print "=> matches/number of checks products reported out of stock have stock = 0"
    IF stockoutIsTop AND matches = number of checks THEN print "; the top pain point matches the stock data."
    ELSE IF stockoutIsTop THEN print "; the top pain point is only partly confirmed by the stock data."
    ELSE print "."
```

## Notes
- A product is checked when it is in the STOCKOUT pain point: a detractor complained about it. General feedback (`-`) has no product, so it is never checked.
- MATCH means the inventory row of the chosen store has `stock = 0`. A product with stock above 0, or with no inventory row for that store, is NO MATCH.
- Without `inventory.csv`, or when no product has an out-of-stock complaint, nothing is printed and the report is the same as without the extension.
- If a store and product pair appears twice in `inventory.csv`, the first row is used.
