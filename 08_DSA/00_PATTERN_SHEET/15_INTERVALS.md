## PATTERN 15 — INTERVALS (sort-by-start + overlap)

> [!CAUTION]
> ## Arpan bhai, ye INTERVALS hai.
>
> **BROAD IDEA:** interval = [start,end] dikha -> PEHLA reflex = SORT. Phir left-to-right handle karo.
>
> **Aasaan shabdon me:** sort ke baad har ek ko sirf PICHHLE wale se milao.
>
> **Yaad hai?** 31-Jul Meeting Rooms me `[1,5] [5,10]`: 5 pe khatam, 5 pe shuru, takraav hai ya nahi? Wahi `<` ya `<=` ka jaal.

**Is file ke upar:** KAB · sawaal ka verb tool chunta · yahan nahi milegi

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** [start, end] diye · merge · meeting · kitne room · insert
>
> REAL: calendar/meeting-scheduling, booking, resource-alloc.

<br>

---

<br>

### DECISION — sawaal ka verb tool chunta

**★ DECISION:** input same [start,end], **SAWAAL (verb)** decide karta kaunsa tool:
- "MERGE overlapping / combine" -> **sort by START + merge**
- "MAX non-overlapping pick / min remove" -> **GREEDY** (PATTERN 18, LC-435)
- "kitne ek-SAATH / MIN rooms chahiye" -> **LINE-SWEEP** (start +1, end -1, running-count ka MAX)

<br>

---

<br>

**★ YAHAN NAHI MILEGI:** non-overlapping intervals -> PATTERN 18 (GREEDY). Intervals hain, par sawaal "kam se kam kitne HATAO" hai, takraav pe chhota END rakho.




<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: SORT + OVERLAP CHECK  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Merge Intervals (LC-56) -> Meeting Rooms (LC-252) -> Insert Interval (LC-57).**
>
> Sort karo, phir har naye ko `ans` ke AAKHRI se milao, pichhle index se nahi.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MERGE INTERVALS (LC-56)

**SAWAAL**

intervals[] me [start, end] diye hain.
Jo intervals aapas me overlap karte hain (ya bas chhoote hain), unhe jod ke ek kar do.
Jude hue intervals ki list lautao.

**Example 1**
```
Input:  intervals = [[1,3],[2,6],[8,10],[15,18]]
Output: [[1,6],[8,10],[15,18]]
Kyun:   [2,6] 2 pe shuru, jab [1,3] abhi 3 tak chal raha (2 <= 3): overlap -> jod ke [1,6].
        [8,10] aur [15,18] kisi se nahi takraate, alag rahe.
```

**Example 2**
```
Input:  intervals = [[1,4],[4,5]]
Output: [[1,5]]
Kyun:   [1,4] 4 pe khatam, [4,5] 4 pe shuru: bas chhoote hain, wo bhi jodna hai -> [1,5].
```

**Example 3**
```
Input:  intervals = [[1,4],[0,4]]
Output: [[0,4]]
Kyun:   [0,4] pehle shuru hota hai aur [1,4] poora uske andar. Jod ke [0,4].
```

