## PATTERN 6 — STACK


> [!IMPORTANT]
> **BROAD IDEA:** stack = LIFO. "kholo push, band karo pop-match" · ya MONOTONIC (next-greater/smaller).

> [!IMPORTANT]
> **DISHA (NEXT / PREV me loop kidhar se):**
>
> NEXT  (smaller / greater)  ->  loop 0 se n-1
>
> PREV  (smaller / greater)  ->  loop n-1 se 0
>
> Arpan (9-Nov raat): "previous ko yaad karne ki zaroorat hi nahi. PREVIOUS = peeche se chalna, to loop ulta (n-1 se 0).
> NEXT = aage ka, to 0 se. Bas ye yaad rakho."

sign (< ya >) copy-pen pe ek dry run me pakad aata ("chhota aaya to kise pop?").

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Loop kis taraf se chale: nums = [3,1], har number ka NEXT smaller chahiye. do khambe bana, ek baar baaye se aur ek baar daaye se dabba chala (shart wahi), dry run kar: dono disha me 3 ka jawab kya aaya? kaunsi disha me 3 ko uske AAGE wala mila? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> disha galat = dry run bhi ulta ghoomta (histogram REDO_2, 38 min yahin).
>
> </details>

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Dabbe me value rakho ya index: temps = [70,71], daily temperatures jaisa (kitne din baad garam). dabbe me sirf 70 (value) likh ke dry run kar: 71 aaya, ans me kis din ki jagah likhoge aur kitne din baad kaise nikaaloge? ab dabbe me din ka number (index) likh ke dobara chala. dekh kis se doori nikli.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ★ EDGE (monotonic stack): stack me INDEX rakho, value nahi (DOORI chahiye: i - st.top()).
>
> </details>

**★ MILTE-JULTE** (histogram vs container / trapping): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE A dekh.

**★ YAHAN NAHI MILEGI:** generate parentheses   ->  PATTERN 16 (BACKTRACKING)
valid-parentheses CHECK karta hai (stack) · generate BANATA hai (choose/un-choose)

#### ── FAMILY: MONOTONIC stack (INDEX stack, curr vs top compare -> pop + us index ka ans) ──

### SKELETON (ek hi, 3 cheez badalti)

```
     // ek hi skeleton, sirf 3 cheez badalti:
     // (1) cmp: `<` = GREATER dhoondh rahe, `>` = SMALLER (ulta lagta: top ko jab curr hara de)
     // (2) ans me kya: VALUE (next greater / smaller) · DISTANCE i - top (daily temp) · INDEX (histogram)
     // (3) disha: next = 0..n-1 · prev = n-1..0 (loop ulta) · circular = 2n loop, i % n
```

**KAB:** brackets match · "har element ka agla / pichhla bada ya chhota" · span · histogram



████████████████████████████████

### ▸ NEXT GREATER ELEMENT

**SAWAAL** Ek array diya hai. Har number ke liye uske daayi taraf jo pehla usse bada number hai, wo lautao. Koi bada na mile to -1.

- **e.g.** `[2,1,2,4,3] -> [4,2,4,-1,-1]`
- **kyun:** 2 ke aage pehla bada 4 · 1 ke aage 2 · 2 ke aage 4 · 4 aur 3 ke aage koi bada nahi -> -1
- **aur e.g.** `[1,3,2,4] -> [3,4,4,-1]` · `[5,4,3] -> [-1,-1,-1]`

```
2   1   2   4   3
2 ----------> 4         (1 chhota, 2 barabar = bada nahi, aage chalo)
    1 -> 2
        2 -> 4
            4 -> -1     (aage sirf 3, chhota)
                3 -> -1 (aakhri)
```

```
dabba me INDEX:value  ·  (nikla)=uska jawab

                        (1:1)=2   (2:2)=4
                           ^      (0:2)=4
                |1:1|    |2:2|       ^      |4:3|
        |0:2|   |0:2|    |0:2|     |3:4|    |3:4|
        '---'   '---'    '---'     '---'    '---'
daala :  +0:2    +1:1     +2:2      +3:4     +4:3

bache (3:4, 4:3) = koi bada nahi -> -1  ·  ans = [4, 2, 4, -1, -1]
```

### DRY-RUN [2,1,2,4,3]

```
DRY-RUN [2,1,2,4,3]:
  i0(2): push            st=[0]
  i1(1): 2<1? no; push   st=[0,1]
  i2(2): 1<2 ans[1]=2 pop; 2<2? no; push  st=[0,2]
  i3(4): 2<4 ans[2]=4; 2<4 ans[0]=4; push st=[3]
  i4(3): 4<3? no; push   st=[3,4]
  => ans=[4,2,4,-1,-1]
```

**FAMILY:** monotonic-stack ka BASE. Next-Smaller / Prev-Smaller = isi ka DELTA (neeche).

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [2,1,2,4,3] pe 2 aaya: jawab abhi pata? nahi to kahan rakhoge? 1 aaya: kya hua? i = 2 pe 2 aaya: rakhe huon me kiska jawab mila, kis KRAM me nikaala? ye kram kaun rakhta hai?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (Arpan, 5-Dec): [2,1,2,4,3] pe index aage bhaagta, jinka jawab abhi nahi mila (pehle 2, phir 1) unhe kahin RAKHNA padega. i = 2 pe 2 aaya to sabse pehle 1 ka jawab mila = jo ABHI daala wahi pehle chahiye = stack. (Pattern pehle se dimaag me tha isliye seedha stack pe kooda; kabhi kiya hi na ho to array / deque pe bhatakte.)
>
> </details>
>
> **COPY PE DRY RUN** · nums = [2,1,2,4,3] (sheet band, copy khol, pen utha)
> 1. ans kis default se bharoge, stack me value rakhoge ya index, loop kis taraf se: khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | nums[i] | pop kaun? (topp) | ans[topp] | stack (upar se, push ke baad)
> --+---------+------------------+-----------+------------------------------
>   |         |                  |           |
>   |         |                  |           |
> ```
>
> 3. Table me i = 2 dekh: purana 2, naya 2. `<` ki jagah `<=` hota to ans[0] kya banta? 2 ke daaye pehla bada kaun hai?
> 4. Loop khatam hone pe stack me bache index ka ans kya? Poora ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `nums[st.top()] <= nums[i]` · seedha `st.top()` (khaali pe crash) · pop ke baad `st.top()` padha · loop `n-1` se `0` (PREV ban jaata) · `push(i)` while se pehle

**CODE**
```cpp
vector<int> nextGreater(vector<int> &nums) {
    vector<int> ans(nums.size(), -1);       // -1 init: daaye bada na mile wo -1 hi rahe
    stack<int> st;                          // ★ INDEX rakho: ans[topp] me likhne ko position chahiye
    for (int i = 0; i < nums.size(); i++) { // left->right: daaye wala bada aage aayega
        while (!st.empty() && nums[st.top()] < nums[i]) {   // ★ !empty pehle (warna top() crash)
            int topp = st.top();            // < : curr BADA -> top ko jawab mila. ★ <= nahi: [2,2] pe ans[0]=2, sahi -1
            st.pop();                       // top pehle bachao: pop ke baad top() badal jaata
            ans[topp] = nums[i];
        }
        st.push(i);                         // ★ while ke BAAD push: curr ab apne jawab ka intezaar kare
    }
    return ans;                             // stack me bache = koi bada nahi = -1 (init)
}
```

**Milte-julte (mann ho to):** LC-496 Next Greater Element I



████████████████████████████████

### ▸ DAILY TEMPERATURES (LC-739)

**SAWAAL** temps[] me har din ka taapmaan diya hai. Har din ke liye batao ki kitne din baad pehla usse garam din aata hai. Garam din kabhi na aaye to 0.

- **e.g.** `[73,74,75,71,69,72,76,73] -> [1,1,4,2,1,1,0,0]`
- **kyun:** 75 (din 2) ke baad pehla zyada 76 din 6 pe -> 6-2 = 4 · 76 ke baad koi zyada nahi -> 0
- **aur e.g.** `[30,40,50,60] -> [1,1,1,0]` · `[30,60,90] -> [1,1,0]`

```
dabba me INDEX:temp  ·  (nikla)=kitne din baad (i - tp)

                 (0:73)=1   (1:74)=1
                    ^          ^       |3:71|
        |0:73|    |1:74|     |2:75|    |2:75|
        '----'    '----'     '----'    '----'
