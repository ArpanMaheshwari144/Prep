## PATTERN 18 — GREEDY


> [!IMPORTANT]
> **KAB:** har step pe abhi ka best chuno aur wo aage bhi best rahe · aksar pehle SORT, phir ek pass

> [!IMPORTANT]
> **BROAD IDEA:** har step pe ABHI-KA-BEST choice pakdo (local best), aage ki poori planning nahi.
> Kaam karta SIRF jab abhi-ka-best = aage-bhi-best (greedy-choice property); warna DP (jo sab explore kare).
>
> **SIGNATURE:** aksar pehle SORT (kisi key pe: size / finish-time) -> phir ek LINEAR pass me pick / skip.



████████████████████████████████

### ▸ ASSIGN COOKIES (LC-455)

**SAWAAL** g[] me har bachche ki bhookh (greed) aur s[] me har cookie ka size diya hai. Bachcha khush tab hota hai jab cookie ka size uski bhookh se kam na ho, aur ek bachche ko zyada se zyada ek cookie milti hai. Zyada se zyada kitne bachche khush kar sakte ho, wo lautao.

- **e.g.** `g=[1,2,3], s=[1,1] -> 1`
- **kyun:** dono cookie size 1 -> sirf greed-1 wala khush
- **aur e.g.** `g=[1,2], s=[1,2,3] -> 2` · `g=[10,9,8,7], s=[5,6,7,8] -> 2`

```
bachche (bhookh):  1    2    3
cookie (size)   :  1    1
cookie 1 -> bhookh 1 khush · doosri cookie 1 < 2 aur 1 < 3 -> kisi kaam ki nahi -> 1
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. sheet wala input: g = [1,2,3], s = [1,1]. pehle kya karoge dono ka? karke likho.
> 2. bachcha pointer aur cookie pointer pehle pe, count 0.
> 3. cookie bachche se compare: kab khush (barabar pe?)? khush to kaun-kaun aage?
> 4. cookie chhoti to kaun aage, bachcha ya cookie?
> 5. koi ek khatam pe ruko, count likho. sheet ke dry run se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: cookie chhoti pade to `i++` bhi
>   **Copy pe:** g = [2], s = [1,2]: cookie 1 chhoti, bachcha bhi aage badha diya. ab cookie 2 kisko milegi? jawab kitna aaya, asli kitna?
> - Pehle likha tha: `s[j] > g[i]`
>   **Copy pe:** g = [2], s = [2]: `2 > 2` kya bola? bhookh 2, cookie 2, bachcha khush hona chahiye?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - cookie chhoti pade to `i++` bhi  ->  **Sahi:** sirf `j++`, `i` wahi  **Kyun:** bachcha wait kare, uske liye agli badi cookie dhoondhni hai.
> - `s[j] > g[i]`  ->  **Sahi:** `s[j] >= g[i]`  **Kyun:** barabar size bhi bachche ko khush karti.
>
> </details>

**CODE**
```cpp
int findContentChildren(vector<int> &g, vector<int> &s) {
    int n = g.size(), m = s.size(), count = 0, i = 0, j = 0;   // i = bachha, j = cookie
    if (s.size() == 0)
        return 0;                           // cookie hi nahi -> 0
    sort(begin(g), end(g));                 // ★ dono SORT
    sort(begin(s), end(s));
    while (i < n && j < m) {                // koi ek khatam -> ruk
        if (s[j] >= g[i]) {                 // >= : barabar size bhi khush karti
            i++;                            // khush -> dono aage
            j++;
            count++;
        }
        else
            j++;                            // ★ cookie chhoti -> badi dhoondho
    }
    return count;                           // [10,9,8,7], [5,6,7,8] -> 2 (7->7, 8->8)
}
```

**Milte-julte (mann ho to):** LC-881 Boats to Save People · LC-2410 Maximum Matching of Players With Trainers



████████████████████████████████

### ▸ JUMP GAME (LC-55)

**SAWAAL** nums[i] batata hai ki index i se zyada se zyada kitne kadam aage kood sakte ho. Index 0 se shuru karke kya aakhri index tak pahunch sakte ho? true ya false lautao.

- **e.g.** `[2,3,1,1,4] -> true · [3,2,1,0,4] -> false`
- **kyun:** 0->1->4 pahunche · doosre me har raasta index 3 (value 0) pe atakta
- **aur e.g.** `[0] -> true` · `[1,0,1] -> false`

```
[2,3,1,1,4]   index:  0  1  2  3  4
              nums :  2  3  1  1  4
              i+nums: 2  4  3  4      -> index 1 se 4 tak pahunch -> true
