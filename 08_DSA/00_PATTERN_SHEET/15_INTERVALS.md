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

**★ YAHAN NAHI MILEGI:** non-overlapping intervals -> PATTERN 18 (GREEDY), wahan takraav pe "chhota END rakho" poora copy pe.
  intervals hain, par sawaal "kam se kam kitne HATAO" = greedy choice




<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: SORT + OVERLAP CHECK  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Merge Intervals (LC-56) -> Meeting Rooms (LC-252) -> Insert Interval (LC-57).**
>
> Dhaancha = Merge Intervals (tera hi code):
> ```
> sort(begin(intervals), end(intervals));            (start se)
> ans.push_back(intervals[0]);
> for (int i = 1; i < intervals.size(); i++) {
>     if (ans.back()[1] >= intervals[i][0])          (pichhli ke andar shuru = overlap)
>         ans.back()[1] = max(ans.back()[1], intervals[i][1]);
>     else
>         ans.push_back(intervals[i]);
> }
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Merge Intervals, LC-56):** jodte waqt `ans.back()[1] = intervals[i][1]` likha, bina `max`.
>
> **Raasta:** `[1,10] [2,3]`. [2,3] poora [1,10] ke andar.
>
> - Jodne ke baad end kya hona chahiye?
> - Bina max ke kya bana?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 10 rehna chahiye.
> - 3 ban gaya. Isliye `max(ans.back()[1], intervals[i][1])`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Merge Intervals, LC-56):** `intervals[i]` ko `intervals[i + 1]` se milaya (29-Jun).
>
> **Raasta:** `[1,10] [2,3] [4,5]`. [4,5] pe ungli rakh.
>
> - Apne pichhle [2,3] se milao: chadhe?
> - [1,10] se milao: chadhe?
> - Kisse milana sahi tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi chadhta.
> - Chadhta hai.
> - `ans.back()` se, hamesha. Wahi ab tak ka juda hua interval hai.
> - Aur aakhri index pe `i + 1` bahar bhi chala jaata.
>
> </details>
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
> Ab har sawaal me sirf "kya badla":
> ```
> Meeting Rooms (LC-252)                             <- jodna nahi, overlap mila to seedha false
>     if (intervals.empty())
>         return true;                               (sort se pehle, warna intervals[0] crash)
>     if (intervals[i][0] < ans.back()[1])
>         return false;
>     else
>         ans.push_back(intervals[i]);
>     loop ke baad:  return true;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Meeting Rooms, LC-252):** `<` ki jagah `<=` likha tha.
>
> **Raasta:** `[1,5] [5,10]`. 5 pe ek khatam, 5 pe hi doosri shuru. (Merge me barabar bhi joda tha)
>
> - Dono meeting ho sakti?
> - `<=` likha to kya lauta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Dono ho sakti, sahi true.
> - 5 <= 5 sach, galat false. Isliye yahan sirf `<`.
>
> </details>
>
> ```
> Insert Interval (LC-57)                            <- sort nahi (pehle se sorted), 3 hisse
>     int count = 0;
>     for (int i = 0; i < intervals.size(); i++) {
>         if (intervals[i][1] < newInterval[0])          (left wale: new se PEHLE khatam)
>             ans.push_back(intervals[i]);
>         else if (intervals[i][0] > newInterval[1])     (right wale: new ke BAAD shuru)
>             break;
>         else {                                         (takraaye: new me milao)
>             newInterval[0] = min(newInterval[0], intervals[i][0]);
>             newInterval[1] = max(newInterval[1], intervals[i][1]);
>         }
>         count++;                                       (break wala nahi gina)
>     }
>     ans.push_back(newInterval);                        (loop ke BAAD, ek baar)
>     for (int i = count; i < intervals.size(); i++)
>         ans.push_back(intervals[i]);                   (baaki sab)
> ```
>
> test case (neeche wala dry run): `[1,3] [6,9]`, new = `[2,5]`
> ```
> [1,3]          3 < 2 ?  nahi
>                1 > 5 ?  nahi             to takraaya
>                min(2, 1) = 1
>                max(5, 3) = 5             new = [1,5]
>                count = 1
>
> [6,9]          9 < 1 ?  nahi
>                6 > 5 ?  haan             break
>
> loop ke baad   new daala                 [1,5]
>                i = 1 se baaki            [1,5] [6,9]
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Insert Interval, LC-57):** break ki shart END (`intervals[i][1]`) se sochi (10-Dec).
>
> **Raasta:** `[[1,5]]`, new `[2,3]`, sahi `[[1,5]]`.
>
> - END se jaancha: 5 > 3, break ho gaya. Jawab kya bana?
> - Ab uske SHURU pe ungli: 1. Ye new ke baad shuru hua, ya new uske andar hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `[[2,3],[1,5]]`, galat.
> - New uske andar hai. Takraav tha, break nahi.
> - "Baad me" = SHURU new ke end ke baad: `intervals[i][0] > newInterval[1]`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Insert Interval, LC-57):** left wale pe `intervals[i]` ki jagah `newInterval` push kar diya.
>
> **Raasta:** `[1,2] [12,16]`, new `[4,8]`. [1,2] pe ungli: wo new se pehle khatam.
>
> - Abhi ans me kaun jaayega?
> - New ko aage aur koi takra sakta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - [1,2] khud (`intervals[i]`).
> - Haan, new abhi bada ho sakta. Isliye wo loop ke BAAD, ek hi baar.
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
> **▸ COPY PE LIKH** (number line pe kheench)
>
> ```
> intervals :  [1,3]   [2,6]   [8,10]   [15,18]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [[1,6], [8,10], [15,18]]   ->  [1,3] aur [2,6] chadhe, baaki alag
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> ans = [1,3]
> [2,6]    2 <= 3 (ans ke AAKHRI ka end)?  haan -> jod, end = 6   -> ans [1,6]
> [8,10]   8 <= 6?                         nahi -> naya           -> ans [1,6] [8,10]
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. [8,10] ko kis se milaya: apne agle [15,18] se jodi bana ke, ya ans ke aakhri se? Kyun?
> 2. Ye intervals shuru ke order me mile. Order me na milte to loop se pehle kya karoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **pehle sort (start se).** Tab chadhne wale saath-saath aate.
> - **EK running interval = `ans.back()`**, har naya usi se milao.
> - **`ans.back()[1] >= intervals[i][0]`** (barabar bhi: chhoone wale jude) -> **end = `max(...)`** (andar wala chhota end na le aaye).
> - warna `ans.push_back(intervals[i])`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `ans.back()[1] = intervals[i][1]` (bina `max`, [1,10],[2,3] pe 3) · `>` (chhoone wale nahi jude)
>
> `ans[0][1]` se milaya, jabki milana `ans.back()` se tha (aakhri juda hua interval).
>
> (29-Jun) `intervals[i]` aur `intervals[i+1]` ki jodi bana ke milaya: aakhri index pe `i+1` bahar (crash), aur teen chadhe hue ek me nahi judte. Sahi: EK running current, har naya usi se.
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
> **▸ COPY PE LIKH** (number line pe kheench, har ek = [shuru, end])
>
> ```
> A:  [0,30]  [5,10]  [15,20]          (LeetCode wala)
> B:  [1,5]   [5,10]                   (tera 31-Jul wala, T3)
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> A  false  ->  [0,30] chal hi rahi thi, beech me [5,10] aa gayi
> B  true   ->  [1,5] thik 5 pe khatam, [5,10] usi pal shuru: dono attend ho jaati
> ```
>
> **▸ CODE KI TARAH CHAL** (number line pe left se right)
>
> ```
> A:  [0,30]   pehli meeting                       rakhe: [0,30]
>     [5,10]   5 pe shuru, pichhli 30 pe khatam    -> 5 < 30, takraav
>
> B:  [1,5]    pehli meeting                       rakhe: [1,5]
>     [5,10]   5 pe shuru, pichhli 5 pe khatam     -> takraav ya nahi?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 5 aur 5 barabar: Merge me barabar pe jodte the. Yahan meeting ke liye ye takraav hai? Shart me `<` likhoge ya `<=`?
> 2. Meetings ulte order me aati ([5,10] pehle) to left se right wala order code me kaise laoge? Aur har meeting ko kis se milaoge: sirf pichhli se, ya sabse?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **pehle sort (start se)**, phir har meeting sirf `ans.back()` (pichhli) se milao.
> - **`intervals[i][0] < ans.back()[1]`** -> takraav, `return false`. `<` hi: ek khatam usi pal doosri shuru = chalta hai (Merge me `<=` jodta tha, yahan ulta).
> - **`intervals.empty()` -> `true`** pehle hi, warna `intervals[0]` crash.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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
> **▸ COPY PE LIKH** (number line pe, naya alag rang se)
>
> ```
> intervals :  [1,3]   [6,9]
> naya      :  [2,5]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [[1,5], [6,9]]   ->  [1,3] naye se chadha, [6,9] alag
> ```
>
> **▸ CODE KI TARAH CHAL** (har interval pe do jaanch, us waqt ke naye se)
>
> ```
> [1,3]   naya = [2,5]
>         naye se PEHLE khatam ?   3 < 2 ?   nahi
>         naye ke AAGE shuru ?     1 > 5 ?   nahi
>         -> takraav               naya = [1,5]
>
> [6,9]   naya = [1,5]
>         naye se PEHLE khatam ?   9 < 1 ?   nahi
>         naye ke AAGE shuru ?     6 > 5 ?   haan  -> ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. [1,3] se takraaya to naye ka start aur end dono kaise badle? `[1,5]` kaise bana?
> 2. [6,9] pe loop rok diya. Naya ans me kab daaloge, aur [6,9] ko baad me kahan se uthaoge (kitne dekh liye the)?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - list pehle se sorted: **sort nahi**, teen shart.
> - **`intervals[i][1] < newInterval[0]`** -> naye se pehle, seedha ans me.
> - **`intervals[i][0] > newInterval[1]`** -> naye ke aage, **break** ("aage" = SHURU naye ke end ke baad).
> - warna takraav: naya **grow**: start = `min`, end = `max`.
> - `count` gino, loop ke baad naya push, phir `count` se baaki.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `<=` / `>=` (chhoona merge nahi hua) · overlap pe end me `max` nahi (aage ka hissa gaya) · doosra loop `count` se nahi
>
> Pehli do shart ulti kar di: pehle wale = `intervals[i][1] < newInterval[0]`, baad wale (break) = `intervals[i][0] > newInterval[1]`. Aur pehle walon me `intervals[i]` ki jagah `newInterval` push kar diya.
>
> (10-Dec) break ki shart END (`intervals[i][1]`) se socha: `[[1,5]]`, new `[2,3]` pe [1,5] ka end 5 > 3 to break, jabki [1,5] 1 pe shuru, naye ke andar ghusa hua takraav tha. "Aage" = SHURU (`intervals[i][0]`) naye ke end ke baad.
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
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Meeting Rooms II, LC-253):** khatam ka -1 `end + 1` pe likha tha.
>
> **Raasta:** `[1,5] [5,10]`. 5 pe ungli: ek khatam, doosri shuru.
>
> - -1 ko 6 pe likha to 5 pe overlap kitna?
> - Sach me kitne kamre chahiye?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 aaya, galat.
> - Sirf 1 kamra. Wahi kamra khaali ho ke mil gaya. Isliye -1 `end` pe hi.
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
> map<int, int> mp;                   time khud order me
>                                     <- YAHAN FISLA THA (unordered_map: time ka order nahi)
> for (int i = 0; i < n; i++)
>     mp[start[i]]++;                 shuru, ek room bhara
>     mp[end[i]]--;                   khatam, ek room khaali
>                                     <- YAHAN FISLA THA (end + 1 pe likha: usi pal khaali room mila hi nahi)
> int overlap = 0,  maxOverlap = 0;
>
> for (auto &it : mp)
>     overlap += it.second;           time 2, 4, 6, 9 pe:   1  0  1  2
>     maxOverlap = max(maxOverlap, overlap);
>
> return maxOverlap;
> ```
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> rooms ko object bana ke ginna (bas `+1` / `-1` ginti) · `unordered_map` (time ka order nahi) · end ka `-1` `end + 1` pe (room reuse nahi) · grill 11-Dec: pehle non-overlapping (greedy) samjha; ye wo nahi, yahan ek time pe kitne ek saath chal rahe wo ginna (`[[1,5],[2,6],[3,7]]` pe 3)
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
//   -> neeche isi file me: map ki jagah ARRAY · end ki jagah END+1 (inclusive) · max ki jagah POORA array
```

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

**CODE**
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

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal FLIGHT BOOKINGS (LC-1109) me. Yahi += / -= copy kar, bas:
> ```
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
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `diff(n + 1)` banaya tha, crash. n = 5, booking [2, 5, 25]: minus end + 1 = 6 pe likha jaata. 0 se 6 = 7 khaane = `n + 2`.
>
> `diff[end] -= count` likha tha. Booking [1, 2, 10]: flight 2 me bhi 10 seat hain, minus wahin likha to 0 aaya. Minus AGLI flight se: `end + 1`.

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
> vector<int> diff(n + 2);            <- YAHAN FISLA THA (n + 1 rakha, crash)
>
> diff[start] += count;
> diff[end + 1] -= count;             <- YAHAN FISLA THA (end pe ghataya: aakhri flight chhoot gayi)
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

<details open><summary><b>CODE</b> (poora)</summary>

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

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar MEETING ROOMS II aur CAR POOLING me. Iske neeche koi bhai nahi, parivaar yahin khatam.

**Milte-julte (mann ho to):** LC-370 Range Addition


<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: SWEEP LINE  ────────────</b></p>