daala : +0:73     +1:74      +2:75     +3:71

                 (4:69)=1
                 (3:71)=2   (5:72)=1
        |4:69|      ^       (2:75)=4
        |3:71|    |5:72|       ^       |7:73|
        |2:75|    |2:75|     |6:76|    |6:76|
        '----'    '----'     '----'    '----'
daala : +4:69     +5:72      +6:76     +7:73

bache (6:76, 7:73) -> 0  ·  ans = [1, 1, 4, 2, 1, 1, 0, 0]
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT GREATER ka bhai.
- Next greater me pop karte waqt ans me bade wale ki VALUE likhi thi. Yahan sawaal kya maangta hai, aur wo nikaalne ke liye haath me kya hona chahiye?
- copy pe [73,74,75] chala: 74 aaya to 73 ka jawab kya likhoge, aur wo ginti kis se banayi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · temps = [73,74,75,71,69,72,76,73] (sheet band, copy khol, pen utha)
> 1. ans kis default se bharoge (garam din na aaye to sawaal kya maangta), stack me kya rakhoge: khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | temps[i] | pop tp | ans[tp] = ? | stack (upar se, push ke baad)
> --+----------+--------+-------------+------------------------------
>   |          |        |             |
>   |          |        |             |
> ```
>
> 3. i = 6 (76) pe tp = 2 pop hua: ans[tp] me temps[i] likhta to kya jaata? Sawaal kya maangta, din ya garmi?
> 4. Loop khatam hone pe poora ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `ans(n, -1)` · `temps[st.top()] <= temps[i]` (barabar garam nahi)

**CODE**
```cpp
vector<int> dailyTemperatures(vector<int> &temps) {
    int n = temps.size();
    vector<int> ans(n, 0);                  // 0 init (-1 nahi): garam din na mile to 0
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && temps[st.top()] < temps[i]) {   // < strict: barabar = garam nahi
            int tp = st.top();
            st.pop();
            ans[tp] = i - tp;               // ★ VALUE nahi, DISTANCE (kitne din baad)
        }
        st.push(i);
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-1019 Next Greater Node In Linked List



████████████████████████████████

### ▸ NEXT GREATER ELEMENT II (LC-503)

**SAWAAL** Ek gol (circular) array diya hai, matlab aakhri number ke baad phir pehla number aata hai. Har number ka agla bada number lautao, na mile to -1.

- **e.g.** `[1,2,3,4,3] -> [2,3,4,-1,4]`
- **kyun:** aakhri 3 ke aage kuch nahi, ghoom ke shuru me 1,2,3,4 -> pehla bada 4 · 4 se bada kahin nahi -> -1
- **aur e.g.** `[5,4,3,2,1] -> [-1,5,5,5,5]` · `[3,3] -> [-1,-1]`

```
1 -> 2 -> 3 -> 4 -> 3 --+
^                       |
+-----------------------+   (aakhri ke baad phir pehla)
aakhri 3: aage kuch nahi -> ghoom ke 1, 2, 3 (bade nahi), 4 -> jawab 4
4: poora gola ghoom liya, isse bada koi nahi -> -1
```

```
dabba me INDEX:value (i % n)  ·  (nikla)=uska jawab

                (0:1)=2   (1:2)=3   (2:3)=4
                   ^         ^         ^      |4:3|
        |0:1|    |1:2|     |2:3|     |3:4|    |3:4|
        '---'    '---'     '---'     '---'    '---'
i :      i=0      i=1       i=2       i=3      i=4
daala :  +0:1     +1:2      +2:3      +3:4     +4:3

                (0:1)=2   (1:2)=3   (2:3)=4
                   ^         ^      (4:3)=4
        |0:1|    |1:2|     |2:3|       ^      |4:3|
        |4:3|    |4:3|     |4:3|     |3:4|    |3:4|
        |3:4|    |3:4|     |3:4|     |3:4|    |3:4|
        '---'    '---'     '---'     '---'    '---'
i :      i=5      i=6       i=7       i=8      i=9
daala :  +0:1     +1:2      +2:3      +3:4     +4:3

ans = [2, 3, 4, -1, 4]  (4 ka jawab kabhi nahi mila -> -1)
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT GREATER ka bhai.
- Next greater me loop ek baar chala aur aakhri wale ka jawab -1 reh gaya. Yahan aakhri ke baad phir pehla aata hai: uska jawab kab milega?
- copy pe [1,2,1] chala: ek chakkar ke baad dabbe me kaun bacha? aage chalate raho to index kaise likhoge ki array ke bahar na jaaye?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · nums = [5,4,3,2,1] (sheet band, copy khol, pen utha)
> 1. ans ka size aur default, loop kitni baar (n ya 2n), stack me kya push karoge: khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | i % n | nums[i % n] | pop tp | ans[tp] | stack (upar se, push ke baad)
> --+-------+-------------+--------+---------+------------------------------
>   |       |             |        |         |
>   |       |             |        |         |
> ```
>
> 3. i = 4 ke baad ruk ke dekh: loop n tak hi hota to ans kya bachta? 4 ka jawab kis i pe mila?
> 4. i = 5 pe stack me `i` (5) push karta, to aage `nums[st.top()]` kaunsa index padhta?
> 5. Loop khatam hone pe ans kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `st.push(i)` (i >= n pe bahar) · `ans` size `2n` · `ans[i] = ...` (jawab top ka) · loop `n` tak

**CODE**
```cpp
vector<int> nextGreaterElements(vector<int> &nums) {   // CIRCULAR: aakhri ka greater shuru me bhi
    if (nums.size() == 0)
        return {};
    int n = nums.size();
    stack<int> st;                          // INDEX (0..n-1) jinka greater abhi nahi mila
    vector<int> ans(n, -1);                 // size n (2n nahi); na mile -> -1
    for (int i = 0; i < 2 * n; i++) {       // ★ 2n: doosre chakkar me aakhri elements ko shuru wale dikhte
        while (!st.empty() && nums[st.top()] < nums[i % n]) {   // i % n = asli index (i 2n tak)
            int tp = st.top();
            st.pop();
            ans[tp] = nums[i % n];          // jawab TOP ka -> ans[tp] (ans[i] nahi)
        }
        st.push(i % n);                     // ★ i % n push, i nahi (i >= n pe index bahar)
    }
    return ans;
}
// [1,2,1]: aakhri 1 (idx 2) pehle chakkar me bacha -> i=4 -> 4%3=1 -> nums[1]=2 -> ans[2]=2. isliye 2n
```

**Milte-julte (mann ho to):** LC-496 Next Greater Element I



████████████████████████████████

### ▸ NEXT SMALLER ELEMENT

**SAWAAL** Ek array diya hai. Har number ke liye uske daayi taraf jo pehla usse chhota (strictly) number hai, wo lautao. Koi na mile to -1.

- **e.g.** `[4,5,2,10,8] -> [2,2,-1,8,-1]`
- **kyun:** 4 aur 5 ke aage pehla chhota 2 · 2 ke aage sab bade -> -1 · 10 ke aage 8 · 8 aakhri -> -1
- **aur e.g.** `[5,3,4,1] -> [3,1,1,-1]` · `[1,2,3] -> [-1,-1,-1]`

