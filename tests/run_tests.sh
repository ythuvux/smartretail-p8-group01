#!/bin/bash
# T11 - runs the required tests TC01-TC07 of the P8 brief.
# Run it from the repository root:   bash tests/run_tests.sh
# --add is tested on a copy of the data, so the grading set is never changed.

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

lines() {    # number of lines of a file, without spaces
    wc -l < "$1" | tr -d ' '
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

echo "== TC01: runs correctly on data/sample (section 6 of the brief) =="
bin/p8 data/sample 2>/dev/null | tail -n +2 | diff -w -B - tests/expected/sample_report.txt > "$tmp/tc01.diff"
if [ $? -eq 0 ]; then
    result ok "TC01 report equals tests/expected/sample_report.txt"
else
    result fail "TC01 report equals tests/expected/sample_report.txt"
    cat "$tmp/tc01.diff"
fi

# Small data folder for TC02 and TC03 (one product, five comments)
mkdir -p "$tmp/words"
printf '%s\n' 'product_id,name,category,brand,price,rating' \
    'P001,Shoe,Shoes,Brand,100,4.5' > "$tmp/words/products.csv"
printf '%s\n' 'feedback_id,timestamp,store_id,product_id,nps_score,comment' \
    'F001,2026-08-20 09:00,S001,P001,9,HET HANG SIZE 43 THAT VONG' \
    'F002,2026-08-20 09:01,S001,P001,6,phai doi lau o quay tinh tien' \
    'F003,2026-08-20 09:02,S001,P001,8,giay rat dep' \
    'F004,2026-08-20 09:03,S001,P001,8,chatbot rat hay' \
    'F005,2026-08-20 09:04,S001,P001,8,cho minh hoi them' > "$tmp/words/feedback.csv"
bin/p8 "$tmp/words" S001 > "$tmp/words.out" 2>&1

echo "== TC02: word boundaries (giay, chatbot, cho minh) =="
n=$(grep -c -E 'F00[345]\(' "$tmp/words.out")
if [ "$n" -eq 0 ]; then
    result ok "TC02 giay / chatbot / cho minh get no topic"
else
    result fail "TC02 giay / chatbot / cho minh get no topic"
fi
n=$(grep -c -E '^(PRICE|STORE_ENV)' "$tmp/words.out")
if [ "$n" -eq 0 ]; then
    result ok "TC02 no PRICE or STORE_ENV topic by mistake"
else
    result fail "TC02 no PRICE or STORE_ENV topic by mistake"
fi

echo "== TC03: capitals and several topics =="
if grep -E '^STOCKOUT' "$tmp/words.out" | grep -q 'F001(+)'; then
    result ok "TC03 HET HANG SIZE 43 THAT VONG is tagged STOCKOUT"
else
    result fail "TC03 HET HANG SIZE 43 THAT VONG is tagged STOCKOUT"
fi
if grep -E '^WAITING' "$tmp/words.out" | grep -q 'F002(-)' && grep -E '^CHECKOUT' "$tmp/words.out" | grep -q 'F002(-)'; then
    result ok "TC03 one feedback in two topics (WAITING and CHECKOUT)"
else
    result fail "TC03 one feedback in two topics (WAITING and CHECKOUT)"
fi
if [ -d data/full ]; then
    if bin/p8 data/full S003 2>/dev/null | grep -E '^STOCKOUT' | grep -q 'F047('; then
        result ok "TC03 data/full: F047 (S003, capitals) is tagged STOCKOUT"
    else
        result fail "TC03 data/full: F047 (S003, capitals) is tagged STOCKOUT"
    fi
fi

echo "== TC04: bad lines are skipped with a warning =="
if [ -d data/full ]; then
    n=$(bin/p8 data/full 2>&1 >/dev/null | grep 'Warning' | grep -c -E '(products|feedback)\.csv')
    if [ "$n" -eq 4 ]; then
        result ok "TC04 data/full: 4 warnings (column count, score 11, score abc, P999)"
    else
        result fail "TC04 data/full: expected 4 warnings, got $n"
    fi
    bin/p8 data/full > "$tmp/full.out" 2>/dev/null
    if [ $? -eq 0 ] && grep -q 'EXPERIENCE REPORT' "$tmp/full.out"; then
        result ok "TC04 data/full: the program does not stop, the report is printed"
    else
        result fail "TC04 data/full: the program does not stop, the report is printed"
    fi
fi
if [ -d data/edge/dirty ]; then
    bin/p8 data/edge/dirty > "$tmp/dirty.out" 2> "$tmp/dirty.err"
    rc=$?
    if [ $rc -eq 0 ] && grep -q 'Warning' "$tmp/dirty.err" && grep -q 'EXPERIENCE REPORT' "$tmp/dirty.out"; then
        result ok "TC04 data/edge/dirty: warnings printed, no crash, report printed"
    else
        result fail "TC04 data/edge/dirty: warnings printed, no crash, report printed"
    fi
fi

echo "== TC05: empty data =="
if [ -d data/edge/empty ]; then
    bin/p8 data/edge/empty > "$tmp/empty.out" 2>&1
    rc=$?
    if [ $rc -eq 0 ] && grep -q 'NPS = 0.00% - 0.00% = 0.0' "$tmp/empty.out"; then
        result ok "TC05 data/edge/empty: no crash, NPS = 0.0 (no division by 0)"
    else
        result fail "TC05 data/edge/empty: no crash, NPS = 0.0 (no division by 0)"
    fi
fi

echo "== TC06: topic with only positive feedback (PRICE) =="
bin/p8 data/sample > "$tmp/sample.out" 2>/dev/null
a=$(grep -c '^PRICE' "$tmp/sample.out")
b=$(grep -c -E '^[0-9]+\. PRICE' "$tmp/sample.out")
if [ "$a" -eq 1 ] && [ "$b" -eq 0 ]; then
    result ok "TC06 PRICE is in TOPIC BREAKDOWN but not in TOP PAIN POINTS"
else
    result fail "TC06 PRICE is in TOPIC BREAKDOWN but not in TOP PAIN POINTS"
fi

echo "== TC07: --add on a copy of data/sample =="
cp -r data/sample "$tmp/add"
f="$tmp/add/feedback.csv"

n0=$(lines "$f")
printf 'P003\n9\nrat tot\n' | bin/p8 "$tmp/add" S001 --add > "$tmp/add1.out" 2>&1
n1=$(lines "$f")
if [ "$n1" -eq $((n0 + 1)) ] && tail -1 "$f" | grep -Eq '^F009,[0-9]{4}-[0-9]{2}-[0-9]{2} [0-9]{2}:[0-9]{2},S001,P003,9,rat tot$' && grep -q '(9 feedback)' "$tmp/add1.out"; then
    result ok "TC07 valid entry: new line F009 with current time, report shows 9 feedback"
else
    result fail "TC07 valid entry: new line F009 with current time, report shows 9 feedback"
fi

printf 'P003\n2\nHET HANG SIZE 42\n' | bin/p8 "$tmp/add" S001 --add > /dev/null 2>&1
if tail -1 "$f" | grep -Eq '^F010,.*,S001,P003,2,het hang size 42$'; then
    result ok "TC07 the comment is stored in lowercase, next id is F010"
else
    result fail "TC07 the comment is stored in lowercase, next id is F010"
fi

try_invalid() {   # try_invalid "name" "input for printf"
    before=$(lines "$f")
    printf "$2" | bin/p8 "$tmp/add" S001 --add > "$tmp/rej.out" 2>&1
    after=$(lines "$f")
    if [ "$before" -eq "$after" ] && grep -q 'Rejected' "$tmp/rej.out"; then
        result ok "TC07 $1: rejected, file unchanged"
    else
        result fail "TC07 $1: rejected, file unchanged"
    fi
}
try_invalid "comma in the comment" 'P003\n9\nxin chao, ban\n'
try_invalid "score 11" 'P003\n11\nok\n'
try_invalid "product P999 does not exist" 'P999\n5\nok\n'

rm -rf "$tmp"
echo
echo "Result: $pass passed, $fail failed"
[ "$fail" -eq 0 ]