**Example 4**
```
Input:  intervals = [[1,4],[2,3]]
Output: [[1,4]]
Kyun:   [2,3] poora [1,4] ke andar. Jodne pe end 4 hi rahega (3 nahi): [1,4].
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> intervals :  [1,3]  [2,6]  [8,10]  [15,18]          jawab  [1,6]  [8,10]  [15,18]
>
> sort(begin(intervals), end(intervals));       pehle start ke order me
> ans.push_back(intervals[0]);                  ans = [1,3]
>
> for (int i = 1; i < intervals.size(); i++)
>     if (ans.back()[1] >= intervals[i][0])     >= kyun: chhoone wale bhi jude
>         ans.back()[1] = max(ans.back()[1], intervals[i][1]);     [2,6]:   3 >= 2, end = max(3, 6) = 6, ans = [1,6]
>                                                                  max kyun: [1,10] ke baad [2,3] aaye to end 10 hi rahe
>     else
>         ans.push_back(intervals[i]);                             [8,10]:  6 >= 8 nahi, naya
>
> return ans;
> ```

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary><b>BOARD PE DRY RUN: [1,10] [2,3] [4,5]</b> (Merge: ans.back() khada, i chala)</summary>
>
> ```
> KADAM 1    pehla ans me, i = 1 se shuru
>               [1,10]   [2,3]   [4,5]   (bahar)
>                          ^
>                          i
>            ans.back() = [1,10]
>
> KADAM 2    i = 1:  [2,3] ko ans.back() se milao, pichhle index se nahi
>            ans.back()[1] >= intervals[1][0]      10 >= 2 ? haan, chadhe
>            end = max(10, 3) = 10
>            ans.back() = [1,10]        wahin KHADA, sirf i aage
>
>               pehle                                  ab i++
>               [1,10]   [2,3]   [4,5]   (bahar)       [1,10]   [2,3]   [4,5]   (bahar)
>                          ^                                              ^
>                          i                                              i
>
> KADAM 3    i = 2:  [4,5] ko ans.back() se milao, pichhle index se nahi
>            ans.back()[1] >= intervals[2][0]      10 >= 4 ? haan, chadhe
>            end = max(10, 5) = 10
>            ans.back() = [1,10]        wahin KHADA, sirf i aage
>
>               pehle                                  ab i++
>               [1,10]   [2,3]   [4,5]   (bahar)       [1,10]   [2,3]   [4,5]   (bahar)
>                                  ^                                               ^
>                                  i                                               i
>
> KADAM 4    i = 3, array ke bahar, loop khatam
>            ans = [[1,10]]
> ```
>
> </details>
>
> **Copy pe (Insert Interval, LC-57):** `[1,2] [3,5] [6,7] [8,10] [12,16]`, new `[4,8]`.
>
> - Kaun left, kaun takraaya?
> - Kis pe break?
> - new kitna bada hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> [1,2]       left          ans me gaya
> [3,5]       takraaya      new = [3,8]
> [6,7]       takraaya      new = [3,8]
> [8,10]      takraaya      new = [3,10]
> [12,16]     break
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal MEETING ROOMS (LC-252) me. Yahi code copy kar, bas:
> ```
> jodne wali line   ki jagah  return false          takraav mila, bas khatam
> >=                ki jagah  >                     chhoona takraav nahi
> sort se pehle     khaali list ho to return true   warna intervals[0] crash
> return ans        ki jagah  return true           poora ghoom liya, takraav nahi mila
> ```

**Milte-julte (mann ho to):** LC-986 Interval List Intersections · LC-1288 Remove Covered Intervals



<br>

<p align="center">████████████████</p>

<br>

### ▸ MEETING ROOMS (LC-252, Easy)

**SAWAAL**

meetings[] me [start, end] diye hain.
Kya ek insaan saari meetings attend kar sakta hai, matlab koi do meeting takraati nahi?
true ya false lautao.

**Example 1**
```
Input:  meetings = [[0,30],[5,10],[15,20]]
Output: false
Kyun:   5-10 shuru hui jab 0-30 abhi chal rahi (5 < 30): takraav.
        ek insaan dono me ek saath nahi baith sakta.
```

**Example 2**
```
Input:  meetings = [[7,10],[2,4]]
Output: true
Kyun:   time ke order me: pehle 2-4, phir 7-10. 4 pe khatam, 7 pe shuru, koi takraav nahi.
```

**Example 3**
```
Input:  meetings = [[1,3],[2,4],[5,6]]
Output: false
Kyun:   2-4 shuru hui jab 1-3 abhi chal rahi (2 < 3): takraav. Ek bhi takraav = false.
```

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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MERGE ka bhai.
- Merge me takraav mila to jod diya tha. Yahan takraav mila to kya lautana hai, aur baaki dekhna zaroori?
- copy pe [[2,4],[4,7]] bana: Merge me ye dono jude the. Yahan 4 pe chhoone ko takraav ginoge ya nahi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala MERGE hi copy kar, bas takraav mila to jodna nahi, seedha `return false`
>
> ```
> A:  [0,30]  [5,10]  [15,20]          jawab false
> B:  [1,5]   [5,10]                   jawab true
>
> if (intervals.empty()) return true;           sort se pehle, warna intervals[0] crash
>
> sort(intervals.begin(), intervals.end());
> ans.push_back(intervals[0]);
>
> for (int i = 1; i < intervals.size(); i++)
>
>     if (intervals[i][0] < ans.back()[1])      A:  5 < 30, takraav
>         return false;                         B:  5 < 5 nahi. Ek khatam, usi pal doosri shuru, chalta hai
>     else
>         ans.push_back(intervals[i]);
>
> return true;
> ```

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-729 My Calendar I



<br>

<p align="center">████████████████</p>

<br>

