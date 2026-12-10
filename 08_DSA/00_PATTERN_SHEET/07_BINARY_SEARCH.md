## PATTERN 7 — BINARY SEARCH


> [!IMPORTANT]
> **BROAD IDEA:** sorted space -> mid -> aadha kaato -> O(log n). (space array ho ya ANSWER-range).
>
> BS ko poori sorted array nahi chahiye: bas ek comparison se "kaunsa half phenko" tay ho (find-peak bhi).
>
> ★ ARPAN KA NIYAM (26-Nov): sawaal me O(log n) likha ho -> sabse PEHLE binary search socho, sorted ho ya na ho.

### high=mid ya high=mid-1?

> [!IMPORTANT]
> **high=mid  vs  high=mid-1 (EK SAWAAL: "mid KHUD answer ho sakta abhi bhi?"):**
>
> TARGET-REJECT (basic / rotated search: mid != target pakka)   -> high = mid-1  + while (low <= high)
>
> KHUD-ANSWER (find-peak / find-min-rotated, koi target nahi)  -> high = mid    + while (low < high)

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - high = mid ho to loop ki shart: nums = [2,1], peak dhoondhna (find peak wala logic: dhalaan pe high = mid). low, high, mid ke dabbe bana, while (low <= high) se dry run kar: har chakkar me low, high, mid likh. range chhoti ho rahi? loop kab rukega? ab while (low < high) se chala ke dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> high=mid + while(low<=high) = INFINITE LOOP: mid neeche round, low==high==mid pe range shrink nahi
> ([2,1] peak-logic: mid=0 -> high=0 -> low=high=0 kabhi khatam nahi)
>
> </details>

### BOUNDARY RULE

> [!IMPORTANT]
> **BOUNDARY RULE:** jis boundary pe element KHUD answer ho sakta -> equality INCLUDE (>= / <=).
>
> jahan mid==target pehle hi return ho gaya -> < ya <= farak nahi. galat >/< = off-by-one -> chhota dry-run.

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Answer wali BS me range kahan se kahan: weights = [3,10], D = 2 (ship within D days). capacity ki line bana, low = 0 aur high = jod se dry run kar: har mid pe din gin, kis capacity pe haan aaya aur kya jawab nikla? 10 wala packet us capacity me chadh sakta hai? to sabse chhoti capacity kya ho sakti thi, sabse badi kya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ★ EDGE (BS on answer): lo = max(arr) (isse kam me bhaari item uthta hi nahi), hi = sum(arr).
> ship-in-D-days [3,10], D=2: lo=0 rakha -> 3 aata, sahi 10.
>
> </details>

**3 broad trick:** BS-on-ANSWER (koko) · sorted-half-check (rotated) · 2D-index-map (matrix).

#### ── FAMILY: BASIC / BOUNDARY (target ko mid se compare, low<=high, mid±1; mila to ruko mat = boundary) ──

**KAB:** SORTED + ek jagah / threshold dhoondhna · "MIN / MAX value jisme condition sach" (answer pe BS)



████████████████████████████████

### ▸ BINARY SEARCH (LC-704)

**SAWAAL** Ek SORTED array aur ek target diya hai. target kis index pe hai wo lautao, na mile to -1. O(log n) me karna hai.

- **e.g.** `[-1,0,3,5,9,12], target=9 -> 4`
- **kyun:** 9 index 4 pe baitha hai (-1,0,3,5 ke baad)
- **aur e.g.** `[-1,0,3,5,9,12], target=2 -> -1` · `[5], target=5 -> 0`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [5], target = 5 (jawab 0). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> low, high                            <- kahan se?
> while (low < high  ya  <=)           <- [5]: low = high = 0, wo ek dabba check hua?
>     mid = (low+high)/2  ya  low + (high-low)/2   <- dono 2 arab ke paas ho to?
>     == -> return mid
>     <  -> low = mid  ya  mid+1       <- mid dobara dekhna?
>     >  -> high = mid  ya  mid-1
> return -1
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `while (low < high)`
>   **Copy pe:** [5], 5 pe ek dabba, low = high = 0. while (low < high) chalao: loop ek baar bhi chala? kya lautaya? wo ek dabba check hua? dekh.
> - Pehle likha tha: `mid = (low + high) / 2`
>   **Copy pe:** chhote number pe paper pe nahi dikhega: low aur high dono 2 arab ke paas ho to low + high int me samaata? mid ko "low se kitna aage" likh ke dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `while (low < high)`  ->  **Sahi:** `while (low <= high)`  **Kyun:** `[5], 5` pe `<` se loop chalta hi nahi -> -1, sahi 0.
> - `mid = (low + high) / 2`  ->  **Sahi:** `mid = low + (high - low) / 2`  **Kyun:** bade low + high pe overflow.
>
> </details>

**CODE**
```cpp
int search(vector<int> &nums, int target) {
    int low = 0, high = nums.size() - 1;
    // ★ <= (< nahi): low==high wala aakhri ek element bhi check. [5], 5 -> < se loop chalta hi nahi -> -1 (sahi 0)
    while (low <= high) {
        int mid = low + (high - low) / 2;   // ★ (low+high)/2 nahi: bade low+high pe overflow
        if (nums[mid] == target)
            return mid;
        else if (nums[mid] < target)
            low = mid + 1;                  // target right me; mid khud nahi -> +1
        else
            high = mid - 1;                 // target left me; mid khud nahi -> -1
    }
    return -1;                              // loop ke bahar: nahi mila
}
```

**Milte-julte (mann ho to):** LC-374 Guess Number Higher or Lower · LC-278 First Bad Version



████████████████████████████████

### ▸ SEARCH INSERT POSITION (LC-35)

**SAWAAL** Ek SORTED array (sab alag number) aur ek target diya hai. target mile to uska index lautao. Na mile to wo index lautao jahan target daalne se array sorted bana rahe.

- **e.g.** `[1,3,5,6], target=2 -> 1`
- **kyun:** 2 na mila, 1 aur 3 ke beech jaayega -> index 1
- **aur e.g.** `[1,3,5,6], target=5 -> 2` · `target=7 -> 4` · `target=0 -> 0`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar BASIC BS ka bhai.
- Basic me target na mile to -1 lautaya tha. Yahan na mile to kya lautana hai?
- copy pe [1,3,5,6], target 2 chala: loop khatam hone pe low aur high kahan khade hain? inme se kaunsa "daalne ki jagah" hai?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,3], target = 2 (jawab 1). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, upar BASIC hi.** Bas loop ke baad -1 ki jagah kya lautaoge?
>
> **Jaal:** ungliyan cross hone pe low kis dabbe pe khadi, aur 2 ko kahan daalna tha? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: na mile to `return -1`
>   **Copy pe:** [1,3], 2 pe basic BS chalao jab tak ungliyan cross na ho, phir -1 lautao. sawaal ne "na mile to" kya maanga? loop ke baad low ki ungli kis dabbe pe hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - na mile to `return -1`  ->  **Sahi:** `return low`  **Kyun:** loop ke baad low = daalne ki jagah (`[1,3,5,6], 2` -> 1).
>
> </details>

**CODE**
```cpp
int searchInsert(vector<int> &nums, int target) {   // [1,3,5,6], 2 -> 1 (1 aur 3 ke beech)
    int low = 0, high = nums.size() - 1;
    while (low <= high) {                   // basic BS hubahu
        int mid = low + (high - low) / 2;
        if (nums[mid] == target)
            return mid;
        else if (nums[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return low;                             // ★ na mila: low = pehla nums >= target = insert jagah
                                            //   e.g. [1,3,5,6], target 2  (sahi jawab 1):
                                            //     low 0, high 3 -> mid 1 (3): 3 > 2 -> high = 0
                                            //     mid 0 (1): 1 < 2 -> low = 1
                                            //     low 1 > high 0 -> loop khatam -> return low = 1
                                            //     return high likha: 0 -> 2 ko 1 se pehle daal diya (GALAT)
}
```

