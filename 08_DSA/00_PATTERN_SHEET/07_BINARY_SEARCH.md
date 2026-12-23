## PATTERN 7 — BINARY SEARCH

> [!CAUTION]
> ## Arpan bhai, ye BINARY SEARCH hai.
>
> **BROAD IDEA:** sorted space -> mid -> aadha kaato -> O(log n). (space array ho ya ANSWER-range).
>
> BS ko poori sorted array nahi chahiye: bas ek comparison se "kaunsa half phenko" tay ho (find-peak bhi).
>
> **Aasaan shabdon me:** mid nikaalo, ek tulna se tay karo kaunsa AADHA phenkna hai. Range array ki ho ya JAWAB ki (Koko).
>
> ★ ARPAN KA NIYAM (26-Nov): sawaal me O(log n) likha ho -> sabse PEHLE binary search socho, sorted ho ya na ho.

**Is file ke upar:** KAB · high = mid ya mid - 1 (RUK) · boundary

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** SORTED + ek jagah / threshold dhoondhna · "MIN / MAX value jisme condition sach" (answer pe BS)
>
> **3 trick:** BS-on-ANSWER (koko) · sorted-half-check (rotated) · 2D-index-map (matrix).

<br>

---

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **high = mid ya high = mid - 1? (EK SAWAAL: "mid KHUD answer ho sakta abhi bhi?")**
>
> $\color{orange}{\textbf{mid KHUD answer ho sakta}}$ -> `high = mid` · $\color{lime}{\textbf{mid pakka answer nahi}}$ -> `high = mid - 1`
>
> | | high | loop |
> |---|---|---|
> | TARGET-REJECT (basic / rotated search: mid != target pakka) | `high = mid-1` | `while (low <= high)` |
> | KHUD-ANSWER (find-peak / find-min-rotated, koi target nahi) | `high = mid` | `while (low < high)` |
>
> **Arpan ke shabd (14-Dec):** `high = mid` tab, jab **mid KHUD bhi answer (candidate) ho sakta** hai. Tab `high = mid - 1` nahi kar sakte, warna answer hi chhoot jaayega. Mid answer ho hi nahi sakta (pakka `!= target`) to `high = mid - 1`, koi dikkat nahi.

<br>

---

<br>

### BOUNDARY RULE

> [!IMPORTANT]
> **BOUNDARY RULE:** jis boundary pe element KHUD answer ho sakta -> equality INCLUDE (>= / <=).
>
> jahan mid==target pehle hi return ho gaya -> < ya <= farak nahi. galat >/< = off-by-one -> chhota dry-run.

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **LOOP KI SHART update se aati hai (motu bhai, 19-Dec, 658 REDO ke baad):**
>
> ```
> high = mid - 1  aur  low = mid + 1    ->  while (low <= high)
> high = mid                            ->  while (low < high)
> ```
>
> **DEADLY COMBINATION: `high = mid` + `while (low <= high)` = LOOP KABHI NAHI RUKTA.**
>
> ```
> test case: nums = [5]   (Find Min Rotated wala code, bas shart <= kar di)
> low = 0, high = 0      0 <= 0  ->  loop ke andar
> mid = 0                nums[0] > nums[high]?  5 > 5 nahi  ->  high = mid = 0
> low = 0, high = 0      kuch nahi badla  ->  phir wahi round  ->  kabhi nahi rukta
> ```
>
> Ratna nahi: chhota example (low = high) leke ek round chala, dikh jaayega. Copy pe: yahi [5] `while (low < high)` se chala, loop me ghusta bhi hai?
>
> **Disha bhi sawaal khud bolta hai (motu bhai, 19-Dec guldaste ke baad, "ye trick hai, dry run nahi"):** "kam se kam" maanga -> HAAN pe left (`high = mid - 1`). "zyada se zyada" maanga -> HAAN pe right (`low = mid + 1`).





<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: BASIC / BOUNDARY  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 5 sawaal EK HI PARIVAAR ke: Binary Search (LC-704) -> Search Insert Position (LC-35) -> Find First and Last Position of Element in Sorted Array (LC-34) -> Lower / Upper Bound (C++ STL) -> Time Based Key-Value Store (LC-981).**
>
> Dhaancha = Binary Search (tera hi code):
> ```
> int low = 0, high = nums.size() - 1;
> while (low <= high) {
>     int mid = low + (high - low) / 2;
>     if (nums[mid] == target)
>         return mid;
>     else if (nums[mid] < target)
>         low = mid + 1;
>     else
>         high = mid - 1;
> }
> return -1;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Binary Search, LC-704):** `while (low < high)` likha tha.
>
> **Raasta:** nums = [5], target = 5   (sahi 0). low = 0, high = 0. Galat shart me rakh ke dekh.
>
> - Loop ek baar bhi andar gaya?
> - 5 dekha gaya? Kya lautaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 0 < 0 nahi, loop chala hi nahi.
> - 5 dekha hi nahi, -1 lautaya. Isliye `while (low <= high)`: aakhri akela number bhi dekhna hai.
>
> </details>
>
> Ab har sawaal me sirf "kya badla":
> ```
> Search Insert Position (LC-35)                     <- upar wala, bas
>     return -1  ki jagah  return low;               (na mila to low = baithne ki jagah)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Search Insert Position, LC-35):** na mila to `return -1` hi chhod diya tha
>
> Yaad aaya? Search Insert me na mila to `low` hi kyun lautate, `high` kyun nahi?
>
> **Raasta:** nums = [1, 3, 5, 6], target = 2   (sahi 1)
>
> ```
> low = 0, high = 3    mid = 1    3 > 2    ->  high = 0
> low = 0, high = 0    mid = 0    1 < 2    ->  low = 1
> low = 1, high = 0    loop khatam
> ```
>
> 2 ko 1 aur 3 ke beech baithna hai, yaani index 1 pe.
>
> - Us jagah kaun khada hai, low ya high?
> - Doosra kahan khada hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - low. low = 1, 2 wahin baithega. Isliye `return low;`
> - high = 0 pe, wahan 1 hai jo 2 se chhota hai.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Search Insert Position, LC-35):** `high = nums.size()` rakha, bina -1 (20-Jun).
>
> **Raasta:** wahi nums, target = 7. low = high = 4 pe pahuncha, mid = 4.
>
> - Aakhri index gin. Kitna hai?
> - To nums[4] kahan hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3.
> - Array ke bahar. Isliye `high = nums.size() - 1`.
>
> </details>
>
> ```
> Lower / Upper Bound (C++ STL)                      <- apna code nahi, STL; neeche UNGLI KI TABLE
>     lower_bound(v.begin(), v.end(), x) - v.begin()     pehla >= x
>     upper_bound(v.begin(), v.end(), x) - v.begin()     pehla >  x
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Lower / Upper Bound):** "barabar aaye to hamesha lower_bound" bola (10-Dec).
>
> **Raasta:** [1, 3, 5, 5, 5, 8, 10] me "5 se CHHOTE YA BARABAR" kitne?
>
> - Pehle haath se gin. Kitne?
> - `lower_bound(5)` ki ungli kahan ruki? Kitna diya?
> - `upper_bound(5)` ki ungli kahan ruki? Kitna diya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 5 number: 1, 3, 5, 5, 5.
> - Pehle 5 pe. 2 diya, wo sirf chhote hain (galat).
> - Saare 5 ke baad, 8 pe. 5 diya (sahi).
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Lower / Upper Bound):** "5 se chhote ya barabar" me upper_bound = 4 sahi nikaala, phir n se ghata diya.
>
> **Raasta:** [1, 3, 3, 3, 6, 8]   (n = 6). Ungli index 4 (6) pe.
>
> - Chhote wale ungli ke left baithe hain ya right?
> - Left me kitne hain, gin.
> - `n - index` kitna aaya? Wo kise gin raha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Left me.
> - 4 number, yaani index 4 hi jawab.
> - 6 - 4 = 2. Wo right wale (BADE) gin raha hai.
>
> </details>
>
> **Find First and Last (LC-34) aur Time Based (LC-981): pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ BINARY SEARCH (LC-704)

**SAWAAL**

Ek SORTED array aur ek target diya hai.
target kis index pe hai wo lautao, na mile to -1. O(log n) me karna hai.

**Example 1**
```
Input:  nums = [-1,0,3,5,9,12], target = 9
Output: 4
Kyun:   index :  0  1  2  3  4  5
        nums  : -1  0  3  5  9  12
        9 index 4 pe baitha hai.
```

**Example 2**
```
Input:  nums = [-1,0,3,5,9,12], target = 2
Output: -1
Kyun:   0 ke baad seedha 3 hai, 2 kahin nahi. Mila hi nahi, isliye -1.
```

**Example 3**
```
Input:  nums = [5], target = 5
Output: 0
Kyun:   ek hi number hai, wahi 5, index 0 pe.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (target = 5)
>
> ```
> index:   0  1  2  3  4   5
> nums :  -1  0  3  5  9  12
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3   (5 index 3 pe baitha hai)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> low | high | mid | nums[mid] | ab kidhar
>  0  |  5   |  2  |    3      | 3 < 5  -> index 0, 1, 2 phenko: low = 3
>  3  |  5   |  4  |    9      | 9 > 5  -> index 4, 5 phenko:    high = 3
>  3  |  3   |     |           | low = high, ek hi index bacha -> ruk jaaun ya ek round aur?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Loop ki shart aisi kya ho ki low = high wala aakhri index bhi dekha jaaye? `[5]`, target 5 pe chala ke dekh.
> 2. low, high dono 2 arab ke paas hon to `low + high` int me samaayega? mid aise kaise nikaaloge ki ye jod banana hi na pade?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har round ek hi sawaal:** beech wala chhota hai ya bada, kaunsa aadha phenkun. Ek-ek karke dekhna mana, har baar aadha kaato (O(log n)).
> - **`while (low <= high)`:** low = high wala aakhri index bhi dekho. `<` se `[5]` pe loop chalta hi nahi -> -1 (sahi 0).
> - **`mid = low + (high - low) / 2`:** `(low + high) / 2` bade low + high pe overflow.
> - **`low = mid + 1` / `high = mid - 1`:** mid khud target nahi (pehle hi check ho gaya), to usko bhi phenko. Loop ke bahar = nahi mila -> -1.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `while (low < high)` ([5] pe loop hi nahi) · `mid = (low + high) / 2` (bade low + high pe overflow, copy pe nahi dikhta)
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



<br>

<p align="center">████████████████</p>

<br>

### ▸ SEARCH INSERT POSITION (LC-35)

**SAWAAL**

Ek SORTED array (sab alag number) aur ek target diya hai.
target mile to uska index lautao.
Na mile to wo index lautao jahan target daalne se array sorted bana rahe.

**Example 1**
```
Input:  nums = [1,3,5,6], target = 2
Output: 1
Kyun:   index :  0  1  2  3
        nums  :  1  3  5  6
        2 nahi mila. 1 aur 3 ke beech baithega, yaani 3 ki jagah: index 1.
```

**Example 2**
```
Input:  nums = [1,3,5,6], target = 5
Output: 2
Kyun:   5 mil gaya, index 2 pe.
```

**Example 3**
```
Input:  nums = [1,3,5,6], target = 7
Output: 4
Kyun:   7 sabse bada, sabse aakhir me baithega: 6 ke baad, index 4.
```

**Example 4**
```
Input:  nums = [1,3,5,6], target = 0
Output: 0
Kyun:   0 sabse chhota, sabse pehle baithega: index 0.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar BASIC BS ka bhai.
- Basic me target na mile to -1 lautaya tha. Yahan na mile to kya lautana hai?
- copy pe [1,3,5,6], target 2 chala: loop khatam hone pe low aur high kahan khade hain? inme se kaunsa "daalne ki jagah" hai?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (target = 2)
>
> ```
> index:  0  1  2  3
> nums :  1  3  5  6
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1   (2 nahi hai, 1 aur 3 ke beech baithega)
> ```
>
> **▸ CODE KI TARAH CHAL** (upar BASIC BS hi hubahu)
>
> ```
> low | high | mid | nums[mid] | ab kidhar
>  0  |  3   |  1  |    3      | 3 > 2  -> high = 0
>  0  |  0   |  0  |    1      | 1 < 2  -> low = 1
>  1  |  0   |     |           | range khaali, loop khatam, 2 mila hi nahi -> ab kya lautaun?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 2 ko index 1 pe daalna tha. Loop ke baad low kis index pe, high kis pe? Dono me se kaun daalne ki jagah pe hai? Basic jaisa -1 lautaya to jawab mila?
> 2. Target 7 (sabse bada, jagah 4) aur target 0 (sabse chhota, jagah 0) pe bhi chala: wahi ungli wahan bhi sahi jagah pe ruki?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **loop wahi basic BS:** farak sirf loop ke baad.
> - **`return low`:** na mila to low = pehla `nums >= target` = daalne ki jagah (7 pe 4, 0 pe 0 bhi).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> na mile to `return -1` (sawaal daalne ki jagah maangta)
>
> - 20-Jun: high = nums.size() (bina -1) aur while (low <= high). [1,3,5,6], target 7: low = high = 4 pe mid = 4, nums[4] array ke bahar. high = n - 1 + <=, loop ke baad return low.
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
}
```

**Milte-julte (mann ho to):** LC-744 Find Smallest Letter Greater Than Target



<br>

<p align="center">████████████████</p>

<br>

### ▸ FIND FIRST AND LAST POSITION OF ELEMENT IN SORTED ARRAY (LC-34)

**SAWAAL**

Ek SORTED array (number dohraye ho sakte hain) aur ek target diya hai.
target jahan PEHLI baar aur AAKHRI baar aata hai, wo dono index lautao.
Na mile to {-1, -1}. O(log n) me karna hai.

**Example 1**
```
Input:  nums = [5,7,7,8,8,10], target = 8
Output: {3, 4}
Kyun:   index :  0  1  2  3  4  5
        nums  :  5  7  7  8  8  10
        8 pehli baar index 3 pe aaya, aakhri baar index 4 pe. Isliye {3, 4}.
```

**Example 2**
```
Input:  nums = [5,7,7,8,8,10], target = 6
Output: {-1, -1}
Kyun:   5 ke baad seedha 7 hai, 6 kahin nahi. Mila hi nahi, isliye {-1, -1}.
```

**Example 3**
```
Input:  nums = [1], target = 1
Output: {0, 0}
Kyun:   ek hi 1 hai, index 0 pe. Wahi pehla, wahi aakhri.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> PASS 2 se pehle `low`, `high` reset nahi · mila to dono pointer hilaaye (idx 0 chhoot jaata) · `ans.push_back(mid)` (har mile pe naya number)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(First and Last Position, LC-34) JAAL: pehla pass khatam, seedha doosra pass.**
>
> **Raasta:** nums = [5, 7, 7, 8, 8, 10], target = 8   (sahi {3, 4})
>
> ```
> pehla pass khatam       ans[0] = 3,   low = 3, high = 2
> doosra pass             while (3 <= 2)  ->  loop chala hi nahi
> ans = {3, -1}           (galat)
> ```
>
> - Doosra pass shuru hua to low aur high kahan khade the?
> - Doosra loop kitni baar chala?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Wahin jahan pehle pass ne chhoda: low = 3, high = 2.
> - Ek baar bhi nahi. ans[1] -1 hi reh gaya. Isliye RESET: `low = 0, high = nums.size() - 1;`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(First and Last Position, LC-34):** mila to low aur high DONO hila diye.
>
> **Raasta:** wahi nums, pehla pass. mid = 4 pe 8 mila. Dono hilaye: low = 5, high = 3.
>
> - Loop aage chala ya wahin ruk gaya?
> - Index 3 pe bhi 8 hai. Wo kabhi dikha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Wahin ruk gaya, 5 <= 3 nahi.
> - Nahi dikha. ans[0] = 4 reh gaya (sahi 3).
> - Pehla chahiye to sirf high hilao. Aakhri chahiye to sirf low.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [5, 7, 7, 8, 8, 10], target = 8</b> (low, high, mid kahan khade)</summary>
>
> ```
> PEHLA PASS (pehla 8 chahiye)
>
> KADAM 1    low = 0, high = 5    mid = 0 + (5 - 0) / 2 = 2
>   index        0     1     2     3     4     5
>   nums         5     7     7     8     8     10
>                ^           ^                 ^
>               low         mid               high
>            7 < 8    ->  8 right me
>            low 0 se 3 pe gaya, high 5 pe hi KHADA
>
> KADAM 2    low = 3, high = 5    mid = 3 + (5 - 3) / 2 = 4
>   index        0     1     2     3     4     5
>   nums         5     7     7     8     8     10
>                                  ^     ^     ^
>                                 low   mid   high
>            8 == 8   ->  ans[0] = 4,  par LEFT me aur ho sakta
>            high 5 se 3 pe gaya, low 3 pe hi KHADA
>
> KADAM 3    low = 3, high = 3    mid = 3 + (3 - 3) / 2 = 3
>   index        0     1     2     3     4     5
>   nums         5     7     7     8     8     10
>                                  ^
>                                 low
>                                 mid
>                                 high
>            8 == 8   ->  ans[0] = 3,  par LEFT me aur ho sakta
>            high 3 se 2 pe gaya, low 3 pe hi KHADA
>
> low = 3, high = 2    3 <= 2 ?  nahi, loop khatam
>
> ---- RESET: low 3 se 0 pe, high 2 se 5 pe ----
>
> DOOSRA PASS (aakhri 8 chahiye)
>
> KADAM 4    low = 0, high = 5    mid = 0 + (5 - 0) / 2 = 2
>   index        0     1     2     3     4     5
>   nums         5     7     7     8     8     10
>                ^           ^                 ^
>               low         mid               high
>            7 < 8    ->  8 right me
>            low 0 se 3 pe gaya, high 5 pe hi KHADA
>
> KADAM 5    low = 3, high = 5    mid = 3 + (5 - 3) / 2 = 4
>   index        0     1     2     3     4     5
>   nums         5     7     7     8     8     10
>                                  ^     ^     ^
>                                 low   mid   high
>            8 == 8   ->  ans[1] = 4,  par RIGHT me aur ho sakta
>            low 3 se 5 pe gaya, high 5 pe hi KHADA
>
> KADAM 6    low = 5, high = 5    mid = 5 + (5 - 5) / 2 = 5
>   index        0     1     2     3     4     5
>   nums         5     7     7     8     8     10
>                                              ^
>                                             low
>                                             mid
>                                             high
>            10 > 8   ->  8 left me
>            high 5 se 4 pe gaya, low 5 pe hi KHADA
>
> low = 5, high = 4    5 <= 4 ?  nahi, loop khatam
>
> ans = {3, 4}
> ```
>
> </details>

<details><summary>DRY-RUN ([5,7,7,8,8,10], target 8) (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar BASIC BS ka bhai.
- Basic me mila to turant return. Yahan mila aur ruk gaye to pehla 8 mila ya aakhri?
- copy pe [5,7,7,8,8,10], target 8: pehla mid kis 8 pe aaya? pehla 8 chahiye to phir kidhar chalna padega, aakhri chahiye to kidhar?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (array copy pe likh, phir har line ke neeche wala mid chala; atka tabhi neeche CODE khol)
>
> ```
> index:  0  1  2  3  4  5
> nums :  5  7  7  8  8  10        target = 8          jawab {3, 4}
>
> vector<int> ans(2, -1);          size pata hai (2), slot pehle se bane
>                                  8 na mile to {-1, -1} apne aap
>                                  push_back NAHI: har mile pe naya number     <- YAHAN FISLA THA
>
>
> low = 0,  high = nums.size() - 1         5, aakhri INDEX
>
>
> PASS 1, PEHLA 8          jab tak low <= high,  mid = low + (high - low) / 2
>
>     nums[mid] == target    ->  ans[0] = mid;
>                                high = mid - 1;
>                                return NAHI: mid likh lo, aur LEFT jao
>                                sirf high hilao, dono nahi     <- YAHAN FISLA THA
>
>         mid 4 (8)              8 mila                                    ans[0] = 4
>                                par index 3 pe bhi 8 hai, LEFT dekho      high = 4 - 1 = 3
>
>     nums[mid] < target     ->  low = mid + 1;
>
>         mid 2 (7)              7 < 8, array sorted hai, to 8 right me    low = 2 + 1 = 3
>
>     warna                  ->  high = mid - 1;
>                                is pass me aaya hi nahi
>
>
> RESET                    low = 0, high = nums.size() - 1;
>                          pass 1 ne low 3, high 2 pe chhoda: 3 <= 2 nahi, loop chalta hi nahi
>                          <- YAHAN FISLA THA
>
>
> PASS 2, AAKHRI 8         wahi loop, bas mila to ULTI taraf
>
>     nums[mid] == target    ->  ans[1] = mid;
>                                low = mid + 1;
>
>         mid 4 (8)              8 mila                                    ans[1] = 4
>                                iske baad bhi 8 ho sakta, RIGHT dekho     low = 4 + 1 = 5
>
>     nums[mid] < target     ->  low = mid + 1;
>
>         mid 2 (7)              7 < 8, 8 right me                         low = 2 + 1 = 3
>
>     warna                  ->  high = mid - 1;
>
>         mid 5 (10)             10 > 8, 8 left me                         high = 5 - 1 = 4
>
>
> return ans;              {3, 4}
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **do pass kyun:** pehla 8 aur aakhri 8 do alag jagah hain. Ek pass left jaata hai, doosra right.
> - **mila to ruko mat kyun:** BS jo 8 pehle pakde wo beech ka bhi ho sakta. Likh lo, phir us taraf aur dekho.
> - **BS hi kyun:** O(log n) maanga. 8 mil ke ek-ek kadam left / right chale to saare 8 hone pe O(n).

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale TIME BASED KEY-VALUE STORE (LC-981) me.
> ```
> sawaal       ek key ki kai value, alag waqt pe. Diye waqt tak ki sabse NAYI value do
> kyun wahi    timestamp tak ka AAKHRI waqt chahiye, yaani sirf PASS 2 (aakhri)
> badla 1      nums[mid] == target     ki jagah    temp[mid].first <= timestamp
> badla 2      ans[1] = mid            ki jagah    ans = temp[mid].second        (index nahi, value)
> badla 3      na mila to -1           ki jagah    ""
> ```

