## PATTERN 15 — INTERVALS (sort-by-start + overlap)


> [!IMPORTANT]
> **BROAD IDEA:** interval = [start,end]. dikha -> PEHLA reflex = SORT. phir left-to-right handle.
>
> REAL: calendar/meeting-scheduling, booking, resource-alloc.

### DECISION — sawaal ka verb tool chunta

```
 ★ DECISION — input same [start,end], SAWAAL (verb) decide karta kaunsa tool:
     "MERGE overlapping / combine"           -> sort by START + merge
     "MAX non-overlapping pick / min remove" -> GREEDY (PATTERN 18, LC-435)
     "kitne ek-SAATH / MIN rooms chahiye"    -> LINE-SWEEP (start +1, end -1, running-count ka MAX)
```

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Takraav pe kaunsa rakho: A[1,10] B[2,3] C[4,5] number line pe banao, start se sort karo. pehle takraav pe hamesha pehla wala (A) rakh ke chalo: B, C ka kya hua, kitne bache? ab takraav pe jiska END chhota use rakh ke chalo: kitne bache? kis tarah zyada fit hue, aur kyun? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> greedy ki asli baat = jaldi KHATAM hone wala rakho (wo aage zyada jagah chhodta -> zyada fit). START pe sort kiya to overlap pe END compare karna ZAROORI.
>
> A[1,10] B[2,3] C[4,5] -> START-sort karke bina END compare ke pehla rakha = 1 (galat) · END compare / END-sort = 2 (sahi).
>
> </details>

**★ YAHAN NAHI MILEGI:** non-overlapping intervals -> PATTERN 18 (GREEDY)
  intervals hain, par sawaal "kam se kam kitne HATAO" = greedy choice

---

#### ── FAMILY: sort-by-start + overlap check (bas overlap pe ACTION aur boundary < / <= badalta) ──

> [!IMPORTANT]
> **KAB:** [start, end] diye · merge · meeting · kitne room · insert



████████████████████████████████

### ▸ MERGE INTERVALS (LC-56)

**SAWAAL** intervals[] me [start, end] diye hain. Jo intervals aapas me overlap karte hain (ya bas chhoote hain), unhe jod ke ek kar do. Jude hue intervals ki list lautao.

- **e.g.** `[[1,3],[2,6],[8,10],[15,18]] -> [[1,6],[8,10],[15,18]]`
- **kyun:** 2 \<= 3 -> [1,3] aur [2,6] overlap -> [1,6]; baaki alag
- **aur e.g.** `[[1,4],[4,5]] -> [[1,5]]` · `[[1,4],[0,4]] -> [[0,4]]` · `[[1,4],[2,3]] -> [[1,4]]`

```
          1 2 3     6   8   10        15    18
[1,3]     |---|
[2,6]       |-------|
[8,10]                  |---|
[15,18]                               |-----|

ans = [1,3]
[2,6]   :  2 <= 3  (ans ka end)  ->  jod do, end = max(3,6) = 6  ->  ans = [1,6]
[8,10]  :  8 <= 6 ?   nahi       ->  naya                        ->  ans = [1,6] [8,10]
[15,18] :  15 <= 10 ? nahi       ->  naya                        ->  ans = [1,6] [8,10] [15,18]
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>           1 2 3     6   8   10        15    18
> [1,3]     |---|
> [2,6]       |-------|
> [8,10]                  |---|
> [15,18]                               |-----|
> ```
>
> 1. sheet wala input: [[1,3],[2,6],[8,10],[15,18]]. number line pe daande banao, sheet dhak do.
> 2. pehle kya karoge taaki paas wale daande paas aayein? kar ke dobara likho.
> 3. pehla daanda ans me rakho.
> 4. agla daanda lo: uska start ans ke aakhri daande ke kis number se compare? kab jodoge?
> 5. joda to naya end kya: [[1,10],[2,3]] pe socho.
> 6. sab pe chalao, har kadam ka ans likho. sheet ke dry run se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `ans.back()[1] = intervals[i][1]` (bina `max`)
>   **Copy pe:** [[1,10],[2,3]] banao. [2,3] poora [1,10] ke andar hai. end seedha 3 kar diya to jude hue daande ka end kya bana? 10 kahan gaya?
> - Pehle likha tha: `>`
>   **Copy pe:** [[1,3],[3,5]]: 3 pe sirf chhoote. sawaal kehta chhoone wale bhi jodo. `3 > 3` kya bolta? jude?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `ans.back()[1] = intervals[i][1]` (bina `max`)  ->  **Sahi:** `max(ans.back()[1], intervals[i][1])`  **Kyun:** `[1,10],[2,3]` me end 3 ho jaata, jabki 10 rehna chahiye.
> - `>`  ->  **Sahi:** `ans.back()[1] >= intervals[i][0]`  **Kyun:** `[1,3],[3,5]` sirf chhoote hain, phir bhi merge hone chahiye.
>
> </details>