**Milte-julte (mann ho to):** LC-744 Find Smallest Letter Greater Than Target



████████████████████████████████

### ▸ FIRST & LAST POSITION (LC-34)

**SAWAAL** Ek SORTED array (number dohraye ho sakte hain) aur ek target diya hai. target jahan pehli baar aur aakhri baar aata hai, wo dono index lautao. Na mile to {-1, -1}. O(log n) me karna hai.

- **e.g.** `[5,7,7,8,8,10], target=8 -> {3,4}`
- **kyun:** 8 index 3 aur 4 pe hai -> pehla 3, aakhri 4
- **aur e.g.** `[5,7,7,8,8,10], target=6 -> {-1,-1}` · `[], target=0 -> {-1,-1}` · `[1], target=1 -> {0,0}`

### DRY-RUN ([5,7,7,8,8,10], target 8)

```
DRY-RUN ([5,7,7,8,8,10], target 8):
  idx :  0  1  2  3  4  5
  val :  5  7  7  8  8 10
  PASS 1: l0 h5 mid2 (7<8)  -> l=3
          l3 h5 mid4 (8==8) -> ans[0]=4, h=3
          l3 h3 mid3 (8==8) -> ans[0]=3, h=2   -> ruk -> FIRST 3
  PASS 2: l0 h5 mid2 (7<8)  -> l=3
          l3 h5 mid4 (8==8) -> ans[1]=4, l=5
          l5 h5 mid5 (10>8) -> h=4             -> ruk -> LAST 4
  -> {3,4}
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar BASIC BS ka bhai.
- Basic me mila to turant return. Yahan mila aur ruk gaye to pehla 8 mila ya aakhri?
- copy pe [5,7,7,8,8,10], target 8: pehla mid kis 8 pe aaya? pehla 8 chahiye to phir kidhar chalna padega, aakhri chahiye to kidhar?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [8,8,8], target = 8 (jawab [0,2]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> ans(2, -1)  ya  push_back?           <- har mile pe push kiya to kitne aaye?
> PASS 1 (pehla): basic BS, == pe:
>     ans[0] = mid, phir ek ungli  ya  dono?   <- mid 1 pe mila: pehla 8 kis taraf? idx 0 dekha gaya?
> PASS 2 se pehle low, high reset?     <- PASS 1 ke baad ungliyan kahan khadi?
> PASS 2 (aakhri): == pe ans[1] = mid, ab kaunsi ungli?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: PASS 2 se pehle `low`, `high` reset nahi
>   **Copy pe:** [8,8] pe PASS 1 ke baad low, high jaise hain waise PASS 2 chalao: loop chala? ans[1] kya aaya? dekh.
> - Pehle likha tha: mila to dono pointer hilaaye
>   **Copy pe:** [8,8,8] pe PASS 1 me mila to low aur high dono hilao: mid 1 pe mila to bacha range kya? idx 0 dekha gaya? dekh.
> - Pehle likha tha: `ans.push_back(mid)`
>   **Copy pe:** [8,8] pe har mile pe push_back karo: ans me kitne number aaye, kaunsa pehla kaunsa aakhri? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - PASS 2 se pehle `low`, `high` reset nahi  ->  **Sahi:** `low = 0, high = n - 1` dobara  **Kyun:** warna PASS 2 PASS 1 ki bachi jagah se shuru hota.
> - mila to dono pointer hilaaye  ->  **Sahi:** sirf EK (FIRST: `high = mid - 1`, LAST: `low = mid + 1`)  **Kyun:** us taraf aur chalna hai jahan pehla / aakhri ho sakta.
> - `ans.push_back(mid)`  ->  **Sahi:** `ans(2, -1)` aur `ans[0]` / `ans[1]` set  **Kyun:** mila to ruke nahi, push_back har mile pe naya jod deta.
>
> </details>

**CODE**
```cpp
vector<int> searchRange(vector<int> &nums, int target) {
    vector<int> ans(2, -1);                 // size fixed 2 -> ans(2,-1) + index set, push_back NAHI
    int low = 0, high = nums.size() - 1;    // n-1: aakhri valid index, dono sire inclusive
    while (low <= high) {                   // PASS 1 = FIRST
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) {
            ans[0] = mid;
            high = mid - 1;                 // ★ mila -> aur LEFT (mid save, usse pehle wala dhoondo)
        }
        else if (nums[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    low = 0, high = nums.size() - 1;        // ★ RESET, warna PASS 2 galat jagah se shuru
    while (low <= high) {                   // PASS 2 = LAST
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) {
            ans[1] = mid;
            low = mid + 1;                  // mila -> aur RIGHT (sirf EK pointer hilao)
        }
        else if (nums[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return ans;                             // PASS 1: mid 4 -> 3 = FIRST 3 · PASS 2: mid 4 -> LAST 4
}
```

**Milte-julte (mann ho to):** LC-2089 Find Target Indices After Sorting Array



████████████████████████████████

### ▸ LOWER / UPPER BOUND (C++ STL)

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
> **Galti (10-Dec test):** "barabar aaye to hamesha lower_bound" bola -> **Sahi:** [1,3,5,5,5,8,10] pe "5 se CHHOTE YA BARABAR" = 5, lower_bound(5) = 2 deta (galat), upper_bound(5) = 5. **Kyun:** "barabar" kis TARAF hai (chhote ke saath ya bade ke saath) wahi bound tay karta; shak ho to copy pe ungli chala ke dekh (Arpan: "table ratt ke nahi, hamesha dry run").

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar FIRST & LAST ka bhai.
- First & Last me "pehla 8" aur "aakhri 8" dhoondha tha. lower_bound(8) aur upper_bound(8) un dono se kaise jude?
- copy pe [5,7,7,8,8,10] pe dono ungli rakh ke dekh: kaunsi ungli pehle 8 pe, kaunsi aakhri 8 ke theek baad?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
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

**Milte-julte (mann ho to):** LC-2300 Successful Pairs of Spells and Potions · LC-1351 Count Negative Numbers in a Sorted Matrix




### ▸ TIME BASED KEY-VALUE STORE (LC-981)

**SAWAAL** Ek class TimeMap: `set(key, value, timestamp)` us waqt pe value rakhe; `get(key, timestamp)` us key ki wo value de jiska waqt `<= timestamp` ho, kai ho to SABSE BADE waqt wali; na mile to `""`. set me waqt hamesha badhta jaata hai.

- **e.g.** `set(foo,bar,1) · get(foo,3) -> "bar" · set(foo,bar2,4) · get(foo,5) -> "bar2" · get(foo,0) -> ""`
- **kyun:** 3 se pehle sirf waqt 1 · 5 se pehle waqt 1 aur 4, sabse bada 4 · 0 se pehle kuch nahi

### DRY-RUN (map me daalte hue + har get pe BS)

```
1) set("foo","bar",1)

   mp:   "foo"  ->   idx 0
                    {1, bar}

   get("foo",3):  low=0  high=0
     mid=0 :  waqt 1 <= 3  ->  ans = "bar",  low = 1      (mila, par aage dekho)
     low=1 > high=0  ->  ruk                               ->  "bar"


2) set("foo","bar2",4)        push_back, waqt badhta hai to vector apne aap sorted

   mp:   "foo"  ->   idx 0      idx 1
                    {1, bar}   {4, bar2}

   get("foo",5):  low=0  high=1
     mid=0 :  waqt 1 <= 5  ->  ans = "bar",   low = 1     (mila, par aage dekho)
     mid=1 :  waqt 4 <= 5  ->  ans = "bar2",  low = 2
     low=2 > high=1  ->  ruk                               ->  "bar2"

   get("foo",0):  low=0  high=1
     mid=0 :  waqt 1 > 0   ->  high = -1
     low=0 > high=-1  ->  ruk, ans khaali hi raha          ->  ""

   get("baz",5):  "baz" map me hi nahi                     ->  ""
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar FIRST & LAST / upper_bound ka bhai.
- Yahan "waqt <= timestamp me SABSE BADA" chahiye. First & Last ka pehla wala chahiye ya aakhri wala? ya kaunsa bound, phir ek peeche?
- copy pe waqt [1,4], get(5) aur get(3) pe ungli rakh ke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: set(foo,bar,1), set(foo,bar2,4), get(foo,5) (jawab "bar2"). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, upar FIRST & LAST ka PASS 2 hi.** Shart `== target` ki jagah `waqt <= timestamp`: mila to ans me rakh lo, ruko mat, aur RIGHT.
>
> **Jaal:** mid 0 pe waqt 1 <= 5 mila, wahin ruk gaye to kya aaya? ans shuru me kya, aur foo map me hi na ho to? dekh.

**CODE**
```cpp
class TimeMap
{
public:
    unordered_map<string, vector<pair<int, string>>> mp; // {key, {timestamp, value}}
    TimeMap()
    {
    }

    void set(string key, string value, int timestamp)
    {
        mp[key].push_back({timestamp, value});
    }

    string get(string key, int timestamp)
    {
        if (mp.find(key) == mp.end())
            return "";

        auto &temp = mp[key];
        int n = temp.size();
        string ans = "";

        int low = 0, high = n - 1;
        while (low <= high)
        {
            int mid = low + (high - low) / 2;
            // ★ waqt <= timestamp mila to ans rakh lo, par ruko mat: low = mid + 1 (aage dekho).
            //   e.g. temp = {1,a} {2,b} {3,c} {5,d} {7,e},  get(key, 6):
            //     mid=2: waqt 3 <= 6 -> ans = c, low = 3   (yahin ruk jaate to jawab c, GALAT)
            //     mid=3: waqt 5 <= 6 -> ans = d, low = 4   (aage dekha to behtar mila)
            //     mid=4: waqt 7 >  6 -> high = 3, loop khatam -> jawab d (6 se chhota SABSE BADA waqt)
            if (temp[mid].first <= timestamp)
            {
                ans = temp[mid].second;
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }
        return ans;
    }
};
```

**Milte-julte (mann ho to):** LC-1146 Snapshot Array



████████████████████████████████

#### ── FAMILY: ROTATED (ek comparison se kaunsa half sorted / pivot kidhar, wahi half rakho) ──

### ▸ SEARCH IN ROTATED (LC-33)

**SAWAAL** Ek sorted array (sab alag number) ko kisi jagah se ghuma diya gaya hai, jaise [4,5,6,7,0,1,2]. Usme target ka index lautao, na mile to -1. O(log n) me.

- **e.g.** `[4,5,6,7,0,1,2], target=0 -> 4`
- **kyun:** [0,1,2,4,5,6,7] ghum ke [4,5,6,7,0,1,2] bana, 0 ab index 4 pe hai
- **aur e.g.** `[4,5,6,7,0,1,2], target=3 -> -1` · `[1], target=0 -> -1` · `[5,1,3], target=3 -> 2`

```
idx:  0  1  2  3 | 4  5  6
val:  4  5  6  7 | 0  1  2
      4 se 7 tak | gira, phir 0 se 2
do sorted tukde; 0 doosre tukde ke shuru me, index 4
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [3,1], target = 1 (jawab 1). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> low, high, while (low <= high), mid
> nums[mid] == target -> return
> if (nums[low] <  ya  <= nums[mid])          <- low = mid = 0: akela dabba sorted hai?
>     target low..mid ke beech? (>  ya  >= nums[low])
>                                             <- [4,5,6,7,0,1,2], target 4: 4 khud low pe baitha
>         haan -> high = mid-1, nahi -> low = mid+1
> else (right sorted): target mid..high ke beech? -> low = mid+1, warna high = mid-1
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `nums[low] < nums[mid]`
>   **Copy pe:** [3,1], target 1 pe nums[low] < nums[mid] chalao: low = mid = 0, shart sach hui? phir kaunsa aadha sorted maana, kya lautaya? ek akela dabba sorted hai ya nahi? dekh.
> - Pehle likha tha: range me `target > nums[low]`
>   **Copy pe:** [4,5,6,7,0,1,2], target 4 pe range ki shart target > nums[low] rakho: mid 3 pe 4 > 4 sach? kaunsa aadha phenka, 4 kahan baitha tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `nums[low] < nums[mid]`  ->  **Sahi:** `nums[low] <= nums[mid]`  **Kyun:** `low == mid` pe left aadha ek hi element, wo bhi sorted; `<` se `[3,1], 1` pe -1, sahi 1.
> - range me `target > nums[low]`  ->  **Sahi:** `target >= nums[low]` (aur right me `<= nums[high]`)  **Kyun:** boundary khud answer ho sakti (`[4,5,6,7,0,1,2], 4` pe `>` se -1, sahi 0); mid pe `<` / `<=` farak nahi, wo pehle hi return.
>
> </details>

**CODE**
```cpp
int search(vector<int> &nums, int target) { // [4,5,6,7,0,1,2] me target ka index, nahi -> -1
    int n = nums.size();
    int low = 0;
    int high = n - 1;
    while (low <= high) {                   // <= : akela element bacha tab bhi check
        int mid = low + (high - low) / 2;
        if (nums[mid] == target)
            return mid;
        // ★ <= (< nahi): 2 bache to low==mid, left half = sirf mid, wo sorted hi hai. [3,1], 1 -> < se -1 (sahi 1)
        if (nums[low] <= nums[mid]) {       // LEFT half sorted
            if (target >= nums[low] && target <= nums[mid])   // ★ >= nums[low] ZARURI: target low pe
                high = mid - 1;             //   khud ho sakta, warna miss ([4,5,6,7,0,1,2], 4 -> -1)
            else
                low = mid + 1;
        }
        else {                              // warna RIGHT half sorted
            if (target >= nums[mid] && target <= nums[high])  // <= nums[high]: target high pe ho sakta
                low = mid + 1;
            else
                high = mid - 1;
        }
    }
    return -1;                              // har baar aadha kaata -> O(log n)
}
```

**Milte-julte (mann ho to):** LC-81 Search in Rotated Sorted Array II (dohraaye number)



████████████████████████████████

### ▸ FIND MIN IN ROTATED (LC-153)

**SAWAAL** Ek sorted array (sab alag number) ko kisi jagah se ghuma diya gaya hai. Usme sabse chhota number lautao. O(log n) me.

- **e.g.** `[3,4,5,1,2] -> 1`
- **kyun:** 3,4,5 badhte gaye, 1 pe gira -> wahi ghumne ki jagah, wahi min
- **aur e.g.** `[4,5,6,7,0,1,2] -> 0` · `[11,13,15,17] -> 11` (ghuma hi nahi) · `[2,1] -> 1`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ROTATED ka bhai.
- Wahan har mid pe dekha tha kaunsa aadha sorted hai. Yahan target hi nahi, sabse chhota chahiye: mid ko kisse milaoge, low se ya high se?
- copy pe [3,4,5,1,2] aur [11,13,15,17] dono pe chala ke dekh, kaunsi tulna dono me sahi baithti hai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [3,1,2] (jawab 1). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> low, high
> while (low < high  ya  <=)                  <- high = mid ke saath low = high = 1 pe kya hota?
>     mid
>     nums[mid] ko low se  ya  high se?       <- [1,2,3] aur [3,1,2] dono pe chala
>     bada  -> low = mid+1
>     chhota -> high = mid  ya  mid-1         <- mid 1 (value 1) pe mid-1 kiya to 1 bacha?
> return nums[low]
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `high = mid - 1`
>   **Copy pe:** [3,1,2] pe mid 1 (value 1) pe high = mid - 1 karo: ab range me 1 bacha? kya lautaya? dekh.
> - Pehle likha tha: `while (low <= high)`
>   **Copy pe:** [3,1,2] pe high = mid ke saath while (low <= high): low = high = 1 pe mid kya, high kya bana? range chhoti hui? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `high = mid - 1`  ->  **Sahi:** `high = mid`  **Kyun:** mid khud min ho sakta, `[3,1,2]` pe mid-1 se galat 3.
> - `while (low <= high)`  ->  **Sahi:** `while (low < high)`  **Kyun:** `high = mid` ke saath `<=` = infinite loop.
>
> </details>

**CODE**
```cpp
int findMin(vector<int> &nums) {            // target nahi, khud MIN -> mid ko HIGH se compare
    int low = 0, high = nums.size() - 1;
    while (low < high) {                    // ★ low<high: high=mid ke saath <= = infinite loop
        int mid = low + (high - low) / 2;
        if (nums[mid] > nums[high])
            low = mid + 1;                  // mid bada -> min right me, mid khud nahi
        else
            high = mid;                     // ★ high=MID (mid-1 NAHI): mid khud min ho sakta
    }                                       //   ([3,1,2] pe mid-1 se galat 3 aata)
                                            //   e.g. [3,1,2]  (sahi jawab 1):
                                            //     low 0, high 2 -> mid 1: nums[1] = 1 > nums[2] = 2? nahi -> high = 1
                                            //     mid 0: nums[0] = 3 > nums[1] = 1 -> low = 1
                                            //     low 1 == high 1 -> loop ruka -> nums[1] = 1
                                            //     <= likha: low = high = 1 pe mid 1, 1 > 1 nahi -> high = 1 -> wahi baar-baar (INFINITE, GALAT)
    return nums[low];
}
```


#### ── FAMILY: BS-on-ANSWER (koko · ship · split: SHELL same, sirf RANGE + solve(mid) alag) ──

```
     // array nahi, ANSWER-range pe BS. solve(mid) feasible? -> chhota try (high=mid-1), warna low=mid+1
     // SHARED SHELL (teeno bilkul same):
     //    ans = -1                                   // koi mid feasible na nikle to -1
     //    while (low <= high)                         // <= : low==high wala aakhri candidate bhi test
     //        mid = low + (high - low) / 2
     //        solve(mid) ? (ans = mid, high = mid - 1) : low = mid + 1   // feasible nahi: mid bekaar
     // FARAK sirf 2: (a) RANGE (low, high)  (b) solve(mid) ka formula (greedy count <= limit?)
```

```
BS KYUN LAGTA (koko se):  piles = [3,6,7,11], h = 8  ->  jawab 4

BRUTE: speed 1, 2, 3, ... 11 sab try karo, jo pehli chal jaaye wahi jawab.
PAR ek baat sach hai: speed 6 se 8 ghante me kha liya, to 7, 8, ... 11 se bhi kha lega (tez hi to kha raha).
                      speed 3 se nahi hua, to 2, 1 se bhi nahi hoga (aur dheere).
to line aisi dikhti:   speed:  1    2    3  |  4    5    6 ... 11
                               nahi nahi nahi | HAAN HAAN HAAN ... HAAN     -> pehla HAAN chahiye

isliye mid pe EK check, aur ek KONA poora kaat do:
  low=1  high=11  mid=6 : 1+1+2+2 = 6 ghante <= 8  HAAN -> ans = 6, 6..11 sab kaat do   -> high = 5 (aur chhota try)
  low=1  high=5   mid=3 : 1+2+3+4 = 10 > 8         NAHI -> 1..3 sab kaat do            -> low = 4
  low=4  high=5   mid=4 : 1+2+2+3 = 8 <= 8         HAAN -> ans = 4                     -> high = 3, ruko
  jawab 4  (11 speed ki jagah sirf 3 check)

TEENO ME YAHI BAAT:
  koko  : speed  k se kha liya   -> k se badi har speed se bhi khaayega
  ship  : capacity C se D din me ho gaya -> C se badi har capacity se bhi hoga
  split : sabse bada tukda <= X rakh ke k tukde ban gaye -> X se bade har X pe bhi banenge

PEHCHAAN: sawaal bole "kam se kam X" aur upar wali baat sach ho (X badha to kaam aasaan) -> BS on answer.

ISI FAMILY KE AUR (kahani alag, shell wahi):
  LC-1283 smallest divisor   : divisor d se jod <= threshold hua -> bade d se bhi hoga       range 1 .. max
  LC-1482 m bouquets         : d din me m guldaste ban gaye -> zyada din me bhi banenge      range min .. max din
  LC-2187 min time for trips : t time me trips poori -> zyada time me bhi                    range 1 .. min * target
  LC-1552 magnetic balls     : ULTA: doori d rakh ke balls aa gayi -> chhoti doori pe bhi aayengi,
                               "max" maanga hai -> HAAN pe BADA try (ans = mid, low = mid + 1)  range 1 .. max - min
```

**Milte-julte (mann ho to):** LC-154 Find Minimum in Rotated Sorted Array II



████████████████████████████████

### ▸ KOKO BANANAS (LC-875)

**SAWAAL** piles[] me kelon ke dher hain aur h ghante hain. Koko har ghante ek dher se k kele khaati hai (dher me kam bache hon to bas wahi). Saare kele h ghante me khatam karne ke liye sabse kam speed k kitni chahiye, wo lautao.

- **e.g.** `piles=[3,6,7,11], h=8 -> 4`
- **kyun:** k=4 -> 1+2+2+3 = 8 ghante, chal gaya · k=3 -> 1+2+3+4 = 10 > 8, nahi chalega
- **aur e.g.** `[30,11,23,4,20], h=5 -> 30` · `[30,11,23,4,20], h=6 -> 23`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **PEHLE RANGE (low, high) COPY PE** · piles = [3,6,7,11], h = 8
> 1. Sabse KAM speed kitni ho sakti? 0 lo to ek ghante me kitne kele khaaye? to low kya?
> 2. Sabse ZYADA speed ki zaroorat kitni? 11 se zyada speed se kuch fayda, jab ek ghante me ek hi dher?
> 3. Teeno (Koko / Ship / Split) ki range ek saath milao: kahan 1, kahan max, kahan jod? kyun?
>
> <details><summary>Nikaal liya? Ab milao</summary>
>
> low = 1 (speed 0 = kuch nahi khaata, upar se divide by zero) · high = 11 = max(piles) (ek ghante me sabse badi dheri bhi khatam; isse tez ka fayda nahi)
>
> </details>

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: piles = [3,6,7,11], h = 8 (jawab 4). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> low = 0  ya  1,  high = max(piles)          <- low 0 pe piles[i] / mid?
> ans = -1
> while (low <= high)
>     mid
>     solve(mid): hours (int  ya  long long) += ceil(piles[i] / mid)  ya  (piles[i] + mid - 1) / mid
>                                             <- speed 3 pe 7 kele: 7 / 3 int me pehle hi kya bana?
>     haan -> ans = mid, high = mid-1 (chhota try)
>     nahi -> low = mid+1
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `low = 0`
>   **Copy pe:** piles = [1], h = 1 pe low = 0, high = 1: pehla mid kya aaya? 1 / mid kya hai, speed 0 se kele khatam honge? dekh.
> - Pehle likha tha: `ceil(piles[i] / mid)`
>   **Copy pe:** speed 3 pe 7 kele: 7 / 3 int me kya aaya, ceil ne us pe kya kiya? haath se 7 kele 3 ki speed se kitne ghante? dekh.
> - Pehle likha tha: hours `int`
>   **Copy pe:** paper pe nahi dikhega: arab kele wale bahut saare dher ho to ghanton ka jod hours ke type me samaata? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `low = 0`  ->  **Sahi:** `low = 1`  **Kyun:** 0 pe `piles[i] / mid` divide by zero.
> - `ceil(piles[i] / mid)`  ->  **Sahi:** `ceil((double)piles[i] / mid)` ya `(piles[i] + mid - 1) / mid`  **Kyun:** int / int pehle hi floor (`7/3 = 2`), ceil ko kuch milta hi nahi.
> - hours `int`  ->  **Sahi:** `long long`  **Kyun:** bade piles pe ghante ka jod int se bahar.
>
> </details>

**CODE**
```cpp
bool solve(vector<int> &piles, int h, int mid) {
    long long hours = 0;                    // long long: bade piles pe sum overflow
    for (int i = 0; i < piles.size(); i++)
        hours += ceil((double)piles[i] / mid);   // ★ double cast PEHLE: int/int pehle hi floor (7/3=2)
                                            //   ya integer: (piles[i] + mid - 1) / mid (safe, prefer)
    return hours <= h;                      // hours = sum ceil(piles[i] / mid) <= h ?
}

int minEatingSpeed(vector<int> &piles, int h) {
    int low = 1;                            // ★ low=1: 0 pe piles[i]/mid = divide by zero
    int high = *max_element(begin(piles), end(piles));   // high = max: ek ghante me sabse badi dheri
    int ans = -1;                           // [3,6,7,11], h=8 -> 4
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (solve(piles, h, mid)) {
            ans = mid;
            high = mid - 1;                 // feasible -> chhota try
        }
        else
            low = mid + 1;
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-1283 Find the Smallest Divisor Given a Threshold · LC-1482 Minimum Number of Days to Make m Bouquets



████████████████████████████████

### ▸ SHIP WITHIN D DAYS (LC-1011)

**SAWAAL** weights[] me packet ka wazan diya hai. Inhe isi kram me D din me bhejna hai, aur ek din ka kul wazan jahaaz ki capacity se zyada nahi ho sakta. Sabse kam capacity kitni chahiye, wo lautao.

- **e.g.** `weights=[3,2,2,4,1,4], D=3 -> 6`
- **kyun:** 6 se [3,2] [2,4] [1,4] = 3 din · 5 se [3,2] [2] [4,1] [4] = 4 din, zyada
- **aur e.g.** `[1,2,3,4,5,6,7,8,9,10], D=5 -> 15` · `[1,2,3,1,1], D=4 -> 3`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar KOKO ka bhai.
- Koko ka poora dhaancha (range, mid, "chalega?" pe chhota try) yahan bhi chalega?
- neeche ka peela dabba range nikalwayega: Koko jaisi hi hai ya badli? kyun?
- socho: solve() me Koko me ghante gine the, yahan kya ginoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **PEHLE RANGE (low, high) COPY PE** · weights = [3,10,2], D = 2
> 1. Capacity 3 ho to 10 wala packet jahaaz pe chadhega? to sabse kam capacity kitni ho sakti (low)?
> 2. Sab packet EK hi din me bhejo to kitni capacity? usse zyada ki zaroorat kabhi padegi (high)?
> 3. Koko se farak: wahan low 1 tha, yahan kyun nahi?
>
> <details><summary>Nikaal liya? Ab milao</summary>
>
> low = 10 = max(weights) (sabse bhaari packet akela chadhna chahiye) · high = 15 = jod (sab ek din me) · Koko me ek dher kai ghante me kha sakte, yahan packet toot nahi sakta, isliye low = max
>
> </details>

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: weights = [3,10], D = 2 (jawab 10). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, upar KOKO wala shell hi.** Badla sirf range aur solve:
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> low  = 0  ya  sabse bhaari packet (max)?   <- [3,10]: capacity 3 pe 10 wala packet chadhega?
> high = sab ek din me = jod                 <- isse zyada capacity ki zaroorat padegi?
> solve(mid): days = 0  ya  1, sum
>     for w: if (sum + w > mid) days++, sum = 0;  sum += w   <- pehla din bhi din hai?
>     return days <= D
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `days = 0`
>   **Copy pe:** [3,10], capacity 10 pe days = 0 se gino: 3 chadha, 10 pe naya din -> days kitna? picture me kitne din lage? dekh.
> - Pehle likha tha: `low = 0`
>   **Copy pe:** [3,10], D = 2 pe low = 0 se BS chalao: capacity 3 pe solve ne haan bola? 10 wala packet 3 capacity me chadha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `days = 0`  ->  **Sahi:** `days = 1`  **Kyun:** aakhri din ka load bhi gina jaana chahiye.
> - `low = 0`  ->  **Sahi:** `low = max(weights)`  **Kyun:** sabse bhaari packet akela chadhna chahiye; `[3,10], D=2` me 0 se 3 aata, sahi 10.
>
> </details>

**CODE**
```cpp
bool solve(vector<int> &weights, int D, int mid) {
    int days = 1;                           // ★ day=1: aakhri din ka load bhi gino
                                            //   e.g. weights [3,2,2,4,1,4], mid 6  (sahi: 3 din):
                                            //     3 -> sum 3 · 2 -> sum 5 · 2: 5 + 2 = 7 > 6 -> days 2, sum 2
                                            //     4 -> sum 6 · 1: 6 + 1 = 7 > 6 -> days 3, sum 1 · 4 -> sum 5
                                            //     loop khatam -> days 3 (pehla din shuru se gina)
                                            //     days = 0 se: 2 aata -> D = 2 me bhi "ho jaayega" (GALAT)
    int sum = 0;
    for (auto &w : weights) {
        if (sum + w > mid) {                // aaj w chadhaya to capacity tooti -> agla din
            days++;
            sum = 0;
        }
        sum += w;
    }
    return days <= D;
}

int shipWithinDays(vector<int> &weights, int days) {
    int low = *max_element(begin(weights), end(weights));   // ★ low=max: sabse bhaari packet akela chadhe
                                                            //   e.g. weights [1,10], days 2  (sahi jawab 10):
                                                            //     low = max = 10 -> 10 se kam capacity kabhi try hi nahi
                                                            //     low = 1 likha: mid 1 -> 1: sum 1 · 10: 1 + 10 > 1 -> days 2, sum = 10
                                                            //     (capacity 1 ki naav pe 10 chadh gaya) -> days 2 <= 2 -> "feasible"
                                                            //     -> jawab 1 (GALAT)
    int high = accumulate(begin(weights), end(weights), 0); // high=sum: ek din me sab
    int ans = -1;
    while (low <= high) {                   // SHELL wahi
        int mid = low + (high - low) / 2;
        if (solve(weights, days, mid)) {
            ans = mid;
            high = mid - 1;
        }
        else
            low = mid + 1;
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-2064 Minimized Maximum of Products Distributed to Any Store



████████████████████████████████

### ▸ SPLIT ARRAY LARGEST SUM (LC-410)

**SAWAAL** Ek array ko k lagaatar hisson me todna hai. Har tareeke me sabse bade hisse ka jod dekho. Aisa todo ki ye sabse bada jod jitna ho sake chhota ho, aur wo jod lautao.

- **e.g.** `[7,2,5,10,8], k=2 -> 18`
- **aur e.g.** `[1,2,3,4,5], k=2 -> 9` · `[1,4,4], k=3 -> 4`
- saare split (har split ki cost = uske tukdon me sabse bada sum):

```
[7]          | [2,5,10,8]   ->  7 , 25  -> cost 25
[7,2]        | [5,10,8]     ->  9 , 23  -> cost 23
[7,2,5]      | [10,8]       -> 14 , 18  -> cost 18
[7,2,5,10]   | [8]          -> 24 ,  8  -> cost 24
```

cost 25, 23, 18, 24 -> sabse chhoti 18 -> jawab 18. 14 aur 18 do alag jawab nahi, EK hi split ke do tukde; us split ki cost 18 hi ginegi, 14 kabhi nahi.

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SHIP ka bhai.
- Ship me din aur capacity the; yahan hisse aur sabse bada jod. Kaun kiski jagah baitha?
- Ship ka solve() yahan bina badle chalega? copy pe [7,2,5,10,8], k=2 pe ek mid leke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **PEHLE RANGE (low, high) COPY PE** · nums = [7,2,5,10,8], k = 2
> 1. Koi bhi hissa kam se kam kitna bada hoga? 10 akela kisi na kisi hisse me jaayega na? to low?
> 2. Poora array EK hissa ho to jod kitna? usse bada jawab kabhi ho sakta (high)?
> 3. Ship se milao: din = hisse, capacity = sabse bada hissa; range same kyun?
>
> <details><summary>Nikaal liya? Ab milao</summary>
>
> low = 10 = max(nums) · high = 32 = jod · bilkul Ship wali range (D din = k hisse)
>
> </details>

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [2,2,2], k = 2 (jawab 4). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, upar SHIP hi (D din = k hisse).** Sirf solve likhne ka tareeka alag:
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> solve(mid): sum, count = 0  ya  1
>     for i: sum += nums[i];  if (sum > mid) count++, sum = 0  ya  nums[i]
>                                             <- mid 3: limit todne wala 2 kis tukde me gina?
>     return count <= k
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `count = 0`
>   **Copy pe:** [2,2,2], mid 6 pe count = 0 se gino: ek bhi kaat nahi laga, count kitna? picture me tukde kitne? dekh.
> - Pehle likha tha: limit tootne pe `sum = 0`
>   **Copy pe:** [2,2,2], mid 3 pe limit tootne pe sum = 0 karo: limit todne wala 2 kis tukde me gina? kitne tukde aaye, 3 chal gaya? picture me 2 + 2 ek tukde me 3 ki limit pe aata? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `count = 0`  ->  **Sahi:** `count = 1`  **Kyun:** aakhri tukda bhi ginti me chahiye.
> - limit tootne pe `sum = 0`  ->  **Sahi:** `sum = nums[i]`  **Kyun:** wahi element naye tukde ka pehla hai.
>
> </details>

**CODE**
```cpp
bool solve(vector<int> &nums, int k, int mid) {
    int sum = 0, count = 1;                 // ★ count=1 se START: warna aakhri tukda chhoot jaata
    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];
        if (sum > mid) {
            count++;
            sum = nums[i];                  // ★ sum = x (0 nahi): limit todne wala x naye tukde ka pehla
                                            //   e.g. [7,2,5,10,8], k 2, mid 15  (sahi: 15 nahi chalega, jawab 18):
                                            //     7 -> sum 7 · 2 -> 9 · 5 -> 14 · 10 -> 24 > 15 -> count 2, sum = 10
                                            //     8 -> sum 18 > 15 -> count 3, sum = 8
                                            //     count 3 > k 2 -> 15 fail
                                            //     sum = 0 likha: 24 pe sum 0 (10 gayab) -> 8 -> count 2 -> 15 "chalega" -> jawab 14 (GALAT)
        }
    }
    return count <= k;
}

int splitArray(vector<int> &nums, int k) {
    int low = *max_element(begin(nums), end(nums));   // low=max: bada element akela
    int high = accumulate(begin(nums), end(nums), 0); // high=sum: k=1 poora
    int ans = -1;
    while (low <= high) {                   // SHELL wahi
        int mid = low + (high - low) / 2;
        if (solve(nums, k, mid)) {
            ans = mid;
            high = mid - 1;
        }
        else
            low = mid + 1;
    }
    return ans;
}
```

**Milte-julte (mann ho to):** GFG Allocate Minimum Pages (Book Allocation) · GFG Painter's Partition



████████████████████████████████

#### ── FAMILY: HALF-DISCARD (array pura sorted nahi, phir bhi ek comparison se aadha safe discard) ──

### ▸ FIND PEAK ELEMENT (LC-162)

**SAWAAL** Ek array diya hai. Peak wo number hai jo apne dono padosiyon se bada ho (array ke bahar ko minus infinity maano). Kisi bhi ek peak ka index lautao. O(log n) me.

- SHART (LC-162): do padosi kabhi barabar nahi (nums[i] != nums[i+1]). Isi se teesra case (barabar) aata hi nahi; [1,1] pe loop atak jaata
- **e.g.** `[1,2,1,3,5,6,4] -> 5 (ya 1)`
- **kyun:** index 5 pe 6 -> padosi 5 aur 4 dono chhote · index 1 pe 2 bhi (1 aur 1 se bada)
- **aur e.g.** `[1,2,3,1] -> 2` · `[1] -> 0`

```
idx:   0   1   2   3   4   5   6
val:   1   2   1   3   5   6   4
           ^               ^
     peak (1 < 2 > 1)       peak (5 < 6 > 4)
sabse bada nahi maanga, koi bhi ek peak ka index chalega (1 ya 5)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,3,2] (jawab 1). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> (pehle sort karein?)                        <- sort ke baad 3 ka index kya bacha?
> low, high
> while (low < high  ya  <=)                  <- [1,2]: low = high = 1 pe nums[mid+1] kahan?
>     mid;  nums[mid] ko mid-1 se  ya  mid+1 se?
>     chadhaai -> low = mid+1
>     dhalaan  -> high = mid  ya  mid-1       <- mid 1 (3) pe mid-1 kiya to 3 bacha?
> return low
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: O(log n) dekh ke pehle sort
>   **Copy pe:** [1,3,2] ko sort karo. peak ka index kya aaya, aur asli array me 3 kis index pe tha? dekh.
> - Pehle likha tha: `high = mid - 1`
>   **Copy pe:** [1,3,2] pe mid 1 (3) pe dhalaan, high = mid - 1 karo: 3 range me bacha? kya lautaya, wo peak hai? dekh.
> - Pehle likha tha: `while (low <= high)`
>   **Copy pe:** [1,2] pe while (low <= high): low = high = 1 pe nums[mid + 1] kahan hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - O(log n) dekh ke pehle sort  ->  **Sahi:** sort nahi, seedha mid vs `mid + 1`  **Kyun:** sort kiya to index hi badal jaate, aur index hi lautana hai.
> - `high = mid - 1`  ->  **Sahi:** `high = mid`  **Kyun:** mid khud peak ho sakta.
> - `while (low <= high)`  ->  **Sahi:** `while (low < high)`, `return low`  **Kyun:** `high = mid` ke saath `<=` atak jaata; `<` me `mid + 1` hamesha andar, low == high = peak.
>
> </details>

