# T05 - Test cases (containsWord)

| ID | Text | Keyword | Expected | Actual | Pass? |
|----|------|---------|----------|--------|-------|
| TC02a | giay tot | gia | false | false | Pass |
| TC02b | chatbot rat hay | chat | false | false | Pass |
| TC02c | chat qua | chat | true | true | Pass |
| TC03a | HET HANG SIZE 43 THAT VONG | het hang | true | true | Pass |
| TC03b | het hang size 42 | het hang | true | true | Pass |
| TC05a | het hangg | het hang | false | false | Pass |
| TC05b | phai doi lau o quay tinh tien | doi lau | true | true | Pass |
| TC05c | phai doi lau o quay tinh tien | tinh tien | true | true | Pass |
| TC05d | (empty text) | chat | false | false | Pass |