### ▸ INSERT INTERVAL (LC-57)

**SAWAAL**

intervals[] pehle se sorted hain aur aapas me overlap nahi karte.
Ek newInterval daalna hai (overlap ho to jod do).
Nayi sorted list lautao.

**Example 1**
```
Input:  intervals = [[1,3],[6,9]], newInterval = [2,5]
Output: [[1,5],[6,9]]
Kyun:   [2,5] aur [1,3] overlap (2 <= 3) -> jod ke [1,5].
        [6,9] 5 ke baad shuru, alag raha.
```

**Example 2**
```
Input:  intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]], newInterval = [4,8]
Output: [[1,2],[3,10],[12,16]]
Kyun:   [4,8] teeno se takraata hai: [3,5], [6,7], [8,10] (8 pe chhoota bhi gina).
        sab jod ke [3,10]. [1,2] pehle khatam, [12,16] baad me shuru: dono alag.
```

**Example 3**
```
Input:  intervals = [], newInterval = [5,7]
Output: [[5,7]]
Kyun:   list khaali thi, bas naya wala daal do.
```

**Example 4**
```
Input:  intervals = [[1,5]], newInterval = [6,8]
Output: [[1,5],[6,8]]
Kyun:   [1,5] 5 pe khatam, [6,8] 6 pe shuru (6 > 5): overlap nahi. Peeche alag jod do.
```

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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MERGE ka bhai.
- Merge me pehle sort kiya tha. Yahan list pehle se sorted hai, to sort chahiye? naya daanda kahan baithega?
- copy pe [[1,2],[3,5],[8,10]], new = [4,9] bana: kaunse purane new se pehle khatam, kaunse takraaye, kaunse baad me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (sort nahi, list pehle se sorted hai. Teen shart: pehle wala, baad wala, takraaya)
>
> ```diff
> intervals :  [1,3]  [6,9]        newInterval = [2,5]        jawab  [1,5]  [6,9]
>
> int count = 0;                                    kitne dekh liye
>
> for (int i = 0; i < intervals.size(); i++)
>
>     if (intervals[i][1] < newInterval[0])         naye se PEHLE khatam
> -       ans.push_back(newInterval);   FISLA: abhi PURANA jaayega, naya aage aur bada ho sakta (8-Dec REDO_2)
>         ans.push_back(intervals[i]);
>
> -   else if (intervals[i][1] > newInterval[1])   FISLA: END dekha, [1,5] me naya [2,3] pe bhi break (10-Dec)
>     else if (intervals[i][0] > newInterval[1])    naye ke BAAD SHURU
>         break;                                    [6,9]:  6 > 5, ruko
>
>     else                                          takraaya, naye ko bada karo
>         newInterval[0] = min(newInterval[0], intervals[i][0]);
>         newInterval[1] = max(newInterval[1], intervals[i][1]);     [1,3]:  3 < 2 nahi, 1 > 5 nahi, naya = [1,5]
>
>     count++;                                      break wala nahi gina, count 1
>
> ans.push_back(newInterval);                       loop ke BAAD, ek hi baar
> for (int i = count; i < intervals.size(); i++)
>     ans.push_back(intervals[i]);                  baaki sab, [6,9]
>
> return ans;
> ```

> [!IMPORTANT]
> **SORTED YA NAHI:** sorted mila to sort mat karo, seedha ek baar chal ke merge (n). Unsorted mila to pehle sort karna hi padega, phir MERGE INTERVALS (n log n). Dono me koi dikkat nahi. Interviewer aksar unsorted hi dega.