> [!IMPORTANT]
> **PEHCHAAN:** array SORTED NAHI, phir bhi O(log n) maanga = binary search. Mid pe dekh ke ek aadha phenk sako (chadhaai -> choti right me pakka) to BS lagta hai, sorted hona zaroori nahi.

**CODE**
```cpp
int findPeakElement(vector<int> &nums) {    // peak = dono padosi se bada; edges ke bahar -inf
    int n = nums.size();
    int low = 0, high = n - 1;
    while (low < high) {                    // low<high: high=mid se atke nahi, aur mid+1 hamesha andar
        int mid = low + (high - low) / 2;
        if (nums[mid] < nums[mid + 1])
            low = mid + 1;                  // CHADHAAI -> peak RIGHT me (mid peak nahi, right bada)
        else if (nums[mid] > nums[mid + 1])
            high = mid;                     // ★ DHALAAN -> mid KHUD ya left: high = mid (mid-1 NAHI)
                                            //   e.g. [1,3,2,1]  (sahi jawab 1):
                                            //     low 0, high 3 -> mid 1: nums[1] = 3 > nums[2] = 2 -> dhalaan -> high = 1
                                            //     mid 0: nums[0] = 1 < nums[1] = 3 -> low = 1
                                            //     low 1 == high 1 -> jawab 1
                                            //     high = mid - 1 likha: mid 1 pe high = 0 -> jawab 0, nums[0] = 1 peak nahi (GALAT)
    }
    return low;                             // low==high pe converge = peak, edges apne aap
}
```

