## PATTERN 6 — STACK

> [!CAUTION]
> ## Arpan bhai, ye STACK hai.
>
> **BROAD IDEA:** stack = LIFO. "kholo push, band karo pop-match" · ya MONOTONIC (next-greater/smaller).
>
> **Aasaan shabdon me:** do roop: brackets me "khola to push, band kiya to pop karke milao". Ya MONOTONIC: har element ka agla / pichhla bada ya chhota.
>
> **Yaad hai?** 7-Dec tune kaha tha: next greater me lagta tha element aage nikal gaya, jawab kab milega. Par index stack me daalo, jawab baad me apne aap mil jaata hai. Dry run pe bharosa.

**Is file ke upar:** KAB · disha (loop kidhar se) · value ya index · ek dhaancha

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** brackets match · "har element ka agla / pichhla bada ya chhota" · span · histogram

<br>

---

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **DISHA (NEXT / PREV me loop kidhar se):**
>
> $\color{orange}{\textbf{NEXT}}$  (smaller / greater)  ->  $\color{orange}{\textbf{loop 0 se n-1}}$
>
> $\color{lime}{\textbf{PREV}}$  (smaller / greater)  ->  $\color{lime}{\textbf{loop n-1 se 0}}$
>
> Arpan (9-Nov raat): "previous ko yaad karne ki zaroorat hi nahi. PREVIOUS = peeche se chalna, to loop ulta (n-1 se 0).
> NEXT = aage ka, to 0 se. Bas ye yaad rakho."

<br>

---

<br>

### SKELETON (ek hi, 3 cheez badalti)

1. **cmp:** `<` = GREATER dhoondh rahe, `>` = SMALLER (ulta lagta: top ko jab curr hara de). sign (< ya >) copy-pen pe ek dry run me pakad me aata ("chhota aaya to kise pop?"). **Ye nishaan tab jab TOP pehle likha:** SMALLER = `nums[st.top()] > nums[i]`. `i` pehle likha to nishaan palat jaata: `nums[i] < nums[st.top()]`. Dono ek hi baat ([2, 1]: 2 > 1, ya 1 < 2): chhota aaya, bade ko pop karo.
2. **ans me kya:** VALUE (next greater / smaller) · DISTANCE `i - top` (daily temp, isliye stack me INDEX) · INDEX (histogram)
3. **disha:** next = `0..n-1` · prev = `n-1..0` (loop ulta, upar RUK) · circular = 2n loop, `i % n`

<br>

---

<br>

**★ NAAM KA CHAKKAR (videos me alag naam, cheez EK):**

| Hamara naam | Aditya Verma / MIK | Kuch aur videos |
|---|---|---|
| **PS** (Previous Smaller, left me pehla chhota) | **NSL** (Next Smaller to Left) | **PSE** (Previous Smaller Element) |
| **NS** (Next Smaller, right me pehla chhota) | **NSR** (Next Smaller to Right) | **NSE** (Next Smaller Element) |
| barabar pe bhi ruko | | **PSEE / NSEE** (Smaller **or Equal**) |
| Greater wale | **NGL / NGR** | **PGE / NGE** |

Arpan (17-Dec): "NSL = mera PS, NSR = mera NS, jo maine pehle hi nikaal rakhe."

<br>

---

<br>

**★ MILTE-JULTE** (histogram vs container / trapping): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE A dekh.

**★ YAHAN NAHI MILEGI:** generate parentheses   ->  PATTERN 16 (BACKTRACKING)
valid-parentheses CHECK karta hai (stack) · generate BANATA hai (choose/un-choose)



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: MONOTONIC STACK  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 10 sawaal EK HI PARIVAAR ke: Next Greater Element -> Daily Temperatures (LC-739) -> Next Greater Element II (LC-503) -> Next Smaller Element -> Previous Smaller Element -> Next Smaller + Prev Greater -> Largest Rectangle in Histogram (LC-84) -> Sum of Subarray Minimums (LC-907) -> Maximal Rectangle (LC-85) -> Online Stock Span (LC-901).**
>
> Stack me INDEX, jawab baad me apne aap milta.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ NEXT GREATER ELEMENT

**SAWAAL**

Ek array diya hai.
Har number ke liye uske right me jo pehla usse bada number hai, wo lautao.
Koi bada na mile to -1.

**Example 1**
```
Input:  nums = [2,1,2,4,3]
Output: [4,2,4,-1,-1]
Kyun:   index :  0  1  2  3  4
        nums  :  2  1  2  4  3
        2 ke aage pehla bada 4 (1 chhota, 2 barabar, bada nahi) · 1 ke aage 2 · 2 ke aage 4
        4 aur 3 ke aage koi bada nahi -> -1
```

**Example 2**
```
Input:  nums = [1,3,2,4]
Output: [3,4,4,-1]
Kyun:   1 ke aage 3 · 3 ke aage 2 chhota, phir 4 · 2 ke aage 4 · 4 aakhri -> -1
```

**Example 3**
```
Input:  nums = [5,4,3]
Output: [-1,-1,-1]
Kyun:   ghat-ta hua array: har number ke aage sab chhote, kisi ka bada nahi.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `nums[st.top()] <= nums[i]` · seedha `st.top()` (khaali pe crash) · pop ke baad `st.top()` padha · loop `n-1` se `0` (PREV ban jaata) · `push(i)` while se pehle
>
> 8-Apr pehla solve: stack me VALUE daali, index nahi, aur jawab `ans[i]` me likha (jawab top wale ka tha) · `if` (ek hi pop): i = 3 pe 10 aaya, 2 nikla par 5 reh gaya -> `while` · poochha "2 to 5 se chhota, use daalo hi kyun?" -> 2 ka jawab bhi aage (10) milta, har number push
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Next Greater Element):** stack me VALUE daali, aur jawab `ans[i]` me likha (8-Apr).
>
> **Raasta:** nums = [4, 5, 2, 10, 8]. Ungli i = 1 (5) pe.
>
> - Abhi kise jawab mila, 4 ko ya 5 ko?
> - Wo jawab kis index pe jaana chahiye? Galat wale `ans[i]` ne kis index pe likha?
> - Stack me VALUE 4 padi ho to uska index pata chalega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 4 ko mila, yaani TOP ko.
> - Index 0 pe jaana chahiye. `ans[i]` ne index 1 pe likh diya.
> - Nahi chalega. Isliye stack me INDEX rakho, aur `ans[topp] = nums[i];`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Next Greater Element, Daily Temperatures LC-739):** `while` ki jagah `if` socha, ek hi pop.
>
> **Raasta:** wahi nums. Ungli i = 3 (10) pe. Stack me neeche 5, upar 2. 2 nikal gaya.
>
> - Ab top pe kaun hai? Wo bhi 10 se chhota hai kya?
> - `if` se 5 ko jawab mila?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 5. Wo bhi 10 se chhota hai, use bhi nikaalna hai.
> - Nahi mila, -1 reh gaya (sahi 10). Isliye `while`.
>
> </details>

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

<details><summary>DRY-RUN [2,1,2,4,3] (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (tera hi code; nums copy pe likh, phir har line ke neeche wala index chala; atka tabhi neeche CODE khol)
>
> ```
> index :   0    1    2    3    4
> nums  :   4    5    2   10    8         (har number ke RIGHT me pehla bada)
> ans   :   5   10   10   -1   -1
>
> ans = nums.size() jitna, saare -1       -1 kyun: right me bada na mile wo -1 hi rahe
>
> stack<int> st, isme INDEX               value nahi: warna pata nahi ans me kahan likhna
>                                         <- YAHAN FISLA THA
>
> i = 0 se n - 1 tak loop                 left se right kyun: jawab RIGHT me hai, wo baad me aaye
>                                         <- YAHAN FISLA THA (ulta chala to PREV ban jaata)
>
>     while (!st.empty() && nums[st.top()] < nums[i])
>
>         i = 1 (5)      top 4 < 5 haan       4 ko uska bada mil gaya, andar jao
>         i = 2 (2)      top 5 < 2 nahi       5 abhi intezaar kare
>
>         < kyun, <= nahi: [2, 2] me doosra 2 pehle 2 se bada nahi     <- YAHAN FISLA THA
>
>         topp = st.top();                pehle bachao, pop ke baad top badal jaata
>         st.pop();
>         ans[topp] = nums[i];            jawab TOP ka, ans[i] nahi     <- YAHAN FISLA THA
>
>             i = 1 (5)      ans[0] = 5       4 ka jawab 5
>
>     st.push(i);                         while ke BAAD, har number push     <- YAHAN FISLA THA
>
>             i = 2 (2)      chhota hai phir bhi push, uska jawab bhi aage 10 milega
>
> return ans;                             10 aur 8 ko bada mila hi nahi, -1
> ```
>
> <details><summary>Poora dry run (khol)</summary>
>
> ```
> index :   0    1    2    3    4
> nums  :   4    5    2   10    8
>
> while (!st.empty() && nums[st.top()] < nums[i])
>
>         i         stack       top < aaya ?                                       push ke baad
>         0 (4)     [ ]         khaali          kisi ko jawab nahi dena            [0]
>         1 (5)     [0]         4 < 5  haan     ans[0] = 5     4 ko bada mila      [1]
>         2 (2)     [1]         5 < 2  nahi     5 abhi intezaar kare               [1 2]
>         3 (10)    [1 2]       2 < 10 haan     ans[2] = 10    2 ko mila
>                   [1]         5 < 10 haan     ans[1] = 10    5 ko bhi mila       [3]
>         4 (8)     [3]         10 < 8 nahi     10 abhi intezaar kare              [3 4]
>
>         while kyun, if nahi: i = 3 pe if se sirf 2 nikalta, 5 reh jaata     <- YAHAN FISLA THA
>         !st.empty() pehle kyun: khaali pe st.top() crash
>
> stack me bache 3 (10) aur 4 (8), koi bada mila hi nahi = -1
> ```
>
> </details>
>
> - **BRUTE SE KAISE NIKLA** (Arpan, 5-Dec): [2,1,2,4,3] pe index aage bhaagta, jinka jawab abhi nahi mila (pehle 2, phir 1) unhe kahin RAKHNA padega. i = 2 pe 2 aaya to sabse pehle 1 ka jawab mila = jo ABHI daala wahi pehle chahiye = stack. (Pattern pehle se dimaag me tha isliye seedha stack pe kooda; kabhi kiya hi na ho to array / deque pe bhatakte.)
> - **Arpan (8-Apr, pehla solve, isi [4,5,2,10,8] pe):** "dry run karke pata chala ki `if` ki jagah `while` laga, aur stack me index daalo, `ans[st ka index] = nums[i]`."

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **stack kyun:** jo sabse baad me rakha, wahi sabse pehle hata (10 aaya to pehle 2 gaya, phir 5).
> - **baad me jawab kyun:** 4 pe khade ho to uska bada abhi dikha nahi. Index rakh lo, bada aayega to khud jawab de dega.
> - **`<` kyun:** aaya hua bada ho tabhi top ko jawab mila.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> nextGreater(vector<int> &nums) {
    vector<int> ans(nums.size(), -1);       // -1 init: right bada na mile wo -1 hi rahe
    stack<int> st;                          // ★ INDEX rakho: ans[topp] me likhne ko position chahiye
    for (int i = 0; i < nums.size(); i++) { // left->right: right wala bada aage aayega
        while (!st.empty() && nums[st.top()] < nums[i]) {   // ★ !empty pehle (warna top() crash)
                                                            // ★ while, if NAHI: [4,5,2,10,8] me i=3 pe 10 aaya, if se sirf 2 nikla, 5 reh gaya (5 ka jawab -1, sahi 10)
            int topp = st.top();            // < : curr BADA -> top ko jawab mila. ★ <= nahi: [2,2] pe ans[0]=2, sahi -1
            st.pop();                       // top pehle bachao: pop ke baad top() badal jaata
            ans[topp] = nums[i];
        }
        st.push(i);                         // ★ while ke BAAD push: curr ab apne jawab ka intezaar kare
    }
    return ans;                             // stack me bache = koi bada nahi = -1 (init)
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche ke nau bhai me. Kyun wahi: har ek me har element ka agla / pichhla PEHLA bada ya chhota chahiye.
> ```
> bhai                             sawaal ek line me
> Next Smaller Element             right me pehla chhota
> Previous Smaller Element         left me pehla chhota
> Next Smaller + Prev Greater      right me pehla chhota, aur left me pehla bada
> Daily Temperatures               kitne din baad pehla garam din
> Next Greater Element II          array gol hai, ghoom ke bhi agla bada
> Largest Rectangle in Histogram   bars pe sabse bada rectangle
> Sum of Subarray Minimums         har subarray ka min, sabka sum
> Maximal Rectangle                0 / 1 ki matrix me sirf 1 wala sabse bada rectangle
> Online Stock Span                aaj ko milake peeche kitne lagaatar din daam kam ya barabar
> ```
>
> Ab ZANJEER: har ek pichhle se nikalta hai, sirf "kya badla":
> ```
> Next Greater Element
>     -> Next Smaller Element           bas shart ULTI:  nums[st.top()] > nums[i]
>
>     -> Previous Smaller Element       Next Smaller hi, bas loop ULTA:
>                                       for (int i = nums.size() - 1; i >= 0; i--)
>
>     -> Next Smaller + Prev Greater    do function:
>
>                                       Next Smaller  = upar wala hi, seedha loop
>                                           for (int i = 0; i < n; i++)
>                                               while (!st.empty() && nums[i] < nums[st.top()])
>
>                                       Prev Greater  = Next Greater hi (shart wahi), bas loop ULTA
>                                           for (int i = n - 1; i >= 0; i--)
>                                               while (!st.empty() && nums[i] > nums[st.top()])
> ```
>
> ```
> Next Greater Element
>     -> Daily Temperatures (LC-739)    value ki jagah DISTANCE:  ans[tp] = i - tp;
>                                       default 0:  ans(n, 0)     (garam din na mile to 0)
>
>     -> Next Greater Element II        do CHAKKAR:  for (int i = 0; i < 2 * n; i++)
>        (LC-503)                           while (!st.empty() && nums[st.top()] < nums[i % n])
>                                               ans[tp] = nums[i % n];
>                                           st.push(i % n);       (push me bhi i % n)
>                                       ans ka size n hi, 2n nahi:  ans(n, -1)
> ```
>
> ```
> Largest Rectangle in Histogram (LC-84)          <- Next Smaller + Previous Smaller, dono saath
>                                                    ans me INDEX:  ans[tp] = i;
> Sum of Subarray Minimums (LC-907)               <- Histogram ke PS / NS hi. Bas width nahi, GINTI
> Maximal Rectangle (LC-85)                       <- Histogram hi, har ROW zameen
> Online Stock Span (LC-901)            stack me {price, span} ki JODI, index nahi
> ```

**Milte-julte (mann ho to):** LC-496 Next Greater Element I



<br>

<p align="center">████████████████</p>

<br>

### ▸ DAILY TEMPERATURES (LC-739)

**SAWAAL**

temps[] me har din ka temperature diya hai.
Har din ke liye batao ki kitne din baad pehla usse garam din aata hai.
Garam din kabhi na aaye to 0.

**Example 1**
```
Input:  temps = [73,74,75,71,69,72,76,73]
Output: [1,1,4,2,1,1,0,0]
Kyun:   din   :  0   1   2   3   4   5   6   7
        temps : 73  74  75  71  69  72  76  73
        75 (din 2) ke baad pehla zyada 76 din 6 pe -> 6-2 = 4
        71 (din 3) ke baad pehla zyada 72 din 5 pe -> 5-3 = 2
        76 aur aakhri 73 ke baad koi zyada nahi -> 0
