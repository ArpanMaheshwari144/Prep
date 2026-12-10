## PATTERN 19 — SORT + BOUND (7-Dec, naya)

> Kab: har cheez (banda / interval) ke liye "kitne usse chhote / pehle / baad" GINNA hai. Brute = har ek pe khade hoke baaki sab gino (n^2).
> Baar-baar SAME kaam = har baar poori list ghoomna -> list ek baar SORT karke rakho, phir har ginti BOUND se (log n). Kul n log n.
> Bound ki ungli table + "pehle khatam / baad shuru" = [03_TRICKS](00_SHURUAAT/03_TRICKS.md). Pehchaan ka tareeka = [02_BRUTE](00_SHURUAAT/02_BRUTE.md).
> Pehla sawaal: MAXIMUM TEAM SIZE (Walmart OA). Aur aise sawaal aayein to yahin judenge.

████████████████████████████████

### ▸ MAXIMUM TEAM SIZE (HackerRank, Walmart OA 5-Dec)

Code: [19_SORT_BOUND/01_maximum_team_size.cpp](../19_SORT_BOUND/01_maximum_team_size.cpp). Na intervals ka sawaal, na two pointer: har bande pe khade hoke ginti, ginti tez = sort + bound.

**SAWAAL** n employees, i-th `startTime[i]` se `endTime[i]` tak kaam karta. Do employee tabhi baat kar sakte jab working hours OVERLAP karein. Team tabhi banti jab team ka KAM SE KAM EK employee baaki SAB se baat kar sake. Aisi team ka maximum size lautao.

- **e.g.** `start = [1,6,4,3,1], end = [2,7,5,8,2] -> 3`
- **kyun:** banda [3,8] baaki [4,5] aur [6,7] se baat karta -> team {3,8}, {4,5}, {6,7} = 3
- **aur e.g.** `start = [1,2], end = [3,4] -> 2` · `start = [1,5], end = [2,6] -> 1`

```
time:  1  2  3  4  5  6  7  8
0      [==]                        1 -> 2
4      [==]                        1 -> 2
3            [==================]  3 -> 8   <- X: iske andar 4-5 aur 6-7 aate
2               [==]               4 -> 5
1                     [==]         6 -> 7
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · start = [1,6,4,3,1], end = [2,7,5,8,2] (sheet band, copy khol, pen utha)
> 1. Koi ek banda X: X ki team me kaun NAHI aa sakta? do tarah ke log, khud likh.
> 2. sorted ENDS aur sorted STARTS khud bana. "X se pehle khatam" kis list me X ka kaunsa number, kaunsa bound? "X ke baad shuru" kis list me, kaunsa bound, n se kya? ([03_TRICKS](00_SHURUAAT/03_TRICKS.md) TRICK 1 + 2)
> 3. Har bande ko X bana ke ek line bhar:
>
> ```
> X (start,end) | pehle khatam | baad shuru | team = n - dono
> --------------+--------------+------------+----------------
>               |              |            |
>               |              |            |
>               |              |            |
> ```
>
> 4. Dushman: `[1,100] [200,201] [200,202] [200,203]`. Sabse LAMBA dabba [1,100] ka team kitna, [200,201] ka kitna? Wahan STARTS = [1,200,200,200] me `upper_bound(201)` ka index kya, aur baad shuru kitne?
> 5. Sabka max kya aaya? Ab neeche ke DRY RUN aur code se mila.
>
> *Pehle yahan fisla tha:* start / end dekhte hi intervals family, line sweep pe kooda (2 aaya, chahiye 3) · sirf sabse bada dabba X banaya · `lower_bound` STARTS pe, `upper_bound` ENDS pe (test 4 `[1,3] [2,4]` pe 1) · `upper_bound(201) = 0` bola (index aur ginti mila di)

**DRY RUN** (`start = [1,6,4,3,1], end = [2,7,5,8,2]`, n = 5)
```
sorted ENDS   = [2, 2, 5, 7, 8]
sorted STARTS = [1, 1, 3, 4, 6]

X        pehle khatam                 baad shuru                         team
         lower_bound(ENDS, X.start)   n - upper_bound(STARTS, X.end)     n - dono
[1,2]    lb(1) = 0                    5 - ub(2)=2  -> 3                  5-0-3 = 2
[6,7]    lb(6) = 3                    5 - ub(7)=5  -> 0                  5-3-0 = 2
[4,5]    lb(4) = 2                    5 - ub(5)=4  -> 1                  5-2-1 = 2
[3,8]    lb(3) = 2                    5 - ub(8)=5  -> 0                  5-2-0 = 3   <- max
[1,2]    lb(1) = 0                    5 - ub(2)=2  -> 3                  5-0-3 = 2
                                                                        jawab = 3
```

**DRY RUN 2 — DUSHMAN** (`start = [1,200,200,200], end = [100,201,202,203]`, n = 4; 7-Dec copy pe)
```
sorted ENDS   = [100, 201, 202, 203]
sorted STARTS = [1, 200, 200, 200]

X            pehle khatam              baad shuru                          team
             lower_bound(ENDS, start)  4 - upper_bound(STARTS, end)        4 - dono
A [1,100]    lb(1)   = 0               4 - ub(100) = 4 - 1 = 3              4-0-3 = 1   <- sabse LAMBA, team sabse CHHOTI
B [200,201]  lb(200) = 1               4 - ub(201) = 4 - 4 = 0              4-1-0 = 3
C [200,202]  lb(200) = 1               4 - ub(202) = 4 - 4 = 0              4-1-0 = 3
D [200,203]  lb(200) = 1               4 - ub(203) = 4 - 4 = 0              4-1-0 = 3
                                                                           jawab = 3
ub(201) = 4 = INDEX (koi 201 se bada nahi -> n). "baad shuru" = 4 - 4 = 0. Index aur ginti alag.
```

**CODE** (tera, 7-Dec, 12/12)
```cpp
int maxTeamSize(vector<int> &startTime, vector<int> &endTime)
{
    int n = startTime.size();
    vector<int> s = startTime, e = endTime;
    sort(s.begin(), s.end());
    sort(e.begin(), e.end());

    int ans = INT_MIN;
    for (int i = 0; i < n; i++)
    {
        // startime ko dekhna hia end mei kitne kahtam ho rahe hai
        int lb = lower_bound(begin(e), end(e), startTime[i]) - e.begin();

        // endtime ko dekhna hia start mei
        int up = n - (upper_bound(begin(s), end(s), endTime[i]) - s.begin());
        ans = max(ans, n - up - lb);
    }
    return ans;
}
```