**Milte-julte (mann ho to):** LC-852 Peak Index in a Mountain Array · LC-1901 Find a Peak Element II



████████████████████████████████

### ▸ SINGLE ELEMENT IN SORTED ARRAY (LC-540)

**SAWAAL** Ek SORTED array me har number theek do baar aata hai, sirf ek number akela (ek baar) hai. Wo akela number lautao. O(log n) me.

- **e.g.** `[1,1,2,3,3,4,4,8,8] -> 2`
- **kyun:** 1,1 jodi · 2 ka jodidaar nahi · baaki 3,3 4,4 8,8 jodi -> 2
- **aur e.g.** `[3,3,7,7,10,11,11] -> 10` · `[1] -> 1`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar PEAK ka bhai (poora sorted hone ka kaam nahi, ek tulna se aadha phenko).
- Peak me mid ko padosi se milaya tha. Yahan mid ko kisse milaoge?
- copy pe index likh ke dekh: akele number se PEHLE jodiyan kis index se shuru hoti hain (even / odd), aur BAAD me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,1,2] (jawab 2). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> akele se PEHLE jodi (even, odd) index pe, akele ke BAAD jodi (odd, even) -> mid pe dekho badlaav ho chuka ya nahi
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> size 1 ho to?                               <- [7]
> low, high, while (low <= high)
>     mid;  mid == 0 ho to?                   <- [2,3,3]: nums[-1]?
>     mid even: nums[mid] == nums[mid-1] -> high = mid-1, warna low = mid+1
>     mid odd:  ulta
> return nums[low]  ya  nums[high]            <- loop ke baad low kahan, array me hai?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `return nums[low]`
>   **Copy pe:** [1,1,2] chalao: loop khatam pe low aur high kahan hain? nums[low] array me hai? dekh.
> - Pehle likha tha: `mid == 0` pe bhi `nums[mid - 1]`
>   **Copy pe:** [2,3,3] chalao: high 0 pe aaya to mid 0 bana. nums[mid - 1] = nums[-1] kahan hai? dekh.
> - Pehle likha tha: size 1 ka check nahi
>   **Copy pe:** [7] pe dekh: ek hi dabba, mid - 1 dekhne layak kuch hai? akele dabbe ka jawab dhoondhne ko BS chahiye? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `return nums[low]`  ->  **Sahi:** `return nums[high]`  **Kyun:** dono branch mid REJECT karte, high khud single pe rukta.
> - `mid == 0` pe bhi `nums[mid - 1]`  ->  **Sahi:** `mid == 0` pe seedha `nums[mid]`  **Kyun:** `mid - 1` array ke bahar.
> - size 1 ka check nahi  ->  **Sahi:** size 1 pe seedha `nums[0]`  **Kyun:** akela element hi single hai.
>
> </details>