**Milte-julte (mann ho to):** LC-2089 Find Target Indices After Sorting Array



<br>

<p align="center">████████████████</p>

<br>

### ▸ LOWER / UPPER BOUND (C++ STL)

Sirf SORTED list pe. Andar se BS (log n). Normal BS: "x hai ya nahi"; bound: x na bhi ho to bata deta x kahan baithta.
C++: `lower_bound(v.begin(), v.end(), x) - v.begin()` · upper_bound same. x se bada koi nahi -> jawab n (kabhi -1 nahi).

**UNGLI KI TABLE**

```
UNGLI KI TABLE (ungli kahan rukti + ungli ke left / right kya)

              ungli kahan       left (index)             right (n - index)  
lower_bound   pehla >= x        x se CHHOTE              x se BADE YA BARABAR
upper_bound   pehla >  x        x se CHHOTE YA BARABAR   x se BADE

sawaal me "chhote" -> left -> index seedha     "bade" -> right -> n - index

[2, 4, 4, 7, 9]:  lower_bound(4) = 1   ->   2 | 4  4  7  9     (left 1 = 4 se chhote)
                  upper_bound(4) = 3   ->   2  4  4 | 7  9     (right 2 = 4 se bade)
```

<details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>

> **1.** $\color{red}{\textbf{Galti:}}$ "10 se bade ya barabar" pe upper_bound lagaya, jawab theek aaya kyunki list me 10 tha hi nahi
> - **Sahi:** table dekh ke bound chuno; "barabar" kis taraf hai wahi tay karta.
> - **Kyun:** list me 10 hota to upper_bound use chhod deta, ginti ek kam.
>
> **2.** $\color{red}{\textbf{Galti:}}$ "5 se chhote ya barabar" me upper_bound = 4 sahi nikaala, phir usme se n ghataya
> - **Sahi:** "chhote" = left side = index seedha.
> - **Kyun:** n - index sirf right side (bade) ke liye.
>
> **3.** $\color{red}{\textbf{Galti (10-Dec test):}}$ "barabar aaye to hamesha lower_bound" bola
> - **Sahi:** [1,3,5,5,5,8,10] pe "5 se CHHOTE YA BARABAR" = 5, lower_bound(5) = 2 deta (galat), upper_bound(5) = 5.
> - **Kyun:** "barabar" kis TARAF hai (chhote ke saath ya bade ke saath) wahi bound tay karta; shak ho to copy pe ungli chala ke dekh (Arpan: "table ratt ke nahi, hamesha dry run").

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar FIRST & LAST ka bhai.
- First & Last me "pehla 8" aur "aakhri 8" dhoondha tha. lower_bound(8) aur upper_bound(8) un dono se kaise jude?
- copy pe [5,7,7,8,8,10] pe dono ungli rakh ke dekh: kaunsi ungli pehle 8 pe, kaunsi aakhri 8 ke theek baad?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (x = 4)
>
> ```
> index:  0  1  2  3  4
> list :  2  4  4  7  9
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> lower_bound(4) = 1   (pehla jo 4 se bada YA BARABAR)
> upper_bound(4) = 3   (pehla jo 4 se sirf BADA)
> ```
>
> **▸ CODE KI TARAH CHAL** (ungli index 0 se aage)
>
> ```
> index 0   2   4 se bada ya barabar? nahi       -> dono ungli aage
> index 1   4   barabar!  lower_bound ruki = 1   -> upper ko sirf BADA chahiye, aage
> index 2   4   phir barabar                     -> upper aage
> index 3   7   7 > 4     upper_bound ruki = 3   -> left 3 number (2, 4, 4), right 2 (7, 9)
> ```
>
> **▸ PATTERN AAYA?** Haan -> neeche teen list bhar. Nahi -> ye do sawaal copy pe likh:
> 1. "4 se BADE kitne?" aur "4 se CHHOTE YA BARABAR kitne?": kaunsi ungli kaam aayi, aur ginti left se ya right se? Right wale ginne hon to index se kaise niklega?
> 2. lower_bound(10): har number 10 se chhota, koi bada ya barabar nahi. Ungli kahan rukegi, aakhri number pe ya list ke theek bahar? -1 likhoge? 10 se chhote kitne hain, aur ungli ka index kya bata raha?
>
> **▸ AB YE BHI KAR** (7-Dec wali teen list, har number ke neeche index 0 se):
>
> ```
> list 1:  [2, 4, 4, 7, 9]
> list 2:  [1, 3, 3, 3, 6, 8]
> list 3:  [2, 2, 5, 5, 5, 9, 12]
> ```
>
> ```
> list 1:  lower_bound(7)?  lower_bound(1)?  lower_bound(10)?
>          upper_bound(7)?  upper_bound(3)?  upper_bound(9)?  n - upper_bound(4) = ? (matlab?)
> list 2:  3 se CHHOTE kitne?  3 se BADE kitne?  5 se chhote ya BARABAR?  0 se BADE?
> list 3:  5 se BADE?  5 se CHHOTE?  10 se BADE YA BARABAR?
> ```
>
> Har sawaal ki ek line bhar:
>
> ```
> list | sawaal | kaunsa bound(x) | ungli ka index | jawab
> -----+--------+-----------------+----------------+------
>      |        |                 |                |
>      |        |                 |                |
> ```
>
> list 1 pe upper_bound(3): 3 list me hai hi nahi. 3 se bada PEHLA number kaunsa hai? Ungli uspe rakh ke index padh.
> list 3 me "10 se BADE YA BARABAR" pe upper_bound lagaya to bhi jawab sahi aaya? 10 list me hota (jaise `[2, 5, 10, 12]`) tab bhi aata?
>
> **Yahan code nahi, isliye neeche band dabba khol ke mila.**
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ek hi baat:** "barabar" kis taraf hai, chhote ke saath ya bade ke saath, wahi ungli chunta hai. Left wale (chhote) gine to jawab index hi; right wale (bade) = n - index.
> - list 1: lb(7)=3 · lb(1)=0 · lb(10)=5 (kabhi -1 nahi, bada koi nahi to n) · ub(7)=4 · ub(3)=1 · ub(9)=5 · 5 - ub(4)=5-3=2 = 4 se BADE
> - list 2: chhote 3 = lb(3)=1 · bade 3 = 6 - ub(3)=6-4=2 · chhote ya barabar 5 = ub(5)=4 (seedha, ghataana nahi) · bade 0 = 6 - ub(0)=6-0=6
> - list 3: bade 5 = 7 - ub(5)=7-5=2 · chhote 5 = lb(5)=2 · bade ya barabar 10 = 7 - lb(10)=7-6=1 (upper_bound se bhi 1 aaya, par sirf isliye ki 10 list me hai hi nahi)
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `lower_bound(10)` pe atka ("5 likhun ya -1?") · `upper_bound(3)` jaldi me "index 3" bola
>
> </details>

**Milte-julte (mann ho to):** LC-2300 Successful Pairs of Spells and Potions · LC-1351 Count Negative Numbers in a Sorted Matrix



<br>

<p align="center">████████████████</p>

<br>

### ▸ TIME BASED KEY-VALUE STORE (LC-981)

**SAWAAL** Ek class TimeMap: `set(key, value, timestamp)` us waqt pe value rakhe; `get(key, timestamp)` us key ki wo value de jiska waqt `<= timestamp` ho, kai ho to SABSE BADE waqt wali; na mile to `""`. set me waqt hamesha badhta jaata hai.

**Example 1**
```
Input:  set(foo, bar, 1)  ->  get(foo, 3)
Output: "bar"
Kyun:   foo ke paas sirf waqt 1 wali value hai. 1 <= 3, to "bar".
```

**Example 2**
```
Input:  set(foo, bar, 1)  ·  set(foo, bar2, 4)  ->  get(foo, 5)
Output: "bar2"
Kyun:   5 se pehle do waqt hain: 1 aur 4. Sabse bada 4, to uski value "bar2".
```

**Example 3**
```
Input:  set(foo, bar, 1)  ->  get(foo, 0)
Output: ""
Kyun:   0 se pehle (ya 0 pe) koi waqt nahi. Waqt 1 baad me aaya, isliye khaali.
```

**Example 4** (neeche copy wale dabbe me yahi chalega)
```
Input:  set(foo, bar, 1)   ->  get(foo, 1)  ·  get(foo, 3)
        set(foo, bar2, 4)  ->  get(foo, 4)  ·  get(foo, 5)
Output: "bar", "bar", "bar2", "bar2"
Kyun:   pehle foo ke paas sirf waqt 1 hai:
            get(foo, 1)   ->  1 <= 1, barabar bhi chalta      "bar"
            get(foo, 3)   ->  1 <= 3                          "bar"

        ab foo ke paas do waqt hain, 1 aur 4:
            get(foo, 4)   ->  1 aur 4 dono <= 4, bada 4       "bar2"
            get(foo, 5)   ->  1 aur 4 dono <= 5, bada 4       "bar2"
```

