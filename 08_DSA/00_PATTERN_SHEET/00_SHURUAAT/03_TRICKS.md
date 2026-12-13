# TRICKS (chhoti cheezein jahan fisalte hain)

> 7-Dec bani. Pattern nahi, CHHOTI trick: bada idea yaad rehta, fisalan yahin hoti (index ya count, `>` ya `>=`, kaunsi list).
> Brute ka tareeka alag file: [02_BRUTE](02_BRUTE.md).

---

## ★ TRICK 1: LOWER / UPPER BOUND — ungli ki table (7-Dec; 07 BINARY SEARCH me bhi same)

Sirf SORTED list pe. Andar se BS (log n). Normal BS: "x hai ya nahi"; bound: x na bhi ho, to bhi bata deta hai ki x kahan baithta.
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

> **Galti:** "10 se bade ya barabar" pe upper_bound lagaya, jawab theek aaya kyunki list me 10 tha hi nahi -> **Sahi:** table dekh ke bound chuno; "barabar" kis taraf hai wahi tay karta. **Kyun:** list me 10 hota to upper_bound use chhod deta, ginti ek kam aati.
> **Galti:** "5 se chhote ya barabar" me upper_bound = 4 sahi nikaala, phir usme se n ghataya -> **Sahi:** "chhote" = baayein = index seedha. **Kyun:** n - index sirf daayein (bade) ke liye.
> **Galti (10-Dec test):** "barabar aaye to hamesha lower_bound" bola -> **Sahi:** [1,3,5,5,5,8,10] pe "5 se CHHOTE YA BARABAR" = 5, lower_bound(5) = 2 deta (galat), upper_bound(5) = 5. **Kyun:** "barabar" kis TARAF hai (chhote ke saath ya bade ke saath) wahi bound tay karta; shak ho to copy pe ungli chala ke dekh (Arpan: "table ratt ke nahi, hamesha dry run").

> [!TIP]
> **COPY PE CHALAO** (7-Dec ki 3 list; sheet band, har ek pe ungli rakh ke)
>
> ```
> list 1:  [2, 4, 4, 7, 9]          lower_bound(7)?  lower_bound(1)?  lower_bound(10)?
>                                   upper_bound(7)?  upper_bound(3)?  upper_bound(9)?  n - upper_bound(4) = ? (matlab?)
> list 2:  [1, 3, 3, 3, 6, 8]       3 se CHHOTE kitne?  3 se BADE kitne?  5 se chhote ya BARABAR?  0 se BADE?
> list 3:  [2, 2, 5, 5, 5, 9, 12]   5 se BADE?  5 se CHHOTE?  10 se BADE YA BARABAR?
> ```
> har sawaal me bolo: kaunsa bound, kis number pe, index kya, jawab = index ya n - index?
>
> **Yahan tu pehle FISLA tha:**
> - `lower_bound(10)` pe atka: "5 likhun ya -1?"  **Copy pe:** list 1 me 10 se chhote kitne?
> - `upper_bound(3)` jaldi me "index 3" bola.  **Copy pe:** list 1 pe 3 se bada PEHLA number kahan?
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> - list 1: lb(7)=3 · lb(1)=0 · lb(10)=5 (kabhi -1 nahi, bada koi nahi to n) · ub(7)=4 · ub(3)=1 · ub(9)=5 · 5 - ub(4)=5-3=2 = 4 se BADE
> - list 2: chhote 3 = lb(3)=1 · bade 3 = 6 - ub(3)=6-4=2 · chhote ya barabar 5 = ub(5)=4 (seedha, ghataana nahi) · bade 0 = 6 - ub(0)=6-0=6
> - list 3: bade 5 = 7 - ub(5)=7-5=2 · chhote 5 = lb(5)=2 · bade ya barabar 10 = 7 - lb(10)=7-6=1 (upper_bound se bhi 1 aaya, par sirf isliye ki 10 list me hai hi nahi)
>
> </details>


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

Misaal: MAXIMUM TEAM SIZE -> poora block [19_SORT_BOUND](../19_SORT_BOUND.md).
