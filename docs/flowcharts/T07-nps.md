# T07 - Tính NPS

**Input:** `vector<Feedback> feedbacks`

**Output:** số Promoter, Passive, Detractor và NPS (số thực, 1 chữ số thập phân)

## Pseudocode

```
npsGroup(score):
    IF score >= 9 THEN return "Promoter"
    IF score >= 7 THEN return "Passive"
    return "Detractor"

computeNps(feedbacks):
    promoters = 0, passives = 0, detractors = 0
    FOR each feedback f in feedbacks:
        group = npsGroup(f.score)
        IF group == "Promoter" THEN promoters = promoters + 1
        ELSE IF group == "Passive" THEN passives = passives + 1
        ELSE detractors = detractors + 1
    total = promoters + passives + detractors
    IF total == 0 THEN
        nps = 0
        return
    nps = 100 * promoters / total - 100 * detractors / total
```

## Flowchart

![computeNps](T07-computeNps.drawio.png)