```
dabba me INDEX:value  ·  (nikla)=uska jawab

                        (1:5)=2            (3:10)=8
                        (0:4)=2               ^
                |1:5|      ^      |3:10|    |4:8|
        |0:4|   |0:4|    |2:2|    | 2:2|    |2:2|
        '---'   '---'    '---'    '----'    '---'
daala :  +0:4    +1:5     +2:2    +3:10      +4:8

bache (2:2, 4:8) -> -1  ·  ans = [2, 2, -1, 8, -1]
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT GREATER ka bhai.
- Next greater me curr BADA aaya tab top ka jawab mila tha. Yahan chhota dhoondh rahe: top ka jawab kab milega?
- copy pe [4,5,2] chala: 2 aaya to dabbe se kaun-kaun nikle, kis kram me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · nums = [5,3,4,1] (sheet band, copy khol, pen utha)
> 1. NEXT GREATER ka dhaancha: kya wahi rahega, kya badlega (shart, disha, default): khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | nums[i] | pop kaun? (topp) | ans[topp] | stack (upar se, push ke baad)
> --+---------+------------------+-----------+------------------------------
>   |         |                  |           |
>   |         |                  |           |
> ```
>
> 3. [2,2,2] pe `>` ki jagah `>=` se chala: ans kya aaya? Kisi 2 ke daaye usse chhota hai?
> 4. Loop khatam hone pe poora ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `nums[st.top()] >= nums[i]` · loop `n-1` se `0` (PREV smaller ban jaata)

**CODE**
```cpp
vector<int> nextSmaller(vector<int> &nums) {   // = next greater, sirf condition ULTI
    vector<int> ans(nums.size(), -1);
    stack<int> st;
    for (int i = 0; i < nums.size(); i++) {
        while (!st.empty() && nums[st.top()] > nums[i]) {   // ★ > strict (>= nahi): [2,2,2] -> saare -1
            int topp = st.top();
            st.pop();
            ans[topp] = nums[i];
        }
        st.push(i);
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-1475 Final Prices With a Special Discount in a Shop



████████████████████████████████

### ▸ PREVIOUS SMALLER ELEMENT

**SAWAAL** Ek array diya hai. Har number ke liye uske baayi taraf jo pehla usse chhota (strictly) number hai, wo lautao. Koi na mile to -1.

- **e.g.** `[4,5,2,10,8] -> [-1,4,-1,2,2]`
- **kyun:** 4 ke peeche kuch nahi · 5 ke peeche 4 · 2 ke peeche 4,5 bade -> -1 · 10 aur 8 ke peeche pehla chhota 2
- **aur e.g.** `[3,1,2] -> [-1,-1,1]` · `[1,2,3] -> [-1,1,2]`

```
loop ULTA (i = 4 -> 0)  ·  dabba me INDEX:value  ·  (nikla)=uska jawab

                         (3:10)=2           (1:5)=4
                         (4:8)=2               ^
                |3:10|      ^       |1:5|    |0:4|
        |4:8|   | 4:8|    |2:2|     |2:2|    |2:2|
        '---'   '----'    '---'     '---'    '---'
daala :  +4:8   +3:10      +2:2      +1:5     +0:4

bache (2:2, 0:4) -> -1  ·  ans = [-1, 4, -1, 2, 2]
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT SMALLER ka bhai.
- Next smaller me jawab daayein baitha tha. Yahan baayein: shart wahi rakhi to kya badalna padega?
- copy pe [4,5,2] pe dono disha se chala ke dekh: 5 ka baayein wala chhota 4 kis disha me mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · nums = [3,1,2] (sheet band, copy khol, pen utha)
> 1. NEXT SMALLER se kya badlega, shart ya disha? Loop kis i se shuru: khud soch.
> 2. Har i ki ek line bhar, loop ke kram me, jab tak khatam na ho:
>
> ```
> i | nums[i] | pop kaun? (topp) | ans[topp] | stack (upar se, push ke baad)
> --+---------+------------------+-----------+------------------------------
>   |         |                  |           |
>   |         |                  |           |
> ```
>
> 3. Ab loop 0 se chala ke dekh: ans[2] kya aaya? Wo kis sawaal ka jawab bana?
> 4. Loop khatam hone pe poora ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* loop `0` se `n-1` (NEXT ban jaata)

**CODE**
```cpp
vector<int> prevSmaller(vector<int> &nums) {   // = next smaller, sirf LOOP ULTA (condition wahi >)
    vector<int> ans(nums.size(), -1);
    stack<int> st;
    for (int i = nums.size() - 1; i >= 0; i--) {   // ★ right->left: right ka next smaller = left ka prev
        while (!st.empty() && nums[st.top()] > nums[i]) {
            int topp = st.top();
            st.pop();
            ans[topp] = nums[i];
        }
        st.push(i);
    }
    return ans;
}
// prev smaller + next smaller = histogram ka building block
```

**Milte-julte (mann ho to):** LC-907 Sum of Subarray Minimums



████████████████████████████████

### ▸ NEXT SMALLER + PREV GREATER

**SAWAAL** Do function likhne hain (dono VALUE lautayein, na mile to -1, strictly):


```
(A) nextSmaller: har element ke RIGHT me pehla CHHOTA.
  e.g. [4,5,2,10,8] -> [2, 2, -1, 8, -1]
  kyun: 4 ke aage pehla chhota 2 · 5 ke aage 2 · 2 se chhota koi nahi · 10 ke aage 8 · 8 aakhri

(B) prevGreater: har element ke LEFT me pehla BADA.
  e.g. [4,5,2,10,8] -> [-1,-1, 5, -1, 10]
  kyun: 4 ke peeche kuch nahi · 5 ke peeche 4 chhota -> -1 · 2 ke peeche pehla bada 5 · 10 se bada koi nahi · 8 ke peeche 10
```

- **aur e.g.** `[1,3,2] -> NS [-1,2,-1], PG [-1,-1,3]` · `[5,4,3] -> NS [4,3,-1], PG [-1,5,4]`

```
dabba me INDEX:value  ·  (nikla)=uska jawab

(A) nextSmaller, loop 0 -> 4:

                        (1:5)=2            (3:10)=8
                        (0:4)=2               ^
                |1:5|      ^      |3:10|    |4:8|
        |0:4|   |0:4|    |2:2|    | 2:2|    |2:2|
        '---'   '---'    '---'    '----'    '---'
daala :  +0:4    +1:5     +2:2    +3:10      +4:8

ans = [2, 2, -1, 8, -1]

(B) prevGreater, loop 4 -> 0:

                                    (2:2)=5
                (4:8)=10               ^      | 0:4|
                   ^       | 2:2|    | 1:5|   | 1:5|
        |4:8|    |3:10|    |3:10|    |3:10|   |3:10|
        '---'    '----'    '----'    '----'   '----'
daala :  +4:8    +3:10      +2:2      +1:5     +0:4

ans = [-1, -1, 5, -1, 10]
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT SMALLER / PREVIOUS SMALLER ka bhai.
- Upar har sawaal me ek hi cheez badli thi (shart ya disha). Yahan do function: har ek me kaunsi disha aur kaunsi shart?
- copy pe [4,5,2] pe prevGreater chala: 2 ka jawab 5 hai, to 5 dabbe me 2 se pehle aana chahiye ya baad me? loop kis taraf se?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · nums = [1,3,2] (sheet band, copy khol, pen utha)
> 1. Dono function ke liye do cheez tay kar: disha aur shart (chhota ya bada, strict): khud soch.
> 2. Do alag table, nextSmaller ki aur prevGreater ki, har i ki ek line loop ke kram me:
>
> ```
> i | nums[i] | pop tp | ans[tp] | stack (upar se, push ke baad)
> --+---------+--------+---------+------------------------------
>   |         |        |         |
>   |         |        |         |
> ```
>
> 3. prevGreater ko 0 se chala ke dekh: 2 ka jawab kya aaya? 2 ke peeche 3 bada baitha tha, mila?
> 4. Dono ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* disha ulti (NEXT `n-1 -> 0` ya PREV `0 -> n-1`) · `<=` / `>=` (barabar na chhota na bada)

> [!IMPORTANT]
> SMALLER: naya `nums[i]` top se CHHOTA -> `nums[i] < nums[st.top()]`. GREATER: naya top se BADA -> `nums[i] > nums[st.top()]`. Pop karo, `ans[tp] = nums[i]`.

**CODE**
```cpp
vector<int> nextSmaller(vector<int> &nums)
{
    int n = nums.size();
    vector<int> ans(n, -1);
    stack<int> st;
    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && nums[i] < nums[st.top()])
        {
            int tp = st.top();
            st.pop();
            ans[tp] = nums[i];
        }
        st.push(i);
    }
    return ans;
}