**CODE**
```cpp
vector<vector<int>> merge(vector<vector<int>> &intervals) {
    sort(begin(intervals), end(intervals)); // ★ default FIRST element (start) se. HAMESHA pehla step
                                            //   e.g. [[8,10],[1,3],[2,6]]  (sahi jawab [[1,6],[8,10]]):
                                            //     sort ke baad: [1,3], [2,6], [8,10]
                                            //     ans [[1,3]] · [2,6]: 3 >= 2 -> end = max(3, 6) = 6 -> [[1,6]]
                                            //     [8,10]: 6 >= 8? nahi -> naya -> [[1,6],[8,10]]
                                            //     sort na ho: ans [[8,10]] · [1,3]: 10 >= 1 -> "merge" · [2,6] bhi -> [[8,10]] (GALAT)
    vector<vector<int>> ans;
    ans.push_back(intervals[0]);            // pehla baseline
    for (int i = 1; i < intervals.size(); i++) {   // 1 se: [0] pehle hi ans me
        if (ans.back()[1] >= intervals[i][0])   // ★ OVERLAP: curr.start <= last.END
                                            //   (<= : [1,3],[3,5] chhoote bhi merge)
            ans.back()[1] = max(ans.back()[1], intervals[i][1]);   // ★ max zaroori: [1,10],[2,3] -> 10
        else
            ans.push_back(intervals[i]);    // no overlap -> naya
    }
    return ans;                             // ans.back() = last; [0]=start [1]=END
}   // [[1,3],[2,6],[8,10],[15,18]] -> [[1,6],[8,10],[15,18]]
```

**Milte-julte (mann ho to):** LC-986 Interval List Intersections · LC-1288 Remove Covered Intervals



████████████████████████████████

### ▸ MEETING ROOMS (LC-252, Easy)

**SAWAAL** meetings[] me [start, end] diye hain. Kya ek insaan saari meetings attend kar sakta hai, matlab koi do meeting takraati nahi? true ya false lautao.

- **e.g.** `[[0,30],[5,10],[15,20]] -> false`
- **kyun:** 5-10 shuru hui jab 0-30 abhi chal rahi (5 \< 30) -> overlap
- **aur e.g.** `[[7,10],[2,4]] -> true` · `[[1,3],[2,4],[5,6]] -> false`

```
          0    5   10   15   20        30
[0,30]    |-----------------------------|
[5,10]         |----|
[15,20]                  |----|

ans = [0,30]
[5,10]  :  5 < 30  (ans ka end)  ->  takraayi  ->  return false
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MERGE ka bhai.
- Merge me takraav mila to jod diya tha. Yahan takraav mila to kya lautana hai, aur baaki dekhna zaroori?
- copy pe [[2,4],[4,7]] bana: Merge me ye dono jude the. Yahan 4 pe chhoone ko takraav ginoge ya nahi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>           0    5   10   15   20        30
> [0,30]    |-----------------------------|
> [5,10]         |----|
> [15,20]                  |----|
> ```
>
> 1. list khaali ho to? sabse pehle kya dekhoge?
> 2. sheet wala input: [[0,30],[5,10],[15,20]] line pe banao, start se sort.
> 3. pehla ans me rakho. agla lo: uska start pichhle ke kis number se compare?
> 4. takraav mila to aage dekhna zaroori? nahi mila to agla.
> 5. [[1,5],[5,8]] banao: 5 pe ek khatam usi pal doosri shuru, takraav hai? MERGE me chhoona kya tha, yahan kya? compare ka nishaan socho.
> 6. sheet ke dry run se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `<=`
>   **Copy pe:** [[1,5],[5,8]]: line pe banao, 5 pe pehli khatam usi pal doosri shuru. insaan dono attend kar sakta? `5 <= 5` kya bolta? jawab sahi aaya?
> - Pehle likha tha: `intervals.empty()` check nahi
>   **Copy pe:** meetings = []: code sabse pehle intervals[0] uthata hai. khaali me intervals[0] kya hai? koi meeting nahi to sab attend ho sakti ya nahi?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `<=`  ->  **Sahi:** `intervals[i][0] < ans.back()[1]`  **Kyun:** ek meeting khatam hote hi usi pal doosri shuru ho to takraav nahi, dono attend ho jaati.
> - `intervals.empty()` check nahi  ->  **Sahi:** sabse pehle `if (intervals.empty()) return true;`  **Kyun:** khaali input pe `intervals[0]` padhte hi crash.
>
> </details>