<details><summary>DRY-RUN (map me daalte hue + har get pe BS) (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar FIRST & LAST / upper_bound ka bhai.
- Yahan "waqt <= timestamp me SABSE BADA" chahiye. First & Last ka pehla wala chahiye ya aakhri wala? ya kaunsa bound, phir ek peeche?
- copy pe waqt [1,4], get(5) aur get(3) pe ungli rakh ke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (set / get copy pe likh, phir har STEP ke neeche wala get chala; atka tabhi neeche CODE khol)
>
> ```
> set(foo, bar, 1)
> get(foo, 1)    get(foo, 3)          jawab bar, bar
> set(foo, bar2, 4)
> get(foo, 4)    get(foo, 5)          jawab bar2, bar2
>
>
> unordered_map<string, vector<pair<int, string>>> mp;       key -> uske {timestamp, value} ki list
>
>
> set:   mp[key].push_back({timestamp, value});
>         set(foo, bar, 1)      foo -> {1, bar}
>         set(foo, bar2, 4)     foo -> {1, bar} {4, bar2}
>                               sort NAHI: waqt badhta aata, list apne aap sorted
>
>
> get:
>
> STEP 1: mp.find(key) == mp.end()      ->  return "";
>         get(baz, 5)           baz map me hi nahi
>
>
> STEP 2: is key ki list pe BS
>
>     auto &temp = mp[key];
>     ans = ""                          "" kyun: koi waqt na chale to yahi lautega
>     low = 0,  high = n - 1            n = temp.size(), yahan 0 aur 1
>
>     while (low <= high)
>         mid = low + (high - low) / 2;
>
>         temp[mid].first <= timestamp  ->  ans = temp[mid].second;
>                                           low = mid + 1;
>
>             get(foo, 5):   low 0, high 1, mid 0
>                                1 <= 5, chal gaya                      ans = bar
>                                ruko mat, isse NAYA waqt right me ho sakta     low = 0 + 1 = 1
>
>                            low 1, high 1, mid 1
>                                4 <= 5, ye aur naya                    ans = bar2
>                                aur right dekho                        low = 1 + 1 = 2, khatam
>
>         warna                         ->  high = mid - 1;
>
>             get(foo, 0):   low 0, high 1, mid 0
>                                1 > 0, waqt 1 abhi aaya hi nahi
>                                isse PURANA chahiye, left jao          high = 0 - 1 = -1
>
>
> STEP 3: return ans;
>         get(foo, 5)  ->  bar2         get(foo, 0)  ->  ""  (ans khaali hi raha)
> ```
>
> <details open><summary>$\color{#3FB950}{\large\pmb{\mathbf{ARPAN\ BHAI,\ YAHAN\ TU\ NAHI\ FISLA}}}$</summary>
>
> pehli baar me 19/19 (28-Nov raat), abhi koi fisla nahi. Redo me phisle to yahan likhna.
>
> </details>

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **map me list kyun:** get pe seedha usi key ki list mile, baaki key se matlab nahi.
> - **BS kyun:** us list me waqt sorted hai, aur timestamp tak ka AAKHRI waqt chahiye.
> - **FIRST & LAST ka doosra pass kyun:** wahan bhi mila to ruke nahi the, likh ke right gaye the.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar FIND FIRST AND LAST (LC-34) me. Iske neeche koi bhai nahi, parivaar yahin khatam.

**Milte-julte (mann ho to):** LC-1146 Snapshot Array



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: BASIC / BOUNDARY  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MAXIMUM TEAM SIZE, upar wale LOWER / UPPER BOUND se ginti ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: har bande pe khade ho. Sab me se wo hatao jo uske aane se PEHLE khatam, aur jo uske jaane ke BAAD shuru.**
>
> **KAB:** har bande / interval ke liye "kitne usse chhote / pehle / baad" GINNA ho. Brute = har ek pe khade hoke baaki sab gino (n^2). Baar-baar SAME = poori list ghoomna -> list ek baar SORT, phir har ginti BOUND se. Kul n log n.
>
> **Yaad hai?** 5-Dec raat, thake hue bhi, copy pe [4,7] pe khade hoke khud nikaala: 5 - 1 - 1 = 3. Aur 6-Dec tune kaha: "sabse pehle sawaal samjho, seedha pattern pe mat koodo."
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MAXIMUM TEAM SIZE (HackerRank, Walmart OA 5-Dec)

Code: [07_BINARY_SEARCH/18_maximum_team_size.cpp](../07_BINARY_SEARCH/18_maximum_team_size.cpp). Na intervals ka sawaal, na two pointer: har bande pe khade hoke ginti, ginti tez = sort + bound.

**SAWAAL**

n employees, i-th `startTime[i]` se `endTime[i]` tak kaam karta hai.
Do employee tabhi baat kar sakte hain jab unke working hours OVERLAP karein.
Team tabhi banti jab team ka KAM SE KAM EK employee baaki SAB se baat kar sake.
Aisi team ka maximum size lautao.

**Example 1**
```
Input:  start = [1,6,4,3,1], end = [2,7,5,8,2]
Output: 3
Kyun:   index :   0      1      2      3      4
        banda : [1,2]  [6,7]  [4,5]  [3,8]  [1,2]
        banda [3,8] ke ghanton me [4,5] aur [6,7] aate -> team {[3,8], [4,5], [6,7]} = 3.
        dono [1,2] to 3 se pehle hi khatam, [3,8] se baat nahi. unki apni team sirf 2.
```

**Example 2**
```
Input:  start = [1,2], end = [3,4]
Output: 2
Kyun:   [1,3] aur [2,4] dono 2 se 3 tak saath kaam karte, baat ho jaati.
        dono ek team = 2.
```

**Example 3**
```
Input:  start = [1,5], end = [2,6]
Output: 1
Kyun:   [1,2] 2 pe khatam, [5,6] 5 pe shuru. kabhi saath nahi, baat nahi.
        team me sirf ek banda = 1.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> start / end dekhte hi intervals family, line sweep pe kooda (2 aaya, chahiye 3) · sirf sabse bada dabba X banaya · `lower_bound` STARTS pe, `upper_bound` ENDS pe (test 4 `[1,3] [2,4]` pe 1) · `upper_bound(201) = 0` bola (index aur ginti mila di)
>
> (6-Dec, pehli baar) sorted starts `[1,2,4,6,8]` pe socha `upper_bound(3)` "4 6 8" dega, yaani bade wale / unki ginti. Asal me wo INDEX deta: 2. Bade kitne = n - index = 5 - 2 = 3. `lower_bound` = pehla index jahan `>=`, `upper_bound` = pehla index jahan `>`.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Maximum Team Size):** `lower_bound` STARTS pe aur `upper_bound` ENDS pe laga diya, 1 aaya.
>
> **Raasta:** start = [1, 2], end = [3, 4]   (sahi 2). Ungli [1,3] pe.
>
> - "Mujhse PEHLE KHATAM kaun": khatam hone ka waqt kis list me likha hai?
> - "Mere BAAD SHURU kaun": shuru ka waqt kis list me likha hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Khatam = ENDS me. Wahan mere start ka lower_bound.
> - Shuru = STARTS me. Wahan mere end ka upper_bound.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Maximum Team Size):** `upper_bound` ke jawab ko bade walon ki GINTI samjha (6-Dec).
>
> **Raasta:** sorted STARTS = [1, 2, 4, 6, 8], upper_bound(3). Ungli 4 pe rukti.
>
> - Uska index kitna?
> - 3 se bade number haath se gin, kitne?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Index 2.
> - 3 number (4, 6, 8). Bound INDEX deta hai, isliye bade kitne = n - index = 5 - 2 = 3.
>
> </details>

> [!NOTE]
> **TASVEER**
>
> **NUMBER LINE PE DEKH (22-Dec, REDO se pehle yahi copy pe banaya):** start = [1,6,4,3,1], end = [2,7,5,8,2]
> ```
> time          1   2   3   4   5   6   7   8
>
> i=0  [1,2]    |===|
> i=1  [6,7]                        |===|
> i=2  [4,5]                |===|
> i=3  [3,8]            |===================|     <- is pe khade ho
> i=4  [1,2]    |===|
> ```
> ```
> [1,2]   2 pe khatam, main 3 pe aaya     -> nahi
> [6,7]   mere andar                      -> haan
> [4,5]   mere andar                      -> haan
> [1,2]   2 pe khatam, main 3 pe aaya     -> nahi
>
> total 5
> meri line ke PEECHE wale hata do   : 2  (dono [1,2])
> meri line ke AAGE wale hata do     : 0
> 5 - 2 - 0 = 3
> ```
> **Tera nichod (22-Dec):** "meri line pe jo overlap ho raha wahi chahiye. Uske peeche wale hata do, uske aage wale hata do." Overlap wale gin-ne nahi padte, bas do taraf ke hatane padte hain.
>
> **Ye upar ke LOWER / UPPER BOUND (C++ STL) block pe khada hai. Pehle wahan ki table yaad kar:**
> ```
> lower_bound(x) = pehla >= x     ->  index      = x se CHHOTE kitne   (left, index seedha)
> upper_bound(x) = pehla >  x     ->  n - index  = x se BADE kitne     (right, n - index)
> ```
>
> - **`lb` = "pehle khatam":** sorted ENDS me mere start ka lower_bound. Left wale = jinka end mere start se CHHOTA.
> - **`up` = "baad me shuru":** sorted STARTS me mere end ka upper_bound. Right wale = jinka start mere end se BADA.
>
> **WAHI [3,8] PE BOUND CHALA:** (upar number line me jispe khade the)
> ```
> mujhse PEHLE KHATAM kaun?        mera start = 3, ENDS me dhoondho
> sorted ENDS     2   2   5   7   8
> index           0   1   2   3   4
>                         ^
>                 lower_bound(3)      index 2   ->  left me 2 bande (dono [1,2])      lb = 2
>
> mere BAAD SHURU kaun?            mera end = 8, STARTS me dhoondho
> sorted STARTS   1   1   3   4   6
> index           0   1   2   3   4   5
>                                     ^
>                 upper_bound(8)      index 5   ->  right me 5 - 5 = 0 bande          up = 0
>
> 5 - 2 - 0 = 3       wahi jo number line pe gina tha
> ```
>
> ```
> test case (5-Dec copy wala): start = [1, 4, 2, 8, 6], end = [3, 7, 5, 10, 9]
> sorted ENDS   = [3, 5, 7, 9, 10]
> sorted STARTS = [1, 2, 4, 6, 8]
> ```
>
> Copy pe likh: tera 5-Dec wala [4,7] pe khada: 5 - 1 - 1 = 3.
>
> - Kaun pehle khatam? Kaun baad me shuru?
> - Dono sorted list pe ungli kahan rukti?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pehle khatam [1,3]. Baad me shuru [8,10].
> - Ungli:
>
> ```
> ENDS    3   5   7   9   10       lower_bound(4)
>             ^
>          index 1       ->  pehle khatam = 1
>
> STARTS  1   2   4   6   8        upper_bound(7)
>                         ^
>                      index 4       ->  baad me shuru = 5 - 4 = 1
> ```
>
> </details>

<details><summary>TASVEER (bande ki timeline) (dry run ke baad khol)</summary>

```
time:  1  2  3  4  5  6  7  8
0      [==]                        1 -> 2
4      [==]                        1 -> 2
3            [==================]  3 -> 8   <- X: iske andar 4-5 aur 6-7 aate
2               [==]               4 -> 5
1                     [==]         6 -> 7
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (bande copy pe likh, phir har STEP ke neeche [3,8] aur [1,2] pe khade ho ke chala; atka tabhi neeche CODE khol)
>
> ```
> index:    0      1      2      3      4        banda = (start, end), us ghante se us ghante tak kaam
> banda : [1,2]  [6,7]  [4,5]  [3,8]  [1,2]      baat tabhi jab ghante OVERLAP karein
>
> jawab 3
>
>
> STEP 1: start aur end ki copy, dono ko sort (ek baar)
>
>     s = startTime, sort      1  1  3  4  6       STARTS
>     e = endTime,   sort      2  2  5  7  8       ENDS
>     ans = INT_MIN                                max chahiye
>
>
> STEP 2: har bande pe khade ho (i = 0 se n - 1, n = 5). Gino kaun baat NAHI kar sakta
>
>     lb = pehle KHATAM hue     ENDS me mere start ka lower_bound, index seedha
>         lower_bound(begin(e), end(e), startTime[i]) - e.begin()
>             i = 3, [3,8]      lower_bound(3) = index 2    left me dono [1,2], pehle khatam. lb = 2
>             i = 0, [1,2]      lower_bound(1) = index 0    1 se pehle koi khatam nahi. lb = 0
>                               ENDS kyun: khatam ka waqt wahin likha   <- YAHAN FISLA THA (STARTS pe)
>
>     up = baad me SHURU hue    STARTS me mere end ka upper_bound, n - index
>         n - (upper_bound(begin(s), end(s), endTime[i]) - s.begin())
>             i = 3, [3,8]      upper_bound(8) = index 5    5 - 5 = 0, mere baad koi nahi. up = 0
>             i = 0, [1,2]      upper_bound(2) = index 2    5 - 2 = 3, [6,7] [4,5] [3,8]. up = 3
>                               n - index kyun: bound INDEX deta, ginti nahi     <- YAHAN FISLA THA
>
>     ans = max(ans, n - up - lb);
>             i = 0, [1,2]      5 - 3 - 0 = 2      pehla banda, abhi yahi max             ans = 2
>             i = 3, [3,8]      5 - 0 - 2 = 3      3 > 2, isse badi team mili             ans = 3
>             baaki i = 1, 2, 4 pe bhi 2 hi aata, ans nahi badalta
>                               sirf sabse LAMBE bande pe nahi, har bande pe   <- YAHAN FISLA THA
>
>
> STEP 3: return ans;           3
> ```
>
> - Dushman: `[1,100] [200,201] [200,202] [200,203]`. Sirf sabse LAMBA [1,100] ko X banaya to team kitni? [200,201] ko banaya to? STARTS = [1, 200, 200, 200] me `upper_bound(201)` ka index kya, aur 201 ke baad shuru kitne? Index aur ginti ek hi cheez hai?

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **hatane wale kyun gino:** overlap ke kai roop hote, par NAHI milne wale sirf do tarah ke: pehle khatam, ya baad me shuru.
> - **sort + bound kyun:** har bande pe sabko dekhna n^2. Sorted list me ungli rakhte hi ginti mil jaati.
> - **do alag list kyun:** khatam hone ka sawaal ENDS se, shuru hone ka sawaal STARTS se.

<details><summary>DRY RUN (start = [1,6,4,3,1], end = [2,7,5,8,2], n = 5) (dry run ke baad khol)</summary>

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

</details>

<details><summary>DRY RUN 2 — DUSHMAN (start = [1,200,200,200], end = [100,201,202,203], n = 4; 7-Dec copy pe) (dry run ke baad khol)</summary>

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

</details>

<details open><summary><b>CODE</b> (tera, 7-Dec, 12/12)</summary>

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
        // starttime ko dekhna hai, end me kitne khatam ho rahe hain
        int lb = lower_bound(begin(e), end(e), startTime[i]) - e.begin();

        // endtime ko dekhna hai, start me
        int up = n - (upper_bound(begin(s), end(s), endTime[i]) - s.begin());
        // ★ n - index: bound INDEX deta, ginti nahi. starts [1,200,200,200] pe upper_bound(201) = 4 (index),
        // ★ 201 ke baad shuru = 4 - 4 = 0. Index ko hi ginti maana to 4 aata = galat
        ans = max(ans, n - up - lb);
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai. (Bound ki ungli wali table upar LOWER / UPPER BOUND me.)

<br>
<br>
<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: ROTATED  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Search in Rotated Sorted Array (LC-33) -> Find Minimum in Rotated Sorted Array (LC-153).**
>
> Dhaancha (dono me same, tera hi code): mid pe khade ho ke dekho KAUNSA AADHA sorted hai
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ SEARCH IN ROTATED SORTED ARRAY (LC-33)

**SAWAAL**

Ek sorted array (sab alag number) ko kisi jagah se ghuma diya gaya hai, jaise [4,5,6,7,0,1,2].
Usme target ka index lautao, na mile to -1. O(log n) me.

**Example 1**
```
Input:  nums = [4,5,6,7,0,1,2], target = 0
Output: 4
Kyun:   index :  0  1  2  3  4  5  6
        nums  :  4  5  6  7  0  1  2
        asli [0,1,2,4,5,6,7] tha, ghum ke ye bana. 0 ab index 4 pe hai.
```

**Example 2**
```
Input:  nums = [4,5,6,7,0,1,2], target = 3
Output: -1
Kyun:   3 array me hai hi nahi.
```

**Example 3**
```
Input:  nums = [5,1,3], target = 3
Output: 2
Kyun:   3 index 2 pe hai (asli [1,3,5] tha, ghum ke [5,1,3] bana).
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `nums[low] < nums[mid]` (akela dabba bhi sorted) · range me `target > nums[low]` (target low pe ho sakta)
>
> (19-Jun) range ki shart ulti: `nums[low] > target && nums[mid] < target` (target 0 aur 2 pe -1 aaya) · phir chain likha `nums[low] > target <= nums[mid]`: C++ me chain nahi chalta, do tulna `&&` se jodo
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Search in Rotated, LC-33) JAAL 1: `nums[low] < nums[mid]` likha, `<=` nahi.**
>
> **Raasta:** nums = [3, 1], target = 1   (sahi 1)
>
> ```
> low = 0, high = 1, mid = 0       nums[0] = 3, target nahi
> nums[low] < nums[mid] ?          3 < 3  nahi    ->  RIGHT aadha sorted maan liya
> target >= nums[mid] ?            1 >= 3  nahi   ->  high = mid - 1 = -1
> loop khatam  ->  -1              (galat)
> ```
>
> low aur mid ek hi jagah the, left aadhe me sirf ek number.
>
> - Akela number sorted hai ya nahi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan, sorted hi hai. Isliye `nums[low] <= nums[mid]`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Search in Rotated, LC-33):** range ki shart ulti `nums[low] > target && nums[mid] < target` (19-Jun).
>
> **Raasta:** nums = [4, 5, 6, 7, 0, 1, 2], mid = 3. Sorted aadha 4 5 6 7. Is aadhe ke andar ka koi number le, jaise 5.
>
> - 5, 4 se bada hai ya chhota? 7 se?
> - Galat shart me 5 rakh: `4 > 5 && 7 < 5`. Sach ya jhooth?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 4 se bada, 7 se chhota.
> - Jhooth. 5 andar hai, phir bhi galat aadhe me chale gaye.
> - Dono sire bhi shaamil: `target >= nums[low] && target <= nums[mid]`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [4, 5, 6, 7, 0, 1, 2], target = 0</b> (kaunsa aadha sorted, kaun hila)</summary>
>
> ```
> KADAM 1    low = 0, high = 6, mid = 3
>   index        0     1     2     3     4     5     6
>   nums         4     5     6     7     0     1     2
>                ^                 ^                 ^
>               low               mid               high
>            nums[low] <= nums[mid] ?   4 <= 7 haan   ->  LEFT aadha sorted: 4  5  6  7
>            0 isme aata ?   4 se 7 ke beech nahi   ->  ye aadha phenko
>            low 0 se 4 pe gaya, high 6 pe hi KHADA
>
> KADAM 2    low = 4, high = 6, mid = 5
>   index        0     1     2     3     4     5     6
>   nums         4     5     6     7     0     1     2
>                                        ^     ^     ^
>                                       low   mid   high
>            nums[low] <= nums[mid] ?   0 <= 1 haan   ->  LEFT aadha sorted: 0  1
>            0 isme aata ?   0 se 1 ke beech haan   ->  isi me raho
>            high 6 se 4 pe gaya, low 4 pe hi KHADA
>
> KADAM 3    low = 4, high = 4, mid = 4
>   index        0     1     2     3     4     5     6
>   nums         4     5     6     7     0     1     2
>                                        ^
>                                       low
>                                       mid
>                                       high
>            nums[4] == 0   mil gaya   ->  return 4
> ```
>
> </details>

<details><summary>Ghume array ki tasveer (dry run ke baad khol)</summary>

```
idx:  0  1  2  3 | 4  5  6
val:  4  5  6  7 | 0  1  2
      4 se 7 tak | gira, phir 0 se 2
do sorted tukde; 0 doosre tukde ke shuru me, index 4
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (array copy pe likh, phir har line ke neeche wala mid chala; atka tabhi neeche CODE khol)
>
> ```
> index:  0  1  2  3  4  5  6
> nums :  4  5  6  7  0  1  2        target = 0          jawab index 4
>
> ghuma hua: "mid chhota / bada" se seedha aadha nahi phenk sakte
>
> low = 0,  high = n - 1             0 aur 6
>
> jab tak low <= high,  mid = low + (high - low) / 2.  Har mid pe:
>
>     nums[mid] == target        ->  return mid;
>         mid 4 (0)                  0 == 0, mil gaya, return 4
>
>     nums[low] <= nums[mid]     ->  LEFT aadha sorted
>         low 0 (4), mid 3 (7)       4 <= 7 haan      4 5 6 7 sorted
>         <= kyun: 2 bache to low == mid, akela number bhi sorted. [3, 1], target 1
>                                                                                  <- YAHAN FISLA THA
>
>         target >= nums[low] && target <= nums[mid]     ->  high = mid - 1;
>         low 4 (0), mid 5 (1)       0 >= 0 aur 0 <= 1 haan, isi aadhe me          high = 5 - 1 = 4
>         >= kyun: target low pe khud ho sakta (jaise yahan 0)                     <- YAHAN FISLA THA
>
>         warna                                          ->  low = mid + 1;
>         low 0 (4), mid 3 (7)       4 se 7 me 0 nahi, ye aadha phenko             low = 3 + 1 = 4
>
>     warna                      ->  RIGHT aadha sorted
>         [5, 1, 3], target 3:   low 0 (5), mid 1 (1)      5 <= 1 nahi, to 1 3 sorted
>
>         target >= nums[mid] && target <= nums[high]    ->  low = mid + 1;
>         [5, 1, 3], target 3        3 >= 1 aur 3 <= 3 haan, isi aadhe me          low = 1 + 1 = 2
>
>         warna                                          ->  high = mid - 1;
>         target sorted aadhe me nahi, left jao            (teeno example me ye aata nahi)
>
>
> loop khatam                    ->  return -1;
>         [4, 5, 6, 7, 0, 1, 2], target 3      kahin nahi mila, -1
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **aadha sorted kyun dhoondhna:** ghume array me mid ke left ya right, ek aadha hamesha sorted hota hai.
> - **sorted aadhe me hi kyun dekhte:** wahan dono sire dekh ke pakka pata chalta target andar hai ya nahi.
> - **andar nahi to doosra aadha:** isliye har round me ek aadha phenk paate, O(log n).

<details open><summary><b>CODE</b> (poora)</summary>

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
            if (target >= nums[low] && target <= nums[mid])   // ★ >= nums[low] ZAROORI: target low pe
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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale FIND MINIMUM (LC-153) me.
> ```
> sawaal       wahi ghuma hua array, par target nahi, sabse chhota number chahiye
> kyun wahi    mid pe khade ho ke tay karo kaunsa aadha phenkna hai
>
> badla        SEARCH IN ROTATED              FIND MINIMUM
> loop         low <= high                    low < high
> milao        nums[low] <= nums[mid]         nums[mid] > nums[high]      (HIGH se)
> high         mid - 1                        mid                         (mid khud min ho sakta)
> return       mil gaya to mid, warna -1      nums[low]                   (number, index nahi)
> ```

**Milte-julte (mann ho to):** LC-81 Search in Rotated Sorted Array II (dohraaye number)



<br>

<p align="center">████████████████</p>

<br>

### ▸ FIND MINIMUM IN ROTATED SORTED ARRAY (LC-153)

**SAWAAL**

Ek sorted array (sab alag number) ko kisi jagah se ghuma diya gaya hai.
Usme sabse chhota number lautao. O(log n) me.

**Example 1**
```
Input:  nums = [3,4,5,1,2]
Output: 1
Kyun:   3, 4, 5 badhte gaye, phir 1 pe gira. Jahan gira wahi ghumne ki jagah, wahi sabse chhota.
```

**Example 2**
```
Input:  nums = [4,5,6,7,0,1,2]
Output: 0
Kyun:   7 ke baad 0 pe gira. 0 sabse chhota.
```

**Example 3**
```
Input:  nums = [11,13,15,17]
Output: 11
Kyun:   kahin gira hi nahi (ghuma hi nahi), to pehla hi sabse chhota.
```

**Example 4** (neeche copy wale dabbe me yahi chalega)
```
Input:  nums = [3,1,2]
Output: 1
Kyun:   index :  0  1  2
        nums  :  3  1  2
        asli [1,2,3] tha, ghum ke ye bana.
        3 ke baad 1 pe gira, wahi ghumne ki jagah, wahi sabse chhota.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `high = mid - 1` (mid khud min ho sakta) · `while (low <= high)` (high = mid ke saath atakta)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find Minimum in Rotated, LC-153):** `high = mid - 1` likha tha.
>
> **Raasta:** nums = [3, 1, 2]   (sahi 1). mid = 1, wahan 1 khada hai. high = 0 kar diya.
>
> - Ab range me kaun bacha?
> - 1 andar hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sirf 3. Jawab 3 aaya.
> - 1 bahar gaya. mid khud min ho sakta, isliye `high = mid`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find Minimum in Rotated, LC-153):** `while (low <= high)` likha tha.
>
> **Raasta:** wahi nums, low = high = 1 pe ek round chala. mid = 1, high = mid = 1.
>
> - low ya high kuch hila?
> - Loop kabhi rukega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kuch nahi hila.
> - Kabhi nahi. `high = mid` ke saath `while (low < high)`.
>
> </details>
>
> **JAAL 2 (Find Minimum in Rotated, LC-153): mid ko LOW se milaya.**
>
> **Raasta:** nums = [11, 13, 15, 17]   (ghuma hi nahi, sahi 11)
>
> ```
> low = 0, high = 3, mid = 1       nums[mid] > nums[low] ?   13 > 11  haan   ->  low = 2
> low = 2, high = 3, mid = 2       nums[mid] > nums[low] ?   15 > 15  nahi   ->  high = 2
> return nums[2] = 15              (galat)
> ```
>
> 11 pehle hi kadam me phenk diya. Yahi pehla kadam HIGH se milaake chala.
>
> - 13 > 17 ? Phir kaun hila?
> - Kaunsa aadha bacha? 11 andar hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi. high = mid = 1.
> - Left aadha [11, 13] bacha. 11 andar hai.
>
> </details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar ROTATED ka bhai.
- Wahan har mid pe dekha tha kaunsa aadha sorted hai. Yahan target hi nahi, sabse chhota chahiye: mid ko kisse milaoge, low se ya high se?
- copy pe [3,4,5,1,2] aur [11,13,15,17] dono pe chala ke dekh, kaunsi tulna dono me sahi baithti hai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SEARCH IN ROTATED hi, bas target nahi: mid ko sirf HIGH se milao
>
> ```
> index:  0  1  2
> nums :  3  1  2             jawab 1
>
> low = 0, high = nums.size() - 1          0 aur 2
>
>
> jab tak low < high,  mid = low + (high - low) / 2
>                      <= NAHI: high = mid ke saath kabhi nahi rukta  <- YAHAN FISLA THA
>
>     nums[mid] > nums[high]    ->  low = mid + 1;
>
>         mid 0 (3), high 1 (1)     3 > 1 haan, gira mid ke aage
>                                   min right me hai, 3 khud nahi               low = 0 + 1 = 1
>
>     warna                     ->  high = mid;
>
>         mid 1 (1), high 2 (2)     1 > 2 nahi, mid ke aage gira nahi
>                                   min = 1 khud ya uske left me                high = mid = 1
>                                   mid - 1 NAHI: 1 hi bahar chala jaata     <- YAHAN FISLA THA
>
>     low 1, high 1: 1 < 1 nahi, loop khatam
>
>     HIGH se kyun, low se nahi:   [11, 13, 15, 17] me 13 > 11 dekh ke right jaate, 11 hi chala jaata
>
>
> return nums[low];                nums[1] = 1
> ```

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int findMin(vector<int> &nums) {            // target nahi, khud MIN -> mid ko HIGH se compare
    int low = 0, high = nums.size() - 1;
    while (low < high) {                    // ★ low<high: high=mid ke saath <= = infinite loop
        int mid = low + (high - low) / 2;
        if (nums[mid] > nums[high])         // ★ HIGH se milao (low se nahi): bina ghume [11,13,15] me mid 13 > low 11,
                                            //   low se milaate to left phenkte (low = mid + 1), min 11 hi chala jaata
            low = mid + 1;                  // mid bada -> min right me, mid khud nahi
        else
            high = mid;                     // ★ high=MID (mid-1 NAHI): mid khud min ho sakta
    }                                       //   ([3,1,2] pe mid-1 se galat 3 aata)
    return nums[low];
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar SEARCH IN ROTATED me. Iske neeche koi bhai nahi, parivaar yahin khatam.

**Milte-julte (mann ho to):** LC-154 Find Minimum in Rotated Sorted Array II


<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: ROTATED  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: BS ON ANSWER  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 5 sawaal EK HI PARIVAAR ke: Koko Eating Bananas (LC-875) -> Capacity To Ship Packages Within D Days (LC-1011) -> Split Array Largest Sum (LC-410) -> Aggressive Cows (GFG / SPOJ) -> Minimum Number of Days to Make m Bouquets (LC-1482).**
>
> Dhaancha (paanchon me same, tera hi code; Cows me disha ulti): JAWAB pe BS. Chal gaya to aur CHHOTA dhoondho (left).
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ KOKO EATING BANANAS (LC-875)

**SAWAAL** piles[] me kelon ke dher hain aur h ghante hain. Koko har ghante ek dher se k kele khaati hai (dher me kam bache hon to bas wahi). Saare kele h ghante me khatam karne ke liye sabse kam speed k kitni chahiye, wo lautao.

**Example 1**
```
Input:  piles = [3,6,7,11], h = 8
Output: 4
Kyun:   ek ghante me ek hi dher se khaati hai.

        speed 4 (ek ghante me 4 kele):
            3 kele    ->  3               1 ghanta
            6 kele    ->  4, 2            2 ghante
            7 kele    ->  4, 3            2 ghante
            11 kele   ->  4, 4, 3         3 ghante
            kul 1 + 2 + 2 + 3 = 8 ghante        8 <= 8, chal gaya

        speed 3:
            3 kele    ->  3               1 ghanta
            6 kele    ->  3, 3            2 ghante
            7 kele    ->  3, 3, 1         3 ghante
            11 kele   ->  3, 3, 3, 2      4 ghante
            kul 1 + 2 + 3 + 4 = 10 ghante       10 > 8, nahi chala

        isliye sabse kam speed 4.
```

**Example 2**
```
Input:  piles = [30,11,23,4,20], h = 5
Output: 30
Kyun:   5 dher, 5 ghante: har dher EK hi ghante me khatam karna padega.
        sabse bada dher 30, to speed 30 chahiye.
```

**Example 3**
```
Input:  piles = [30,11,23,4,20], h = 6
Output: 23
Kyun:   k = 23:  30 -> 2, 11 -> 1, 23 -> 1, 4 -> 1, 20 -> 1.  kul 6, chal gaya.
        k = 22:  30 -> 2, 11 -> 1, 23 -> 2, 4 -> 1, 20 -> 1.  kul 7 > 6, nahi chalega.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `low = 0` · `ceil(piles[i] / mid)` (int / int pehle hi neeche) · hours `int` (bade piles pe `long long`, copy pe nahi dikhta)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Koko Eating Bananas, LC-875):** `low = 0` rakha tha.
>
> **Raasta:** mid 0 aa gaya, matlab speed 0.
>
> - `piles[i] / mid` me kis se bhaag diya?
> - Speed 0 pe kele kabhi khatam honge?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 0 se.
> - Kabhi nahi. Sabse kam speed 1, isliye `low = 1`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Koko Eating Bananas, LC-875):** `ceil(piles[i] / mid)` likha tha, bina `(double)`.
>
> **Raasta:** 7 kele, speed 3. Haath se 3 ghante.
>
> - Int me 7 / 3 kitna?
> - Ab ceil ko kya mila, aur usne kya lautaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2. Baaki .33 yahin kat gaya.
> - 2 mila, 2 hi lautaya (sahi 3). Isliye `(double)` bhaag se PEHLE.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: piles = [3, 6, 7, 11], h = 8</b> (array nahi, SPEED ki line pe low / high)</summary>
>
> ```
> line pe number = speed (mid). 1 se max(piles) = 11 tak.
>
> KADAM 1    low = 1, high = 11, mid = 6
>   speed        1    2    3    4    5    6    7    8    9    10   11
>                ^                        ^                        ^
>               low                      mid                      high
>            speed 6 pe ghante:   1 + 1 + 2 + 2 = 6
>            6 <= 8   chal gaya   ->  ans = 6,  aur chhoti speed dhoondho
>            high 11 se 5 pe gaya, low 1 pe hi KHADA
>
> KADAM 2    low = 1, high = 5, mid = 3
>   speed        1    2    3    4    5    6    7    8    9    10   11
>                ^         ^         ^
>               low       mid       high
>            speed 3 pe ghante:   1 + 2 + 3 + 4 = 10
>            10 > 8   nahi chala   ->  tez chahiye
>            low 1 se 4 pe gaya, high 5 pe hi KHADA
>
> KADAM 3    low = 4, high = 5, mid = 4
>   speed        1    2    3    4    5    6    7    8    9    10   11
>                               ^    ^
>                              low  high
>                              mid
>            speed 4 pe ghante:   1 + 2 + 2 + 3 = 8
>            8 <= 8   chal gaya   ->  ans = 4,  aur chhoti speed dhoondho
>            high 5 se 3 pe gaya, low 4 pe hi KHADA
>
> KADAM 4    low = 4, high = 3    4 <= 3 ?  nahi, loop khatam
>            return ans = 4
> ```
>
> </details>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **BS KYUN LAGTA (koko se):** piles = [3,6,7,11], h = 8  ->  jawab 4
>
> **BRUTE:** speed 1, 2, 3, ... 11 sab try karo, jo pehli chal jaaye wahi jawab.
>
> **PAR ek baat sach hai:** speed 6 se 8 ghante me kha liya, to 7, 8, ... 11 se bhi kha lega (tez hi to kha raha). speed 3 se nahi hua, to 2, 1 se bhi nahi hoga (aur dheere). to line aisi dikhti:
>
> ```
> speed:   1     2     3   |   4     5     6   ...   11
>         nahi  nahi  nahi |  HAAN  HAAN  HAAN  ...  HAAN        -> pehla HAAN chahiye
> ```
>
> isliye mid pe EK check, aur ek KONA poora kaat do. (low / high / mid ke asli number neeche Koko ke copy dabbe me.)
>
> **PEHCHAAN:** sawaal bole $\color{orange}{\textbf{kam se kam X}}$ aur upar wali baat sach ho (X badha to kaam aasaan) -> BS on answer.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **MATHS (pattern nahi, pehle se pata):** ek dher ke ghante = kele / speed, UPAR ki taraf round.
> 7 kele, speed 3 -> 3 ghante (`7 / 3` int me 2 deta, par aakhri 1 kele ka bhi ek ghanta lagta).
>
> **▸ COPY + TEMPLATE** (array pe nahi, SPEED ki line pe khoj; har line ke neeche wali speed chala; atka tabhi neeche CODE khol)
>
> ```
> dher:  0  1  2   3
> kele:  3  6  7  11          h = 8 ghante          jawab 4
>
>
> solve(mid) = is speed se h ghante me ho gaya?  (bool)          (speed 3 pe chala)
>
>     kele    :  3   6   7   11
>     ghante  :  1   2   3    4        har dher ke GHANTE = kele / speed, UPAR round
>     hours   :  1   3   6   10        jodte gaye
>                        |
>                        7 / 3 = 2.33, ceil se 3
>                        (double) bhaag se PEHLE: int me 7 / 3 = 2 hota   <- YAHAN FISLA THA
>
>     long long hours = 0;             int me nahi samaata: 10 dher, har dher me 1 arab kele, speed 1
>                                      <- YAHAN FISLA THA (int rakha)
>     poore piles pe loop   ->  hours += ceil((double)piles[i] / mid);
>                               ya bina double:  (piles[i] + mid - 1) / mid  =  (7 + 2) / 3  =  3
>
>     return hours <= h;               speed 3 pe 10 <= 8 nahi, false
>
>
> low  = 1          0 NAHI: speed 0 pe kele kabhi khatam nahi   <- YAHAN FISLA THA
> high = 11         max(piles). 11 kyun: speed 11 pe har dher 1 hi ghante me khatam.
>                   speed 12, 13 se ek bhi ghanta nahi bachega
> ans  = -1         koi speed na chale to -1
>
>     C++ ka SYNTAX:   int high = *max_element(begin(piles), end(piles));
>
> jab tak low <= high,  mid = low + (high - low) / 2
>                       <= kyun: low == high wala aakhri candidate bhi dekhna hai
>
>     speed (mid)   ghante                  8 me hona hai
>     6             1 + 1 + 2 + 2 = 6       ho gaya, likh lo. 7 .. 11 to chalengi hi,
>                                           isse CHHOTI try karo           ans = 6, high = 5
>     3             1 + 2 + 3 + 4 = 10      nahi hua. 2, 1 to aur dheere,
>                                           TEZ chahiye                    low = 4
>     4             1 + 2 + 2 + 3 = 8       ho gaya, likh lo. 5 to chalegi hi,
>                                           isse chhoti try karo           ans = 4, high = 3
>
>     low 4 > high 3, ruko
>
>     solve(mid) true       ->  ans = mid,  high = mid - 1
>     warna                 ->  low = mid + 1
>
> return ans;                   4
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **JAWAB pe BS kyun:** array me kuch dhoondhna nahi, speed dhoondhni hai. Speed 1 se max tak ek line me hain.
> - **aadha kaise phenke:** speed 6 chal gayi to 7, 8 ... 11 bhi chalegi. Speed 3 nahi chali to 2, 1 bhi nahi.
> - **`ans` kyun:** 6 chal gaya to likh lo, par ruko mat. Isse chhoti bhi chal sakti hai.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche ke chaaro me: SHIP (LC-1011), SPLIT ARRAY (LC-410), AGGRESSIVE COWS, BOUQUETS (LC-1482).
> ```
> SHIP       packet isi order me D din me bhejne, sabse kam capacity
> SPLIT      array ke k lagaataar tukde, sabse bada jod jitna chhota ho sake
> COWS       k gaay alag stall me, sabse kam distance jitni BADI ho sake
> BOUQUETS   k paas-paas phool = 1 guldasta, m guldaste ke liye kam se kam din
>
> kyun wahi  JAWAB ek range me hai, aur chal gaya to aage (ya peeche) sab chalega
>
>              KOKO          SHIP           SPLIT        COWS (ULTA)     BOUQUETS
> mid          speed         capacity       had          distance        din
> low          1             max(weights)   max(nums)    1               0
> high         max(piles)    sum(weights)   sum(nums)    max(stalls)     max(bloomDay)
> solve gine   ghante        din            tukde        gaay            guldaste
> ginti shuru  0             1              1            1               0
> chal gaya    hours <= h    days <= D      count <= k   count == k      solve(mid) >= m
> lautata      bool          bool           bool         bool            int
> phir         high = mid-1  high = mid-1   high = mid-1 low = mid+1     high = mid-1
> warna        low = mid+1   low = mid+1    low = mid+1  high = mid-1    low = mid+1
> khaas        -             -              -            pehle sort      sort NAHI
> ```
>
> - **FARAK sirf 2:** (a) RANGE (low, high)  (b) solve(mid) ka formula (greedy count <= limit?)
>
> **SAB ME YAHI BAAT:**
>
> | | chal gaya | to |
> |---|---|---|
> | koko | speed k se kha liya | k se badi har speed se bhi khaayega |
> | ship | capacity C se D din me ho gaya | C se badi har capacity se bhi hoga |
> | split | sabse bada tukda <= X rakh ke k tukde ban gaye | X se bade har X pe bhi banenge |
> | cows (ULTA) | distance d pe sab gaayein baith gayi | d se CHHOTI har distance pe bhi baithengi -> HAAN pe right |
> | guldaste | d din me m guldaste ban gaye | d se zyada har din pe bhi banenge |
>
> Yaad aaya?
>
> - Koko me `low = 1` par Ship / Split me `low = max` kyun?
> - Cows me `high = mid - 1` ki jagah `low = mid + 1` kyun?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Koko speed 1 pe bhi kha leti, bas der lagti. Ship me sabse bhaari packet aur Split me sabse bada number akela to samaana hi chahiye.
> - Cows me sabse BADI distance chahiye. Chal gaya to aur bada try, yaani right.
>
> </details>

**Milte-julte (mann ho to):** LC-1283 Find the Smallest Divisor Given a Threshold · LC-1482 Minimum Number of Days to Make m Bouquets



<br>

<p align="center">████████████████</p>

<br>

### ▸ CAPACITY TO SHIP PACKAGES WITHIN D DAYS (LC-1011)

**SAWAAL** weights[] me packet ka wazan diya hai. Inhe isi order me D din me bhejna hai, aur ek din ka kul wazan jahaaz ki capacity se zyada nahi ho sakta. Sabse kam capacity kitni chahiye, wo lautao.

**Example 1**
```
Input:  weights = [3,2,2,4,1,4], D = 3
Output: 6
Kyun:   packet isi order me chadhte. Aaj ka jod capacity se upar jaaye to wo packet agle din.

        capacity 6:
            din 1    3 + 2 = 5        agla 2 daala to 7 > 6
            din 2    2 + 4 = 6        agla 1 daala to 7 > 6
            din 3    1 + 4 = 5        packet khatam
            [3,2] [2,4] [1,4]     = 3 din        3 <= 3, chal gaya

        capacity 5:
            din 1    3 + 2 = 5        agla 2 daala to 7 > 5
            din 2    2                agla 4 daala to 6 > 5
            din 3    4 + 1 = 5        agla 4 daala to 9 > 5
            din 4    4                packet khatam
            [3,2] [2] [4,1] [4]   = 4 din        4 > 3, nahi chala

        isliye sabse kam capacity 6.
```

**Example 2**
```
Input:  weights = [1,2,3,4,5,6,7,8,9,10], D = 5
Output: 15
Kyun:   capacity 15:  [1,2,3,4,5] [6,7] [8] [9] [10]       = 5 din, chal gaya.
        capacity 14:  [1,2,3,4] [5,6] [7] [8] [9] [10]     = 6 din, zyada.
```

**Example 3**
```
Input:  weights = [1,2,3,1,1], D = 4
Output: 3
Kyun:   capacity 3:  [1,2] [3] [1,1]  = 3 din (4 se kam, chalega).
        capacity 2:  3 wala packet hi nahi chadhega.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `days = 0` (aakhri din chhoot jaata) · `low = 0` (bhaari packet chadhta hi nahi)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Ship LC-1011 me `days`, Split LC-410 me `count`) JAAL: 0 se shuru kiya.**
>
> **Raasta (Ship):** weights = [3, 2, 2, 4, 1, 4], D = 3   (sahi 6)
>
> ```
> solve(5) chala, capacity 5, days = 0 se:
> 3             sum = 3
> 2             sum = 5
> 2             5 + 2 > 5   ->  days = 1,  sum = 2
> 4             2 + 4 > 5   ->  days = 2,  sum = 4
> 1             sum = 5
> 4             5 + 4 > 5   ->  days = 3,  sum = 4
> loop khatam   days 3 <= 3  ->  haan bol diya, isliye jawab 5 aaya     (galat)
>
> asli din      [3, 2]   [2]   [4, 1]   [4]   =  4 din
> ```
>
> - Galat wale ne kitne din gine? Asli kitne?
> - Kaunsa din ginti me aaya hi nahi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 gine, asli 4.
> - Aakhri din, [4] wala. Uske baad naya din khula hi nahi, isliye ++ nahi hua.
> - Isliye `days = 1` se shuru. Split me aakhri tukda aise hi chhoot-ta, `count = 1`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Ship, LC-1011):** `low = 0` rakha, grill me `low = 1` socha.
>
> **Raasta:** wahi weights, capacity 1. Sabse bhaari packet 4 pe ungli rakh.
>
> - Wo is ship pe akela bhi chadhega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi chadhega. Ship kam se kam sabse bhaari packet jitni: `low = max(weights)` = 4.
>
> </details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar KOKO ka bhai.
- Koko ka poora dhaancha (range, mid, "chalega?" pe chhota try) yahan bhi chalega?
- range (low, high) pehle khud soch: Koko jaisi hi hai ya badli? kyun? (jawab neeche ke peele dabbe me)
- socho: solve() me Koko me ghante gine the, yahan kya ginoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala KOKO hi copy kar, bas do jagah badla: range, aur solve me din gino
>
> ```
> index:  0  1  2  3  4  5
> wazan:  3  2  2  4  1  4         D = 3 din, packet isi order me jaayenge          jawab 6
>
>
> solve(mid) = is capacity pe D din me ho gaya?  (bool)        (capacity 6 pe chala)
>
>     index     :  0   1   2   3   4   5
>     w         :  3   2   2   4   1   4        w = aaj ka packet
>     sum + w   :  3   5   7   6   7   5
>     days      :  1   1   2   2   3   3
>     sum       :  3   5   2   6   1   5
>                          |       |
>                          |       6 + 1 = 7 > 6      phir nahi samaaya, days = 3, sum = 0
>                          5 + 2 = 7 > 6      aaj nahi samaaya, days = 2, sum = 0
>                          sum = 0 + 2 = 2    wahi packet naye din pe chadha
>
>     days = 1,  sum = 0          1 kyun: 0 se gine to aakhri din chhoot jaata     <- YAHAN FISLA THA
>
>     saare weights pe loop
>         sum + w > mid    ->  days++,  sum = 0
>         sum += w;                               har baar, if ke BAHAR
>
>     return days <= D;           3 <= 3 haan, true
>
>
> low  = 4          max(weights). Sabse bhaari packet akela to chadhe
>                   0 / 1 NAHI     <- YAHAN FISLA THA
> high = 16         sum(weights). Ek hi din me sab le jaao, isse badi ship bekaar
> ans  = -1
>
>     C++ ka SYNTAX:
>     int low = *max_element(begin(weights), end(weights));
>     int high = accumulate(begin(weights), end(weights), 0);
>
> jab tak low <= high,  mid = low + (high - low) / 2          Koko wala hi
>
>     capacity (mid)   din                               3 me hona hai
>     10               [3, 2, 2] [4, 1, 4]         2     ho gaya, likh lo. 11 .. 16 bhi chalengi,
>                                                        CHHOTI ship try karo     ans = 10, high = 9
>     6                [3, 2] [2, 4] [1, 4]        3     ho gaya, likh lo. 7 .. 9 bhi chalengi,
>                                                        aur chhoti try karo      ans = 6, high = 5
>     4                [3] [2, 2] [4] [1] [4]      5     nahi hua, ship chhoti pad gayi,
>                                                        BADI chahiye             low = 5
>     5                [3, 2] [2] [4, 1] [4]       4     nahi hua, ab bhi chhoti  low = 6
>
>     low 6 > high 5, ruko
>
>     solve(mid) true       ->  ans = mid,  high = mid - 1
>     warna                 ->  low = mid + 1
>
> return ans;                   6
> ```
>
> <details><summary>Arpan ka nikala: range (grill 11-Dec)</summary>
>
> low = 1 socha, par capacity 1 pe ek bhi packet nahi chadhta, sawaal hi toot jaata. Kam se kam ek packet to jaaye, aur sabse bhaari bhi jaana chahiye: low = sabse bada packet (yahan 4). Zyada se zyada saare packet ek hi din me: high = poore array ka jod (16).
>
> </details>

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
bool solve(vector<int> &weights, int D, int mid) {
    int days = 1;                           // ★ day=1: aakhri din ka load bhi gino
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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale SPLIT ARRAY (LC-410) me sabse seedha: din ki jagah tukde. Baaki bhai upar KOKO ki table me.

**Milte-julte (mann ho to):** LC-2064 Minimized Maximum of Products Distributed to Any Store



<br>

<p align="center">████████████████</p>

<br>

### ▸ SPLIT ARRAY LARGEST SUM (LC-410)

**SAWAAL** Ek array ko k lagaatar hisson me todna hai. Har tareeke me sabse bade hisse ka jod dekho. Aisa todo ki ye sabse bada jod jitna ho sake chhota ho, aur wo jod lautao.

**Example 1**
```
Input:  nums = [7,2,5,10,8], k = 2
Output: 18
Kyun:   2 tukde ke saare tareeke, har ek ka SABSE BADA jod:
        [7] | [2,5,10,8]     ->  7, 25   -> bada 25
        [7,2] | [5,10,8]     ->  9, 23   -> bada 23
        [7,2,5] | [10,8]     -> 14, 18   -> bada 18   <- sabse chhota
        [7,2,5,10] | [8]     -> 24, 8    -> bada 24
```

**Example 2**
```
Input:  nums = [1,2,3,4,5], k = 2
Output: 9
Kyun:   [1,2,3] | [4,5]  ->  6, 9  -> bada 9.  [1,2,3,4] | [5] -> bada 10.  baaki aur bade. 9 sabse chhota.
```

**Example 3**
```
Input:  nums = [1,4,4], k = 3
Output: 4
Kyun:   3 tukde = har number akela: [1] [4] [4]. Sabse bada 4.
```
- saare split (har split ki cost = uske tukdon me sabse bada sum):

```
[7]          | [2,5,10,8]   ->  7 , 25  -> cost 25
[7,2]        | [5,10,8]     ->  9 , 23  -> cost 23
[7,2,5]      | [10,8]       -> 14 , 18  -> cost 18
[7,2,5,10]   | [8]          -> 24 ,  8  -> cost 24
```

cost 25, 23, 18, 24 -> sabse chhoti 18 -> jawab 18. 14 aur 18 do alag jawab nahi, EK hi split ke do tukde; us split ki cost 18 hi ginegi, 14 kabhi nahi.

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `count = 0` (aakhri tukda chhoot jaata) · limit tootne pe `sum = 0` (todne wala number gayab)
>
> Grill me "lagaataar tukde" padh ke SW bol diya. Asli chaabi: sabse bade tukde ko CHHOTA karna (max ko minimize) = BS on answer.
>
> - 19-Dec grill (series ke episode `[10, 20, 30, 40]`, 2 dost -> 60): pattern turant pakda, par `low = 10` (sabse chhota) bol diya. 40 wala episode kisi ko poora dekhna hi hai, jawab kabhi 40 se kam nahi = `low = max` (40), `high = sum` (100). Jawab ki list (60, 70, 90) me 10 aata hi nahi.
> - 8-Sep grill (kitaabein k students me baanto): Kadane bola. 17-Oct grill (library pages [10,20,30,40], k = 2 -> 60): pehle "subset sum DP", phir SW. Kitaabein LAGAATAAR milti hain (subset nahi), aur maanga "sabse bada hissa jitna ho sake CHHOTA" = max ko minimize = BS on answer.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Split Array, LC-410):** `low = 10`, sabse CHHOTA number bol diya (19-Dec grill).
>
> **Raasta:** episode [10, 20, 30, 40], 2 dost   (sahi 60). Ungli 40 wale episode pe. Use koi ek hi dost poora dekhega.
>
> - To sabse bada hissa 40 se kam ho sakta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kabhi nahi. Isliye `low = max` = 40, `high = sum` = 100.
>
> </details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SHIP ka bhai.
- Ship me din aur capacity the; yahan hisse aur sabse bada jod. Kaun kiski jagah baitha?
- Ship ka solve() yahan bina badle chalega? copy pe [7,2,5,10,8], k=2 pe ek mid leke dekh.

</details>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Is sawaal pe 4 baar alag-alag pattern pe gaya (Kadane, subset DP, SW, aur low = sabse chhota).**
>
> 1. Tukde LAGAATAAR hain ya kahin se bhi chun sakte ho?
> 2. Maanga kya hai: sabse bada hissa CHHOTA karna? To jawab ki range kya hai, aur low kabhi sabse bade element se chhota ho sakta hai?
>
> Jawab upar "TU YAHAN FISLA THA" wale dabbe me.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SHIP hi copy kar (din ki jagah TUKDE, capacity ki jagah HAD), bas solve ka loop badla
>
> ```
> index:  0  1  2   3  4
> nums :  7  2  5  10  8           k = 2          jawab 18
>
>
> solve(mid) = is had me k tukde ban gaye?  (bool)        (had 15 pe chala)
>
>     nums[i]   :  7   2   5   10   8
>     jod ke    :  7   9   14  24   18
>     count     :  1   1   1   2    3
>     sum       :  7   9   14  10   8
>                              |    |
>                              |    10 + 8 = 18 > 15      phir tooti, count = 3, sum = 8
>                              14 + 10 = 24 > 15      had tooti, count = 2, sum = 10
>                              0 NAHI: todne wala naye tukde ka pehla     <- YAHAN FISLA THA
>
>     sum = 0,  count = 1             1 kyun: aakhri tukda chhoot jaata     <- YAHAN FISLA THA (0 se)
>
>     poore nums pe loop
>         sum += nums[i];             PEHLE jodo (Ship me ye baad me tha)
>         sum > mid    ->  count++,  sum = nums[i]
>
>     return count <= k;              3 <= 2 nahi, false
>
>
> low  = 10         max(nums). Sabse bada number akela ek tukda
>                   sabse chhota (2) NAHI     <- YAHAN FISLA THA
> high = 32         sum(nums). k = 1, poora array ek hi tukda
> ans  = -1
>
> jab tak low <= high,  mid = low + (high - low) / 2          Ship wala hi
>
>     had (mid)   tukde                          2 me hona hai
>     21          [7, 2, 5] [10, 8]        2     ho gaya, likh lo. 22 .. 32 bhi chalenge,
>                                                CHHOTI had try karo            ans = 21, high = 20
>     15          [7, 2, 5] [10] [8]       3     nahi hua. Had chhoti hai isliye tukde zyada,
>                                                BADI had chahiye               low = 16
>
>     aise hi aage:  18 pe ho gaya (ans = 18),  16 aur 17 pe nahi hua
>     low 18 > high 17, ruko
>
>     solve(mid) true       ->  ans = mid,  high = mid - 1
>     warna                 ->  low = mid + 1
>
> return ans;                   18
> ```

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
bool solve(vector<int> &nums, int k, int mid) {
    int sum = 0, count = 1;                 // ★ count=1 se START: warna aakhri tukda chhoot jaata
    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];
        if (sum > mid) {
            count++;
            sum = nums[i];                  // ★ sum = x (0 nahi): limit todne wala x naye tukde ka pehla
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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar KOKO aur SHIP me, neeche COWS aur BOUQUETS me. (Koko ke neeche paanchon ki ek table hai.)

**Milte-julte (mann ho to):** GFG Allocate Minimum Pages (Book Allocation) · GFG Painter's Partition



<br>

<p align="center">████████████████</p>

<br>

### ▸ AGGRESSIVE COWS (GFG / SPOJ AGGRCOW)

**SAWAAL**

n stall ek line pe, stalls[i] = jagah (sorted NAHI diye). k gaayein, har gaay alag stall me.
Aisa rakho ki kisi bhi do gaayon ke beech ki SABSE KAM distance jitni ho sake utni BADI ho. Wo distance lautao.

**Example 1** (Striver BS-17 wala)
```
Input:  stalls = [0,3,4,7,10,9], k = 4
Output: 3
Kyun:   sort: 0 3 4 7 9 10. 0, 3, 7, 10 pe rakho: distances 3, 4, 3 -> sabse kam 3.
        distance 4 rakhni ho: 0, 4, 9 -> sirf 3 gaay bachi. Isliye 3.
```

**Example 2**
```
Input:  stalls = [1,2,4,8,9], k = 3
Output: 3
Kyun:   1, 4, 8 pe: distances 3, 4 -> sabse kam 3.
            4 - 1 = 3,  8 - 4 = 4        teeno gaay baith gayi

        distance 4 rakhni ho:
            1 pe pehli gaay
            2 - 1 = 1,  4 - 1 = 3        dono 4 se kam, nahi
            8 - 1 = 7                    doosri gaay 8 pe
            9 - 8 = 1                    4 se kam, nahi. Stall khatam
            sirf 2 gaay baithi, 3 chahiye thi. Isliye 3.
```

**Example 3**
```
Input:  stalls = [4,2,1,3,6], k = 2
Output: 5
Kyun:   do hi gaay: 1 aur 6.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar KOKO ka bhai.
- Koko me "kam se kam" speed chahiye thi. Yahan "sabse kam distance" ko kya karna hai: chhota ya bada?
- distance 3 se gaayein baith gayi, to 2 se baithengi? 4 se nahi baithi, to 5 se? Line kis taraf HAAN hai?

</details>

> [!NOTE]
> **TASVEER: Striver BS-17 ka board**
>
> ```
> stalls = [0,3,4,7,10,9], k = 4
> line pe order se:   0    3    4    7    9    10
> ```
>
> **▸ AANKH SE DEKH** (4 gaayein bithane ke kai tareeke; har tareeke me PAAS-PAAS wali gaayon ki distance dekho, unme SABSE KAM)
>
> ```
>            0    3    4    7    9    10
> tareeka 1: C1   C2   C3   C4                 distances 3, 1, 3   -> sabse kam 1
> tareeka 2: C1        C2        C3   C4       distances 4, 5, 1   -> sabse kam 1
> tareeka 3: C1        C2   C3        C4       distances 4, 3, 3   -> sabse kam 3
>
> 1, 1, 3 me sabse BADA = 3   ->  jawab 3
> ```
> Sabse kam distance hamesha PAAS-PAAS wali gaayon me hi hogi, door wali me nahi. Isliye pehle line pe order se (sort).
>
> **▸ CODE KI TARAH CHAL** (Striver: ek distance maan lo, C1 hamesha pehle stall pe, agli gaay tab jab distance >= utni)
>
> ```
> distance 1:  C1=0  C2=3  C3=4  C4=7          -> 4 baithi   HAAN
> distance 2:  C1=0  C2=3  (4 nahi, 1)  C3=7  C4=9   -> HAAN
> distance 3:  C1=0  C2=3  C3=7  C4=10         -> HAAN
> distance 4:  C1=0  (3 nahi)  C2=4  (7 nahi)  C3=9  (10 nahi)   -> sirf 3   nahi
>
> distance:  1     2     3   |   4     5   ...
>        HAAN  HAAN  HAAN |  nahi  nahi     4 pe nahi baithi to 5, 6 pe bhi nahi  ->  AAKHRI HAAN = 3
> ```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala KOKO hi copy kar, bas teen jagah badla: pehle sort, HAAN pe ULTA, solve me gaay
>
> ```
> line pe:  1   2   4   8   9      k = 3 gaay        jawab 3
>
>
> solve(mid) = is distance pe k gaay baith gayi?     (bool, array ka naam nums)
>
>     distance 3 pe chala:
>         nums[i]    :  1   2   4   8   9
>         lastPos se :  -   1   3   4
>         count      :  1   1   2   3
>                           |   |   |
>                           |   |   8 - 4 = 4    haan, count = 3 == k, return true
>                           |   4 - 1 = 3    haan, count = 2, lastPos = 4
>                           |                >= kyun: theek 3 bhi chalega
>                           2 - 1 = 1    nahi
>
>     distance 5 pe chala:
>         nums[i]    :  1   2   4   8   9
>         lastPos se :  -   1   3   7   1
>         count      :  1   1   1   2   2
>                                   |   |
>                                   |   9 - 8 = 1    nahi. Stall khatam, gaay 2 hi, return false
>                                   8 - 1 = 7    haan, count = 2, lastPos = 8
>
>     lastPos = nums[0],  count = 1       pehli gaay pehle stall (1) pe baith chuki
>
>     i = 1 se loop
>         nums[i] - lastPos >= mid    ->  count++;
>                                         count == k  ->  return true;
>                                         lastPos = nums[i];
>
>     loop khatam                     ->  return false;
>
>
> sort(begin(stalls), end(stalls));          SABSE PEHLE: jagahein ulti-seedhi aati hain
>
> low  = 1
> high = 9          max(stalls). Distance aakhri stall ke number se zyada nahi ho sakti
> ans  = -1
>
> jab tak low <= high,  mid = low + (high - low) / 2       mid = distance, stall ka index nahi
>
>     distance (mid)   gaay baithi   3 chahiye
>     5                2             nahi baithi, distance zyada maang li. 6 .. 9 pe to aur
>                                    nahi baithengi, CHHOTI distance              high = 4
>     2                3             baith gayi, likh lo. Sabse BADI distance chahiye,
>                                    aur bada try                                 ans = 2, low = 3
>     3                3             baith gayi, likh lo, isse bada bhi try       ans = 3, low = 4
>     4                2             nahi baithi, chhoti distance chahiye         high = 3
>
>     low 4 > high 3, ruko
>
>     solve(mid) true       ->  ans = mid,  low = mid + 1       ULTA: Koko me high = mid - 1 tha
>     warna                 ->  high = mid - 1
>
> return ans;                   3
> ```
>
> <details><summary>TERA REDO WALA EXAMPLE, poori table (dry run ke baad khol)</summary>
>
> **▸ TERA REDO WALA EXAMPLE** (18-Dec REDO_1: `[1,2,4,8,9]`, k = 3; mid = distance, har mid pe gaayein baant ke dekh)
>
> ```
> line pe:  1   2   4   8   9          low = 1, high = 9 (sabse badi jagah)
>
> low 1, high 9  ->  mid 5:  C1 = 1 | 2 (1 door) nahi | 4 (3 door) nahi | C2 = 8 (7 door) | 9 (1 door) nahi
>                            sirf 2 gaay baithi  ->  nahi  ->  high = mid - 1 = 4
>
> low 1, high 4  ->  mid 2:  C1 = 1 | 2 (1 door) nahi | C2 = 4 (3 door) | C3 = 8 (4 door)
>                            3 baithi  ->  HAAN  ->  ans = 2, low = mid + 1 = 3
>
> low 3, high 4  ->  mid 3:  C1 = 1 | 2 (1 door) nahi | C2 = 4 (3 door, 3 >= 3) | C3 = 8 (4 door)
>                            3 baithi  ->  HAAN  ->  ans = 3, low = mid + 1 = 4
>
> low 4, high 4  ->  mid 4:  C1 = 1 | 2 nahi | 4 (3 door) nahi | C2 = 8 (7 door) | 9 (1 door) nahi
>                            sirf 2  ->  nahi  ->  high = mid - 1 = 3
>
> low 4 > high 3  ->  loop khatam, jawab ans = 3
> ```
> Arpan (18-Dec REDO_1): "5 pe teen gaay khadi nahi kar sakte, to peeche jao, high = mid - 1." Mid pe thoda uljha tha, copy pe isi table se khud nikla.
>
> </details>

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **BS on answer kyun:** distance 3 pe sab baith gayi to 2, 1 pe bhi baithengi. 4 pe nahi to 5, 6 pe bhi nahi.
> - **ULTA kyun:** Koko me pehla HAAN chahiye tha, yahan AAKHRI HAAN. Isliye HAAN pe right.
> - **sort kyun:** sabse kam distance paas-paas wali gaayon me hi hoti, isliye line pe order se.

<br>

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** "sabse kam (min) ko sabse bada (max) karo" = BS on answer, bas disha ULTI (HAAN pe right). Koko + 2 badlaav: sort, aur `low = mid + 1`. (Arpan 16-Dec: "solve alag tha, baaki poora Koko".)

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
bool solve(vector<int> &nums, int k, int mid)
{
    int lastPos = nums[0], count = 1;
    for (int i = 1; i < nums.size(); i++)
    {
        if (nums[i] - lastPos >= mid)       // ★ itni distance pe agli gaay
        {
            count++;
            if (count == k)
            {
                return true;
            }
            lastPos = nums[i];
        }
    }
    return false;
}

int aggressiveCows(vector<int> stalls, int k)
{
    sort(begin(stalls), end(stalls));       // ★ pehle sort: jagahein ulti-seedhi hain, line pe order se bithana hai
                                            //   bina sort [4,2,1,3,6], k = 2: pehli gaay 4 pe, 2 - 4 minus distance -> 2 aata, sahi 5 (1 aur 6)
    int low = 1;
    int high = *max_element(begin(stalls), end(stalls));
    int ans = -1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;   // mid = DOORI (do gaayon ke beech kam se kam itni), stall ka index nahi (motu bhai, REDO_1)
        if (solve(stalls, k, mid))
        {
            ans = mid;
            low = mid + 1;                  // ★ HAAN -> aur BADA (Koko ka ulta)
        }
        else
            high = mid - 1;
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar KOKO me, aur neeche BOUQUETS me. (Koko ke neeche paanchon ki ek table hai.)

**Milte-julte (mann ho to):** LC-1552 Magnetic Force Between Two Balls (yahi sawaal)

**ISI FAMILY KE AUR (kahani alag, shell wahi):**

| LC | chal gaya to | range |
|---|---|---|
| LC-1283 smallest divisor | divisor d se jod <= threshold hua -> bade d se bhi hoga | 1 .. max |
| LC-1482 m bouquets | d din me m guldaste ban gaye -> zyada din me bhi banenge | min .. max din |
| LC-2187 min time for trips | t time me trips poori -> zyada time me bhi | 1 .. min * target |
| LC-1552 magnetic balls | **ULTA:** distance d rakh ke balls aa gayi -> chhoti distance pe bhi aayengi, "max" maanga hai -> HAAN pe BADA try (ans = mid, low = mid + 1) | 1 .. max - min |



<br>

<p align="center">████████████████</p>

<br>

### ▸ MINIMUM NUMBER OF DAYS TO MAKE m BOUQUETS (LC-1482)

**SAWAAL**

Ek line me paudhe lage hain, `bloomDay[i]` = i-th paudha kis DIN khilega. Ek guldasta = k phool jo LAGAATAAR (paas-paas) paudhon pe khile hon. Ek phool ek hi guldaste me. m guldaste banane ke liye kam se kam kitne din rukna padega? Na ban sakein to -1.

**Example 1**
```
Input:  bloomDay = [1,10,3,10,2], m = 3, k = 1
Output: 3
Kyun:   din 3 tak khile: [x, _, x, _, x]  -> 3 alag phool, k = 1, to 3 guldaste.
        din 2 tak khile: [x, _, _, _, x]  -> sirf 2 guldaste, 3 chahiye. Isliye 3.
```

**Example 2**
```
Input:  bloomDay = [1,10,3,10,2], m = 3, k = 2
Output: -1
Kyun:   3 x 2 = 6 phool chahiye, paudhe hi 5 hain.
```

**Example 3** (17-Dec grill wala)
```
Input:  bloomDay = [7,7,7,7,12,7,7], m = 2, k = 3
Output: 12
Kyun:   index:  0  1  2  3  4  5  6
        din 7:  x  x  x  x  _  x  x    ->  [x x x] x _ x x  ->  sirf 1 guldasta
                bache 3, 5, 6 khile par 3 aur 5 ke beech 4 nahi khila = paas-paas nahi
        din 8 .. 11: din 7 jaisa hi, index 4 wala din 12 pe hi khilega  ->  sirf 1 guldasta
        din 12: x  x  x  x  x  x  x    ->  [x x x][x x x] x  ->  2 guldaste. Isliye 12.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - 17-Dec grill (paudhon ki kahani, `[7,7,7,7,12,7,7]`, m = 2, k = 3): pattern BS on answer sahi pakda, par mid = 9 pe "pehle sort kar lenge" aur saare khile phool gin ke 6 / 3 = 2 bola. Sort NAHI (paas-paas hona hi shart hai), aur ginti LAGAATAAR wali: din 9 pe sirf 1.
> - 19-Dec pehli baar: solve ko bool banane me der tak atka. Yahan solve GULDASTON KI GINTI (int) lautata hai, phir bahar `solve(mid) >= m`. (motu bhai: "abhi tak sab me bool liye, isme int lena padta hai".)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Bouquets, LC-1482):** sort socha, aur saare khile phool gin ke 6 / 3 = 2 bola (17-Dec grill).
>
> **Raasta:** bloomDay = [7, 7, 7, 7, 12, 7, 7], k = 3, din 9.
>
> ```
> index       0   1   2   3   4   5   6
> bloomDay    7   7   7   7   12  7   7
> din 9       x   x   x   x   _   x   x        (x = khila)
>
> pehla guldasta    0, 1, 2 se bana
> bache             3, 5, 6
> ```
>
> - 3 aur 5 paas-paas hain kya?
> - To din 9 pe kitne guldaste bane?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, beech me 4 khaali.
> - Sirf 1. Khaali aaya to lagaataar ginti 0: `consecutiveCount = 0;`
> - Sort kiya to paas-paas hi gaya.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Bouquets, LC-1482):** solve ko `bool` banane me atka (19-Dec).
>
> **Raasta:** m = 2 guldaste chahiye. Din 9 pe solve ne ek number nikaala, use m se milana hai.
>
> - solve kya lautaye: haan / na, ya wo number?
> - Din 9 pe 1 mila. low hilega ya high?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Number: `int solve(...)`, bahar `if (solve(mid) >= m)`.
> - 1 >= 2 nahi, to low aage.
>
> </details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar KOKO ka bhai.
- d din me m guldaste ban gaye, to d + 1 din me banenge? d din me nahi bane, to d - 1 me? Line kis taraf HAAN hai?
- Koko me solve "haan / na" deta tha. Yahan solve ko kya lautana chahiye: haan / na, ya ek GINTI?

</details>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Is sawaal pe 2 jagah phisla tha. Copy pe `[7,7,7,7,12,7,7]`, m = 2, k = 3 likh ke pehle ye khud se poochh:**
>
> 1. Din 9 pe kitne phool khile, aur kitne guldaste bane? Khile phool gin ke k se bhaag doge, ya PAAS-PAAS wale ginoge?
> 2. solve haan / na lautayega ya guldaston ki GINTI? Aur ginti m ke saath `==` se milegi ya `>=` se?
>
> Jawab upar "TU YAHAN FISLA THA" wale dabbe me.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (paudhe copy pe likh, din 9 ki ginti khud bhar, phir din wali table; atka tabhi neeche CODE khol)
>
> ```
> bloomDay :  7  7  7  7  12  7  7        m = 2, k = 3          jawab 12
>
>
> solve(din) = us din tak kitne guldaste bane            (din 9 pe chala)
>
>     index  :  0  1  2  3  4  5  6
>     khila? :  x  x  x  x  _  x  x        din 9 tak 7 wale khil gaye, 12 wala nahi
>     ginti  :  1  2  3  1  0  1  2        LAGAATAAR kitne khile      (CODE me consecutiveCount)
>                     |     |
>                     |     nahi khila, jod toota, ginti 0     <- YAHAN FISLA THA (sort socha)
>                     3 hui, ek guldasta ban gaya              (CODE me bouquetsCount)
>                     ginti phir 0, kyunki ek phool ek hi guldaste me
>
>     bloomDay[i] <= mid    ->  ginti++
>     warna                 ->  ginti = 0
>     ginti == k            ->  guldasta++,  ginti = 0
>
>     return guldasta;          din 9 pe 1.   6 / 3 = 2 NAHI: 3 aur 5 paas-paas nahi
>                               GINTI kyun, bool nahi: bahar m se milani hai   <- YAHAN FISLA THA
>
>
> low  = 0
> high = 12         sabse bada din kyun: din 12 tak HAR phool khil chuka.
>                   din 13, 14 ruke to ek bhi naya phool nahi milega
> ans  = -1         phool hi kam hon (m x k se) to koi din nahi chalega, -1 lautega
>
> jab tak low <= high,  mid = low + (high - low) / 2
>
>     din (mid)   guldaste   2 chahiye
>     6           0          nahi bane. Din 5, 4 pe to aur kam khile, ZYADA ruko      low = 7
>     9           1          nahi bane, aur ruko                                      low = 10
>     11          1          nahi bane, aur ruko                                      low = 12
>     12          2          ban gaye, likh lo. Kam din me bhi? dekho       ans = 12, high = 11
>
>     low 12 > high 11, ruko
>
>     solve(mid) >= m       ->  ans = mid,  high = mid - 1      >= kyun: zyada bane to bhi chalega
>     warna                 ->  low = mid + 1
>
> return ans;                   12
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **BS on answer kyun:** din d pe m guldaste ban gaye to d ke baad har din banenge. Pehla HAAN wala din chahiye.
> - **solve GINTI kyun lautata:** loop guldaste ginta hai. Kaafi hain ya nahi, wo bahar `>= m` se poochh lete.
> - **`consecutiveCount` kyun:** guldasta paas-paas ke phoolon se banta, isliye khaali aate hi ginti phir 0 se.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int solve(vector<int> &bloomDay, int mid, int k)
{
    int bouquetsCount = 0;
    int consecutiveCount = 0;

    for (int i = 0; i < bloomDay.size(); i++)
    {
        if (bloomDay[i] <= mid)
        {
            consecutiveCount++;             // mid din tak khil gaya
        }
        else
        {
            consecutiveCount = 0;           // ★ beech me khaali = jod toota (din 9 pe index 4)
        }

        if (consecutiveCount == k)
        {
            bouquetsCount++;
            consecutiveCount = 0;           // ek phool ek hi guldaste me
        }
    }
    return bouquetsCount;                   // ★ bool nahi, GINTI (int)
}

int minDays(vector<int> &bloomDay, int m, int k)
{
    int low = 0, high = *max_element(begin(bloomDay), end(bloomDay));
    int ans = -1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;   // mid = DIN
        if (solve(bloomDay, mid, k) >= m)   // ★ >= m: zyada bane to bhi chalega
        {
            ans = mid;
            high = mid - 1;                 // HAAN -> aur kam din try (Koko jaisa, left)
        }
        else
        {
            low = mid + 1;
        }
    }
    return ans;                             // koi din kaam na aaya (m * k > n) -> -1
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar KOKO me (wahin chaaro bhai ek saath). Iske neeche koi bhai nahi, parivaar yahin khatam.

**Milte-julte (mann ho to):** LC-1283 Find the Smallest Divisor Given a Threshold



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: BS ON ANSWER  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): FIND PEAK, mid ko mid + 1 se milao (chadhai / utraai) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: mid aur mid + 1 ki tulna, chadhai pe right, utraai pe left.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Find Peak Element (LC-162)
> int low = 0, high = n - 1;
> while (low < high) {
>     int mid = low + (high - low) / 2;
>     if (nums[mid] < nums[mid + 1])
>         low = mid + 1;                             (CHADHAI: peak right me)
>     else if (nums[mid] > nums[mid + 1])
>         high = mid;                                (UTRAAI: mid khud peak ho sakta)
> }
> return low;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find Peak Element, LC-162):** O(log n) dekh ke pehle sort kar diya.
>
> **Raasta:** nums = [1, 2, 3, 1]   (sahi 2, peak 3 index 2 pe). Sort karke likh: [1, 1, 2, 3].
>
> - Ab 3 kis index pe?
> - Sawaal value maangta ya index?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Index 3 pe chala gaya (sahi 2).
> - Index. Isliye sort nahi, sirf mid ko right padosi se milao.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find Peak Element, LC-162):** `high = mid - 1` likha tha.
>
> **Raasta:** nums = [1, 2, 1, 3, 5, 6, 4]. low = 4, high = 6. mid = 5 pe 6 khada, right me 4 (utraai).
>
> - high = 4 kar diya to 6 range me bacha?
> - Jawab kaunsa index aaya? Wahan peak hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi bacha.
> - Index 4 aaya, wahan 5 hai jo peak nahi. mid khud peak ho sakta, isliye `high = mid`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [1, 2, 1, 3, 5, 6, 4]</b> (mid aur uska right padosi)</summary>
>
> ```
> KADAM 1    low = 0, high = 6, mid = 3
>   index        0       1       2       3       4       5       6
>   nums         1       2       1       3       5       6       4
>                ^                       ^       ^               ^
>               low                     mid    mid+1            high
>            3 < 5   CHADHAI   ->  peak right me
>            low 0 se 4 pe gaya, high 6 pe hi KHADA
>
> KADAM 2    low = 4, high = 6, mid = 5
>   index        0       1       2       3       4       5       6
>   nums         1       2       1       3       5       6       4
>                                                ^       ^       ^
>                                               low     mid    mid+1
>                                                               high
>            6 > 4   UTRAAI    ->  mid khud peak ho sakta, use range me rakho
>            high 6 se 5 pe gaya (mid pe hi, mid - 1 nahi), low 4 pe hi KHADA
>
> KADAM 3    low = 4, high = 5, mid = 4
>   index        0       1       2       3       4       5       6
>   nums         1       2       1       3       5       6       4
>                                                ^       ^
>                                               low    mid+1
>                                               mid     high
>            5 < 6   CHADHAI   ->  peak right me
>            low 4 se 5 pe gaya, high 5 pe hi KHADA
>
> KADAM 4    low = 5, high = 5    5 < 5 ?  nahi, loop khatam
>   index        0       1       2       3       4       5       6
>   nums         1       2       1       3       5       6       4
>                                                        ^
>                                                       low
>                                                       high
>            return low = 5      (wahan 6, peak)
> ```
>
> </details>