[3,2,1,0,4]   index:  0  1  2  3  4
              nums :  3  2  1  0  4
              i+nums: 3  3  3  3      -> sab 3 pe rukte, 4 tak koi nahi -> false
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
>
> **FARTHEST YAAD NA AAYE TO: BRUTE SE SEEDHI** (Arpan, 7-Dec raat)
> - sawaal haan / na maang raha: ya to pahunch sakte ho ya nahi.
> - 2 se main index 1 pe ya index 2 pe kood sakta hoon. choice hai mere paas, to ye recursion hai, ped ban raha.
> - index 0 se chalaunga. index nums.size() tak pahunch gaya to return true, warna recursion call karta jaayega (kood = index + nums[index]).
> - nums[index] == 0: last pe khada to true, nahi to false, kyunki 0 se aage kabhi kood nahi sakta.
> - ped me same index baar-baar aaye to DP me store kar lunga.
> - for loop se bhi: har index se poochho "tu mujhe kahan tak phenk sakta hai", max = max(max, i + nums[i]). max aakhri index tak pahuncha to true, nahi to nahi.
> - [3,2,1,0,4]: max ghoom-phir ke 3 pe hi. i = 4 pe for loop pahuncha hai, max nahi. i max se aage nikal gaya to return false.
> - pattern pehle se dimaag me tha tabhi nikla. DP se seedha for loop invent karna mere liye impossible.
>
> Copy pe likh: nums = [1,0,1] (jawab false). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> maxReach = 0
> for i
>     i > maxReach -> false    update se pehle  ya  baad?    <- index 2 tak koi pahunchta? update pehle kiya to?
>     maxReach = max(maxReach, nums[i]  ya  i + nums[i])     <- [1,1,1]: nums[i] kadam hai ya index?
> return maxReach >= nums.size() - 1
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `max(maxReach, nums[i])`
>   **Copy pe:** [1,1,1]: maxReach me sirf nums[i] daala: 1, 1, 1. index 2 pe pahunche ya nahi, asli me? nums[i] kadam hai ya index?
> - Pehle likha tha: `i > maxReach` check update ke baad
>   **Copy pe:** [1,0,1]: index 2 tak koi pahunchta? update pehle kiya to i = 2 ka 2 + 1 = 3 jud gaya. jawab kya aaya?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `max(maxReach, nums[i])`  ->  **Sahi:** `max(maxReach, i + nums[i])`  **Kyun:** `nums[i]` = kitne kadam (relative), maxReach = index (absolute), isliye `i` jodo.
> - `i > maxReach` check update ke baad  ->  **Sahi:** update se PEHLE  **Kyun:** jis index tak pahunche hi nahi, uska jump bhi gin liya jaata.
>
> </details>

**CODE**
```cpp
bool canJump(vector<int> &nums) {  // nums[i] = us index se max kitna kood sakte. last tak pahunche?
    int maxReach = 0;                       // ab tak sabse DOOR kahan tak pahunch sakte (0 se)
    for (int i = 0; i < nums.size(); i++) {
        if (i > maxReach)
            return false;                   // ★ index i KHUD maxReach se aage = yahan pahunch hi nahi
        maxReach = max(maxReach, i + nums[i]);   // ★ i + nums[i]: nums[i] = kitne STEP (relative), i jodo
                                                 //   ->
    }                                       //   ABSOLUTE index ([2,3,1,1,4]: index 1 -> 1+3 = 4)
    return maxReach >= nums.size() - 1;     // O(n), koi DP nahi. [2,3,1,1,4] -> true
}
// cookies se FARAK: wahan sort + 2-pointer; yahan sort nahi, ek scan me farthest-reach (greedy ke 2
//   rang)
```

