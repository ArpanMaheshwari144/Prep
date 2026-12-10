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
> **Arpan bhai, copy nikaal.** Number line bana aur ye daande us pe khinch: `[[1,3], [2,6], [8,10], [15,18]]` (har daanda = [shuru, end])
>
> **1. Pehle sawaal dekh, kya maang raha hai:** jo daande ek-doosre pe chadhe (**OVERLAP**) ya bas chhoote, unhe jod ke ek lamba daanda bana do. Jude hue daande lautao.
> e.g. `[1,4]` aur `[4,5]`: 4 pe chhoote -> ek `[1,5]`.
>
> **2. Intervals ka pehla kaam: SORT shuru pe. Phir ans me pehla daanda, aur har agle ko ans ke AAKHRI se milao.** Ab loop chala, i = 1 se aage. Har i pe:
> - abhi wala ans ke aakhri se milta hai (chadha ya chhoota)? -> jod do, aakhri ka end aage badhao
> - nahi -> alag hai, ans me naya daal
>
> Har i ki ek line bhar:
>
> ```
> i | intervals[i] | ans ka aakhri | milta? | ans (is line ke baad)
> --+--------------+---------------+--------+----------------------
>   |              |               |        |
>   |              |               |        |
> ```
>
> **3.** `[[1,10], [2,3]]` pe chala: jodte waqt aakhri ka end = abhi wale ka end (3) likh diya: ans kya bana? [1,10] ka 4 se 10 wala hissa kahan gaya? End kya hona chahiye?
>
> **4.** `[[1,4], [4,5]]` pe "milta?" ki shart `aakhri ka end > abhi ka shuru` likhi: 4 > 4? jude? Sawaal chhoone wale ko jodna maangta?
>
> **5.** ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `ans.back()[1] = intervals[i][1]` (bina `max`, [1,10],[2,3] pe 3) · `>` (chhoone wale nahi jude)