```

**Example 2**
```
Input:  temps = [30,40,50,60]
Output: [1,1,1,0]
Kyun:   har din ke agle hi din zyada garmi -> 1. Aakhri din ke baad koi din nahi -> 0.
```

**Example 3**
```
Input:  temps = [30,60,90]
Output: [1,1,0]
Kyun:   30 ke agle din 60, 60 ke agle din 90 -> 1, 1. 90 ke baad kuch nahi -> 0.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `ans(n, -1)` · `temps[st.top()] <= temps[i]` (barabar garam nahi)
>
> Pehle `if` socha (ek hi baar pop). Par ek garam din aate hi peeche ke KAI din ek saath garam milte, isliye `while`.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Daily Temperatures, LC-739):** `ans(n, -1)` rakha tha.
>
> **Raasta:** temps = [30, 60, 90]. Ungli 90 pe. Uske baad koi garam din nahi.
>
> - Galat wale me 90 ka jawab kya reh gaya?
> - Sawaal dobara padh: garam din na aaye to kya lautana hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - -1 reh gaya.
> - 0 lautana hai. Isliye `ans(n, 0)`.
>
> </details>

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar NEXT GREATER ka bhai.
- Next greater me pop karte waqt ans me bade wale ki VALUE likhi thi. Yahan sawaal kya maangta hai, aur wo nikaalne ke liye haath me kya hona chahiye?
- copy pe [73,74,75] chala: 74 aaya to 73 ka jawab kya likhoge, aur wo ginti kis se banayi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala NEXT GREATER hi copy kar, bas do jagah badla
>
> ```
> index :   0    1    2    3    4    5    6    7
> temps :  73   74   75   71   69   72   76   73        (har din ke baad kitne din me pehla GARAM din)
> ans   :   1    1    4    2    1    1    0    0
>
>
> badla 1: ans(n, 0)              0 kyun, -1 nahi: garam din na mile to 0     <- YAHAN FISLA THA
>         din 6 (76)     ans = 0          uske baad koi garam din nahi aaya
>
>
> badla 2: ans[tp] = i - tp;      garmi nahi, kitne din baad
>                                 (Next Greater me yahan ans[topp] = nums[i] tha)
>                                 index kyun rakha: din ka farak index se hi nikalta
>         i = 5 (72)     top din 3 (71), 71 < 72 haan      ans[3] = 5 - 3 = 2
>
>
> baaki sab NEXT GREATER wala:    while (!st.empty() && temps[st.top()] < temps[i])
>                                 < kyun, <= nahi: barabar temperature garam nahi
>                                 <- YAHAN FISLA THA
> ```
>
> - **Arpan (19-Jun):** "for loop chala, bada element aaye to chhota pop kar do, koi chhota element nahi rakhna." · "73 ke liye 73 warmer nahi, bada hi milna hai."
>
> Yaad aaya? Daily Temperatures me stack me temperature (value) ki jagah INDEX kyun? (`[73, 74, 75, 71, 69, 72, 76, 73]` pe soch)
>
> <details><summary>Soch liya? Ab milao (Arpan, 18-Dec sheet revise)</summary>
>
> Jawab me DISTANCE nikaalna hai: kitne din baad garmi badhi. Distance `i - tp` sirf index se nikalta, value se nahi.
>
> </details>

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> dailyTemperatures(vector<int> &temps) {
    int n = temps.size();
    vector<int> ans(n, 0);                  // 0 init (-1 nahi): garam din na mile to 0
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && temps[st.top()] < temps[i]) {   // < strict: barabar = garam nahi
                                                              // ★ while, if NAHI: ek garam din aate hi peeche ke KAI din ek saath garam milte
                                                              //   72 aaya to 69 aur 71 dono nikle; if hota to 71 reh jaata (jawab 0, sahi 2)
            int tp = st.top();
            st.pop();
            ans[tp] = i - tp;               // ★ VALUE nahi, DISTANCE (kitne din baad)
        }
        st.push(i);
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar NEXT GREATER me.

**Milte-julte (mann ho to):** LC-1019 Next Greater Node In Linked List



<br>

<p align="center">████████████████</p>

<br>

### ▸ NEXT GREATER ELEMENT II (LC-503)

**SAWAAL**

Ek gol (circular) array diya hai, matlab aakhri number ke baad phir pehla number aata hai.
Har number ka agla bada number lautao, na mile to -1.

**Example 1**
```
Input:  nums = [1,2,3,4,3]
Output: [2,3,4,-1,4]
Kyun:   1 ke aage 2 · 2 ke aage 3 · 3 ke aage 4
        4 se bada kahin nahi -> -1
        aakhri 3 ke aage kuch nahi, ghoom ke shuru me 1,2,3,4 -> pehla bada 4
```

**Example 2**
```
Input:  nums = [5,4,3,2,1]
Output: [-1,5,5,5,5]
Kyun:   5 sabse bada -> -1.
        4,3,2,1 ke aage sab chhote, par ghoom ke shuru me 5 milta -> sabka 5.
```

**Example 3**
```
Input:  nums = [3,3]
Output: [-1,-1]
Kyun:   ghoom ke bhi sirf doosra 3 milta, barabar hai, bada nahi -> dono -1.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `st.push(i)` (i >= n pe bahar) · `ans` size `2n` · `ans[i] = ...` (jawab top ka) · loop `n` tak
>
> 15-Jul pehla solve: `mod` lagaya par loop sirf `n` tak, to `i % n` kabhi ghooma hi nahi (i hamesha n se chhota)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Next Greater Element II, LC-503):** loop sirf `n` tak chalaya, `i % n` kabhi ghooma hi nahi (15-Jul).
>
> **Raasta:** nums = [1, 2, 1]   (sahi [2, -1, 2]). Ungli aakhri 1 pe. Uska bada 2 index 1 pe baitha hai.
>
> - Loop n = 3 pe ruka. Aakhri 1 ka jawab kya reh gaya?
> - Wo 2 dobara dikhe, iske liye i ko kahan tak chalna padega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - -1 reh gaya (sahi 2).
> - i = 4 tak. Isliye loop `2 * n` tak:
>
> ```
> i = 3    3 % 3 = 0    nums[0] = 1    1 < 1 ?  nahi
> i = 4    4 % 3 = 1    nums[1] = 2    1 < 2 ?  haan  ->  ans[2] = 2
> ```
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Next Greater Element II, LC-503):** `st.push(i)` likha tha.
>
> **Raasta:** wahi nums, i = 3. Stack me 3 daala. Agle round me `nums[st.top()]` = nums[3] padha.
>
> - Array me index 3 hai kya?
> - 3 ka asli index kitna?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Hai hi nahi, aakhri index 2.
> - 3 % 3 = 0. Isliye `st.push(i % n);`
>
> </details>

<details><summary>Gol array + dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar NEXT GREATER ka bhai.
- Next greater me loop ek baar chala aur aakhri wale ka jawab -1 reh gaya. Yahan aakhri ke baad phir pehla aata hai: uska jawab kab milega?
- copy pe [1,2,1] chala: ek chakkar ke baad dabbe me kaun bacha? aage chalate raho to index kaise likhoge ki array ke bahar na jaaye?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala NEXT GREATER hi copy kar, bas do CHAKKAR aur `i % n`
>
> ```
> index :   0    1    2          (array GOL hai, aakhri ke baad phir index 0)
> nums  :   1    2    1
> ans   :   2   -1    2          aakhri 1 ka 2 ghoom ke index 1 pe mila
>
> nums.size() == 0    ->  return {};
>
> ans(n, -1)                     size n hi, 2n nahi: jawab ans[tp] me, tp hamesha asli index
>
>
> badla 1: i = 0 se 2 * n - 1 tak loop      n = 3, to i = 0 se 5          <- YAHAN FISLA THA (n tak)
>                                           doosre chakkar me aakhri walon ko shuru wale dikhte
>
>
> badla 2: nums[i] ki jagah nums[i % n]
>
>         while (!st.empty() && nums[st.top()] < nums[i % n])
>             ans[tp] = nums[i % n];
>
>         i = 4     4 % 3 = 1 (2)           stack me aakhri 1 (index 2) baitha, 1 < 2 haan
>                                           ans[2] = 2     aakhri 1 ko ghoom ke mil gaya
>
>
> badla 3: st.push(i % n);                  <- YAHAN FISLA THA (i push kiya)
>         i = 3     3 % 3 = 0               0 gaya, 3 nahi: nums[3] array ke bahar
> ```
>
> <details><summary>Poora dry run (khol)</summary>
>
> ```
> index :   0    1    2
> nums  :   1    2    1
>
> while (!st.empty() && nums[st.top()] < nums[i % n])
>
>         i    i % n     stack       top < aaya ?
>         0    0 (1)     [ ]         khaali
>         1    1 (2)     [0]         1 < 2 haan     ans[0] = 2
>         2    2 (1)     [1]         2 < 1 nahi     pehla chakkar khatam
>                                                   aakhri 1 (index 2) abhi bhi stack me
>         3    0 (1)     [1 2]       1 < 1 nahi     i = 3 asal me index 0
>         4    1 (2)     [1 2 0]     1 < 2 haan     ans[0] = 2     (phir wahi 2)
>                        [1 2]       1 < 2 haan     ans[2] = 2     aakhri 1 ko ghoom ke mil gaya
>                        [1]         2 < 2 nahi     barabar bada nahi
>         5    2 (1)     [1 1]       2 < 1 nahi     index 1 do baar: i = 1 aur i = 4 dono ne daala
>
>         ans[tp] = nums[i % n];     jawab TOP ka, ans[i] nahi
> ```
>
> </details>
>
> - **Arpan (15-Jul):** "circular hai, mujhe bus mod samajh aa raha, mod se circular kar sakte hai?" · sheet dekh ke: "loop 2 baar hai, i % mod hai, bus khatam."

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar NEXT GREATER me.

**Milte-julte (mann ho to):** LC-496 Next Greater Element I



<br>

<p align="center">████████████████</p>

<br>

### ▸ NEXT SMALLER ELEMENT

**SAWAAL**

Ek array diya hai.
Har number ke liye uske right me jo pehla usse chhota (strictly) number hai, wo lautao.
Koi na mile to -1.

**Example 1**
```
Input:  nums = [4,5,2,10,8]
Output: [2,2,-1,8,-1]
Kyun:   index :  0  1  2   3  4
        nums  :  4  5  2  10  8
        4 aur 5 ke aage pehla chhota 2 · 2 ke aage sab bade -> -1
        10 ke aage 8 · 8 aakhri -> -1
