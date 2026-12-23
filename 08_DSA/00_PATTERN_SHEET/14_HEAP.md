## PATTERN 14 — HEAP (priority_queue: min/max top pe)

> [!CAUTION]
> ## Arpan bhai, ye HEAP hai.
>
> **BROAD IDEA:** baar-baar MIN ya MAX + data BADALTA -> HEAP (sort mahenga). top O(1), push/pop O(log n).
>
> **Aasaan shabdon me:** asli sawaal har baar ek: **is sawaal me MIN-heap ya MAX-heap?**
>
> **Yaad hai?** Aaj (14-Dec) tune kaha: heap ke zyaadatar sawaal trick wale hain, ekdum pata lagna chahiye ki yahan max lagega ya min.

**Is file ke upar:** KAB · kaunsa heap (RUK) · C++ syntax · comparator "b ko dekho" · do shart wala comparator · top-k edge · yahan nahi milengi

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** top-K · k-th largest / smallest · baar-baar min / max aur data badal raha · merge-k-lists · Dijkstra · median-stream. **REAL:** emergency-room (severity top pe).

<br>

---

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **MIRROR-RULE:** "k sabse BADE" -> $\color{orange}{\textbf{MIN-heap size k}}$ ; "k sabse CHHOTE" -> $\color{lime}{\textbf{MAX-heap size k}}$. O(n log k).
>
> **Aasaan shabdon me:** k sabse BADE chahiye to MIN-heap (chhota bahar phenko, bade bachte). Ulta lagta hai, yahi jaal hai. Baar-baar SABSE BADA uthao -> MAX-heap · baar-baar SABSE CHHOTA -> MIN-heap · median -> DONO.

<br>

---

<br>

### C++ syntax

- `priority_queue<int>` = **MAX-heap** · `priority_queue<int, vector<int>, greater<int>>` = **MIN-heap**
- ops: `pq.push(x)` · `pq.top()` · `pq.pop()` · `pq.size()` · `pq.empty()`

<br>

---

<br>

### COMPARATOR — "B KO DEKHO"

> [!IMPORTANT]
> **★★ COMPARATOR — "B KO DEKHO" (Arpan ka apna rule, ratta nahi):**
> comparator me sirf ye dekho ki  b  kis taraf pada hai:
>
> `return a < b;`      ->  b BADA wala hai     ->  MAX-heap
>
> `return a > b;`      ->  b CHHOTA wala hai   ->  MIN-heap
>
> Ye sirf trick nahi, theek bhi hai. Comparator asal me poochta hai "kya a ki priority b se KAM hai?".
> a < b likhne ka matlab hua "chhota = kam priority" -> bada upar = max-heap.
> "b ko dekho" seedha wahi baat pakad leta hai, bina poora vaakya soche.

```
   Bade objects pe bhi wahi:
       return a->val > b->val;      ->  b chhota  ->  MIN-heap
       return a.dist  < b.dist;     ->  b bada    ->  MAX-heap
       priority_queue<int>                             -> max-heap (default)
       priority_queue<int, vector<int>, greater<int>>  -> min-heap
```

(Doosra tareeka, agar kabhi shak ho: comparator = SORT ka niyam. a<b = ascending [1,3,5,9].
sort() shuru se padhta hai, priority_queue aakhir se uthata hai -> 9 top pe = max-heap.
Dono raaste ek hi jagah pahunchte hain.)

<br>

---

<br>

### DO SHART WALA COMPARATOR (time bada pehle, time barabar ho to naam ABC)

```
   carol 60 · bob 30 · alice 60 · dan 90
   ->  dan(90)  alice(60)  carol(60)  bob(30)
              (alice, carol dono 60 -> naam se: alice pehle)
```

> [!IMPORTANT]
> **C++ me string seedha `<` se milti hai:** `"alice" < "bob"` = true -> ABC order. Koi method nahi.
> Java me string pe `<` nahi chalta -> `a.compareTo(b)` (minus = a pehle).

**C++ SORT** (sort shuru se padhta hai, jo pehle chahiye wo `true`):
```cpp
sort(v.begin(), v.end(), [](auto &a, auto &b) {
    if (a.second != b.second) return a.second > b.second;   // time bada pehle
    return a.first < b.first;                                // naam ABC
});
```

**C++ PRIORITY_QUEUE** (aakhir se uthata hai -> dono shart ULTI, "B KO DEKHO"):
```cpp
auto cmp = [](auto &a, auto &b) {
    if (a.second != b.second) return a.second < b.second;   // b bada time -> b upar
    return a.first > b.first;                                // b chhota naam -> b upar
};
priority_queue<pair<string,int>, vector<pair<string,int>>, decltype(cmp)> pq(cmp);
```

**JAVA** (sort aur PriorityQueue dono me SAME comparator, Java PQ chhota pehle nikaalta = sort jaisa):
```java
Comparator<Map.Entry<String,Integer>> cmp = (a, b) -> {
    if (!a.getValue().equals(b.getValue()))                  // Integer ko != se nahi, .equals
        return Integer.compare(b.getValue(), a.getValue());  // time bada pehle
    return a.getKey().compareTo(b.getKey());                 // naam ABC
};
list.sort(cmp);                                              // ya
PriorityQueue<Map.Entry<String,Integer>> pq = new PriorityQueue<>(cmp);
```

<br>

> [!WARNING]
> <details open><summary><b>COPY PE CHALAO (poore pattern ke liye)</b></summary>
>
> - Sort wala comparator heap me: carol 60, bob 30, alice 60 likho. comparator "time bada pehle, time barabar to naam ABC" se sort karo, list likho. ab wahi comparator priority_queue me daalo: heap upar wo uthata jo sort list me AAKHIR me hota. sort list ka aakhri kaun hai? pehle kaun nikla, aur pehle kise nikalna tha? dono shart ka kya karna padega? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> $\color{red}{\textbf{Galti:}}$ C++ priority_queue me sort wala comparator  ->  **Sahi:** dono shart ulti (`<` aur `>` palat)
> **Kyun:** sort shuru se padhta hai, priority_queue aakhir se uthata hai. Java me ye jhanjhat nahi, dono jagah ek hi.
>
> </details>
>
> </details>

<br>

---

<br>

### 2 EDGE

> [!WARNING]
> <details open><summary><b>COPY PE CHALAO (poore pattern ke liye)</b></summary>
>
> - Top k ke liye kaunsa dabba: nums = [5,1,9,3], k = 2 likho. pehle sab ko max dabbe me daal ke 2 nikaalo: dabbe me ek saath kitne baithe? ab sirf k jagah ka dabba banao, bhara to ek bahar: kaun bahar jaana chahiye taaki 2 sabse bade bachein, to upar kaun? dono tareeke me dabba kitna bada hua? dekh.
> - Comparator ki disha: `return a < b;` aur `return a > b;` likho. a = 3, b = 7 rakh ke dono chalao. jab true aaye to b upar jaata (b ki priority zyada). dono me upar 7 aaya ya 3? b kis taraf pada tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **★ EDGE (top K):** MIN-heap of size k (sab max-heap me daal ke k pop = O(n log n), haar gaye).
>
> **Arpan ke shabd (14-Dec):** dono se jawab aata hai, bas pata ho kab rokna; chhote number pe dono barabar. Bade data pe farak: 10 lakh me se top 10 -> min-heap K pe roka = heap me kabhi 10 se zyada nahi (jagah K, har kaam log K); max-heap me sab daala = jagah n. Heap SORTED nahi hota: heapify ka niyam bas parent apne bachchon se bada (max) / chhota (min).
>
> **★ EDGE (comparator):** B KO DEKHO -> a < b = b bada = MAX-heap · a > b = b chhota = MIN-heap (upar poora).
>
> </details>
>
> </details>

<br>

---

<br>

**★ YAHAN NAHI MILENGI** ("k-th / median" sun ke heap lagta hai, par nahi):
- median of 2 sorted arrays  ->  PATTERN 7 (BINARY SEARCH)
  - stream nahi hai — do SORTED array hain -> ek CUT dhoondo, O(log)
- kth smallest in BST        ->  PATTERN 12 (TREES)
  - BST ka INORDER khud sorted deta hai -> k-1 wala element, heap ki zaroorat nahi





<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): LAST STONE WEIGHT, max-heap se do nikaalo, farak wapas ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: MAX-heap. Do sabse bhaari nikaalo, takrao, farak bacha to wapas daalo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Last Stone Weight (LC-1046)
> priority_queue<int> pq;                            (MAX-heap, saare stones andar)
> while (pq.size() > 1) {
>     int x = pq.top();                              (sabse bada)
>     pq.pop();
>     int y = pq.top();                              (doosra sabse bada)
>     pq.pop();
>     int diff = abs(y - x);
>     if (diff > 0)
>         pq.push(diff);                             (bacha tukda wapas)
> }
> return pq.empty() ? 0 : pq.top();
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ ant me seedha `return pq.top();` likha tha.
>
> **Raasta:** stones = `[1, 1]`, sahi 0. Dono takraaye, farak 0.
>
> - Heap me wapas kuch gaya?
> - Ab heap me kitne bache?
> - `pq.top()` pe kya hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, farak 0 hai.
> - Ek bhi nahi, heap khaali.
> - Crash. Isliye pehle khaali dekho: `return pq.empty() ? 0 : pq.top();`
>
> </details>
>
> Copy pe likh: `[2, 7, 4, 1, 8, 1]`. Har takkar ke baad heap me kya bacha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> takkar      farak     heap me bacha
> 8 aur 7     1         4  2  1  1  1
> 4 aur 2     2         2  1  1  1
> 2 aur 1     1         1  1  1
> 1 aur 1     0         1
> ```
>
> Jawab 1.
>
> </details>

### ▸ LAST STONE WEIGHT (LC-1046, Easy)

**SAWAAL**

stones[] me pattharon ka wazan diya hai.
Har baari do sabse bhaari patthar takraate hain: barabar hon to dono khatam, warna bhaari wala farak jitna bachta hai.
Aakhir me jo patthar bache uska wazan lautao, koi na bache to 0.

**Example 1**
```
Input:  stones = [3,7,2]
Output: 2
Kyun:   7 aur 3 takraaye -> 7 - 3 = 4 bacha. Ab [4, 2].
        4 aur 2 takraaye -> 4 - 2 = 2 bacha. Ek hi patthar bacha = 2.