vector<int> prevGreater(vector<int> &nums)
{
    int n = nums.size();
    vector<int> ans(n, -1);
    stack<int> st;
    for (int i = n - 1; i >= 0; i--)
    {
        while (!st.empty() && nums[i] > nums[st.top()])
        {
            int tp = st.top();
            st.pop();
            ans[tp] = nums[i];
        }
        st.push(i);
    }
    return ans;
}
// dono 12/12 pehli baar me (9-Nov, histogram ke baad usi din)
```

**Milte-julte (mann ho to):** LC-2104 Sum of Subarray Ranges



████████████████████████████████

### ▸ LARGEST RECTANGLE IN HISTOGRAM (LC-84)

**SAWAAL** heights[] me bars ki unchai di hai, har bar ki chaudai 1 hai. Lagaatar bars pe jo sabse bada rectangle ban sakta hai, uska area lautao.

- **e.g.** `[2,1,5,6,2,3] -> 10`
- **kyun:** bars 5 aur 6 -> height min(5,6)=5 x width 2 = 10, baaki koi bada nahi banta
- **aur e.g.** `[6,2,5,4,5,1,6] -> 12` · `[4,2,0,3,2,5] -> 6` · `[1] -> 1`


```
dabba me INDEX:height  ·  (nikla)=uska INDEX jawab

nextSmaller, loop 0 -> 5 (default n = 6):

                                          (3:6)=4
                                          (2:5)=4
                (0:2)=1           |3:6|      ^      |5:3|
                   ^      |2:5|   |2:5|    |4:2|    |4:2|
        |0:2|    |1:1|    |1:1|   |1:1|    |1:1|    |1:1|
        '---'    '---'    '---'   '---'    '---'    '---'
daala :  +0:2     +1:1     +2:5    +3:6     +4:2     +5:3

bache (1, 4, 5) -> 6  ·  NS = [1, 6, 4, 4, 6, 6]

prevSmaller, loop 5 -> 0 (default -1):

                                  (3:6)=2   (2:5)=1
                (5:3)=4              ^      (4:2)=1
                   ^      |3:6|    |2:5|       ^      |0:2|
        |5:3|    |4:2|    |4:2|    |4:2|     |1:1|    |1:1|
        '---'    '---'    '---'    '---'     '---'    '---'
daala :  +5:3     +4:2     +3:6     +2:5      +1:1     +0:2

bache (1, 0) -> -1  ·  PS = [-1, -1, 1, 2, 1, 4]
max area = bar 2:5 -> 5 * (4 - 1 - 1) = 10
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT SMALLER + PREVIOUS SMALLER ka bhai.
- Upar har number ka agla / pichhla chhota nikaala tha. Ek bar ka rectangle baayein-daayein kahan tak phailta hai, aur wo jagah un dono se kaise judi?
- copy pe [2,1,5,6,2,3] me bar 5 (idx 2) pe khade ho: dono taraf kahan ruke? beech me kitne bar aaye, wo ginti kis se nikalegi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [2,4,2,1] pe har bar ko billboard ki oonchai maano. Bar 1 (oonchai 4) pe khade ho: baayein kahan tak phail sakte, daayein kahan tak? kahan ruke, kyun? har bar pe yahi kar. baar-baar kya dhoondh raha hai? use pehle se rakh lo to kis cheez me rakhoge?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (5-Dec grill): har bar ko billboard ki oonchai maano -> baayein-daayein tab tak phailo jab tak chhota bar na mile -> ye "kahan rukun" har bar pe baar-baar dhoondhna = PS / NS -> inhe store karo = stack.
>
> </details>
>
> **COPY PE DRY RUN** · heights = [4,2,0,3,2,5] (sheet band, copy khol, pen utha)
> 1. Pehle copy pe in bars ki tasveer bana. ns aur ps ka default kya, stack me value ya index, dono loop kis taraf se: khud soch.
> 2. nextSmaller aur prevSmaller ki alag table, har i ki ek line loop ke kram me:
>
> ```
> i | heights[i] | pop tp | ans[tp] = i | stack (upar se, push ke baad)
> --+------------+--------+-------------+------------------------------
>   |            |        |             |
>   |            |        |             |
> ```
>
> 3. Ab har bar pe khade ho:
>
> ```
> i | heights[i] | ps[i] | ns[i] | width | heights[i] * width | ans
> --+------------+-------+-------+-------+--------------------+----
>   |            |       |       |       |                    |
>   |            |       |       |       |                    |
> ```
>
> 4. i = 4 (height 2) pe ps aur ns ke beech kaun-kaun se bar hain, tasveer pe haath se gin. Width me `- 1` na hota to area kitna aata?
> 5. i = 5 pe daayein koi chhota nahi, ns[5] default se aaya. Default -1 hota to width kitni aati?
> 6. Loop khatam hone pe ans kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* stack me VALUE store · nS ka default `-1` · `heights[st.top()] >= heights[i]` (`[3,3,3,3]` pe 3) · width `ns - ps - 1 - 1` · PS ka loop `0 -> n-1` · shart ulti `heights[i] > heights[top]` (next GREATER ban gaya) · "2 ka jawab abhi kahan se laaun, stack to khaali hai?" (default pehle se bhara) · "pop karke bharo" aur "pehle bekaar nikaalo, phir top hi jawab" dono tareeke mila diye

> [!IMPORTANT]
> width = NS-PS-1 KYUN: stopper khud andar NAHI -> bars PS+1 se NS-1 tak -> idx 2 (5): PS = 1, NS = 4 -> bars 2 se 3 tak
> count = (NS-1)-(PS+1)+1 = NS-PS-1 -> (4-1)-(1+1)+1 = 4-1-1 = 2

### nS default `n` kyun (misaal [2,4])

```
     KYUN: -1 aur n = array ke BAHAR ki nakli deewar

           [2,4] -> size 2 -> n = 2   (index 0, 1 andar; index 2 bahar)

           idx:      -1  |  0   1  |  2 (= n)
                   deewar|  2   4  |deewar

           left  me koi chhota nahi  ->  deewar index 0 se PEHLE  ->  pS = -1
           right me koi chhota nahi  ->  deewar aakhri ke BAAD    ->  nS = n

     MISAAL: [2,4]   (dono bar ko right me koi chhota nahi -> nS dono jagah DEFAULT)

       CASE 1: nS default = -1                      GALAT

           idx   :  0    1
           h     :  2    4
           pS    : -1    0
           nS    : -1   -1      <- default -1

           bar0  : -1 - (-1) - 1 = -1   ->  area 2 * -1 = -2
           bar1  : -1 -  0   - 1 = -2   ->  area 4 * -2 = -8
           ans   = -2                     (sahi 4)
           wajah : right ki deewar LEFT me rakh di -> width minus

       CASE 2: nS default = n = 2                   SAHI

           idx   :  0    1
           h     :  2    4
           pS    : -1    0
           nS    :  2    2      <- default n (size)

           bar0  :  2 - (-1) - 1 = 2    ->  area 2 * 2 = 4   (dono bar, height 2)
           bar1  :  2 -  0   - 1 = 1    ->  area 4 * 1 = 4   (sirf bar1)
           ans   = 4
           wajah : right ki deewar RIGHT me bahar -> width sahi

       CASE 3: nS default = n-1 = 1                 GALAT

           bar0  :  1 - (-1) - 1 = 1    ->  area 2 * 1 = 2   (bar1 chhoot gaya)
           bar1  :  1 -  0   - 1 = 0    ->  area 4 * 0 = 0
           ans   = 2                     (sahi 4)
           wajah : deewar aakhri bar ke UPAR rakh di, uske BAAD nahi

     FAYDA: NS - PS - 1 kinare wale bar pe bhi sahi, alag if-else nahi.
```