**CODE**
```cpp
bool canAttendMeetings(vector<vector<int>> &intervals) {
    if (intervals.empty())
        return true;                        // EDGE: warna intervals[0] pe crash
    sort(intervals.begin(), intervals.end());   // start se sort
    vector<vector<int>> ans;
    ans.push_back(intervals[0]);            // pehla baseline
    for (int i = 1; i < intervals.size(); i++) {
        if (intervals[i][0] < ans.back()[1])   // ★ < (<= NAHI): ek khatam usi pal doosri shuru = chalta
            return false;                   // 2 meeting takraye -> saare attend nahi
        else
            ans.push_back(intervals[i]);    // agla overlap isi ke end se check
    }
    return true;                            // koi overlap nahi
}   // boundary farak: Merge touching = MERGE (<=) · Meeting touching = OK (<)
```

**Milte-julte (mann ho to):** LC-729 My Calendar I



████████████████████████████████

### ▸ INSERT INTERVAL (LC-57)

**SAWAAL** intervals[] pehle se sorted hain aur aapas me overlap nahi karte. Ek newInterval daalna hai (overlap ho to jod do). Nayi sorted list lautao.

- **e.g.** `[[1,3],[6,9]], new=[2,5] -> [[1,5],[6,9]]`
- **kyun:** [2,5] aur [1,3] overlap -> [1,5]; [6,9] 5 ke baad -> alag
- **aur e.g.** `[[1,2],[3,5],[6,7],[8,10],[12,16]], new=[4,8] -> [[1,2],[3,10],[12,16]]` · `[], new=[5,7] -> [[5,7]]` · `[[1,5]], new=[6,8] -> [[1,5],[6,8]]`

```
          1   2   3   4   5   6   7   8   9
[1,3]     |-------|
new           |-----------|
[6,9]                         |-----------|

new = [2,5]
[1,3]  :  end 3 < 2 ? nahi · start 1 > 5 ? nahi  ->  overlap  ->  new = [min(2,1), max(5,3)] = [1,5]
[6,9]  :  start 6 > 5 (new ka end)               ->  BREAK
ans = [1,5] [6,9]
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MERGE ka bhai.
- Merge me pehle sort kiya tha. Yahan list pehle se sorted hai, to sort chahiye? naya daanda kahan baithega?
- copy pe [[1,2],[3,5],[8,10]], new = [4,9] bana: kaunse purane new se pehle khatam, kaunse takraaye, kaunse baad me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>           1   2   3   4   5   6   7   8   9
> [1,3]     |-------|
> new           |-----------|
> [6,9]                         |-----------|
> ```
>
> 1. sheet wala input: [[1,3],[6,9]], new = [2,5]. line pe teeno daande. list sorted hai, sort chahiye?
> 2. count = 0 likho. har purane daande pe teen sawaal: new shuru hone se pehle hi khatam? to kya, count ka kya?
> 3. new khatam hone ke baad shuru? to aage wale bhi door, kya karoge?
> 4. warna takraaya: new ka start aur end ab kya bane? count ka kya?
> 5. loop ruka to count kahan hai? new ans me, phir baaki kahan se?
> 6. ans likho, sheet ke dry run se milao. [[1,2]] + [2,5] pe chhoona bhi aazmao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `<=` / `>=`
>   **Copy pe:** [[1,2]] + new [2,5]: 2 pe chhoote, inhe judna hai. "pehle khatam" check `2 <= 2` kya bola? [1,2] alag push hua to jawab kya bana?
> - Pehle likha tha: overlap pe end me `max` nahi
>   **Copy pe:** [[1,7]] + new [2,5]: takraaya. start min se [1, ..]. end 5 hi chhoda to new = [1,5]. 5 se 7 tak ka hissa kahan gaya?
> - Pehle likha tha: doosra loop `count` se nahi
>   **Copy pe:** [[1,3],[6,9]], new = [2,5]: [1,3] pe count 1, [6,9] pe break. new daala, ab doosra loop 0 se chalaya to [1,3] phir aaya? [6,9] tak count pahuncha tha? kahan se shuru karna tha?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `<=` / `>=`  ->  **Sahi:** dono strictly, `intervals[i][1] < newInterval[0]` aur `intervals[i][0] > newInterval[1]`  **Kyun:** chhoota hua (touching) bhi merge hona chahiye: `[[1,2]] + [2,5] -> [[1,5]]`, `<=` / `>=` se `[[1,2],[2,5]]` banta.
> - overlap pe end me `max` nahi  ->  **Sahi:** `newInterval[1] = max(newInterval[1], intervals[i][1])`  **Kyun:** start `min` se aur end `max` se, tabhi poora jude hua hissa new me aata.
> - doosra loop `count` se nahi  ->  **Sahi:** `for (int i = count; i < intervals.size(); i++)`  **Kyun:** break wala interval `count++` tak nahi pahunchta, isliye `count` = pehla bacha hua interval.
>
> </details>