```

**Example 2**
```
Input:  stones = [2,7,4,1,8,1]
Output: 1
Kyun:   8, 7 -> 1 bacha   [2, 4, 1, 1, 1]
        4, 2 -> 2 bacha   [2, 1, 1, 1]
        2, 1 -> 1 bacha   [1, 1, 1]
        1, 1 -> dono khatam [1]. Bacha 1.
```

**Example 3**
```
Input:  stones = [1]
Output: 1
Kyun:   ek hi patthar, takraane ko koi nahi. Wahi bacha: 1.
```

**Example 4**
```
Input:  stones = [2,2]
Output: 0
Kyun:   2 aur 2 barabar, dono khatam. Kuch nahi bacha, isliye 0.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
MAX-heap: sabse bada upar
stones :  3  7  2

                                 (7 3)     (4 2)
                                   ^         ^
        .---.   .---.   .---.    .-|-.     .-|-.    .---.
        |  3|   |  7|   |  7|    |  7|     |  4|    |  2|
        '---'   |  3|   |  3|    |  3|     |  2|    '---'
                '---'   |  2|    |  2|     '---'
                        '---'    '---'
daala : +3      +7      +2      phir +4   phir +2   bacha

ans = 2 (ek hi bacha)
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> stones :  2   7   4   1   8   1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1. (8,7 -> 1 · 4,2 -> 2 · 2,1 -> 1 · 1,1 -> 0 · ek 1 bacha)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> dher 2 7 4 1 8 1    sabse bhaari do? 8, 7   farak 1 wapas  -> dher 2 4 1 1 1
> dher 2 4 1 1 1      sabse bhaari do? 4, 2   farak 2 wapas  -> dher 2 1 1 1
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har round dher badal gaya (farak wapas aaya). Sabse bhaari do har baar turant kaun dega?
> 2. Is dher pe loop kab rukega: ek patthar bacha tab, ya khaali hua tab? Dono pe kya lautaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **MAX-heap** (`priority_queue<int>`): sort ek baar ka hai, yahan dher har round badalta.
> - **`while (pq.size() > 1)`:** takraane ko 2 chahiye.
> - **farak 0 ho to wapas mat daalo** (`if (diff > 0)`).
> - **ant me `pq.empty() ? 0 : pq.top()`:** sab khatam ho sakte (tera test [1,1] -> 0).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> seedha `pq.top()` (khaali dabbe pe crash)
>
> </details>

**CODE**
```cpp
int lastStoneWeight(vector<int> &stones) {  // har turn 2 SABSE BHAARI smash, diff wapas, till <=1 bache
    priority_queue<int> pq;                 // ★ MAX: har turn 2 sabse BHAARI chahiye
    for (int i = 0; i < stones.size(); i++)
        pq.push(stones[i]);
    while (pq.size() > 1) {                 // >1: smash ko 2 pathar chahiye
        int x = pq.top();                   // sabse bada
        pq.pop();
        int y = pq.top();                   // doosra sabse bada
        pq.pop();
        int diff = abs(y - x);
        if (diff > 0)                       // barabar -> 0 = dono khatam
            pq.push(diff);                  // bacha pathar wapas heap me
    }
    return pq.empty() ? 0 : pq.top();       // ★ empty pehle: sab khatam to top() crash
}   // heap kyun (sort nahi): smash ke baad set BADALTA -> baar-baar "2 max"
```

**Milte-julte (mann ho to):** LC-2558 Take Gifts From the Richest Pile · LC-1962 Remove Stones to Minimize the Total



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: HEAP OF SIZE K / TOP-K  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Kth Largest Element in an Array (LC-215) -> K Closest Points to Origin (LC-973) -> Top K Frequent Elements (LC-347).**
>
> Dhaancha = Kth Largest (tera hi code): heap ko k se bada mat hone do.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ KTH LARGEST ELEMENT IN AN ARRAY (LC-215, Medium)

**SAWAAL**

Ek array aur ek number k diya hai.
Array ka k-va sabse bada number lautao.

**Example 1**
```
Input:  nums = [3,2,1,5,6,4], k = 2
Output: 5
Kyun:   bade se gino: 6 (1st), 5 (2nd). 2nd sabse bada = 5.
```

**Example 2**
```
Input:  nums = [3,2,3,1,2,4,5,5,6], k = 4
Output: 4
Kyun:   bade se gino: 6, 5, 5, 4. Dono 5 alag-alag gine jaate hain.
        4th sabse bada = 4.
```

**Example 3**
```
Input:  nums = [1], k = 1
Output: 1
Kyun:   ek hi number, wahi sabse bada: 1.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
MIN-heap: sabse chhota upar (size > k pe top bahar)
nums :  3  2  1  5  6  4      k = 2

                         (1)     (2)     (3)     (4)
                          ^       ^       ^       ^
        .---.   .---.   .-|-.   .-|-.   .-|-.   .-|-.   .---.
        |  3|   |  2|   |  1|   |  2|   |  3|   |  4|   |  5|
        '---'   |  3|   |  2|   |  3|   |  5|   |  5|   |  6|
                '---'   |  3|   |  5|   |  6|   |  6|   '---'
                        '---'   '---'   '---'   '---'
daala : +3      +2      +1      +5      +6      +4      bache

top = 5 = ans
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (k-va sabse bada = bade se gino, k-ve number pe ruko; atka tabhi neeche CODE khol)
>
> ```
> k = 2
> index:  0  1  2  3  4  5
> nums :  3  2  1  5  6  4                bade se 6, 5   ->  doosra 5
>
> pq = MIN-heap                           sirf k (2) number paas rakh, jo ab tak ke 2 sabse bade hon
>                                         MIN kyun: bahar sabse CHHOTA jaana, wahi top pe baithe
>     priority_queue<int, vector<int>, greater<int>> pq;            (C++ ka SYNTAX)
>
>
> STEP 1: nums pe loop, har number it
>
>     pq.push(it);
>
>     pq.size() > k     ->  pq.pop();     sabse chhota bahar, sirf k sabse bade bache
>
>         push     bahar gaya     heap (left wala = top)
>         3        -              3
>         2        -              2  3    do hi hain, dono rakho
>         1        1              2  3    teen ho gaye, 2 hi rakhne: 1 sabse chhota, bahar
>         5        2              3  5    {2, 3, 5} me 2 sabse chhota, bahar
>         6        3              5  6    {3, 5, 6} me 3 bahar
>         4        4              5  6    4 aaya aur wahi sabse chhota, wahi bahar
>
>
> STEP 2: return pq.top();
>         ant me bache {5, 6}, top 5      jawab 5
>                                         top kyun: k bade me se sabse chhota = k-va sabse bada
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **heap kyun:** har naye number pe turant pata chahiye ki paas wale k me sabse chhota kaun. `top()` wahi deta.
> - **MIN kyun, MAX nahi:** k sabse BADE bachane hain, to phenkna chhota hai.
> - **size k kyun:** heap k se bada nahi hota, isliye O(n log k). Poora sort O(n log n).

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int findKthLargest(vector<int> &nums, int k) {   // top-K ka core
    priority_queue<int, vector<int>, greater<int>> pq;   // ★ MIN: size>k pe sabse CHHOTA evict
    for (auto &it : nums) {
        pq.push(it);
        if (pq.size() > k)
            pq.pop();                       // sabse chhota nikaalo -> sirf k SABSE BADE bache
    }
    return pq.top();                        // k bade me se sabse chhota = k-th largest
}   // O(n log k) (sort O(n log n) se behtar)
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale K CLOSEST POINTS (LC-973) aur TOP K FREQUENT (LC-347) me.
> ```
> K CLOSEST POINTS
> sawaal       origin ke sabse PAAS wale k point
> kyun wahi    wahi k ka heap, k se bada hua to ek bahar
> badla 1      MIN-heap      ki jagah  MAX-heap             (ulta: sabse DOOR wala bahar phenkna)
> badla 2      push(it)      ki jagah  {distance, point}
> badla 3      sirf top      ki jagah  heap ke saare point  (k ke k lautane)
>
> TOP K FREQUENT
> sawaal       sabse zyada BAAR aane wale k number
> kyun wahi    wahi MIN-heap size k, sabse kam baar wala bahar
> badla 1      loop se pehle map me ginti
> badla 2      push(it)      ki jagah  {ginti, number}      (loop ab map pe)
> badla 3      sirf top      ki jagah  heap ke saare number
> ```

**Milte-julte (mann ho to):** LC-703 Kth Largest Element in a Stream · LC-414 Third Maximum Number



<br>