<details><summary><b>CODE</b> (poora)</summary>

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
                                            // ★ max NAHI, seedha intervals[i][1] likha to: [1,3] + naya [2,5] me end 3 = 3 se 5 ka hissa gaya; max se [1,5]
        }
        count++;                            // break wala yahan nahi aata -> count se doosra loop
    }
    ans.push_back(newInterval);             // 4. bada hua new daalo
    for (int i = count; i < intervals.size(); i++)
        ans.push_back(intervals[i]);        //    phir count se aage baaki
    return ans;
}
```

</details>

**Milte-julte (mann ho to):** LC-352 Data Stream as Disjoint Intervals



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: SORT + OVERLAP CHECK  ────────────</b></p>

<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: SWEEP LINE (kitna overlap, sirf "hai?" nahi)  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Meeting Rooms II (LC-253) -> Car Pooling (LC-1094) -> Corporate Flight Bookings (LC-1109).**
> Trick: khadi line (jhaadu) chalao. Shuru pe +1, khatam pe -1; chalta jod = us pal kitni meeting.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Meeting Rooms II, LC-253):** line sweep bol ke phir greedy (sort + count++) pe chala gaya. Teen baar (6-Sep, 11-Dec, 19-Dec).
>
> **Raasta:** `[1,4] [2,5] [7,9] [3,6]`. Copy pe chaaron dande kheencho, phir 3 aur 4 ke beech khadi line.
>
> - Kitne dande kate?
> - Sawaal "kitne HATAO" hai ya "kitne kamre"?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 kate = 3 kamre.
> - "Kitne kamre", yaani kitne EK SAATH = line sweep.
> - "Kitne HATAO" hota to greedy (Non-overlapping Intervals, LC-435).
>
> </details>

### ▸ MEETING ROOMS II (LC-253)

**SAWAAL**

start[] aur end[] me meetings ke shuru aur khatam hone ka time diya hai.
Kam se kam kitne room chahiye, wo lautao.
Ek meeting ka end aur doosri ka start same time ho, to wahi room chal jaata hai.

**Example 1**
```
Input:  start = [2,9,6], end = [4,12,10]
Output: 2
Kyun:   meetings: [2,4], [9,12], [6,10].
        t = 9 pe [9,12] aur [6,10] dono chal rahi: 2 room chahiye. 3 ek saath kabhi nahi.
```

**Example 2**
```
Input:  start = [0,5,15], end = [30,10,20]
Output: 2
Kyun:   meetings: [0,30], [5,10], [15,20].
        [0,30] poore time chal rahi; uske saath ek waqt pe ek hi aur (5-10, phir 15-20). 2 room.
```

**Example 3**
```
Input:  start = [7,2], end = [10,4]
Output: 1
Kyun:   meetings: [7,10], [2,4]. 2-4 khatam, phir 7-10: kabhi saath nahi. 1 room kaafi.
```

**Example 4**
```
Input:  start = [1,2,3], end = [5,6,7]
Output: 3
Kyun:   meetings: [1,5], [2,6], [3,7].
        t = 3 pe teeno chal rahi (koi 5 se pehle khatam nahi). 3 room.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MEETING ROOMS se milta-julta (wahan bas "takraav hai?" poochha tha).