```

**Example 2**
```
Input:  nums = [5,3,4,1]
Output: [3,1,1,-1]
Kyun:   5 ke aage 3 · 3 ke aage 4 bada, phir 1 · 4 ke aage 1 · 1 aakhri -> -1
```

**Example 3**
```
Input:  nums = [1,2,3]
Output: [-1,-1,-1]
Kyun:   badhta hua array: har number ke aage sab bade, chhota kisi ka nahi.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `nums[st.top()] >= nums[i]` · loop `n-1` se `0` (PREV smaller ban jaata)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Next Smaller, Previous Smaller, Next Smaller + Prev Greater):** loop ki disha ulti, NEXT ka PREV ban gaya ya PREV ka NEXT.
>
> **Raasta:** nums = [4, 5, 2, 10, 8]. Ungli 5 pe.
>
> ```
> 5 ka next smaller       2      right me
> 5 ka previous smaller   4      left me
> ```
>
> Loop me jawab dene wala number 5 ke BAAD aana chahiye.
>
> - Right wala 2 baad me aaye, to loop kidhar se?
> - Left wala 4 baad me aaye, to loop kidhar se?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - NEXT: 0 se n - 1.
> - PREV: n - 1 se 0.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Next Smaller, Next Smaller + Prev Greater):** `>` ki jagah `>=` likha tha.
>
> **Raasta:** nums = [2, 2, 2]   (sahi [-1, -1, -1]). Ungli pehle 2 pe. Right me doosra 2 hai.
>
> - Wo pehle 2 se CHHOTA hai ya barabar?
> - `>=` ne pehle 2 ko kya jawab diya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Barabar, chhota nahi.
> - 2 de diya, poora jawab [2, 2, -1] aaya. Isliye `>`.
>
> </details>

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar NEXT GREATER ka bhai.
- Next greater me curr BADA aaya tab top ka jawab mila tha. Yahan chhota dhoondh rahe: top ka jawab kab milega?
- copy pe [4,5,2] chala: 2 aaya to dabbe se kaun-kaun nikle, kis order me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala NEXT GREATER hi copy kar, bas shart ULTI
>
> ```
> index :   0    1    2    3    4
> nums  :   4    5    2   10    8         (har number ke RIGHT me pehla CHHOTA)
> ans   :   2    2   -1    8   -1
>
> badla: while (!st.empty() && nums[st.top()] > nums[i])        (Next Greater me < tha)
>
>         i = 2 (2)      top 5 > 2 haan       ans[1] = 2     5 ka jawab
>
>         > kyun, >= nahi: barabar chhota nahi     <- YAHAN FISLA THA
>                          (tere file ka test [2,2,2] -> saare -1)
>
>
> baaki sab NEXT GREATER wala. Loop 0 se n - 1 hi: ulta chala to PREV smaller ban jaata
>                                                                          <- YAHAN FISLA THA
> ```

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> nextSmaller(vector<int> &nums) {   // = next greater, sirf condition ULTI
    vector<int> ans(nums.size(), -1);
    stack<int> st;
    for (int i = 0; i < nums.size(); i++) {   // ★ 0 -> n-1 hi: n-1 se 0 chalaya to PREV smaller ban jaata ([4,5,2,10,8] me 5 ka jawab 4, sahi 2)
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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar NEXT GREATER me.

**Milte-julte (mann ho to):** LC-1475 Final Prices With a Special Discount in a Shop



<br>

<p align="center">████████████████</p>

<br>

### ▸ PREVIOUS SMALLER ELEMENT

**SAWAAL**

Ek array diya hai.
Har number ke liye uske left me jo pehla usse chhota (strictly) number hai, wo lautao.
Koi na mile to -1.

**Example 1**
```
Input:  nums = [4,5,2,10,8]
Output: [-1,4,-1,2,2]
Kyun:   index :  0  1  2   3  4
        nums  :  4  5  2  10  8
        4 ke peeche kuch nahi -> -1 · 5 ke peeche 4 · 2 ke peeche 4,5 bade -> -1
        10 ke peeche pehla chhota 2 · 8 ke peeche 10 bada, phir 2
```

**Example 2**
```
Input:  nums = [3,1,2]
Output: [-1,-1,1]
Kyun:   3 ke peeche kuch nahi · 1 ke peeche 3 bada -> -1 · 2 ke peeche 1
```

**Example 3**
```
Input:  nums = [1,2,3]
Output: [-1,1,2]
Kyun:   badhta hua array: har number ke theek peeche wala hi usse chhota. Pehle ke peeche kuch nahi.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> loop `0` se `n-1` (NEXT ban jaata)
>
> Raasta upar NEXT SMALLER ke isi dabbe me (ungli 5 pe).

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar NEXT SMALLER ka bhai.
- Next smaller me jawab right baitha tha. Yahan left: shart wahi rakhi to kya badalna padega?
- copy pe [4,5,2] pe dono disha se chala ke dekh: 5 ka left wala chhota 4 kis disha me mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala NEXT SMALLER hi copy kar, bas loop ULTA
>
> ```
> index :   0    1    2    3    4
> nums  :   4    5    2   10    8         (har number ke LEFT, peeche, me pehla CHHOTA)
> ans   :  -1    4   -1    2    2
>
> badla: for (int i = nums.size() - 1; i >= 0; i--)          <- YAHAN FISLA THA (0 se chalaya)
>                                         ulta kyun: jawab LEFT se chahiye,
>                                         to jawab dene wala left se aaye
>                                         0 se chalaya to 5 ka jawab 2 aata, jo RIGHT me baitha
>
>         i = 2 (2)      top 10 > 2 haan      ans[3] = 2     10 ka jawab, 2 uske LEFT me
>
>
> baaki sab NEXT SMALLER wala, shart wahi:  while (!st.empty() && nums[st.top()] > nums[i])
> ```

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> prevSmaller(vector<int> &nums) {   // = next smaller, sirf LOOP ULTA (condition wahi >)
    vector<int> ans(nums.size(), -1);
    stack<int> st;
    for (int i = nums.size() - 1; i >= 0; i--) {   // ★ right->left: right ka next smaller = left ka prev
                                                   // ★ matlab: jawab LEFT se chahiye, to jawab dene wala naya number left se aaye
                                                   //   [4,5,2,10,8]: i=2 pe 2 aaya -> 10 aur 8 dono ka prev smaller 2. 0 -> n-1 chalaya to NEXT ban jaata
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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar NEXT GREATER me.

**Milte-julte (mann ho to):** LC-907 Sum of Subarray Minimums



<br>

<p align="center">████████████████</p>

<br>

### ▸ NEXT SMALLER + PREV GREATER

**SAWAAL**

Do function likhne hain. Dono VALUE lautayein, na mile to -1 (strictly chhota / bada).
(A) nextSmaller: har element ke RIGHT me pehla CHHOTA.
(B) prevGreater: har element ke LEFT me pehla BADA.

**Example 1 (A: nextSmaller)**
```
Input:  nums = [4,5,2,10,8]
Output: [2, 2, -1, 8, -1]
Kyun:   4 ke right me pehla chhota 2 · 5 ke right me 2 · 2 se chhota right me koi nahi
        10 ke right me 8 · 8 aakhri, right me kuch nahi.
```

**Example 2 (B: prevGreater)**
```
Input:  nums = [4,5,2,10,8]
Output: [-1, -1, 5, -1, 10]
Kyun:   4 ke left me kuch nahi · 5 ke left me sirf 4, chhota -> -1 · 2 ke left me pehla bada 5
        10 se bada left me koi nahi · 8 ke left me pehla bada 10.
```

**Example 3**
```
Input:  nums = [1,3,2]
Output: NS [-1, 2, -1],  PG [-1, -1, 3]
Kyun:   NS: 1 se chhota right me koi nahi · 3 ke right me 2 · 2 aakhri.
        PG: 1 pehla · 3 ke left me 1 chhota -> -1 · 2 ke left me pehla bada 3.
```

**Example 4**
```
Input:  nums = [5,4,3]
Output: NS [4, 3, -1],  PG [-1, 5, 4]
Kyun:   ghatta hua array: har ek ka right wala hi pehla chhota, left wala hi pehla bada.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> disha ulti (NEXT `n-1 -> 0` ya PREV `0 -> n-1`) · `<=` / `>=` (barabar na chhota na bada)
>
> Dono ka raasta upar NEXT SMALLER ke isi dabbe me (ungli 5 pe, aur [2, 2, 2] pe).

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar NEXT SMALLER / PREVIOUS SMALLER ka bhai.
- Upar har sawaal me ek hi cheez badli thi (shart ya disha). Yahan do function: har ek me kaunsi disha aur kaunsi shart?
- copy pe [4,5,2] pe prevGreater chala: 2 ka jawab 5 hai, to 5 dabbe me 2 se pehle aana chahiye ya baad me? loop kis taraf se?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = pehla function upar wala NEXT SMALLER hi, doosra NEXT GREATER par loop ulta. Har function me sirf do cheez tay karni hain: disha aur shart
>
> ```
> index       :   0    1    2
> nums        :   1    3    2
> nextSmaller :  -1    2   -1             (RIGHT me pehla chhota)
> prevGreater :  -1   -1    3             (LEFT me pehla bada)
>
> dono me wahi      ans(n, -1),  stack me INDEX
>                   pop hua     ->  ans[tp] = nums[i];
>                   while ke baad   st.push(i);
>
>
> nextSmaller       = upar wala NEXT SMALLER hi
>                   loop 0 -> n - 1       <- YAHAN FISLA THA (disha)
>                                         jawab RIGHT se chahiye, to naya number right se aaye
>
>     while (!st.empty() && nums[i] < nums[st.top()])       (aaya hua top se CHHOTA)
>
>         i = 2 (2)      2 < top 3 haan      ans[1] = 2     3 ka jawab
>
>         < kyun, <= nahi: barabar chhota nahi, [2, 2] pe pehle 2 ka -1        <- YAHAN FISLA THA
>
>
> prevGreater       = NEXT GREATER, bas loop ULTA
>                   loop n - 1 -> 0       <- YAHAN FISLA THA (disha)
>                                         jawab LEFT se chahiye, to naya number left se aaye
>
>     while (!st.empty() && nums[i] > nums[st.top()])       (aaya hua top se BADA)
>
>         i = 1 (3)      3 > top 2 haan      ans[2] = 3     2 ka jawab
>
>         > kyun, >= nahi: barabar bada nahi, [2, 2] pe doosre 2 ka -1         <- YAHAN FISLA THA
> ```
>
> <details><summary>Poora dry run (khol)</summary>
>
> ```
> nums :  1  3  2
>
> nextSmaller, loop 0 -> n - 1
>
>         i         stack       aaya < top ?
>         0 (1)     [ ]         khaali
>         1 (3)     [0]         3 < 1 nahi
>         2 (2)     [0 1]       2 < 3 haan      ans[1] = 2     3 ka jawab
>                   [0]         2 < 1 nahi
>         ant me [0 2]                          1 aur 2 bache = -1
>
> prevGreater, loop n - 1 -> 0
>
>         i         stack       aaya > top ?
>         2 (2)     [ ]         khaali
>         1 (3)     [2]         3 > 2 haan      ans[2] = 3     2 ka jawab
>         0 (1)     [1]         1 > 3 nahi
>         ant me [1 0]                          3 aur 1 bache = -1
> ```
>
> </details>

> [!IMPORTANT]
> **SMALLER / GREATER ki SHART:** SMALLER: naya `nums[i]` top se CHHOTA -> `nums[i] < nums[st.top()]`. GREATER: naya top se BADA -> `nums[i] > nums[st.top()]`. Pop karo, `ans[tp] = nums[i]`.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> nextSmaller(vector<int> &nums)
{
    int n = nums.size();
    vector<int> ans(n, -1);
    stack<int> st;
    for (int i = 0; i < n; i++)                           // ★ NEXT = 0 -> n-1 (jawab RIGHT se aata); n-1 -> 0 kiya to PREV ban jaata
    {
        while (!st.empty() && nums[i] < nums[st.top()])   // ★ < strict (<= nahi): barabar chhota nahi, [2, 2] pe pehle 2 ka nextSmaller -1 (<= se 2 aata)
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
    for (int i = n - 1; i >= 0; i--)                      // ★ PREV = n-1 -> 0 (jawab LEFT se aata); 0 -> n-1 kiya to NEXT ban jaata
    {
        while (!st.empty() && nums[i] > nums[st.top()])   // ★ > strict (>= nahi): barabar bada nahi, [2, 2] pe doosre 2 ka prevGreater -1 (>= se 2 aata)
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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar NEXT GREATER me.

**Milte-julte (mann ho to):** LC-2104 Sum of Subarray Ranges



<br>

<p align="center">████████████████</p>

<br>

### ▸ LARGEST RECTANGLE IN HISTOGRAM (LC-84)

**SAWAAL**

heights[] me bars ki height di hai, har bar ki width 1 hai.
Lagaatar bars pe jo sabse bada rectangle ban sakta hai, uska area lautao.

**Example 1**
```
Input:  heights = [2,1,5,6,2,3]
Output: 10
Kyun:   bars 5 aur 6 -> height min(5,6) = 5 x width 2 = 10
        [5,6,2,3] -> height 2 x width 4 = 8.  [2,1,5,6,2,3] -> 1 x 6 = 6.
        baaki koi 10 se bada nahi banta.
```

**Example 2**
```
Input:  heights = [6,2,5,4,5,1,6]
Output: 12
Kyun:   bars 5,4,5 -> height 4 x width 3 = 12
        [6,2,5,4,5] -> 2 x 5 = 10.  poora -> 1 x 7 = 7.  12 sabse bada.
```

**Example 3**
```
Input:  heights = [4,2,0,3,2,5]
Output: 6
Kyun:   0 wali bar ke paar koi rectangle nahi jaata.
        right wale [3,2,5] -> height 2 x width 3 = 6.  left wale [4,2] -> max 4.
```

**Example 4**
```
Input:  heights = [1]
Output: 1
Kyun:   ek hi bar, 1 x 1 = 1.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> stack me VALUE store · nS ka default `-1` · `heights[st.top()] >= heights[i]` (`[3,3,3,3]` pe 3) (3 tabhi aata jab NS aur PS DONO me >= ho; ek taraf >= ho to bhi 12 aata.) · width `ns - ps - 1 - 1` · PS ka loop `0 -> n-1` · shart ulti `heights[i] > heights[top]` (next GREATER ban gaya) · "2 ka jawab abhi kahan se laaun, stack to khaali hai?" (default pehle se bhara) · "pop karke bharo" aur "pehle bekaar nikaalo, phir top hi jawab" dono tareeke mila diye
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Largest Rectangle in Histogram, LC-84):** shart ulti `heights[i] > heights[top]`, next GREATER ban gaya.
>
> **Raasta:** heights = [2, 1, 5, 6, 2, 3]. Ungli 5 pe. Uski height ki line right me kheench.
>
> - Line 6 pe rukegi ya 2 pe?
> - Next GREATER ne kis pe rok diya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 pe. Bada bar line ko nahi rokta, CHHOTA rokta hai.
> - 6 pe rok diya. Isliye next SMALLER: `heights[st.top()] > heights[i]`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Largest Rectangle in Histogram, LC-84):** nextSmaller ka default -1 rakha tha
>
> Yaad aaya? Histogram me nextSmaller ka default `n` kyun, `-1` kyun nahi?
>
> **Raasta:** heights = [2, 4]   (n = 2, sahi jawab 4)
>
> ```
> nextSmaller ka default -1 rakha:
> index 0 (height 2)    ns = -1, ps = -1    width = -1 - (-1) - 1 = -1
> index 1 (height 4)    ns = -1, ps = 0     width = -1 - 0 - 1    = -2
> ```
>
> Width minus me gayi. Height 2 ke right me koi chhota nahi mila.
>
> - To rectangle kis index tak phailega?
> - Right ki deewar kahan khadi hogi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Aakhri index 1 tak.
> - Uske theek baad: index 2 = n. Isliye default `n`.
>
> ```
> index 0 (height 2)    ns = 2, ps = -1    width = 2 - (-1) - 1 = 2    area = 2 * 2 = 4
> ```
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: heights = [2, 1, 5, 6, 2, 3]</b> (stack me kaunse index, width kahan se kahan)</summary>
>
> ```
> nextSmaller chal raha hai. Default ns = 6 (n).  Stack me INDEX hain.
>
> KADAM 1    i = 0 (height 2)   stack [  ]
>   index        0     1     2     3     4     5
>   height       2     1     5     6     2     3
>                ^
>                i
>            stack khaali  ->  push index 0
>
> KADAM 2    i = 1 (height 1)   stack [ 0 ]
>   index        0     1     2     3     4     5
>   height       2     1     5     6     2     3
>                ^     ^
>               top    i
>            height 2 > 1   ->  index 0 pop,  ns[0] = 1      stack [  ]
>            stack khaali  ->  push index 1
>
> KADAM 3    i = 2 (height 5)   stack [ 1 ]
>   index        0     1     2     3     4     5
>   height       2     1     5     6     2     3
>                      ^     ^
>                     top    i
>            height 1 > 5 ?  nahi  ->  push index 2
>
> KADAM 4    i = 3 (height 6)   stack [ 1  2 ]
>   index        0     1     2     3     4     5
>   height       2     1     5     6     2     3
>                            ^     ^
>                           top    i
>            height 5 > 6 ?  nahi  ->  push index 3
>
> KADAM 5    i = 4 (height 2)   stack [ 1  2  3 ]
>   index        0     1     2     3     4     5
>   height       2     1     5     6     2     3
>                                  ^     ^
>                                 top    i
>            height 6 > 2   ->  index 3 pop,  ns[3] = 4      stack [ 1  2 ]
>
> KADAM 6    i 4 pe hi KHADA           stack [ 1  2 ]
>   index        0     1     2     3     4     5
>   height       2     1     5     6     2     3
>                            ^           ^
>                           top          i
>            height 5 > 2   ->  index 2 pop,  ns[2] = 4      stack [ 1 ]
>            ab top index 1 (height 1)  1 > 2 ?  nahi  ->  push index 4
>
> KADAM 7    i = 5 (height 3)   stack [ 1  4 ]
>   index        0     1     2     3     4     5
>   height       2     1     5     6     2     3
>                                        ^     ^
>                                       top    i
>            height 2 > 3 ?  nahi  ->  push index 5
>
> ns = [1, 6, 4, 4, 6, 6]
> ps = [-1, -1, 1, 2, 1, 4]      (wahi kaam, loop ulta)
>
> KADAM 8    ab width. index 2 (height 5) pe khade
>   index        0     1     2     3     4     5
>   height       2     1     5     6     2     3
>                      ^     ^           ^
>                      ps    i           ns
>            5 ki line left me ps pe ruki, right me ns pe. Dono KHUD andar nahi.
>            width = ns - ps - 1 = 4 - 1 - 1 = 2      (index 2 aur 3)
>            area  = 5 * 2 = 10
>
> sab index me sabse bada = 10
> ```
>
> </details>

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar NEXT SMALLER + PREVIOUS SMALLER ka bhai.
- Upar har number ka agla / pichhla chhota nikaala tha. Ek bar ka rectangle left-right kahan tak phailta hai, aur wo jagah un dono se kaise judi?
- copy pe [2,1,5,6,2,3] me bar 5 (idx 2) pe khade ho: dono taraf kahan ruke? beech me kitne bar aaye, wo ginti kis se nikalegi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (heights copy pe likh, phir har line ke neeche wala index chala; atka tabhi neeche CODE khol)
>
> ```
> heights :  2   1   5   6   2   3        (har number = ek bar ki height, har bar ki width 1)
>
> 6 |             #
> 5 |         #   #
> 4 |         #   #
> 3 |         #   #       #
> 2 | #       #   #   #   #
> 1 | #   #   #   #   #   #
>   +-----------------------
>     0   1   2   3   4   5
>
> sabse bada rectangle = 10 (index 2, 3 pe height 5 x 2 bar).
>
> 5 wale bar, index 2, pe khada ho, uski height ki line dono taraf kheench:
> left  me chala :  index 1 (height 1) chhota          -> line yahin ruki
> right me chala :  index 3 (6) bada, line chalti rahi
>                   index 4 (2) chhota                  -> line yahin ruki
> beech me       :  index 2, 3                          -> 5 x 2 = 10
>
>
> ns = nextSmaller(heights)       right me pehla chhota bar, uska INDEX
> ps = prevSmaller(heights)       left me pehla chhota bar, uska INDEX
>
>     upar wale NEXT SMALLER aur PREVIOUS SMALLER copy kar, bas do jagah badla:
>
>     ans[tp] = i;                i kyun, heights[i] nahi: width INDEX se banti
>         5 wala bar (index 2)        ns[2] = 4,  ps[2] = 1       wahi jahan line ruki thi
>
>     ns me ans(n, n)             n kyun, -1 nahi: right me koi chhota nahi to deewar
>                                 aakhri ke BAAD     <- YAHAN FISLA THA (-1 rakha)
>         index 1 (height 1)          right me koi chhota nahi, ns[1] = 6
>
>     ps me ans(n, -1)            -1 kyun: left me koi chhota nahi to deewar index 0 se PEHLE
>
>     baaki wahi:
>     while (!st.empty() && heights[st.top()] > heights[i])       <- YAHAN FISLA THA (shart ulti)
>         > kyun, >= nahi: barabar bar rokta nahi     <- YAHAN FISLA THA (>= likha)
>     ps ka loop ULTA, n - 1 -> 0                     <- YAHAN FISLA THA (0 -> n - 1)
>
>     ns = [1, 6, 4, 4, 6, 6]
>     ps = [-1, -1, 1, 2, 1, 4]
>
>
> ans = INT_MIN,  har i pe        har bar pe khade ho: wahi is rectangle ki height
>
>     width = ns[i] - ps[i] - 1;          - 1 kyun: dono deewar khud andar nahi
>                                         <- YAHAN FISLA THA (ek - 1 aur laga diya)
>     ans   = max(ans, heights[i] * width);
>
>         i = 2 (5)      4 - 1 - 1    = 2      5 * 2 = 10    <- jeeta
>         i = 1 (1)      6 - (-1) - 1 = 6      1 * 6 = 6     koi chhota nahi, poori width
>
>
> return ans;                     10
> ```
>
> - **BRUTE SE KAISE NIKLA** (5-Dec grill): har bar ko billboard ki height maano -> left-right tab tak phailo jab tak chhota bar na mile -> ye "kahan rukun" har bar pe baar-baar dhoondhna = PS / NS -> inhe store karo = stack.

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **NEXT SMALLER + PREV SMALLER kyun:** bar ki line dono taraf tab tak chalti jab tak CHHOTA bar na mile. Wahi do sawaal upar kiye.
> - **`ans[tp] = i` kyun:** yahan height nahi, deewar ki jagah chahiye.
> - **har bar pe khade kyun:** sabse bada rectangle kisi na kisi bar ki height jitna hi ooncha hoga.

<br>

> [!IMPORTANT]
> **width = NS-PS-1 KYUN:** stopper khud andar NAHI -> bars PS+1 se NS-1 tak -> idx 2 (5): PS = 1, NS = 4 -> bars 2 se 3 tak
> count = (NS-1)-(PS+1)+1 = NS-PS-1 -> (4-1)-(1+1)+1 = 4-1-1 = 2
>
> ```
> tera example [2,1,5,6,2,3], 5 wala bar (index 2). har bar ki width 1.
> 5 ki height ka rectangle kitna phailega?
>   left:  index 1 (height 1) chhota  -> yahan DEEWAR, PS = 1
>   right: index 4 (height 2) chhota  -> yahan DEEWAR, NS = 4
>   beech me: index 2 (5) aur index 3 (6), dono >= 5 -> 1 + 1 = width 2
>   deewar khud andar nahi -> 4 - 1 - 1 = 2  ·  sirf 4 - 1 = 3 -> ek deewar gin li
> ```

**nS default n kyun (misaal [2,4])**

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

     FAYDA: NS - PS - 1 edge wale bar pe bhi sahi, alag if-else nahi.
```

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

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
    height 5 wala bar (idx 2): PS = idx 1, NS = idx 4 -> beech me idx 2, 3 -> width 2 -> 5 x 2 = 10
```

**FAMILY:** next-GREATER se NAHI (rectangle bade bar ko andar leta, CHHOTE pe rukta).
        2D bhai = MAXIMAL RECTANGLE (har row = histogram, isi ko call).

</details>

<details><summary>PS ko 0 se chalaya to? (Arpan ne 9-Nov raat khud chala ke dekha) (dry run ke baad khol)</summary>

```
PS ko 0 se, shart ulti (heights[i] > heights[top]),  h = [2,1,5,6,2,3]:
  i0 (2): push                    stack [0]
  i1 (1): 1 > 2? nahi             stack [0, 1]
  i2 (5): 5 > 1 -> pop 1, ans[1] = 2
          5 > 2 -> pop 0, ans[0] = 2     <- while dobara chala, 0 bhi kat gaya
  ans[0] = 2, ans[1] = 2   (sahi: -1, -1)
```

</details>

<details><summary>copy-pen [2,1,5,6,2,3], NS (dry run ke baad khol)</summary>

```
  copy-pen [2,1,5,6,2,3], NS:
    i0(2): line khaali -> 2 line me
    i1(1): 1 < 2 -> 2 ka NS = 1, pop; 1 line me
    i2(5), i3(6): bade -> line me
    i4(2): 2 < 6 -> 6 ka NS = 4; 2 < 5 -> 5 ka NS = 4; 2 line me
    i5(3): line me.  bache index (1, 4, 5) -> NS = n = 6
    NS = [1, 6, 4, 4, 6, 6]
```

</details>

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale SUM OF SUBARRAY MINIMUMS (LC-907) aur MAXIMAL RECTANGLE (LC-85) me.
> ```
> Sum of Subarray Minimums (LC-907)
> sawaal       har subarray ka minimum nikaalo, sabka sum
> kyun wahi    har element pe khade ho ke wahi dekhna: main kahan tak sabse chhota hoon (ps, ns)
> badla 1      nextSmaller me     >      ki jagah  >=            ([2, 2] do baar na gine)
> badla 2      width, area, max   ki jagah  ginti:  l = i - ps[i],  r = ns[i] - i
>                                           sum = (sum + arr[i] * l * r) % M
>
> Maximal Rectangle (LC-85)
> sawaal       0 / 1 ki matrix me sirf 1 wala sabse bada rectangle
> kyun wahi    har row ko zameen maano to upar ke 1 khambe ban jaate = Histogram
> badla        ye poora function har ROW pe ek baar:  maxi = max(maxi, largestRectangleArea(heights))
> ```

**Milte-julte (mann ho to):** LC-1793 Maximum Score of a Good Subarray · (LC-907 Sum of Subarray Minimums ab neeche, isi ka bhai)



<br>

<p align="center">████████████████</p>

<br>

### ▸ SUM OF SUBARRAY MINIMUMS (LC-907)

**SAWAAL**

Array `arr` diya hai. Uske HAR continuous subarray ka minimum nikalo, aur saare minimums ka sum lautao.
Jawab bada ho sakta hai, isliye `% (10^9 + 7)`. n <= 3 * 10^4.

**Example 1**
```
Input:  arr = [3,1,2,4]
Output: 17
Kyun:   subarrays: [3] [1] [2] [4] [3,1] [1,2] [2,4] [3,1,2] [1,2,4] [3,1,2,4]
        minimums :  3   1   2   4    1     1     2      1       1        1     -> 17
```

**Example 2**
```
Input:  arr = [11,81,94,43,3]
Output: 444
```

**Example 3**
```
Input:  arr = [2,2]
Output: 6
Kyun:   [2] [2] [2,2] -> 2 + 2 + 2 = 6.  [2,2] sirf EK baar ginna hai.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - 17-Dec: formula khud bana (`i - PS`, `NS - i`), par `[2, 2]` pe 8 aaya, 6 chahiye tha: dono taraf strictly chhota liya tha. Copy pe khud pakda "ek subarray do khaaton me".
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Sum of Subarray Minimums, LC-907) JAAL: [2, 2].** Dono taraf strictly chhota liya tha, 8 aaya (17-Dec)
>
> ```
> dono me >:
> i = 0    ps = -1, ns = 2    l = 1, r = 2    2 * 1 * 2 = 4
> i = 1    ps = -1, ns = 2    l = 2, r = 1    2 * 2 * 1 = 4
> kul 8    (galat: poora tukda [2, 2] dono ne gina)
>
> NS me >=, PS me >:
> i = 0    ps = -1, ns = 1    l = 1, r = 1    2 * 1 * 1 = 2
> i = 1    ps = -1, ns = 2    l = 2, r = 1    2 * 2 * 1 = 4
> kul 6    (sahi: [2, 2] sirf ek baar gina)
> ```

**JOD ↑** Arpan bhai, upar abhi Histogram padh ke aaya hai. Sawaal ek baar aur padh: kis se juda lagta hai? Pehle mann me soch, phir khol.

<details open><summary>Jod dekh</summary>

upar HISTOGRAM ka bhai: wahi PS aur NS, bas width ki jagah ginti.
- Histogram me har bar pe khade hoke dekha tha "main kahan tak sabse chhota hoon". Yahan har element pe khade hoke wahi dekho, par area nahi, kitne subarray me ye MINIMUM hai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.** (video: codestorywithMIK, LC-907)
>
> **▸ COPY + TEMPLATE** (MIK ke board wala example; copy pe likh, phir har STEP ke neeche wale number chala; atka tabhi neeche CODE khol)
>
> ```
> index :  0  1  2  3  4  5  6  7  8
> arr   :  0  3  4  5  2  3  4  1  4
>
> index 4 pe 2. Left me pehla chhota 0 (index 0), right me pehla chhota 1 (index 7) = do deewar.
> In deewaron ke beech jis subarray me 2 aa gaya, uska minimum 2 hi hoga.
>
> MIK ke board jaisa: 2 BEECH me, dono taraf kya-kya jud sakta
>
>    LEFT se jud sakta                            RIGHT se jud sakta
>    (2 se bade; 0 deewar, wahan ruko)            (2 se bade; 1 deewar, wahan ruko)
>
>   [0]  3 4 5  \                         /  3 4   [1]
>        4 5     \                       /   3
>        5        ------   [ 2 ]   ------    (kuch nahi)
>        (kuch nahi)
>
> Ab MIK jaisa likh, har LEFT option + 2 + har RIGHT option, aur har ek ka min:
>
> 3 4 5 2      = 2          2 3 4        = 2
> 4 5 2        = 2          2 3          = 2
> 5 2          = 2          3 4 5 2 3 4  = 2
> 2            = 2          ...          <- baaki tu likh
>
> kitne bane?   left options x right options = ? x ?
>
>
> STEP 1: ns = nextSmaller(arr)           Histogram wala hi copy kar (default n, ans[tp] = i), bas >=
>
>     while (!st.empty() && heights[st.top()] >= heights[i])      (>= SIRF YAHAN)
>                                                                 <- YAHAN FISLA THA (> rakha)
>         i = 7 (1)      index 4 ka 2 >= 1 haan     ans[4] = 7     2 ki right deewar index 7
>
>         >= kyun: [2, 2] me poora tukda ek hi ke khaate me jaaye
>
>
> STEP 2: ps = prevSmaller(arr)           Histogram wala hi copy kar (default -1, loop ulta), yahan >
>
>         i = 0 (0)      index 4 ka 2 > 0 haan      ans[4] = 0     2 ki left deewar index 0
>
>
> ns aur ps ban gaye. "ye number kitne subarray ka MINIMUM hai?"
>
> MIK ka board:
> index                 :   0  1  2  3  4  5  6  7  8
> arr                   :   0  3  4  5 [2] 3  4  1  4
> PS = previous smaller :  -1  0  1  2 [0] 4  5  0  7    (left ka pehla chhota, INDEX; koi nahi -> -1)
> NS = next smaller     :   9  4  4  4 [7] 7  7  9  9    (right ka pehla chhota, INDEX; koi nahi -> n = 9)
> index 4 pe khade (value 2):
>     left  = i - ps[i] = 4 - 0 = 4     (left me 3 bade: 3 4 5)
>     right = ns[i] - i = 7 - 4 = 3     (right me 2 bade: 3 4)
>     4 x 3 = 12  =  (3 + 1) * (2 + 1)
>     2 kul 12 subarray ka min -> 2 * 12
>
>
> STEP 3: sum = 0,  M = 1e9 + 7,  har i pe
>                                         long long kyun: guna int me nahi samata
>
>     l         = i - ps[i];              left se kitne raaste
>         i = 4     4 - 0 = 4
>
>     r         = ns[i] - i;              right se kitne raaste
>         i = 4     7 - 4 = 3
>
>     totalWays = l * r;                  guna kyun, jod nahi: har left ke saath har right
>         i = 4     4 * 3 = 12
>
>     totalSum  = arr[i] * totalWays;     ye number itne subarray ka MIN
>         i = 4     2 * 12 = 24
>
>     sum       = (sum + totalSum) % M;   % M har baar: jod bhi bada hota hai
>
>
> STEP 4: return sum;
> ```
>
> <details><summary>MIK ka poora board, [3, 1, 2, 4] ki table, aur [2, 2] (dry run ke baad khol)</summary>
>
> - **2 ke liye (MIK ka board):** left 4 options (3 4 5 / 4 5 / 5 / kuch nahi) x right 3 options (3 4 / 3 / kuch nahi) = **12 subarray**, sabka min 2 -> `2 * 12 = 24`. Yaani (3 bade left + 1) x (2 bade right + 1) = 4 x 3.
> - **Options index se:** PS = index 0 (value 0), NS = index 7 (value 1). left = `i - PS` = 4 - 0 = 4 · right = `NS - i` = 7 - 4 = 3. (Koi chhota na mile to deewar bahar: PS = -1, NS = n.)
>
> ```
> MIK ka poora board (sab INDEX):
> index                 :   0  1  2  3  4  5  6  7  8
> arr                   :   0  3  4  5 [2] 3  4  1  4
> PS = previous smaller :  -1  0  1  2 [0] 4  5  0  7      (left ka pehla chhota; koi nahi -> -1)
> NS = next smaller     :   9  4  4  4 [7] 7  7  9  9      (right ka pehla chhota; koi nahi -> n = 9)
>
> 2 ke liye:   4 - PS[4] = 4 - 0 = 4       NS[4] - 4 = 7 - 4 = 3       4 x 3 = 12
> (video me MIK inhe NSL aur NSR likhta hai: NSL = hamara PS, NSR = hamara NS)
> ```
>
> - **Sawaal wala example `[3, 1, 2, 4]` = 17,** yahi tareeka har number pe. PS / NS (INDEX):
>
> ```
> index :   0    1    2    3
> arr   :   3    1    2    4
> PS    :  -1   -1    1    2       (previous smaller, koi nahi to -1)
> NS    :   1    4    4    4       (next smaller, koi nahi to n = 4)
> ```
>
> - **Table (MIK ke board jaisa):**
>
> ```
> number | left | right | left x right | number x (left x right)
>   3    |  1   |   1   |      1       |   3
>   1    |  2   |   3   |      6       |   6
>   2    |  1   |   2   |      2       |   4
>   4    |  1   |   1   |      1       |   4
>                                          ----
>                                          17
> ```
>
> - **`[2, 2]`:** dono taraf "strictly chhota" dhoondha to dono ka PS = -1, NS = 2 -> 4 + 4 = **8**. `[2, 2]` dono ke khaate me chala gaya ("subarray 3 the, gine 4"). Ilaaj: **ek taraf barabar pe bhi ruko.** Tere code me NS me `>=`, PS me `>` -> 2 + 4 = 6. Ulta bhi chalega (MIK), bas DONO me ek jaisa nahi.
> - **`long long` + `% M`:** guna bada hota hai.
>
> </details>

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **PS / NS kyun:** 2 tabhi tak minimum hai jab tak usse chhota na aaye. Left aur right ka pehla chhota = wahi do deewar.
> - **width ki jagah ginti kyun:** Histogram me area chahiye tha, yahan kitne subarray me ye MINIMUM hai.
> - **sum kyun, max nahi:** har subarray ka min kisi ek element ke khaate me jaata, saare khaate jodo.

<br>

> [!IMPORTANT]
> **PEHCHAAN:** "HAR subarray ka min / max ka SUM" -> brute n^2 subarray. Ulta socho: har element kitne subarray ka min hai = `(i - PS) * (NS - i)`. Arpan (17-Dec): "ye to NS aur PS ka hi nikla, histogram wala". Duplicate pe ek hi taraf `>=`.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> nextSmaller(vector<int> &heights)
{
    int n = heights.size();
    stack<int> st;
    vector<int> ans(n, n);                  // ★ default n: right ki bahar deewar
    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && heights[st.top()] >= heights[i])   // ★ >= SIRF YAHAN: barabar pe bhi ruko
        {                                                        //   [2, 2]: dono me > -> 8, sahi 6
            int tp = st.top();
            st.pop();
            ans[tp] = i;
        }
        st.push(i);
    }
    return ans;
}

vector<int> prevSmaller(vector<int> &heights)
{
    int n = heights.size();
    stack<int> st;
    vector<int> ans(n, -1);                 // default -1: left ki bahar deewar
    for (int i = n - 1; i >= 0; i--)
    {
        while (!st.empty() && heights[st.top()] > heights[i])    // ★ yahan > (strict)
        {
            int tp = st.top();
            st.pop();
            ans[tp] = i;
        }
        st.push(i);
    }
    return ans;
}

int sumSubarrayMins(vector<int> &arr)
{
    int n = arr.size();
    vector<int> ns = nextSmaller(arr);
    vector<int> ps = prevSmaller(arr);

    long long sum = 0;                      // ★ long long: guna bada hota hai (arr[i] * l * r int me nahi samata)
    int M = 1e9 + 7;
    for (int i = 0; i < n; i++)
    {
        long long l = i - ps[i];            // ★ left ke raaste  (1 ke liye: 1 - (-1) = 2)
        long long r = ns[i] - i;            // ★ right ke raaste (1 ke liye: 4 - 1 = 3)

        long long totalWays = l * r;        // guna: har left ke saath har right -> 6
                                            //   1 ke liye: left 2 (3 se ya 1 se shuru), right 3 (1, 2 ya 4 pe khatam)
                                            //   [1] [3,1] [1,2] [3,1,2] [1,2,4] [3,1,2,4] = 6, sabka min 1
        long long totalSum = arr[i] * totalWays;   // ye number totalWays subarray ka MIN -> har ek me arr[i] juda (1 ke liye: 1 * 6 = 6)
        sum = (sum + totalSum) % M;         // ★ % M har baar: jod bhi bada hota hai, sawaal jawab 10^9 + 7 se mod maangta
    }
    return sum;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar HISTOGRAM me.

**Milte-julte (mann ho to):** LC-2104 Sum of Subarray Ranges (min ka sum - max ka sum)



<br>

<p align="center">████████████████</p>

<br>

### ▸ MAXIMAL RECTANGLE (LC-85)

**SAWAAL**

0 aur 1 ki 2D matrix di hai.
Sirf 1 se bhara hua sabse bada rectangle kitna bada hai, uska area lautao.

**Example 1**
```
Input:  matrix = [[1,0,1,0,0],[1,0,1,1,1],[1,1,1,1,1],[1,0,0,1,0]]
Output: 6
Kyun:   1 0 1 0 0
        1 0 1 1 1
        1 1 1 1 1
        1 0 0 1 0
        row 1 aur row 2 me col 2,3,4 sab 1 -> 2 row x 3 col = 6
        (col 0 poora 1 hai, par 4 x 1 = 4 hi bana)
```

**Example 2**
```
Input:  matrix = [[0]]
Output: 0
Kyun:   koi 1 hai hi nahi, rectangle nahi banta.
```

**Example 3**
```
Input:  matrix = [[1]]
Output: 1
Kyun:   ek hi 1, 1 x 1 = 1.
```

**Example 4**
```
Input:  matrix = [[1,1,1],[1,1,0]]
Output: 4
Kyun:   1 1 1
        1 1 0
        col 0,1 dono row me 1 -> 2 x 2 = 4.  upar wali poori row -> 1 x 3 = 3. 4 bada.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> grid + 1 / 0 dekh ke DFS (rectangle nahi, jude 1) · LeetCode pe `int` matrix aur `== 1` (wahan `'1'`) · 0 aane pe `heights[j]` reset nahi · `largestRectangleArea` j-loop ke andar · `heights(row, 0)`
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Maximal Rectangle, LC-85):** 0 aane pe `heights[j]` wapas 0 nahi kiya.
>
> **Raasta:** ek column upar se neeche: 1, 1, 1, 0. Ungli aakhri row ke 0 pe, wahi zameen hai.
>
> - Zameen pe 0 hai to uske upar khamba khada reh sakta?
> - Galat wale me `heights[j]` kitna reh gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, khamba toot gaya.
> - 3 hi reh gaya (sahi 0). Isliye `heights[j] = 0;`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Maximal Rectangle, LC-85):** `largestRectangleArea` j loop ke ANDAR bulaya.
>
> **Raasta:** matrix = [[0, 1], [1, 0]]   (sahi 1). Row 1, abhi sirf j = 0 hua. heights = [1, 1] dikh raha.
>
> - Doosra 1 is row ka hai ya pichhli row ka?
> - Isi waqt function bulaya to area kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pichhli row ka bacha hua.
> - 2 aaya (sahi 1). Pehle poori row bharo, phir function bulao.
>
> </details>

<details><summary>Matrix ki tasveer (dry run ke baad khol)</summary>

```
       c0 c1 c2 c3 c4
 r0  [ 1  0  1  0  0 ]
 r1  [ 1  0 [1  1  1]]
 r2  [ 1  1 [1  1  1]]
 r3  [ 1  0  0  1  0 ]
[ ] wala seedha dabba = 6. Saare 1 jude hue hain (13), par wo dabba nahi, tedha tukda hai -> nahi ginte
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar HISTOGRAM ka bhai.
- Histogram me ek line ke khambe diye the. Yahan 2D grid hai: har row tak aate-aate har column me khamba kitna ooncha bana?
- copy pe [[1,0],[1,1]] chala: row 1 tak khambe kya bane? beech me 0 aa jaaye to us column ke khambe ka kya hoga?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala HISTOGRAM poora (largestRectangleArea), har ROW pe ek baar
>
> ```
>        c0 c1 c2 c3 c4
>  r0  [ 1  0  1  0  0 ]
>  r1  [ 1  0  1  1  1 ]
>  r2  [ 1  1  1  1  1 ]
>  r3  [ 1  0  0  1  0 ]
>
> sabse bada 1 ka seedha dabba = 6 (r1, r2 me c2 se c4).
>
> har row ko zameen maan, har column me us row tak lagaatar 1 gin: khamba
>
>
> STEP 1: heights(col, 0)                 <- YAHAN FISLA THA (row likha)
>                                         col kyun, row nahi: har COLUMN ka ek khamba (yahan 5)
>         maxi = INT_MIN
>
>
> STEP 2: har row i pe, poori row bharo:  j = 0 se col tak
>
>         matrix[i][j] == 1     ->  heights[j] += 1;     khamba ek aur ooncha
>             r1, c0                1 se 2               upar r0 me bhi 1 tha
>
>         warna                 ->  heights[j] = 0;      0 kyun: zameen pe 0, khamba toot gaya
>             r3, c2                3 se 0               <- YAHAN FISLA THA (reset nahi kiya)
>
>
> STEP 3: j loop ke BAHAR, poori row banne ke baad       <- YAHAN FISLA THA (andar bulaya)
>
>         maxi = max(maxi, largestRectangleArea(heights));
>
>             r2 tak khambe :  3  1  3  2  2      -> rectangle 6      maxi = 6    (c2 se c4, 2 x 3)
>             r3 tak khambe :  4  0  0  3  0      -> rectangle 4      maxi = 6
>
>
> STEP 4: return maxi;                    6
> ```
>
> <details><summary>Poora dry run (khol)</summary>
>
> ```
> r0 tak khambe :  1  0  1  0  0      -> rectangle 1      maxi = 1
> r1 tak khambe :  2  0  2  1  1      -> rectangle 3      maxi = 3
> r2 tak khambe :  3  1  3  2  2      -> rectangle 6      maxi = 6    (c2 se c4, 2 x 3)
> r3 tak khambe :  4  0  0  3  0      -> rectangle 4      maxi = 6
> ```
>
> </details>

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar HISTOGRAM me.

**Milte-julte (mann ho to):** LC-221 Maximal Square · LC-1504 Count Submatrices With All Ones



<br>

<p align="center">████████████████</p>

<br>

### ▸ ONLINE STOCK SPAN (LC-901)

**SAWAAL**

Share ke daam ek-ek karke aate hain (next(price) call).
Har call pe span lautao: aaj ko milake peeche kitne lagaatar din ka daam aaj ke daam se kam ya barabar tha.

**Example 1**
```
Input:  next: 100, 80, 60, 70, 60, 75, 85
Output: 1, 1, 1, 2, 1, 4, 6
Kyun:   70 aaya -> peeche 60 <= 70, phir 80 bada -> ruk -> 70,60 = 2
        75 aaya -> peeche 60,70,60 sab <= 75, phir 80 bada -> ruk -> 75,60,70,60 = 4
        85 aaya -> peeche 75,60,70,60,80 sab <= 85, phir 100 bada -> ruk -> 6
```

**Example 2**
```
Input:  next: 31, 41, 48, 59, 79
Output: 1, 2, 3, 4, 5
Kyun:   daam har din badh raha: aaj ka daam peeche ke sab dino se bada, span har baar +1.
```

**Example 3**
```
Input:  next: 10, 9, 8
Output: 1, 1, 1
Kyun:   daam har din ghat raha: kal ka daam aaj se bada, span sirf aaj ka 1.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `st.top().first < price` · `span = 0` (aaj ka din bhi gina) · pop pe `span += st.top().second` bhool gaya
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Online Stock Span, LC-901):** `span = 0` se shuru kiya.
>
> **Raasta:** daam 80, 60, 70, 60, 75. Ungli pehle din (80) pe, peeche koi nahi.
>
> - Sawaal kehta "aaj ko milake". To jawab 0 ya 1?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1, aaj khud bhi ek din hai. Isliye `span = 1`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Online Stock Span, LC-901):** pop kiya par `span += st.top().second` bhool gaya.
>
> **Raasta:** wahi daam. Ungli 75 pe   (sahi span 4). Stack me neeche se {80,1} {70,2} {60,1}.
>
> - Kaun-kaun pop hoga?
> - 70 ke saath likha 2 kya bata raha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sirf 60 aur 70. 80 bada hai, wahan ruk gaye.
> - 70 apne peeche wale 60 ko pehle hi nigal chuka.
>
> ```
> shuru                 span = 1        (khud)
> {60,1} pop            span = 1 + 1 = 2
> {70,2} pop            span = 2 + 2 = 4
> ```
>
> </details>

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar DAILY TEMPERATURES ka bhai.
- Daily temperatures me poora array haath me tha aur AAGE ke din gine. Yahan din ek-ek karke aate hain: kis taraf ke din gin rahe ho?
- copy pe next: 5, 5, 6 chala: 6 aaya to peeche ke dono 5 kahan se ginoge, wo abhi tak kahin bache hain?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala NEXT GREATER hi (chhote top pop, phir push), bas chaar jagah badla: stack me JODI, jawab AAJ ka
>
> ```
> din  :   0    1    2    3    4          (ek-ek din daam aata hai, poora array haath me nahi)
> daam :  80   60   70   60   75
> span :   1    1    2    1    4          SPAN = aaj se peeche lagaatar kitne din daam
>                                         aaj se kam ya barabar, aaj ko milake
>
> badla 1: stack<pair<int, int>> st       {price, span} ki JODI, index nahi
>
>
> next(price)                             ye har din ek baar chalta, isliye i ka loop nahi
>
> badla 2: int span = 1;                  1 kyun, 0 nahi: aaj ka din khud     <- YAHAN FISLA THA
>
>
> badla 3: while (!st.empty() && st.top().first <= price)
>
>         span += st.top().second;        jo hataya, uska span apne me jodo     <- YAHAN FISLA THA
>         st.pop();
>
>         din 4 (75)     top {60,1}     60 <= 75 haan     span = 1 + 1 = 2
>                        top {70,2}     70 <= 75 haan     span = 2 + 2 = 4
>                        top {80,1}     80 <= 75 nahi     ruk gaye
>
>         <= kyun, < nahi: barabar daam wala din bhi span me aata     <- YAHAN FISLA THA
>
>
> badla 4: st.push({price, span});        poora span saath kyun: din 1 ka 60 hat chuka tha,
>         din 2     {70,2}                uski ginti 70 ke 2 me bachi, wahi din 4 ko mili
>
>
> return span;                            aaj ka jawab turant, ans array nahi
> ```

<details open><summary><b>CODE</b> (poora)</summary>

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
// 75 aaya, stack (upar se) {60,1} {70,2} {80,1}: pop 60 -> span 2 · pop 70 -> span 4 · 80 > 75 ruko -> push {75,4}
// (pehla 60 stack me nahi: 70 aate hi pop hoke {70,2} me jud chuka)
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar NEXT GREATER me. Iske neeche koi bhai nahi, parivaar yahin khatam.

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: MONOTONIC STACK  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): VALID PARENTHESES, band aaya to top se jodi milao ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: band bracket aaya to stack khaali = false, warna top nikaal ke jodi milao; ant me stack khaali to true.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Valid Parentheses (LC-20)
> stack<char> st;
> for (auto &it : s) {
>     if (it == '(' || it == '[' || it == '{')
>         st.push(it);                                (khula aaya)
>     else {                                          (band aaya)
>         if (st.empty())
>             return false;                           (khole bina band)
>         char ch = st.top();
>         st.pop();
>         if ((ch == '(' && it == ')') || (ch == '[' && it == ']') || (ch == '{' && it == '}'))
>             continue;                               (jodi bani)
>         else
>             return false;                           (jodi nahi bani)
>     }
> }
> return st.empty();                                  (khule bache = galat)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Valid Parentheses, LC-20):** jodi nahi bani to `return false` likha hi nahi, true aa gaya (8-Apr).
>
> **Raasta:** s = "(]"   (sahi false). Ungli ] pe. Top se ( nikla.
>
> - Jodi bani?
> - Nahi bani to aage badhoge ya faisla yahin?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi bani.
> - Faisla yahin: `return false;`. Aage badhe to stack khaali mila aur true aa gaya.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Valid Parentheses, LC-20):** pop pehle kar diya, stack khaali hai ya nahi baad me dekha (8-Apr).
>
> **Raasta:** s = ")"   (sahi false). Ungli ) pe.
>
> - Stack me kuch hai?
> - Phir top se kya nikla?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kuch nahi hai.
> - Kuch nahi, crash. Pehle `if (st.empty()) return false;`, phir top.
>
> </details>

### ▸ VALID PARENTHESES (LC-20)

**SAWAAL**

Ek string me sirf ( ) [ ] { } hain.
true lautao agar har khulne wala bracket sahi type ke bracket se aur sahi order me band hota hai, warna false.

**Example 1**
```
Input:  s = "{[]}"
Output: true
Kyun:   { khula, [ khula, ] ne sabse naya khula [ band kiya, } ne { band kiya. Sab sahi order me.
```

**Example 2**
```
Input:  s = "([)]"
Output: false
Kyun:   ( khula, [ khula, par ) aaya jabki sabse upar [ khula hai -> match nahi.
```

**Example 3**
```
Input:  s = "()[]{}"
Output: true
Kyun:   har jodi turant band: () phir [] phir {}.
```

**Example 4**
```
Input:  s = "(]"
Output: false
Kyun:   ( khula, par ] se band karne ki koshish -> type alag.
```

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> s :  (   [   )   ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> false. [ khula hai aur pehle ) aa gaya.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> i = 0   aaya (   khula                            -> rakh lo          rakhe: (
> i = 1   aaya [   khula                            -> rakh lo          rakhe: ( [
> i = 2   aaya )   band. sabse baad wala [ . [ aur ) jodi ? nahi        -> false
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye sawaal copy pe likh:
> 1. Band wale ko hamesha sabse BAAD wala khula chahiye: kaunsa DS?
> 2. `")"` me band aaya aur rakhe khaali: kya karoge?
> 3. `"("` me loop khatam, koi galat jodi nahi: true?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **stack:** jo sabse baad me khula, wahi sabse pehle band.
> - **band aaya aur stack khaali:** seedha `false`, `st.top()` mat chhoo.
> - **end me `return st.empty()`:** `"("` me khula bacha = false.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> closing pe seedha `st.top()` (khaali pe crash) · end me `return true` (`"("` pe galat)
>
> 8-Apr pehla solve, `"(]"` pe: jodi nahi bani to `return false` likha hi nahi, loop chalta raha aur true aaya · pop pehle kar diya, `!st.empty()` check baad me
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
    return st.empty();                      // ★ end me stack KHAALI = valid. return true NAHI: "(" me khula bacha, st.empty() = false (sahi), true galat
}
```

**Milte-julte (mann ho to):** LC-1021 Remove Outermost Parentheses · LC-32 Longest Valid Parentheses



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MIN ADD TO MAKE PARENTHESES VALID, do ginti, stack nahi ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: ')' pe close_needed bacha ho to ghatao, warna open_needed++; jawab dono ka jod.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Minimum Add to Make Parentheses Valid (LC-921)
> int open_needed = 0;
> int close_needed = 0;
> for (auto &it : s) {
>     if (it == '(')
>         close_needed++;                            (iska band aana baaki)
>     else {
>         if (close_needed > 0)
>             close_needed--;                        (kisi khule se jodi bani)
>         else
>             open_needed++;                         (akela band, aage khula chahiye)
>     }
> }
> return open_needed + close_needed;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Min Add, LC-921):** ')' pe hamesha `close_needed--` kiya.
>
> **Raasta:** s = "())"   (sahi 1). Ungli aakhri ) pe. close_needed abhi 0 hai.
>
> - Ghataya to kitna hua?
> - Kya "minus itne bracket" jodne ka matlab banta hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - -1 ho gaya.
> - Nahi banta. close_needed 0 ho to ye ) akela hai: `open_needed++`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Min Add, LC-921):** jodi ban gayi, phir bhi `open_needed++` ho gaya (13-Jul).
>
> **Raasta:** s = "(())"   (sahi 0). Ungli pehle ) pe.
>
> - Koi ( khula khada hai?
> - Jodi ban gayi to naya bracket jodna padega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan, do khade hain.
> - Nahi padega. Jodi bani to SIRF `close_needed--`. `open_needed++` sirf else me.
>
> </details>

### ▸ MINIMUM ADD TO MAKE PARENTHESES VALID (LC-921)

**SAWAAL**

Ek string me sirf '(' aur ')' hain.
Kam se kam kitne bracket jodne padenge taaki string valid ho jaaye, wo ginti lautao.

**Example 1**
```
Input:  s = "()))(("
Output: 4
Kyun:   pehla () theek · agle do ')' ka koi '(' nahi -> 2 '(' jodne padenge
        aakhri do '(' band nahi hue -> 2 ')' jodne padenge · total 4
```

**Example 2**
```
Input:  s = "())"
Output: 1
Kyun:   () theek, aakhri ')' ka koi '(' nahi -> ek '(' jodo.
```

**Example 3**
```
Input:  s = "((("
Output: 3
Kyun:   teeno '(' khule reh gaye -> teen ')' jodo.
```

**Example 4**
```
Input:  s = "()"
Output: 0
Kyun:   pehle se valid, kuch nahi jodna.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar VALID PARENTHESES ka bhai.
- Valid parentheses me sirf haan / na batana tha. Yahan ginti chahiye, aur bracket sirf ( ) hain: poora dabba chahiye ya kisi aur cheez se kaam chalega?
- copy pe "())(" chala: kaunse bracket akele bache, kaun kis taraf ka?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> s :  (   )   )   )   (   (
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 4 jodne padenge. Do ) ka ( nahi, do ( ka ) nahi.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> i = 0   aaya (                                    -> khule: 1
> i = 1   aaya )   khula hai ? haan -> jodi bani    -> khule: 0
> i = 2   aaya )   khula hai ? nahi                 -> ye ) akela, gin lo     akele ): 1
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye sawaal copy pe likh:
> 1. Bracket ek hi type ka hai: poora DS chahiye ya ginti se kaam chalega?
> 2. String khatam pe jo `(` khule bache, unka kya?
> 3. Jawab kin do ginti se banega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **do ginti, stack nahi:** `close_needed` (khule `(`), `open_needed` (akele `)`).
> - **`)` aaya:** khula hai to `close_needed--`, nahi to `open_needed++`.
> - **jawab:** `open_needed + close_needed`.
> - **Arpan (13-Jul):** "stack to lenge na isme? ... tune stack me dala isliye main stack se kar raha, warna counter wala bahut easy hai."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `)` pe hamesha `close_needed--` (minus me gaya) · answer akela ek counter (dono taraf bache)
>
> 13-Jul: pehle valid parentheses wala code, end me `st.empty()` (true / false) lautaya, jabki ginti chahiye thi · 6/6 pass ke baad bhi chhupa bug: match hua `)` bhi `open_needed` me gina, `"(())"` pe 0 nahi aaya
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
        }
    }
    return open_needed + close_needed;      // ★ dono bache = utne insert
}
```

**Milte-julte (mann ho to):** LC-1541 Minimum Insertions to Balance a Parentheses String · LC-1249 Minimum Remove to Make Valid Parentheses



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MIN STACK, har value ke saath us waqt ka min ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: push karte waqt jodi me {val, ab tak ka min} rakho.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Min Stack (LC-155)
> stack<pair<int, int>> st;                          ({val, yahan tak ka min})
>
> push(val) ->  int minVal = st.empty() ? val : min(st.top().second, val);
>               st.push({val, minVal});              (har value ke saath us waqt ka min)
> pop()     ->  st.pop();
> top()     ->  st.top().first;
> getMin()  ->  st.top().second;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Min Stack, LC-155):** `top()` me min lauta diya (8-Apr, do stack wala).
>
> **Raasta:** push(5) push(3) push(7). Sabse upar jodi {7, 3} hai.
>
> - `top()` upar wali VALUE maangta. Jodi ka kaunsa hissa?
> - `getMin()` sabse chhota maangta. Kaunsa hissa?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - first = 7.
> - second = 3.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Min Stack, LC-155): ek hi `min` variable kyun nahi?**
>
> **Raasta:** push(5) push(3) push(7) pop() pop() getMin()   (sahi 5)
>
> ```
> push 5, 3, 7     min = 3
> pop  (7 gaya)    min = 3
> pop  (3 gaya)    min = 3        stack me sirf 5 bacha, par min abhi bhi 3  (galat)
> ```
>
> 3 ke jaate hi purana 5 wapas chahiye.
>
> - Jodi {val, min} me wo 5 kahan likha pada hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Neeche wali jodi {5, 5} me. 3 wali jodi gayi to wahi top ban gayi, uska second = 5.
>
> </details>