<p align="center">████████████████</p>

<br>

### ▸ K CLOSEST POINTS TO ORIGIN (LC-973, Medium)

**SAWAAL**

points[] me [x, y] points diye hain aur ek number k.
Origin (0, 0) ke sabse paas wale k points lautao.
Distance = x\*x + y\*y, aur jawab kisi bhi order me chalega.

**Example 1**
```
Input:  points = [[1,3],[-2,2]], k = 1
Output: [[-2,2]]
Kyun:   [1,3]  = 1 + 9 = 10
        [-2,2] = 4 + 4 = 8   -> 8 chhota, yahi sabse paas.
```

**Example 2**
```
Input:  points = [[3,3],[5,-1],[-2,4]], k = 2
Output: [[3,3],[-2,4]]
Kyun:   [3,3]  = 9 + 9  = 18
        [5,-1] = 25 + 1 = 26
        [-2,4] = 4 + 16 = 20
        sabse chhote do: 18 aur 20. [5,-1] (26) sabse door, bahar.
```

**Example 3**
```
Input:  points = [[0,1],[1,0]], k = 2
Output: [[0,1],[1,0]]
Kyun:   2 hi points hain aur k = 2. Dono lautao (dono ki distance 1).
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `{point, dist}` (pair first pe compare) · `sqrt(x*x + y*y)`
>
> Teen cheez ek saath push karni thi (distance, x, y): `{d, x, y}` seedha nahi chala. Pair me distance + poora point: `{d, points[i]}` (`pair<int, vector<int>>`).
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(K Closest Points, LC-973):** heap me `{point, distance}` daala tha.
>
> **Raasta:** k = 1, do point: [3,3] distance 18, [-2,4] distance 20. Pair pehle hisse se tulna karta.
>
> - Pehla hissa: 3 aur -2 me bada kaun?
> - To top pe kaun, bahar kaun gaya?
> - Sach me paas kaun tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3.
> - [3,3] top pe, wahi bahar gaya.
> - [3,3] hi paas tha (18), galat nikal gaya.
> - Tulna jis cheez pe, wo pehle: `{distance, point}`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(K Closest Points, LC-973):** distance ka `sqrt` nikaal ke int me rakha tha.
>
> **Raasta:** wahi do point.
>
> - sqrt(18) aur sqrt(20) ko int me likho. Kitne aaye?
> - Ab paas wala kaun, dikhta hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Dono 4.
> - Nahi, farak mit gaya.
> - `x*x + y*y` hi rakho, chhota-bada wahi rehta.
>
> </details>

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
MAX-heap {dist, point}: sabse door upar
points :  [1,3]  [-2,2]      k = 1

                       10 [1,3]      8 [-2,2]
                           ^             ^
        .---------.   .----|----.   .----|----.
        | 10 [1,3]|   | 10 [1,3]|   | 8 [-2,2]|
        '---------'   | 8 [-2,2]|   '---------'
                      '---------'
daala : +10 [1,3]     +8 [-2,2]     bacha = ans

ans = [[-2,2]]
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar KTH LARGEST ka bhai.
- Kth Largest me k sabse BADE rakhne the. Yahan k sabse PAAS rakhne hain: dabbe me upar kaun rahe, aur tulna kis number pe?
- copy pe [[3,3],[5,-1],[-2,4]], k=2 bana: har point ki distance likh, dabba 2 tak bhara to bahar kaun gaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **MATHS (pattern nahi, pehle se pata):** distance ka sirf order dekhna hai to sqrt ki zaroorat nahi, square ka order wahi rehta.
> 9 < 16 to sqrt bhi 3 < 4.
>
> **▸ COPY + TEMPLATE** = upar wala KTH LARGEST hi copy kar, bas teen jagah badla (sabse PAAS wale k points, order kuch bhi)
>
> ```
> k = 2                                   origin (0,0) se distance = x*x + y*y
> index :  0       1        2
> points:  [3,3]   [5,-1]   [-2,4]        jawab [[3,3], [-2,4]]
>
>
> badla 1: MIN-heap ki jagah MAX-heap     ulta kyun: PAAS wale bachane, sabse DOOR top pe, wahi bahar
>
>     priority_queue<pair<int, vector<int>>> maxHeap;               (C++ ka SYNTAX)
>
>
> badla 2: STEP 1, points pe loop (i)     {distance, point}     <- YAHAN FISLA THA (ulta, aur sqrt)
>
>     maxHeap.push({{points[i][0] * points[i][0] + points[i][1] * points[i][1]}, {points[i]}});
>                                         distance PEHLE kyun: pair pehle hisse pe tulna karta
>                                         sqrt nahi kyun: int me 18 aur 20 dono 4 ho jaate
>
>     maxHeap.size() > k     ->  maxHeap.pop();                     (wahi, k (2) hi paas rakh)
>
>         index 2   [-2,4]   distance 20   heap 26  20  18   teen ho gaye, door wala 26 bahar
>                                          heap 20  18       (left wala = top)
>
>
> badla 3: STEP 2 me sirf top nahi, heap khaali hone tak
>
>     ans.push_back(maxHeap.top().second);                          (second = point, distance nahi)
>     maxHeap.pop();
>
>         20 nikla   ans me [-2,4]
>         18 nikla   ans me [3,3]          order ulta aaya, chalega (order kuch bhi)
>
>     return ans;
> ```

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<vector<int>> kClosest(vector<vector<int>> &points, int k) {
    priority_queue<pair<int, vector<int>>> maxHeap;   // ★ MAX: sabse door top pe, size>k pe wahi nikle
    for (int i = 0; i < points.size(); i++) {
        maxHeap.push({{points[i][0] * points[i][0] + points[i][1] * points[i][1]}, {points[i]}});
                                            // {dist, point}: dist PEHLE (pair first pe compare)
                                            // dist = x²+y², √ NAHI (order same)
                                            // ★ sqrt karke int me rakha to [3,3] ka 18 aur [-2,4] ka 20 dono 4 = kaun paas, pata nahi
        if (maxHeap.size() > k)
            maxHeap.pop();                  // sabse door EVICT -> k paas bache
    }
    vector<vector<int>> ans;
    while (maxHeap.size() > 0) {
        ans.push_back(maxHeap.top().second);   // .second = {x,y} poora
        maxHeap.pop();
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar KTH LARGEST me. Neeche wala TOP K FREQUENT (LC-347) bhi usi ka bhai.

**Milte-julte (mann ho to):** LC-658 Find K Closest Elements



<br>

<p align="center">████████████████</p>

<br>

### ▸ TOP K FREQUENT ELEMENTS (LC-347, Medium)

**SAWAAL**

Ek array aur ek number k diya hai.
Wo k numbers lautao jo array me sabse zyada baar aate hain.
Order kuch bhi chalega.

**Example 1**
```
Input:  nums = [1,1,1,2,2,3], k = 2
Output: [1,2]
Kyun:   1 -> 3 baar, 2 -> 2 baar, 3 -> 1 baar.
        sabse zyada wale 2: 1 aur 2.
```

**Example 2**
```
Input:  nums = [1], k = 1
Output: [1]
Kyun:   ek hi number hai, wahi sabse zyada baar: 1.
```

**Example 3**
```
Input:  nums = [1,2,1,2,1,2,3,1,3,2], k = 2
Output: [1,2]
Kyun:   1 -> 4 baar, 2 -> 4 baar, 3 -> 2 baar.
        top 2: 1 aur 2. 3 peeche reh gaya.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `{num, freq}` (freq pehle chahiye)
>
> - 11-Jun: k ko frequency ki seema samjha (if freq >= k). k = KITNE element lautane (sabse zyada aane wale). [1,1,1,1,2,2,2,3,3,4], k = 2 -> [1,2]; test sanyog se pass hua tha.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Top K Frequent, LC-347):** heap me `{number, ginti}` daala tha.
>
> **Raasta:** `[1,1,1,2,2,3]`, k = 2. sahi [1, 2]. Teeno jode daalo: {1, 3} {2, 2} {3, 1}.
>
> - MIN-heap ke top pe kaun, bahar kaun gaya?
> - Wo sabse kam baar wala tha?
> - Kaun bache?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - {1, 3} top pe, to number 1 bahar gaya.
> - Nahi, wo sabse ZYADA baar tha (3 baar).
> - 2 aur 3, galat.
> - Ginti pehle: `{ginti, number}`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Top K Frequent, LC-347):** k ko ginti ki had samjha, `if (freq >= k)`.
>
> **Raasta:** `[1,1,1,1,2,2,2,3,3,4]`, k = 2.
>
> - Jinki ginti 2 ya zyada, wo likho. Kitne number aaye?
> - Sawaal kitne maang raha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Teen: 1, 2, 3.
> - Do: [1, 2].
> - k = KITNE number lautane, isliye heap ka size k: `if (minHeap.size() > k)`.
>
> </details>

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
MIN-heap {freq, num}: sabse kam freq upar
freq :  1 -> 3,  2 -> 2,  3 -> 1      k = 2   (map jis order me de)
{1,3} = freq 1, num 3

                                {1,3}    {2,2} {3,1}
                                  ^           ^
        .------.   .------.   .---|--.    .---|--.
        | {1,3}|   | {1,3}|   | {1,3}|    | {2,2}|
        '------'   | {2,2}|   | {2,2}|    | {3,1}|
                   '------'   | {3,1}|    '------'
                              '------'
daala : +{1,3}     +{2,2}     +{3,1}     bache = ans

