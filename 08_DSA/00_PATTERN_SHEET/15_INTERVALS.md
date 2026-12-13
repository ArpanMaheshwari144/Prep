## PATTERN 15 — INTERVALS (sort-by-start + overlap)


> [!IMPORTANT]
> **BROAD IDEA:** interval = [start,end] dikha -> PEHLA reflex = SORT. Phir left-to-right handle karo.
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

> [!IMPORTANT]
> **KAB:** [start, end] diye · merge · meeting · kitne room · insert



<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: SORT + OVERLAP CHECK  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Merge Intervals -> Meeting Rooms -> Insert Interval.**
> Saancha (tera hi code):
> ```
> merge    if (ans.back()[1] >= intervals[i][0])  ans.back()[1] = max(ans.back()[1], intervals[i][1]);
>          else  ans.push_back(intervals[i]);
>
> meeting  if (intervals[i][0] < ans.back()[1])  return false;
>          else  ans.push_back(intervals[i]);
>
> insert   if (intervals[i][1] < newInterval[0])  ans.push_back(intervals[i]);
>          else if (intervals[i][0] > newInterval[1])  break;
>          else { newInterval[0] = min(newInterval[0], intervals[i][0]);
>          newInterval[1] = max(newInterval[1], intervals[i][1]); }
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ MERGE INTERVALS (LC-56)

**SAWAAL** intervals[] me [start, end] diye hain. Jo intervals aapas me overlap karte hain (ya bas chhoote hain), unhe jod ke ek kar do. Jude hue intervals ki list lautao.

- **e.g.** `[[1,3],[2,6],[8,10],[15,18]] -> [[1,6],[8,10],[15,18]]`
- **kyun:** 2 \<= 3 -> [1,3] aur [2,6] overlap -> [1,6]; baaki alag
- **aur e.g.** `[[1,4],[4,5]] -> [[1,5]]` · `[[1,4],[0,4]] -> [[0,4]]` · `[[1,4],[2,3]] -> [[1,4]]`

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Number line bana aur ye intervals kheench (har ek = [shuru, end]):
>
> ```
> index    :  0      1      2
> intervals:  [1,4]  [2,3]  [4,6]
> ```
>
> **Sawaal:** jo intervals ek-doosre pe chadhe (**OVERLAP**) ya bas chhoote, unhe jod ke ek lamba interval bana do. Jude hue intervals lautao.
> Jawab `[[1,6]]` hona chahiye: [2,3] andar hai, [4,6] 4 pe chhoota.
>
> **Chal, saath chalte hain.** ans me jude hue intervals rakhta ja:
>
> **index 0:** [1,4]. Pehla, ans = [1,4].
>
> **index 1:** [2,3]. 2, 4 se pehle shuru: chadha hua. Ye to poora [1,4] ke andar. Jod diya, ans ab bhi [1,4].
>
> **index 2:** [4,6]. 4 pe [1,4] khatam, usi pal ye shuru: bas chhoota. Sawaal chhoone wale ko bhi jodta. ans ka end ab kitna? Aur ise ans ke kis interval se milaya: pehle wale se ya aakhri wale se?
>
> **Dekha?** Har interval pe ek hi sawaal: ye ans ke AAKHRI se chadha / chhoota, ya alag.
> Aakhri se milana tabhi kaafi jab intervals shuru ke kram me hon. `[[4,6], [1,4], [2,3]]` mila hota to pehle kya karoge?
> Index 1 pe jodte waqt end me seedha 3 likh dete to? Index 2 pe 4 aur 4 barabar: shart me barabar aayega ya nahi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `ans.back()[1] = intervals[i][1]` (bina `max`, [1,10],[2,3] pe 3) · `>` (chhoone wale nahi jude)
>
> `ans[0][1]` se milaya, jabki milana `ans.back()` se tha (aakhri juda hua interval).
>
> </details>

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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
          0    5   10   15   20        30
[0,30]    |-----------------------------|
[5,10]         |----|
[15,20]                  |----|

ans = [0,30]
[5,10]  :  5 < 30  (ans ka end)  ->  takraayi  ->  return false
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MERGE ka bhai.
- Merge me takraav mila to jod diya tha. Yahan takraav mila to kya lautana hai, aur baaki dekhna zaroori?
- copy pe [[2,4],[4,7]] bana: Merge me ye dono jude the. Yahan 4 pe chhoone ko takraav ginoge ya nahi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Number line bana aur ye meetings kheench (har ek = [shuru, end]):
>
> ```
> index   :  0      1      2
> meetings:  [3,5]  [1,3]  [4,6]
> ```
>
> **Sawaal:** ek hi insaan saari meetings me ja sakta? Koi do meeting ek saath chal rahi hon (takraav) to nahi -> false. Ek khatam usi pal doosri shuru = chalta hai.
> Jawab false hona chahiye: [4,6] shuru hui jab [3,5] abhi chal rahi thi.
>
> **Chal, saath chalte hain.** Number line pe left se right dekh: pehle [1,3], phir [3,5], phir [4,6]:
>
> **[1,3]:** pehli meeting.
>
> **[3,5]:** 3 pe [1,3] khatam, usi pal ye shuru. Insaan ja sakta, chalta hai.
>
> **[4,6]:** 4 pe shuru, par [3,5] to 5 tak chal rahi. Takraav! false.
> Ise kis-kis se milaya? [1,3] se bhi milana zaroori tha?
>
> **Dekha?** Har meeting pe ek hi sawaal: pichhli khatam hone se pehle ye shuru ho gayi?
> Number line ka left se right wala kram code me kaise aayega (array me to [3,5] pehle diya)?
> [3,5] pe 3 aur 3 barabar the: shart me barabar rakhoge ya nahi? Aur meeting ek bhi na ho (`[]`) to pehli meeting uthane se pehle kya?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `<=` (chhoona takraav gina) · `intervals.empty()` check nahi (`intervals[0]` crash)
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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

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

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MERGE ka bhai.
- Merge me pehle sort kiya tha. Yahan list pehle se sorted hai, to sort chahiye? naya daanda kahan baithega?
- copy pe [[1,2],[3,5],[8,10]], new = [4,9] bana: kaunse purane new se pehle khatam, kaunse takraaye, kaunse baad me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Number line bana aur ye intervals kheench, naya = `[4,8]` (naye ko alag rang se):
>
> ```
> index    :  0      1      2      3       4
> intervals:  [1,2]  [3,5]  [6,7]  [8,10]  [12,16]
> ```
>
> **Sawaal:** purane intervals pehle se SORTED aur aapas me alag. Naya daal: jinse takraaye (ya chhoo jaaye) unhe naye me mila ke ek kar. Nayi list bhi sorted aur bina takraav.
> Jawab `[[1,2], [3,10], [12,16]]` hona chahiye.
>
> **Chal, saath chalte hain.** Har purane interval ko naye ke saath dekh:
>
> **index 0:** [1,2]. Naye ke shuru (4) se pehle hi khatam. Seedha ans: [[1,2]].
>
> **index 1:** [3,5]. Naye se takraaya. Naya phaila: [3,8].
>
> **index 2:** [6,7]. Naye ke andar. Naya [3,8].
>
> **index 3:** [8,10]. 8 pe naya khatam, usi pal ye shuru: chhoota, jodna hai. Naya [3,10].
>
> **index 4:** [12,16]. Naye ke khatam (10) hone ke baad shuru. List sorted hai, to aage wale bhi baad me hi. Ab naya ans me kab daaloge, aur bache hue kahan se?
>
> **Dekha?** Har interval pe ek hi sawaal: naye se pehle, naye ke baad, ya takraav.
> Takraav pe naya kaise phailega (index 3 pe end 8 hi rakhte to 9-10 kahan jaata)? Index 3 pe 8 aur 8 barabar: shart me barabar aayega ya nahi?
> Loop index 4 pe ruka. Bache hue daalne wala doosra loop 0 se chalaoge ya kahin aur se? Kitne dekh liye the, wo ginti kahan hai?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `<=` / `>=` (chhoona merge nahi hua) · overlap pe end me `max` nahi (aage ka hissa gaya) · doosra loop `count` se nahi
>
> Pehli do shart ulti kar di: pehle wale = `intervals[i][1] < newInterval[0]`, baad wale (break) = `intervals[i][0] > newInterval[1]`. Aur pehle walon me `intervals[i]` ki jagah `newInterval` push kar diya.
>
> </details>

<details><summary>SORTED YA NAHI (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **SORTED YA NAHI:** sorted mila to sort mat karo, seedha ek baar chal ke merge (n). Unsorted mila to pehle sort karna hi padega, phir MERGE INTERVALS (n log n). Dono me koi dikkat nahi. Interviewer aksar unsorted hi dega.

</details>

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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: SORT + OVERLAP CHECK  ────────────</b></p>

<br>
<br>

████████████████████████████████

#### ── AKELA SAWAAL (koi parivaar nahi): SWEEP LINE (events + running count: kitna overlap, sirf "hai?" nahi) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: khadi line, ek pal me kitni meeting.**
> Saancha (tera hi code):
> ```
> rooms II   map<int, int> mp;   mp[start[i]]++;   mp[end[i]]--;
>            for (auto &it : mp) { overlap += it.second;   maxOverlap = max(maxOverlap, overlap); }
> ```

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
> **Arpan bhai, copy nikaal.** Number line bana aur ye meetings kheench (meeting i = [start[i], end[i]]):
>
> ```
> index:  0   1   2
> start:  0   5   15
> end  :  30  10  20
> ```
>
> **Sawaal:** kam se kam kitne ROOM chahiye ki saari meetings ho jaayein. Ek ka end aur doosri ka start same time ho to wahi room chal jaata.
> Jawab 2 hona chahiye: 5 se 10 tak [0,30] aur [5,10] ek saath.
>
> **Chal, saath chalte hain.** Time pe left se right chal, aur har pal gin kitni meetings chal rahi:
>
> **t = 0:** [0,30] shuru. Chal rahi 1.
>
> **t = 5:** [5,10] shuru. Chal rahi 2.
>
> **t = 10:** [5,10] khatam. Chal rahi 1.
>
> **t = 15:** [15,20] shuru. Chal rahi 2.
>
> **t = 20, 30:** dono khatam. Chal rahi 0.
> Har pal sirf do cheez hui: koi shuru hui ya koi khatam hui. Sabse badi ginti kitni thi, aur rooms utne hi kyun?
>
> **Dekha?** Har pal ek hi sawaal: is time pe kitni shuru, kitni khatam, aur ab kitni chal rahi.
> Har time ke saath uska "+ / -" rakhne ke liye aisa kaunsa DS jo time ko khud kram me rakhe?
> Aur ek meeting 10 pe khatam ho, doosri 10 pe hi shuru: dono ka hisaab ek hi pal pe likhoge to room ek lagega ya do?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> rooms ko object bana ke ginna (bas `+1` / `-1` ginti) · `unordered_map` (time ka kram nahi) · end ka `-1` `end + 1` pe (room reuse nahi) · grill 11-Dec: pehle non-overlapping (greedy) samjha; ye wo nahi, yahan ek time pe kitne ek saath chal rahe wo ginna (`[[1,5],[2,6],[3,7]]` pe 3)
>
> **Dono ulte bhai, kabhi ek jaise lagte (Arpan, grill 11-Dec):** NON-OVERLAPPING (greedy, end se sort) = kitne HATAO ki koi na takraye. MEETING ROOMS II (line sweep, `+1` / `-1`) = ek time pe kitne EK SAATH chal rahe, unka max. Sawaal me "kitne kamre / theatre chahiye" = line sweep; "kitne hatao / kitne bina takraye" = greedy.
>
> </details>

<details><summary>FARAK merge se (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **FARAK merge se:** merge/meeting-I = "kya overlap?" (join/bool). MR-II = "KITNA overlap?" (peak count) -> sweep.

</details>

<details><summary>SWEEP VISUAL (dry run ke baad khol)</summary>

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

</details>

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