**Milte-julte (mann ho to):** LC-1306 Jump Game III · LC-1871 Jump Game VII



████████████████████████████████

### ▸ JUMP GAME II (LC-45)

**SAWAAL** nums[i] batata hai ki index i se zyada se zyada kitne kadam aage kood sakte ho. Index 0 se aakhri index tak KAM SE KAM kitni chhalaang lagti hai? (pahunchna pakka hai.)

- **e.g.** `[2,3,1,1,4] -> 2` (copy wala: `[2,3,1,4,1,1,1,2] -> 3`)
- **kyun:** 0 se 1 pe, 1 se seedha 4 (last) pe = 2 chhalaang
- **aur e.g.** `[2,3,0,1,4] -> 2` · `[0] -> 0` · `[1,2,3] -> 2`

**Jump game I se farak:** wahan har index pe sirf `maxReach` badhaya. Yahan har `i` pe `jumps++` kiya to har khaana gin jaayega (`[2,3,1,1,4]` pe 4-5, jawab 2). Ek chhalaang = ek RANGE: jitne index ek jump me pahunch sakte, wo sab ek saath.

**DRY RUN (copy wala, tere variable naam):**
```
index :  0  1  2  3  4  5  6  7
nums  :  2  3  1  4  1  1  1  2

jump 1:  l=0 r=0   range [2]      farthest = 0+2 = 2             -> l = r+1 = 1, r = 2
jump 2:  l=1 r=2   range [3,1]    farthest = max(1+3, 2+1) = 4   -> l = 3, r = 4
jump 3:  l=3 r=4   range [4,1]    farthest = max(3+4, 4+1) = 7   -> l = 5, r = 7
r = 7 = n-1  ->  ruko, jumps = 3

index:   0 | 1  2 | 3  4 | 5  6  7
         [ ]  [    ] [    ] [       ]
       shuru  jump 1  jump 2  jump 3
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar JUMP GAME ka bhai.
- Jump game me sirf haan / na tha. Yahan ginti chahiye: har index pe jumps++ kiya to kya ginega?
- copy pe [2,3,1,1,4] chala: pehli chhalaang me kaun-kaun se index pahunch me aaye? doosri chhalaang kahan se kahan tak?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. sheet wala input: [2,3,1,4,1,1,1,2]. index aur nums likho. har index pe chhalaang gino to kitna aata?
> 2. shuru ki range likho (l, r), jumps 0.
> 3. range ke har index se sabse door kahan pahunche, nikaalo.
> 4. agli range kahan se shuru, kahan khatam? jumps ka kya?
> 5. kab ruko: r kahan pahunche? range ke dabbe banao, sheet ke DRY RUN se milao. dekh.

**CODE**
```cpp
int jump(vector<int> &nums) {           // kam se kam kitni chhalaang me last index
    int l = 0, r = 0, jumps = 0;            // [l, r] = abhi ki range (ek jump me jahan tak pahunche)
    while (r < nums.size() - 1) {           // ★ r last tak pahuncha to ruko ([0] pe loop chalta hi nahi -> 0)
        int farthest = 0;
        for (int i = l; i <= r; i++) {
            farthest = max(farthest, i + nums[i]);   // is range se sabse door kahan tak (jump game I wala i + nums[i])
        }
        l = r + 1;                          // agli range purani ke theek baad se
        r = farthest;                       //   aur farthest tak
                                            //   e.g. [2,3,1,1,4]  (sahi jawab 2):
                                            //     shuru: l 0, r 0, jumps 0
                                            //     range [0,0]: farthest = 0+2 = 2 -> l 1, r 2, jumps 1
                                            //     range [1,2]: farthest = max(1+3, 2+1) = 4 -> l 3, r 4, jumps 2
                                            //     r 4 = last index -> loop band -> jawab 2
                                            //     sirf r se koodo (r = r + nums[r]): 0 -> 2 -> 3 -> 4 = 3 jumps (GALAT)
        jumps++;                            // ek range = ek chhalaang
    }
    return jumps;                           // [2,3,1,4,1,1,1,2] -> 3. O(n): har index ek hi range me
}
```

**Milte-julte (mann ho to):** LC-1326 Minimum Number of Taps to Open to Water a Garden · LC-1024 Video Stitching



████████████████████████████████

### ▸ NON-OVERLAPPING INTERVALS (LC-435)

**SAWAAL** intervals[] diye hain. Kam se kam kitne interval hatane padenge taaki bache hue koi bhi do interval overlap na karein, wo lautao. Sirf chhoona (ek ka end = doosre ka start) overlap nahi maana jaata.

- **e.g.** `[[1,2],[2,3],[3,4],[1,3]] -> 1`
- **kyun:** [1,3] hatao -> [1,2],[2,3],[3,4] sirf chhoote, overlap nahi
- **aur e.g.** `[[1,2],[1,2],[1,2]] -> 2` · `[[1,2],[2,3]] -> 0`

```
time:    1   2   3   4
[1,2]    |---|
[2,3]        |---|
[3,4]            |---|
[1,3]    |-------|        <- [1,2] aur [2,3] dono se takraata, ise hatao -> 1
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke MERGE INTERVALS ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> time:    1   2   3   4
> [1,2]    |---|
> [2,3]        |---|
> [3,4]            |---|
> [1,3]    |-------|
> ```
>
> Copy pe likh: intervals = [[1,100],[2,3],[3,4]] (jawab 1). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> kam se kam kitne interval hatao ki baaki aapas me na takraayein -> sort, takraav pe jo jaldi KHATAM ho wo rakho
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> sort (start pe)
> start = 0 (rakha hua), end = 1 (agla), count = 0 (kitne hataaye)
> while (end < intervals.size())
>     intervals[start][1]  <  ya  <=  intervals[end][0] ?  -> takraav nahi: start = end, end++
>                                       <- [[1,2],[2,3]]: 2 pe sirf chhoote, takraav maana?
>     warna takraav: count++
>         kise rakhoge: start hi  ya  jiska END chhota (start = end)?   end++
>                                       <- [1,100] rakha to [3,4] bhi takraaya: count kitna aaya?
> return count
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: LINE SWEEP (MEETING ROOMS II) ka "ek saath MAX" = jawab
>   **Copy pe:** [[1,2],[2,3],[3,4],[1,3]] pe khadi line chalao: ek saath max kitne? ab gino kitne hataane se baaki bina takraav bache? dono number same?
> - Pehle likha tha: no-overlap check `<`
>   **Copy pe:** [[1,2],[2,3]]: `2 < 2` kya bola? takraav maana to count 1. sawaal sirf chhoone ko takraav maanta?
> - Pehle likha tha: overlap pe blindly `start` wala rakha
>   **Copy pe:** [[1,100],[2,3],[3,4]]: takraav pe [1,100] rakha, [2,3] hataya. ab [3,4] bhi [1,100] se takraaya, count kitna? kaunsa rakhte to ek hi hatana padta?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - LINE SWEEP (MEETING ROOMS II) ka "ek saath MAX" = jawab  ->  **Sahi:** greedy: sort, overlap pe `count++`  **Kyun:** sawaal "kitne HATAO" hai, "ek saath kitne" nahi: `[[1,2],[2,3],[3,4],[1,3]]` pe ek saath max 2, par hatana sirf 1.
> - no-overlap check `<`  ->  **Sahi:** `intervals[start][1] <= intervals[end][0]`  **Kyun:** sirf chhoona overlap nahi; `<` se `[[1,2],[2,3]]` pe 1 aata, sahi 0.
> - overlap pe blindly `start` wala rakha  ->  **Sahi:** end compare, chhote END wala rakho  **Kyun:** `[[1,100],[2,3],[3,4]]` pe 2 aata, sahi 1.
> - Doosra raasta: seedha END pe sort karo, tab pehla wala hamesha chhote END wala hota, wo `if` lagta hi nahi. Dono sahi.
>
> </details>

**CODE**
```cpp
int eraseOverlapIntervals(vector<vector<int>> intervals) {   // MIN kitne HATAO ki overlap na bache
    sort(begin(intervals), end(intervals)); // default sort (start pe)
    int start = 0, end = 1, count = 0;      // start = rakha hua, end = candidate
    while (end < intervals.size()) {
        // ★ <= (< nahi): sirf CHHOONA overlap nahi. [[1,2],[2,3]] pe < se 1 removal (sahi 0)
        if (intervals[start][1] <= intervals[end][0]) {   // NO overlap
            start = end;                    // candidate safe, rakho
            end++;
        }
        else {                              // OVERLAP
            count++;                        // ek to hatana hi
            if (intervals[start][1] > intervals[end][1])
                start = end;                // ★ chhota-END wala rakho: aage zyada jagah -> zyada fit
            end++;                          // agla candidate
        }
    }
    return count;                           // removals. O(n log n)
}
// EDGE: overlap pe BLINDLY start rakhna GALAT -> [[1,100],[2,3],[3,4]] pe 2 aata (sahi 1). end-compare
//   zaroori.
//   (alt: END pe sort -> pehla wala hamesha chhota-end -> ye if gayab)
```

**Milte-julte (mann ho to):** LC-452 Minimum Number of Arrows to Burst Balloons · LC-646 Maximum Length of Pair Chain



████████████████████████████████

### ▸ GAS STATION (LC-134)

**SAWAAL** N petrol pump gol ghere me hain. gas[i] = pump i pe milne wala petrol, cost[i] = pump i se agle pump tak ka kharcha. Kis pump se shuru karke poora chakkar laga sakte ho, wo index lautao. Na laga sako to -1.

- **e.g.** `gas=[1,2,3,4,5], cost=[3,4,5,1,2] -> 3`
- **kyun:** index 3 se tank 3, 6, 4, 2, 0 -> kabhi minus nahi, chakkar poora
- **aur e.g.** `gas=[2,3,4], cost=[3,4,3] -> -1` · `gas=[5,1,2,3,4], cost=[4,4,1,5,1] -> 4`

**DRY-RUN**
```
gas=[1,2,3,4,5]  cost=[3,4,5,1,2]
   meriGaddiKaTank = tank (abhi wale start se) · kyeNegativeHua = total (poore chakkar ka)
   idx:   p0  p1  p2  p3  p4
   net:   -2  -2  -2  +3  +3
   p0: meriGaddiKaTank -2 < 0 -> meriGaddiKaTank = 0, index = 1 -> kyeNegativeHua -2
   p1: meriGaddiKaTank -2 < 0 -> meriGaddiKaTank = 0, index = 2 -> kyeNegativeHua -4
   p2: meriGaddiKaTank -2 < 0 -> meriGaddiKaTank = 0, index = 3 -> kyeNegativeHua -6
   p3: meriGaddiKaTank +3 -> kyeNegativeHua -3
   p4: meriGaddiKaTank +6 -> kyeNegativeHua 0
   kyeNegativeHua 0 >= 0 -> return index = 3
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. sheet wala input: gas = [1,2,3,4,5], cost = [3,4,5,1,2]. har pump ka net likho.
> 2. start index 0, tank 0. aur kya jaanna padega ki chakkar kisi bhi start se ho sakta ya bilkul nahi? kitne jod rakhoge, khud soch.
> 3. har pump pe jo-jo jod rakhe, sab me net jodo.
> 4. tank minus hua: is start se yahan tak koi beech ka start bachaata? naya start kaunsa, tank kitna?
> 5. jo jod tune chakkar ke liye rakha, wo kabhi reset hota? ant me wo minus nikla to kya matlab?
> 6. sheet ke DRY-RUN (p0..p4) se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: reset pe `index = i`
>   **Copy pe:** gas = [1,3], cost = [2,1]: p0 pe tank minus. start index = 0 hi rakha, par 0 se to abhi fail hua! naya start kaunsa?
> - Pehle likha tha: `total` bhi reset
>   **Copy pe:** gas = [1,1], cost = [2,2]: net -1, -1. total bhi reset kiya to ant me total kya aaya? chakkar possible tha? kya lautaya?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - reset pe `index = i`  ->  **Sahi:** `index = i + 1`  **Kyun:** s..i ke beech kahin se bhi shuru karo, i paar nahi hota.
> - `total` bhi reset  ->  **Sahi:** `total` kabhi reset nahi  **Kyun:** wahi bataata poora chakkar possible hai ya nahi.
>
> </details>

