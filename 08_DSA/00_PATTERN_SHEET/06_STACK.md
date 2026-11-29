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
> disha galat = dry run bhi ulta ghoomta (histogram REDO_2, 38 min yahin).

> [!WARNING]
> ★ EDGE (monotonic stack): stack me INDEX rakho, value nahi (DOORI chahiye: i - st.top()).

**★ MILTE-JULTE** (histogram vs container / trapping): 00_SHURU me NAAM-SE-CONFUSE A dekh.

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



████████████████████████████████████████████████

### ▸ NEXT GREATER ELEMENT  = monotonic stack ka BASE

**SAWAAL** Ek array diya hai. Har number ke liye uske daayi taraf jo pehla usse bada number hai, wo lautao. Koi bada na mile to -1.

- **e.g.** `[2,1,2,4,3] -> [4,2,4,-1,-1]`
- **kyun:** 2 ke aage pehla bada 4 · 1 ke aage 2 · 2 ke aage 4 · 4 aur 3 ke aage koi bada nahi -> -1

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

> [!IMPORTANT]
> **CHAABI:** INDEX ka stack. Jo top curr se CHHOTA (`nums[st.top()] < nums[i]`) uska jawab = `nums[i]` -> pop.

> [!WARNING]
> **Galti:** `nums[st.top()] <= nums[i]`  ->  **Sahi:** `<` strict
> **Kyun:** barabar bada nahi hota, `<=` pe `[2,2]` me `ans[0]=2` aata, sahi -1.
>
> **Galti:** seedha `st.top()`  ->  **Sahi:** `!st.empty() &&` pehle
> **Kyun:** khaali stack pe `top()` crash.
>
> **Galti:** pop ke baad `st.top()` padha  ->  **Sahi:** pehle `topp = st.top()`, phir pop
> **Kyun:** pop ke baad `top()` badal jaata.
>
> **Galti:** loop `n-1` se `0`  ->  **Sahi:** NEXT = loop `0` se `n-1`
> **Kyun:** daaye wala aage aata hai; ulta chalaya to PREV ban jaata.
>
> **Galti:** `push(i)` while se pehle  ->  **Sahi:** `while` ke BAAD `push(i)`
> **Kyun:** pehle push kiya to top khud curr ban jaata, while chalta hi nahi.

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



████████████████████████████████████████████████

### ▸ NEXT SMALLER ELEMENT  = NEXT GREATER, sirf condition ULTI (>)

**SAWAAL** Ek array diya hai. Har number ke liye uske daayi taraf jo pehla usse chhota (strictly) number hai, wo lautao. Koi na mile to -1.

- **e.g.** `[4,5,2,10,8] -> [2,2,-1,8,-1]`
- **kyun:** 4 aur 5 ke aage pehla chhota 2 · 2 ke aage sab bade -> -1 · 10 ke aage 8 · 8 aakhri -> -1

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

> [!IMPORTANT]
> **CHAABI:** NEXT GREATER ka code hubahu, sirf `while` ki shart ULTI: `nums[st.top()] > nums[i]` (naya CHHOTA aaya to top ka jawab mila).

> [!WARNING]
> **Galti:** `nums[st.top()] >= nums[i]`  ->  **Sahi:** `>` strict
> **Kyun:** barabar chhota nahi hota, `[2,2,2]` pe saare -1 chahiye.
>
> **Galti:** loop `n-1` se `0`  ->  **Sahi:** NEXT = loop `0` se `n-1`
> **Kyun:** ulta chalaya to ye PREV smaller ban jaata.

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



████████████████████████████████████████████████

### ▸ PREVIOUS SMALLER ELEMENT  = NEXT SMALLER, sirf LOOP ULTA (right->left)

**SAWAAL** Ek array diya hai. Har number ke liye uske baayi taraf jo pehla usse chhota (strictly) number hai, wo lautao. Koi na mile to -1.