### DRY-RUN

```
DRY-RUN (h=[2,1,5,6,2,3]):
     6 |            ##
       |        +------+
     5 |        |## ##|
     4 |        |## ##|
     3 |        |## ##|      ##
     2 |  ##    |## ##|  ##  ##
     1 |  ## ## |## ##|  ##  ##
       +--------+------+--------
    idx:  0  1    2 3    4   5

    ANSWER (dash-box) = height 5 x width 2 = 10  (sabse bada)
      i3 ka h=6 ka 6th block box ke UPAR (rectangle sirf 5 tall).

    idx  :  0   1   2   3   4   5
    h    :  2   1   5   6   2   3
    PS   : -1  -1   1   2   1   4
    NS   :  1   6   4   4   6   6
    width:  1   6   2   1   4   1
    area :  2   6 [10]  6   8   3   -> MAX 10
    unchai 5 wala bar (idx 2): PS = idx 1, NS = idx 4 -> beech me idx 2, 3 -> width 2 -> 5 x 2 = 10
```

**FAMILY:** next-GREATER se NAHI (rectangle bade bar ko andar leta, CHHOTE pe rukta).
        2D bhai = MAXIMAL RECTANGLE (har row = histogram, isi ko call).

### PS ko 0 se chalaya to? (Arpan ne 9-Nov raat khud chala ke dekha)

```
PS ko 0 se, shart ulti (heights[i] > heights[top]),  h = [2,1,5,6,2,3]:
  i0 (2): push                    stack [0]
  i1 (1): 1 > 2? nahi             stack [0, 1]
  i2 (5): 5 > 1 -> pop 1, ans[1] = 2
          5 > 2 -> pop 0, ans[0] = 2     <- while dobara chala, 0 bhi kat gaya
  ans[0] = 2, ans[1] = 2   (sahi: -1, -1)
```

### copy-pen [2,1,5,6,2,3], NS

```
  copy-pen [2,1,5,6,2,3], NS:
    i0(2): line khaali -> 2 line me
    i1(1): 1 < 2 -> 2 ka NS = 1, pop; 1 line me
    i2(5), i3(6): bade -> line me
    i4(2): 2 < 6 -> 6 ka NS = 4; 2 < 5 -> 5 ka NS = 4; 2 line me
    i5(3): line me.  bache index (1, 4, 5) -> NS = n = 6
    NS = [1, 6, 4, 4, 6, 6]
```

**CODE**
```cpp
vector<int> nextSmaller(vector<int> &heights) {
    int n = heights.size();
    stack<int> st;
    vector<int> ans(n, n);                  // ★ default n (-1 NAHI): right ki bahar deewar
    for (int i = 0; i < n; i++) {
        while (!st.empty() && heights[st.top()] > heights[i]) {   // ★ > strict: [3,3,3,3] >= -> 3, > -> 12
                                                                  //   (3 tabhi jab NS aur PS DONO me >= ho; sirf ek me >= ho to bhi 12)
            int tp = st.top();
            st.pop();
            ans[tp] = i;                    // INDEX store, value nahi: width index se banti
        }
        st.push(i);
    }
    return ans;
}

vector<int> prevSmaller(vector<int> &heights) {
    int n = heights.size();
    stack<int> st;
    vector<int> ans(n, -1);                 // default -1: left ki bahar deewar (index 0 se pehle)
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && heights[st.top()] > heights[i]) {
            int tp = st.top();
            st.pop();
            ans[tp] = i;
        }
        st.push(i);
    }
    return ans;
}

int largestRectangleArea(vector<int> &heights) {
    int n = heights.size();
    vector<int> ns = nextSmaller(heights);
    vector<int> ps = prevSmaller(heights);
    int ans = INT_MIN;                      // INT_MIN: pehla area bhi max me aaye (0 bhi chalega)
    for (int i = 0; i < n; i++) {           // har bar pe khade ho: wahi is rectangle ki height
        int width = ns[i] - ps[i] - 1;      // ★ bars ps+1 .. ns-1; stopper khud andar nahi
        ans = max(ans, heights[i] * width); // heights[i] : range me ye bar sabse chhota
    }
    return ans;
}
// [2,4]: nS default -1 hota to bar0 width = -1-(-1)-1 = -1 (galat); n=2 se width 2 -> area 4 (sahi)
```

**Milte-julte (mann ho to):** LC-1793 Maximum Score of a Good Subarray · LC-907 Sum of Subarray Minimums



████████████████████████████████

### ▸ MAXIMAL RECTANGLE (LC-85)

**SAWAAL** 0 aur 1 ki 2D matrix di hai. Sirf 1 se bhara hua sabse bada rectangle kitna bada hai, uska area lautao.

- **e.g.** `[[1,0,1,0,0],[1,0,1,1,1],[1,1,1,1,1],[1,0,0,1,0]] -> 6`
- **kyun:** row 1 aur row 2 me col 2,3,4 sab 1 -> 2 row x 3 col = 6
- **aur e.g.** `[[0]] -> 0` · `[[1]] -> 1` · `[[1,1,1],[1,1,0]] -> 4`

```
       c0 c1 c2 c3 c4
 r0  [ 1  0  1  0  0 ]
 r1  [ 1  0 [1  1  1]]
 r2  [ 1  1 [1  1  1]]
 r3  [ 1  0  0  1  0 ]
[ ] wala seedha dabba = 6. Saare 1 jude hue hain (13), par wo dabba nahi, tedha tukda hai -> nahi ginte
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar HISTOGRAM ka bhai.
- Histogram me ek line ke khambe diye the. Yahan 2D grid hai: har row tak aate-aate har column me khamba kitna ooncha bana?
- copy pe [[1,0],[1,1]] chala: row 1 tak khambe kya bane? beech me 0 aa jaaye to us column ke khambe ka kya hoga?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · upar wali matrix (4 row, 5 col, jawab 6) (sheet band, copy khol, pen utha)
> 1. heights kitne dabbe ka (row ya col), aur largestRectangleArea kab bulaoge: khud soch.
> 2. Har row ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i (row) | heights (row ke baad) | largestRectangleArea(heights) | maxi
> --------+-----------------------+-------------------------------+-----
>         |                       |                               |
>         |                       |                               |
> ```
>
> 3. [[1],[0],[1]] pe chala, par 0 pe `heights[j] = 0` mat kar: aakhri row pe heights[0] kitna, area kitna? Picture me col 0 ka beech ka 0 dikha?
> 4. Loop khatam hone pe maxi kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* grid + 1 / 0 dekh ke DFS (rectangle nahi, jude 1) · LeetCode pe `int` matrix aur `== 1` (wahan `'1'`) · 0 aane pe `heights[j]` reset nahi · `largestRectangleArea` j-loop ke andar · `heights(row, 0)`