ans = 2 1 (order kuch bhi chalega)
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar KTH LARGEST ka bhai.
- Kth Largest me number khud tulna ki cheez tha. Yahan tulna kis cheez pe hai, aur wo pehle kahan se laoge?
- copy pe [1,2,1,2,1,2,3,1,3,2], k=2: har number kitni baar aaya likh, dabba 2 tak rakha to bahar kaun gaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala KTH LARGEST hi copy kar, bas teen jagah badla (wo k number jo sabse ZYADA BAAR aate, order kuch bhi)
>
> ```
> k = 2
> index:  0  1  2  3  4  5
> nums :  1  1  1  2  2  3                1 teen baar, 2 do baar   ->  [1, 2]
>
>
> badla 1: sabse PEHLE map me ginti
>
>     nums pe loop     ->  mp[nums[i]]++;
>         1 -> 3 baar,  2 -> 2 baar,  3 -> 1 baar
>
>
> badla 2: STEP 1 me loop mp pe, nums pe nahi. Wahi MIN-heap, par jode wala
>
>     priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
>
>     minHeap.push({it.second, it.first});       {ginti, number}     <- YAHAN FISLA THA (ulta)
>                                                ginti PEHLE kyun: tulna ginti pe chahiye
>
>     minHeap.size() > k     ->  minHeap.pop();  sabse kam baar wala bahar
>                                                k = KITNE number     <- YAHAN FISLA THA (freq >= k)
>
>         teeno aa gaye    heap {1, 3} {2, 2} {3, 1}     size 3 > 2, kam baar wala 3 bahar
>                          heap {2, 2} {3, 1}            (left wala = top)
>
>
> badla 3: STEP 2 me sirf top nahi, heap khaali hone tak
>
>     ans me minHeap.top().second, phir pop      (second = asli number, ginti nahi)
>
>         {2, 2} nikla   ans me 2
>         {3, 1} nikla   ans me 1                [2, 1], chalega (order kuch bhi)
>
>     return ans;
> ```

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> topKFrequent(vector<int> &nums, int k) {
    unordered_map<int, int> mp;
    for (int i = 0; i < nums.size(); i++)
        mp[nums[i]]++;                      // STEP 1: freq gino
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
                                            // MIN: size>k pe sabse KAM freq bahar
    for (auto &it : mp) {
        minHeap.push({it.second, it.first});   // ★ {freq, num}: freq PEHLE -> heap freq pe sort
        if (minHeap.size() > k)
            minHeap.pop();                  // chhoti freq EVICT -> top-k bache
    }
    vector<int> ans;
    while (!minHeap.empty()) {
        int tp = minHeap.top().second;      // .second = actual number
        minHeap.pop();
        ans.push_back(tp);
    }
    return ans;
}   // O(n log k). max-heap me saare push -> k baar pop = O(n log n), slow
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar KTH LARGEST me. Iske neeche koi bhai nahi, parivaar yahin khatam.

**Milte-julte (mann ho to):** LC-692 Top K Frequent Words · LC-451 Sort Characters By Frequency



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: HEAP OF SIZE K / TOP-K  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MERGE K SORTED LISTS, har list ka pehla heap me, jo nikla USI ka next ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: shuru me har list ka PEHLA node heap me. Sabse chhota nikla, to USI list ka agla daalo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MERGE K SORTED LISTS (LC-23, Hard)

**SAWAAL**

k sorted linked list di hain.
Sabko jod ke ek sorted linked list banao aur uska head lautao.

**Example 1**
```
Input:  lists = [[1,4,5],[1,3,4],[2,6]]
Output: [1,1,2,3,4,4,5,6]
Kyun:   1->4->5,  1->3->4,  2->6: teeno ke saare 8 number ek line me, chhote se bade.
        har baar teeno ke current head me sabse chhota uthao: 1,1,2,3,4,4,5,6.
```

**Example 2**
```
Input:  lists = []
Output: []
Kyun:   koi list hi nahi di. Jodne ko kuch nahi, khaali.
```

**Example 3**
```
Input:  lists = [[]]
Output: []
Kyun:   ek list hai par wo khud khaali. Jawab bhi khaali.
```

**Example 4**
```
Input:  lists = [[2],[1,3]]
Output: [1,2,3]
Kyun:   2 aur 1->3 ko milao: 1 (doosri se), 2 (pehli se), 3 (doosri se).
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> NULL push · `priority_queue<ListNode*>` bina comparator
>
> (17-Sep grill) "linked list" sunte hi LL ke khaane me dhoondha, nahi mila to maan liya "ki hi nahi". Arpan: "LL ka section dekha, nahi mila, maan liya nahi hua, lekin wo heap me tha".
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **NULL KA JAAL:** NULL bhi heap me push kar diya.
>
> **Raasta:** test case: lists = [1->2, khaali]
> ```
> 1 push
> NULL push      comparator ne NULL ka val padha   =   CRASH
> ```
>
> - Shuru wale push me NULL kahan se aaya?
> - Beech wale push me NULL kab aayega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Khaali list se, uska head hi NULL. Isliye `if (l) minHeap.push(l);`
> - Jab kisi list ka aakhri node nikla. Isliye `if (curr->next) minHeap.push(curr->next);`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `priority_queue<ListNode*>` bina comparator likha tha.
>
> **Raasta:** heap ke andar ungli rakho.
>
> - Kya rakha hai: number ya teer (address)?
> - Do teer me "chhota" heap kis cheez se tay karega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Teer (address).
> - Address se. val dekhta hi nahi.
> - Isliye comparator me khud batao: `return a->val > b->val;`
>
> </details>

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
L1:  1 -> 4 -> 5
L2:  1 -> 3 -> 4
L3:  2 -> 6
heap me har list ka sirf AAGE wala:  {1, 1, 2} -> 1 nikla, uska agla 4 andar -> {1, 2, 4} -> 1 nikla ...
heap me kabhi 3 se zyada nahi (ek list = ek node)
```

```
MIN-heap: sabse chhota upar (har list ka sirf aage wala)

                                  (1)       (1)       (2)       (3)       (4)
                                   ^         ^         ^         ^         ^
        .---.   .---.   .---.    .-|-.     .-|-.     .-|-.     .-|-.     .-|-.
        |  1|   |  1|   |  1|    |  1|     |  1|     |  2|     |  3|     |  4|
        '---'   |  1|   |  1|    |  1|     |  2|     |  3|     |  4|     |  4|
                '---'   |  2|    |  2|     |  4|     |  4|     |  6|     |  6|
                        '---'    '---'     '---'     '---'     '---'     '---'
daala : +1      +1      +2      phir +4   phir +3   phir +6   phir +4   phir +5

         (4)     (5)     (6)
          ^       ^       ^
        .-|-.   .-|-.   .-|-.
        |  4|   |  5|   |  6|
        |  5|   |  6|   '---'
        |  6|   '---'
        '---'
daala : kuch nahi, teeno list khatam

ans = 1 1 2 3 4 4 5 6
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (heap me har list ka sirf AAGE wala node; teeno list copy pe likh; atka tabhi neeche CODE khol)
>
> ```
> L1:  1 -> 4 -> 5
> L2:  1 -> 3 -> 4
> L3:  2 -> 6                             1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6
>
>
> C++ ka SYNTAX: heap ko batao kis cheez pe tulna karni     <- YAHAN FISLA THA (bina comparator)
>                                         ListNode * ko khud tulna nahi aati, address dekhta
> struct Compare {
>     bool operator()(ListNode *a, ListNode *b) {
>         return a->val > b->val;         (b ko dekho: b chhota -> MIN-heap)
>     }
> };
>
> priority_queue<ListNode *, vector<ListNode *>, Compare> minHeap;
>
>
> STEP 1: har list ka PEHLA node heap me
>
>     l NULL nahi     ->  minHeap.push(l);
>         1(L1)  1(L2)  2(L3)             NULL kyun nahi: khaali list ka head NULL,
>                                         comparator uska val padhega = crash     <- YAHAN FISLA THA
>
>
> STEP 2: dummy = new ListNode(0),  tail = dummy            (Merge Two Sorted Lists jaisa)
>
>
> STEP 3: jab tak minHeap khaali nahi
>
>     curr nikaalo (top, pop)             sabse chhota
>
>     tail->next = curr;                  jodo
>     tail = curr;
>
>     curr->next NULL nahi     ->  minHeap.push(curr->next);
>                                         jo nikla, USI list ka agla
>                                         NULL nahi: list khatam, wahi crash     <- YAHAN FISLA THA
>
>     step   heap me                  nikla    ans ab tak         uski list ka agla -> heap
>     1      1(L1)  1(L2)  2(L3)      1(L1)    1                  4(L1)
>     2      1(L2)  2(L3)  4(L1)      1(L2)    1 1                3(L2)
>     3      2(L3)  3(L2)  4(L1)      2(L3)    1 1 2              6(L3)
>     4      3(L2)  4(L1)  6(L3)      3(L2)    1 1 2 3            4(L2)
>     5      4(L1)  4(L2)  6(L3)      4(L1)    1 1 2 3 4          5(L1)
>     6      4(L2)  5(L1)  6(L3)      4(L2)    1 1 2 3 4 4        L2 khatam, kuch nahi
>     7      5(L1)  6(L3)             5(L1)    1 1 2 3 4 4 5      L1 khatam, kuch nahi
>     8      6(L3)                    6(L3)    1 1 2 3 4 4 5 6    L3 khatam, kuch nahi
>
>
> STEP 4: return dummy->next;             dummy khud nakli node
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **heap kyun:** har kadam "teeno aage walon me sabse chhota" chahiye, `top()` turant deta.
> - **har list ka sirf ek node kyun:** list sorted hai, aage wala hi us list ka sabse chhota. Heap ka size max k.
> - Ye sawaal **HEAP ke khaane me** hai, LL ke nahi: tool = heap, list sirf data.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
struct Compare {                            // ListNode* ko khud compare karna nahi aata
    bool operator()(ListNode *a, ListNode *b) {
        return a->val > b->val;             // ★ > likha to MIN-heap (pq ka comparator ulta chalta)
    }
};