**CODE**
```cpp
int canCompleteCircuit(vector<int> &gas, vector<int> &cost) {
    int n = gas.size();
    int index = 0, meriGaddiKaTank = 0, kyeNegativeHua = 0;  // 0: pehle pump ko start maano, tank khaali
    for (int i = 0; i < n; i++) {
        meriGaddiKaTank += gas[i] - cost[i];   // abhi wale start se tank -> doobe to reset ("start
                                               //   kahan")
        kyeNegativeHua += gas[i] - cost[i];  // poore circle ka total, KABHI reset nahi ("possible hai?")
        if (meriGaddiKaTank < 0) {          // is start se pump i+1 tak nahi pahunche
            meriGaddiKaTank = 0;            // naya start, khaali tank
            index = i + 1;                  // ★ AGLE pump pe khiska do: s..i ke beech se shuru karke bhi
        }  //   i paar nahi hota (beech ka tank >= 0 tha, uske bina aur kam)
    }
    return kyeNegativeHua < 0 ? -1 : index;  // ★ total kam -> -1; warna LAST reset index
}
// gas=[1,2,3,4,5] cost=[3,4,5,1,2]: net -2 -2 -2 +3 +3 -> p0,p1,p2 pe reset, total 0 -> index 3
// cookies / jump / interval se FARAK: sort NAHI. circular + 2 accumulator (possible? + start kahan)
```