### ▸ MIN STACK (LC-155)

**SAWAAL**

Ek stack banao jisme push(val), pop(), top() aur getMin() chaaron O(1) me chalein.
getMin() stack me abhi ka sabse chhota number deta hai.

**Example 1**
```
Input:  push(-2) push(0) push(-3) getMin() pop() top() getMin()
Output: getMin() -> -3,  top() -> 0,  getMin() -> -2
Kyun:   stack [-2,0,-3] me sabse chhota -3.
        -3 pop hone ke baad stack me [-2,0] bacha -> upar 0, sabse chhota -2.
```

**Example 2**
```
Input:  push(2) push(0) push(3) push(0) getMin() pop() getMin() pop() pop() getMin()
Output: getMin() -> 0,  getMin() -> 0,  getMin() -> 2
Kyun:   stack [2,0,3,0] -> chhota 0.
        ek pop -> [2,0,3]: upar wala 0 gaya, par neeche ek 0 abhi baaki -> chhota 0.
        do pop -> [2] -> chhota 2.
```

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (ye kaam chala)
>
> ```
> push(5)  push(3)  push(7)  getMin()  pop()  getMin()  pop()  getMin()
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> getMin() = 3, 7 gaya to bhi 3, 3 gaya to 5.
> ```
>
> **▸ CODE KI TARAH CHAL** (stack me har value ke saath {value, us waqt ka min})
>
> ```
> push(5)    stack khaali                  -> {5, 5}       rakhe: {5,5}
> push(3)    top ka min 5, naya 3          -> {3, 3}       rakhe: {5,5} {3,3}
> push(7)    top ka min 3, naya 7          -> {7, ?}       rakhe: {5,5} {3,3} {7,?}
> getMin()   top ka min                    -> 3
> pop()      top {7,?} gaya                                rakhe: {5,5} {3,3}
> getMin()   top ka min                    -> 3
> pop()      top {3,3} gaya                                rakhe: {5,5}
> getMin()   top ka min                    -> ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye sawaal copy pe likh:
> 1. Ek akela `mn` variable rakha hota to dono pop ke baad `mn` me kya pada hota? Purana min 5 wapas kahan se aata?
> 2. push(7) pe 7 ke saath min me kya gaya, 7 ya kuch aur? Kis do cheez me se chhota?
> 3. Pehla push(5) pe stack khaali: top ka min padhne jaoge to?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **pair `{val, yahan tak ka min}`:** pop pe neeche wale ka min apne aap sahi.
> - **push:** `int minVal = st.empty() ? val : min(st.top().second, val);`
> - **getMin:** `st.top().second`, koi loop nahi.
> - **Arpan (8-Apr, isi 5, 3, 7 pe copy pe):** "5, 3 ab 7 aaya to 3 chahiye usko rahe, 7 koi nahi."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `push` me seedha `min(st.top().second, val)` (khaali pe top nahi) · ek single `min` variable (pop pe purana min wapas nahi)
>
> 8-Apr (do stack wala): `top()` me min wale stack ka top lautaya · min stack me sirf `val > st2.top()` pe push, chhota aaya to kuch nahi gaya · ek push upar aur ek if / else me (double push, getMin 3 ki jagah 7)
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



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): QUEUE USING STACKS, output khaali ho tabhi palto ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: output khaali ho tabhi input ka sab output me palat do.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ IMPLEMENT QUEUE USING STACKS (LC-232, Walmart R2)

**SAWAAL**

Sirf stack (push, pop, top, empty) ka use karke ek queue (pehle aaya, pehle gaya) banao.
push(x) peeche daalta hai, pop() aage wala nikaalta hai, peek() aur empty() bhi chahiye.

**Example 1**
```
Input:  push(1) push(2) peek() pop() push(3) pop() pop() empty()
Output: peek() -> 1,  pop() -> 1,  pop() -> 2,  pop() -> 3,  empty() -> true
Kyun:   queue me jo pehle aaya wahi pehle nikalta -> 1, phir 2, phir 3, ab khaali.
        3 baad me aaya, isliye 2 ke baad hi nikla.
