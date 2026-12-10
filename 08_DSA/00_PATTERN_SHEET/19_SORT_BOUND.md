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
> **Arpan bhai, copy nikaal.** Ye bande likh, har banda = (start, end), us ghante se us ghante tak kaam: `[1,2]  [6,7]  [4,5]  [3,8]  [1,2]` (upar wali tasveer)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** do bande tabhi baat karte jab kaam ke ghante OVERLAP karein (kabhi ek saath kaam pe hon). TEAM tabhi banti jab team me kam se kam EK banda (X) aisa ho jo baaki SAB se baat kare. Sabse badi team kitni?
> e.g. X = [3,8]: [4,5] aur [6,7] dono uske ghanton ke andar -> team {[3,8], [4,5], [6,7]} = 3. [1,2] to 3 se pehle hi khatam -> X se baat nahi.
>
> **2. SORT + BOUND: har bande ko X maan ke khade ho. Brute = har X pe baaki sab gino (n^2). Ginti tez karne ko ENDS aur STARTS alag-alag ek baar sort karke rakh (khud bana), phir har ginti bound se ([03_TRICKS](00_SHURUAAT/03_TRICKS.md) TRICK 1 + 2). X se baat NAHI kar sakte do tarah ke log: jo X ke start se PEHLE khatam, aur jo X ke end ke BAAD shuru.** Ab loop chala, har bande ko X bana. Har X pe:
> - "pehle khatam" gino (kis list me, kaunsa bound, wo step 3)
> - "baad shuru" gino
> - team = n - dono, max yaad rakh
>
> Har X ki ek line bhar:
>
> ```
> X (start,end) | pehle khatam | baad shuru | team = n - dono
> --------------+--------------+------------+----------------
>               |              |            |
>               |              |            |
> ```
>
> **3.** X = [3,8] wali line pe ruk: "pehle khatam" = jinka END 3 se chhota. Kis sorted list me dhoondhoge, ENDS ya STARTS? Kaunsa bound? "baad shuru" = jinka START 8 se bada: kis list me, kaunsa bound, aur n se kya karna?
>
> **4.** `[1,3] [2,4]` pe lists ulti karke chala (STARTS pe lower_bound, ENDS pe upper_bound): team kitni aayi? Dono 2 se 3 tak saath kaam karte, sahi kitni?
>
> **5.** Dushman: `[1,100] [200,201] [200,202] [200,203]`. Sirf sabse LAMBA dabba [1,100] ko X banaya to team kitni? [200,201] ko X banaya to? STARTS = [1, 200, 200, 200] me `upper_bound(201)` ka index kya, aur 201 ke baad shuru kitne? Index aur ginti ek hi cheez hai?
>
> **6.** Sabka max likh. Ab neeche ke DRY RUN aur code se mila.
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
