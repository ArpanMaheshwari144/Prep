## PATTERN 14 — HEAP (priority_queue: min/max top pe)


> [!IMPORTANT]
> **BROAD IDEA:** baar-baar MIN ya MAX + data BADALTA -> HEAP (sort mahenga). top O(1), push/pop O(log n).
>
> **KAB:** top-K · k-th largest/smallest · merge-k-lists · Dijkstra · median-stream.
>
> **MIRROR-RULE:** "k sabse BADE" -> MIN-heap size k ; "k sabse CHHOTE" -> MAX-heap size k. O(n log k).

### C++ syntax

```
   C++ syntax:  priority_queue<int> = MAX-heap  ·  priority_queue<int, vector<int>, greater<int>> = MIN-heap.
   ops: pq.push(x) · pq.top() · pq.pop() · pq.size() · pq.empty().
```

**REAL:** emergency-room (severity top pe).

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

### DO SHART WALA COMPARATOR (time bada pehle, time barabar ho to naam ABC)

```
   carol 60 · bob 30 · alice 60 · dan 90
   ->  dan(90)  alice(60)  carol(60)  bob(30)
              (alice, carol dono 60 -> naam se: alice pehle)
```

> [!IMPORTANT]
> **C++ me string seedha `<` se milti hai:** `"alice" < "bob"` = true -> ABC kram. Koi method nahi.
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

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Sort wala comparator heap me: carol 60, bob 30, alice 60 likho. comparator "time bada pehle, time barabar to naam ABC" se sort karo, list likho. ab wahi comparator priority_queue me daalo: heap upar wo uthata jo sort list me AAKHIR me hota. sort list ka aakhri kaun hai? pehle kaun nikla, aur pehle kise nikalna tha? dono shart ka kya karna padega? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **Galti:** C++ priority_queue me sort wala comparator  ->  **Sahi:** dono shart ulti (`<` aur `>` palat)
> **Kyun:** sort shuru se padhta hai, priority_queue aakhir se uthata hai. Java me ye jhanjhat nahi, dono jagah ek hi.
>
> </details>


### 3 EDGE

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Top k ke liye kaunsa dabba: nums = [5,1,9,3], k = 2 likho. pehle sab ko max dabbe me daal ke 2 nikaalo: dabbe me ek saath kitne baithe? ab sirf k jagah ka dabba banao, bhara to ek bahar: kaun bahar jaana chahiye taaki 2 sabse bade bachein, to upar kaun? dono tareeke me dabba kitna bada hua? dekh.
> - Comparator ki disha: `return a < b;` aur `return a > b;` likho. a = 3, b = 7 rakh ke dono chalao. jab true aaye to b upar jaata (b ki priority zyada). dono me upar 7 aaya ya 3? b kis taraf pada tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **★ EDGE (top K):** MIN-heap of size k (sab max-heap me daal ke k pop = O(n log n), haar gaye).
>
> **★ EDGE (comparator):** B KO DEKHO -> a < b = b bada = MAX-heap · a > b = b chhota = MIN-heap (neeche poora).
>
> </details>

**★ YAHAN NAHI MILENGI** ("k-th / median" sun ke heap lagta hai, par nahi):
- median of 2 sorted arrays  ->  PATTERN 7 (BINARY SEARCH)
  - stream nahi hai — do SORTED array hain -> ek CUT dhoondo, O(log)
- kth smallest in BST        ->  PATTERN 12 (TREES)
  - BST ka INORDER khud sorted deta hai -> k-1 wala element, heap ki zaroorat nahi


---

#### ── FAMILY: heap of size k / top-K (size > k pe top EVICT, k bache) ──

> [!IMPORTANT]
> **KAB:** top K / k-th sabse bada ya chhota · baar-baar min / max aur data badal raha · merge K list · median stream



████████████████████████████████

### ▸ LAST STONE WEIGHT (LC-1046, Easy)

**SAWAAL** stones[] me pattharon ka wazan diya hai. Har baari do sabse bhaari patthar takraate hain: barabar hon to dono khatam, warna bhaari wala farak jitna bachta hai. Aakhir me jo patthar bache uska wazan lautao, koi na bache to 0.