### TASVEER: [1,1,2,3,3,4,4,8,8] -> 2

```
   idx:    0  1  |  2   |  3  4  |  5  6  |  7  8
   arr:    1  1  |  2   |  3  3  |  4  4  |  8  8
   jodi: (E, O)  | akela| (O, E) | (O, E) | (O, E)

   single se PEHLE jodi (even, odd)  ·  single ke BAAD jodi (odd, even)   <- bas yahi badlaav pakadna

   mid nikalo, peeche wala (mid - 1) dekho:
     mid EVEN aur peeche wala SAME  -> jodi (odd, even) = badlaav ho chuka -> single PEECHE -> high = mid - 1
     mid ODD  aur peeche wala SAME  -> jodi (even, odd) = sab theek      -> single AAGE   -> low  = mid + 1

   low = 0, high = 8  ->  mid = 4 (EVEN)  ->  nums[4] = 3, nums[3] = 3 SAME  ->  high = 3
   low = 0, high = 3  ->  mid = 1 (ODD)   ->  nums[1] = 1, nums[0] = 1 SAME  ->  low = 2
   low = 2, high = 3  ->  mid = 2 (EVEN)  ->  nums[2] = 2, nums[1] = 1 alag  ->  low = 3
   low = 3, high = 3  ->  mid = 3 (ODD)   ->  nums[3] = 3, nums[2] = 2 alag  ->  high = 2
   low = 3 > high = 2  ->  ruko  ->  nums[high] = nums[2] = 2
```