ListNode *mergeKLists(vector<ListNode *> &lists) {
    priority_queue<ListNode *, vector<ListNode *>, Compare> minHeap;
    for (auto &l : lists)
        if (l)
            minHeap.push(l);                // saare heads; NULL skip (warna ->val pe crash)
    ListNode *dummy = new ListNode(0);      // merge-2-lists jaisa: dummy + tail
    ListNode *tail = dummy;
    while (!minHeap.empty()) {
        ListNode *curr = minHeap.top();     // sabse chhota
        minHeap.pop();
        tail->next = curr;                  // jodo
        tail = curr;
        if (curr->next)
            minHeap.push(curr->next);       // ★ uska next; khatam list ka NULL mat daalo
    }
    return dummy->next;                     // ->next: dummy khud nakli node
}   // heap me max k node (1 per list) -> O(N log k)
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-21 Merge Two Sorted Lists · LC-378 Kth Smallest Element in a Sorted Matrix



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): SORT NEARLY-SORTED, k + 1 ki khidki, bahar wala chhota pakka ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: sab ek-ek daalo; heap k + 1 se bada hua to chhota nikaalo, wo apni sahi jagah pe hai. Ant me bacha sab khaali karo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ SORT NEARLY-SORTED (k-sorted) ARRAY

**SAWAAL**

Ek array diya hai jisme har number apni sahi (sorted) jagah se zyada se zyada k index door hai.
Poora sorted array lautao.

**Example 1**
```
Input:  arr = [6,5,3,2,8,10,9], k = 3
Output: [2,3,5,6,8,9,10]
Kyun:   index  :  0  1  2  3  4   5   6
        arr    :  6  5  3  2  8  10   9
        sorted :  2  3  5  6  8   9  10
        2 abhi index 3 pe, sahi jagah index 0: 3 door = k ke andar. 6 bhi 0 -> 3, 3 door.
```

**Example 2**
```
Input:  arr = [3,2,1,5,4], k = 2
Output: [1,2,3,4,5]
Kyun:   3 index 0 pe, sahi jagah index 2: 2 door. 1 index 2 pe, sahi jagah index 0: 2 door.
        koi bhi 2 se zyada door nahi.
```

**Example 3**
```
Input:  arr = [2,1,4,3,6,5], k = 1
Output: [1,2,3,4,5,6]
Kyun:   har jodi bas aapas me ulti (2,1 · 4,3 · 6,5). Har number sirf 1 door.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> buffer size `k` (`>= k` pe nikaala: dabbe me k+1 nahi, sirf k, isliye [6,5,3,2,...] pe pehle 3 nikla, 2 nahi) · size check pehle, push baad
>
> (13-Aug) poora array min-heap me daal diya ("apne aap sort ho jaayega"): jawab sahi, par O(n log n), k wali baat bekaar. Sahi: dabba sirf k+1 ka.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `if (pq.size() >= k)` pe hi nikaal diya tha.
>
> **Raasta:** `[6, 5, 3, 2, 8, 10, 9]`, k = 3. Heap me 6, 5, 3 aaye, size 3.
>
> - Abhi nikaala to kaun nikla?
> - Aage index 3 pe kaun baitha hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3.
> - 2. Wo 3 se chhota hai, par abhi heap me aaya hi nahi tha.
> - Pehla number k door tak ho sakta, isliye `if (pq.size() > k + 1)` pe nikaalo.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ poora array heap me daal diya, "apne aap sort ho jaayega" (13-Aug).
>
> **Raasta:** k = 3, index 0 pe ungli.
>
> - Index 0 ka sahi number zyada se zyada kis index tak ho sakta?
> - Utne ke liye heap kitna bada chahiye?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Index 3 tak.
> - 4 number, yaani k + 1.
> - Poora array daala = O(n log n), sort jitna hi. k + 1 rakha = O(n log k).
>
> </details>

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
index :   0  1  2  3  4  5  6
arr   :   6  5  3  2  8 10  9
sorted:   2  3  5  6  8  9 10
6 (0 -> 3) aur 2 (3 -> 0) sabse door = 3 = k, baaki 0 ya 1 door
isliye index 0 ka jawab pehle k+1 = 4 me hi: {6, 5, 3, 2} -> min 2
```

```
arr :  6  5  3  2  8 10  9      k = 3

                                         (2)     (3)     (5)     (6 8 9 10)
                                          ^       ^       ^          ^
        .---.   .---.   .---.   .---.   .-|-.   .-|-.   .-|-.      .-|-.
        |  6|   |  5|   |  3|   |  2|   |  2|   |  3|   |  5|      |  6|
        '---'   |  6|   |  5|   |  3|   |  3|   |  5|   |  6|      |  8|
                '---'   |  6|   |  5|   |  5|   |  6|   |  8|      |  9|
                        '---'   |  6|   |  6|   |  8|   |  9|      | 10|
                                '---'   |  8|   | 10|   | 10|      '---'
                                        '---'   '---'   '---'
daala : +6      +5      +3      +2      +8      +10     +9       khatam

ans = 2 3 5 6 8 9 10
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar KTH LARGEST ka bhai.
- Kth Largest me dabba k tak rakha aur ant me sirf top chahiye tha. Yahan har kadam pe kya nikalna hai, aur dabba kitna bada?
- copy pe [3,2,1,5,4], k=2 bana: index 0 ka sahi number arr ke pehle kitne khaano me mil jaata hai?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (ans ka agla number kab pakka? arr copy pe likh, phir har STEP ke neeche wala index chala; atka tabhi neeche CODE khol)
>
> ```
> k = 3
> index :  0   1   2   3   4   5   6
> arr   :  6   5   3   2   8  10   9      [2, 3, 5, 6, 8, 9, 10]
>
> pq = MIN-heap                           MIN kyun: ans me sabse chhota pehle chahiye
>     priority_queue<int, vector<int>, greater<int>> pq;            (C++ ka SYNTAX)
>
>
> STEP 1: arr pe loop (i)
>
>     pq.push(arr[i]);                    pehle daalo, phir size dekho     <- YAHAN FISLA THA (ulta)
>
>     pq.size() > k + 1     ->  top nikaalo, ans me daalo
>                                         k + 1 = 4 kyun: ans[0] ka sahi number index 0 se 3 me hi
>                                                                          <- YAHAN FISLA THA (>= k)
>
>         index   aaya    heap (left = top)      kya kiya
>         0       6       6                      ans[0] pakka? nahi, 2 abhi aaya hi nahi
>         1       5       5  6                   rakho
>         2       3       3  5  6                rakho (yahin nikaala to 3 jaata, galat)
>         3       2       2  3  5  6             2 aaya (3 door = k). 4 > 4 nahi, agle round niklega
>         4       8       2  3  5  6  8          size 5, 2 nikla      ans = 2
>         5       10      3  5  6  8  10         size 5, 3 nikla      ans = 2 3
>         6       9       5  6  8  9  10         size 5, 5 nikla      ans = 2 3 5
>
>
> STEP 2: loop ke BAAD, jab tak pq khaali nahi     ->  top nikaalo, ans me daalo
>         bache 6  8  9  10               wahi order me nikle      ans = 2 3 5 6 8 9 10
>
>
> STEP 3: return ans;
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **heap kyun:** har baar "ab tak dekhe hue me sabse chhota" chahiye, aur naya number aata rehta.
> - **size k + 1 kyun:** koi number apni jagah se k se zyada door nahi, to k + 1 dekh liye = sabse chhota pakka.
> - **poora arr kyun nahi:** wo O(n log n), sort jitna hi. k + 1 ka heap = O(n log k).

> [!IMPORTANT]
> **Pehle k+1 me MIN kyun:** har element sahi jagah se max k door. index-0 ka MIN max index k tak -> "pehle k+1 me MIN kaun?"

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> sortKSorted(vector<int> &arr, int k) {
    vector<int> ans;
    priority_queue<int, vector<int>, greater<int>> pq;   // MIN: sorted output me chhota pehle
    for (int i = 0; i < arr.size(); i++) {
        pq.push(arr[i]);                    // pehle daalo, phir size dekho
        if (pq.size() > k + 1) {            // ★ k+1 se bada: tab tak sahi MIN buffer me aa chuka
                                            //   (note: > k bhi har baar sahi aata hai; k+1 = ek bada buffer, zaroori nahi)
                                            // ★ >= k NAHI: [6,5,3,2,...], k=3 me 6 5 3 pe hi pop = pehle 3 nikla, 2 abhi aaya hi nahi
            int tp = pq.top();
            pq.pop();
            ans.push_back(tp);              // buffer bhara -> MIN nikaal
        }
    }
    while (!pq.empty()) {                   // bache = sorted tail
        int tp = pq.top();
        pq.pop();
        ans.push_back(tp);
    }
    return ans;
}   // [6,5,3,2,8,10,9], k=3 -> [2,3,5,6,8,9,10]. O(n log k). kth-largest ka cousin (sliding buffer)
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar KTH LARGEST (LC-215) me. Wahan se yahan kya badla:
> ```
> kyun wahi    wahi MIN-heap, size zyada hua to top nikaalo
> badla 1      size > k                 ki jagah  size > k + 1
> badla 2      nikla wala phenk diya    ki jagah  ans me daalo
> badla 3      ant me sirf top          ki jagah  bache hue saare
> ```



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): TWO-HEAPS (do team, dono top = beech ke border) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: do team. maxHeap me CHHOTE, minHeap me BADE; dono ke top = beech ke border.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ FIND MEDIAN FROM DATA STREAM (LC-295)