**CODE**
```cpp
int maximalRectangle(vector<vector<int>> &matrix) {
    int row = matrix.size();
    int col = matrix[0].size();
    vector<int> heights(col, 0);            // COL size (row nahi): har column ki running height
    int maxi = INT_MIN;
    for (int i = 0; i < row; i++) {         // outer i = row
        for (int j = 0; j < col; j++) {     // inner j = col
            if (matrix[i][j] == 1)
                heights[j] += 1;            // upar wale 1s ke saath build-up
            else
                heights[j] = 0;             // ★ column toot gaya -> RESET
        }
        maxi = max(maxi, largestRectangleArea(heights));   // ★ call j-loop ke BAHAR, har row ke baad
    }
    return maxi;
}
```

**Milte-julte (mann ho to):** LC-221 Maximal Square · LC-1504 Count Submatrices With All Ones



████████████████████████████████

### ▸ ONLINE STOCK SPAN (LC-901)

**SAWAAL** Share ke daam ek-ek karke aate hain (next(price) call). Har call pe span lautao: aaj ko milake peeche kitne lagaatar din ka daam aaj ke daam se kam ya barabar tha.

- **e.g.** `next: 100,80,60,70,60,75,85 -> 1,1,1,2,1,4,6`
- **kyun:** 75 aaya -> peeche 60,70,60 sab \<= 75, phir 80 bada -> ruk -> 75,60,70,60 = 4
- **aur e.g.** `next: 31,41,48,59,79 -> 1,2,3,4,5` · `next: 10,9,8 -> 1,1,1`

```
dabba me {price,span}  ·  (nikla) ka span jud gaya

                                          (60,1)
                                            ^
                              | 60,1|    | 70,2|
                   | 80,1|    | 80,1|    | 80,1|
        |100,1|    |100,1|    |100,1|    |100,1|
        '-----'    '-----'    '-----'    '-----'
next : next(100)   next(80)   next(60)   next(70)
span :     1          1          1          2

                   (60,1)
                   (70,2)     (75,4)
       | 60,1|       ^        (80,1)
       | 70,2|    | 75,4|       ^
       | 80,1|    | 80,1|    | 85,6|
       |100,1|    |100,1|    |100,1|
       '-----'    '-----'    '-----'
next : next(60)   next(75)   next(85)
span :    1          4          6

lautaya = [1, 1, 1, 2, 1, 4, 6]
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar DAILY TEMPERATURES ka bhai.
- Daily temperatures me poora array haath me tha aur AAGE ke din gine. Yahan din ek-ek karke aate hain: kis taraf ke din gin rahe ho?
- copy pe next: 5, 5, 6 chala: 6 aaya to peeche ke dono 5 kahan se ginoge, wo abhi tak kahin bache hain?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · next: 100, 80, 60, 70, 60, 75, 85 (sheet band, copy khol, pen utha)
> 1. Stack me kya rakhoge, aur har call pe span shuru me kitna: khud soch.
> 2. Har call ki ek line bhar, jab tak saare price khatam na hon:
>
> ```
> price | pop kaun? {price, span} | span (lautaya) | stack (upar se, push ke baad)
> ------+-------------------------+----------------+------------------------------
>       |                         |                |
>       |                         |                |
> ```
>
> 3. 75 wali line dekh: pop karte waqt `st.top().second` ki jagah sirf 1 jodta to 75 ka span kya aata?
> 4. next: 100, 80, 80 pe `<=` ki jagah `<` se chala: doosre 80 ka span kya aaya? Sawaal "kam ya barabar" bolta.
> 5. Saare span likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `st.top().first < price` · `span = 0` (aaj ka din bhi gina) · pop pe `span += st.top().second` bhool gaya

**CODE**
```cpp
class StockSpanner {
public:
    stack<pair<int, int>> st;               // INDEX nahi, PAIR {price, span}
    StockSpanner() {}