**CODE**
```cpp
int singleNonDuplicate(vector<int> &nums) {
    if (nums.size() == 1)
        return nums[0];                     // akela element hi single, BS ki zarurat nahi
    int n = nums.size();
    int low = 0;
    int high = n - 1;                       // poori array inclusive
    while (low <= high) {                   // <= : low>high pe hi ruko, tab high single pe
        int mid = low + (high - low) / 2;
        if (mid == 0)
            return nums[mid];               // edge: mid-1 = -1 bahar; yahan aaye to single idx 0 pe
        if (mid % 2 == 0) {                 // ★ even mid: single se pehle iska saathi AAGE hota
            if (nums[mid] == nums[mid - 1])
                high = mid - 1;             // saathi peeche = pairing shift ho chuki -> single PEECHE
            else
                low = mid + 1;              // pairing theek -> single aage
        }
        else {                              // odd mid: single se pehle iska saathi PEECHE hota
            if (nums[mid] != nums[mid - 1])
                high = mid - 1;             // saathi peeche nahi = shift ho chuki -> single PEECHE
            else
                low = mid + 1;              // saathi peeche mila = theek -> single aage
        }
    }
    return nums[high];                      // ★ HIGH (low nahi): dono branch mid reject, high single pe
}                                           // [1,1,2,3,3,4,4,8,8]: mid 4 -> 1 -> 2 -> 3 -> high=2 -> 2
```

