# T04 – findProduct (recursive binary search)

Owner: Sanh Thành · Reviewer: Bảo Nam


## Pseudocode

```
sortProductsById(products):          // called in main after loadProducts
    for i = 0 to n - 2:
        minIndex = i
        for j = i + 1 to n - 1:
            if products[j].id < products[minIndex].id: minIndex = j
        if minIndex != i: swap products[i], products[minIndex]

findProduct(products, targetId):
    if products is empty: return -1
    return binarySearchById(products, targetId, 0, n - 1)

binarySearchById(products, targetId, left, right):
    if left > right: return -1                 // STOP: range empty, id not found
    mid = left + (right - left) / 2
    if products[mid].id == targetId: return mid  // found
    if targetId < products[mid].id:
        return binarySearchById(products, targetId, left, mid - 1)   // recursive branch 1: search left half
    return binarySearchById(products, targetId, mid + 1, right)      // recursive branch 2: search right half
```
## Flowchart
![findProduct flowchart](T04-findProduct.png)
## Notes
- Stop condition: `left > right` (also handles an empty list).
- Two recursive branches: left half `[left, mid - 1]` and right half `[mid + 1, right]`.
- Requires products sorted by id (string comparison), so `sortProductsById` runs first.