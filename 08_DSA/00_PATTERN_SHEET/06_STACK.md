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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
>
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [2,1,2,4,3] pe 2 aaya: jawab abhi pata? nahi to kahan rakhoge? 1 aaya: kya hua? i = 2 pe 2 aaya: rakhe huon me kiska jawab mila, kis KRAM me nikaala? ye kram kaun rakhta hai?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (Arpan, 5-Dec): [2,1,2,4,3] pe index aage bhaagta, jinka jawab abhi nahi mila (pehle 2, phir 1) unhe kahin RAKHNA padega. i = 2 pe 2 aaya to sabse pehle 1 ka jawab mila = jo ABHI daala wahi pehle chahiye = stack. (Pattern pehle se dimaag me tha isliye seedha stack pe kooda; kabhi kiya hi na ho to array / deque pe bhatakte.)
>
> </details>
>
> Ab copy pe likh: nums = [2,1,2,4,3] (jawab [4,2,4,-1,-1]).
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> ans(n, ?)                            <- bada na mile to kya?
> st: value ya index?                  <- ans me kiski jagah likhna hai?
> for (0 -> n-1  ya  n-1 -> 0)         <- NEXT = daaye wala: kis taraf se?
>     while (!st.empty() pehle? && nums[st.top()] <  ya  <= nums[i])
>                                      <- i = 0 pe khaali dabba ka top? · i = 2: purana 2, naya 2, barabar bada?
>         topp = st.top() -> st.pop()   ya   st.pop() -> st.top()   <- i = 2: pop ke baad top padha to jawab kiska bhara?
>         ans[topp] = nums[i]
>     push(i)  while se pehle ya baad? <- i = 1: pehle push kiya to while chala?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `nums[st.top()] <= nums[i]`
>   **Copy pe:** [2,2] pe <= se chalao: ans[0] kya aaya? 2 ke daaye 2 se bada koi hai? dekh.
> - Pehle likha tha: seedha `st.top()`
>   **Copy pe:** [1,3] pe i=0: dabba khaali hai aur shart nums[st.top()] padhti hai. khaali dabbe ka top kya hai? while me sabse pehle kya poochhna tha? dekh.
> - Pehle likha tha: pop ke baad `st.top()` padha
>   **Copy pe:** [2,1,3] pe i=2: dabba [0,1]. pehle pop karo, phir st.top() padh ke ans me likho. kis index ka jawab bhara, 1 ka jawab kahan gaya? dekh.
> - Pehle likha tha: loop `n-1` se `0`
>   **Copy pe:** [3,1] pe loop n-1 se 0 chalao: ans[1] kya aaya? 1 ke daaye to koi hai hi nahi, ye jawab kis taraf se aaya? dekh.
> - Pehle likha tha: `push(i)` while se pehle
>   **Copy pe:** [1,3] pe i=1 pe pehle push(1), phir while. ab top kaun hai, shart nums[top] < nums[i] chali? ans[0] mila? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `nums[st.top()] <= nums[i]`  ->  **Sahi:** `<` strict  **Kyun:** barabar bada nahi hota, `<=` pe `[2,2]` me `ans[0]=2` aata, sahi -1.
> - seedha `st.top()`  ->  **Sahi:** `!st.empty() &&` pehle  **Kyun:** khaali stack pe `top()` crash.
> - pop ke baad `st.top()` padha  ->  **Sahi:** pehle `topp = st.top()`, phir pop  **Kyun:** pop ke baad `top()` badal jaata.
> - loop `n-1` se `0`  ->  **Sahi:** NEXT = loop `0` se `n-1`  **Kyun:** daaye wala aage aata hai; ulta chalaya to PREV ban jaata.
> - `push(i)` while se pehle  ->  **Sahi:** `while` ke BAAD `push(i)`  **Kyun:** pehle push kiya to top khud curr ban jaata, while chalta hi nahi.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: temps = [70,70,71] (jawab [2,1,0]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> NEXT GREATER hi, bas ans me value nahi, kitne din baad
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> ans(n, -1  ya  0)                    <- 71 ke baad garam nahi: sawaal kya maangta?
> for (0 -> n-1)
>     while (!st.empty() && temps[st.top()] <  ya  <= temps[i])   <- i = 1: 70 ke baad 70, garam hai?
>         pop, ans[tp] = temps[i]  ya  i - tp
>     push(i)
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `ans(n, -1)`
>   **Copy pe:** [70,71,70] pe ans(n, -1) se chalao: aakhri din ka kya aaya? sawaal me "garam din na aaye to" kya maanga? dekh.
> - Pehle likha tha: `temps[st.top()] <= temps[i]`
>   **Copy pe:** [70,70] pe <= se chalao: ans[0] kya aaya? barabar din garam hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `ans(n, -1)`  ->  **Sahi:** `ans(n, 0)`  **Kyun:** garam din na mile to 0 maanga hai.
> - `temps[st.top()] <= temps[i]`  ->  **Sahi:** `<` strict  **Kyun:** barabar taapmaan garam nahi.
>
> </details>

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
                                            //   e.g. [73,74,75,71,69,72,76]  (sahi jawab [1,1,4,2,1,1,0]):
                                            //     i=1 (74): pop tp=0 (73) -> ans[0] = 1 - 0 = 1
                                            //     i=5 (72): pop tp=4 -> ans[4] = 1 · pop tp=3 -> ans[3] = 5 - 3 = 2
                                            //     i=6 (76): pop tp=5 -> ans[5] = 1 · pop tp=2 (75) -> ans[2] = 6 - 2 = 4
                                            //     ans[tp] = temps[i] likha: din ki jagah garmi -> [74,75,76,72,72,76,0] (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,1] (jawab [2,-1,2]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> gol array -> do chakkar (2n), asli index i % n
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> ans(n  ya  2n, -1)                   <- jawab kitne number ke?
> for (i = 0; i < n  ya  2n)           <- aakhri 1 ka jawab kab milta?
>     while (!st.empty() && nums[st.top()] < nums[i % n])
>         pop, ans[i  ya  tp] = nums[i % n]   <- i = 1 pe 2 aaya: jawab kiska mila?
>     push(i  ya  i % n)               <- i = 4 pe nums[4] hai?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `st.push(i)`
>   **Copy pe:** [1,2,1] pe dabbe me i hi daalo (3, 4, 5 bhi). i=4 pe top 3 aaya to nums[3] kahan hai? dekh.
> - Pehle likha tha: `ans` size `2n`
>   **Copy pe:** [1,2,1] ke jawab kitne number ke chahiye? ans 6 dabbe ka banao, aakhri 3 dabbe kis number ke hain? dekh.
> - Pehle likha tha: `ans[i] = ...`
>   **Copy pe:** [1,2,1] pe i=1 pe 2 aaya, top 0 pop hua. jawab kiska mila, 0 ka ya 1 ka? ans[i] me likha to kiske dabbe me gaya? dekh.
> - Pehle likha tha: loop `n` tak
>   **Copy pe:** [1,2,1] pe loop n = 3 tak hi chalao: aakhri 1 ka kya aaya? gola ghoom ke uske aage 2 hai ya nahi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `st.push(i)`  ->  **Sahi:** `st.push(i % n)`  **Kyun:** `i >= n` pe index bahar.
> - `ans` size `2n`  ->  **Sahi:** size `n`  **Kyun:** jawab sirf `n` asli index ka chahiye.
> - `ans[i] = ...`  ->  **Sahi:** `ans[tp] = nums[i % n]`  **Kyun:** jawab TOP wale ka mila hai, curr ka nahi.
> - loop `n` tak  ->  **Sahi:** loop `2 * n` tak  **Kyun:** `[1,2,1]` me aakhri 1 ka jawab doosre chakkar me milta.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [4,2,2] (jawab [2,-1,-1]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, upar NEXT GREATER bana chuka.** Yahan wahi dhaancha, sirf while ki shart ulti (ab chhota dhoondh rahe).
>
> **Jaal:** `>` ya `>=`? [4,2,2] pe i = 2: purana 2, naya 2, barabar chhota hai? dono se chala ke dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `nums[st.top()] >= nums[i]`
>   **Copy pe:** [2,2,2] pe >= se chalao: ans kya aaya? kisi 2 ke daaye usse chhota hai? dekh.
> - Pehle likha tha: loop `n-1` se `0`
>   **Copy pe:** [3,1] pe loop n-1 se 0 chalao: ans kya aaya? 3 ke daaye 1 baitha hai, 3 ko mila? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `nums[st.top()] >= nums[i]`  ->  **Sahi:** `>` strict  **Kyun:** barabar chhota nahi hota, `[2,2,2]` pe saare -1 chahiye.
> - loop `n-1` se `0`  ->  **Sahi:** NEXT = loop `0` se `n-1`  **Kyun:** ulta chalaya to ye PREV smaller ban jaata.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,3] (jawab [-1,1]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, upar NEXT SMALLER bana chuka.** Shart wahi, bas jawab ab BAAYEIN hai.
>
> **Jaal:** loop kis taraf se? [1,3] pe 3 ka jawab 1 hai: 1 dabbe me baad me aaye, iske liye kis disha se chaloge? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: loop `0` se `n-1`
>   **Copy pe:** [1,3] pe loop 0 se chalao: ans kya aaya? 3 ke peeche 1 chhota baitha hai, mila? ye jawab kis sawaal ka bana? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - loop `0` se `n-1`  ->  **Sahi:** PREV = loop `n-1` se `0`  **Kyun:** `0` se chalaya to ye NEXT smaller ban jaata aur dry run bhi ulta ghoomta.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [3,1,1] (jawab NS [1,-1,-1], PG [-1,3,3]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, dono upar wale hi.** Har function ke liye do cheez tay kar: disha (next = baaye se, prev = daaye se) aur shart (chhota ya bada, strict).
>
> **Jaal:** [3,1,1] pe barabar 1 chhota hai? 1 ka PG = 3, kis disha se chaloge ki 3 baad me aaye? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: disha ulti (NEXT `n-1 -> 0` ya PREV `0 -> n-1`)
>   **Copy pe:** [3,1] pe prevGreater ko 0 se chalao: 1 aaya, 1 > 3 nahi -> kuch nahi. ans kya bana? 1 ke peeche 3 bada baitha tha, mila? dekh.
> - Pehle likha tha: `<=` / `>=`
>   **Copy pe:** [2,2,2] pe <= / >= se dono chalao. barabar wala chhota hai ya bada? jawab me 2 aaya to sahi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - disha ulti (NEXT `n-1 -> 0` ya PREV `0 -> n-1`)  ->  **Sahi:** NEXT `0 -> n-1`, PREV `n-1 -> 0`  **Kyun:** ulti disha pe NEXT ki jagah PREV ban jaata, dry run bhi ulta ghoomta.
> - `<=` / `>=`  ->  **Sahi:** strict `<` / `>`  **Kyun:** barabar na chhota na bada, `[2,2,2] -> [-1,-1,-1]` dono me.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
>
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [2,4,2,1] pe har bar ko billboard ki oonchai maano. Bar 1 (oonchai 4) pe khade ho: baayein kahan tak phail sakte, daayein kahan tak? kahan ruke, kyun? har bar pe yahi kar. baar-baar kya dhoondh raha hai? use pehle se rakh lo to kis cheez me rakhoge?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (5-Dec grill): har bar ko billboard ki oonchai maano -> baayein-daayein tab tak phailo jab tak chhota bar na mile -> ye "kahan rukun" har bar pe baar-baar dhoondhna = PS / NS -> inhe store karo = stack.
>
> </details>
>
> pehle copy pe ye bana:
>
> ```
>  6 |           #
>  5 |        #  #
>  4 |        #  #
>  3 |        #  #     #
>  2 |  #     #  #  #  #
>  1 |  #  #  #  #  #  #
>    +-------------------
> idx   0  1  2  3  4  5
> ```
>
> Ab copy pe likh: upar ki tasveer (heights = [2,1,5,6,2,3], jawab 10). Jaal ke liye chhota: heights = [3,3] (jawab 6), dhaanche ke sawaal isi pe.
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> ns = nextSmaller, ps = prevSmaller   <- dono ka code upar (NEXT / PREV SMALLER), yahan bas ye dekh:
>     dabbe me / ans me value ya index?   <- width ke liye kya chahiye?
>     ns ka default -1 ya n?           <- daaye koi chhota nahi: deewar kahan khinchi?
>     shart > ya >= ?                  <- i = 1: barabar 3 ne rok diya to rectangle kitna?
> for i: width = ns - ps - 1   ya   - 1 - 1   <- bar 0: beech me kitne bar, haath se gin
>        ans = max(ans, heights[i] * width)
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: stack me VALUE store
>   **Copy pe:** [2,4] pe dabbe me value daalo: NS / PS me 2, 4 jaise number aaye. width ke liye beech ke bar ginne hain, value se ginti banti? dekh.
> - Pehle likha tha: nS ka default `-1`
>   **Copy pe:** [2,4] pe NS dono -1 rakho: bar0 ki width -1 - (-1) - 1 = ? daayi deewar picture me kahan khinchi thi, -1 pe? dekh.
> - Pehle likha tha: `heights[st.top()] >= heights[i]`
>   **Copy pe:** [3,3,3,3] pe >= se NS / PS nikaalo. pehle 3 ka rectangle barabar wale bar pe ruk gaya? picture me sabse bada rectangle kitna dikhta? dekh.
> - Pehle likha tha: width `ns - ps - 1 - 1`
>   **Copy pe:** [2,1,5,6,2,3] me bar 3 (6): PS = 2, NS = 4. beech me kaun-kaun bar hai, haath se gino; ns - ps - 1 - 1 kitna deta? dekh.
> - Pehle likha tha: PS ka loop `0 -> n-1`
>   **Copy pe:** [2,1] pe PS ko 0 se chalao (shart heights[top] > heights[i]). ans[0] kya aaya? 2 ke peeche koi hai bhi? dekh.
> - Pehle likha tha: shart ulti `heights[i] > heights[top]`
>   **Copy pe:** [2,1,5] pe PS ko 0 se, shart heights[i] > heights[top] chalao. i=2 pe kaun-kaun kata, ans[0], ans[1] kya bane? 2 aur 1 ke peeche chhota koi hai? dekh.
> - Pehle likha tha: "2 ka jawab abhi kahan se laaun, stack to khaali hai?"
>   **Copy pe:** [2,1] pe NS ka pehla kadam: 2 aaya, dabba khaali. abhi 2 ka jawab pata hai, ya wo intezaar karega? ans pehle se kis default se bhara tha? dekh.
> - Pehle likha tha: "pop karke bharo" aur "pehle bekaar nikaalo, phir top hi jawab" dono tareeke mila diye
>   **Copy pe:** [2,1,5] pe NS ek hi tareeke se chalao (pop karke bharo): jawab kab bharta, naya aate waqt ya pop karte waqt? disha kaunsi rakhi? doosra tareeka beech me ghusa to disha kya hoti? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - stack me VALUE store  ->  **Sahi:** INDEX store  **Kyun:** width index se banti hai.
> - nS ka default `-1`  ->  **Sahi:** nS default `n` (array ka size), PS ka `-1`  **Kyun:** right ki deewar aakhri bar ke BAAD hai; `-1` pe `[2,4]` me width minus aati.
> - `heights[st.top()] >= heights[i]`  ->  **Sahi:** `>` strict  **Kyun:** `>=` pe barabar wala bhi stopper, `[3,3,3,3]` pe har width 1 -> 3, sahi 12.
> - width `ns - ps - 1 - 1`  ->  **Sahi:** `ns - ps - 1`  **Kyun:** bars `ps+1` se `ns-1` tak, `-1` sirf EK baar (`4-2-1=1` sahi, `4-2-1-1=0` galat).
> - PS ka loop `0 -> n-1`  ->  **Sahi:** NS `0 -> n-1`, PS `n-1 -> 0` (next / prev, smaller / greater chaaron me yahi; sirf while ka sign badalta)  **Kyun:** ulti disha pe dry run bhi ulta ghoomta aur PREV ki jagah NEXT ban jaata.
> - shart ulti `heights[i] > heights[top]`  ->  **Sahi:** `heights[top] > heights[i]` (NS, PS dono me)  **Kyun:** ulta sign = next GREATER; PS ko 0 se isi shart pe chalaya to `[2,1,5,...]` me 5 ne 1 aur 0 dono kaat diye (`ans[0] = ans[1] = 2`, sahi -1).
> - "2 ka jawab abhi kahan se laaun, stack to khaali hai?"  ->  **Sahi:** stack khaali to bas push, default pehle se bhara (NS = n, PS = -1)  **Kyun:** stack = jawab ka INTEZAAR karne walon ki line; CHHOTA aaya tab unka jawab milta -> pop karke ans bharo.
> - "pop karke bharo" aur "pehle bekaar nikaalo, phir top hi jawab" dono tareeke mila diye  ->  **Sahi:** ek hi tareeka (yahan pop karke bharo)  **Kyun:** doosra tareeka ULTI disha chalta, mila ke disha galat ho jaati.
>
> </details>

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
                                            //   e.g. [2,1,5,6,2,3]  (sahi jawab 10):
                                            //     i=2 (height 5): ps[2] = 1 (height 1), ns[2] = 4 (height 2)
                                            //     width = ns - ps - 1 = 4 - 1 - 1 = 2 (index 2,3 = bar 5,6)
                                            //     area = 5 * 2 = 10 = sabse bada
                                            //     -1 bhool gaye: width = 4 - 1 = 3 -> 5 * 3 = 15, stopper bhi gina (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>       c0  c1
>  r0 [  1   1 ]
>  r1 [  0   1 ]
>  r2 [  1   1 ]
> ```
>
> Copy pe likh: matrix = [[1,1],[0,1],[1,1]] (jawab 3). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> har row tak ke 1 = khambe -> har row ek histogram (upar wala LC-84)
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> heights(row  ya  col, 0)             <- har column ka khamba chahiye
> for i (row)
>     for j (col)
>         1 -> heights[j]++
>         0 -> heights[j] = 0  ya  waisa hi   <- row 1, col 0 pe 0: upar wala 1 ab jud sakta?
>         largestRectangleArea yahan?  <- adhoori row pe?
>     largestRectangleArea  ya  yahan?
> cell == 1  ya  '1'?                  <- LeetCode pe matrix kis type ki?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: grid + 1 / 0 dekh ke DFS
>   **Copy pe:** block wale e.g. me jude hue saare 1 gino, aur sabse bada seedha dabba bhi gino. dono same aaye? rectangle kaunsa hai? dekh.
> - Pehle likha tha: LeetCode pe `int` matrix aur `== 1`
>   **Copy pe:** paper pe nahi dikhega: LeetCode ka signature dekh, matrix ke cell kis type ke aate, aur unhe kis se compare karoge?
> - Pehle likha tha: 0 aane pe `heights[j]` reset nahi
>   **Copy pe:** [[1,1],[0,1],[1,1]] pe 0 pe khamba mat todo: aakhri row ki line kya bani, us pe rectangle kitna? col 0 me beech ka 0 picture me dikha? dekh.
> - Pehle likha tha: `largestRectangleArea` j-loop ke andar
>   **Copy pe:** row 0 likhte hue har col ke baad hi histogram chalao: pehle col ke baad line kaisi thi, poori? adhoori line pe rectangle ka kya matlab? dekh.
> - Pehle likha tha: `heights(row, 0)`
>   **Copy pe:** [[1,1,1]] (1 row, 3 col) pe heights(row, 0) se dabbe banao: kitne dabbe bane, aur khambe kitne chahiye? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - grid + 1 / 0 dekh ke DFS  ->  **Sahi:** har row = histogram (har column me lagaatar kitne 1), stack wala `largestRectangleArea`  **Kyun:** DFS jude hue SAARE 1 gin leta, shape kaisi bhi ho (upar e.g. me 13, jawab 6); RECTANGLE = seedhi deewar. DFS tab jab "jude hue 1, shape kuch bhi" (islands).
> - LeetCode pe `int` matrix aur `== 1`  ->  **Sahi:** `vector<vector<char>>` aur `matrix[i][j] == '1'`  **Kyun:** LeetCode pe matrix char ki aati (neeche code teri file jaisa int + `== 1`).
> - 0 aane pe `heights[j]` reset nahi  ->  **Sahi:** `heights[j] = 0`  **Kyun:** column toot gaya, upar wale 1 ab rectangle me nahi jud sakte.
> - `largestRectangleArea` j-loop ke andar  ->  **Sahi:** j-loop ke BAHAR, har row ke baad  **Kyun:** andar call kiya to adhoori row ki heights pe chalta.
> - `heights(row, 0)`  ->  **Sahi:** `heights(col, 0)`  **Kyun:** har COLUMN ki running height chahiye.
>
> </details>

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
                                            //   e.g. [[1],[0],[1]]  (sahi jawab 1):
                                            //     row 0: 1 -> heights[0] = 1 -> area 1
                                            //     row 1: 0 -> heights[0] = 0 (RESET)
                                            //     row 2: 1 -> heights[0] = 1 -> area 1 -> maxi 1
                                            //     reset na ho: row 1 pe heights[0] 1 hi rehta, row 2 pe 2 -> area 2 (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: next: 5, 5, 6 (jawab 1, 2, 3). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> peeche ke kam ya barabar din gino -> jo din nikla wo apne peeche ke din pehle hi gin chuka
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> st of {price, span}
> next(price):
>     span = 0  ya  1                  <- aaj ka din khud gina?
>     while (!st.empty() && st.top().first <  ya  <= price)   <- doosra 5: pichhla 5 gina?
>         span += 1  ya  st.top().second, pop <- 6 aaya: pop wala 5 apne peeche kitne nigal chuka?
>     push({price, span}), return span
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `st.top().first < price`
>   **Copy pe:** next: 5, 5 pe < se chalao: doosre 5 ka span kya aaya? sawaal "kam ya barabar" bolta, pichhla 5 gina? dekh.
> - Pehle likha tha: `span = 0`
>   **Copy pe:** sirf next(100) pe span = 0 se chalao: kya lautaya? aaj ka din khud span me aata? dekh.
> - Pehle likha tha: pop pe `span += st.top().second` bhool gaya
>   **Copy pe:** next: 5, 5, 6 pe pop karte waqt span me kuch mat jodo: 6 ka span kya aaya? picture me 6 ke peeche kitne din chhote? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `st.top().first < price`  ->  **Sahi:** `<=`  **Kyun:** barabar daam wala din bhi span me.
> - `span = 0`  ->  **Sahi:** `span = 1`  **Kyun:** aaj ka din khud bhi span me.
> - pop pe `span += st.top().second` bhool gaya  ->  **Sahi:** pop se pehle `span += st.top().second`  **Kyun:** wo din apne peeche ke din pehle hi nigal chuka hai.
>
> </details>

**CODE**
```cpp
class StockSpanner {
public:
    stack<pair<int, int>> st;               // INDEX nahi, PAIR {price, span}
    StockSpanner() {}

    int next(int price) {
        int span = 1;                       // 1 se: aaj ka din khud bhi span me
        while (!st.empty() && st.top().first <= price) {   // ★ <= : barabar price wala din bhi span me
                                                           //   e.g. [100,80,80]  (sahi jawab [1,1,2]):
                                                           //     100: stack khaali -> span 1, push {100,1}
                                                           //     80: top 100 <= 80? nahi -> span 1, push {80,1}
                                                           //     80: top 80 <= 80 haan -> span = 1 + 1 = 2, pop · top 100 -> ruko -> span 2
                                                           //     < likha: 80 < 80 nahi -> pop nahi -> span 1 (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "(" aur s = ")" (dono false). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> aakhri khula hi pehle band ho -> stack
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> for ch in s
>     kholne wala -> push
>     band wala:
>         st khaali check pehle  ya  seedha top?   <- ")": dabba khaali, top kya?
>         top + pop, jodi mili? nahi to false
> return true  ya  st.empty()          <- "(": end pe dabbe me kya bacha?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: closing pe seedha `st.top()`
>   **Copy pe:** s = ")" pe seedha st.top() padho: dabbe me kya hai? pehle kya poochhna tha? dekh.
> - Pehle likha tha: end me `return true`
>   **Copy pe:** s = "(" pe end tak chalo aur true lautao: dabbe me kya bacha, "(" band hua? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - closing pe seedha `st.top()`  ->  **Sahi:** pehle `if (st.empty()) return false`  **Kyun:** closing aaya aur koi khula nahi = invalid, aur khaali pe `top()` crash.
> - end me `return true`  ->  **Sahi:** `return st.empty()`  **Kyun:** khula bracket bacha to false chahiye (`"" -> true` bhi isi se).
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "())(" likh. stack nahi, sirf ginti se: kis-kis cheez ki ginti rakhni padegi, ek ya zyada? naam rakh, shuru me kya?
> 2. "(" aaya: kaunsi ginti badhi?
> 3. ")" aaya: koi "(" khada hai? to kya, aur na ho to?
> 4. poori string chala.
> 5. end me kitne jodne: ek ginti ya dono? haath se akele bracket gol karke milao.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `)` pe hamesha `close_needed--`
>   **Copy pe:** "))(" pe har ")" pe close_needed-- karo: close_needed kitna gaya? minus brackets jodna matlab? wo ")" kiske saath juda? dekh.
> - Pehle likha tha: answer akela ek counter
>   **Copy pe:** "))(" pe sirf open_needed lautao: picture me "(" bhi akela bacha tha, gina? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `)` pe hamesha `close_needed--`  ->  **Sahi:** `close_needed > 0` ho tabhi `--`, warna `open_needed++`  **Kyun:** koi open pending nahi to wo `)` extra hai; seedha `--` minus me le jaata.
> - answer akela ek counter  ->  **Sahi:** `open_needed + close_needed`  **Kyun:** dono taraf ke bache bracket insert karne padenge.
>
> </details>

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
                                            //   e.g. "())("  (sahi jawab 2):
                                            //     '(' -> close_needed 1 · ')' -> close_needed 0 (match)
                                            //     ')' -> close_needed 0 hai -> open_needed 1 (extra ')')
                                            //     '(' -> close_needed 1 -> jawab open_needed 1 + close_needed 1 = 2
                                            //     har ')' pe seedha close_needed--: 1, 0, -1, 0 -> jawab 0 (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: push 5, 3, 7 -> pop, pop -> getMin (jawab 5). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> har dabbe me "yahan tak sabse chhota kaun" bhi likh lo
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> st of {val, ?}   ya ek min variable  <- pop 7, pop 3 ke baad min kahan se laoge?
> push(val): minVal = min(st.top().second, val), st.push({val, minVal})   <- pehla push(5): khaali pe st.top() hai?
> pop: st.pop()
> getMin: st.top().second
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `push` me seedha `min(st.top().second, val)`
>   **Copy pe:** khaali stack pe push(5): min(st.top().second, 5) likho. st.top() hai bhi? dekh.
> - Pehle likha tha: ek single `min` variable
>   **Copy pe:** push 5, 3, 7 ek single min variable se: min 3. ab pop 7, pop 3: variable me kya hai, aur dabbe me bacha kya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `push` me seedha `min(st.top().second, val)`  ->  **Sahi:** `st.empty() ? val : min(st.top().second, val)`  **Kyun:** pehle push pe `top()` hota hi nahi.
> - ek single `min` variable  ->  **Sahi:** pair `{val, yahan tak ka MIN}`  **Kyun:** pop pe purana min WAPAS chahiye (`push 5,3,7 -> pop 7 -> 3 -> pop 3 -> 5`).
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: push 1, 2; pop; push 3; pop (jawab 1, 2). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> ek dabbe me daalo, doosre se nikaalo; palatne se kram ulta
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> input, output
> push(x): input me
> pop / peek:
>     input palto: hamesha  ya  sirf output.empty() pe   <- doosre pop pe output me 2 hai: palta to upar kaun?
>     x = top -> pop -> return x   ya   pop -> top       <- pehla pop: 1 lautaya ya 2?
> empty: input.empty() && output.empty()
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `output` me kuch bacha ho tab bhi `input` palta
>   **Copy pe:** push 1, 2; pop; push 3; pop: input / output do dabbe. doosre pop pe output me 2 hote hue bhi input palat do: output me upar kaun aaya, 2 nikla ya 3? dekh.
> - Pehle likha tha: `pop` me pehle `output.pop()`, phir top
>   **Copy pe:** push 1, 2 ke baad pehle pop me pehle output.pop(), phir output.top() lautao: kya lautaya, 1 ya 2? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `output` me kuch bacha ho tab bhi `input` palta  ->  **Sahi:** sirf `output.empty()` pe palto (pop aur peek dono me)  **Kyun:** naye element purane ke upar aa jaate, kram toot jaata.
> - `pop` me pehle `output.pop()`, phir top  ->  **Sahi:** `x = output.top()` bachao, phir pop, phir `return x`  **Kyun:** pop ke baad wo element gaya, top ab agla hai.
>
> </details>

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
                                            //   e.g. push1 push2 pop push3 peek  (sahi jawab 2):
                                            //     push1, push2 -> input [1,2]
                                            //     pop: output khaali -> palto -> output [2,1] (top 1) -> pop 1, output [2]
                                            //     push3 -> input [3]
                                            //     peek: output khaali NAHI -> palto mat -> top 2
                                            //     har baar palto: 3 output ke upar chadh gaya -> peek 3 (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. tokens = ["2","1","+","3","*"] likh, khaali dabba bana. number aaya: abhi uska kya kar sakte? nahi to kahan rakhoge?
> 2. operator aaya: ye kin numbers pe lagega, sabse pehle rakhe ya sabse aakhri rakhe? kitne chahiye? pehle nikla wo a hai ya b? jawab ka kya karoge, agle operator ko chahiye hoga?
> 3. aakhir me dabbe me kya bacha? sheet ke pehle picture se milao.
> 4. ab ["4","13","5","/","+"] chala. "/" pe 13 / 5 ka matlab kya, pehle kaun nikla? int division se kya bacha?
> 5. sheet ke doosre picture se milao. dekh.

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: target = 12, position = [10,8,0,5,3], speed = [2,4,1,1,3] (jawab 3). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> target ke paas wali se shuru; peeche wali raste me pakad le to ek hi fleet
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> cars {position, speed}: sort chhota pehle  ya  bada pehle?   <- kaunsi gaadi pehle dekhni?
> st: stack<int>  ya  <double>         <- waqt (target - pos) / speed: 1.5 int me kya?
> for har gaadi
>     timeTaken = (target - pos) / speed
>     if (st.empty()  ||  timeTaken  >  ya  >=  st.top())  push
>                                      <- 10 aur 8 dono ka waqt 1: 8 wali ne pakda, naya fleet?
> return st.size()
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `stack<int>`
>   **Copy pe:** stack<int> me waqt rakho: 7 wali ka 1.5 dabbe me kya baitha? 4 wali ka 1.2 us se compare karo, naya fleet bana? picture me pakdi thi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `stack<int>`  ->  **Sahi:** `stack<double>`  **Kyun:** waqt double hai; int me 1.5 -> 1 ban jaata, phir 1.2 > 1 = galat naya fleet (`[7,4],[2,5]`).
>
> </details>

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
                                                                //   e.g. target 10, position [7,4], speed [2,5]  (sahi jawab 1):
                                                                //     car 7: time = (10 - 7) / 2 = 1.5 -> push 1.5
                                                                //     car 4: time = (10 - 4) / 5 = 1.2 -> 1.2 > 1.5? nahi -> pakad li, push nahi -> 1 fleet
                                                                //     stack<int>: 1.5 kat ke 1 bana -> 1.2 > 1 haan -> alag push -> 2 (GALAT)
    for (auto &it : cars) {
        int pos = it.first;
        int speed = it.second;
        double timeTaken = (double)(target - pos) / speed;
        if (st.empty() || timeTaken > st.top())   // aage wale se zyada waqt = pakad nahi paayi = naya fleet
            st.push(timeTaken);                   // kam ya barabar = aage wale me mil gayi, push nahi
                                                  //   e.g. target 12, position [10,8,0,5,3], speed [2,4,1,1,3]  (sahi jawab 3):
                                                  //     sort (paas wali pehle): 10, 8, 5, 3, 0 -> time 1, 1, 7, 3, 12
                                                  //     10: push 1 · 8: 1 > 1? nahi -> mil gayi
                                                  //     5: 7 > 1 -> push · 3: 3 > 7? nahi -> mil gayi
                                                  //     0: 12 > 7 -> push -> stack [1,7,12] -> 3
                                                  //     >= likha: 8 ka time 1 >= 1 -> alag push -> 4 (GALAT)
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