- **e.g.** `[4,5,2,10,8] -> [-1,4,-1,2,2]`
- **kyun:** 4 ke peeche kuch nahi · 5 ke peeche 4 · 2 ke peeche 4,5 bade -> -1 · 10 aur 8 ke peeche pehla chhota 2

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

> [!IMPORTANT]
> **CHAABI:** NEXT SMALLER ka code hubahu, sirf LOOP ULTA: `for (i = n-1; i >= 0; i--)` (PREVIOUS = peeche se chalna). Shart wahi `>`.

> [!WARNING]
> **Galti:** loop `0` se `n-1`  ->  **Sahi:** PREV = loop `n-1` se `0`
> **Kyun:** `0` se chalaya to ye NEXT smaller ban jaata aur dry run bhi ulta ghoomta.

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



████████████████████████████████████████████████

### ▸ NEXT SMALLER + PREV GREATER  (06/13, naya sawaal 9-Nov, ek file me dono)  = disha + shart, dono ek saath

**SAWAAL** Do function likhne hain (dono VALUE lautayein, na mile to -1, strictly):


```
(A) nextSmaller: har element ke RIGHT me pehla CHHOTA.
  e.g. [4,5,2,10,8] -> [2, 2, -1, 8, -1]
  kyun: 4 ke aage pehla chhota 2 · 5 ke aage 2 · 2 se chhota koi nahi · 10 ke aage 8 · 8 aakhri

(B) prevGreater: har element ke LEFT me pehla BADA.
  e.g. [4,5,2,10,8] -> [-1,-1, 5, -1, 10]
  kyun: 4 ke peeche kuch nahi · 5 ke peeche 4 chhota -> -1 · 2 ke peeche pehla bada 5 · 10 se bada koi nahi · 8 ke peeche 10
```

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

> [!IMPORTANT]
> **CHAABI:** sirf DISHA aur SHART dekho. NEXT = aage ka, loop `0` se `n-1`. PREV = peeche se, loop `n-1` se `0`.
>
> SMALLER: naya `nums[i]` top se CHHOTA -> `nums[i] < nums[st.top()]`. GREATER: naya top se BADA -> `nums[i] > nums[st.top()]`. Pop karo, `ans[tp] = nums[i]`.

> [!WARNING]
> **Galti:** disha ulti (NEXT `n-1 -> 0` ya PREV `0 -> n-1`)  ->  **Sahi:** NEXT `0 -> n-1`, PREV `n-1 -> 0`
> **Kyun:** ulti disha pe NEXT ki jagah PREV ban jaata, dry run bhi ulta ghoomta.
>
> **Galti:** `<=` / `>=`  ->  **Sahi:** strict `<` / `>`
> **Kyun:** barabar na chhota na bada, `[2,2,2] -> [-1,-1,-1]` dono me.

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



████████████████████████████████████████████████

### ▸ LARGEST RECTANGLE IN HISTOGRAM (LC-84)  = PREV-SMALLER + NEXT-SMALLER (INDEX store + combine)

**SAWAAL** heights[] me bars ki unchai di hai, har bar ki chaudai 1 hai. Lagaatar bars pe jo sabse bada rectangle ban sakta hai, uska area lautao.

- **e.g.** `[2,1,5,6,2,3] -> 10`
- **kyun:** bars 5 aur 6 -> height min(5,6)=5 x width 2 = 10, baaki koi bada nahi banta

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

> [!IMPORTANT]
> **CHAABI:** Har bar pe KHADE ho: PS (peeche ka chhota) + NS (aage ka chhota), INDEX store. `width = ns[i] - ps[i] - 1`, area = `heights[i] * width`, sabka max.