**Milte-julte (mann ho to):** LC-136 Single Number (bina sorted, XOR)



████████████████████████████████

#### ── FAMILY: 2D-index-map (2D matrix = 1D sorted array, index -> (row, col)) ──

### ▸ SEARCH 2D MATRIX (LC-74)

**SAWAAL** Ek matrix di hai jiski har row sorted hai, aur har row ka pehla number pichhli row ke aakhri number se bada hai (matlab poori matrix ek lambi sorted line hai). Batao target matrix me hai ya nahi, true ya false.

- **e.g.** `[[1,3,5,7],[10,11,16,20],[23,30,34,60]], target=3 -> true`
- **kyun:** 3 pehli row me index 1 pe mil gaya · target=13 hota to 11 aur 16 ke beech, nahi -> false
- **aur e.g.** `same matrix, target=60 -> true` · `target=0 -> false`

```
[  1   3   5   7 ]
[ 10  11  16  20 ]   ->   1  3  5  7 | 10 11 16 20 | 23 30 34 60   (ek lambi sorted line)
[ 23  30  34  60 ]        0  1  2  3    4  5  6  7    8  9 10 11
3 = line ka index 1 = row 0, col 1 -> true
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar BASIC BS ka bhai, bas array 2D me.
- Basic me low = 0, high = n-1 tha. Poori matrix ko ek line maano: high kya hoga?
- mid ek number hai; usse row aur column kaise nikaloge? copy pe 3x4 matrix ke index 0..11 likh ke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>       c0  c1  c2  c3
>  r0 [  1   3   5   7 ]
>  r1 [ 10  11  16  20 ]
>  r2 [ 23  30  34  60 ]
> ```
>
> Copy pe likh: upar ki grid (target = 3, jawab true). Jaal ke liye chhota: matrix = [[1,2,3],[4,5,6]], target = 5 (jawab true).
>
> **Arpan bhai, upar BASIC hi.** Poori matrix ko ek line maano, `high = row * col - 1`.
>
> **Jaal:** line ka mid matrix me `[mid / row  ya  col][mid % row  ya  col]`? mid 4 ko dono se khol ke dekh, 5 kahan mila?
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `matrix[mid / row][mid % row]`
>   **Copy pe:** [[1,2,3],[4,5,6]] dono row ek line me likho, neeche index 0..5. mid 4 ko matrix[mid / row][mid % row] se kholo: [4 / 2][4 % 2] kaunsa cell, matrix me hai? picture me idx 4 kahan tha, ek row me kitne dabbe? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `matrix[mid / row][mid % row]`  ->  **Sahi:** `matrix[mid / col][mid % col]`, `col = matrix[0].size()`  **Kyun:** ek row me `col` cell hain; 3x4, mid=5 -> `[1][1]`, `/3` likha to `[1][2]` galat.
>
> </details>