```

**Example 2**
```
Input:  push(5) push(6) push(7) pop() push(8) pop() peek() empty()
Output: pop() -> 5,  pop() -> 6,  peek() -> 7,  empty() -> false
Kyun:   line: 5 6 7 -> 5 gaya -> 6 7 8 -> 6 gaya -> 7 8
        aage 7 khada, aur 7, 8 abhi bache -> khaali nahi.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `output` me kuch bacha ho tab bhi `input` palta · `pop` me pehle `output.pop()`, phir top (agla lautaya)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Queue using Stacks, LC-232): khaali ho TABHI kyun?**
>
> **Raasta:** push(5) push(6) push(7) pop() push(8) pop()   (sahi pop: 5, phir 6)
>
> ```
> har pop pe palta, output khaali ho ya nahi:
> pop()      5 6 7 palte     output (upar se)  5 6 7     ->  5 nikla
> push(8)    input = 8       output (upar se)  6 7
> pop()      8 bhi palta     output (upar se)  8 6 7     ->  8 nikla      (sahi 6)
> ```
>
> - 8 sabse baad me aaya tha, sabse aage kaise pahunch gaya?
> - Use palatne ka sahi waqt kab tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Palatne se 8, 6 aur 7 ke UPAR baith gaya.
> - Jab 6 aur 7 dono nikal chuke, yaani output khaali: `if (output.empty())`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Queue using Stacks, LC-232):** `pop()` me pehle `output.pop()` kiya, phir top padha.
>
> **Raasta:** output (upar se) 5 6 7, lautana 5 hai.
>
> - Pehle pop kar diya to ab upar kaun?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 6, agla wala.
> - Isliye pehle `int x = output.top();`, phir pop, phir x lautao.
>
> </details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (ye kaam copy pe likh, phir har STEP ke neeche wala chala; atka tabhi neeche CODE khol)
>
> ```
> push(5)  push(6)  push(7)  pop()  push(8)  pop()         (queue = jo pehle aaya wo pehle nikle)
> pehla pop -> 5, doosra pop -> 6.
>
> do stack:   input  = push yahan
>             output = pop / peek yahan se
>
>
> STEP 1: push(x)
>
>     input.push(x);
>         push 5, 6, 7      input: 5 6 7 (7 upar)      output: khaali
>
>
> STEP 2: pop()
>
>     output.empty()  ->  tabhi palto     jab tak input khaali na ho:
>                                             output.push(input.top());
>                                             input.pop();
>
>         pehla pop         output khaali hai, haan palto
>                           input: khaali              output: 7 6 5 (5 upar)
>
>     x = output.top();                   PEHLE bachao     <- YAHAN FISLA THA (pehle pop kiya)
>         pehla pop         x = 5         pehle pop karte to upar 6 hota, wahi lautta
>
>     output.pop();
>         pehla pop         output: 7 6 (6 upar)
>
>     return x;             5 nikla
>
>
>     push(8)               input: 8                   output: 7 6 (6 upar)
>
>
>     doosra pop            output khaali hai ? nahi, 7 6 bache, mat palto     <- YAHAN FISLA THA
>                           palta to 8 upar aa jaata aur order toot jaata
>                           x = 6, 6 nikla             output: 7
>
>
> STEP 3: peek()            wahi palto (output khaali ho tabhi), phir
>
>     return output.top();                sirf dekhna, pop nahi
>
>
> STEP 4: empty()           input aur output DONO khaali  ->  true,  warna false
>         yahan             input: 8,  output: 7       ->  false
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **do stack kyun:** stack ulta nikaalta. Ek baar ulta, phir doosre me ulta = seedha, jo pehle aaya wahi upar.
> - **output khaali ho tabhi kyun:** output me jo bache hain wo purane hain, unhe pehle nikalna hai.

<details open><summary><b>CODE</b> (poora)</summary>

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
        if (output.empty()) {               // TRAP: output me kuch bacha ho tab palta -> order toot jaata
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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-225 Implement Stack using Queues



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): EVALUATE RPN, pehle b nikaalo phir a ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: operator aaya to pehle b nikaalo, phir a, aur solve(a, b, token) wapas push.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ EVALUATE REVERSE POLISH NOTATION (LC-150)

**SAWAAL**

String ka array tokens: har token ek number (minus wala bhi, "-11") ya operator (+ - \* /).
Operator apne dono number ke BAAD aata hai.
Poore hisaab ka jawab lautao; "/" zero ki taraf kaato.

**Example 1**
```
Input:  tokens = ["2","1","+","3","*"]
Output: 9
Kyun:   (2 + 1) * 3 = 9
```

**Example 2**
```
Input:  tokens = ["4","13","5","/","+"]
Output: 6
Kyun:   4 + (13 / 5) = 4 + 2 = 6      (13 / 5 = 2.6, zero ki taraf kaata -> 2)
```

**Example 3**
```
Input:  tokens = ["10","6","9","3","+","-11","*","/","*","17","+","5","+"]
Output: 22
Kyun:   9 + 3 = 12  ->  12 * -11 = -132  ->  6 / -132 = 0 (zero ki taraf kaata)
        ->  10 * 0 = 0  ->  0 + 17 = 17  ->  17 + 5 = 22