> [!WARNING]
> **Galti:** stack me VALUE store  ->  **Sahi:** INDEX store
> **Kyun:** width index se banti hai.
>
> **Galti:** nS ka default `-1`  ->  **Sahi:** nS default `n` (array ka size), PS ka `-1`
> **Kyun:** right ki deewar aakhri bar ke BAAD hai; `-1` pe `[2,4]` me width minus aati.
>
> **Galti:** `heights[st.top()] >= heights[i]`  ->  **Sahi:** `>` strict
> **Kyun:** `>=` pe barabar wala bhi stopper, `[3,3,3,3]` pe har width 1 -> 3, sahi 12.
>
> **Galti:** width `ns - ps - 1 - 1`  ->  **Sahi:** `ns - ps - 1`
> **Kyun:** bars `ps+1` se `ns-1` tak, `-1` sirf EK baar (`4-2-1=1` sahi, `4-2-1-1=0` galat).
>
> **Galti:** PS ka loop `0 -> n-1`  ->  **Sahi:** NS `0 -> n-1`, PS `n-1 -> 0` (next / prev, smaller / greater chaaron me yahi; sirf while ka sign badalta)
> **Kyun:** ulti disha pe dry run bhi ulta ghoomta aur PREV ki jagah NEXT ban jaata.
>
> **Galti:** shart ulti `heights[i] > heights[top]`  ->  **Sahi:** `heights[top] > heights[i]` (NS, PS dono me)
> **Kyun:** ulta sign = next GREATER; PS ko 0 se isi shart pe chalaya to `[2,1,5,...]` me 5 ne 1 aur 0 dono kaat diye (`ans[0] = ans[1] = 2`, sahi -1).
>
> **Galti:** "2 ka jawab abhi kahan se laaun, stack to khaali hai?"  ->  **Sahi:** stack khaali to bas push, default pehle se bhara (NS = n, PS = -1)
> **Kyun:** stack = jawab ka INTEZAAR karne walon ki line; CHHOTA aaya tab unka jawab milta -> pop karke ans bharo.
>
> **Galti:** "pop karke bharo" aur "pehle bekaar nikaalo, phir top hi jawab" dono tareeke mila diye  ->  **Sahi:** ek hi tareeka (yahan pop karke bharo)
> **Kyun:** doosra tareeka ULTI disha chalta, mila ke disha galat ho jaati.

**CODE**
```cpp
vector<int> nextSmaller(vector<int> &heights) {
    int n = heights.size();
    stack<int> st;
    vector<int> ans(n, n);                  // ★ default n (-1 NAHI): right ki bahar deewar
    for (int i = 0; i < n; i++) {
        while (!st.empty() && heights[st.top()] > heights[i]) {   // ★ > strict: [3,3,3,3] >= -> 3, > -> 12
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



████████████████████████████████████████████████

### ▸ MAXIMAL RECTANGLE (LC-85, 2D)  = LC-84 ka 2D bhai (har row = histogram)

**SAWAAL** 0 aur 1 ki 2D matrix di hai. Sirf 1 se bhara hua sabse bada rectangle kitna bada hai, uska area lautao.

- **e.g.** `[[1,0,1,0,0],[1,0,1,1,1],[1,1,1,1,1],[1,0,0,1,0]] -> 6`
- **kyun:** row 1 aur row 2 me col 2,3,4 sab 1 -> 2 row x 3 col = 6

```
       c0 c1 c2 c3 c4
 r0  [ 1  0  1  0  0 ]
 r1  [ 1  0 [1  1  1]]
 r2  [ 1  1 [1  1  1]]
 r3  [ 1  0  0  1  0 ]