**Milte-julte (mann ho to):** LC-53 Maximum Subarray (wahi minus pe reset)



████████████████████████████████

### ▸ TASK SCHEDULER (LC-621)

**SAWAAL** tasks me kaam diye hain (har akshar ek kaam, har kaam 1 unit time). Ek hi kaam dobara karne se pehle beech me kam se kam n unit ka gap chahiye (khaali baith sakte ho). Saare kaam khatam karne me kam se kam kitna kul time lagega (khaali time bhi milake), wo lautao.

- **e.g.** `[A,A,A,B,B,B], n=2 -> 8`
- **kyun:** A B idle A B idle A B = 8 unit
- **aur e.g.** `[A,C,A,B,D,B], n=1 -> 6` · `[A,A,A,B,B,B], n=3 -> 10`

### DRY-RUN

```
tasks=[A,A,A,B,B,B], n=2
   freq: A=3, B=3 -> maxFreq=3 (A frame banega)
   gadde = 3-1 = 2                 // A _ _ A _ _ A  -> 2 gaps
   idleSlotes = n*gadde = 2*2 = 4   // 4 khali slots (_ _ _ _)
   B se bharo: min(3,2) = 2 -> idleSlotes = 4-2 = 2
   B har gap me 1 -> 2 slot bhare; 3rd B last column me A ke saath
   idleSlotes = 2 > 0 -> tasks.size() + idleSlotes = 6 + 2 = 8
   picture:  A B idle A B idle A B    // 2 idle bache = wahi idleSlotes
```