> [!IMPORTANT]
> **SORTED YA NAHI:** sorted mila to sort mat karo, seedha ek baar chal ke merge (n). Unsorted mila to pehle sort karna hi padega, phir MERGE INTERVALS (n log n). Dono me koi dikkat nahi. Interviewer aksar unsorted hi dega.

**CODE**
```cpp
vector<vector<int>> insert(vector<vector<int>> &intervals, vector<int> &newInterval) {
    vector<vector<int>> ans;
    int count = 0;                          // kitne process hue, doosra loop wahin se
    // ★ dono strictly (< aur >): chhoota hua (touching) bhi merge. [[1,2]] + [2,5] -> [[1,5]]; <= / >= se [[1,2],[2,5]]
    for (int i = 0; i < intervals.size(); i++) {
        if (intervals[i][1] < newInterval[0])   // ★ 1. new se PEHLE khatam -> push
            ans.push_back(intervals[i]);        //    (sirf < : chhoota hua merge hoga)
        else if (intervals[i][0] > newInterval[1])
            break;                          // ★ 3. new ke AAGE -> BREAK (sorted, aage sab door)
                                            //   e.g. [0] ki jagah [1] kyun nahi? intervals [[1,5]], new [2,3] (sahi [[1,5]]): [1,5] ka END 5 > 3 = break,
                                            //        par [1,5] SHURU 1 pe, new ke andar ghusa hua = overlap tha. "Aage" = SHURU (intervals[i][0]) new ke end ke baad (Arpan 10-Dec)
        else {                              // 2. OVERLAP -> new ko GROW
            newInterval[0] = min(newInterval[0], intervals[i][0]);
            newInterval[1] = max(newInterval[1], intervals[i][1]);   // ★ end bhi max
        }
        count++;                            // break wala yahan nahi aata -> count se doosra loop
    }
    ans.push_back(newInterval);             // 4. bada hua new daalo
    for (int i = count; i < intervals.size(); i++)
        ans.push_back(intervals[i]);        //    phir count se aage baaki
    return ans;
}
```

**Milte-julte (mann ho to):** LC-352 Data Stream as Disjoint Intervals



████████████████████████████████

#### ── FAMILY: SWEEP LINE (events + running count: kitna overlap, sirf "hai?" nahi) ──

### ▸ MEETING ROOMS II (LC-253)

**SAWAAL** start[] aur end[] me meetings ke shuru aur khatam hone ka time diya hai. Kam se kam kitne room chahiye, wo lautao. Ek meeting ka end aur doosri ka start same time ho, to wahi room chal jaata hai.