- Yahan "kitne kamre". [6,10] aur [9,12] ek saath kab se kab tak chal rahi?
- Har meeting ka shuru aur khatam alag pal maan ke number line pe likh: har pal pe kitni meeting chal rahi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> meetings :  [2, 4]  [9, 12]  [6, 10]        jawab 2     (9 pe do ek saath)
>
> map<int, int> mp;                   unordered nahi, time khud order me chahiye
>
> for (int i = 0; i < n; i++)
>     mp[start[i]]++;                 shuru, ek room bhara
>     mp[end[i]]--;                   khatam, ek room khaali
>                                     end pe hi, end + 1 nahi: [1,5] [5,10] ek hi room me ho jaayengi
> int overlap = 0,  maxOverlap = 0;
>
> for (auto &it : mp)
>     overlap += it.second;           time 2, 4, 6, 9 pe:   1  0  1  2
>     if (overlap > maxOverlap)
>         maxOverlap = overlap;
>
> return maxOverlap;
> ```
>
> <details><summary>Line sweep ya greedy? Teri grill wali baat (khol)</summary>
>
> - 19-Dec grill (shaadi ke hall, `[1,4] [2,5] [7,9] [3,6]` -> 3): pehle khud "line sweep, max overlap" bola, phir kaat ke greedy (sort + count++) pe gaya. Teesri baar yahi mix (6-Sep, 11-Dec, 19-Dec). Hall A / B / C ki tasveer dekhte hi pakda: "3 se 4 ke beech teeno ek saath = 3 hall". Pehli soch sahi thi, kaato mat; copy pe hall ki tasveer bana.
>
> **Dono ulte bhai, kabhi ek jaise lagte (Arpan, grill 11-Dec):** NON-OVERLAPPING (greedy, start se sort, takraav pe chhota END rakho) = kitne HATAO ki koi na takraye. MEETING ROOMS II (line sweep, `+1` / `-1`) = ek time pe kitne EK SAATH chal rahe, unka max. Sawaal me "kitne kamre / theatre chahiye" = line sweep; "kitne hatao / kitne bina takraye" = greedy.
>
> </details>

> [!IMPORTANT]
> **FARAK merge se:** merge/meeting-I = "kya overlap?" (join/bool). MR-II = "KITNA overlap?" (peak count) -> sweep.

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

<details><summary><b>CODE</b> (poora)</summary>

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
//   -> neeche isi file me: map ki jagah ARRAY · end ki jagah END+1 (inclusive) · max ki jagah POORA array
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal CAR POOLING (LC-1094) me. Yahi code copy kar, bas:
> ```
> ++  aur  --    ki jagah  += count  aur  -= count
> max            ki jagah  overlap > capacity  ->  return false
> ```

**Milte-julte (mann ho to):** LC-732 My Calendar III

<br>

<p align="center">████████████████</p>

<br>

### ▸ CAR POOLING (LC-1094) · Meeting Rooms II ka bhai

**SAWAAL**

Gaadi me `capacity` seatein, gaadi sirf aage chalti hai. `trips[i] = [log, from, to]`: utne log `from` km pe chadhte, `to` km pe utarte.
Kabhi bhi gaadi me capacity se zyada log hue? Nahi hue to `true`, hue to `false`.

**Example 1**
```
Input:  trips = [[2,1,5],[3,3,7]], capacity = 4
Output: false
Kyun:   3 se 5 km ke beech 2 + 3 = 5 log, seat 4.
```

**Example 2**
```
Input:  trips = [[2,1,5],[3,3,7]], capacity = 5
Output: true
```

> [!WARNING]
> **COPY PE (motu bhai ka example, 21-Dec, video bina khud):**
> ```
> km :  1    2    3    4    5    6    7
>       |---- 2 log ----|
>                 |------ 3 log ------|
> mp :  1:+2      3:+3      5:-2      7:-3
> log:  2         5         3         0      -> 5 > 4 -> false
> ```
>
> **▸ COPY + TEMPLATE** = upar wala MEETING ROOMS II hi copy kar, bas ek nahi, `count` log
>
> ```
> trips :  [2, 1, 5]  [3, 3, 7],   capacity = 4       jawab false
>
> har trip:   count = trips[i][0],  start = trips[i][1],  end = trips[i][2]
>
> mp[start] += count;                 1 km pe +2,   3 km pe +3
> mp[end] -= count;                   5 km pe -2,   7 km pe -3
>
> for (auto &it : mp)
>     overlap += it.second;           3 km pe 2 + 3 = 5
>     if (overlap > capacity)
>         return false;               5 > 4
>
> return true;
> ```
>
> `to` pe hi `-log` (usi km pe utre aur koi chadhe to seat khaali milti: `[[2,1,5],[3,5,7]]`, capacity 3 -> true).

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool carPooling(vector<vector<int>> &trips, int capacity)
{
    map<int, int> mp;                       // km -> kitne chadhe / utre, keys khud sorted
    int n = trips.size();
    for (int i = 0; i < n; i++)
    {
        int count = trips[i][0];
        int start = trips[i][1];
        int end = trips[i][2];

        mp[start] += count;                 // chadhe: [2,1,5] -> mp[1] = +2
        mp[end] -= count;                   // utre (to pe hi): mp[5] = -2
    }

    int overlap = 0;                        // gaadi me abhi kitne log
    for (auto &it : mp)
    {
        overlap += it.second;
        if (overlap > capacity)             // km 3 pe 2 + 3 = 5 > 4 -> false
        {
            return false;
        }
    }
    return true;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal FLIGHT BOOKINGS (LC-1109) me. Yahi += / -= copy kar, bas:
> ```
> [count, start, end]  ki jagah  [start, end, count]
> map            ki jagah  array  diff(n + 2)         flight 1 se n, chhote number
> mp[end]        ki jagah  diff[end + 1]              aakhri flight bhi shaamil
> max / false    ki jagah  har flight ka jod ans me
> ```

<br>

<p align="center">████████████████</p>

<br>

### ▸ CORPORATE FLIGHT BOOKINGS (LC-1109)

**SAWAAL**

n flights hain (1 se n).
Har booking [first, last, seats] ka matlab: first se last tak har flight me itni seats book hui.
Saari bookings ke baad har flight ki kul booked seats ka array lautao.

**Example 1**
```
Input:  n = 5, bookings = [[1,2,10],[2,3,20],[2,5,25]]
Output: [10,55,45,25,25]
Kyun:   flight 1 = sirf 10
        flight 2 = 10 + 20 + 25 = 55
        flight 3 = 20 + 25 = 45
        flight 4, 5 = sirf 25