- **e.g.** `[3,7,2] -> 2`
- **kyun:** 7,3 -> 4 bacha · 4,2 -> 2 bacha · ek hi bacha = 2
- **aur e.g.** `[2,7,4,1,8,1] -> 1` · `[1] -> 1` · `[2,2] -> 0`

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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> stones :  3   7   2
> dabba  :  .---.
>           |   |  <- upar kaun? (sabse bhaari ya halka?)
>           |   |
>           '---'
> ```
>
> 1. sheet wala input lo: stones = [3,7,2]. copy pe likho, sheet ka dry run dhak do.
> 2. ek khaali dabba banao, ek-ek patthar daalo, har baar sabse bhaari upar. har daalne ke baad dabba bana ke likho.
> 3. upar se do patthar uthao (x pehla, y doosra), unka farak nikaal ke likho.
> 4. farak 0 hai ya nahi dekho: 0 nahi to dabbe me wapas. 0 ho to kya karoge?
> 5. ek takkar ke liye kitne patthar chahiye? dabbe me utne hain tab tak dohrao.
> 6. ant me dabba dekho: kuch bacha ya khaali? khaali hota to top() kya padhta, pehle kya poochhoge? [2,2] pe bhi chalao. sheet ke dry run se milao.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: seedha `pq.top()`
>   **Copy pe:** stones = [2,2] chala: 2 aur 2 takraaye, farak 0, dono gaye. ab dabbe me kya hai? top() kya padhega? return se pehle kya poochhna padega?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - seedha `pq.top()`  ->  **Sahi:** `pq.empty() ? 0 : pq.top()` (empty PEHLE)  **Kyun:** sab khatam ho gaye to `top()` crash.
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



████████████████████████████████

### ▸ KTH LARGEST ELEMENT (LC-215, Medium)

**SAWAAL** Ek array aur ek number k diya hai. Array ka k-va sabse bada number lautao.

- **e.g.** `[3,2,1,5,6,4], k=2 -> 5`
- **kyun:** bade se gino 6, 5 -> 2nd = 5
- **aur e.g.** `[3,2,3,1,2,4,5,5,6], k=4 -> 4` · `[1], k=1 -> 1`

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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> nums :  3  2  1  5  6  4      k = 2
> dabba:  .---.
>         |   |  <- upar kaun?
>         |   |
>         '---'
> ```
>
> 1. sheet wala input: nums = [3,2,1,5,6,4], k = 2. pehle sawaal: dabba sirf k rakhega, bhara to kaun bahar jaana chahiye taaki bade bachein?
> 2. us hisaab se dabba ka upar wala tay karo: sabse chhota ya sabse bada? C++ me wo dabba kaise likhoge?
> 3. 3 aur 2 daalo, har baar size likho.
> 4. 1 aaya: pehle daalo phir nikaalo, ya pehle nikaalo phir daalo? dono tarah chala ke dekho, kaunsa 1 ko bahar karta?
> 5. nikaalne ki shart likho: size k ho tab, ya k se zyada ho tab? 6 tak chalao, har kadam ka dabba likho.
> 6. ant me jawab dabbe me kahan baitha? nums bade se chhote likh ke 2nd se milao, sheet ke dry run se dabbe milao.

**CODE**
```cpp
int findKthLargest(vector<int> &nums, int k) {   // top-K ka core
    priority_queue<int, vector<int>, greater<int>> pq;   // ★ MIN: size>k pe sabse CHHOTA evict
    for (auto &it : nums) {
        pq.push(it);
        if (pq.size() > k)
            pq.pop();                       // sabse chhota nikaalo -> sirf k SABSE BADE bache
                                            //   e.g. [3,2,1,5,6,4], k=2  (sahi jawab 5):
                                            //     3 -> {3} · 2 -> {2,3}
                                            //     1 -> {1,2,3} size 3 > 2 -> pop 1 -> {2,3}
                                            //     5 -> pop 2 -> {3,5} · 6 -> pop 3 -> {5,6}
                                            //     4 -> {4,5,6} -> pop 4 -> {5,6} -> top 5
                                            //     max-heap liya: pop sabse BADA nikaalta -> {1,2} bachte -> top 2 (GALAT)
    }
    return pq.top();                        // k bade me se sabse chhota = k-th largest
}   // O(n log k) (sort O(n log n) se behtar)
```

**Milte-julte (mann ho to):** LC-703 Kth Largest Element in a Stream · LC-414 Third Maximum Number



████████████████████████████████

### ▸ K CLOSEST POINTS TO ORIGIN (LC-973, Medium)

**SAWAAL** points[] me [x, y] points diye hain aur ek number k. Origin (0, 0) ke sabse paas wale k points lautao. Doori = x\*x + y\*y, aur jawab kisi bhi kram me chalega.