```

**Example 4**
```
Input:  tokens = ["3","4","-"]
Output: -1
Kyun:   3 - 4 = -1. Pehla number 3 hai, doosra 4 (ulta nahi: 4 - 3 nahi).
```

<details><summary>Dabba ki tasveer (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **MATHS (pattern nahi, pehle se pata):** C++ me int `/` zero ki taraf kaatta hai. 13 / 5 = 2 · -7 / 2 = -3 (-4 nahi).
>
> **▸ COPY + TEMPLATE** (tokens copy pe likh, phir har line ke neeche wala token chala; atka tabhi neeche CODE khol)
>
> ```
> tokens :  4   13   5   /   +            (operator apne dono number ke BAAD aata hai)
>                                         13 / 5 = 2, phir 4 + 2 = 6
>
>
> solve(a, b, token)                      token jo ho, wahi hisaab lautao
>         +   ->  a + b
>         -   ->  a - b
>         /   ->  a / b
>         *   ->  a * b                   (code me long karke guna)
>
>
> evalRPN(tokens)
>
> stack<int> st                           stack me NUMBER
>
>
> har token pe loop
>
>     token == "+" || "-" || "/" || "*"   ->  operator aaya, sabse baad wale do nikaalo
>
>         b = st.top(),  st.pop()         PEHLE b kyun: upar wala = doosra number (right wala)
>         a = st.top(),  st.pop()         phir a = pehla number (left wala)
>         st.push(solve(a, b, token))     jawab WAPAS stack me kyun: agla operator ise lega
>
>             token /      stack [4 13 5]     b = 5, a = 13.   13 / 5 = 2, wapas daalo     [4 2]
>                                             ulta hua to 5 / 13 = 0, galat
>
>     warna                               ->  number aaya
>
>         st.push(stoi(token));           stoi kyun: token string hai, "13" se 13
>
>             token 13     stack [4]          number, daalo                               [4 13]
>
>
> return st.top();                        stack me ek hi bacha, 6
> ```
>
> - **Arpan (19-Jun):** "token aaya to hum b aur a nikalenge aur usko evaluate karenge, aur koi string aayi to integer me convert karke stack me daalenge."
> - **Arpan (26-Nov):** "ye copy pen se nikla, 13 aur 5 wala case galat banta, wo ho jaata. Easy hai."
>
> <details open><summary>$\color{#3FB950}{\large\pmb{\mathbf{ARPAN\ BHAI,\ YAHAN\ TU\ NAHI\ FISLA}}}$</summary>
>
> koi galti nahi mili: 19-Jun aur 26-Nov dono baar saare test pehli baar me pass. a / b ka ulta order copy pe 13 / 5 chala ke pehle hi pakad liya (26-Nov).
>
> </details>

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **stack kyun:** operator ko hamesha sabse BAAD wale do number chahiye.
> - **`solve(a, b)` me order kyun:** `+` aur `*` ulte bhi chalte, `-` aur `/` nahi.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-224 Basic Calculator · LC-227 Basic Calculator II



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): CAR FLEET, ulta sort + time ka stack ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: cars ko ulta (greater) sort karo, timeTaken top se zyada ho tabhi push; stack ka size = fleet.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ CAR FLEET (LC-853)

**SAWAAL**

Ek-lane sadak, manzil target pe. Gaadi i position[i] pe hai aur speed[i] se chalti hai.
Overtake nahi hota: tez gaadi aage wali dheemi ko pakad le to uske peeche usi speed se chalti hai = ek FLEET (manzil pe saath pahunche to bhi ek).
Kitne fleet pahunchenge?

**Example 1**
```
Input:  target = 12, position = [10,8,0,5,3], speed = [2,4,1,1,3]
Output: 3
Kyun:   akele chalein to manzil tak ghante:  10 -> 1,  8 -> 1,  5 -> 7,  3 -> 3,  0 -> 12
        10 aur 8 dono 1 ghante -> saath pahunche -> ek fleet
        3 wali akeli 3 ghante leti, par aage wali 5 (7 ghante) ko pakad leti -> ek fleet
        0 akela 12 ghante, kisi ko nahi pakadta -> ek fleet.  Kul 3.