### ▸ FIND PEAK ELEMENT (LC-162)

**SAWAAL** Ek array diya hai. Peak wo number hai jo apne dono padosiyon se bada ho (array ke bahar ko minus infinity maano). Kisi bhi ek peak ka index lautao. O(log n) me.

- SHART (LC-162): do padosi kabhi barabar nahi (nums[i] != nums[i+1]). Isi se teesra case (barabar) aata hi nahi; [1,1] pe loop atak jaata

**Example 1**
```
Input:  nums = [1,2,1,3,5,6,4]
Output: 5   (ya 1, dono sahi)
Kyun:   index :  0  1  2  3  4  5  6
        nums  :  1  2  1  3  5  6  4
        index 5 pe 6: padosi 5 aur 4 dono chhote -> peak.
        index 1 pe 2: padosi 1 aur 1 dono chhote -> ye bhi peak.
```

**Example 2**
```
Input:  nums = [1,2,3,1]
Output: 2
Kyun:   index 2 pe 3: padosi 2 aur 1 dono chhote.
```

**Example 3**
```
Input:  nums = [1]
Output: 0
Kyun:   akela number, dono taraf bahar = minus infinity. Wahi peak.
```

<details><summary>Peak ki tasveer (dry run ke baad khol)</summary>

```
idx:   0   1   2   3   4   5   6
val:   1   2   1   3   5   6   4
           ^               ^
     peak (1 < 2 > 1)       peak (5 < 6 > 4)
sabse bada nahi maanga, koi bhi ek peak ka index chalega (1 ya 5)
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1  2  3
> nums :  1  2  3  1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2   (index 2 pe 3, padosi 2 aur 1 dono chhote)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> low 0  high 3   mid 1 = 2,  right padosi 3    2 < 3   chadhaai   -> low = 2
> low 2  high 3   mid 2 = 3,  right padosi 1    3 > 1   dhalaan    -> 3 khud peak ho sakta?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. mid 2 pe dhalaan. high ko index 2 pe rakhoge ya 1 pe? 1 pe rakha to 3 range me bacha?
> 2. low 2, high 2 ho gaye. Ek round aur chalaya to `nums[mid + 1]` kis index pe padega? To loop ki shart kya ho, aur jawab kaunsi ungli lautayegi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **mid ko right padosi se milao:** chadhaai (`nums[mid] < nums[mid + 1]`) -> choti right me pakki, `low = mid + 1`. Dhalaan -> mid khud peak ho sakta, `high = mid` (mid - 1 nahi).
> - **`while (low < high)`:** mid + 1 hamesha array ke andar; low = high pe ruko, `return low`.
> - **sort mat karo:** sorted nahi, phir bhi O(log n) = BS. Sort kiya to index badal jaate.
> - **(Arpan, 18-Jul)** "answer hamesha `return low` se, kyunki low apne aap wahan pahunch jaata."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> O(log n) dekh ke pehle sort (index badal jaate) · `high = mid - 1` (mid khud peak) · `while (low <= high)` (`nums[mid + 1]` bahar)
>
> </details>

<br>

> [!WARNING]
> **▸ COPY PE CHALA: `high = mid` HO TO LOOP KI SHART KYA?** (Find Minimum in Rotated me bhi yahi)
>
> nums = [2, 1], peak dhoondhna. `while (low <= high)` se chala, har round me low, high, mid likh.
>
> - Range chhoti ho rahi?
> - Loop kab rukega?
> - Ab `while (low < high)` se chala. Ab kab ruka?
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ```
> while (low <= high):
> round 1     low 0   high 1   mid 0     2 > 1, high = mid = 0
> round 2     low 0   high 0   mid 0     high = mid = 0, kuch hila hi nahi
> round 3     wahi, kabhi khatam nahi
>
> while (low < high):
> round 1     low 0   high 1   mid 0     2 > 1, high = mid = 0
> ab          0 < 0 nahi, ruk gaya       return 0
> ```
>
> `high = mid` ke saath `while (low <= high)` = INFINITE LOOP. Isliye `while (low < high)`.
>
> </details>

<br>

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
        else if (nums[mid] > nums[mid + 1]) // ★ else if chalta kyunki SHART: do padosi kabhi barabar nahi
                                            //   [1,1] hota to na < na > : low / high hilte hi nahi, loop atak jaata
            high = mid;                     // ★ DHALAAN -> mid KHUD ya left: high = mid (mid-1 NAHI)
    }
    return low;                             // low==high pe converge = peak, edges apne aap
}
```

