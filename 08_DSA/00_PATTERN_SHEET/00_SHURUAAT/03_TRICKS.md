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

> [!NOTE]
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

Misaal: MAXIMUM TEAM SIZE -> poora block [07_BINARY_SEARCH](../07_BINARY_SEARCH.md) me, BASIC / BOUNDARY parivaar ke theek baad.


---

## ★ TRICK 3: GHADI KA HISAAB — "HH:MM" ko MINUTE banao, `+1440 % 1440` (14-Dec, 03 HASHING se yahan aaya)

> Arpan (14-Dec): "ye hashing me pada galat lagta, isme hashing kya hai; ye ek tarah ki TRICK hai." Map nahi, streak nahi, sirf ghadi ka hisaab. Caesar wala `+26 % 26` hi, bas ghadi 1440 minute ki.

### ▸ SHIFT MINUTES  (03/14, HH:MM)

**SAWAAL**

Guard ki shift ka start aur end "HH:MM" (24 ghante ki ghadi) me diya hai.
Shift raat 12 ke paar bhi ja sakti hai.
Shift kitne minute ki hai, wo lautao.

**Example 1**
```
Input:  start = "22:30", end = "01:15"
Output: 165
Kyun:   22:30 se 24:00 = 90 minute.
        00:00 se 01:15 = 75 minute.
        90 + 75 = 165.
```

**Example 2**
```
Input:  start = "10:00", end = "10:00"
Output: 0
Kyun:   start aur end same, shift 0 minute.
```

**Example 3**
```
Input:  start = "23:59", end = "00:01"
Output: 2
Kyun:   23:59 se 24:00 = 1 minute, 00:00 se 00:01 = 1 minute. 1 + 1 = 2.
```

**SAAR**

```
dono time ko MINUTE me badlo, phir ghatao. ghante aur minute alag ghatao to MM ka udhaar lena padta, ulajh jaata.
```

```
KYUN 1440: din me 24 * 60 = 1440 minute.
  minus aaya:   75 - 1350 = -1275 -> +1440 = 165                  (raat 12 paar)
  minus nahi:   1050 - 540 = 510 -> +1440 = 1950 -> %1440 = 510   (% se extra din wapas hata)
```

**JOD** Arpan bhai, line todna 03 HASHING ke CSV MARKS jaisa hi (`getline`), bas yahan kis character pe todoge?

<details><summary>Jod dekh (pehle khud soch)</summary>

03 HASHING ke CSV MARKS se milta-julta (getline se line todna), par yahan map nahi.
- CSV me line ko comma pe toda. Yahan "HH:MM" kis pe todoge, aur tukdon ka kya karoge ki ghatana aasaan ho?
- copy pe "22:00", "02:00" chala: ghadi pe gin ke kitne minute, aur seedha ghatane pe kya aata?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> start :  22:30
> end   :  01:15
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 165. (22:30 -> 24:00 = 90, 00:00 -> 01:15 = 75)
> ```
>
> **MATHS (pattern nahi, pehle se pata):** "HH:MM" -> HH * 60 + MM. Din me 24 * 60 = 1440 minute.
>
> **▸ CODE KI TARAH CHAL** (':' pe tod, minute bana, ghata)
>
> ```
> start   22 | 30   -> 1350
> end     01 | 15   -> 75
> end - start       -> 75 - 1350 = -1275 ?   ghadi pe to 165
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. -1275 aur 165 me farak kitna? Wo number kahan dekha?
> 2. Jo jodoge, wahi tere test "09:00", "17:30" pe bhi jod ke dekh: 510 aaya? Ek hi line me dono case kaise?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`getline(ss, HH, ':')`**, phir `stoi(HH) * 60 + stoi(MM)`.
> - **`(mins2 - mins1 + 1440) % 1440`:** minus pe ek din jodo, `%` seedhe case ka extra din hatata.
> - **(Arpan, 6-Nov)** "-12 + 12 ... mod" Caesar wala hi. Ghadi 24 ghante ki, isliye 1440.
>
> </details>
>
> <details open><summary>Pehle kahan fisla tha (khula: copy se pehle bhi padh)</summary>
>
> seedha `mins2 - mins1` (raat 12 paar minus) · sirf `+1440` (seedhe case me extra din)
>
> </details>

**CODE**
```cpp
int shiftMinutes(string start, string end) {
    stringstream ss1(start);
    stringstream ss2(end);
    string HH1, MM1, HH2, MM2;
    getline(ss1, HH1, ':');
    getline(ss1, MM1, ':');
    getline(ss2, HH2, ':');
    getline(ss2, MM2, ':');
    int mins1 = stoi(HH1) * 60 + stoi(MM1);
    int mins2 = stoi(HH2) * 60 + stoi(MM2);
    return (mins2 - mins1 + 1440) % 1440;   // ★ +1440 phir %1440 (Caesar ka +26 %26). start == end -> 0
                                            // ★ seedha mins2 - mins1 NAHI: "22:30" -> "01:15" pe 75 - 1350 = -1275 (sahi 165)
                                            // ★ sirf +1440 (bina %) NAHI: "09:00" -> "17:30" pe 510 + 1440 = 1950, extra din (sahi 510)
}
```

**ULTA: minute -> wapas "HH:MM"** (grill 10-Nov, library me naya)

> [!IMPORTANT]
> **Twist:** time ko `m` minute aage / peeche karo (`m` minus bhi). Upar wali `+1440 %1440` hi, bas end me minute ko wapas ghadi banao: ghante = `total / 60`, minute = `total % 60`.

```cpp
total = (total + m + 1440) % 1440;     // minus aur 24 ghante ke paar, dono theek
int H = total / 60, M = total % 60;    // minute -> wapas ghadi
string ans = (H < 10 ? "0" : "") + to_string(H) + ":" + (M < 10 ? "0" : "") + to_string(M);   // 0 aage: "00:15"

// "00:10", m = -20 :  (10 - 20 + 1440) % 1440 = 1430 -> 1430/60 = 23, 1430%60 = 50 -> "23:50"
// "23:45", m = +30 :  (1425 + 30 + 1440) % 1440 = 15 -> 15/60 = 0, 15%60 = 15     -> "00:15"
```

**Milte-julte (mann ho to):** LC-539 Minimum Time Difference · LC-2224 Minimum Number of Operations to Convert Time
