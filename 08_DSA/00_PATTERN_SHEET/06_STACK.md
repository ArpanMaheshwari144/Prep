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
> - Loop kis taraf se chale: nums = [3,1], har number ka NEXT smaller chahiye. do khambe bana, ek baar left se aur ek baar right se dabba chala (shart wahi), dry run kar: dono disha me 3 ka jawab kya aaya? kaunsi disha me 3 ko uske AAGE wala mila? dekh.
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

### SKELETON (ek hi, 3 cheez badalti)

```
     // ek hi skeleton, sirf 3 cheez badalti:
     // (1) cmp: `<` = GREATER dhoondh rahe, `>` = SMALLER (ulta lagta: top ko jab curr hara de)
     // (2) ans me kya: VALUE (next greater / smaller) · DISTANCE i - top (daily temp) · INDEX (histogram)
     // (3) disha: next = 0..n-1 · prev = n-1..0 (loop ulta) · circular = 2n loop, i % n
```

**KAB:** brackets match · "har element ka agla / pichhla bada ya chhota" · span · histogram



████████████████████████████████

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: MONOTONIC STACK  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 9 sawaal EK HI PARIVAAR ke: Next Greater -> Daily Temperatures -> Next Greater II -> Next Smaller -> Previous Smaller -> Next Smaller + Prev Greater -> Histogram -> Maximal Rectangle -> Online Stock Span.**
> Saancha (tera hi code):
> ```
> next greater   while (!st.empty() && nums[st.top()] < nums[i])
>                ans[topp] = nums[i];
> daily temp     while (!st.empty() && temps[st.top()] < temps[i])
>                ans[tp] = i - tp;                              <- upar wala, value ki jagah doori
> greater II     for (int i = 0; i < 2 * n; i++)
>                while (!st.empty() && nums[st.top()] < nums[i % n])
>                ans[tp] = nums[i % n];   st.push(i % n);       <- upar wala, 2 chakkar
> next smaller   while (!st.empty() && nums[st.top()] > nums[i])
>                ans[topp] = nums[i];                           <- next greater, < ki jagah >
> prev smaller   for (int i = nums.size() - 1; i >= 0; i--)    <- next smaller, loop ulta
>                while (!st.empty() && nums[st.top()] > nums[i])
> NS + PG        for (int i = 0; i < n; i++)
>                while (!st.empty() && nums[i] < nums[st.top()])
>                for (int i = n - 1; i >= 0; i--)
>                while (!st.empty() && nums[i] > nums[st.top()])
> histogram      vector<int> ans(n, n);   ans[tp] = i;          (default n, aur INDEX store)
>                vector<int> ns = nextSmaller(heights);         <- upar wala next smaller
>                vector<int> ps = prevSmaller(heights);         <- upar wala prev smaller
>                int width = ns[i] - ps[i] - 1;
>                ans = max(ans, heights[i] * width);
> maximal rect   if (matrix[i][j] == 1) heights[j] += 1;   else heights[j] = 0;
>                maxi = max(maxi, largestRectangleArea(heights));   <- upar wala HISTOGRAM
> stock span     while (!st.empty() && st.top().first <= price)
>                span += st.top().second;   st.push({price, span});
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ NEXT GREATER ELEMENT

**SAWAAL** Ek array diya hai. Har number ke liye uske daayi taraf jo pehla usse bada number hai, wo lautao. Koi bada na mile to -1.

- **e.g.** `[2,1,2,4,3] -> [4,2,4,-1,-1]`
- **kyun:** 2 ke aage pehla bada 4 · 1 ke aage 2 · 2 ke aage 4 · 4 aur 3 ke aage koi bada nahi -> -1
- **aur e.g.** `[1,3,2,4] -> [3,4,4,-1]` · `[5,4,3] -> [-1,-1,-1]`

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
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [2,1,2,4,3] pe 2 aaya: jawab abhi pata? nahi to kahan rakhoge? 1 aaya: kya hua? i = 2 pe 2 aaya: rakhe huon me kiska jawab mila, kis KRAM me nikaala? ye kram kaun rakhta hai?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (Arpan, 5-Dec): [2,1,2,4,3] pe index aage bhaagta, jinka jawab abhi nahi mila (pehle 2, phir 1) unhe kahin RAKHNA padega. i = 2 pe 2 aaya to sabse pehle 1 ka jawab mila = jo ABHI daala wahi pehle chahiye = stack. (Pattern pehle se dimaag me tha isliye seedha stack pe kooda; kabhi kiya hi na ho to array / deque pe bhatakte.)
>
> </details>
>
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2  3  4
> nums :  2  1  2  4  3
> ```
>
> **Sawaal:** har number ke RIGHT me jo PEHLA number usse bada ho, wahi uska jawab. Bada mile hi nahi to -1.
> Jawab `[4, 2, 4, -1, -1]` hona chahiye: index 0 ke 2 ko 4 mila, 1 ko 2, index 2 ke 2 ko 4, aur 4, 3 ko koi bada nahi.
>
> **Chal, saath chalte hain.** Har index pe dekh: kiska jawab mila, aur kaun abhi bhi intezaar me baitha hai.
>
> **index 0:** 2 aaya. Right me abhi kuch dekha hi nahi, iska jawab pata nahi. Intezaar me: 2.
>
> **index 1:** 1 aaya. 1 bada nahi, to 2 ka jawab nahi mila. 1 ka bhi abhi pata nahi. Intezaar me (baad wala upar): 1, 2.
>
> **index 2:** 2 aaya. Upar wala 1 isse chhota: 1 ka jawab 2 mil gaya. Uske neeche index 0 wala 2 baitha hai: naya 2 uske liye bada hai?
>
> **index 3:** 4 aaya. Intezaar walon me kaun-kaun 4 se chhote, aur kis kram me unka jawab mila? Unka jawab `ans` ke kis index me likhoge?
>
> **Dekha?** Har index pe ek hi sawaal: intezaar walon me UPAR se kaun-kaun naye number se chhota hai. Jo sabse baad me aaya, wahi sabse pehle dekha: ye kaunsa DS?
> Us DS me number rakhoge ya kuch aur, taaki `ans` ke sahi index me likh sako (`[1, 1]` socho)?
> Index 0 pe intezaar me koi nahi tha: upar dekhne se pehle kya jaanchoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `nums[st.top()] <= nums[i]` · seedha `st.top()` (khaali pe crash) · pop ke baad `st.top()` padha · loop `n-1` se `0` (PREV ban jaata) · `push(i)` while se pehle
>
> </details>

