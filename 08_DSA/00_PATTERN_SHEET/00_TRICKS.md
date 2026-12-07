# TRICKS (chhoti cheezein jahan fisalte hain)

> 7-Dec bani. Pattern nahi, CHHOTI trick: bada idea yaad rehta, fisalan yahin hoti (index ya count, `>` ya `>=`, kaunsi list).
> Brute ka tareeka alag file: [00_BRUTE](00_BRUTE.md).

---

## ★ TRICK 1: LOWER / UPPER BOUND — ungli ki table (7-Dec; 07 BINARY SEARCH me bhi same)

Sirf SORTED list pe. Andar se BS (log n). Normal BS: "x hai ya nahi"; bound: x na bhi ho to bata deta x kahan baithta.
C++: `lower_bound(v.begin(), v.end(), x) - v.begin()` · upper_bound same. x se bada koi nahi -> jawab n (kabhi -1 nahi).

```
UNGLI KI TABLE (ungli kahan rukti + ungli ke baayein / daayein kya)

              ungli kahan       baayein (index)          daayein (n - index)
lower_bound   pehla >= x        x se CHHOTE              x se BADE YA BARABAR
upper_bound   pehla >  x        x se CHHOTE YA BARABAR   x se BADE

sawaal me "chhote" -> baayein -> index seedha     "bade" -> daayein -> n - index

[2, 4, 4, 7, 9]:  lower_bound(4) = 1   ->   2 | 4  4  7  9     (baayein 1 = 4 se chhote)
                  upper_bound(4) = 3   ->   2  4  4 | 7  9     (daayein 2 = 4 se bade)
```

> **Galti:** "10 se bade ya barabar" pe upper_bound lagaya, jawab theek aaya kyunki list me 10 tha hi nahi -> **Sahi:** table dekh ke bound chuno; "barabar" kis taraf hai wahi tay karta. **Kyun:** list me 10 hota to upper_bound use chhod deta, ginti ek kam.
> **Galti:** "5 se chhote ya barabar" me upper_bound = 4 sahi nikaala, phir usme se n ghataya -> **Sahi:** "chhote" = baayein = index seedha. **Kyun:** n - index sirf daayein (bade) ke liye.



---

## ★ TRICK 2: "KITNE PEHLE KHATAM / KITNE BAAD SHURU" — X KA NUMBER ULTI LIST ME (7-Dec)

```
4 bande:  D = [0,1]   A = [2,5]   X = B = [3,6]   C = [8,9]

time:   0  1  2  3  4  5  6  7  8  9
D       [==]                                 0 -> 1
A             [========]                     2 -> 5
B = X            [========]                  3 -> 6
C                               [==]         8 -> 9
                 ^        ^
             X shuru 3   X khatam 6

SAWAAL 1:  X ke SHURU (3) se PEHLE kaun KHATAM ho chuka?
           "khatam" pooch rahe -> sabke END chahiye -> sorted ENDS = [1, 5, 6, 9]
           X ka START (3) ENDS me dhoondho:
               lower_bound(ENDS, 3):      1 | 5  6  9
                                          ^
                                   baayein 1 = D (3 se pehle khatam)

SAWAAL 2:  X ke KHATAM (6) ke BAAD kaun SHURU hota?
           "shuru" pooch rahe -> sabke START chahiye -> sorted STARTS = [0, 2, 3, 8]
           X ka END (6) STARTS me dhoondho:
               upper_bound(STARTS, 6):    0  2  3 | 8
                                                    ^
                                   daayein n - 3 = 1 = C (6 ke baad shuru)

team(X) = 4 - 1 - 1 = 2   (A aur B)

YAAD:  "KHATAM" gino -> ENDS list, usme X ka START
       "SHURU"  gino -> STARTS list, usme X ka END
       X ka number hamesha ULTI list me jaata hai.
```

> **Galti (6-Dec + 7-Dec, dono din):** copy pe sahi, code me list ulti (lower_bound STARTS pe) -> test 4 `[1,3] [2,4]`: aaya 1, chahiye 2.
> **Bachaav:** har bound ke upar comment: "kaunsi list, X ka kaunsa number"
> `// X ka START, ENDS me -> kitne pehle khatam` · `// X ka END, STARTS me -> kitne baad shuru`

Misaal: MAXIMUM TEAM SIZE (neeche poora block).



████████████████████████████████████████████████

### ▸ MAXIMUM TEAM SIZE (HackerRank, Walmart OA 5-Dec)  = EK BANDA brute (har bande ko X) + TRICK 2 (bound, ulti list)

Code: [15_INTERVALS/05_maximum_team_size.cpp](../15_INTERVALS/05_maximum_team_size.cpp). Na intervals ka sawaal, na two pointer: har bande pe khade hoke ginti, ginti tez = sort + bound.

**SAWAAL** n employees, i-th `startTime[i]` se `endTime[i]` tak kaam karta. Do employee tabhi baat kar sakte jab working hours OVERLAP karein. Team tabhi banti jab team ka KAM SE KAM EK employee baaki SAB se baat kar sake. Aisi team ka maximum size lautao.

- **e.g.** `start = [1,6,4,3,1], end = [2,7,5,8,2] -> 3`
- **kyun:** banda [3,8] baaki [4,5] aur [6,7] se baat karta -> team {3,8}, {4,5}, {6,7} = 3

```
time:  1  2  3  4  5  6  7  8
0      [==]                        1 -> 2
4      [==]                        1 -> 2
3            [==================]  3 -> 8   <- X: iske andar 4-5 aur 6-7 aate
2               [==]               4 -> 5
1                     [==]         6 -> 7
```

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana: upar wali time-line, har banda ek line.
>
> 1. sawaal 2-3 baar padho, apni bhasha me bolo: kya diya, kya lautana?
> 2. "kam se kam EK employee" = koi ek anjaan -> use kya naam doge? ek cheez chunni hai ya kram? kaunsa khaana (banda / jodi / tukda)?
> 3. X ko pakad ke: team me kaun aa sakta? kaun NAHI aa sakta? (do tarah ke log jo X se kabhi nahi milte)
> 4. team(X) = n - ? - ?  ->  pehle haath se gino, har bande ko X bana ke. sabka max.
> 5. ab ginti tez: "X se pehle khatam" gin-ne ke liye kaunsi list sort karoge? usme X ka kaunsa number? kaunsa bound? (TRICK 1 + 2 dekh)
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