    int next(int price) {
        int span = 1;                       // 1 se: aaj ka din khud bhi span me
        while (!st.empty() && st.top().first <= price) {   // ★ <= : barabar price wala din bhi span me
            span += st.top().second;        // ★ pop wale ka span JODO: wo apne peeche ke din nigal chuka
            st.pop();
        }
        st.push({price, span});             // poora span saath push: aage bada din ise nigle to sab jude
        return span;
    }
};
// 75 aaya, top pe ...60,70,60: 60 -> span 2 · 70 -> span 4 · 80 > 75 ruko -> push {75,4}
```

── (STANDALONE — apni alag trick) ──



████████████████████████████████

### ▸ VALID PARENTHESES (LC-20)

**SAWAAL** Ek string me sirf ( ) [ ] { } hain. true lautao agar har khulne wala bracket sahi type ke bracket se aur sahi kram me band hota hai, warna false.

- **e.g.** `"{[]}" -> true · "([)]" -> false`
- **kyun:** "([)]" me ( khula, [ khula, par ) aaya jabki sabse upar [ khula hai -> match nahi
- **aur e.g.** `"()[]{}" -> true` · `"(]" -> false`

```
"{[]}":

                       ([) match   ({) match
               |  [|       ^           ^
       |  {|   |  {|     |  {|       |   |
       '---'   '---'     '---'       '---'
aaya :   {       [         ]           }

end me dabba khaali -> true

"([)]":

                       ([) nahi
               |  [|      ^
       |  (|   |  (|    |  (|
       '---'   '---'    '---'
aaya :   (       [        )

) aaya par upar [ tha -> false
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · s = "{[]}" aur s = "([)]" (sheet band, copy khol, pen utha)
> 1. Kholne wala aaye to kya, band wala aaye to sabse pehle kya jaanchoge: khud soch.
> 2. Dono string ki alag table, har bracket ki ek line:
>
> ```
> it | ch = top (pop) | jodi mili? | stack (upar se, baad me)
> ---+----------------+------------+-------------------------
>    |                |            |
>    |                |            |
> ```
>
> 3. s = ")" pe: pehla hi band wala aaya, stack khaali. Seedha `st.top()` padhta to kya hota?
> 4. s = "(" pe loop khatam: stack me kya bacha? `return true` likhta to kya lautta?
> 5. Dono string ka jawab likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* closing pe seedha `st.top()` (khaali pe crash) · end me `return true` (`"("` pe galat)

**CODE**
```cpp
bool isValid(string s) {
    stack<int> st;
    for (auto &it : s) {
        if (it == '(' || it == '[' || it == '{')
            st.push(it);                    // opening -> push
        else {
            if (st.empty())
                return false;               // closing aaya, stack khaali -> false
            char ch = st.top();             // top + pop PEHLE, phir match
            st.pop();
            if ((ch == '(' && it == ')') || (ch == '[' && it == ']') || (ch == '{' && it == '}'))
                continue;
            else
                return false;               // match nahi -> turant false
        }
    }
    return st.empty();                      // ★ end me stack KHAALI = valid ("" -> true)
}
```

**Milte-julte (mann ho to):** LC-1021 Remove Outermost Parentheses · LC-32 Longest Valid Parentheses



████████████████████████████████

### ▸ MIN ADD TO MAKE PARENTHESES VALID (LC-921)

**SAWAAL** Ek string me sirf '(' aur ')' hain. Kam se kam kitne bracket jodne padenge taaki string valid ho jaaye, wo ginti lautao.

- **e.g.** `"()))((" -> 4`
- **kyun:** pehla () theek · agle do ')' ka koi '(' nahi -> 2 · aakhri do '(' band nahi hue -> 2 · total 4
- **aur e.g.** `"())" -> 1` · `"(((" -> 3` · `"()" -> 0`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar VALID PARENTHESES ka bhai.
- Valid parentheses me sirf haan / na batana tha. Yahan ginti chahiye, aur bracket sirf ( ) hain: poora dabba chahiye ya kisi aur cheez se kaam chalega?
- copy pe "())(" chala: kaunse bracket akele bache, kaun kis taraf ka?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · s = "()))((" (sheet band, copy khol, pen utha)
> 1. Stack nahi, sirf ginti: kitne counter, unke naam, shuru me kya: khud soch.
> 2. Har bracket ki ek line bhar, jab tak string khatam na ho:
>
> ```
> it | close_needed | open_needed
> ---+--------------+------------
>    |              |
>    |              |
> ```
>
> 3. Har ')' pe seedha `close_needed--` karta (`> 0` check ke bina), to close_needed kahan tak girta, aur jawab kya aata?
> 4. String khatam hone pe kitne jodne padenge? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `)` pe hamesha `close_needed--` (minus me gaya) · answer akela ek counter (dono taraf bache)

**CODE**
```cpp
int minAddToMakeValid(string s) {           // COUNTER, stack nahi (sirf '(' ')')
    if (s.empty())
        return 0;
    int open_needed = 0;                    // kitne ')' UNMATCHED aaye (inhe pehle '(' chahiye tha)
    int close_needed = 0;                   // kitne '(' abhi UNMATCHED khade (inhe aage ')' chahiye)
    for (auto &it : s) {
        if (it == '(')
            close_needed++;                 // ek open, iska close pending
        else {
            if (close_needed > 0)
                close_needed--;             // pending open se MATCH = 0 insertion ("(())" -> 0)
            else
                open_needed++;              // ★ koi open nahi -> ye ')' extra
        }
    }
    return open_needed + close_needed;      // ★ dono bache = utne insert
}
```

**Milte-julte (mann ho to):** LC-1541 Minimum Insertions to Balance a Parentheses String · LC-1249 Minimum Remove to Make Valid Parentheses



████████████████████████████████

### ▸ MIN STACK (LC-155)

**SAWAAL** Ek stack banao jisme push(val), pop(), top() aur getMin() chaaron O(1) me chalein. getMin() stack me abhi ka sabse chhota number deta hai.

- **e.g.** `push(-2) push(0) push(-3) getMin() -> -3 · pop() · top() -> 0 · getMin() -> -2`
- **kyun:** -3 pop hone ke baad stack me [-2,0] bacha -> upar 0, sabse chhota -2
- **aur e.g.** `push(2) push(0) push(3) push(0) getMin() -> 0 · pop() getMin() -> 0 · pop() pop() getMin() -> 2`

```
dabba me {val, yahan tak ka MIN}

                            |-3,-3|     |-3,-3|
                  | 0,-2|   | 0,-2|     | 0,-2|
       |-2,-2|    |-2,-2|   |-2,-2|     |-2,-2|
       '-----'    '-----'   '-----'     '-----'
kaam : push(-2)   push(0)   push(-3)   getMin=-3

       (-3,-3)
          ^
       | 0,-2|   | 0,-2|    | 0,-2|
       |-2,-2|   |-2,-2|    |-2,-2|
       '-----'   '-----'    '-----'
kaam :  pop()     top=0    getMin=-2

getMin -> -3 · top -> 0 · getMin -> -2
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · push(2) push(0) push(3) push(0) getMin() pop() getMin() pop() pop() getMin() (sheet band, copy khol, pen utha)
> 1. Har dabbe me kya-kya rakhoge, pehle push pe min kahan se aayega: khud soch.
> 2. Har kaam ki ek line bhar:
>
> ```
> kaam | stack (upar se, {val, min}) | lautaya
> -----+-----------------------------+--------
>      |                             |
>      |                             |
> ```
>
> 3. Ek single min variable se chalata to aakhri getMin() kya deta? Stack me tab bacha kya hai?
> 4. Saare lautaye likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `push` me seedha `min(st.top().second, val)` (khaali pe top nahi) · ek single `min` variable (pop pe purana min wapas nahi)

**CODE**
```cpp
class MinStack {                            // push / pop / top / getMin sab O(1)
public:
    stack<pair<int, int>> st;               // ★ {val, yahan tak ka MIN}: min hamesha ready, scan nahi
    MinStack() {}

    void push(int val) {
        int minVal = st.empty() ? val : min(st.top().second, val);   // ★ empty pehle: pehle pe top() nahi
        st.push({val, minVal});
    }
    void pop() { st.pop(); }
    int top() { return st.top().first; }
    int getMin() { return st.top().second; }   // O(1), koi loop nahi
};
// ek single min var kyun NAHI: pop pe purana min WAPAS aata, single var wo history nahi rakhta
// push 5,3,7 -> min 3 · pop 7 -> 3 · pop 3 -> 5 WAPAS (pair me neeche wala min apne aap sahi)
```

**Milte-julte (mann ho to):** LC-716 Max Stack



████████████████████████████████

### ▸ QUEUE USING STACKS (LC-232, Walmart R2)

**SAWAAL** Sirf stack (push, pop, top, empty) ka use karke ek queue (pehle aaya, pehle gaya) banao: push(x) peeche daalta hai, pop() aage wala nikaalta hai, peek() aur empty() bhi chahiye.

- **e.g.** `push(1) push(2) peek() -> 1 · pop() -> 1 · push(3) pop() -> 2 · pop() -> 3 · empty() -> true`
- **kyun:** queue me jo pehle aaya wahi pehle nikalta -> 1, phir 2, phir 3, ab khaali
- **aur e.g.** `push(5) push(6) push(7) pop() -> 5 · push(8) pop() -> 6 · peek() -> 7 · empty() -> false`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · push(5) push(6) push(7) pop() push(8) pop() peek() empty() (sheet band, copy khol, pen utha)
> 1. Do dabbe input aur output: push kahan, pop / peek kahan se, palatna kab: khud soch.
> 2. Har kaam ki ek line bhar:
>
> ```
> kaam | input (upar se) | output (upar se) | lautaya
> -----+-----------------+------------------+--------
>      |                 |                  |
>      |                 |                  |
> ```
>
> 3. push(8) ke baad wale pop pe output khaali nahi tha. Tab bhi input palat deta to output me upar kaun aata, kya nikalta?
> 4. Saare lautaye likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `output` me kuch bacha ho tab bhi `input` palta · `pop` me pehle `output.pop()`, phir top (agla lautaya)

**CODE**
```cpp
class MyQueue {
public:
    stack<int> input;                       // push yahan
    stack<int> output;                      // pop / peek yahan se
    MyQueue() {}

    void push(int x) {
        input.push(x);
    }

    int pop() {
        if (output.empty()) {               // ★ KHAALI ho tabhi palto: har element ek hi baar input -> output
            while (!input.empty()) {        // -> amortized O(1) (har pop pe palatna = O(n))
                output.push(input.top());
                input.pop();
            }
        }
        int x = output.top();               // x bachao, phir pop, phir return
        output.pop();
        return x;
    }

    int peek() {
        if (output.empty()) {               // TRAP: output me kuch bacha ho tab palta -> kram toot jaata
            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }
        return output.top();
    }

    bool empty() {
        if (input.empty() && output.empty())   // dono khaali
            return true;
        return false;
    }
};

// broad-trick: MONOTONIC stack (next-greater + daily-temp = same, bas ans me kya bharo alag).
```

**Milte-julte (mann ho to):** LC-225 Implement Stack using Queues



████████████████████████████████

### ▸ EVALUATE REVERSE POLISH NOTATION (LC-150)

**SAWAAL** String ka array tokens: har token ek number (minus wala bhi, "-11") ya operator (+ - \* /). Operator apne dono number ke BAAD aata hai. Poore hisaab ka jawab lautao; "/" zero ki taraf kaato.

- **e.g.** `["2","1","+","3","*"] -> 9 · ["4","13","5","/","+"] -> 6`
- **kyun:** (2 + 1) \* 3 = 9 · 4 + (13 / 5) = 4 + 2 = 6
- **aur e.g.** `["10","6","9","3","+","-11","*","/","*","17","+","5","+"] -> 22` · `["3","4","-"] -> -1`

```
["2","1","+","3","*"]:

                        (b=1)           (b=3)
                        (a=2)           (a=3)
                |  1|     ^     |  3|     ^
        |  2|   |  2|   |  3|   |  3|   |  9|
        '---'   '---'   '---'   '---'   '---'
token :  "2"     "1"     "+"     "3"     "*"
daala :   +2      +1      +3      +3      +9

ans = 9

["4","13","5","/","+"]:

                                (b=5)
                                (a=13)   (b=2)
                        |  5|     ^      (a=4)
                | 13|   | 13|   |  2|      ^
        |  4|   |  4|   |  4|   |  4|    |  6|
        '---'   '---'   '---'   '---'    '---'
token :  "4"     "13"    "5"     "/"      "+"
daala :   +4     +13      +5      +2       +6

ans = 6  (pehle nikla = b)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **MATHS (pattern nahi, pehle se pata):** C++ me int `/` zero ki taraf kaatta hai.
> 13 / 5 = 2 · -7 / 2 = -3 (-4 nahi).
>
> **COPY PE DRY RUN** · tokens = ["4","13","5","/","+"] (sheet band, copy khol, pen utha)
> 1. Number aaye to kya, operator aaye to kitne nikaaloge aur pehle nikla wo a ya b: khud soch.
> 2. Har token ki ek line bhar:
>
> ```
> token | b (pehle nikla) | a | solve(a, b, token) | stack (upar se, baad me)
> ------+-----------------+---+--------------------+-------------------------
>       |                 |   |                    |
>       |                 |   |                    |
> ```
>
> 3. "/" pe pehle nikle ko a maan leta to kya aata, aur aakhri jawab kitna?
> 4. Loop khatam hone pe stack me kya bacha? Ab neeche code se mila.

**CODE**
```cpp
int solve(int a, int b, string token) {
    if (token == "+")
        return a + b;
    else if (token == "-")
        return a - b;
    else if (token == "/")
        return a / b;
    else if (token == "*")
        return (long)a * (long)b;
    return -1;
}

int evalRPN(vector<string> &tokens) {
    stack<int> st;
    for (auto &token : tokens) {
        if (token == "+" || token == "-" || token == "/" || token == "*") {
            int b = st.top();               // copy pe 13 / 5 chalaya: pehle 5 nikla = b
            st.pop();
            int a = st.top();
            st.pop();
            int ans = solve(a, b, token);
            st.push(ans);
        }
        else
            st.push(stoi(token));
    }
    return st.top();
}
```

**Milte-julte (mann ho to):** LC-224 Basic Calculator · LC-227 Basic Calculator II



████████████████████████████████

### ▸ CAR FLEET (LC-853)

**SAWAAL** Ek-lane sadak, manzil target pe. Gaadi i position[i] pe, speed[i] se chalti. Overtake nahi: tez gaadi aage wali dheemi ko pakde to uske peeche usi speed se = ek FLEET (manzil pe saath pahunche to bhi ek). Kitne fleet pahunchenge?

- **e.g.** `target=12, position=[10,8,0,5,3], speed=[2,4,1,1,3] -> 3 · target=10, [7,4], [2,5] -> 1`
- **kyun:** 10 aur 8 dono 1 ghante -> ek · 0 akela 12 ghante · 5 aur 3 dono 7 ghante -> ek
- **kyun:** 7 wali 1.5, 4 wali 1.2 -> peeche wali pakad leti -> ek
- **aur e.g.** `target=10, position=[3], speed=[3] -> 1` · `target=100, position=[0,2,4], speed=[4,2,1] -> 1`

```
sadak:  0 -------- 3 ----- 5 -------- 8 ----- 10 ---- 12 (manzil)
speed:  1          3       1          4       2
waqt:   12         3       7          1       1      (akele chalein to: (12 - pos) / speed)
fleet:  {0}        {3, 5} = 7 ghante  {8, 10} = 1 ghanta   -> 3 fleet
3 wali akeli 3 ghante me pahunchti, par aage 5 wali (7 ghante) ko raste me pakad ke uske peeche atak gayi
```

```
dabba = stack<double> (har fleet ka waqt)

                                         | 12|
                         |  7|   |  7|   |  7|
        |  1|    |  1|   |  1|   |  1|   |  1|
        '---'    '---'   '---'   '---'   '---'
gaadi : (10,2)   (8,4)   (5,1)   (3,3)   (0,1)
waqt :    1        1       7       3       12
daala :   +1      nahi     +7     nahi    +12

st.size() = 3 fleet
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **MATHS (pattern nahi, pehle se pata):** waqt = doori / speed, double me.
> target 10, gaadi 7 pe, speed 2 -> (10 - 7) / 2 = 1.5 ghante (int me 1 ban jaata).
>
> **COPY PE DRY RUN** · target = 12, position = [10,8,0,5,3], speed = [2,4,1,1,3] (sheet band, copy khol, pen utha)
> 1. cars ko kis kram me sort karoge (kaunsi gaadi pehle dekhni), stack me kya rakhoge: khud soch.
> 2. Har gaadi ki ek line bhar, sort ke kram me:
>
> ```
> (pos, speed) | timeTaken | st.top() | timeTaken > top? | stack (upar se, baad me)
> -------------+-----------+----------+------------------+-------------------------
>              |           |          |                  |
>              |           |          |                  |
> ```
>
> 3. (8,4) wali line dekh: uska waqt aur top barabar. `>` ki jagah `>=` hota to kitne fleet aate?
> 4. target 10, [7,4], [2,5] pe stack<int> se chala: 1.5 dabbe me kya baitha, 1.2 > top? Kitne fleet bane?
> 5. Loop khatam hone pe st.size() kya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `stack<int>` (1.5 kat ke 1)

**CODE**
```cpp
int carFleet(int target, vector<int> &position, vector<int> &speed) {
    // {(10, 2), (8, 4), (5, 1)}
    int n = position.size();
    vector<pair<int, int>> cars;
    for (int i = 0; i < n; i++)
        cars.push_back({position[i], speed[i]});
    sort(begin(cars), end(cars), greater<pair<int, int>>());   // manzil ke paas wali pehle
    stack<double> st;                                           // ★ double, int nahi
    for (auto &it : cars) {
        int pos = it.first;
        int speed = it.second;
        double timeTaken = (double)(target - pos) / speed;
        if (st.empty() || timeTaken > st.top())   // aage wale se zyada waqt = pakad nahi paayi = naya fleet
            st.push(timeTaken);                   // kam ya barabar = aage wale me mil gayi, push nahi
    }
    return st.size();
}
```

**DRY RUN: target=12, position=[10,8,0,5,3], speed=[2,4,1,1,3]**
```
pair banao {pos, speed}:  (10,2) (8,4) (0,1) (5,1) (3,3)
sort DESC (manzil ke paas wali pehle):  (10,2) (8,4) (5,1) (3,3) (0,1)

formula: time = (target - pos) / speed

(10,2): (12-10)/2 = 1    stack khaali        -> push 1        stack: [1]
(8,4):  (12-8)/4  = 1    1 > 1 ? nahi        -> push nahi     stack: [1]      (aage wale ko manzil pe pakda = ek fleet)
(5,1):  (12-5)/1  = 7    7 > 1 ? haan        -> push 7        stack: [1, 7]   (aage wali 1 ghante me nikal gayi, ye pakad nahi paayi)
(3,3):  (12-3)/3  = 3    3 > 7 ? nahi        -> push nahi     stack: [1, 7]   (tez hai, 7 wali ko raste me pakda, uske peeche 7 me pahunchegi)
(0,1):  (12-0)/1  = 12   12 > 7 ? haan       -> push 12       stack: [1, 7, 12]

st.size() = 3 fleet
```

**Milte-julte (mann ho to):** LC-1776 Car Fleet II