**Milte-julte (mann ho to):** LC-852 Peak Index in a Mountain Array · LC-1901 Find a Peak Element II



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): SINGLE ELEMENT, mid % 2 se jodi ka saathi ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: mid even ya odd dekh ke uska jodidaar kidhar hona chahiye, wahi aadha phenko.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ SINGLE ELEMENT IN A SORTED ARRAY (LC-540)

**SAWAAL** Ek SORTED array me har number theek do baar aata hai, sirf ek number akela (ek baar) hai. Wo akela number lautao. O(log n) me.

**Example 1**
```
Input:  nums = [1,1,2,3,3,4,4,8,8]
Output: 2
Kyun:   1,1 jodi · 2 akela · 3,3  4,4  8,8 jodi.  isliye 2.
```

**Example 2**
```
Input:  nums = [3,3,7,7,10,11,11]
Output: 10
Kyun:   3,3  7,7 jodi · 10 akela · 11,11 jodi.
```

**Example 3**
```
Input:  nums = [1]
Output: 1
Kyun:   ek hi number, wahi akela.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `return nums[low]` (low single ke aage nikal jaata) · `mid == 0` pe bhi `nums[mid - 1]` (array ke bahar) · size 1 ka check nahi
>
> (18-Jul) pehle XOR socha (sahi, par O(n)), phir "mid pe XOR": XOR value deta hai, BS ko DISHA chahiye (left ya right)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Single Element, LC-540) JAAL 1: loop ke baad kise lautaoge? `nums[low]` lauta diya tha.**
>
> **Raasta:** nums = [1, 1, 2, 3, 3, 4, 4, 8, 8]   (sahi 2)
>
> ```
> low = 0, high = 8    mid = 4    ->  high = 3
> low = 0, high = 3    mid = 1    ->  low = 2
> low = 2, high = 3    mid = 2    ->  low = 3
> low = 3, high = 3    mid = 3    ->  high = 2
> low = 3, high = 2    loop khatam
> ```
>
> - nums[low] kya hai? nums[high] kya hai?
> - Akela kaun?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - nums[3] = 3, nums[2] = 2.
> - Akela 2. low aage nikal gaya, isliye `return nums[high];`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Single Element, LC-540) JAAL 2: mid = 0.**
>
> **Raasta:** nums = [1]   (sahi 1)
>
> ```
> low = 0, high = 0    mid = 0    nums[mid - 1] = nums[-1]    array ke BAHAR
> ```
>
> - mid 0 pe aa gaya. Left me koi bacha?
> - To akela kaun hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Koi nahi.
> - nums[mid] khud. Isliye milaane se pehle `if (mid == 0) return nums[mid];`
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [1, 1, 2, 3, 3, 4, 4, 8, 8]</b> (mid ka jodidaar kidhar, kaun hila)</summary>
>
> ```
> KADAM 1    low = 0, high = 8, mid = 4  (EVEN)
>   index        0     1     2     3     4     5     6     7     8
>   nums         1     1     2     3     3     4     4     8     8
>                ^                       ^                       ^
>               low                     mid                     high
>            nums[mid] = 3,  left padosi nums[mid - 1] = 3   same
>            EVEN ka jodidaar left me mila   ->  jodi TOOT chuki, akela PEECHHE
>            high 8 se 3 pe gaya, low 0 pe hi KHADA
>
> KADAM 2    low = 0, high = 3, mid = 1  (ODD)
>   index        0     1     2     3     4     5     6     7     8
>   nums         1     1     2     3     3     4     4     8     8
>                ^     ^           ^
>               low   mid         high
>            nums[mid] = 1,  left padosi nums[mid - 1] = 1   same
>            ODD ka jodidaar left me mila   ->  yahan tak jodi theek, AAGE dekho
>            low 0 se 2 pe gaya, high 3 pe hi KHADA
>
> KADAM 3    low = 2, high = 3, mid = 2  (EVEN)
>   index        0     1     2     3     4     5     6     7     8
>   nums         1     1     2     3     3     4     4     8     8
>                            ^     ^
>                           low   high
>                           mid
>            nums[mid] = 2,  left padosi nums[mid - 1] = 1   alag
>            EVEN ka jodidaar left me nahi   ->  yahan tak jodi theek, AAGE dekho
>            low 2 se 3 pe gaya, high 3 pe hi KHADA
>
> KADAM 4    low = 3, high = 3, mid = 3  (ODD)
>   index        0     1     2     3     4     5     6     7     8
>   nums         1     1     2     3     3     4     4     8     8
>                                  ^
>                                 low
>                                 mid
>                                 high
>            nums[mid] = 3,  left padosi nums[mid - 1] = 2   alag
>            ODD ka jodidaar left me hona tha, nahi mila   ->  jodi TOOT chuki, akela PEECHHE
>            high 3 se 2 pe gaya, low 3 pe hi KHADA
>
> KADAM 5    low = 3, high = 2    3 <= 2 ?  nahi, loop khatam
>   index        0     1     2     3     4     5     6     7     8
>   nums         1     1     2     3     3     4     4     8     8
>                            ^     ^
>                           high  low
>            return nums[high] = nums[2] = 2
> ```
>
> </details>

> [!NOTE]
> Tasveer (tera dil wala trick):
> ```
> Single Element in a Sorted Array (LC-540)
> index:  0  1 | 2 | 3  4
> nums :  1  1 | 2 | 3  3
>       (even, odd)  akela  (odd, even)
>
> akele se PEHLE jodi (EVEN, ODD) index pe, akele ke BAAD (ODD, EVEN).
> ```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar PEAK ka bhai (poora sorted hone ka kaam nahi, ek tulna se aadha phenko).
- Peak me mid ko padosi se milaya tha. Yahan mid ko kisse milaoge?
- copy pe index likh ke dekh: akele number se PEHLE jodiyan kis index se shuru hoti hain (even / odd), aur BAAD me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (index copy pe likh, phir har line ke neeche wala mid chala; atka tabhi neeche CODE khol)
>
> ```
> index:  0  1  2  3  4  5  6  7  8
> nums :  1  1  2  3  3  4  4  8  8          jawab 2
>
> jodi 1, 1   index (0, 1)   even, odd
> akela 2     index 2
> jodi 3, 3   index (3, 4)   odd, even          <- shakal badal gayi
>
>
> nums.size() == 1    ->  return nums[0];
>                         [1] me milaane ko koi hai hi nahi     <- YAHAN FISLA THA
>
> low = 0,  high = n - 1                0 aur 8
>
>
> jab tak low <= high,  mid = low + (high - low) / 2
> mid ko PEECHE wale se milao: nums[mid] aur nums[mid - 1]
>
>     mid == 0                ->  return nums[mid];
>                                 mid - 1 = -1, array ke BAHAR. Left me koi nahi, yahi akela
>                                 is example me mid 0 aata hi nahi      <- YAHAN FISLA THA
>
>     mid % 2 == 0   (mid EVEN, jodidaar AAGE hona chahiye)
>
>         peeche wala SAME    ->  high = mid - 1;
>             mid 4 (3)           3 aur 3 same, jodi (3, 4) = odd, even
>                                 jodi toot chuki, akela PEECHE                 high = 4 - 1 = 3
>
>         warna (alag)        ->  low = mid + 1;
>             mid 2 (2)           2 aur 1 alag, yahan tak jodi theek
>                                 AAGE dekho                                    low = 2 + 1 = 3
>
>     warna          (mid ODD, jodidaar PEECHE hona chahiye)
>
>         peeche wala ALAG    ->  high = mid - 1;
>             mid 3 (3)           3 aur 2 alag, peeche hona tha, nahi mila
>                                 jodi toot chuki, akela PEECHE                 high = 3 - 1 = 2
>
>         warna (same)        ->  low = mid + 1;
>             mid 1 (1)           1 aur 1 same, jodi (0, 1) = even, odd, theek
>                                 akela AAGE hai                                low = 1 + 1 = 2
>
>
> return nums[high];             nums[2] = 2
>                                low NAHI: low 3, akele ke aage nikla   <- YAHAN FISLA THA
> ```
>
> - **(Arpan, 18-Jul)** "single element ka ek index missing hai, wahan ek odd ghatna hai."
> - **(Arpan, 18-Jul, raat 3 baje)** "copy pen is the diamond thing in the DSA."

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **BS kyun:** sorted hai aur O(log n) maanga. XOR sahi jawab deta, par O(n).
> - **even / odd kyun:** BS ko DISHA chahiye. Akele se pehle jodi (even, odd), baad me (odd, even), isi se disha milti.
> - **mid - 1 se kyun:** mid ka even / odd pata hai, to ek hi padosi dekh ke shakal pata chal jaati.

<details><summary>TASVEER: [1,1,2,3,3,4,4,8,8] -> 2 (dry run ke baad khol)</summary>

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

</details>

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int singleNonDuplicate(vector<int> &nums) {
    if (nums.size() == 1)
        return nums[0];                     // akela element hi single, BS ki zaroorat nahi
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
                                            // ★ nums[low] NAHI: loop ruka to low = 3 (single ke aage nikal gaya), nums[3] = 3 galat; high = 2 single pe
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-136 Single Number (bina sorted, XOR)



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): 2D-index-map (2D matrix = 1D sorted array, index -> (row, col)) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: poore matrix ko ek lambi sorted line maano.**
> Khaas lines:
> ```
> Search a 2D Matrix (LC-74)
> int low = 0, high = row * col - 1;                 (poora matrix EK lambi line)
> while (low <= high) {
>     int mid = low + (high - low) / 2;
>     if (matrix[mid / col][mid % col] == target)    (line ka index -> row, col; COL se divide)
>         return true;
>     else if (matrix[mid / col][mid % col] < target)
>         low = mid + 1;
>     else
>         high = mid - 1;
> }
> return false;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Search a 2D Matrix, LC-74):** `matrix[mid / row][mid % row]` likha tha.
>
> **Raasta:** 3 row, 4 col. Lambi line me index 5 pe 11 hai, yaani (1,1).
>
> ```
>  1   3   5   7
> 10  11  16  20
> 23  30  34  60
> ```
>
> - Copy pe 5 ko row (3) se bhaag de. Kaunsa khaana aaya?
> - Phir col (4) se. Kaunsa khaana aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> row se    5 / 3 = 1    5 % 3 = 2    (1,2) = 16    galat
> col se    5 / 4 = 1    5 % 4 = 1    (1,1) = 11    sahi
> ```
>
> - Ek row me COL jitne khaane hote hain, isliye `matrix[mid / col][mid % col]`.
>
> </details>

### ▸ SEARCH A 2D MATRIX (LC-74)

**SAWAAL** Ek matrix di hai jiski har row sorted hai, aur har row ka pehla number pichhli row ke aakhri number se bada hai (matlab poori matrix ek lambi sorted line hai). Batao target matrix me hai ya nahi, true ya false.

**Example 1**
```
Input:  matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 3
Output: true
Kyun:   [  1   3   5   7 ]
        [ 10  11  16  20 ]
        [ 23  30  34  60 ]
        3 pehli row me, column 1 pe mil gaya.