### TERMS: slot vs gadda (SAHI / GALAT tasveer)

```
   TERMS (mix mat kar — yahi confuse hua tha):
      _     = ek SLOT (ek unit time)
      _ _   = ek GADDA (do A ke BEECH ka poora gap) = n slots  (n=2 -> gadda me 2 slot)
      gadde = KITNE gadde/gap = maxFreq-1   (A _ _ A _ _ A  -> 2 gadde)
      total idle slots = gadde x n = 2 x 2 = 4     (gadda alag, slot alag!)
   SAHI :  A _ _ A _ _ A         (3 A -> gadde sirf BEECH me -> 2 = maxFreq-1)
   GALAT:  A _ _ A _ _ A _ _     (aakhri A ke baad gadda NAHI)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: tasks = [A,A], n = 2 (jawab 4). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp(26) me freq gino
> sort(mp)  ->  maxFreq = mp[25]               <- sort ke baad sabse zyada kahan baitha?
> gadde = maxFreq  ya  maxFreq - 1             <- A _ _ A: aakhri A ke baad gadda chahiye?
> idleSlotes = n * gadde
> i = 24 se 0 tak: idleSlotes -= min(mp[i], gadde)   <- 25 kyun chhoda? ek gadde me ek task kitni baar?
> return tasks.size() + idleSlotes  ya  (idleSlotes <= 0 pe sirf tasks.size())
>                                              <- [A,A,B,B,C,C], n = 1: idleSlotes minus gaya to?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `gadde = maxFreq` (`n * maxFreq`)
>   **Copy pe:** [A,A], n = 2: A _ _ A banao. aakhri A ke baad koi gadda chahiye? kitne gadde hain? formula ne kitna diya, tasveer ki lambai kitni?
> - Pehle likha tha: idle negative pe bhi `size + idle`
>   **Copy pe:** [A,A,B,B,C,C], n = 1: A _ A, idle 1, B aur C ghataye to idle kitna? size + idle = 5, 6 kaam 5 time me ho gaye?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `gadde = maxFreq` (`n * maxFreq`)  ->  **Sahi:** `gadde = maxFreq - 1`  **Kyun:** gap sirf BEECH me (A _ _ A _ _ A); aakhri A ke baad koi agla A nahi, cooldown kisi ko nahi rokta, to idle bhi nahi.
> - idle negative pe bhi `size + idle`  ->  **Sahi:** `idle > 0` tabhi `size + idle`, warna sirf `size`  **Kyun:** `[A3,B3,C3,D2,E2]` n=3 pe idle -2 aata = saare gap bhar gaye, jawab 13 (length).
>
> </details>

**CODE**
```cpp
int leastInterval(vector<char> &tasks, int n) {
    vector<int> mp(26);
    for (int i = 0; i < tasks.size(); i++)
        mp[tasks[i] - 'A']++;               // freq count (26-size)
    sort(begin(mp), end(mp));               // ascending: sabse badi freq aakhri index 25 pe
    int maxFreq = mp[25];
    int gadde = maxFreq - 1;  // ★ gaps sirf BEECH me: A _ _ A _ _ A (3 A -> 2). aakhri A ke baad
                                            // koi agla A nahi -> cooldown kisi ko nahi rokta (maxFreq
                                            //   NAHI)
    int idleSlotes = n * gadde;             // har gadde me n slot. gadda (gap) alag, slot (1 unit) alag
                                            //   e.g. [A,A,A,B,B,B] n=2:  A [_ _] A [_ _] A   -> gadde = 2, idle = 2 * 2 = 4
    for (int i = 24; i >= 0; i--)           // 24 se: 25 = maxFreq khud, use chhodo
        idleSlotes -= min(mp[i], gadde);  // ★ ek task har gadde me SIRF EK copy (2 = apna cooldown toota)
                                            //   -> max gadde slots bhar sakta; kam copies -> utne hi
                                            //   e.g. B (3 copy) aaya:  A [B _] A [B _] A   -> gadde sirf 2, B bhare min(3,2) = 2, idle 4 - 2 = 2
                                            //        teesra B gadde me nahi ghusa, aakhri A ke baad:  A B _ A B _ A B  = 6 + 2 = 8
    if (idleSlotes > 0)
        return tasks.size() + idleSlotes;   // kuch gap sach me KHAALI -> length + idle
    return tasks.size();                    // ★ <= 0: saare gap bhar gaye -> LENGTH wins
}
// [A,A,A,B,B,B] n=2: gadde 2, idle 4, B bhare min(3,2)=2 -> idle 2 -> 6+2 = 8  (A B idle A B idle A B)
// length-wins: [A3,B3,C3,D2,E2] n=3 -> idle -2 -> 13
// alt: max-heap by freq + cooldown-queue (jab "actual schedule" poochein)
```

**Milte-julte (mann ho to):** LC-767 Reorganize String · LC-358 Rearrange String k Distance Apart



████████████████████████████████

### ▸ PARTITION LABELS (LC-763)

**SAWAAL** String s (a-z). Jitne zyada tukde ho sakein utne kaato, shart: har akshar sirf EK tukde me aaye. Har tukde ki lambai lautao, kram me.

- **e.g.** `"ababcbacadefegdehijhklij" -> [9,7,8] · "eccbbbbdec" -> [10] · "abac" -> [3,1]`
- **kyun:** "ababcbaca" | "defegde" | "hijhklij" (a, b, c sirf pehle me) · e shuru me bhi aakhir me bhi -> poori ek

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar JUMP GAME II ka bhai (Arpan 10-Dec ne khud pakda: "is range me kitna door ja sakte, wahi chaal").
- Jump Game II me ek pahunch (end) rakhi aur chalte-chalte use aage khincha. Yahan end kis cheez se khinchega?
- wahan end pe pahunche to ek chhalaang gini. Yahan end pe pahunche to kya gina / kaata? copy pe "ababcc" chala.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. sheet wala input: s = "ababcc". index aur s likho. pehla 'a' jis tukde me hai, wo tukda kam se kam kahan tak khinchega taaki a kisi aur tukde me na jaaye? har akshar ke baare me kya pehle se pata ho to ye turant bata do?
> 2. pehla tukda kam se kam kahan tak jaayega?
> 3. tukde ke andar chalte hue koi akshar mila jiska aakhri aur aage: tukde ka end?
> 4. end pe pahunche to tukda kitna lamba, agla kahan se?
> 5. dohrao, ans likho. sheet ke DRY RUN se milao. dekh.
> 6. ★ Jaal: end ko max kyun, seedha end = mp[s[j]] kyun nahi? s = "abca" (sahi [4]) pe BINA max chala: j = 1 pe b ka aakhri kahan? end kitna bana, tukda kahan kat gaya? dekh.

**CODE**
```cpp
vector<int> partitionLabels(string s) {
    int n = s.size();
    // sabki last occurrence store karlo, bas; har char ka last dekh ke end update karo, size nikal lo
    vector<int> mp(26, -1);
    for (int i = 0; i < n; i++) {
        int index = s[i] - 'a';
        mp[index] = i;
    }
    vector<int> ans;
    int i = 0;
    while (i < n) {
        int end = mp[s[i] - 'a'];
        int j = i;
        while (j < end) {
            end = max(end, mp[s[j] - 'a']);   // beech ka har akshar apna last laata, end aage khisakta
            j++;
        }
        ans.push_back(j - i + 1);
        i = j + 1;
    }
    return ans;
}
```

**DRY RUN: "ababcc"**
```
index:   0 1 2 3 4 5
s:       a b a b c c