- **e.g.** `start=[2,9,6], end=[4,12,10] -> 2`
- **kyun:** t=9 pe [9,12] aur [6,10] dono chal rahi -> 2 room
- **aur e.g.** `start=[0,5,15], end=[30,10,20] -> 2` · `start=[7,2], end=[10,4] -> 1` · `start=[1,2,3], end=[5,6,7] -> 3`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke MEETING ROOMS ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>   time:  0  1  2  3  4  5  6  7  8  9  10 11 12
>   [2,4]        |-----|
>   [6,10]                   |-----------|
>   [9,12]                            |--------|
> ```
>
> 1. sheet wala input: start = [2,9,6], end = [4,12,10]. daande line pe banao.
> 2. har time pe kya likhoge: meeting shuru to?, khatam to? same time pe dono aaye to us time pe kya bacha?
> 3. in time ko kis kram me padhna hai? kaunsa map khud wo kram deta?
> 4. overlap 0 se, time ke kram me jodte jao, har kadam ki value likho.
> 5. sabse badi value gol karo. khadi line wahan rakh ke daande gino. sheet ki table se milao.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: rooms ko object bana ke ginna
>   **Copy pe:** sawaal kya maangta: kaunsa room kis meeting ko, ya bas ek saath kitni? khadi line wali ginti me room ka naam kahin laga?
> - Pehle likha tha: `unordered_map`
>   **Copy pe:** +/- wale time 2, 9, 6, 4, 12, 10 ko ulte-seedhe kram me jodo (12, 2, 9 ...). running ginti kya aayi? sahi peak ke liye time kis kram me chahiye, kaunsa map khud wo kram deta?
> - Pehle likha tha: end ka `-1` `end + 1` pe
>   **Copy pe:** start = [1,3], end = [3,5]: t=3 pe ek khatam ek shuru, room ek hi chahiye. -1 ko 4 pe likha to t=3 pe ginti kitni? -1 kis time pe likhna tha?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - rooms ko object bana ke ginna  ->  **Sahi:** sirf `+1` / `-1` ki GINTI  **Kyun:** chahiye bas peak (ek saath kitni meeting), kaunsa room kaunsi meeting nahi.
> - `unordered_map`  ->  **Sahi:** ordered `map`  **Kyun:** time ke kram me chalna hai, `map` ki keys khud sorted rehti hain.
> - end ka `-1` `end + 1` pe  ->  **Sahi:** `mp[end[i]]--` (usi key pe)  **Kyun:** same time pe ek khatam aur ek shuru ho to `+1 -1` kat jaate, wahi room REUSE hota.
>
> </details>

> [!IMPORTANT]
> **FARAK merge se:** merge/meeting-I = "kya overlap?" (join/bool). MR-II = "KITNA overlap?" (peak count) -> sweep.

### SWEEP VISUAL

```
(vertical line jhaadu t=9 pe = 2 bars overlap = PEAK):
         0    5    10
                  ┃            <- jhaadu (sweep line) t=9 pe
  [2,4]    ██     ┃            t=2 shuru(+1) · t=4 khatam(-1)  (line se pehle nikal gayi)
  [6,10]       ███┃            t=6 shuru(+1) · t=10 khatam(-1) (line ANDAR se guzri)
  [9,12]          ┃██          t=9 shuru(+1) · t=12 khatam(-1) (line pe hi shuru)
                  ┃
                  ▲
               t=9 pe [6,10]+[9,12] dono ANDAR = 2 bars = PEAK = 2 rooms
```

```
   t (mp ki key) :  2   4   6   9  10  12
   mp[t]         : +1  -1  +1  +1  -1  -1
   overlap       :  1   0   1   2   1   0
   maxOverlap = 2 -> 2 rooms
```

**CODE**
```cpp
int minMeetingRooms(vector<int> &start, vector<int> &end) {
    map<int, int> mp;                       // ★ ORDERED map: time -> delta, keys khud sorted
    int n = start.size();
    for (int i = 0; i < n; i++) {
        mp[start[i]]++;                     // shuru = +1 (room bhara)
        mp[end[i]]--;                       // ★ khatam = -1. same time pe +1 -1 kat -> room REUSE
                                            //   e.g. start [1,5], end [5,10]  (sahi jawab 1 room):
                                            //     mp: 1 -> +1 · 5 -> +1 -1 = 0 · 10 -> -1
                                            //     t=1: overlap 1 · t=5: 1 + 0 = 1 · t=10: 0 -> maxOverlap 1
                                            //     alag event, start pehle (5 pe +1 phir -1): t=5 pe overlap 2 -> 2 rooms (GALAT)
    }
    int overlap = 0, maxOverlap = 0;        // 0 se: shuru me koi meeting nahi
    for (auto &it : mp) {                   // keys sorted -> time ke order me
        overlap += it.second;               // is pal kitni meeting chal rahi
        if (overlap > maxOverlap)
            maxOverlap = overlap;           // peak = rooms
    }
    return maxOverlap;
}   // start=[2,9,6] end=[4,12,10]: t=9 pe [6,10]+[9,12] = 2 -> 2 rooms
// FAMILY: max-concurrent, CPU-load, planes-in-sky. SAGAA BHAI = DIFFERENCE ARRAY (LC-1109)
//   -> PATTERN 4: map ki jagah ARRAY · end ki jagah END+1 (inclusive) · max ki jagah POORA array
```

**Milte-julte (mann ho to):** LC-1094 Car Pooling · LC-732 My Calendar III

