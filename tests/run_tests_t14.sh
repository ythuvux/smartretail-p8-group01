#!/bin/bash
# T14 (Extension) - tests of the stock cross-check (STOCKOUT against inventory.csv).
# Run it from the repository root:   bash tests/run_tests_t14.sh
# It uses small folders made in a temporary directory, so no data folder is changed.

pass=0
fail=0
tmp=$(mktemp -d)

result() {   # result ok|fail "name"
    if [ "$1" = "ok" ]; then
        echo "PASS  $2"
        pass=$((pass + 1))
    else
        echo "FAIL  $2"
        fail=$((fail + 1))
    fi
}

echo "== Build =="
mkdir -p bin
g++ -std=c++17 -Wall -Wextra -o bin/p8 src/main.cpp 2> "$tmp/build.log"
if [ $? -eq 0 ] && [ ! -s "$tmp/build.log" ]; then
    result ok "build with -Wall -Wextra, no warnings"
else
    result fail "build with -Wall -Wextra, no warnings"
    cat "$tmp/build.log"
fi

PH='product_id,name,category,brand,price,rating'
FH='feedback_id,timestamp,store_id,product_id,nps_score,comment'
IH='store_id,product_id,stock'
d="$tmp/data"
mkdir -p "$d"
printf '%s\n' "$PH" 'P001,Shoe A,Shoes,Brand,100,4.5' 'P002,Shoe B,Shoes,Brand,100,4.5' > "$d/products.csv"
printf '%s\n' "$FH" \
    'F001,2026-08-20 09:00,S001,P001,3,het hang' \
    'F002,2026-08-20 09:01,S001,P002,2,het hang size 40' \
    'F003,2026-08-20 09:02,S001,P001,9,tot' > "$d/feedback.csv"

echo "== T14-01: MATCH and NO MATCH =="
printf '%s\n' "$IH" 'S001,P001,0' 'S001,P002,7' > "$d/inventory.csv"
bin/p8 "$d" S001 > "$tmp/o1.txt" 2>&1
if grep -q 'STOCK CROSS-CHECK (STOCKOUT, inventory.csv S001)' "$tmp/o1.txt" \
   && grep -q 'P001 Shoe A - stock = 0 -> MATCH' "$tmp/o1.txt" \
   && grep -q 'P002 Shoe B - stock = 7 -> NO MATCH' "$tmp/o1.txt" \
   && grep -q '=> 1/2 products reported out of stock have stock = 0' "$tmp/o1.txt"; then
    result ok "T14-01 stock 0 is MATCH, stock 7 is NO MATCH, summary 1/2"
else
    result fail "T14-01 stock 0 is MATCH, stock 7 is NO MATCH, summary 1/2"
fi

echo "== T14-02: inventory rows of another store only =="
printf '%s\n' "$IH" 'S002,P001,0' 'S002,P002,0' > "$d/inventory.csv"
bin/p8 "$d" S001 > "$tmp/o2.txt" 2>&1
if grep -q 'P001 Shoe A - no inventory row -> NO MATCH' "$tmp/o2.txt" \
   && grep -q '=> 0/2 products reported out of stock have stock = 0' "$tmp/o2.txt"; then
    result ok "T14-02 rows of S002 are not used for S001"
else
    result fail "T14-02 rows of S002 are not used for S001"
fi

echo "== T14-03: no inventory.csv =="
rm -f "$d/inventory.csv"
bin/p8 "$d" S001 > "$tmp/o3.txt" 2>&1
rc=$?
if [ $rc -eq 0 ] && ! grep -q 'STOCK CROSS-CHECK' "$tmp/o3.txt" && grep -q 'EXPERIENCE REPORT' "$tmp/o3.txt"; then
    result ok "T14-03 no inventory.csv: cross-check skipped, no crash, report printed"
else
    result fail "T14-03 no inventory.csv: cross-check skipped, no crash, report printed"
fi

echo "== T14-04: bad lines in inventory.csv =="
printf '%s\n' "$IH" 'S001,P001,0' 'S001,P002' 'S001,P002,abc' 'S001,P002,7' > "$d/inventory.csv"
bin/p8 "$d" S001 > "$tmp/o4.out" 2> "$tmp/o4.err"
n=$(grep -c 'Warning' "$tmp/o4.err")
if [ "$n" -eq 2 ] && grep -q 'line 3' "$tmp/o4.err" && grep -q 'line 4' "$tmp/o4.err" \
   && grep -q 'P002 Shoe B - stock = 7 -> NO MATCH' "$tmp/o4.out"; then
    result ok "T14-04 two bad lines: 2 warnings (lines 3 and 4), valid lines kept"
else
    result fail "T14-04 two bad lines: 2 warnings (lines 3 and 4), valid lines kept"
fi

echo "== T14-05: STOCKOUT is not the top pain point =="
printf '%s\n' "$FH" \
    'F001,2026-08-20 09:00,S001,P001,3,het hang' \
    'F002,2026-08-20 09:01,S001,P002,2,doi lau' \
    'F003,2026-08-20 09:02,S001,P002,1,xep hang dai' > "$d/feedback.csv"
printf '%s\n' "$IH" 'S001,P001,0' > "$d/inventory.csv"
bin/p8 "$d" S001 > "$tmp/o5.txt" 2>&1
if grep -q '^=> 1/1 products reported out of stock have stock = 0\.$' "$tmp/o5.txt"; then
    result ok "T14-05 STOCKOUT is second: summary without the top pain point sentence"
else
    result fail "T14-05 STOCKOUT is second: summary without the top pain point sentence"
fi

echo "== T14-06: no out-of-stock complaint from a detractor =="
printf '%s\n' "$FH" \
    'F001,2026-08-20 09:00,S001,P001,9,het hang' \
    'F002,2026-08-20 09:01,S001,-,2,het hang' > "$d/feedback.csv"
bin/p8 "$d" S001 > "$tmp/o6.txt" 2>&1
rc=$?
if [ $rc -eq 0 ] && ! grep -q 'STOCK CROSS-CHECK' "$tmp/o6.txt"; then
    result ok "T14-06 a promoter complaint and general feedback give no cross-check"
else
    result fail "T14-06 a promoter complaint and general feedback give no cross-check"
fi

echo "== T14-07: empty data with an inventory file =="
mkdir -p "$tmp/empty"
printf '%s\n' "$PH" > "$tmp/empty/products.csv"
printf '%s\n' "$FH" > "$tmp/empty/feedback.csv"
printf '%s\n' "$IH" > "$tmp/empty/inventory.csv"
bin/p8 "$tmp/empty" > "$tmp/o7.txt" 2>&1
rc=$?
if [ $rc -eq 0 ] && ! grep -q 'STOCK CROSS-CHECK' "$tmp/o7.txt"; then
    result ok "T14-07 empty data: no crash, no cross-check"
else
    result fail "T14-07 empty data: no crash, no cross-check"
fi

echo "== T14-08: invalid lines in data/full/inventory.csv =="
if [ -f data/full/inventory.csv ]; then
    bad=$(awk -F, '{ sub(/\r$/, "") } NR > 1 && NF > 0 && (NF != 3 || $3 !~ /^[0-9]+$/)' data/full/inventory.csv | wc -l | tr -d ' ')
    got=$(bin/p8 data/full 2>&1 >/dev/null | grep -c 'inventory.csv')
    if [ "$got" -eq "$bad" ]; then
        result ok "T14-08 data/full: $bad invalid inventory line(s), one warning each"
    else
        result fail "T14-08 data/full: $bad invalid inventory line(s) but $got warning(s)"
    fi
fi

rm -rf "$tmp"
echo
echo "Result: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