```

**Example 2**
```
Input:  target = 10, position = [7,4], speed = [2,5]
Output: 1
Kyun:   7 wali 1.5 ghante, 4 wali 1.2 ghante -> peeche wali pakad leti -> ek
```

**Example 3**
```
Input:  target = 10, position = [3], speed = [3]
Output: 1
Kyun:   ek hi gaadi = ek fleet.
```

**Example 4**
```
Input:  target = 100, position = [0,2,4], speed = [4,2,1]
Output: 1
Kyun:   akele ghante:  4 -> 96,  2 -> 49,  0 -> 25
        sabse aage 4 sabse dheemi (96). Peeche wali dono pehle pahunchti, to pakad leti -> ek.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `stack<int>` (1.5 kat ke 1)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Car Fleet, LC-853):** `stack<int>` rakha tha.
>
> **Raasta:** target = 10, cars (7,2) (4,5)   (sahi 1). Pehli ka time 1.5, doosri ka 1.2.
>
> - 1.5 ko int stack me daala to kya bacha?
> - Ab 1.2 usse zyada laga ya kam?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 bacha.
> - Zyada laga, galat push:
>
> ```
> stack<int>       1.2 > 1   ?  haan  ->  push        jawab 2   (galat)
> stack<double>    1.2 > 1.5 ?  nahi  ->  push nahi   jawab 1
> ```
>
> </details>
>
> **Raasta:** target = 12, cars {pos, speed} sort ke baad = (10,2) (8,4) (5,1) (3,3) (0,1)
>
> ```
> (10,2)    (12 - 10) / 2 = 1     stack khaali     ->  push
> (8,4)     (12 - 8) / 4  = 1     1 > 1 ?  nahi    ->  usi fleet me
> (5,1)     (12 - 5) / 1  = 7     7 > 1 ?  haan    ->  push
> (3,3)     (12 - 3) / 3  = 3     ?
> ```
>
> (3,3) tez hai, akeli 3 ghante me pahunch jaati. Par aage 7 wali chal rahi hai.
>
> - Push hogi ya nahi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi. (5,1) wali ko raste me pakad ke uske peeche atak gayi.
>
> ```
> (3,3)     (12 - 3) / 3  = 3     3 > 7 ?   nahi    ->  usi fleet me
> (0,1)     (12 - 0) / 1  = 12    12 > 7 ?  haan    ->  push
> stack     1, 7, 12              size 3 = 3 fleet
> ```
>
> </details>