**CODE**
```cpp
bool searchMatrix(vector<vector<int>> &matrix, int target) {
    int row = matrix.size();
    int col = matrix[0].size();             // col = matrix[0].size(), row nahi
    int low = 0, high = row * col - 1;      // poore matrix ko 1D maano
    while (low <= high) {
        int mid = low + (high - low) / 2;
        // ★ dono jagah COL (row nahi): 3x4, mid=5 -> [1][1]; /3 likha to [1][2] galat
        if (matrix[mid / col][mid % col] == target)   // row = mid / col, col = mid % col
            return true;
        else if (matrix[mid / col][mid % col] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return false;
}
```

**Milte-julte (mann ho to):** LC-240 Search a 2D Matrix II (dhaancha alag: kone se seedhi chaal)



████████████████████████████████

#### ── FAMILY: BS-on-PARTITION / CUT (value pe nahi, 2 sorted array me CUT-position pe BS) ──

### ▸ MEDIAN OF 2 SORTED ARRAYS (LC-4, Hard)

**SAWAAL** Do SORTED array A aur B diye hain. Dono ko milake jo poora sorted array banega, uska median lautao. Kul number odd hon to beech wala, even hon to beech ke do ka average. O(log) me karna hai.

- **e.g.** `A=[1,3,8,9,15], B=[7,11,18,19,21,25] -> 11.0`
- **kyun:** mila ke 1,3,7,8,9,11,15,18,19,21,25 = 11 number -> beech wala (6th) = 11
- **aur e.g.** `[1,3], [2] -> 2.0` · `[1,2], [3,4] -> 2.5`

### DRY RUN: A=[1,3,8,9,15], B=[7,11,18,19,21,25] -> 11

```
A:   1   3   8   9   15            m = 5 (chhota, BS isi pe)
B:   7  11  18  19  21  25         n = 6

chakkar 1:  low = 0, high = 5  ->  Px = 2  ->  Py = (5 + 6 + 1) / 2 - 2 = 4

A:   1   3 |  8   9   15           A pe cut 2 pe
         x1   x3
B:   7  11  18  19 | 21  25        B pe cut 4 pe
                x2   x4
     left = 2 + 4 = 6 number,  right = 3 + 2 = 5 number

   x1 = 3, x3 = 8, x2 = 19, x4 = 21
   x1 <= x4 ?   3 <= 21   haan
   x2 <= x3 ?  19 <= 8    NAHI  ->  A se kam liya  ->  low = Px + 1 = 3

chakkar 2:  low = 3, high = 5  ->  Px = 4  ->  Py = 6 - 4 = 2

A:   1   3   8   9 | 15            A pe cut 4 pe
                 x1  x3
B:   7  11 | 18  19  21  25        B pe cut 2 pe
        x2   x4

   x1 = 9, x3 = 15, x2 = 11, x4 = 18
    9 <= 18 haan,  11 <= 15 haan  ->  sahi cut
   kul 11 = odd  ->  median = max(x1, x2) = max(9, 11) = 11
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: A = [2], B = [1,3] (jawab 2.0). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> m > n ? swap                                <- bade pe BS kiya to Py minus ho sakta?
> low = 0, high = m,  while (low <= high)
>     Px = mid,  Py = (m+n)/2 - Px  ya  (m+n+1)/2 - Px   <- beech wala 2 left me aaya?
>     x1 = A[Px-1], x2 = B[Py-1], x3 = A[Px], x4 = B[Py]   kinaara khaali ho to?   <- Px = 0: A[-1]?
>     x1 <= x4 && x2 <= x3 -> sahi kaat
>         even: (max(x1,x2) + min(x3,x4)) / 2  ya  / 2.0   <- A = [1], B = [2]: (1+2)/2 int me?
>         odd:  max(x1, x2)
>     x1 > x4 -> high = Px-1, warna low = Px+1
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: bade array pe BS
>   **Copy pe:** A = [1,2,3,4,5], B = [6] pe bade A pe BS: pehle Px = 2, Py = 1, phir low = 3 -> Px = 4, Py = (6 + 1) / 2 - 4 = ? B me minus kaat hota? dekh.
> - Pehle likha tha: kinaare pe seedha `A[Px-1]` / `A[Px]`
>   **Copy pe:** A = [2], B = [1,3], Px = 0 pe x1 = A[Px - 1] padho: A[-1] kahan hai? Py = 2 = n pe x4 = B[2]? khaali kinaara kaisa bartaav kare ki compare me rukawat na bane? dekh.
> - Pehle likha tha: even me `/ 2`
>   **Copy pe:** A = [1], B = [2] pe median (1 + 2) / 2 int me kya aaya? haath se beech kya hai? dekh.
> - Pehle likha tha: `Py = (m + n) / 2 - Px`
>   **Copy pe:** A = [2], B = [1,3] (kul 3) pe Py = (m + n) / 2 - Px se chalao: left me kitne number aaye, beech wala 2 left me aaya? max(x1, x2) kya nikla? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - bade array pe BS  ->  **Sahi:** `m > n` to swap, chhote pe BS  **Kyun:** bade pe `Py` minus me chala jaata.
> - kinaare pe seedha `A[Px-1]` / `A[Px]`  ->  **Sahi:** `Px == 0` / `Py == 0` -> `INT_MIN`, `Px == m` / `Py == n` -> `INT_MAX`  **Kyun:** warna `A[-1]` / `A[m]` bahar.
> - even me `/ 2`  ->  **Sahi:** `/ 2.0`  **Kyun:** int division se .5 kat jaata.
> - `Py = (m + n) / 2 - Px`  ->  **Sahi:** `(m + n + 1) / 2 - Px`  **Kyun:** `+1` se odd me beech wala LEFT me aata, jawab `max(x1, x2)` sahi.
>
> </details>

**CODE**
```cpp
double findMedianSortedArrays(vector<int> &A, vector<int> &B) {
    int m = A.size();
    int n = B.size();
    if (m > n)
        return findMedianSortedArrays(B, A);   // ★ chhote pe BS -> Py kabhi -ve nahi, O(log(min(m,n)))
    int low = 0, high = m;                  // high=m: A ke 0 se m tak kitne bhi left me
    while (low <= high) {                   // <= : Px=low==high wala cut bhi try
        int Px = low + (high - low) / 2;    // Px = A-left count (BS isi pe)
        int Py = ((m + n + 1) / 2) - Px;    // ★ +1: odd total pe left me ek zyada
                                            //   e.g. A [1,3], B [2]  (sahi jawab 2):
                                            //     chhota A pe BS: A = [2] (m 1), B = [1,3] (n 2), left me (3 + 1) / 2 = 2
                                            //     Px 0, Py 2: x2 = 3 > x3 = 2 -> low = 1
                                            //     Px 1, Py 1: x1 2, x2 1, x3 INF, x4 3 -> valid -> odd -> max(2,1) = 2
                                            //     +1 bina: left me 3 / 2 = 1 -> Px 0, Py 1 -> max(-INF, 1) = 1 (GALAT)
        int x1 = (Px == 0) ? INT_MIN : A[Px - 1];   // left khaali -> -INF (A[-1] bahar)
        int x2 = (Py == 0) ? INT_MIN : B[Py - 1];
        int x3 = (Px == m) ? INT_MAX : A[Px];       // right khaali -> +INF (A[m] bahar)
        int x4 = (Py == n) ? INT_MAX : B[Py];
        if (x1 <= x4 && x2 <= x3) {         // ★ && : dono cross-check sahi tabhi cut valid
            if ((m + n) % 2 == 0)
                return (max(x1, x2) + min(x3, x4)) / 2.0;   // /2.0: int division se .5 kat jaata
            else
                return max(x1, x2);         // odd -> left ka max
        }
        if (x1 > x4)
            high = Px - 1;                  // A ne ZYADA liya -> cut left khiskao
        else
            low = Px + 1;                   // A ne kam liya
    }
    return 0.0;
}
```