**CODE**
```cpp
vector<vector<int>> merge(vector<vector<int>> &intervals) {
    sort(begin(intervals), end(intervals)); // ★ default FIRST element (start) se. HAMESHA pehla step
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
> **Arpan bhai, copy nikaal.** Number line bana aur ye meetings khinch: `[[1,3], [2,4], [5,6]]` (har meeting = [shuru, end])
>
> **1. Pehle sawaal dekh, kya maang raha hai:** ek hi insaan saari meetings me ja sakta? Koi do meeting ek saath chal rahi hon (takraav) to nahi -> false. Ek khatam usi pal doosri shuru = chalta hai.
> e.g. `[[7,10], [2,4]]`: 2-4 khatam, phir 7-10 -> true.
>
> **2. Upar MERGE wala hi: pehle SORT shuru pe, phir har meeting ko pichhli se milao.** Ab loop chala, i = 1 se. Har i pe:
> - abhi wali meeting pichhli ke khatam hone se PEHLE shuru ho gayi? -> takraav, wahin false
> - nahi -> aage
>
> Har i ki ek line bhar:
>
> ```
> i | meeting | pichhli | pichhli khatam hone se pehle shuru? | ab kya?
> --+---------+---------+------------------------------------+--------
>   |         |         |                                    |
>   |         |         |                                    |
> ```
>
> **3.** `[[1,5], [5,8]]` pe chala: 5 pe ek khatam, usi pal doosri shuru. Shart `shuru <= pichhli ka end` likhi to kya lautaya? Insaan dono me ja sakta?
>
> **4.** meetings = `[]` (koi meeting nahi): pehli meeting `intervals[0]` uthane gaya to kya hua? Sabse pehle kya jaanchna tha, aur jawab kya?
>
> **5.** Jawab likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `<=` (chhoona takraav gina) · `intervals.empty()` check nahi (`intervals[0]` crash)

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
> **Arpan bhai, copy nikaal.** Number line bana aur ye daande khinch: `[[1,2], [3,5], [6,7], [8,10], [12,16]]`, naya = `[4,8]` (naye ko alag rang se)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** purane daande pehle se SORTED aur aapas me alag. Naya daal: jinse takraaye (ya chhoo jaaye) unhe naye me mila ke ek kar. Nayi list bhi sorted aur bina takraav.
> e.g. `[[1,3], [6,9]]`, naya `[2,5]` -> [1,3] se takraaya -> `[[1,5], [6,9]]`.
>
> **2. List pehle se sorted, to sort nahi. Har purane daande ko naye ke hisaab se teen me se ek:** Ab loop chala. Har i pe:
> - naye ke SHURU hone se pehle hi khatam -> seedha ans me
> - naye ke KHATAM hone ke baad shuru -> ruk jao (aage sab door)
> - warna takraav -> naye ko phaila do taaki dono dhak jaayein
> - (jo daande dekh liye, unki ginti count +1)
>
> Loop ruka to: naya ans me, phir bache hue purane.
>
> Har i ki ek line bhar:
>
> ```
> i | daanda | pehle khatam? | baad me shuru? | naya (is line ke baad) | count | ans
> --+--------+---------------+----------------+------------------------+-------+----
>   |        |               |                |                        |       |
>   |        |               |                |                        |       |
> ```
>
> **3.** [8,10] wali line pe ruk: naya abhi [3,8] hai. Phailaya to naya kya bana? Sirf shuru chhota kiya, end naye ka hi (8) rakha to 9-10 kahan gaya?
>
> **4.** `[[1,2]]`, naya `[2,5]`: 2 pe chhoote. "pehle khatam" ki shart `end <= naye ka shuru` likhi to ans kya bana? Chhoone wale jude?
>
> **5.** Loop [12,16] pe ruka. Bache hue daalne wala doosra loop kahan se chalaoge? 0 se chalaya to ans me kya dobara aaya? Kaunsi ginti yaad rakhni thi?
>
> **6.** ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `<=` / `>=` (chhoona merge nahi hua) · overlap pe end me `max` nahi (aage ka hissa gaya) · doosra loop `count` se nahi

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
> **Arpan bhai, copy nikaal.** Number line bana aur ye meetings khinch: start = `[0, 5, 15]`, end = `[30, 10, 20]` (meeting i = [start[i], end[i]])
>
> **1. Pehle sawaal dekh, kya maang raha hai:** kam se kam kitne ROOM chahiye ki saari meetings ho jaayein. Yaani kisi pal sabse zyada kitni meetings ek saath chal rahi. Ek ka end aur doosri ka start same time ho to wahi room chal jaata.
> e.g. `[2,4]` aur `[6,10]`: kabhi saath nahi -> 1 room.
>
> **2. SWEEP LINE: meeting shuru = +1, khatam = -1. Time ke kram me chalo, chalti ginti ka sabse bada = rooms.** Map me time -> ginti likhenge. Har meeting pe:
> - start time pe +1, end time pe -1
>
> Phir map ko time ke kram me padh. Har time t pe:
> - chalti ginti me mp[t] jodo
> - sabse badi chalti ginti yaad rakh
>
> Har time ki ek line bhar:
>
> ```
> t | mp[t] | chalti ginti | sabse badi
> --+-------+--------------+-----------
>   |       |              |
>   |       |              |
> ```
>
> **3.** Map `unordered_map` liya: time kis kram me niklenge? 30 pehle nikal aaya to shuru me chalti ginti kya bani? Kaunsa map time ko khud kram me rakhta?
>
> **4.** start = `[1, 5]`, end = `[5, 10]` pe chala: 5 pe ek khatam, usi pal doosri shuru. -1 ko end + 1 (6) pe likha to t = 5 pe chalti ginti kitni, rooms kitne? Sahi kitne?
>
> **5.** Rooms likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* rooms ko object bana ke ginna (bas `+1` / `-1` ginti) · `unordered_map` (time ka kram nahi) · end ka `-1` `end + 1` pe (room reuse nahi)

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