- **e.g.** `[[1,3],[-2,2]], k=1 -> [[-2,2]]`
- **kyun:** [1,3] = 1+9 = 10, [-2,2] = 4+4 = 8 -> 8 chhota
- **aur e.g.** `[[3,3],[5,-1],[-2,4]], k=2 -> [[3,3],[-2,4]]` · `[[0,1],[1,0]], k=2 -> [[0,1],[1,0]]`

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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar KTH LARGEST ka bhai.
- Kth Largest me k sabse BADE rakhne the. Yahan k sabse PAAS rakhne hain: dabbe me upar kaun rahe, aur tulna kis number pe?
- copy pe [[3,3],[5,-1],[-2,4]], k=2 bana: har point ki doori likh, dabba 2 tak bhara to bahar kaun gaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> point :  [1,3]    [-2,2]      k = 1
> doori :    ?        ?
> dabba :  .----------.
>          |          |  <- upar kaun?
>          '----------'
> ```
>
> 1. sheet wala input: points = [[1,3],[-2,2]], k = 1. har point ke aage x*x + y*y nikaal ke likho (sqrt chahiye?).
> 2. dabba k tak rakhega. bhara to bahar kise jaana chahiye, paas ko ya door ko? to upar kaun rahe? KTH LARGEST se ulta ya seedha?
> 3. pehla point pair bana ke daalo. pair me pehle kya likha, doori ya point? compare kis pe hota?
> 4. doosra daalo, size dekh ke zaroorat ho to upar wala nikaalo. kaun nikla?
> 5. bache pair se jawab ke liye kaunsa hissa nikaaloge? sheet ke dry run se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `{point, dist}`
>   **Copy pe:** points = [[0,3],[2,0]]: {[0,3],9} aur {[2,0],4} likho, pair ki PEHLI cheez se compare karo. upar kaun aaya, bahar kaun gaya, bacha paas wala ya door wala? pehli jagah kya hona chahiye tha?
> - Pehle likha tha: `sqrt(x*x + y*y)`
>   **Copy pe:** 9 aur 4 ka kram likho, phir unka sqrt 3 aur 2 ka kram. kram badla? sirf compare karna hai to sqrt ka kya kaam?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `{point, dist}`  ->  **Sahi:** `{dist, point}` (dist PEHLE)  **Kyun:** pair `first` pe compare hota.
> - `sqrt(x*x + y*y)`  ->  **Sahi:** `x*x + y*y`  **Kyun:** sirf compare karna hai, kram wahi rehta; sqrt faltu (aur double).
>
> </details>

**CODE**
```cpp
vector<vector<int>> kClosest(vector<vector<int>> &points, int k) {
    priority_queue<pair<int, vector<int>>> maxHeap;   // ★ MAX: sabse door top pe, size>k pe wahi nikle
    for (int i = 0; i < points.size(); i++) {
        maxHeap.push({{points[i][0] * points[i][0] + points[i][1] * points[i][1]}, {points[i]}});
                                            // {dist, point}: dist PEHLE (pair first pe compare)
                                            // dist = x²+y², √ NAHI (order same)
        if (maxHeap.size() > k)
            maxHeap.pop();                  // sabse door EVICT -> k paas bache
                                            //   e.g. [[1,3],[-2,2]], k=1  (sahi jawab [[-2,2]]):
                                            //     [1,3]: dist 1 + 9 = 10 · [-2,2]: dist 4 + 4 = 8 -> heap {10, 8}
                                            //     size 2 > k 1 -> pop top 10 (max = sabse door) -> {8} bacha -> [-2,2]
                                            //     min-heap liya: pop 8 (paas wala) nikalta -> [1,3] bacha (GALAT)
    }
    vector<vector<int>> ans;
    while (maxHeap.size() > 0) {
        ans.push_back(maxHeap.top().second);   // .second = {x,y} poora
        maxHeap.pop();
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-658 Find K Closest Elements



████████████████████████████████

### ▸ TOP K FREQUENT ELEMENTS (LC-347, Medium)

**SAWAAL** Ek array aur ek number k diya hai. Wo k numbers lautao jo array me sabse zyada baar aate hain. Kram kuch bhi chalega.

- **e.g.** `[1,1,1,2,2,3], k=2 -> [1,2]`
- **kyun:** 1 -> 3 baar, 2 -> 2 baar, 3 -> 1 baar -> top 2 = 1, 2
- **aur e.g.** `[1], k=1 -> [1]` · `[1,2,1,2,1,2,3,1,3,2], k=2 -> [1,2]`

```
MIN-heap {freq, num}: sabse kam freq upar
freq :  1 -> 3,  2 -> 2,  3 -> 1      k = 2   (map jis kram me de)
{1,3} = freq 1, num 3

                                {1,3}    {2,2} {3,1}
                                  ^           ^
        .------.   .------.   .---|--.    .---|--.
        | {1,3}|   | {1,3}|   | {1,3}|    | {2,2}|
        '------'   | {2,2}|   | {2,2}|    | {3,1}|
                   '------'   | {3,1}|    '------'
                              '------'
daala : +{1,3}     +{2,2}     +{3,1}     bache = ans

ans = 2 1 (kram kuch bhi chalega)
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar KTH LARGEST ka bhai.
- Kth Largest me number khud tulna ki cheez tha. Yahan tulna kis cheez pe hai, aur wo pehle kahan se laoge?
- copy pe [1,2,1,2,1,2,3,1,3,2], k=2: har number kitni baar aaya likh, dabba 2 tak rakha to bahar kaun gaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> nums :  1  1  1  2  2  3      k = 2
> map  :  1 -> ?   2 -> ?   3 -> ?
> dabba:  .--------.
>         |        |  <- upar kaun?
>         |        |
>         '--------'
> ```
>
> 1. sheet wala input: nums = [1,1,1,2,2,3], k = 2. "kitni baar" pe faisla hoga: pehle kya bana ke likhoge?
> 2. dabba k tak rakhega. bhara to bahar kise jaana, zyada baar wala ya kam baar wala? to upar kaun rahe?
> 3. map ka har jodaa pair bana ke daalo. pair me pehle kya rakhoge, kyun? compare pair ki kis cheez pe hota?
> 4. har pair pe: daalna aur nikaalna kis kram me? nikaalo kab, size k pe ya k se zyada pe? har kadam ka dabba likho.
> 5. bache pair me se number kaunse hisse me hai, nikaal ke jawab likho. sheet ke dry run se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `{num, freq}`
>   **Copy pe:** nums = [5,5,7], k = 1: {5,2} aur {7,1} min-heap me daalo, pehli cheez se compare. upar kaun aaya, bahar kaun gaya? bacha hua 7 sabse zyada aane wala hai?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `{num, freq}`  ->  **Sahi:** `{freq, num}`  **Kyun:** freq pehle nahi to heap number pe sort hoga, freq pe nahi.
>
> </details>

**CODE**
```cpp
vector<int> topKFrequent(vector<int> &nums, int k) {
    unordered_map<int, int> mp;
    for (int i = 0; i < nums.size(); i++)
        mp[nums[i]]++;                      // STEP 1: freq gino
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
                                            // MIN: size>k pe sabse KAM freq bahar
    for (auto &it : mp) {
        minHeap.push({it.second, it.first});   // ★ {freq, num}: freq PEHLE -> heap freq pe sort
                                               //   e.g. [1,1,1,2,2,3], k=2  (sahi jawab [2,1]):
                                               //     mp: 1 -> 3, 2 -> 2, 3 -> 1 -> push {freq, num}: {3,1}, {2,2}, {1,3}
                                               //     size 3 > 2 -> pop top {1,3} (sabse kam freq) -> bache {2,2}, {3,1} -> [2,1]
                                               //     {num, freq} daala: heap num pe sort -> num 1 (freq 3!) hi bahar -> [2,3] (GALAT)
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

**Milte-julte (mann ho to):** LC-692 Top K Frequent Words · LC-451 Sort Characters By Frequency



████████████████████████████████

#### ── FAMILY: MIN-heap of current candidates (har baar sabse chhota nikaalo, uska agla daalo) ──

### ▸ MERGE K SORTED LISTS (LC-23, Hard)

**SAWAAL** k sorted linked list di hain. Sabko jod ke ek sorted linked list banao aur uska head lautao.

- **e.g.** `[[1,4,5],[1,3,4],[2,6]] -> [1,1,2,3,4,4,5,6]`
- **kyun:** har baar teeno ke current head me sabse chhota uthao: 1,1,2,3,4,4,5,6
- **aur e.g.** `[] -> []` · `[[]] -> []` · `[[2],[1,3]] -> [1,2,3]`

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
daala :

ans = 1 1 2 3 4 4 5 6
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> L1 :  1 -> 4 -> 5
> L2 :  1 -> 3 -> 4
> L3 :  2 -> 6
> dabba:  .---.             nayi list:  ? -> ...
>         |   |  <- upar
>         |   |
>         '---'
> ```
>
> 1. sheet wala input: L1 = 1->4->5, L2 = 1->3->4, L3 = 2->6 likho.
> 2. ek dabba banao, har list ka sirf pehla node daalo. koi list khaali hoti to uska pehla kya, daalte?
> 3. dabbe me node ke pointer hain: upar chhota val chahiye, comparator me a aur b ka kya likhoge (b ko dekho)?
> 4. nayi list banani hai: shuru me uska head kya hai? pehla node kiske aage jodoge, aur aakhri node yaad kaise rakhoge?
> 5. dabbe se upar wala nikaalo, nayi list ke aakhir me jodo. aakhri node ab kaun?
> 6. jo nikla uska next dekho: daalna hai? NULL ho to? har kadam ka dabba likho.
> 7. dabba khaali hone tak dohrao. jawab me kaunsa node lautaoge? sheet ke dabbon se milao.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: NULL push
>   **Copy pe:** lists = [1->3], [], [2]: beech wali khaali list ka head kya hai? wo dabbe me gaya aur top pe aaya to top()->val kya padhega? 3 ke baad uska next kya hai, use daalna chahiye?
> - Pehle likha tha: `priority_queue<ListNode*>` bina comparator
>   **Copy pe:** dabbe me 1 aur 2 wale node ke POINTER (address) hain. comparator na diya to compare kis pe hoga: address pe ya val pe? val me chhota upar chahiye to "b ko dekho" se a aur b me kaun sa `>` / `<`?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - NULL push  ->  **Sahi:** heads pe `if (l)`, aur `curr->next` tabhi push jab non-null  **Kyun:** warna `top()->val` pe SEGFAULT.
> - `priority_queue<ListNode*>` bina comparator  ->  **Sahi:** `struct Compare` khud likho (`a->val > b->val`)  **Kyun:** ListNode* ko `val` se compare karna khud nahi aata.
>
> </details>

**CODE**
```cpp
struct Compare {                            // ListNode* ko khud compare karna nahi aata
    bool operator()(ListNode *a, ListNode *b) {
        return a->val > b->val;             // ★ > likha to MIN-heap (pq ka comparator ulta chalta)
                                            //   e.g. nodes 5, 2, 9 push  (sahi jawab top = 2):
                                            //     Compare(5, 2) = 5 > 2 = true -> matlab 5 NEECHE (kam priority)
                                            //     Compare(2, 9) = false -> 2 upar hi -> har jodi me chhota upar -> top 2
                                            //     "<" likha: Compare(5, 2) false -> bada upar -> top 9 = max-heap (GALAT)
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

**Milte-julte (mann ho to):** LC-21 Merge Two Sorted Lists · LC-378 Kth Smallest Element in a Sorted Matrix



████████████████████████████████

### ▸ SORT NEARLY-SORTED (k-sorted) ARRAY

**SAWAAL** Ek array diya hai jisme har number apni sahi (sorted) jagah se zyada se zyada k khaane door hai. Poora sorted array lautao.

- **e.g.** `[6,5,3,2,8,10,9], k=3 -> [2,3,5,6,8,9,10]`
- **kyun:** 2 abhi index 3 pe, sahi jagah index 0 -> 3 door = k ke andar
- **aur e.g.** `[3,2,1,5,4], k=2 -> [1,2,3,4,5]` · `[2,1,4,3,6,5], k=1 -> [1,2,3,4,5,6]`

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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar KTH LARGEST ka bhai.
- Kth Largest me dabba k tak rakha aur ant me sirf top chahiye tha. Yahan har kadam pe kya nikalna hai, aur dabba kitna bada?
- copy pe [3,2,1,5,4], k=2 bana: index 0 ka sahi number arr ke pehle kitne khaano me mil jaata hai?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> index :  0  1  2  3  4  5  6
> arr   :  6  5  3  2  8 10  9      k = 3
> sorted:  ?  ?  ?  ?  ?  ?  ?
> door  :  ?  ?  ?  ?  ?  ?  ?
> dabba :  .---.        ans:
>          |   |  <- upar
>          '---'
> ```
>
> 1. sheet wala input: arr = [6,5,3,2,8,10,9], k = 3. upar index, neeche sorted kataar likho.
> 2. har number apni sahi jagah se kitne khaane door hai, gin ke likho. sabse zyada kitna?
> 3. index 0 ka sahi number arr me kis index pe baitha? to index 0 ka jawab arr ke pehle kitne khaano me pakka mil jaata?
> 4. min dabba banao. har naye number pe: pehle daalna ya pehle nikaalna? 2 aate waqt dono tarah chala ke dekho, kaun nikla?
> 5. nikaalne ki shart: dabba kitna bhare tab sabse chhota nikaalna safe? code ki shart khud likho.
> 6. arr khatam, dabbe me bache unka kya karoge?
> 7. har kadam ka dabba sheet ke dry run se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: buffer size `k`
>   **Copy pe:** arr = [3,2,1], k = 2: sorted likho, 1 ko index 2 se index 0 tak aana hai. dabbe me sirf 2 rakh ke nikaala to pehla kaun nikla? tab tak 1 dabbe me aaya tha? kitna bharna tha?
> - Pehle likha tha: size check pehle, push baad
>   **Copy pe:** arr = [2,1,3], k = 1: index 1 wala 1 hi index 0 ka jawab hai. jis pal 1 aaya, pehle nikaala phir 1 daala to kaun nikla? pehle 1 daala phir nikaala to kaun? index 0 pe kaun chahiye?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - buffer size `k`  ->  **Sahi:** `pq.size() > k + 1`  **Kyun:** `k + 1` tak sahi MIN buffer me aa chuka hota.
> - size check pehle, push baad  ->  **Sahi:** pehle push, phir size check  **Kyun:** naya element bhi MIN ki daud me shaamil ho, tab nikaalo.
>
> </details>

> [!IMPORTANT]
> har element sahi jagah se max k door. index-0 ka MIN max index k tak -> "pehle k+1 me MIN kaun?"

**CODE**
```cpp
vector<int> sortKSorted(vector<int> &arr, int k) {
    vector<int> ans;
    priority_queue<int, vector<int>, greater<int>> pq;   // MIN: sorted output me chhota pehle
    for (int i = 0; i < arr.size(); i++) {
        pq.push(arr[i]);                    // pehle daalo, phir size dekho
        if (pq.size() > k + 1) {            // ★ k+1 se bada: tab tak sahi MIN buffer me aa chuka
                                            //   (note: > k bhi har baar sahi aata hai; k+1 = ek bada buffer, zaroori nahi)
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



████████████████████████████████

#### ── FAMILY: TWO-HEAPS (do team, dono top = beech ke border) ──

### ▸ FIND MEDIAN FROM DATA STREAM (LC-295)

**SAWAAL** Numbers ek-ek karke aate hain (addNum). Kabhi bhi findMedian() bulaya jaaye to ab tak aaye saare numbers ka median lautao. Odd ginti pe beech wala, even pe beech ke do ka average.

- **e.g.** `add 5, 15, 1, 3 -> findMedian = 4.0`
- **kyun:** sorted 1,3,5,15 -> beech ke do 3,5 -> (3+5)/2 = 4
- **aur e.g.** `add 1, 2 -> 1.5` · `add 1, 2, 3 -> 2.0` · `add 6, 10, 2, 6, 5 -> 6.0`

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

### CHAAL (do team)

```
CHAAL: median = beech wala; poora sorted rakhna mehnga. Numbers ko DO team me baanto:
       maxHeap = CHHOTI team   top = chhoto ka SABSE BADA    <- naam se ULTA (chhote yahan)
       minHeap = BADI team     top = bado ka SABSE CHHOTA
       dono top = beech ke 2 border -> median inhi se.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> add :  5, 15, 1, 3
>         chhoti team      badi team
>           .---.            .---.
>           |   | <- top     |   | <- top
>           |   |            |   |
>           '---'            '---'
> ginti:      ?                ?          median: ?
> ```
>
> 1. sheet wala input: add 5, 15, 1, 3. do dabbe banao: chhote numbers ki team aur bade numbers ki team. median ke liye har team ka kaunsa number upar chahiye? to kaun max-heap, kaun min-heap?
> 2. 5 aaya: chhoti team khaali hai, top() padh sakte? pehla number kahan daaloge?
> 3. 15 aaya: chhoti team ke top se compare karo. chhota ya barabar to kis team, bada to kis team? daal ke dono ki ginti likho.
> 4. ginti dekho: badi team zyada ho gayi to? chhoti team 2 se aage ho gayi to? kaunsa top kahan gaya likho.
> 5. 1 aur 3 ke liye yahi dohrao: pehle team, phir ginti. kis add pe kaunsa balance chala?
> 6. har add ke baad median likho: ginti barabar to kin do se? warna kis se? sheet ke dry run (5, 10, 5, 4) se milao.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: bada num -> `maxHeap`
>   **Copy pe:** maxHeap{5} ke baad 15 aaya. 15 chhoti team ka hai ya badi? badi team kis dabbe me rakhi thi? naam pe mat ja, team dekh.
> - Pehle likha tha: `maxHeap.top() >= num` akela
>   **Copy pe:** sabse pehla number 5 aaya, maxHeap khaali hai. top() kya dega? condition me sabse pehle kya poochhna padega?
> - Pehle likha tha: ek hi balance-`if`
>   **Copy pe:** add 5, 1: dono chhote, dono maxHeap me -> maxHeap{5,1}, minHeap{}. sirf `maxHeap.size() < minHeap.size()` wala if hai to wo chala? farak kitna reh gaya? doosra if kya poochhe?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - bada num -> `maxHeap`  ->  **Sahi:** bada num -> BADI team -> `minHeap`  **Kyun:** heap ka NAAM top batata, number kaun rakhta wo NAHI. Naam bhool, team soch.
> - `maxHeap.top() >= num` akela  ->  **Sahi:** `maxHeap.empty() || maxHeap.top() >= num` (empty PEHLE)  **Kyun:** khaali pe `top()` crash.
> - ek hi balance-`if`  ->  **Sahi:** dono balance-`if`, doosra `maxHeap.size() > minHeap.size() + 1`  **Kyun:** num kisi bhi heap me ja sakta, dono taraf farak ban sakta.
>
> </details>

> [!IMPORTANT]
> **★ 2 balance-if KYUN (dono zaroori):** placement num ko DONO heap me daal sakti (chhota->maxH, bada->minH).
>
> FIRST  (maxH < minH)    -> bada-num minH me gaya, minH bada -> ek wapas maxH (extra maxH me rahe)
>
> SECOND (maxH > minH+1)  -> chhota-num maxH me gaya, maxH 2 bada -> ek minH
>
> dono milke: farak <=1, extra hamesha maxHeap.

### DRY-RUN (add 5,15,1,3)

```
add 5,15,1,3
   5  -> maxH{5} -> med 5
   15 -> 15>5 -> minH{15} -> med (5+15)/2 = 10
   1  -> 1<=5 -> maxH{5,1} -> med 5  (maxH bada)
   3  -> 3<=5 -> maxH{5,3,1}
         farak 2 -> 5 minH me
         maxH{3,1} minH{5,15} -> med (3+5)/2 = 4 ✓
```

**CODE**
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

**Milte-julte (mann ho to):** LC-480 Sliding Window Median



████████████████████████████████

#### ── FAMILY: MAX-heap + greedy (har round sabse zyada wala lagao) ──

### ▸ REORGANIZE STRING (LC-767)

**SAWAAL** Ek string s di hai. Uske akshar aise lagao ki koi bhi do paas-paas wale akshar same na hon. Koi bhi ek sahi string lautao, aisa na ban sake to khaali string "".

- **e.g.** `"aab" -> "aba" · "aaab" -> ""`
- **kyun:** aab: b dono a ke beech · aaab: 3 a alag karne 2 diwaar chahiye, b sirf 1
- **aur e.g.** `"aaabc" -> "abaca"` · `"vvvlo" -> "vlvov"` · `"aaaabc" -> ""` (koi bhi sahi string chalegi)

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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke TOP K FREQUENT ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> s = "aaabbb"        map:  a -> ?   b -> ?
> dabba {count, char}:
>         .--------.
>         |        |  <- upar
>         |        |
>         '--------'
> ans: ""
> ```
>
> 1. sheet wala input: s = "aaabbb". map banao, har akshar kitni baar.
> 2. max dabba banao {count, char}, sabse zyada count upar.
> 3. upar se DO nikaalo, dono akshar ans me likho, dono ka count ghatao. count 0 hua to wapas daaloge?
> 4. dabbe me kitne bache dekho: ek round ke liye kitne chahiye? har round likho.
> 5. ek hi bacha to us ka count dekho: kitna ho to jodo, kitna ho to jawab ""? "aaab" pe chala ke dekho.
> 6. sheet ke VISUAL se round milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `while (!maxHeap.empty())`
>   **Copy pe:** s = "aab": "ab" ke baad dabbe me sirf {1,a}. loop chalta raha to do pop karega, doosra kahan se aayega? "aa" dikha to loop kab rukna tha?
> - Pehle likha tha: aakhri bacha seedha jod diya
>   **Copy pe:** s = "aaab": "ab" ke baad akela {2,a}. dono a jod diye to string kya bani? do a paas aaye? count kitna ho tabhi jodna safe?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `while (!maxHeap.empty())`  ->  **Sahi:** `while (maxHeap.size() > 1)`  **Kyun:** ek hi bacha ho to wahi nikaal ke wapas daala, `"aa"` ban jaata.
> - aakhri bacha seedha jod diya  ->  **Sahi:** `maxHeap.top().first > 1` to `""`  **Kyun:** count > 1 = do same paas aayenge.
>
> </details>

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

### VISUAL ("aaabbb")

```
heap (3,b)(3,a)
   R1: pop b,a -> "ba"   -> (2,b)(2,a)
   R2: pop b,a -> "baba" -> (1,b)(1,a)
   R3: pop b,a -> "bababa" -> empty      => "bababa"
  ( "aaab": (3,a)(1,b) -> R1 "ab",(2,a) -> size1, count2>1 -> "" )
```

**CODE**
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

**Milte-julte (mann ho to):** LC-1054 Distant Barcodes · LC-621 Task Scheduler



████████████████████████████████

#### ── FAMILY: MIN-heap + vis[] (lazy delete) ──

### ▸ THROTTLING — MIN UTHAO, PADOSI HATAO (Amazon OA)

**SAWAAL** responseTimes[] diya hai. Har kadam pe bache hue numbers me se sabse chhota uthao (barabar ho to chhota index), use jawab me jodo, aur use aur uske dono padosi (i-1, i+1, jo bache hon) hata do. Ant me kul jod lautao.

- **e.g.** `[4,2,9,1,7,3] -> 6`
- **kyun:** 1 uthaya (9,7 hate) · 2 uthaya (4 hata) · 3 uthaya -> 1+2+3 = 6
- **aur e.g.** `[2,1,3,4,5,2] -> 7` · `[1,2,3] -> 4` · `[5,5,5] -> 10`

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
daala : lo         lo         lo         hata hua   hata hua   hata hua

hata hua = vis true tha, pop karke chhoda
ans = 1 + 2 + 3 = 6
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> index:  0  1  2  3  4  5
> val  :  4  2  9  1  7  3
> vis  :  F  F  F  F  F  F
> dabba { ?, ? }:  .--------.
>                  |        |  <- upar
>                  '--------'
> jod  :  0
> ```
>
> 1. sheet wala input: responseTimes = [4,2,9,1,7,3]. index 0..5 ke neeche val likho, neeche vis kataar sab F.
> 2. min dabba me har number daalo: sirf val daaloge to padosi kaise pata chalega? pair me kya-kya, kis kram me? barabar val pe kaun pehle aayega?
> 3. upar wala nikaalo, uska vis dekho: T hai to? F hai to val jod me.
> 4. liya: kaun-kaun ke vis T karoge? khud ko T na kiya to wo dobara uth sakta? padosi kaun, kinaare pe array me hai, kaise check?
> 5. dabba khaali hone tak dohrao, har pop pe "lo" ya "hata hua" likho.
> 6. jod likho, sheet ke dry run (lo / hata hua) se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: pop pe `vis` check nahi
>   **Copy pe:** responseTimes = [1,3,2]: 1 uthaya, idx 1 (3) kaat diya. par heap me {3,1} abhi bhi pada. wo pop hua aur check nahi kiya to jod me kya juda? judna tha?
> - Pehle likha tha: padosi bina bounds mark
>   **Copy pe:** [1,3,2] me 1 idx 0 pe hai. uska left padosi kaunsa index, array me hai? 2 idx 2 pe, uska right kaunsa index? vis me wahan likha to kya hoga?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - pop pe `vis` check nahi  ->  **Sahi:** `if (vis[index] == false)` tabhi lo (LAZY delete)  **Kyun:** hata hua index heap me pada rehta, heap se beech ka nikaal nahi sakte.
> - padosi bina bounds mark  ->  **Sahi:** `index - 1 >= 0` / `index + 1 < n` check  **Kyun:** kinare pe bahar ka index.
>
> </details>

> [!IMPORTANT]
> **BURST BALLOONS NAHI:** wahan kaunsa phodna TU chunta + padosi badalte -> DP.
> yahan niyam tay (hamesha min) + ORIGINAL padosi -> koi choice nahi -> heap se simulate

**CODE**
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
                                            //   e.g. responseTimes [3,1,2,4]  (sahi jawab 5):
                                            //     pq order: 1 (idx1), 2 (idx2), 3 (idx0), 4 (idx3)
                                            //     pop idx1: vis false -> ans 1, vis idx0, idx1, idx2 = true
                                            //     pop idx2, idx0: vis true -> skip  ·  pop idx3: ans 1 + 4 = 5
                                            //     check na ho: sab liya -> 1 + 2 + 3 + 4 = 10 (GALAT)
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

**Milte-julte (mann ho to):** LC-2593 Find Score of an Array After Marking All Elements