**SAWAAL**

Numbers ek-ek karke aate hain (addNum).
Kabhi bhi findMedian() bulaya jaaye to ab tak aaye saare numbers ka median lautao.
Odd ginti pe beech wala, even pe beech ke do ka average.

**Example 1**
```
Input:  addNum 5, 15, 1, 3  ->  findMedian()
Output: 4.0
Kyun:   ab tak aaye, sorted: 1, 3, 5, 15 (4 number, even).
        beech ke do: 3 aur 5 -> (3 + 5) / 2 = 4.0
```

**Example 2**
```
Input:  addNum 1, 2  ->  findMedian()
Output: 1.5
Kyun:   sorted: 1, 2 (even). Beech ke do 1 aur 2 -> (1 + 2) / 2 = 1.5
```

**Example 3**
```
Input:  addNum 1, 2, 3  ->  findMedian()
Output: 2.0
Kyun:   sorted: 1, 2, 3 (odd). Beech wala = 2.
```

**Example 4**
```
Input:  addNum 6, 10, 2, 6, 5  ->  findMedian()
Output: 6.0
Kyun:   sorted: 2, 5, 6, 6, 10 (odd). Beech wala (3rd) = 6.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> bada num -> `maxHeap` (naam pe gaya, team pe nahi) · `maxHeap.top() >= num` akela (empty check nahi) · ek hi balance-`if`
>
> (25-Aug) shuru me yahi clear nahi tha ki "2 heap le kyu rahe". Khula tab jab stream ko do hisse me baanta: chhote maxHeap me, bade minHeap me, dono top = beech ke border.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ bada number `maxHeap` me daal diya (naam pe gaya, team pe nahi).
>
> **Raasta:** 1, 2 aa chuke: maxHeap {1}, minHeap {2}. Ab 3 aaya, use maxHeap me daal diya.
>
> - maxHeap ka top kya hua?
> - Sorted 1 2 3 ka beech kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3, wahi median laut gaya.
> - 2.
> - Naam se ulta chalo: maxHeap = CHHOTI team, minHeap = BADI team. 3 minHeap me jaata.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ balance ka ek hi `if` likha tha.
>
> **Raasta:** 1, 2, 3 daalo. Balance me sirf "maxHeap 2 aage" wala if hai.
>
> ```
> 1     maxHeap {1}     minHeap {}
> 2     maxHeap {1}     minHeap {2}
> 3     maxHeap {1}     minHeap {2, 3}      minHeap bada ho gaya
> ```
>
> - Median kya lauta?
> - Sahi kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 (maxHeap ka top).
> - 2.
> - minHeap bada ho jaaye uska bhi if chahiye: min ka top max me.
>
> </details>

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
maxH = MAX-heap (chhoti team, sabse bada upar) · minH = MIN-heap (badi team, sabse chhota upar)
add 5, 15, 1, 3

        maxH  minH    maxH  minH    maxH  minH    maxH  minH    maxH  minH
                                                   (5)
                                                    ^
        .---. .---.   .---. .---.   .---. .---.   .-|-. .---.   .---. .---.
        |  5| '---'   |  5| | 15|   |  5| | 15|   |  5| | 15|   |  3| |  5|
        '---'         '---' '---'   |  1| '---'   |  3| '---'   |  1| | 15|
                                    '---'         |  1|         '---' '---'
                                                  '---'
daala : +5            +15           +1            +3, farak 2   5 minH me
med   : 5             10            5                           4

ans = findMedian = (3 + 5) / 2 = 4
```

</details>

**CHAAL (do team):**

```
CHAAL: median = beech wala; poora sorted rakhna mehnga. Numbers ko DO team me baanto:
       maxHeap = CHHOTI team   top = chhoto ka SABSE BADA    <- naam se ULTA (chhote yahan)
       minHeap = BADI team     top = bado ka SABSE CHHOTA
       dono top = beech ke 2 border -> median inhi se.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (median = ab tak aaye numbers sort karke beech wala; even ho to beech ke do ka average; atka tabhi neeche CODE khol)
>
> ```
> numbers ek-ek karke:  add 5, add 15, add 1, add 3
> har add ke baad median:    5,     10,     5,     4
>
> maxHeap = CHHOTI team     top = chhoton ka sabse bada       <- YAHAN FISLA THA (naam pe gaya)
> minHeap = BADI team       top = badon ka sabse chhota
>     priority_queue<double> maxHeap;                               (C++ ka SYNTAX)
>     priority_queue<double, vector<double>, greater<double>> minHeap;
>
>
>     add   kis team me?              maxHeap     minHeap   balance?                 median
>     15    5 >= 15 nahi, minHeap     {5}         {15}      1, 1 theek               (5 + 15) / 2 = 10
>     (1 bhi maxHeap me gaya: {5, 1} aur {15})
>     3     5 >= 3, maxHeap           {5, 3, 1}   {15}      3, 1 farak 2, 5 udhar bhejo
>                                     {3, 1}      {5, 15}   2, 2 theek               (3 + 5) / 2 = 4
>
>
> STEP 1: addNum(num), DAALO
>
>     maxHeap.empty()  ||  maxHeap.top() >= num     ->  maxHeap.push(num);
>                                      empty PEHLE kyun: khaali pe top() crash     <- YAHAN FISLA THA
>     warna                                         ->  minHeap.push(num);
>
>
> STEP 2: addNum me hi, BALANCE. Do jaanch, if / else if     <- YAHAN FISLA THA (ek hi if)
>                                      extra number hamesha maxHeap me
>
>     maxHeap.size() < minHeap.size()         ->  minHeap ka top nikaal ke maxHeap me
>         5, 15, 1, 3 me ye kabhi nahi chala. Upar fisle wale 1, 2, 3 me 3 aate hi:
>         maxHeap {1}  minHeap {2, 3}      ->  2 idhar aaya      maxHeap {2, 1}   minHeap {3}
>
>     maxHeap.size() > minHeap.size() + 1     ->  maxHeap ka top nikaal ke minHeap me
>                                      + 1 kyun: maxHeap sirf 1 aage chal sakta, 2 nahi
>
>
> STEP 3: findMedian()
>
>     size barabar     ->  return (maxHeap.top() + minHeap.top()) / 2.0;   dono top = beech ke border
>     warna            ->  return maxHeap.top();                           extra isi me, wahi beech
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **do heap kyun:** median ko sirf beech ke do number chahiye. Chhoti team ka sabse bada + badi team ka sabse chhota = wahi do.
> - **sort kyun nahi:** number aate rehte, har baar poora sort mehenga. Heap me push O(log n), top turant.

> [!IMPORTANT]
> **★ 2 balance-if KYUN (dono zaroori):** placement num ko DONO heap me daal sakti (chhota->maxH, bada->minH).
>
> FIRST  (maxH < minH)    -> bada-num minH me gaya, minH bada -> ek wapas maxH (extra maxH me rahe)
>
> SECOND (maxH > minH+1)  -> chhota-num maxH me gaya, maxH 2 bada -> ek minH
>
> dono milke: farak <=1, extra hamesha maxHeap.

<details><summary>DRY-RUN (add 5,15,1,3) (dry run ke baad khol)</summary>

```
add 5,15,1,3
   5  -> maxH{5} -> med 5
   15 -> 15>5 -> minH{15} -> med (5+15)/2 = 10
   1  -> 1<=5 -> maxH{5,1} -> med 5  (maxH bada)
   3  -> 3<=5 -> maxH{5,3,1}
         farak 2 -> 5 minH me
         maxH{3,1} minH{5,15} -> med (3+5)/2 = 4 ✓
```

</details>

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
class MedianFinder {
public:
    priority_queue<double> maxHeap;         // CHHOTI team: top = chhoto ka sabse bada (border)
    priority_queue<double, vector<double>, greater<double>> minHeap;   // BADI team: top = bado ka min

    void addNum(int num) {
        if (maxHeap.empty() || maxHeap.top() >= num)   // ★ empty() pehle: khaali pe top() crash
            maxHeap.push(num);              // 1. PLACEMENT: chhota -> chhoti team
        else
            minHeap.push(num);              //    bada -> badi team (minHeap)
        if (maxHeap.size() < minHeap.size()) {   // 2. BALANCE (dono if zaroori: num kisi bhi heap me)
            double it = minHeap.top();      // minHeap bada: extra hamesha maxHeap me -> ek wapas
            minHeap.pop();
            maxHeap.push(it);
        }
        else if (maxHeap.size() > minHeap.size() + 1) {   // ★ 2 ka farak: maxHeap sirf 1 aage chalta
            double it = maxHeap.top();
            maxHeap.pop();
            minHeap.push(it);
        }
    }