```

**Example 2**
```
Input:  n = 2, bookings = [[1,2,10],[2,2,15]]
Output: [10,25]
Kyun:   flight 1 = sirf 10.  flight 2 = 10 + 15 = 25.
```

> [!CAUTION]
> **`n + 2` kyun:** n = 5, booking [2, 5, 25]: minus end + 1 = 6 pe likha jaata. 0 se 6 = 7 khaane.
>
> **`end + 1` kyun:** booking [1, 2, 10]: flight 2 me bhi 10 seat hain, isliye minus AGLI flight se.

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar CAR POOLING ka bhai (wahan khatam PE hi ghataya tha).
- Yahan booking [2, 5, 25] ke liye kis flight pe +25 likhoge, aur -25 kahan?
- Saare + / - likhne ke baad har flight ki kul seats kaise nikaaloge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala CAR POOLING hi copy kar, bas map ki jagah array
>
> ```
> n = 5,  bookings = [1, 2, 10]  [2, 3, 20]  [2, 5, 25]       jawab [10, 55, 45, 25, 25]
>
> vector<int> diff(n + 2);
>
> har booking:   start = it[0],  end = it[1],  count = it[2]        count ab AAKHIR me
>
> diff[start] += count;
> diff[end + 1] -= count;             aakhri flight bhi bhari hai, agli se ghatao
>
> for (int i = 1; i <= n; i++)
>     cummSum += diff[i];             flight 1:  10,    flight 2:  10 + 45 = 55
>     ans.push_back(cummSum);
>
> return ans;
> ```
>
> **`end` ya `end + 1`?** Meeting / Car: 5 pe khatam = 5 pe jagah khaali, isliye `end`. Flight: 5 tak booking = flight 5 bhi bhari, isliye `end + 1`.
>
> **line sweep se rishta (Arpan, 19-Sep):** "same line sweep hai, bas wahan map tha yahan array, wahan end tha yahan end + 1".

> [!IMPORTANT]
> **KAB:** har RANGE pe kuch ADD karo, 20,000 range. seedha = O(range x length), chahiye O(n + ranges)

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

```
DRY-RUN  n=5, bookings=[[1,2,10],[2,3,20],[2,5,25]]:
    diff:   idx  1    2    3    4    5    6
                +10  +20  -10  -20   .   -25
                     +25
            ---------------------------------
            net  +10  +45  -10  -20   0   -25
    run :        10   55   45   25   25
    ans = [10, 55, 45, 25, 25]
```

</details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> corpFlightBookings(vector<vector<int>> &bookings, int n) {
    vector<int> diff(n + 2);                // ★ n+2: end+1 sabse bada n+1 ho sakta (n+1 rakha to crash)
    for (auto &it : bookings) {
        int start = it[0];
        int end = it[1];
        int count = it[2];
        diff[start] += count;               // yahan se shuru
        diff[end + 1] -= count;             // ★ +1: last din bhi inclusive, uske AGLE din se hatao
    }
    vector<int> ans;
    int cummSum = 0;                        // chalti-sum abhi khaali
    // ★ i = 1 se kyun: flight 1 se shuru, to start (diff[start]) bhi 1 se hi likha, diff[0] me kabhi kuch nahi jaata
    //   i <= n kyun: n flights, flight n tak jawab chahiye; diff[n+1] me sirf aakhri "-" hai, wo jawab nahi
    for (int i = 1; i <= n; i++) {
        cummSum += diff[i];
        ans.push_back(cummSum);
    }
    return ans;
}
// SWEEP-LINE se farak (machine EK, teen cheez badalti):
//   rakho : meeting rooms = map (time bada / bikhra, 10^9) · yahan = plain array (index chhota, 1..n)
//   ghatao: meeting rooms [start,end) exclusive -> -1 at end
//           yahan [first,last] inclusive -> -count at end+1
//           (inclusive me end pe ghataya = aakhri element chhoot gaya)
//   nikalo: meeting rooms = chalti-sum ka MAX ("kitne kamre")
//           yahan = poora array ("har flight ka total")
// FAMILY: range-add · range-flip · car-pooling · "kitne ek-saath"
//   (JP OA bank me 3-4 baar: "Interval Flip Operations", "Minimum Cores", "Maximum Concurrent Tasks")
```

</details>

**Milte-julte (mann ho to):** LC-370 Range Addition


<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: SWEEP LINE  ────────────</b></p>
