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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana: upar wali time-line, har banda ek line.
>
> 1. sawaal 2-3 baar padho, apni bhasha me bolo: kya diya, kya lautana?
> 2. "kam se kam EK employee" = koi ek anjaan -> use kya naam doge? ek cheez chunni hai ya kram? kaunsa khaana (banda / jodi / tukda)?
> 3. X ko pakad ke: team me kaun aa sakta? kaun NAHI aa sakta? (do tarah ke log jo X se kabhi nahi milte)
> 4. team(X) = n - ? - ?  ->  pehle haath se gino, har bande ko X bana ke. sabka max.
> 5. ab ginti tez: "X se pehle khatam" gin-ne ke liye kaunsi list sort karoge? usme X ka kaunsa number? kaunsa bound? ([03_TRICKS](00_SHURUAAT/03_TRICKS.md) TRICK 1 + 2 dekh)
> 6. "X ke baad shuru" ke liye kaunsi list, X ka kaunsa number, kaunsa bound, aur n se kya karna?
> 7. dushman: `[1,100] [200,201] [200,202] [200,203]` banao. sabse LAMBA dabba ka team kitna? jawab kitna?
> 8. neeche ke dry run se milao.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Walmart OA (5-Dec): start / end dekhte hi "intervals" family man li, line sweep pe kooda (2 aaya, chahiye 3), phir sort karke intervals me hi ghoomta raha.
>   **Copy pe:** sawaal ne kya MAANGA? "koi ek banda jo sabse baat kare" = kaunsa khaana? input ne family ka andaza diya, faisla kisne?
> - Sabse bada dabba pe aankh gayi, sirf usi ko X banaya.
>   **Copy pe:** dushman wala example: [1,100] ka team kitna, [200,203] ka kitna?
> - Code me list ulti (6-Dec + 7-Dec): `lower_bound` STARTS pe, `upper_bound` ENDS pe -> test 4 `[1,3] [2,4]` pe 1 aaya.
>   **Copy pe:** "pehle KHATAM" gin rahe ho to kaunse number chahiye, sabke start ya sabke end?
> - upper_bound ka index aur "baad shuru" ki ginti mila di (`upper_bound(201) = 0` bola).
>   **Copy pe:** STARTS `[1,200,200,200]` pe ungli rakh, `201` se bada pehla kahan? index kya, `n - index` kya?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - intervals family  ->  **Sahi:** input = shortlist, faisla = maanga kya + example. "koi ek" = EK BANDA, har bande ko X.  **Kyun:** family pakad ke ghoomte rahe to pattern ka jawab example se match nahi kiya.
> - sabse bada dabba  ->  **Sahi:** har banda X, sabka max.  **Kyun:** [1,100] lamba par team 1; [200,203] team 3.
> - list ulti  ->  **Sahi:** `lower_bound(ENDS, X.start)` = pehle khatam · `n - upper_bound(STARTS, X.end)` = baad shuru.  **Kyun:** "khatam" ginna = sabke END dekhna; X ka number ulti list me jaata hai.
> - index vs ginti  ->  **Sahi:** `upper_bound(STARTS, 201) = 4`, baad shuru = `4 - 4 = 0`.  **Kyun:** bound index deta (baayein kitne), "bade kitne" = `n - index`.
>
> </details>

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