```

**Example 2**
```
Input:  same matrix, target = 13
Output: false
Kyun:   13 hota to doosri row me 11 aur 16 ke beech. Wahan nahi hai.
```

**Example 3**
```
Input:  same matrix, target = 60
Output: true
Kyun:   60 aakhri row ka aakhri number.
```

<details><summary>Matrix = ek lambi line (tasveer) (dry run ke baad khol)</summary>

```
[  1   3   5   7 ]
[ 10  11  16  20 ]   ->   1  3  5  7 | 10 11 16 20 | 23 30 34 60   (ek lambi sorted line)
[ 23  30  34  60 ]        0  1  2  3    4  5  6  7    8  9 10 11
3 = line ka index 1 = row 0, col 1 -> true
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar BASIC BS ka bhai, bas array 2D me.
- Basic me low = 0, high = n-1 tha. Poori matrix ko ek line maano: high kya hoga?
- mid ek number hai; usse row aur column kaise nikaloge? copy pe 3x4 matrix ke index 0..11 likh ke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (3 row, 4 column, target = 3)
>
> ```
>       c0  c1  c2  c3
>  r0 [  1   3   5   7 ]
>  r1 [ 10  11  16  20 ]
>  r2 [ 23  30  34  60 ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true   (3 row 0, column 1 pe hai)
> ```
>
> **▸ CODE KI TARAH CHAL** (r0 ka aakhri 7, r1 ka pehla 10: row ke peeche row jodo to ek lambi sorted line)
>
> ```
> index:  0  1  2  3   4   5   6   7   8   9  10  11
> line :  1  3  5  7  10  11  16  20  23  30  34  60
>
> low | high | mid | line[mid] | grid me kahan | ab kidhar
>  0  |  11  |  5  |    11     |    (1, 1)     | 11 > 3 -> high = 4.   5 se (1, 1) kaise bana?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Index 5 se (1, 1) kaise bana? Ek row me kitne dabbe hain? Wahi kaam index 9 pe kar: grid me kahan?
> 2. Row aur column nikaalne me kis ginti se divide karoge: rows kitni hain wo (3), ya ek row me dabbe kitne (4)? Index 5 pe dono se divide karke dekh, kaunsa sahi cell deta hai?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **basic BS hi hai:** bas har round line ka index grid ke cell me badalna. `low = 0`, `high = row * col - 1`.
> - **`matrix[mid / col][mid % col]`:** dono jagah COL (ek row me dabbe), row nahi. 3x4, mid 5 -> [1][1].
> - aage ke round: index 2 = 5 > 3 -> range 0 se 1 · index 0 = 1 < 3 -> range 1 se 1 · index 1 = 3, mil gaya: true.
>
> **(Arpan, 12-Jul)** "`[mid / col][mid % col]` isme bas yahi trick hai; mid ko theek se copy pe karoge to apne aap saaf ho jaayega."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `matrix[mid / row][mid % row]` (ek row me col dabbe)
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



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): BS-on-PARTITION / CUT (value pe nahi, 2 sorted array me CUT-position pe BS) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: dono array me line, 4 number ka tedha milaan.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MEDIAN OF TWO SORTED ARRAYS (LC-4, Hard)

**SAWAAL** Do SORTED array A aur B diye hain. Dono ko milake jo poora sorted array banega, uska median lautao. Kul number odd hon to beech wala, even hon to beech ke do ka average. O(log) me karna hai.

**Example 1** (codestorywithMIK ki video wala, isi se padha tha)
```
Input:  A = [2,4,9], B = [8,10,12]
Output: 8.5
Kyun:   mila ke: 2 4 8 9 10 12 = 6 number (even).
        beech ke do: 8 aur 9, average 8.5.