mp banana (har akshar ka AAKHRI index, aage wala purane ko overwrite karta):
  a: i=0 -> mp[a]=0 · i=2 -> mp[a]=2 -> a=2
  b: i=1 -> mp[b]=1 · i=3 -> mp[b]=3 -> b=3
  c: i=4 -> mp[c]=4 · i=5 -> mp[c]=5 -> c=5
  ant me:  a=2  b=3  c=5

tukda 1: i=0, end = mp[a] = 2
  j=0 (a):  0 < 2 -> end = max(2, mp[a]=2) = 2
  j=1 (b):  1 < 2 -> end = max(2, mp[b]=3) = 3     <- b beech me aaya, uska aakhri 3 pe, end khiska
  j=2 (a):  2 < 3 -> end = max(3, mp[a]=2) = 3
  j=3:      3 < 3 nahi -> ruko
  lambai = j - i + 1 = 3 - 0 + 1 = 4   ("abab"),  i = 4

tukda 2: i=4, end = mp[c] = 5
  j=4 (c):  4 < 5 -> end = max(5, 5) = 5
  j=5:      5 < 5 nahi -> ruko
  lambai = 5 - 4 + 1 = 2   ("cc"),  i = 6 -> khatam

ans = [4, 2]
```

**Milte-julte (mann ho to):** LC-56 Merge Intervals