<details><summary>Sadak ki tasveer (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **MATHS (pattern nahi, pehle se pata):** waqt = (manzil - position) / speed, double me. (10 - 7) / 2 = 1.5 (int me 1 ban jaata). (tera test 11: manzil 10, gaadi 7, speed 2)
>
> **▸ COPY + TEMPLATE** (gaadiyan copy pe likh, phir har STEP ke neeche wali gaadi chala; atka tabhi neeche CODE khol)
>
> ```
> position :  10   8   0   5   3          manzil = 12, ek lane, overtake mana
> speed    :   2   4   1   1   3
>
> 3 fleet. {10, 8} saath, {5, 3} saath (3 wali raste me 5 ko pakad leti), {0} akeli.
>
>
> STEP 1: cars banao, vector<pair<int, int>>
>
>     n baar   cars.push_back({position[i], speed[i]});       position PEHLE kyun: sort usi pe
>         (10,2) (8,4) (0,1) (5,1) (3,3)
>
>
> STEP 2: sort(begin(cars), end(cars), greater<pair<int, int>>());
>
>         (10,2) (8,4) (5,1) (3,3) (0,1)                      ulta kyun: manzil ke PAAS wali pehle,
>                                                             peeche wali usi se takraati
>
>
> STEP 3: stack<double> st                (har fleet ka waqt)     <- YAHAN FISLA THA (int rakha)
>                                         double kyun: 1.5 int me 1 ban ke galat fleet milata
>
>
> STEP 4: har car pe:  pos = it.first,  speed = it.second
>
>     timeTaken = (double)(target - pos) / speed;             akeli chale to kitna waqt
>
>     st.empty() || timeTaken > st.top()    ->  st.push(timeTaken);     naya fleet
>
>         (5,1)     (12 - 5) / 1  = 7      top 1      7 > 1  haan    push, naya fleet
>
>     warna                                 ->  kuch nahi               aage wale me mil gayi
>
>         (3,3)     (12 - 3) / 3  = 3      top 7      3 > 7  nahi    tez hai, par 7 wali ko raste me
>                                                                    pakad ke uske peeche atak gayi
>
>
> STEP 5: return st.size();               [1 7 12], size 3 = 3 fleet
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **sort kyun:** overtake mana hai, to har gaadi ko sirf apne AAGE wali rok sakti. Aage wali pehle dekhni padegi.
> - **stack ka top kyun:** top = theek aage wale fleet ka waqt. Usse zyada waqt laga to pakad nahi paayi = naya fleet.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int carFleet(int target, vector<int> &position, vector<int> &speed) {
    // {(10, 2), (8, 4), (5, 1)}
    int n = position.size();
    vector<pair<int, int>> cars;
    for (int i = 0; i < n; i++)
        cars.push_back({position[i], speed[i]});
    sort(begin(cars), end(cars), greater<pair<int, int>>());   // manzil ke paas wali pehle
    stack<double> st;                                           // ★ double, int nahi: (10 - 7) / 2 = 1.5 int me 1 ban ke galat fleet milata (manzil 10, gaadi 7, speed 2)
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

</details>

<details><summary>DRY RUN: target=12, position=[10,8,0,5,3], speed=[2,4,1,1,3] (dry run ke baad khol)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-1776 Car Fleet II





<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): ASTEROID COLLISION, naya minus wala sirf stack ke TOP plus se takraata ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai. Iski trick: plus aaya to push. Minus aaya to top pe bade plus tak while se phodo, phir teen case.**
>
> Last Stone jaisi feeling, par wahan koi bhi do bhaari uthate the; yahan kaun takraayega ye LINE tay karti hai.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ ASTEROID COLLISION (LC-735)

**SAWAAL**

Ek line me asteroids. Value ka size = asteroid ka size, sign = direction (+ right, - left). Sab ek speed se chalte hain.
Takraayein to chhota phat jaata hai, barabar ho to dono. Same direction wale kabhi nahi takraate.
Saari takkar ke baad jo bache, line ke order me lautao.

**Example 1**
```
Input:  [5, 10, -5]
Output: [5, 10]
Kyun:   -5 aur 10 takraaye, 10 bada, -5 phata. 5 aur 10 ek hi taraf, kabhi nahi milte.
```

**Example 2**
```
Input:  [8, -8]
Output: []
Kyun:   barabar size, dono phate.
```

**Example 3**
```
Input:  [10, 2, -5]
Output: [10]
Kyun:   -5 pehle 2 se (2 phata), phir 10 se (-5 phata).
```

**Example 4**
```
Input:  [3, 5, -6, 2, -1, 4]
Output: [-6, 2, 4]
Kyun:   + right jaata, - left jaata. Takkar tabhi jab + ke baad - aaye.

        3, 5      dono right ja rahe, takkar nahi
        -6        left aa raha, saamne 5:   6 > 5, 5 phata
                  phir saamne 3:            6 > 3, 3 phata
                  aage koi nahi, -6 bacha
        2         right ja raha. -6 left ja raha, dono door hote gaye
        -1        left aa raha, saamne 2:   2 > 1, -1 khud phata
        4         right ja raha, 2 bhi right, takkar nahi

        bache:  -6  2  4
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - 17-Dec: ant me `reverse` ki jagah `sort` likha. 11 test me bache hue sorted hi the, isliye PASS; `[10, 5]` aur `[-3, -7]` pe pakda gaya.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Asteroid Collision, LC-735):** ant me `reverse` ki jagah `sort` likha (17-Dec).
>
> **Raasta:** [10, 5]   (sahi [10, 5]). Koi takkar nahi. Stack se nikla 5, 10.
>
> - Line me pehle kaun khada tha?
> - sort karne se 10 aage aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 10 pehle tha.
> - Nahi, sort ne 5 10 hi rakha (galat). reverse 10 5 deta hai.
> - Sawaal line ka order maangta, chhota-bada nahi.
>
> </details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (asteroids copy pe likh, phir har line ke neeche wala asteroid chala; atka tabhi neeche CODE khol)
>
> ```
> asteroids :   3   5   -6   2   -1   4          jawab  -6 2 4
>               +  = right ja raha       -  = left aa raha
>
>
> har asteroid pe loop, i = 0 se
>
>     if (asteroids[i] > 0)                             PLUS aaya
>         st.push(asteroids[i]);
>             3, 5                    dono right ja rahe, takkar nahi
>
>
>     else                                              MINUS aaya, teen line, ISI order me
>
>         while (!st.empty() && st.top() > 0 && st.top() < abs(asteroids[i]))
>             st.pop();
>             top 5, aaya -6          5 < 6, 5 phata
>             ab top 3                3 < 6, 3 bhi phata, stack khaali
>
>             st.top() > 0 kyun       top -2, aaya -1: dono left ja rahe, takkar nahi
>
>
>         if (!st.empty() && st.top() == abs(asteroids[i]))
>             st.pop();
>             top 8, aaya -8          barabar, dono phate.  isliye -8 push nahi
>
>
>         else if (st.empty() || st.top() < 0)
>             st.push(asteroids[i]);
>             aaya -6, stack khaali   5 aur 3 phat chuke, saamne koi nahi, -6 bacha
>
>
>         teeno nahi chale            top BADA plus hai, aaya hua khud phat gaya, kuch nahi karna
>
>
> stack se ans me nikaalo             top pehle nikalta, isliye ULTA
> reverse(begin(ans), end(ans));      <- YAHAN FISLA THA (sort likha)
>                                     sort nahi: line ka order chahiye, chhota-bada nahi
> return ans;
> ```
>
> <details><summary>Poora dry run (khol)</summary>
>
> ```
> aaya     kya hua                                   stack (right wala = top)
>  3       plus, push                                3
>  5       plus, push                                3 5
> -6       5 < 6 pop,  3 < 6 pop,  khaali, push      -6
>  2       plus, push                                -6 2
> -1       top 2 bada hai, -1 khud phata             -6 2
>  4       plus, push                                -6 2 4
>
> nikaala  4 2 -6       reverse  ->  -6 2 4
> ```
>
> </details>
>
> - **Khaali ya top pe minus:** minus push (Arpan: "warna `-2 -1 1 2` fail").
> - **`else if` hi kyun, seedha `else` nahi:** `5 10 -5` me top 10 bada bacha, `-5` push hua to stack me minus aa jaata (Arpan: "warna `5 10 -5` fail").

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **stack kyun:** naya minus wala hamesha sabse AAKHRI bache se bhidta, wahi top hai.
> - **while kyun:** ek bada minus kai chhote plus phod sakta (-6 ne 5 aur 3 dono).
> - **teen case kyun:** while ke baad top ya to barabar, ya hai hi nahi / minus, ya bada plus.

<br>

> [!IMPORTANT]
> **PEHCHAAN:** "line me chalte, peeche wale se takraate" -> naya aaya hamesha AAKHRI bache se bhidta = stack ki chaal. Arpan (17-Dec): "`stack` class zaroori nahi, vector / deque bhi chalega, bas peeche wala; else if wali shart bhool bhi jao to copy pe example fail hote hi aa jaati."

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> asteroidCollision(vector<int> &asteroids)
{
    vector<int> ans;
    stack<int> st;

    for (int i = 0; i < asteroids.size(); i++)
    {
        if (asteroids[i] > 0)
        {
            st.push(asteroids[i]);
        }
        else
        {
            while (!st.empty() && st.top() > 0 && st.top() < abs(asteroids[i]))   // ★ chhote plus phodo
            {
                st.pop();
            }
            if (!st.empty() && st.top() == abs(asteroids[i]))   // ★ barabar = dono phate
            {
                st.pop();
            }
            else if (st.empty() || st.top() < 0)   // ★ khaali / top pe minus = takraane wala koi nahi, push: [-2, -1, 1, 2] me -1 push, warna fail
                                                   // ★ seedha else NAHI: [5, 10, -5] me -5 ko 10 ne phoda, top pe 10 hai; else hota to phata -5 bhi push = galat
            {
                st.push(asteroids[i]);
            }
        }
    }

    while (!st.empty())
    {
        ans.push_back(st.top());
        st.pop();
    }
    reverse(begin(ans), end(ans));   // ★ sort NAHI: [10, 5] -> 10 5 hi chahiye
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-2751 Robot Collisions





<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): REMOVE K DIGITS, Next Smaller ka pop bas k ki had tak ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai. Iski trick: stack me chhote hi rahenge; bada top tab tak hatao jab tak k bacha hai.**
>
> Next Smaller jaisa hi pop, bas har pop ek digit hatana hai, isliye k ki had.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ REMOVE K DIGITS (LC-402)

**SAWAAL**

Ek number string `num` (sirf digit) aur `k`. Theek `k` digit hatao taaki jo number bache wo SABSE CHHOTA ho.
Bache digit ka order wahi rahega, sirf hatana hai. Aage ke zero hata do ("0200" -> "200"). Kuch na bache to "0".

**Example 1**
```
Input:  num = "1432219", k = 3
Output: "1219"
Kyun:   4, 3 aur ek 2 hatao: 1 2 1 9 bacha.
```

**Example 2**
```
Input:  num = "10200", k = 1
Output: "200"
Kyun:   1 hatao: "0200", aage ka zero gaya -> "200".
```

**Example 3**
```
Input:  num = "10", k = 2
Output: "0"
Kyun:   dono hat gaye, kuch nahi bacha.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - 18-Dec: peeche ke zero hatane ke baad saare digit 0 the to khaali string bachi, `""` lauta diya, `"0"` chahiye tha. `"1234567890", k = 9` aur `"10001", k = 4` pe pakda (10/12 -> 12/12).
> - 21-Dec REDO_1: main condition (top bada ho to pop, k ki had tak) copy pe sahi nikli, par teeno jagah "0" wala hissa bhoola: (1) aage ke zero hatane (2) `if (st.empty()) return "0";` (3) zero hatane ke baad `if (ans.size() > 0)` warna `"0"`. Teeno ek hi sawaal: "kuch na bache ya sirf zero bachein to?" -> `"9", k = 1` aur `"10200", k = 1` pe copy pe chalao.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Remove K Digits, LC-402):** teeno jagah "0" wala hissa bhoola (18-Dec, 21-Dec REDO_1)
> ```
> ZERO KA JAAL 1:  loop ke baad stack hi khaali
>     test case:  num = "9", k = 1
>     9 pop hua  ->  k khatam, stack khaali
>     lautaoge kya?
>
>
> ZERO KA JAAL 2:  stack se nikaal ke ans me joda, ans ULTA bana
>     test case:  num = "10200", k = 1
>     0 aaya, top 1 bada  ->  1 pop (k = 0)
>     stack (neeche se upar)  =  0 2 0 0
>     ans me nikaala          =  "0020"
>     sahi jawab "200" hai.  Kaunsa '0' bekaar, ans ke kis taraf se hatega?
>
>
> ZERO KA JAAL 3:  zero hatate-hatate ans hi khaali
>     test case:  num = "100", k = 1
>     0 aaya, top 1 bada  ->  1 pop (k = 0)
>     stack                   =  0 0
>     ans me nikaala          =  "00"
>     bekaar zero hatao       :  "00"  ->  "0"  ->  ""
>     ans khaali bacha.  lautaoge kya?
> ```
>
> <details><summary>Atak gaya? Khol</summary>
>
> - JAAL 1: "0". Isliye `if (st.empty()) return "0";`
> - JAAL 2: ans ke PEECHE se, aakhri wala '0'.
>
> ```
> "0020"   ->   peeche ka 0 hatao   ->   "002"   ->   reverse   ->   "200"
> ```
>
> - JAAL 3: "0". ans me kuch bacha ho tabhi reverse karke lautao.
>
> </details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (tera wala; copy pe likh, phir har STEP ke neeche wala digit chala; atka tabhi neeche CODE khol)
>
> ```
> 1  0  2  0  0          k = 1            aage ka 1 hatao -> 0200 -> 200
>
> stack<char> st, isme digit, top = right side
>
>
> STEP 1: har num[i] pe
>
>     while  !st.empty()  &&  k > 0  &&  st.top() > num[i]
>             st.pop();                   bada top hatao
>             k--;                        har pop = ek digit hataya, isliye k ki had tak
>
>     while ke baad   st.push(num[i]);
>
>         index 1 ka 0     stack 1,    k = 1     top 1 > 0, haan pop, k = 0       push ke baad 0
>         index 3 ka 0     stack 0 2,  k = 0     top 2 bada hai, par k khatam     push ke baad 0 2 0
>
>
> STEP 2: k abhi bacha, while (k > 0)     ->  st.pop();  k--;
>         yahan k = 0, kuch nahi          "12345" me koi pop nahi hua tha, wahan kaam aata
>
>
> STEP 3: st.empty()                      ->  return "0";     <- YAHAN FISLA THA (ZERO KA JAAL 1)
>         yahan 0 2 0 0 bacha             "10", k = 2 me sab hat gaya, wahan "0"
>
>
> STEP 4: stack se ans me nikaalo         ans ULTA bana
>         ans = "0020"
>
>
> STEP 5: jab tak  ans.size() != 0  &&  ans.back() == '0'
>             ans.pop_back();             <- YAHAN FISLA THA (ZERO KA JAAL 2)
>         "0020"  ->  "002"               peeche ke 0 = asli number ke aage ke 0
>                                         back ab 2 hai, ruk gaye
>
>
> STEP 6: ans.size() > 0                  ->  reverse(ans), return ans;
>         "002"  ->  "200"
>
>         warna                           ->  return "0";     <- YAHAN FISLA THA (ZERO KA JAAL 3)
> ```
>
> <details><summary>Poora dry run (khol)</summary>
>
> ```
> 1  0  2  0  0          k = 1
>
>         aaya    stack        k                                      push ke baad
>         1       khaali       1                                      1
>         0       1            1    top 1 > 0, haan pop, k = 0        0
>         2       0            0    k khatam, pop nahi                0 2
>         0       0 2          0    top 2 bada hai, par k khatam      0 2 0
>         0       0 2 0        0    k khatam                          0 2 0 0
> ```
>
> </details>
>
> - **Nikaala:** top se `0020` aaya = ULTA. Peeche ke `0` hatao -> `002`, reverse -> `200` (Arpan: "10200 pe stack me 0200, nikla 0020, bas samjho").

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **bada top pop kyun:** aage ka digit jitna chhota, number utna chhota. Chhota aaya to usse pehle wala bada hatao.
> - **stack kyun:** hatana hamesha theek pichhle bache digit ko hai, wahi top.
> - **teen baar "0" kyun:** stack khaali, aage ke zero, aur sirf zero bachein: teeno alag jagah.

<br>

> [!IMPORTANT]
> **PEHCHAAN:** "k digit hatao, sabse chhota number, order wahi" -> aage wala bada aur peeche chhota aaye to bada hatao = monotonic stack (badhta hua). Greedy: jitna aage ka digit chhota, utna chhota number.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
string removeKdigits(string num, int k)
{
    stack<char> st;
    for (int i = 0; i < num.size(); i++)
    {
        // stack me chhote hi rahenge (tera comment)
        while (!st.empty() && k > 0 && st.top() - '0' > num[i] - '0')   // ★ bada top hatao, par sirf k tak
        {
            st.pop();
            k--;
        }
        st.push(num[i]);
    }

    // agar abhi bhi k bacha hai to stack se (peeche se) nikaalo (tera comment): "12345", k = 2 me koi pop nahi hua -> 123
    while (k > 0)
    {
        st.pop();
        k--;
    }

    if (st.empty())
    {
        return "0";
    }

    // ans me sab daalo, par stack se ULTA aayega (tera comment)
    string ans = "";
    while (!st.empty())
    {
        ans += st.top();
        st.pop();
    }

    // stack se ulta aaya: 10200 pe stack me 0200, nikla 0020 -> peeche ke 0 = asli number ke aage ke 0, hatao (tera comment)
    while (ans.size() != 0 && ans.back() == '0')
    {
        ans.pop_back();
    }

    if (ans.size() > 0)   // ★ saare 0 the to khaali bachi: "10001", k = 4 -> "0" lautao
    {
        reverse(begin(ans), end(ans));
        return ans;
    }
    return "0";
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai. (Pop ki chaal upar NEXT SMALLER wali, bas k ki had tak.)

**Milte-julte (mann ho to):** LC-316 Remove Duplicate Letters