**CODE**
```cpp
vector<int> nextGreater(vector<int> &nums) {
    vector<int> ans(nums.size(), -1);       // -1 init: right bada na mile wo -1 hi rahe
    stack<int> st;                          // ★ INDEX rakho: ans[topp] me likhne ko position chahiye
    for (int i = 0; i < nums.size(); i++) { // left->right: right wala bada aage aayega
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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT GREATER ka bhai.
- Next greater me pop karte waqt ans me bade wale ki VALUE likhi thi. Yahan sawaal kya maangta hai, aur wo nikaalne ke liye haath me kya hona chahiye?
- copy pe [73,74,75] chala: 74 aaya to 73 ka jawab kya likhoge, aur wo ginti kis se banayi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana (har number = us din ka taapmaan):
>
> ```
> index:  0   1   2   3
> temps: 71  69  69  72
> ```
>
> **Sawaal:** har din se aage chal, pehla din dhoondh jo aaj se GARAM ho (zyada taapmaan, barabar nahi). Jawab = kitne din baad aaya. Kabhi na aaye to 0.
> Jawab `[3, 2, 1, 0]` hona chahiye: din 0 (71) ko garam din 3 (72) pe mila = 3 din baad, din 1 ko 2 din baad, din 2 ko 1 din baad, din 3 ko kabhi nahi.
>
> **Chal, saath chalte hain.** Har din pe dekh: kiska garam din aaya, aur kaun abhi bhi intezaar me hai.
>
> **index 0:** 71. Aage abhi kuch dekha nahi. Intezaar me: din 0.
>
> **index 1:** 69, thanda. Din 0 ka garam din nahi aaya. Intezaar me (baad wala upar): din 1, din 0.
>
> **index 2:** 69 phir. Din 1 ka bhi 69 tha: kya ye uske liye GARAM din hai?
>
> **index 3:** 72 aaya. Intezaar walon me kaun-kaun isse thande, kis kram me? Din 0 ke khaane me 72 likhoge? Sawaal garmi maangta ya kitne din? Wo ginti kin do cheezon se banegi?
>
> **Dekha?** Upar NEXT GREATER wala hi sawaal: intezaar walon me UPAR se kaun-kaun aaj se thanda hai.
> Intezaar me din ka taapmaan rakhoge ya kuch aur, ki "kitne din baad" nikal sake?
> Din 3 ko kabhi garam din nahi mila: uske khaane me kya bachna chahiye, `ans` shuru me kis se bharoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `ans(n, -1)` · `temps[st.top()] <= temps[i]` (barabar garam nahi)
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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT GREATER ka bhai.
- Next greater me loop ek baar chala aur aakhri wale ka jawab -1 reh gaya. Yahan aakhri ke baad phir pehla aata hai: uska jawab kab milega?
- copy pe [1,2,1] chala: ek chakkar ke baad dabbe me kaun bacha? aage chalate raho to index kaise likhoge ki array ke bahar na jaaye?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, GOL (aakhri ke baad phir index 0 aata hai):
>
> ```
> index:  0  1  2
> nums :  3  1  2
> ```
>
> **Sawaal:** har number ka agla BADA number, par array gol hai: aakhri tak na mile to shuru se ghoom ke dekh. Kahin na mile to -1.
> Jawab `[-1, 2, 3]` hona chahiye: 3 se bada koi nahi, 1 ko 2 mila, aur 2 ko ghoom ke index 0 ka 3 mila.
>
> **Chal, saath chalte hain.** Upar NEXT GREATER jaisa: har index pe dekh kiska jawab mila, kaun intezaar me hai.
>
> **index 0:** 3. Intezaar me: 3.
>
> **index 1:** 1, bada nahi. Intezaar me (upar se): 1, 3.
>
> **index 2:** 2 aaya. 1 ka jawab 2 mil gaya. Intezaar me (upar se): 2, 3.
>
> **Loop khatam.** Par 2 ka jawab 3 hai, jo ghoom ke index 0 pe baitha. Wo dekhne ke liye loop aage chalaya: agla i = 3, ye array ka kaunsa index hai? Ab 2 ka jawab mila?
>
> **Dekha?** Ek chakkar me aakhri walon ka jawab reh jaata, shuru wale unhe dikhe hi nahi. Loop kab tak chalaoge?
> i = 3, 4, 5 pe array ka asli index kaise nikaaloge? Intezaar me i daaloge ya asli index?
> `ans` kitne khaane ka banega, aur jawab kiske khaane me likhoge, aaj wale (i) ke ya jo intezaar se nikla uske?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `st.push(i)` (i >= n pe bahar) · `ans` size `2n` · `ans[i] = ...` (jawab top ka) · loop `n` tak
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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT GREATER ka bhai.
- Next greater me curr BADA aaya tab top ka jawab mila tha. Yahan chhota dhoondh rahe: top ka jawab kab milega?
- copy pe [4,5,2] chala: 2 aaya to dabbe se kaun-kaun nikle, kis kram me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2
> nums :  4  4  2
> ```
>
> **Sawaal:** har number ke RIGHT me jo pehla number usse CHHOTA ho (barabar nahi), wahi jawab. Na mile to -1.
> Jawab `[2, 2, -1]` hona chahiye: dono 4 ko 2 mila, 2 ke right kuch nahi.
>
> **Chal, saath chalte hain.** Upar NEXT GREATER jaisa: har index pe dekh kiska jawab mila, kaun intezaar me hai.
>
> **index 0:** 4. Intezaar me: 4.
>
> **index 1:** 4 phir. Index 0 ka 4 bhi 4: kya ye uske liye CHHOTA hai? Intezaar me (upar se): 4 (index 1), 4 (index 0).
>
> **index 2:** 2 aaya. Intezaar walon me kaun-kaun isse bade, kis kram me unka jawab mila?
>
> **Dekha?** Upar NEXT GREATER wala hi sawaal, bas ab ulta: intezaar walon me UPAR se kaun-kaun naye number se BADA hai.
> Barabar (index 1 pe 4 aur 4) pe intezaar se nikaloge?
> Loop kis taraf chalaoge ki jawab RIGHT wala mile?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `nums[st.top()] >= nums[i]` · loop `n-1` se `0` (PREV smaller ban jaata)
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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT SMALLER ka bhai.
- Next smaller me jawab right baitha tha. Yahan left: shart wahi rakhi to kya badalna padega?
- copy pe [4,5,2] pe dono disha se chala ke dekh: 5 ka left wala chhota 4 kis disha me mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2
> nums :  3  1  2
> ```
>
> **Sawaal:** har number ke LEFT (peeche) me jo pehla number usse CHHOTA ho, wahi jawab. Na mile to -1.
> Jawab `[-1, -1, 1]` hona chahiye: 3 ke left kuch nahi, 1 ke left 3 bada, 2 ke left pehla chhota 1.
>
> **Chal, saath chalte hain.** Upar NEXT SMALLER wala hi dhaancha (shart bhi wahi), pehle seedha index 0 se chala ke dekh.
>
> **index 0:** 3. Intezaar me: 3.
>
> **index 1:** 1 aaya, 3 se chhota. Dhaancha bolta: 3 ka jawab 1. Par 1 to 3 ke RIGHT me baitha hai, left me nahi. Sahi jawab -1.
>
> **index 2:** 2 aaya. 1 isse chhota nahi, 2 intezaar me. Loop khatam: 2 ka jawab -1 reh gaya, jabki left me 1 baitha hai. Gadbad kahan hai?
>
> **Dekha?** Dhaancha aur shart wahi. Bas jawab dene wala naya number hamesha jawab wali taraf (LEFT) se aana chahiye.
> To loop kis taraf chalaoge? Us taraf se dobara chala, `[-1, -1, 1]` aaya?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> loop `0` se `n-1` (NEXT ban jaata)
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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT SMALLER / PREVIOUS SMALLER ka bhai.
- Upar har sawaal me ek hi cheez badli thi (shart ya disha). Yahan do function: har ek me kaunsi disha aur kaunsi shart?
- copy pe [4,5,2] pe prevGreater chala: 2 ka jawab 5 hai, to 5 dabbe me 2 se pehle aana chahiye ya baad me? loop kis taraf se?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana (do kaam: nextSmaller aur prevGreater):
>
> ```
> index:  0  1  2
> nums :  1  3  2
> ```
>
> **Sawaal:** NEXT smaller = har number ke RIGHT pehla CHHOTA. PREV greater = har number ke LEFT pehla BADA. Barabar dono me nahi chalega. Na mile to -1.
> Jawab: nextSmaller `[-1, 2, -1]` (sirf 3 ko right me 2 mila), prevGreater `[-1, -1, 3]` (sirf 2 ko left me 3 mila).
>
> **Chal, saath chalte hain.** Pehle nextSmaller, upar wala dhaancha: kiska jawab mila, kaun intezaar me.
>
> **index 0:** 1. Intezaar me: 1.
>
> **index 1:** 3, 1 se chhota nahi. Intezaar me (upar se): 3, 1.
>
> **index 2:** 2 aaya. 3 se chhota: 3 ka jawab 2. 1 se chhota nahi, 1 baitha raha.
>
> **Ab prevGreater:** 2 ka jawab 3 hai, aur 3 baitha hai 2 ke LEFT me. Jawab dene wala (3) intezaar wale (2) ke BAAD aana chahiye: loop kis taraf? Aur naya number top se bada ho tab nikaaloge ya chhota?
>
> **Dekha?** Dono me ek hi dhaancha: jawab dene wala naya aata, intezaar wale upar se nikalte. Har function me sirf do cheez tay kar: disha aur shart.
> `[2, 2]` pe prevGreater: doosre 2 ka jawab pehla 2 hai? Barabar pe nikaaloge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> disha ulti (NEXT `n-1 -> 0` ya PREV `0 -> n-1`) · `<=` / `>=` (barabar na chhota na bada)
>
> </details>

<details><summary>SMALLER / GREATER ki SHART (dry run ke baad khol)</summary>

> [!IMPORTANT]
> SMALLER: naya `nums[i]` top se CHHOTA -> `nums[i] < nums[st.top()]`. GREATER: naya top se BADA -> `nums[i] > nums[st.top()]`. Pop karo, `ans[tp] = nums[i]`.

</details>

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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NEXT SMALLER + PREVIOUS SMALLER ka bhai.
- Upar har number ka agla / pichhla chhota nikaala tha. Ek bar ka rectangle left-right kahan tak phailta hai, aur wo jagah un dono se kaise judi?
- copy pe [2,1,5,6,2,3] me bar 5 (idx 2) pe khade ho: dono taraf kahan ruke? beech me kitne bar aaye, wo ginti kis se nikalegi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [2,4,2,1] pe har bar ko billboard ki oonchai maano. Bar 1 (oonchai 4) pe khade ho: left kahan tak phail sakte, right kahan tak? kahan ruke, kyun? har bar pe yahi kar. baar-baar kya dhoondh raha hai? use pehle se rakh lo to kis cheez me rakhoge?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (5-Dec grill): har bar ko billboard ki oonchai maano -> left-right tab tak phailo jab tak chhota bar na mile -> ye "kahan rukun" har bar pe baar-baar dhoondhna = PS / NS -> inhe store karo = stack.
>
> </details>
>
> **Arpan bhai, copy nikaal.** Ye bars bana (har number = bar ki oonchai, har bar 1 chauda):
>
> ```
> index :  0  1  2  3  4  5
> height:  4  2  0  3  2  5
>
> 5 |                 #
> 4 |  #              #
> 3 |  #        #     #
> 2 |  #  #     #  #  #
> 1 |  #  #     #  #  #
>   +-------------------
>      0  1  2  3  4  5
> ```
>
> **Sawaal:** lagaatar bars ke upar ek rectangle bana. Uski oonchai = un bars me sabse CHHOTA bar (usse upar gaya to hawa me). Area = oonchai x kitne bar. Sabse bada area chahiye.
> Jawab 6 hona chahiye: index 3 se 5 (3, 2, 5), oonchai 2 x 3 bar = 6.
>
> **Chal, saath chalte hain.** Har bar pe khada ho, uski oonchai ka rectangle dono taraf kahan tak phailta hai, dekh.
>
> **index 0 (4):** left me kuch nahi. Right me index 1 (2) chhota, wahan ruk gaye. Sirf index 0: 4 x 1 = 4.
>
> **index 1 (2):** left me index 0 (4) ooncha, phail gaye, aage array khatam. Right me index 2 (0) chhota, ruk. Index 0-1: 2 x 2 = 4.
>
> **index 4 (2):** left me index 3 (3) ooncha, phail; index 2 (0) chhota, ruk. Right me index 5 (5) ooncha, phail, aage array khatam. Index 3-5: 2 x 3 = 6.
> Left ka rukne wala index 2 hai. Right me koi chhota mila hi nahi: right ki deewar ko kaunsa index doge? Dono rukne wale index se chaudai 3 kaise banegi, rukne wale bar khud rectangle me aate hain?
>
> **Dekha?** Har bar pe do hi sawaal: left me pehla CHHOTA kahan, right me pehla CHHOTA kahan. Ye upar kis sawaal me nikaala tha?
> Wahan jawab me oonchai likhi thi. Yahan chaudai ginni hai: jawab me kya likhoge?
> `[3, 3, 3, 3]` pe barabar wala bar rokta hai ya phailne deta?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> stack me VALUE store · nS ka default `-1` · `heights[st.top()] >= heights[i]` (`[3,3,3,3]` pe 3) · width `ns - ps - 1 - 1` · PS ka loop `0 -> n-1` · shart ulti `heights[i] > heights[top]` (next GREATER ban gaya) · "2 ka jawab abhi kahan se laaun, stack to khaali hai?" (default pehle se bhara) · "pop karke bharo" aur "pehle bekaar nikaalo, phir top hi jawab" dono tareeke mila diye
>
> </details>

<details><summary>width = NS-PS-1 KYUN (dry run ke baad khol)</summary>

> [!IMPORTANT]
> width = NS-PS-1 KYUN: stopper khud andar NAHI -> bars PS+1 se NS-1 tak -> idx 2 (5): PS = 1, NS = 4 -> bars 2 se 3 tak
> count = (NS-1)-(PS+1)+1 = NS-PS-1 -> (4-1)-(1+1)+1 = 4-1-1 = 2

</details>

<details><summary>nS default n kyun (misaal [2,4]) (dry run ke baad khol)</summary>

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

</details>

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
    unchai 5 wala bar (idx 2): PS = idx 1, NS = idx 4 -> beech me idx 2, 3 -> width 2 -> 5 x 2 = 10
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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar HISTOGRAM ka bhai.
- Histogram me ek line ke khambe diye the. Yahan 2D grid hai: har row tak aate-aate har column me khamba kitna ooncha bana?
- copy pe [[1,0],[1,1]] chala: row 1 tak khambe kya bane? beech me 0 aa jaaye to us column ke khambe ka kya hoga?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye matrix bana (4 row, 5 column):
>
> ```
>        c0 c1 c2 c3 c4
>  r0  [ 1  0  1  0  0 ]
>  r1  [ 1  0  1  1  1 ]
>  r2  [ 1  1  1  1  1 ]
>  r3  [ 1  0  0  1  0 ]
> ```
>
> **Sawaal:** sirf 1 se bhara SEEDHA dabba (rectangle) dhoondh, sabse bada area. Jude hue 1 ka tedha tukda nahi chalega, chaaron kone wala dabba.
> Jawab 6 hona chahiye: r1 aur r2 me c2, c3, c4 = 2 row x 3 column.
>
> **Chal, saath chalte hain.** Har row ko zameen maan, aur har column me us row tak lagaatar 1 gin: wo us column ka khamba.
>
> **r0 tak:** khambe `[1, 0, 1, 0, 0]`. Sabse bada rectangle 1.
>
> **r1 tak:** khambe `[2, 0, 2, 1, 1]`. Sabse bada 3 (c2 se c4, oonchai 1).
>
> **r2 tak:** khambe kya bane? Un khambon pe sabse bada rectangle kitna?
>
> **r3:** c2 me 0 aaya. c2 ka khamba r2 tak 3 tha: ab kitna? Waisa hi chhod diya to `[[1], [0], [1]]` jaisa matrix aakhri row pe kitna area batata?
>
> **Dekha?** Har row pe ek hi sawaal: in khambon pe sabse bada rectangle. Ye upar kaunsa sawaal tha?
> Use kab bulaoge, har column ke baad ya poori row ke baad? Khambe kitne, row jitne ya column jitne?
> LeetCode pe matrix me `'1'` (char) hota hai: `== 1` se milaya to khamba kabhi badhega?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> grid + 1 / 0 dekh ke DFS (rectangle nahi, jude 1) · LeetCode pe `int` matrix aur `== 1` (wahan `'1'`) · 0 aane pe `heights[j]` reset nahi · `largestRectangleArea` j-loop ke andar · `heights(row, 0)`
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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar DAILY TEMPERATURES ka bhai.
- Daily temperatures me poora array haath me tha aur AAGE ke din gine. Yahan din ek-ek karke aate hain: kis taraf ke din gin rahe ho?
- copy pe next: 5, 5, 6 chala: 6 aaya to peeche ke dono 5 kahan se ginoge, wo abhi tak kahin bache hain?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana (har number = us din ka daam, ek-ek din aata hai):
>
> ```
> index:  0   1   2   3   4
> daam : 80  60  70  60  75
> ```
>
> **Sawaal:** har din ke liye, aaj se peeche ki taraf gin: lagaatar kitne din (aaj ko milake) daam aaj se kam ya barabar tha. Yahi ginti = **SPAN**.
> Jawab `[1, 1, 2, 1, 4]` hona chahiye: jaise 75 wale din peeche 60, 70, 60 teeno chhote, phir 80 bada = 4 din (75 ko milake).
>
> **Chal, saath chalte hain.** Har din pe peeche dekh, aur peeche ke din kahin rakhta ja.
>
> **index 0:** 80. Peeche kuch nahi, span 1. Rakhe hue: 80.
>
> **index 1:** 60. Peeche 80 bada, span 1. Rakhe hue (upar se): 60, 80.
>
> **index 2:** 70. Peeche 60 chhota, phir 80 bada: span 2. 60 ab rakhe hue se nikal gaya. Rakhe hue (upar se): 70, 80.
>
> **index 3:** 60. Peeche 70 bada, span 1. Rakhe hue (upar se): 60, 70, 80.
>
> **index 4:** 75. Upar se 60 chhota, 70 chhota, 80 bada. Rakhe hue me sirf ye do nikle, har nikle pe +1 kiya to span 3 aata. Par sahi 4 hai: pehla 60 (index 1) kahan gaya, uski ginti kaise jodoge?
>
> **Dekha?** Har din pe ek hi sawaal: peeche lagaatar kitne din aaj se kam ya barabar. Jo nikal gaye, unki ginti kahin bachi rehni chahiye.
> Rakhe hue me daam ke saath aur kya rakhoge?
> `[80, 80]` pe doosre 80 ka span kitna? Barabar wala din span me aata hai?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `st.top().first < price` · `span = 0` (aaj ka din bhi gina) · pop pe `span += st.top().second` bhool gaya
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
            span += st.top().second;        // ★ pop wale ka span JODO: wo apne peeche ke din nigal chuka
            st.pop();
        }
        st.push({price, span});             // poora span saath push: aage bada din ise nigle to sab jude
        return span;
    }
};
// 75 aaya, top pe ...60,70,60: 60 -> span 2 · 70 -> span 4 · 80 > 75 ruko -> push {75,4}
```

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: MONOTONIC STACK  ────────────</b></p>