    double findMedian() {
        if (maxHeap.size() == minHeap.size())
            return (maxHeap.top() + minHeap.top()) / 2.0;   // even: dono border ka average
        return maxHeap.top();               // odd: extra maxHeap me, uska top = median
    }
};   // 5 -> 5 · 15 -> 10 · 1 -> 5 · 3 -> farak 2, 5 minHeap me -> {3,1} {5,15} -> 4
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-480 Sliding Window Median



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MAX-heap + greedy (har round sabse zyada wala lagao) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: max-heap {ginti, character}, har round DO alag nikaalo, saath likho, ek-ek ghatao.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ REORGANIZE STRING (LC-767)

**SAWAAL**

Ek string s di hai.
Uske character aise lagao ki koi bhi do paas-paas wale character same na hon.
Koi bhi ek sahi string lautao, aisa na ban sake to khaali string "". (koi bhi sahi string chalegi)

**Example 1**
```
Input:  s = "aab"
Output: "aba"
Kyun:   b dono a ke beech: a b a. Koi do paas-paas same nahi.
```

**Example 2**
```
Input:  s = "aaab"
Output: ""
Kyun:   3 a alag karne ko beech me 2 diwaar chahiye (a _ a _ a), b sirf 1.
        do a kahin na kahin chipkenge, isliye "".
```

**Example 3**
```
Input:  s = "aaabc"
Output: "abaca"
Kyun:   3 a ke beech 2 diwaar chahiye, b aur c do hain: a b a c a. Ban gaya.
```

**Example 4**
```
Input:  s = "vvvlo"
Output: "vlvov"
Kyun:   3 v ke beech 2 diwaar chahiye, l aur o do hain: v l v o v. Ban gaya.
```

**Example 5**
```
Input:  s = "aaaabc"
Output: ""
Kyun:   4 a ke beech 3 diwaar chahiye (a _ a _ a _ a), par b aur c sirf 2. Nahi banta, "".
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `while (!maxHeap.empty())` · aakhri bacha seedha jod diya (count > 1 dekha nahi)
>
> Grill me poora pattern bhool gaya: ek nikaala aur turant wapas daal diya -> `"abb"` pe `"bb"`. Sahi: DO alag nikaalo, dono lagao, phir dono ki ginti -1 karke wapas.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ grill me EK nikaala aur turant wapas daal diya.
>
> **Raasta:** `"abb"`.
>
> ```
> b nikaala, likha        ans = "b"
> {1, b} turant wapas     heap me {1, b} aur {1, a}
> ```
>
> - Top pe ab kaun?
> - ans kya bana?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Phir b.
> - "bb", chipak gaye.
> - Isliye DO alag nikaalo, dono likho, PHIR dono wapas.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **LOOP KE BAAD TEEN HAAL.** Aakhri bacha seedha jod diya, uski ginti dekhi nahi.
>
> **Raasta:** test case:
> ```
> "aaabbb"   ans = "bababa"   heap khaali
> "aaabc"    ans = "acab"     heap me {1, a}
> "aaab"     ans = "ab"       heap me {2, a}
> ```
>
> Aakhri bacha seedha joda to:
>
> - "aaabbb" me khaali heap pe `top()` dekha. Kya hua?
> - "aaabc" me a joda. Sahi?
> - "aaab" me a joda. Sahi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Crash. Isliye pehle `if (!maxHeap.empty())`.
> - Sahi, "acaba". Ginti 1 thi.
> - Galat, ek a abhi bhi bacha hai. Ginti 1 se zyada = `return "";`
>
> </details>

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
MAX-heap {count, char}: sabse zyada count upar
s = "aab"

                              {2,a} {1,b}
                                   ^
        .------.   .------.    .---|--.            .------.
        | {1,b}|   | {2,a}|    | {2,a}|            | {1,a}|
        '------'   | {1,b}|    | {1,b}|            '------'
                   '------'    '------'
daala : +{1,b}     +{2,a}     phir +{1,a}   akela {1,a}: 1 -> jodo

s = "aaab"

                              {3,a} {1,b}
                                   ^
        .------.   .------.    .---|--.             .------.
        | {1,b}|   | {3,a}|    | {3,a}|             | {2,a}|
        '------'   | {1,b}|    | {1,b}|             '------'
                   '------'    '------'
daala : +{1,b}     +{3,a}     phir +{2,a}   akela {2,a}: 2 > 1 -> ""

ans: "aab" -> "aba" · "aaab" -> ""
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar TOP K FREQUENT se milta-julta (pehle ginti, phir max-heap).
- "aab" me pehle ginti kar: a kitne, b kitne? Heap ke top pe kaun?
- Har round sirf top wala nikaal ke lagaya to kya bigda?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (dono string copy pe likh, phir har STEP ke neeche wali chala; atka tabhi neeche CODE khol)
>
> ```
> s = "aab"      ->  "aba"
> s = "aaab"     ->  ""                   teen a ko alag karne ko 2 diwaar chahiye, b sirf 1
>
>
> STEP 1: mp me ginti, phir heap
>
>     s pe loop       ->  mp[it]++;
>         "aab"     a 2, b 1
>         "aaab"    a 3, b 1
>
>     maxHeap = MAX-heap {ginti, character}
>                                         MAX kyun: sabse zyada wala pehle lagao
>                                         ginti PEHLE kyun: tulna ginti pe chahiye
>     priority_queue<pair<int, char>> maxHeap;                      (C++ ka SYNTAX)
>
>     mp pe loop      ->  maxHeap.push({it.second, it.first});
>         "aab"     {2, a} {1, b}
>         "aaab"    {3, a} {1, b}
>
>
> STEP 2: jab tak maxHeap.size() > 1      > 1 kyun: har round DO alag chahiye
>                                         !empty() se ek bacha to doosra top() crash
>                                                                   <- YAHAN FISLA THA (!empty())
>
>     it1 nikaalo, it2 nikaalo            (top, pop, do baar)
>                                         DONO ek saath kyun: ek nikaal ke turant wapas = "bb"
>                                                                   <- YAHAN FISLA THA
>     ans += it1.second;
>     ans += it2.second;
>         "aab"     a, b nikle    ans = "ab"
>         "aaab"    a, b nikle    ans = "ab"
>
>     it1.first -= 1;
>     it2.first -= 1;
>
>     jiski ginti >= 1 bachi     ->  wapas push
>         "aab"     a 1, b 0      heap {1, a}
>         "aaab"    a 2, b 0      heap {2, a}
>
>
> STEP 3: maxHeap khaali nahi             ek akela bacha
>
>     maxHeap.top().first > 1    ->  return "";                     <- YAHAN FISLA THA (dekha nahi)
>         "aaab"    {2, a}        do a paas-paas aayenge, ""
>
>     warna                      ->  ans += maxHeap.top().second;
>         "aab"     {1, a}        ans = "aba"
>
>
> STEP 4: return ans;
>
>
> do round wala bhi: "aaabc"
>     round 1        a aur c nikle     ans = "ac"
>     round 2        a aur b nikle     ans = "acab"
>     akela bacha    a (ginti 1)       ans = "acaba"
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **heap kyun:** har round ginti badalti, phir bhi "abhi sabse zyada kaun" turant chahiye.
> - **sabse zyada wala pehle kyun:** use sabse zyada diwaar chahiye. Ant ke liye chhoda to same paas-paas aa jaate.
> - **do ek saath kyun:** do top = do ALAG character, isliye is round me same paas nahi aate.

> [!IMPORTANT]
> **PEHCHAN:** "rearrange so adjacent not same" / "sabse-zyada wala spread karo"
> -> MAX-HEAP {count,char}. (top-k-frequent ka cousin: wahan k nikaale,
> yahan har round 2 nikaalo taaki adjacent-safe.)
>
> **FEASIBILITY** (dry-run se khud nikli): possible tabhi: (maxCount-1) gap <= (n-maxCount) baaki.
>
> aab: gap 2 - 1 = 1, baaki 3 - 2 = 1 -> 1 <= 1 OK
>
> aaab: gap 3 - 1 = 2, baaki 4 - 3 = 1 -> 2 > 1 -> ""
>
> (alag check na bhi rakho: aakhri bacha count>1 khud pakad leta)

<details><summary>VISUAL ("aaabbb") (dry run ke baad khol)</summary>

```
heap (3,b)(3,a)
   R1: pop b,a -> "ba"   -> (2,b)(2,a)
   R2: pop b,a -> "baba" -> (1,b)(1,a)
   R3: pop b,a -> "bababa" -> empty      => "bababa"
  ( "aaab": (3,a)(1,b) -> R1 "ab",(2,a) -> size1, count2>1 -> "" )
```