```

**Example 2** (video ka odd wala)
```
Input:  A = [2,4,9], B = [8,12,19,20]
Output: 9.0
Kyun:   mila ke: 2 4 8 9 12 19 20 = 7 number (odd).
        beech wala = 4th = 9.
```

**Example 3**
```
Input:  A = [1,3,8,9,15], B = [7,11,18,19,21,25]
Output: 11.0
Kyun:   mila ke: 1 3 7 8 9 11 15 18 19 21 25  = 11 number (odd).
        beech wala = 6th = 11.
```

**Example 4**
```
Input:  A = [1,3], B = [2]
Output: 2.0
Kyun:   mila ke: 1 2 3 = 3 number (odd). beech wala 2.
```

**Example 5**
```
Input:  A = [1,2], B = [3,4]
Output: 2.5
Kyun:   mila ke: 1 2 3 4 = 4 number (even). beech ke do: 2 aur 3, average 2.5.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> bade array pe BS (Py minus) · edge pe seedha `A[Px-1]` / `A[Px]` (array ke bahar) · even me `/ 2` (.5 kat jaata) · `Py = (m + n) / 2 - Px` (beech wala right me)
>
> Pehli baar line ke size pe 10-15 min atka (1, 3, 7 / 7, 11 wali line try ki). Even me bracket chhoota: 3.5 aaya, sahi 2.5. REDO me sahi line wala `if (x1 <= x4 && x2 <= x3)` hi bhool gaya. "Px - 1 kyun?" -> Px ginti hai, index nahi.
>
> 17-Dec REDO_4 (sheet band, copy pe line pehle, 12/12): logic sahi, par variable ka naam fisla, aur `if (x1 <= x4 && x2 <= x3)` ke andar wala `(m + n) % 2` (even / odd) wala hissa fisla. Arpan: "logic me galti nahi, copy ka khel; dhyan se karun to nahi fislunga."
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Median of Two Sorted Arrays, LC-4):** `Py = (m + n) / 2 - Px` likha tha, bina +1.
>
> **Raasta:** A = [2, 4, 9], B = [8, 12, 19, 20], kul 7   (sahi 9). Mila ke 2 4 8 9 12 19 20, beech wala 4th = 9.
>
> - Galat wala `(m + n) / 2` kitna?
> - Left me utne hi rakhe to 9 kis taraf gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> bina +1    7 / 2 = 3    left = 2 4 8        9 right me chala gaya
> +1 se      8 / 2 = 4    left = 2 4 8 9      9 left ka aakhri ban gaya
> ```
>
> - Odd me left me ek zyada chahiye, isliye `(m + n + 1) / 2`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Median of Two Sorted Arrays, LC-4):** sahi line ke andar even / odd wala hissa fisla (17-Dec REDO_4)
>
> **Sahi line mil gayi, ab lautaoge kya?**
>
> **Raasta:** A = [2, 4, 9], B = [8, 10, 12]   (sahi 8.5)
>
> ```
> Px = 1, Py = 2      2      |  4  9
>                     8  10  |  12           2 <= 12 haan,   10 <= 4 nahi   ->  low = Px + 1
>
> Px = 2, Py = 1      2  4   |  9
>                     8      |  10  12       4 <= 10 haan,   8 <= 9 haan    ->  sahi line
> ```
>
> - Kul 6 (even). Line ke theek left wala number kaun, 4 ya 8?
> - Theek right wala kaun, 9 ya 10?
> - Kul odd hota to left me ek zyada rehta. Tab kaunsa EK number?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 8. Left ka sabse BADA: `max(x1, x2)`.
> - 9. Right ka sabse CHHOTA: `min(x3, x4)`.
> - Odd me sirf `max(x1, x2)`, left ka aakhri.
>
> Even ka jawab (8 + 9) / 2.0 = 8.5. Bhaag 2.0 se, 2 se .5 kat jaata.
>
> </details>

<details><summary>DRY RUN (video wala): A=[2,4,9], B=[8,12,19,20] -> 9 (dry run ke baad khol)</summary>

```
m = 3, n = 4, kul 7 (odd)  ->  left me (m + n + 1) / 2 = 4

Px = 1:   A ->  a1           |  a2, a3              2       |  4, 9
          B ->  b1, b2, b3   |  b4                  8 12 19 |  20
                  4          |  3
          2 <= 20 haan,  19 <= 4 NAHI  ->  A se kam liya  ->  low = Px + 1

Px = 2:   A ->  2, 4         |  9
          B ->  8, 12        |  19, 20
          4 <= 19 haan,  12 <= 9 NAHI  ->  low = Px + 1

Px = 3:   A ->  2, 4, 9      |  (khaali = INT_MAX)
          B ->  8            |  12, 19, 20
          9 <= 12 haan,  8 <= INT_MAX haan  ->  SAHI line
          odd  ->  max(x1, x2) = max(9, 8) = 9
```

</details>

<details><summary>DRY RUN: A=[1,3,8,9,15], B=[7,11,18,19,21,25] -> 11 (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (pehle mila ke LINE bana, phir har line ke neeche wale number chala; atka tabhi neeche CODE khol)
>
> ```
> nums1 = {2, 4, 9}      m = 3              (code ka A)
> nums2 = {8, 10, 12}    n = 3              (code ka B)
>
> mila ke likh:    2   4   8  |  9   10   12
>                  ----------   ------------
>                      3      |      3
>
> median = ek LINE jo dono taraf barabar baant de.          (8 + 9) / 2.0  =  8.5
>
> even, m + n = 6:
>         _ _ _  ( _ | _ )  _ _ _
>           3     beech ke do    3          left me  (m + n) / 2  =  6 / 2  =  3   sahi
>
> odd, m + n = 7:
>         _ _ _ ( _ ) | _ _ _
>            4        |   3                 (m + n) / 2  =  7 / 2  =  3   ->  median CHHOOT gaya
>            ^ median left ka aakhri        isliye +1:  (m + n + 1) / 2  =  8 / 2  =  4
>
> dono me chalega:   (m + n + 1) / 2        6 -> 3,   7 -> 4
>
>
> BS CHHOTE array pe
>
> m > n    ->  return findMedianSortedArrays(B, A);
>              bada array pe chala to Py minus      <- YAHAN FISLA THA
>              yahan 3 > 3 nahi, aage
>
> low = 0,  high = m            0 aur 3
>                               m - 1 nahi: A ke poore m bhi left me ja sakte
>
> while (low <= high)           asli me mila ke nahi likh sakte. Left ke 3 kahan se aayenge?
>                               kuch nums1 se, baaki nums2 se
>
>
>   ROUND 1     low 0, high 3
>
>     Px = low + (high - low) / 2;             1                nums1 se kitne left me
>     Py = ((m + n + 1) / 2) - Px;             7 / 2 = 3,  3 - 1 = 2        baaki nums2 se
>                                              <- YAHAN FISLA THA (bina + 1)
>
>     line ke paas ke 4 number                 (Px GINTI hai, index nahi: left ka aakhri = Px - 1)
>
>                        x1       x3
>         nums1 ->        2   |   4, 9
>                        x2       x4
>         nums2 ->   8,  10   |   12
>                    ----------------
>                         3   |   3
>
>     x1 = A[Px - 1]       2        Px == 0  ->  INT_MIN       (nums1 ka left khaali)
>     x2 = B[Py - 1]       10       Py == 0  ->  INT_MIN
>     x3 = A[Px]           4        Px == m  ->  INT_MAX       (nums1 ka right khaali)
>     x4 = B[Py]           12       Py == n  ->  INT_MAX
>                          ye check nahi, seedha A[Px] = array ke bahar     <- YAHAN FISLA THA
>
>     C++ ka SYNTAX:   int x1 = (Px == 0) ? INT_MIN : A[Px - 1];
>
>     x1 <= x4 && x2 <= x3    ->  sahi line       sirf TEDHA milaan     <- YAHAN FISLA THA
>         2 <= 12 haan,   10 <= 4 NAHI            line galat, andar nahi gaye
>
>         andar ki do line (inke number ROUND 2 me):
>         (m + n) % 2 == 0    ->  return (max(x1, x2) + min(x3, x4)) / 2.0;     <- YAHAN FISLA THA
>         warna (odd)         ->  return max(x1, x2);     left ka aakhri hi beech wala
>
>     x1 > x4     ->  high = Px - 1;              nums1 se ZYADA le liya
>         2 > 12 nahi                             is example me ye aata hi nahi
>
>     warna       ->  low = Px + 1;
>         10 galat jagah left me aa gaya
>         nums2 se zyada, nums1 se KAM liya                               low = 1 + 1 = 2
>
>
>   ROUND 2     low 2, high 3                    Px = 2,   Py = 3 - 2 = 1
>
>                          x1       x3
>         nums1 ->   2,    4   |    9
>                          x2       x4
>         nums2 ->         8   |    10, 12
>                    ---------------------
>                          3   |    3
>
>         4 <= 10 haan,    8 <= 9 haan            sahi line, andar gaye
>
>         6 even     (max(4, 8) + min(9, 10)) / 2.0  =  17 / 2.0  =  8.5
>                    bracket poore jod pe. 2.0 kyun: 2 se .5 kat jaata
>
>
> loop ke baad  return 0.0;                 yahan kabhi nahi pahunchta, bas kuch lautana hai
> ```
>
> <details><summary>Jo is example me nahi aaya: INT_MIN / INT_MAX (Example 5 pe)</summary>
>
> ```
> nums1 = {1, 2}     nums2 = {3, 4}          jawab 2.5
>
>   ROUND 1     low 0, high 2        Px = 1,   Py = 2 - 1 = 1
>
>         nums1 ->   1   |   2
>         nums2 ->   3   |   4
>
>         1 <= 4 haan,   3 <= 2 NAHI.   1 > 4 nahi                        low = 1 + 1 = 2
>
>   ROUND 2     low 2, high 2        Px = 2,   Py = 2 - 2 = 0
>
>         nums1 ->   1,  2    |   (khaali)        x1 = 2          x3 = INT_MAX   (Px == m)
>         nums2 ->  (khaali)  |   3, 4            x2 = INT_MIN    x4 = 3         (Py == 0)
>
>         2 <= 3 haan,   INT_MIN <= INT_MAX haan          sahi line
>
>         4 even     (max(2, INT_MIN) + min(INT_MAX, 3)) / 2.0  =  (2 + 3) / 2.0  =  2.5
> ```
>
> </details>
>
> **MATHS (pattern nahi, pehle se pata):** int / int neeche kat jaata. `(8 + 9) / 2` = 8, par `(8 + 9) / 2.0` = 8.5.

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **LINE pe BS kyun:** O(log) maanga, mila ke likhna n + m ka kaam hai. Sirf ye dhoondhna hai ki chhote array se kitne left me jaayenge.
> - **ek hi number kyun dhoondhte (Px):** left me kul kitne, wo tay hai. Px mila to Py apne aap.
> - **sirf TEDHA milaan kyun:** x1 <= x3 aur x2 <= x4 to pehle se sach, dono array khud sorted hain.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): STRENGTH OF SOLDIERS (asli OA, Telstra iMocha 16-Dec), sort ki copy pe BS, sabse door = EDGE ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, kisi pattern se seedha nahi aata. Iski trick: SOLDIER `nums` me khada, SAATHI sorted `dummy` me dhoondho.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ STRENGTH OF SOLDIERS (Telstra iMocha OA, 16-Dec)

**SAWAAL**

N soldiers, har ek ki strength di hai. Har soldier ke liye ek REPLACEMENT:
1. baaki N-1 me se (khud nahi)
2. strength <= us soldier ki strength ka 3 guna
3. jiska farak (|strength farak|) SABSE BADA
4. farak barabar -> BADI strength wala
5. koi na mile -> 0

Har soldier ke replacement ki strength, original order me. n <= 10^5.

**Example 1**
```
Input:  18 7 9 2
Output: 2 18 18 0
Kyun:   18: limit 54, sab chalenge, 2 sabse door (16)      -> 2
         7: limit 21, 18 se farak 11, 2 se 5              -> 18
         9: limit 27, 18 se farak 9, 2 se 7               -> 18
         2: limit 6, baaki sab bade                       -> 0