[ ] wala seedha dabba = 6. Saare 1 jude hue hain (13), par wo dabba nahi, tedha tukda hai -> nahi ginte
```

> [!IMPORTANT]
> **CHAABI:** Har row = histogram: `matrix[i][j] == 1` to `heights[j] += 1`, warna `heights[j] = 0`; har row ke BAAD `largestRectangleArea(heights)` call, sabka max.

> [!WARNING]
> **Galti:** grid + 1 / 0 dekh ke DFS  ->  **Sahi:** har row = histogram (har column me lagaatar kitne 1), stack wala `largestRectangleArea`
> **Kyun:** DFS jude hue SAARE 1 gin leta, shape kaisi bhi ho (upar e.g. me 13, jawab 6); RECTANGLE = seedhi deewar. DFS tab jab "jude hue 1, shape kuch bhi" (islands).
>
> **Galti:** LeetCode pe `int` matrix aur `== 1`  ->  **Sahi:** `vector<vector<char>>` aur `matrix[i][j] == '1'`
> **Kyun:** LeetCode pe matrix char ki aati (neeche code teri file jaisa int + `== 1`).
>
> **Galti:** 0 aane pe `heights[j]` reset nahi  ->  **Sahi:** `heights[j] = 0`
> **Kyun:** column toot gaya, upar wale 1 ab rectangle me nahi jud sakte.
>
> **Galti:** `largestRectangleArea` j-loop ke andar  ->  **Sahi:** j-loop ke BAHAR, har row ke baad
> **Kyun:** andar call kiya to adhoori row ki heights pe chalta.
>
> **Galti:** `heights(row, 0)`  ->  **Sahi:** `heights(col, 0)`
> **Kyun:** har COLUMN ki running height chahiye.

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



████████████████████████████████████████████████

### ▸ DAILY TEMPERATURES  = NEXT GREATER, ans me VALUE nahi DISTANCE (i - top)

**SAWAAL** temps[] me har din ka taapmaan diya hai. Har din ke liye batao ki kitne din baad pehla usse garam din aata hai. Garam din kabhi na aaye to 0.

- **e.g.** `[73,74,75,71,69,72,76,73] -> [1,1,4,2,1,1,0,0]`
- **kyun:** 75 (din 2) ke baad pehla zyada 76 din 6 pe -> 6-2 = 4 · 76 ke baad koi zyada nahi -> 0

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

> [!IMPORTANT]
> **CHAABI:** NEXT GREATER ka code, ans me VALUE nahi DISTANCE: `ans[tp] = i - tp`.

> [!WARNING]
> **Galti:** `ans(n, -1)`  ->  **Sahi:** `ans(n, 0)`
> **Kyun:** garam din na mile to 0 maanga hai.
>
> **Galti:** `temps[st.top()] <= temps[i]`  ->  **Sahi:** `<` strict
> **Kyun:** barabar taapmaan garam nahi.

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



████████████████████████████████████████████████

### ▸ NEXT GREATER ELEM II  = NEXT GREATER + CIRCULAR (2n loop, i % n)

**SAWAAL** Ek gol (circular) array diya hai, matlab aakhri number ke baad phir pehla number aata hai. Har number ka agla bada number lautao, na mile to -1.

- **e.g.** `[1,2,3,4,3] -> [2,3,4,-1,4]`
- **kyun:** aakhri 3 ke aage kuch nahi, ghoom ke shuru me 1,2,3,4 -> pehla bada 4 · 4 se bada kahin nahi -> -1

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

> [!IMPORTANT]
> **CHAABI:** NEXT GREATER + CIRCULAR: loop `2 * n` tak, har jagah `i % n` (compare, ans, push).

> [!WARNING]
> **Galti:** `st.push(i)`  ->  **Sahi:** `st.push(i % n)`
> **Kyun:** `i >= n` pe index bahar.
>
> **Galti:** `ans` size `2n`  ->  **Sahi:** size `n`
> **Kyun:** jawab sirf `n` asli index ka chahiye.
>
> **Galti:** `ans[i] = ...`  ->  **Sahi:** `ans[tp] = nums[i % n]`
> **Kyun:** jawab TOP wale ka mila hai, curr ka nahi.
>
> **Galti:** loop `n` tak  ->  **Sahi:** loop `2 * n` tak
> **Kyun:** `[1,2,1]` me aakhri 1 ka jawab doosre chakkar me milta.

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



████████████████████████████████████████████████

### ▸ ONLINE STOCK SPAN (LC-901)  = monotonic-stack + SUM-span DELTA

**SAWAAL** Share ke daam ek-ek karke aate hain (next(price) call). Har call pe span lautao: aaj ko milake peeche kitne lagaatar din ka daam aaj ke daam se kam ya barabar tha.

- **e.g.** `next: 100,80,60,70,60,75,85 -> 1,1,1,2,1,4,6`
- **kyun:** 75 aaya -> peeche 60,70,60 sab \<= 75, phir 80 bada -> ruk -> 75,60,70,60 = 4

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

> [!IMPORTANT]
> **CHAABI:** Stack me INDEX nahi, PAIR `{price, span}`. Peeche ke sasta din pop karo aur pop wale ka span JODO; phir `{price, span}` push.

> [!WARNING]
> **Galti:** `st.top().first < price`  ->  **Sahi:** `<=`
> **Kyun:** barabar daam wala din bhi span me.
>
> **Galti:** `span = 0`  ->  **Sahi:** `span = 1`
> **Kyun:** aaj ka din khud bhi span me.
>
> **Galti:** pop pe `span += st.top().second` bhool gaya  ->  **Sahi:** pop se pehle `span += st.top().second`
> **Kyun:** wo din apne peeche ke din pehle hi nigal chuka hai.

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



████████████████████████████████████████████████

### ▸ VALID PARENTHESES

**SAWAAL** Ek string me sirf ( ) [ ] { } hain. true lautao agar har khulne wala bracket sahi type ke bracket se aur sahi kram me band hota hai, warna false.

- **e.g.** `"{[]}" -> true · "([)]" -> false`
- **kyun:** "([)]" me ( khula, [ khula, par ) aaya jabki sabse upar [ khula hai -> match nahi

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

> [!IMPORTANT]
> **CHAABI:** Opening -> push. Closing -> stack khaali to `false`, warna top pop karke type milao. End me `return st.empty()`.

> [!WARNING]
> **Galti:** closing pe seedha `st.top()`  ->  **Sahi:** pehle `if (st.empty()) return false`
> **Kyun:** closing aaya aur koi khula nahi = invalid, aur khaali pe `top()` crash.
>
> **Galti:** end me `return true`  ->  **Sahi:** `return st.empty()`
> **Kyun:** khula bracket bacha to false chahiye (`"" -> true` bhi isi se).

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



████████████████████████████████████████████████

### ▸ MIN STACK

**SAWAAL** Ek stack banao jisme push(val), pop(), top() aur getMin() chaaron O(1) me chalein. getMin() stack me abhi ka sabse chhota number deta hai.

- **e.g.** `push(-2) push(0) push(-3) getMin() -> -3 · pop() · top() -> 0 · getMin() -> -2`
- **kyun:** -3 pop hone ke baad stack me [-2,0] bacha -> upar 0, sabse chhota -2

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

> [!IMPORTANT]
> **CHAABI:** Pair `{val, yahan tak ka MIN}` push -> `getMin() = st.top().second`, koi scan nahi. Pop pe purana min apne aap wapas.

> [!WARNING]
> **Galti:** `push` me seedha `min(st.top().second, val)`  ->  **Sahi:** `st.empty() ? val : min(st.top().second, val)`
> **Kyun:** pehle push pe `top()` hota hi nahi.
>
> **Galti:** ek single `min` variable  ->  **Sahi:** pair `{val, yahan tak ka MIN}`
> **Kyun:** pop pe purana min WAPAS chahiye (`push 5,3,7 -> pop 7 -> 3 -> pop 3 -> 5`).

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



████████████████████████████████████████████████

### ▸ MIN ADD MAKE VALID  = VALID PARENTHESES ka counter wala (stack nahi)

**SAWAAL** Ek string me sirf '(' aur ')' hain. Kam se kam kitne bracket jodne padenge taaki string valid ho jaaye, wo ginti lautao.

- **e.g.** `"()))((" -> 4`
- **kyun:** pehla () theek · agle do ')' ka koi '(' nahi -> 2 · aakhri do '(' band nahi hue -> 2 · total 4

> [!IMPORTANT]
> **CHAABI:** Do counter: `(` -> `close_needed++`; `)` -> pending open ho to `close_needed--`, warna `open_needed++`. Answer = dono ka JOD.

> [!WARNING]
> **Galti:** `)` pe hamesha `close_needed--`  ->  **Sahi:** `close_needed > 0` ho tabhi `--`, warna `open_needed++`
> **Kyun:** koi open pending nahi to wo `)` extra hai; seedha `--` minus me le jaata.
>
> **Galti:** answer akela ek counter  ->  **Sahi:** `open_needed + close_needed`
> **Kyun:** dono taraf ke bache bracket insert karne padenge.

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



████████████████████████████████████████████████

### ▸ QUEUE USING STACKS (LC 232)  — Walmart R2 me aaya ("fully working code")

**SAWAAL** Sirf stack (push, pop, top, empty) ka use karke ek queue (pehle aaya, pehle gaya) banao: push(x) peeche daalta hai, pop() aage wala nikaalta hai, peek() aur empty() bhi chahiye.

- **e.g.** `push(1) push(2) peek() -> 1 · pop() -> 1 · push(3) pop() -> 2 · pop() -> 3 · empty() -> true`
- **kyun:** queue me jo pehle aaya wahi pehle nikalta -> 1, phir 2, phir 3, ab khaali

> [!IMPORTANT]
> **CHAABI:** Do stack: `push` -> `input`; `pop` / `peek` -> `output` se. `output` KHAALI ho tabhi poora `input` palto (har element ek hi baar palta = amortized O(1)).

> [!WARNING]
> **Galti:** `output` me kuch bacha ho tab bhi `input` palta  ->  **Sahi:** sirf `output.empty()` pe palto (pop aur peek dono me)
> **Kyun:** naye element purane ke upar aa jaate, kram toot jaata.
>
> **Galti:** `pop` me pehle `output.pop()`, phir top  ->  **Sahi:** `x = output.top()` bachao, phir pop, phir `return x`
> **Kyun:** pop ke baad wo element gaya, top ab agla hai.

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



████████████████████████████████████████████████

### ▸ EVALUATE REVERSE POLISH NOTATION (LC 150)

**SAWAAL** String ka array tokens: har token ek number (minus wala bhi, "-11") ya operator (+ - \* /). Operator apne dono number ke BAAD aata hai. Poore hisaab ka jawab lautao; "/" zero ki taraf kaato.

- **e.g.** `["2","1","+","3","*"] -> 9 · ["4","13","5","/","+"] -> 6`
- **kyun:** (2 + 1) \* 3 = 9 · 4 + (13 / 5) = 4 + 2 = 6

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



████████████████████████████████████████████████

### ▸ CAR FLEET (LC 853)  = sawaal greedy jaisa (sort + waqt), stack bas fleet ginne ko

**SAWAAL** Ek-lane sadak, manzil target pe. Gaadi i position[i] pe, speed[i] se chalti. Overtake nahi: tez gaadi aage wali dheemi ko pakde to uske peeche usi speed se = ek FLEET (manzil pe saath pahunche to bhi ek). Kitne fleet pahunchenge?

- **e.g.** `target=12, position=[10,8,0,5,3], speed=[2,4,1,1,3] -> 3 · target=10, [7,4], [2,5] -> 1`
- **kyun:** 10 aur 8 dono 1 ghante -> ek · 0 akela 12 ghante · 5 aur 3 dono 7 ghante -> ek
- **kyun:** 7 wali 1.5, 4 wali 1.2 -> peeche wali pakad leti -> ek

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

> [!IMPORTANT]
> **CHAABI:** har gaadi ka waqt = `(target - position) / speed`, aur gaadiyan position ke hisaab se BADE se CHHOTE (manzil ke paas wali pehle). Peeche wali ka waqt aage wale fleet se zyada = naya fleet, warna usi me mil gayi.

> [!WARNING]
> **Galti:** `stack<int>`  ->  **Sahi:** `stack<double>`
> **Kyun:** waqt double hai; int me 1.5 -> 1 ban jaata, phir 1.2 > 1 = galat naya fleet (`[7,4],[2,5]`).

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