<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi, har ek ki apni alag trick) ──



████████████████████████████████

### ▸ VALID PARENTHESES (LC-20)

**SAWAAL** Ek string me sirf ( ) [ ] { } hain. true lautao agar har khulne wala bracket sahi type ke bracket se aur sahi kram me band hota hai, warna false.

- **e.g.** `"{[]}" -> true · "([)]" -> false`
- **kyun:** "([)]" me ( khula, [ khula, par ) aaya jabki sabse upar [ khula hai -> match nahi
- **aur e.g.** `"()[]{}" -> true` · `"(]" -> false`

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
> **Arpan bhai, copy nikaal.** Ye string likh:
>
> ```
> index:  0  1  2  3
> s    :  (  [  )  ]
> ```
>
> **Sawaal:** har khulne wala bracket apne hi TYPE ke band wale se band ho, aur KRAM se: jo sabse baad me khula, wo sabse pehle band. Sab theek -> true, warna false.
> Jawab false hona chahiye (`"{[]}"` pe true).
>
> **Chal, saath chalte hain.** Har bracket pe dekh: khula ya band, aur band wala kis se jodi banata hai.
>
> **index 0:** ( khula. Khule (baad wala upar): (.
>
> **index 1:** [ khula. Khule (upar se): [, (.
>
> **index 2:** ) band wala aaya. Sabse baad me khula kaun tha? Uski jodi ) se banti hai?
>
> **Dekha?** Har band wale pe ek hi sawaal: sabse BAAD me khula kaun. Jo baad me aaya wo pehle nikle: ye kaunsa DS?
> `")"` pe pehla hi band wala aaya, kuch khula hi nahi: upar dekhne se pehle kya jaanchoge?
> `"("` pe loop khatam, koi galat jodi nahi mili: seedha true lautaoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> closing pe seedha `st.top()` (khaali pe crash) · end me `return true` (`"("` pe galat)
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
> **Arpan bhai, copy nikaal.** Ye string likh:
>
> ```
> index:  0  1  2  3  4  5
> s    :  (  )  )  )  (  (
> ```
>
> **Sawaal:** kam se kam kitne bracket JODNE padenge taaki har ( ki apni ) ho, aur har ) ka apna pehle wala (.
> Jawab 4 hona chahiye: index 2, 3 ke ) ke liye do (, aur index 4, 5 ke ( ke liye do ).
>
> **Chal, saath chalte hain.** Har bracket pe dekh: kaun intezaar me hai, kiski jodi bani.
>
> **index 0:** ( khula, iski ) aage aani chahiye. Intezaar me: 1 khula.
>
> **index 1:** ) aaya, khule ( se jodi bani. Intezaar me: 0.
>
> **index 2:** ) aaya, par koi ( intezaar me nahi. Ye ) kis se jodi banayega? Ise kahin ginna padega ya nahi?
>
> **index 4, 5:** do ( khule, string khatam. Inki ) kabhi nahi aayi.
>
> **Dekha?** Do tarah ke akele bache: ) jiska ( pehle tha hi nahi, aur ( jiska ) aaya hi nahi.
> Sirf ek type ka bracket hai: poora DS chahiye ya ginti se kaam chalega? Jawab inme se ek se banega ya dono se?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `)` pe hamesha `close_needed--` (minus me gaya) · answer akela ek counter (dono taraf bache)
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



████████████████████████████████

### ▸ MIN STACK (LC-155)

**SAWAAL** Ek stack banao jisme push(val), pop(), top() aur getMin() chaaron O(1) me chalein. getMin() stack me abhi ka sabse chhota number deta hai.

- **e.g.** `push(-2) push(0) push(-3) getMin() -> -3 · pop() · top() -> 0 · getMin() -> -2`
- **kyun:** -3 pop hone ke baad stack me [-2,0] bacha -> upar 0, sabse chhota -2
- **aur e.g.** `push(2) push(0) push(3) push(0) getMin() -> 0 · pop() getMin() -> 0 · pop() pop() getMin() -> 2`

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
> **Arpan bhai, copy nikaal.** Ye kaam ek-ek karke chala: `push(2)  push(0)  push(3)  push(0)  getMin()  pop()  getMin()  pop()  pop()  getMin()`
>
> **Sawaal:** ek stack jisme push, pop, top ke saath getMin() bhi ho: stack me ABHI jo pade hain unme sabse chhota. Aur getMin poora stack dekh ke nahi, turant (O(1)), neeche jhaankna mana.
> Jawab: teeno getMin -> `0, 0, 2`.
>
> **Chal, saath chalte hain.** Har kaam pe stack aur abhi ka min dekh.
>
> **push(2), push(0), push(3), push(0):** stack (upar se) 0, 3, 0, 2. Min 0.
>
> **getMin():** 0.
>
> **pop():** upar ka 0 gaya. Neeche ek aur 0 hai, getMin() phir 0.
>
> **pop(), pop():** 3 aur 0 gaye. Stack me sirf 2. getMin() 2 hona chahiye. Ek akela `mn` variable rakha tha to usme abhi bhi 0 pada hai. 2 wapas kahan se aayega, neeche jhaanke bina?
>
> **Dekha?** Har pop ke baad ek hi sawaal: ab jo bache unme sabse chhota kaun.
> Har dabbe me number ke saath aur kya rakh doge ki ye turant mil jaaye?
> Pehla push(2) pe stack khaali tha: upar wale se milaane gaya to kya milega?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `push` me seedha `min(st.top().second, val)` (khaali pe top nahi) · ek single `min` variable (pop pe purana min wapas nahi)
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
> **Arpan bhai, copy nikaal.** Ye kaam ek-ek karke chala: `push(5)  push(6)  push(7)  pop()  push(8)  pop()  peek()  empty()`
>
> **Sawaal:** queue = line jaisa, jo PEHLE aaya wo pehle nikle. Par haath me sirf stack hai, jo ulta karta (baad wala pehle).
> Jawab: `pop() -> 5`, `pop() -> 6`, `peek() -> 7`, `empty() -> false`.
>
> **Chal, saath chalte hain.** Do stack: input (push yahan) aur output (pop / peek yahan se).
>
> **push(5), push(6), push(7):** input (upar se) 7, 6, 5. Output khaali.
>
> **pop():** queue 5 maangti, par 5 input me sabse neeche. Input ko poora palat ke output me daala: output (upar se) 5, 6, 7. 5 nikla. Output: 6, 7.
>
> **push(8):** input: 8.
>
> **pop():** output me 6, 7 pade hain, input me 8. Abhi 8 bhi palat deta to output ke upar kaun aata? Queue me agla kaun hona chahiye?
>
> **Dekha?** Har pop / peek pe ek hi sawaal: queue me sabse pehle aaya kaun, aur wo output ke upar hai ya nahi. To palatna kab?
> pop() me upar wala pehle bachaoge ya pehle nikaaloge, kya lautega?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `output` me kuch bacha ho tab bhi `input` palta · `pop` me pehle `output.pop()`, phir top (agla lautaya)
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
> **Arpan bhai, copy nikaal.** Ye tokens likh:
>
> ```
> index :  0    1     2    3    4
> tokens: "4"  "13"  "5"  "/"  "+"
> ```
>
> **Sawaal:** yahan operator apne dono number ke BAAD aata hai. Operator aaya -> theek pehle wale do number pe laga, jawab un dono ki jagah baith jaata. Aakhir me ek number bachega, wahi jawab.
> Jawab 6 hona chahiye: 13 / 5 = 2, phir 4 + 2 = 6.
>
> **MATHS (pattern nahi, pehle se pata):** C++ me int `/` zero ki taraf kaatta hai.
> 13 / 5 = 2 · -7 / 2 = -3 (-4 nahi).
>
> **Chal, saath chalte hain.** Har token pe dekh: number hai ya operator.
>
> **index 0, 1, 2:** teeno number, rakhte gaye. Rakhe hue (baad wala upar): 5, 13, 4.
>
> **index 3:** "/" aaya. Theek pehle wale do number: upar se pehle 5 nikla, phir 13. Hisaab 13 / 5 hai ya 5 / 13? Pehle nikla wala operator ke left baithta ya right?
>
> **index 4:** "+" aaya. Ab upar kaun do number? Jawab kitna?
>
> **Dekha?** Har operator pe ek hi sawaal: sabse BAAD me aaye do number kaun. Jo baad me rakha wo pehle nikle: ye kaunsa DS?
> Hisaab ka jawab wapas kahan baithega? Loop khatam pe kya bacha?
>
> **Ab code likh, neeche wale code se mila.**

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
> **Arpan bhai, copy nikaal.** Ye sadak bana, manzil (target) = 12:
>
> ```
> sadak:  0 ---- 3 ---- 5 -------- 8 ---- 10 ---- 12 (manzil)
> speed:  1      3      1          4      2
> ```
>
> (position = [10, 8, 0, 5, 3], speed = [2, 4, 1, 1, 3])
>
> **Sawaal:** ek hi lane, overtake mana. Peeche wali tez gaadi aage wali ko pakad le to uske peeche usi ki speed se chalti: dono milke ek **FLEET**. Manzil pe kitne fleet pahunchenge?
> Jawab 3 hona chahiye: {10, 8} saath, {5, 3} saath (3 wali 5 wali ko raste me pakad leti), {0} akeli.
>
> **MATHS (pattern nahi, pehle se pata):** waqt = doori / speed, double me.
> target 10, gaadi 7 pe, speed 2 -> (10 - 7) / 2 = 1.5 ghante (int me 1 ban jaata).
>
> **Chal, saath chalte hain.** Diye kram me har gaadi ka akele manzil tak waqt nikaal, aur dekh kaun kise pakadti.
>
> **gaadi (10, 2):** 1 ghanta.
>
> **gaadi (8, 4):** 1 ghanta. Aage wali bhi 1 ghante me: manzil pe saath pahunchi, ek fleet.
>
> **gaadi (0, 1):** 12 ghante.
>
> **gaadi (5, 1):** 7 ghante. Ye kya 0 wali ke peeche hai? Kis kram me gaadiyan dekhoge ki "theek aage wali" hamesha pichhli dekhi hui ho?
>
> **Dekha?** Har gaadi pe ek hi sawaal: aage wale fleet ko pakad leti (waqt kam ya barabar) ya nahi (naya fleet).
> Har fleet ka waqt kahan rakhoge, aur kis type me? target 10, position `[8, 7]`, speed `[2, 2]` pe waqt 1 aur 1.5: int me rakha to kitne fleet aate, sahi kitne?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `stack<int>` (1.5 kat ke 1)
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

**Milte-julte (mann ho to):** LC-1776 Car Fleet II