```

**Example 2**
```
Input:  1 2 3 4 5
Output: 3 5 5 1 1
Kyun:   3: 1 se farak 2, 5 se farak 2, barabar -> bada = 5
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - Telstra (16-Dec): copy nahi, test ke AI se hint, sirf brute (dikhte 3 test pass), optimal nahi.
> - BS me `dummy[mid] <= limit` pe `high = mid - 1` likh diya (pehla dhoondha, aakhri chahiye tha) -> sab `j = 0`, output `0 0 0 2`.
> - Pehle sirf `diff2 == diff` -> `dummy[j]`, warna `dummy[0]`: soldier 7 (11 vs 5) pe 2 aata. Teesra case bhool gaya tha.
> - `for` pehle `dummy` pe chalaya, soldier `dummy[i]` -> order ulta.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Strength of Soldiers):** `dummy[mid] <= limit` pe `high = mid - 1` likha tha.
>
> **Raasta:** dummy = [2, 7, 9, 18], soldier 7, limit 21. mid = 1 pe 7 mila, chalega. Par 21 tak ka AAKHRI chahiye.
>
> - 9 aur 18 kis taraf hain, left ya right?
> - Galat wala kis taraf gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Right me.
> - Left gaya, 9 aur 18 kabhi dikhe hi nahi. Isliye mila to `low = mid + 1`, tab j = 3 (18).
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Strength of Soldiers):** sirf `diff == diff2` pe `dummy[j]` diya, warna `dummy[0]`.
>
> **Raasta:** wahi soldier 7. 18 se farak 11, 2 se farak 5.
>
> - Sabse DOOR kaun?
> - Galat wale code ne kise lautaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 18.
> - 2 lauta diya, kyunki 11 == 5 nahi.
>
> ```
> diff bada     ->  dummy[j]
> barabar       ->  dummy[j]
> diff2 bada    ->  dummy[0]
> ```
>
> - Pehle do case ek saath: `if (diff >= diff2)`.
>
> </details>
>
> Yaad aaya to badhiya, nahi to neeche apna brute dekh, phir copy pe `18 7 9 2` chala.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.** (16-Dec: Telstra me copy nahi uthayi, AI se hint, BS pe bhaaga. Raat ko copy pe khud nikla.)
>
> **▸ COPY + TEMPLATE** (tera wala; copy pe likh, phir har STEP ke neeche wala soldier chala; atka tabhi neeche CODE khol)
>
> ```
> nums  = 18  7  9  2        (soldier yahan, ORIGINAL order)
>
> index =  0  1  2  3
> dummy =  2  7  9 18        (sort ki copy, saathi yahan)
>
> jawab =  2 18 18  0        (nums ke order me)
>
> 18 ke liye 2, 7, 9 teeno chalenge (54 tak), par 2 sabse DOOR -> 2
> 7 ke liye beech wale (9) kabhi nahi jeette; jeetta hamesha EDGE wala:
>                            dummy[0] ya 3 guna tak ka aakhri
>
>
> STEP 1: dummy = nums ki copy, use sort karo
>
>     sort(begin(dummy), end(dummy));      nums ko sort NAHI: jawab original order me chahiye
>
>
> STEP 2: nums pe loop, soldier = nums[i]
>
>     dummy[i] NAHI: jawab sorted order me aa jaata (16-Dec ka "order" wala jaal)   <- YAHAN FISLA THA
>
>     limit = 3 * nums[i];
>         soldier 7     limit = 3 x 7 = 21
>         soldier 2     limit = 3 x 2 = 6
>
>     BS dummy pe:  low = 0, high = dummy.size() - 1, j = -1
>                   j = dummy me limit tak (<= limit) ka AAKHRI index
>
>     while (low <= high)                  < nahi: soldier 2 pe low = high = 0 aata, wo chhoot jaata
>         mid = low + (high - low) / 2;
>
>         dummy[mid] <= limit    ->  j = mid;
>                                    low = mid + 1;
>
>             soldier 7     low 0, high 3, mid 1 (7)
>                               7 <= 21, chalega                        j = 1
>                               AAKHRI chahiye, right me aur dekho      low = 1 + 1 = 2
>                                                    <- YAHAN FISLA THA (left gaya)
>                           low 2, high 3, mid 2 (9)
>                               9 <= 21, ye bhi, aur right              j = 2, low = 3
>                           low 3, high 3, mid 3 (18)
>                               18 <= 21, ye bhi                        j = 3, low = 4, khatam
>
>         warna                  ->  high = mid - 1;
>
>             soldier 2     low 0, high 3, mid 1 (7)
>                               7 > 6, limit se bahar, chhota chahiye   high = 1 - 1 = 0
>                           low 0, high 0, mid 0 (2)
>                               2 <= 6, upar wali line lagi             j = 0, low = 1, khatam
>
>
> STEP 3: j == 0             ->  ans.push_back(0);
>         soldier 2     j = 0      limit tak sirf index 0 ka 2, yaani khud. Saathi koi nahi
>
>
> STEP 4: warna, dono EDGE naapo
>
>     diff  = abs(nums[i] - dummy[j]);     right edge
>     diff2 = abs(nums[i] - dummy[0]);     left edge
>
>     diff >= diff2          ->  ans.push_back(dummy[j]);
>         soldier 7     |7 - 18| = 11,  |7 - 2| = 5        11 bada, dummy[3] = 18
>                       >= kyun: diff bada YA barabar      <- YAHAN FISLA THA (sirf == likha)
>                       barabar pe bada chahiye, sorted me bada = dummy[j]
>
>     warna                  ->  ans.push_back(dummy[0]);
>         soldier 18    limit 54, j = 3 (KHUD pe ruka)
>                       |18 - 18| = 0,  |18 - 2| = 16      16 bada, dummy[0] = 2
>                       j khud pe ho to farak 0, apne aap haara. Alag case nahi chahiye
>
>
> STEP 5: return ans;
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **sort kyun:** sorted line me sabse DOOR wala hamesha kinare pe hota. Beech wale dekhne hi nahi.
> - **BS kyun:** left kinara to dummy[0] hai. Right kinara (3 guna tak ka aakhri) har soldier ka alag, wo BS se.
> - **do array kyun:** nums order yaad rakhta hai (kis soldier ka jawab), dummy dhoondhne ke kaam aata hai.

<br>

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** "har element ke liye, shart ke andar, SABSE DOOR / PAAS saathi" + n = 10^5 -> sort ki COPY + har element pe BS. Sabse door = kinara (dummy[0] ya BS wala j). Arpan (17-Dec raat): "is sawaal me trick nahi thi, proper copy-pen ka sawaal; BS nikaalna hi badi baat, pattern brute se aaya".

**BRUTE (Arpan, 16-Dec shaam, 02_BRUTE ke teen sawaal se khud)**
```cpp
vector<int> replacements(vector<int> strength)
{
    vector<int> ans;
    for (int i = 0; i < strength.size(); i++)
    {
        int maxDiff = 0;
        int val = 0;
        for (int j = 0; j < strength.size(); j++)
        {
            if (strength[j] <= 3 * strength[i] && j != i)
            {
                int diff = abs(strength[i] - strength[j]);
                if (maxDiff < diff || diff == maxDiff && strength[j] > val)
                {
                    maxDiff = diff;
                    val = strength[j];
                }
            }
        }
        ans.push_back(val);
    }
    return ans;
}
```

<details open><summary><b>CODE</b> (BS, 10^5 me 0.009 sec)</summary>

```cpp
vector<int> replacements(vector<int> nums)
{
    vector<int> ans;
    vector<int> dummy = nums;               // ★ copy sort, nums waisa hi: jawab ORIGINAL order me chahiye, nums hi sort kiya to order gaya
    sort(begin(dummy), end(dummy));

    for (int i = 0; i < nums.size(); i++)   // ★ soldier nums se (dummy se NAHI): dummy[i] liya to jawab sorted order me aata
                                            //   18 7 9 2 pe "0 18 18 2" aata, sahi "2 18 18 0"
    {
        int limit = 3 * nums[i];
        int low = 0, high = dummy.size() - 1, j = -1;
        while (low <= high)                 // ★ <= , < nahi: sorted [2, 7, 9, 18], soldier 2 (had 6): 7 > 6 -> high = 0, ab low = 0, high = 0
                                            //   < hota to loop yahin ruk jaata, 2 khud check hi nahi hota, j = -1 reh jaata; <= se 2 dikha, j = 0
                                            //   (motu bhai ka comment, REDO_1 18-Dec: "2, 7, 9, 18 pe chala ke dekh, apne aap pata chalega")
        {
            int mid = low + (high - low) / 2;
            if (dummy[mid] <= limit)
            {
                j = mid;
                low = mid + 1;              // ★ 3 guna tak ka AAKHRI -> right
            }
            else
            {
                high = mid - 1;
            }
        }
        if (j == 0)                         // ★ sirf khud: limit tak dummy me sirf index 0 (soldier khud), saathi koi nahi -> 0
                                            //   soldier 2: limit 6, dummy = 2 7 9 18 me 6 tak sirf 2 -> j = 0 -> 0
        {
            ans.push_back(0);
        }
        else
        {
            int diff = abs(nums[i] - dummy[j]);
            int diff2 = abs(nums[i] - dummy[0]);

            if (diff >= diff2)              // ★ barabar pe bada = dummy[j]
            // copy pe teen case (dummy = 2 7 9 18):
            //   soldier 7 : |7-18| = 11  vs  |7-2| = 5    -> diff bada  -> dummy[j] = 18
            //   soldier 18: |18-18| = 0  vs  |18-2| = 16  -> diff2 bada -> dummy[0] = 2
            //   (1 2 3 4 5) soldier 3: |3-5| = 2 vs |3-1| = 2 -> barabar -> bada = dummy[j] = 5
            {
                ans.push_back(dummy[j]);
            }
            else
            {
                ans.push_back(dummy[0]);
            }
        }
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-658 Find K Closest Elements (sorted me paas wale) · LC-2563 Count the Number of Fair Pairs (har element pe bound)





<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): FIND K CLOSEST, BS number pe nahi, k size ki WINDOW ke START pe ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai. Iski trick: BS number pe nahi, k size ki window ke START pe.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ FIND K CLOSEST ELEMENTS (LC-658)

**SAWAAL**

Sorted array `arr`, aur do number `k`, `x`.
`arr` me se wo `k` element lautao jo `x` ke sabse paas hain, chhote se bade order me.
- `|a - x| < |b - x|` -> a zyada paas
- `|a - x| == |b - x|` aur `a < b` -> a zyada paas (chhota jeeta)

**Example 1**
```
Input:  arr = [1,2,3,4,5], k = 4, x = 3
Output: [1,2,3,4]
Kyun:   number          :  1  2  3  4  5
        3 se kitna door :  2  1  0  1  2
        2, 3, 4 sabse paas, ye teen pakke. Chautha ek hi aayega, 1 ya 5:
        1 aur 5 dono 3 se 2 door, barabar pe chhota (1) jeeta.
```

**Example 2**
```
Input:  arr = [1,2,3,4,5], k = 4, x = 5
Output: [2,3,4,5]
Kyun:   1 sabse door (4), wo bahar.
```

**Example 3**
```
Input:  arr = [1,1,2,3,4,5], k = 4, x = -1
Output: [1,1,2,3]
Kyun:   x sabse chhote se bhi chhota, to shuru ke 4.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - 16-Dec: copy pe pattern nikal gaya tha, par `x - arr[mid]` wala BS pehle kabhi likha nahi tha, code nahi bana. 17-Dec khud 11/11.
> - 19-Dec REDO_1: `[1,2,3,4,5]`, k = 4, x = 3, mid = 0 pe dry run me 1 ki takkar **4** se kar di (window ke ANDAR ka aakhri). Takkar bahar khade `arr[mid + k] = 5` se hoti hai, 2 vs 2 barabar = chhota (1) jeeta, low nahi hilta.
> - 19-Dec REDO_1: `while (low <= high)` ke saath `high = mid` me atka. low = high = 0 pe mid = 0, high phir 0 = loop kabhi nahi rukta. `high = mid` hai to `low < high`.
> - 19-Dec REDO_1: aakhri loop me `arr[low + i]` likh raha tha jabki i khud `low` se chal raha. low = 0 (happy case) pe chal gaya; low aage ho to index bahar. (motu bhai: "jawab seedha tha, dimaag ne tod-mod kiya; ruk ke dekh, i kahan se chal raha.")
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find K Closest, LC-658):** window ke first ki takkar window ke ANDAR wale 4 se kar di (19-Dec REDO_1).
>
> **Raasta:** arr = [1, 2, 3, 4, 5], k = 4, x = 3, mid = 0. Copy pe window ka dabba bana: [1 2 3 4] 5.
>
> - Window ek kadam right gayi to kaun bahar jaayega?
> - Kaun andar aayega?
> - Takkar unhi do ki. Kaun jeeta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 bahar. Yaani `arr[mid]`.
> - 5 andar. Yaani `arr[mid + k]`.
> - 3 - 1 = 2, 5 - 3 = 2. Barabar, chhota jeeta. Window wahin.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find K Closest, LC-658):** i `low` se chalaya, phir bhi `arr[low + i]` push kiya (19-Dec REDO_1).
>
> **Raasta:** wahi arr, x = 5   (sahi 2 3 4 5). low = 1. Pehla round i = 1.
>
> - `arr[low + i]` kis index pe gaya?
> - Wahan 2 hai kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Index 1 + 1 = 2.
> - Nahi, wahan 3 hai (galat). i khud low se low + k tak chal raha, to seedha `arr[i]`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: arr = [1, 2, 3, 4, 5], k = 4, x = 5</b> (window ka START kahan, phir i kahan)</summary>
>
> ```
> KADAM 1    low = 0, high = 1, mid = 0      window mid se shuru, 4 number
>   index        0       1       2       3       4
>   arr         [1       2       3       4]      5
>                ^                               ^
>               mid                            mid+k
>            window right gayi to 1 bahar, 5 andar. Takkar inhi do ki:
>            5 - 1 = 4   >   5 - 5 = 0 ?   haan   ->  1 zyada door, window right
>            low 0 se 1 pe gaya, high 1 pe hi KHADA
>
> KADAM 2    low = 1, high = 1    1 < 1 ?  nahi, loop khatam
>   index        0       1       2       3       4
>   arr          1      [2       3       4       5]
>                        ^
>                       low
>            jawab wali window low = 1 se shuru
>
> KADAM 3    ab push wala loop: i = low = 1
>   index        0       1       2       3       4
>   arr          1      [2       3       4       5]
>                        ^
>                        i
>                       low
>            arr[i] = arr[1] = 2      ans = [2]      (arr[low + i] hota to arr[2] = 3, galat)
>
> KADAM 4    i++   i 1 se 2 pe gaya, low 1 pe hi KHADA
>   index        0       1       2       3       4
>   arr          1      [2       3       4       5]
>                        ^       ^
>                       low      i
>            arr[i] = arr[2] = 3      ans = [2, 3]
>
> KADAM 5    i++   i 2 se 3 pe gaya, low 1 pe hi KHADA
>   index        0       1       2       3       4
>   arr          1      [2       3       4       5]
>                        ^               ^
>                       low              i
>            arr[i] = arr[3] = 4      ans = [2, 3, 4]
>
> KADAM 6    i++   i 3 se 4 pe gaya, low 1 pe hi KHADA
>   index        0       1       2       3       4
>   arr          1      [2       3       4       5]
>                        ^                       ^
>                       low                      i
>            arr[i] = arr[4] = 5      ans = [2, 3, 4, 5]
> ```
>
> </details>
>
> Yaad aaya to badhiya, nahi to copy pe `1 2 3 4 5, k = 4, x = 3` chala.

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **19-Dec REDO me teen jagah phisla tha. Copy pe `[1,2,3,4,5]`, k = 4, x = 3 likh ke pehle ye teen khud se poochh:**
>
> 1. low = 0, high = ?, mid = 0. Window `[1 2 3 4]`. 1 ki takkar **kisse**? 4 window ke ANDAR hai ya BAHAR? `arr[mid + k]` kya hai?
> 2. Dono barabar door nikle. low aage bhejega? Jawab to `1 2 3 4` hai. high = mid - 1 karega to mid (jo khud jawab hai) ka kya hua? high = mid kiya to loop `low <= high` rahega ya `low < high`? low = high = 0 pe chala ke dekh.
> 3. Aakhri loop: low pe khada, k element chahiye. i kahan se kahan chalega, aur push `arr[i]` ya `arr[low + i]`? low = 1 hota to kya hota?
>
> Jawab upar "TU YAHAN FISLA THA" wale dabbe me.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (window copy pe khud bana, phir har STEP ke neeche wala number chala; atka tabhi neeche CODE khol)
>
> ```
> index:  0  1  2  3  4
> arr  :  1  2  3  4  5        k = 4, x = 3          jawab 1 2 3 4
>                              k = 4, x = 5          jawab 2 3 4 5   (Example 2, saath me chalega)
>
>
> STEP 1: 4 element chahiye, window kahan tak start ho sakti?
>
>     low  = 0
>     high = arr.size() - k         5 - 4 = 1
>                                   index 2 se shuru kiya to 4 element bachte hi nahi
>
>
> STEP 2: while (low < high)        <= nahi: high = mid ke saath kabhi nahi rukta   <- YAHAN FISLA THA
>
>     mid = low + (high - low) / 2
>         low 0, high 1, mid 0      mid = window ka START, number nahi
>
>     mid = 0:   [ 1  2  3  4 ]  5
>                  ^             ^
>           window ka first   bahar ka next
>               arr[mid]        arr[mid + k]
>
>         takkar inhi do ki: 1 aur 5. 4 to window ke ANDAR hai      <- YAHAN FISLA THA
>
>     x - arr[mid] > arr[mid + k] - x    ->  low = mid + 1;
>         x = 3     3 - 1 = 2  >  5 - 3 = 2 ?   nahi, barabar. Neeche warna me jaayenge
>         x = 5     5 - 1 = 4  >  5 - 5 = 0 ?   haan, 1 zyada door = GHAATA, window right
>                                               low = 0 + 1 = 1
>
>     warna                              ->  high = mid;
>         x = 3     barabar pe chhota (1) jeeta, window wahin
>                   mid - 1 nahi: mid khud jawab ho sakta
>                                               high = mid = 0
>
>     x = 3     low 0, high 0     0 < 0 nahi, loop khatam
>     x = 5     low 1, high 1     1 < 1 nahi, loop khatam
>
>
> STEP 3: low = jawab wali window ka START
>
>     i = low se, i < low + k            ->  ans.push_back(arr[i]);
>         x = 3     i = 0, 1, 2, 3        ->  1 2 3 4
>         x = 5     i = 1, 2, 3, 4        ->  2 3 4 5
>                   arr[low + i] NAHI: i khud low se chal raha      <- YAHAN FISLA THA
>
>     return ans;
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **BS kyun:** array sorted hai, isliye k sabse paas wale hamesha ek saath baithe hain, ek k size ki window.
> - **START pe BS kyun:** window ka START mil gaya to baaki k - 1 apne aap mil gaye. Bas ek number dhoondhna hai.
> - **aadha kaise phenke:** window ka first aur bahar ka next, jo zyada door wo haara. Usi se left ya right tay.

<br>

> [!IMPORTANT]
> **PEHCHAAN:** sorted array + "k sabse paas wale" -> k size ki window ke START pe BS. Arpan (17-Dec): "isme kuch jaadu nahi; concept kabhi-kabhi clear nahi hota, isliye aadmi atakta."

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> findClosestElements(vector<int> &arr, int k, int x)
{
    // [1,2,3,4,5],    k = 4, x = 3
    vector<int> ans;
    int low = 0, high = arr.size() - k;     // ★ window ka start, n - k se aage nahi
    while (low < high)                      // ★ < (<= nahi): high = mid ke saath <= atak jaata
                                            //   [1,2,3,4,5], k = 4, x = 3: low = high = 0 pe mid 0, high phir 0 (ghoomta rahega)
                                            //   aur x = 5 pe low = high = 1: arr[mid + k] = arr[5] array ke bahar
    {
        int mid = low + (high - low) / 2;
        if (x - arr[mid] > arr[mid + k] - x) // ★ window ka first zyada door = GHAATA
                                             // ★ > (>= nahi): barabar pe chhota jeeta. x = 3: 3 - 1 = 2 > 5 - 3 = 2 ? nahi -> high = mid -> 1 2 3 4
                                             //   >= hota to low = 1 -> 2 3 4 5 (galat)
        {
            low = mid + 1;
        }
        else
        {
            high = mid;                     // ★ mid khud jawab ho sakta, mid - 1 nahi
        }
    }

    for (int i = low; i < low + k; i++)
    {
        ans.push_back(arr[i]);
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-1300 Sum of Mutated Array Closest to Target