</details>

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
string reorganizeString(string s) {
    string ans = "";
    unordered_map<char, int> mp;
    for (auto &it : s)
        mp[it]++;
    priority_queue<pair<int, char>> maxHeap;   // {count, char}: count PEHLE, us pe sort
    for (auto &it : mp)
        maxHeap.push({it.second, it.first});
    while (maxHeap.size() > 1) {            // ★ >1: har round 2 ALAG char (1 nikaal wapas = "aa")
                                            // ★ ek nikaal ke turant wapas NAHI: "abb" me b laga, (1,b) wapas, top pe phir b = "bb"
                                            // ★ !empty() NAHI: 1 hi bacha to it2 ke liye khaali heap ka top() = crash
        auto it1 = maxHeap.top();
        maxHeap.pop();
        auto it2 = maxHeap.top();
        maxHeap.pop();
        ans += it1.second;
        ans += it2.second;
        it1.first -= 1;                     // -- pehle, phir check
        it2.first -= 1;
        if (it1.first >= 1)                 // 0 bacha to wapas mat daalo
            maxHeap.push(it1);
        if (it2.first >= 1)
            maxHeap.push(it2);
    }
    if (!maxHeap.empty()) {
        if (maxHeap.top().first > 1)        // ★ akela bacha count>1: do same paas aayenge, impossible
            return "";
        else
            ans += maxHeap.top().second;
    }
    return ans;                             // heap khaali: saare char lag gaye
}   // "aaabbb" -> ba, baba, bababa · "aaab" -> ab, (2,a) akela count 2 -> ""
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-1054 Distant Barcodes · LC-621 Task Scheduler



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MIN-heap + vis[] (lazy delete) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: min-heap me {time, index}. Sabse chhota uthao, wo aur uske DONO padosi hata do (vis).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ THROTTLING — MIN UTHAO, PADOSI HATAO (Amazon OA)

**SAWAAL**

responseTimes[] diya hai.
Har kadam pe bache hue numbers me se sabse chhota uthao (barabar ho to chhota index), use jawab me jodo.
Use aur uske dono padosi (i-1, i+1, jo bache hon) hata do.
Ant me kul jod lautao.

**Example 1**
```
Input:  responseTimes = [4,2,9,1,7,3]
Output: 6
Kyun:   index :  0  1  2  3  4  5
        val   :  4  2  9  1  7  3
        1 (index 3) uthaya, padosi 9, 7 hate · 2 (index 1) uthaya, padosi 4 hata · 3 (index 5) uthaya.
        1 + 2 + 3 = 6.
```

**Example 2**
```
Input:  responseTimes = [2,1,3,4,5,2]
Output: 7
Kyun:   index :  0  1  2  3  4  5
        val   :  2  1  3  4  5  2
        1 (index 1) uthaya, 2 (index 0) aur 3 hate · 2 (index 5) uthaya, 5 hata · 4 (index 3) bacha, uthaya.
        1 + 2 + 4 = 7.
```

**Example 3**
```
Input:  responseTimes = [1,2,3]
Output: 4
Kyun:   1 uthaya, padosi 2 hata · 3 bacha, uthaya. 1 + 3 = 4.
```

**Example 4**
```
Input:  responseTimes = [5,5,5]
Output: 10
Kyun:   teeno barabar, to chhota index pehle: index 0 ka 5 uthaya, index 1 hata.
        index 2 ka 5 bacha, uthaya. 5 + 5 = 10.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> pop pe `vis` check nahi (lazy delete) · padosi bina bounds mark
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ pop ke baad `vis[index]` dekha hi nahi, seedha jod diya.
>
> **Raasta:** `[1, 2, 3]`, sahi 4. 1 uthaya to 2 hat gaya, par heap me wo abhi bhi pada hai.
>
> - Agla top kaun nikla?
> - Use jod diya to ant me kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2, jo hat chuka hai.
> - 1 + 2 + 3 = 6, galat. Sahi 1 + 3 = 4.
> - Isliye `if (vis[index] == false)` tabhi jodo.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ padosi bina bounds ke mark kiye.
>
> **Raasta:** `[1, 2, 3]`.
>
> - 1 index 0 pe hai. index - 1 kitna?
> - 3 index 2 pe hai. index + 1 kitna?
> - Array me ye khaane hain?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - -1.
> - 3.
> - Nahi, dono bahar. Pehle `if (index - 1 >= 0)` aur `if (index + 1 < n)`.
>
> </details>

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
index:   0   1   2   3   4   5
val  :   4   2   9   1   7   3
1 (idx 3) uthao -> idx 2, 4 hate :   4   2   _  [1]  _   3
2 (idx 1) uthao -> idx 0 hata    :   _  [2]  _  [1]  _   3
3 (idx 5) uthao (idx 4 pehle hata):  _  [2]  _  [1]  _  [3]   -> 1 + 2 + 3 = 6
padosi = ORIGINAL index wale (i-1, i+1), bache hue me naye padosi nahi bante
```

```
MIN-heap {val, idx}: sabse chhota upar
val :  4  2  9  1  7  3   (idx 0 se 5)

        .------.   .------.   .------.   .------.   .------.   .------.
        | {4,0}|   | {2,1}|   | {2,1}|   | {1,3}|   | {1,3}|   | {1,3}|
        '------'   | {4,0}|   | {4,0}|   | {2,1}|   | {2,1}|   | {2,1}|
                   '------'   | {9,2}|   | {4,0}|   | {4,0}|   | {3,5}|
                              '------'   | {9,2}|   | {7,4}|   | {4,0}|
                                         '------'   | {9,2}|   | {7,4}|
                                                    '------'   | {9,2}|
                                                               '------'
daala : +{4,0}     +{2,1}     +{9,2}     +{1,3}     +{7,4}     +{3,5}

          {1,3}      {2,1}      {3,5}      {4,0}      {7,4}      {9,2}
            ^          ^          ^          ^          ^          ^
        .---|--.   .---|--.   .---|--.   .---|--.   .---|--.   .---|--.
        | {1,3}|   | {2,1}|   | {3,5}|   | {4,0}|   | {7,4}|   | {9,2}|
        | {2,1}|   | {3,5}|   | {4,0}|   | {7,4}|   | {9,2}|   '------'
        | {3,5}|   | {4,0}|   | {7,4}|   | {9,2}|   '------'
        | {4,0}|   | {7,4}|   | {9,2}|   '------'
        | {7,4}|   | {9,2}|   '------'
        | {9,2}|   '------'
        '------'
nikla : lo         lo         lo         hata hua   hata hua   hata hua

hata hua = vis true tha, pop karke chhoda
ans = 1 + 2 + 3 = 6
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (bache hue me sabse CHHOTA uthao, barabar ho to chhota index; jodo; use aur dono padosi (i-1, i+1, ORIGINAL index wale) hata do; atka tabhi neeche CODE khol)
>
> ```
> index:  0  1  2  3  4  5
> val  :  4  2  9  1  7  3                1 + 2 + 3   ->  6
>
> vis = n saare false                     hata hua. Heap ke beech se nikaal nahi sakte, yahan likho
> long long ans = 0                       long long kyun: bade numbers ka jod
>
> pq = MIN-heap {time, index}             time PEHLE kyun: tulna usi pe
>                                         index kyun: padosi index se milte
>                                         time barabar ho to chhota index apne aap pehle
>     priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
>
>
> STEP 1: i = 0 se n - 1 loop     ->  pq.push({responseTimes[i], i});
>
>         heap      {1, 3} {2, 1} {3, 5} {4, 0} {7, 4} {9, 2}       (left wala = top)
>
>
> STEP 2: jab tak pq khaali nahi
>
>     index nikaalo (top().second, phir pop)
>
>     vis[index] == false     ->  ans += responseTimes[index];
>                                 vis[index] = true;
>                                 index - 1 >= 0   ->  vis[index - 1] = true;       (left padosi)
>                                 index + 1 < n    ->  vis[index + 1] = true;       (right padosi)
>                                 jaanch kyun: padosi array ke bahar ho sakta     <- YAHAN FISLA THA
>
>     vis[index] true         ->  kuch nahi, pehle se hata hua     <- YAHAN FISLA THA (dekha nahi)
>
>         nikla     faisla
>         {1, 3}    lo, ans = 1           index 2 (9), index 4 (7) hate
>         {2, 1}    lo, ans = 3           index 0 (4) hata, index 2 pehle hi hata
>         {3, 5}    lo, ans = 6           index 4 pehle hi hata, index 6 array me hi nahi
>         {4, 0}    chhodo                hat chuka (2 ka padosi)
>         {7, 4}    chhodo                hat chuka (1 ka padosi)
>         {9, 2}    chhodo                hat chuka (1 ka padosi)
>
>
> STEP 3: return ans;
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **heap kyun:** har kadam "bache hue me sabse chhota" chahiye, aur bache hue har kadam badalte.
> - **vis kyun:** hata hua number heap me pada rehta. Upar aaye tab vis dekh ke chhod do (lazy delete).

> [!IMPORTANT]
> **BURST BALLOONS NAHI:** wahan kaunsa phodna TU chunta + padosi badalte -> DP.
> yahan niyam tay (hamesha min) + ORIGINAL padosi -> koi choice nahi -> heap se simulate

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
long long totalResponseTime(vector<int> &responseTimes) {
    int n = responseTimes.size();
    vector<bool> vis(n, false);
    long long ans = 0;                      // 1e9 x lakh -> long long
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;   // MIN
    for (int i = 0; i < n; i++)
        pq.push({responseTimes[i], i});     // pair: tie pe chhota idx apne aap pehle
    while (!pq.empty()) {
        int index = pq.top().second;        // .second = index (first sirf sort ke liye)
        pq.pop();
        if (vis[index] == false) {          // ★ hat chuka -> chhodo (LAZY delete, Dijkstra stale-skip)
            ans += responseTimes[index];
            vis[index] = true;              // khud bhi hatao, dobara na uthe
            if (index - 1 >= 0)             // >=0: pehle ka left padosi nahi
                vis[index - 1] = true;
            if (index + 1 < n)              // < n: aakhri index n-1
                vis[index + 1] = true;
        }
    }
    return ans;
}   // O(n log n). heap se beech ka element nikaal nahi sakte -> vis[] se pop pe skip
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-2593 Find Score of an Array After Marking All Elements


