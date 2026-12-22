## PATTERN 16 — BACKTRACKING (choose / explore / un-choose)

> [!CAUTION]
> ## Arpan bhai, backtracking = PED.
>
> Yaad rakhni ek hi chaal: **CHOOSE -> EXPLORE -> UN-CHOOSE.** Copy pe ped bana, ek had tak; jahan samajh aaye wahin ruk, aur neeche mat jaa.
>
> **Yaad hai?** 30-Nov tune subsets ka trace khud chalaya: 2 nikla to us call ka i wapas 1, phir i++ -> [1,3]. Aur bola "aaj samjha recursion me log tree kyun bolte".

**Is file ke upar:** KAB · TEMPLATE + 2 roop · for-loop me "chhodo" kahan gaya

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** "SAARE" subsets / permutations / combinations · "har combination try karo" · grid me word dhoondho · N-queens

<br>

---

<br>

> [!IMPORTANT]
> **BROAD IDEA:** saari possibilities explore -> solution EK-EK step build;
> galat lage -> PEECHE aao (backtrack) -> agla raasta.
>
> **MAZE:** raasta pakdo -> dead-end -> WAPAS last-junction -> doosra try. har element pe CHOICE(s).
>
> **DECISION TREE:** har node = choice-point; har leaf tak ka raasta = ek possible answer.
>
> **TEMPLATE (3 step):** CHOOSE (path me daalo) -> EXPLORE (aage recurse)
> -> UN-CHOOSE (pop / undo -> agli choice).
>
> **2 FORMS = SAME cheez, alag likhawat (dono me core: CHOOSE -> EXPLORE -> UN-CHOOSE):**
> ```
>    A) INCLUDE / EXCLUDE : 2 call (liya / nahi liya), record BASE (index == n) pe
>    B) FOR-LOOP (start)  : loop se har element pe branch, record HAR node pe, alag base nahi
>                           (index == n -> loop chalta hi nahi -> khud ruk jaata)
> ```

<br>

---

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **B) FOR-LOOP (start):** loop se har element pe branch, $\color{orange}{\textbf{record HAR node pe, alag base nahi}}$ (index == n -> loop chalta hi nahi -> khud ruk jaata).
>
> **Aasaan shabdon me:** `index == n` hua to `i < n` jhootha, loop chalta hi nahi, call apne aap ruk jaati. (Tera nikala, 13-Dec.) Redo me base case likhne baitha to yahin wapas aa.

<br>

---

<br>

> [!NOTE]
> **FOR-LOOP me "CHHODO" kahan gaya? (Arpan, 13-Dec)** "for loop bhi to lo / chhodo hi hai. i aage badhega to pichhla apne aap skip ho jaata, alag se likhna nahi padta."
> ```
>   [1, 2, 3], start = 0:
>     i = 0  ->  1 liya                       temp: [1]  ... andar jaake aage
>     i = 1  ->  seedha 2 liya                1 apne aap CHHOOT gaya   temp: [2]
>     i = 2  ->  seedha 3 liya                1 aur 2 dono chhoot gaye  temp: [3]
>     kuch nahi liya (call ki shuru me hi)    sab chhode = []
>   agla i lena hi "chhodo" hai.
> ```
> Dhyaan: PERMUTATIONS me loop har baar 0 se + `used[]` (ye "aage badho, pichhla chhodo" nahi lagta). COMBINATION SUM me recurse `i` (wahi dobara le sakte), baaki me `i + 1`.

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **`i = index` YA `i = 0`? AUR AGLI CALL ME `i + 1`, `i` YA `index + 1`? (22-Dec, motu bhai: "letter combination ke example se dimaag me baith gaya")**
>
> **Sawaal 1: loop kahan se shuru?** Poochho: KRAM (order) matter karta hai?
> ```
> kram matter NAHI  ->  i = index se      [1,2] aur [2,1] ek hi cheez
>                       Subsets, Combinations, Comb Sum II, Subsets II, Palindrome Partitioning
>                       (peeche mud ke dekhna mana, warna [2,1] bhi ban jaata)
>
> kram MATTER karta ->  i = 0 se + used[]   [1,2] aur [2,1] alag
>                       Permutations (har jagah koi bhi aa sakta, jo le chuke wo used)
> ```
>
> **Sawaal 2: agli call me kya bhejna?** Poochho: jo abhi uthaya, use DOBARA le sakta hoon?
>
> | Loop kahan se | Dobara le sakte? | Agli call | Kis sawaal me |
> |---|---|---|---|
> | `i = index` | **NAHI** | **`solve(i + 1)`** uthaye hue ke aage se | Subsets, Combinations, Subsets II, Comb Sum II, Palindrome Partitioning |
> | `i = index` | **HAAN** | **`solve(i)`** wahin khade raho | Combination Sum I (2 + 2 + 3) |
> | `i = 0` | loop digit ke AKSHAR pe hai | **`solve(index + 1)`** agla DIGIT | Letter Combinations ("23": `i` = a b c, `index` = kaunsa digit) |
> | `i = 0` | `used[]` rokta hai | index hota hi nahi | Permutations |
>
> **`solve(index)` for loop me KABHI NAHI.** `index` apni jagah se hilta hi nahi, sirf `i` aage badhta.
> ```
> [2, 3], target 7, index = 0
> loop ne 3 uthaya  ->  i = 1, index ab bhi 0
> solve(i)      = solve(1)   3 se aage chalo                 [2,2,3]
> solve(index)  = solve(0)   wapas 2 pe laut gaye            [2,2,3] [2,3,2] [3,2,2]   dohrav
> ```
>
> Ek line: **kram matter -> loop `0` se, nahi to `index` se. Dobara le sakte -> `i`, nahi to `i + 1`. Loop kisi aur cheez pe -> `index + 1`.**



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: SUBSETS  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 7 sawaal EK HI PARIVAAR ke: Subsets (LC-78) -> Combinations (LC-77) -> Combination Sum (LC-39) -> Combination Sum II (LC-40) -> Subsets II (LC-90) -> Permutations (LC-46) -> Palindrome Partitioning (LC-131).**
>
> Dhaancha = Subsets (tera hi code):
> ```
> ans.push_back(temp);                               <- (A) kab record karna
> for (int i = index; i < nums.size(); i++) {        <- (B) loop kahan se
>     temp.push_back(nums[i]);                       (CHOOSE)
>     solve(nums, ans, i + 1, temp);                 <- (C) neeche kya bhejna
>     temp.pop_back();                               (UN-CHOOSE)
> }
> pehli call:  solve(nums, ans, 0, temp);
> ```
> Tera nikala: for-loop me index bahar jaane ki fikr nahi, `i < n` har baar khud check karta, alag base case nahi.
>
> **Copy pe likh (Subsets, LC-78):** `[1, 2, 3]` ka ped.
>
> - Har node pe temp me kya hai?
> - [1, 3] kab bana?
>
> <details><summary>Atak gaya? Khol</summary>
>
> [1, 3] aise bana:
>
> ```
> temp = [1]           1 wali call, uska loop i = 1 pe (number 2)
>   2 daala            temp = [1, 2]
>     3 daala          temp = [1, 2, 3]
>     3 nikla          temp = [1, 2]
>   2 nikla            temp = [1]        wapas 1 wali call me, i abhi bhi 1
>   i++                i = 2  (number 3)
>   3 daala            temp = [1, 3]     yahan bana
> ```
>
> 2 andar pada rehta to 3 daalne pe phir [1, 2, 3] hi banta.
>
> Poora ped, jis order me jawab bante hain:
>
> ```
> []
> [1]
> [1, 2]
> [1, 2, 3]
> [1, 3]
> [2]
> [2, 3]
> [3]
> ```
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Subsets, LC-78):** pehli line `ans.push_back(temp)` chhoot gayi thi.
>
> **Raasta:** `[1, 2, 3]`, temp me abhi sirf [1] hai.
>
> - [1] khud ek jawab hai, ya aage jaake banega?
> - To use kab likhoge?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Khud ek jawab hai.
> - Nayi call aate hi, loop se bhi pehle: `ans.push_back(temp)`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Subsets, LC-78 · Palindrome Partitioning, LC-131):** pop ke baad `i` ko PEECHE le jaana socha.
>
> **Raasta:** upar wale trace me "2 nikla" wali line pe ungli rakh.
>
> - Jis call ne 2 daala tha, uska `i` abhi kis index pe hai?
> - Ab `i++` hua. Kaunsa number aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `i` 1 pe hi khada mila. Har call ka apna `i` hota hai.
> - `i++` se i = 2, number 3.
> - `i` ko peeche le jaane ki koi line hai hi nahi.
>
> </details>
>
> Ab har sawaal me sirf (A) / (B) / (C) me kya badla:
> ```
> Combinations (LC-77)
>     (A)  if (temp.size() == k) {                   (sirf k size pe)
>              ans.push_back(temp);
>              return;
>          }
>     (B)  for (int i = index; i <= n; i++)          (1 se n tak)
>              temp.push_back(i);                    (nums nahi hai, number khud i)
>     pehli call:  solve(n, k, ans, 1, temp);        (1 se, 0 nahi)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Combinations, LC-77):** loop me `i < n`, aur pehli call 0 se.
>
> **Raasta:** n = 4, k = 2. Copy pe number likh: 1 2 3 4.
>
> - `i < n` likha to `i` kis number pe ruka? 4 kabhi aaya?
> - Pehli call 0 se ki to sabse pehla jawab kya bana?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 pe ruka. 4 wale saare jawab chhoot gaye. Isliye `i <= n`.
> - [0, 1] bana. 0 to number hai hi nahi. Isliye pehli call 1 se.
>
> </details>
>
> ```
> Combination Sum (LC-39)
>     (A)  if (target < 0)
>              return;
>          if (target == 0) {
>              ans.push_back(temp);
>              return;
>          }
>     (C)  solve2(candidates, target - candidates[i], ans, i, temp);     (i, i + 1 NAHI: dobara le sakte)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Combination Sum, LC-39):** agli call me `i + 1` bhej diya.
>
> **Raasta:** `[2, 3, 6, 7]`, target 7.
>
> ```
> 2 uthaya            i = 0
> agli call           i + 1 = 1 se
> ```
>
> - Us call ka loop kis number se shuru hua?
> - [2, 2, 3] ab ban sakta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 se shuru hua.
> - Nahi. Doosra 2 kabhi mila hi nahi, sirf [7] aaya.
> - 2 dobara le sakte ho, isliye agli call me `i` hi bhejo.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Combination Sum, LC-39):** canteen kahani pe Coin Change bola (25-Sep).
>
> **Raasta:** Output pe ungli rakho: `[[2,2,3],[7]]` likha hai ya ek number `2`?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - LIST likhi hai = backtracking (Combination Sum).
> - Ek NUMBER maanga hota ("kitne tareeke", "kam se kam kitne") = DP (Coin Change).
>
> </details>
>
> ```
> Combination Sum II (LC-40)                         <- Comb Sum hi, bas
>     sort(candidates)  main me, pehli call se pehle  (same number paas-paas aa jaayein)
>     (B)  if (i != index && candidates[i] == candidates[i - 1])
>              continue;
>     (C)  solve(candidates, target - candidates[i], ans, i + 1, temp);  (i + 1: ek baar hi)
>
>
> Subsets II (LC-90)                                 <- Subsets hi, bas
>     sort(nums)  main me, pehli call se pehle
>     (B)  if (i != index && nums[i] == nums[i - 1])
>              continue;
> ```
>
> <details><summary>Sort kyun? (Combination Sum II, LC-40 · Subsets II, LC-90) Khol</summary>
>
> - Sort se same number paas-paas aa jaate hain, tabhi `[i] == [i - 1]` unhe pakadta hai.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Subsets II, LC-90):** loop ke andar `temp.push_back(nums[index])` likha tha.
>
> **Raasta:** `[1, 2, 2]`, pehli call, index = 0. Loop ab i = 1 pe hai.
>
> - `nums[index]` kya hai?
> - `nums[i]` kya hai?
> - [2] kabhi banega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `nums[index]` = 1, har round me 1 hi.
> - `nums[i]` = 2.
> - `nums[index]` likha to [2] kabhi nahi banega. `index` khada rehta hai, `i` chalta hai, isliye `nums[i]`.
>
> </details>
>
> ```
> Permutations (LC-46)                               <- order maayne rakhta: [1,2] aur [2,1] alag
>     (A)  if (temp.size() == nums.size()) {
>              ans.push_back(temp);
>              return;
>          }
>     (B)  for (int i = 0; i < nums.size(); i++) {   (har baar 0 se)
>              if (used[i])
>                  continue;
>              temp.push_back(nums[i]);
>              used[i] = true;                       (le liya)
>              solve(nums, temp, used, ans);
>              temp.pop_back();
>              used[i] = false;                      (wapas chhoda)
>          }
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Permutations, LC-46):** wapas aate waqt sirf `temp.pop_back()` kiya, `used[i] = false` chhoot gaya.
>
> **Raasta:** `[1, 2, 3]`, sahi 6 jawab.
>
> ```
> [1, 2, 3] ban gaya
> 3 nikla              temp = [1, 2]
> 2 nikla              temp = [1]
> ```
>
> - 2 temp se nikal gaya. Par `used` me 2 ke neeche kya likha hai?
> - Ab [1, 3, 2] banega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `used` me 2 abhi bhi true hai, aur 3 bhi.
> - Nahi banega. Poore 6 me se sirf [1, 2, 3] aaya.
> - Lete waqt do cheez ki thi: temp me daala, `used` true kiya. Wapas bhi dono: `temp.pop_back();` aur `used[i] = false;`
>
> </details>
>
> ```
> Palindrome Partitioning (LC-131)                   <- nums[i] ki jagah TUKDA index se i tak
>     (A)  if (index >= s.size()) {                  (poori string kat gayi)
>              ans.push_back(curr);
>              return;
>          }
>     (B)  if (isPalindrome(s, index, i)) {
>              curr.push_back(s.substr(index, i - index + 1));     (doosra hissa LENGTH)
>              solve(s, i + 1, curr, ans);
>              curr.pop_back();
>          }
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Palindrome Partitioning, LC-131):** `s.substr(index, index - i + 1)` likha tha (12-Dec).
>
> **Raasta:** s = "aa", index = 0, i = 1.
>
> - Index 0 se 1 tak ungli rakh ke gin: tukde me kitne akshar?
> - Galat wala `index - i + 1` kitna aaya?
> - Sahi wala `i - index + 1` kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 akshar.
> - 0 - 1 + 1 = 0, yaani khaali string kat gayi.
> - `i - index + 1` = 1 - 0 + 1 = 2. `substr` ka doosra hissa LENGTH hota hai.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: s = "aab"</b> (index kahan khada, i kahan chala)</summary>
>
> ```
> KADAM 1    index 0, i bhi index se shuru
>            a   a   b
>            ^
>          index
>            i
>            length = i - index + 1 = 0 - 0 + 1 = 1   ->  "a"   palindrome
>            curr = [a]            ab solve(i + 1) = solve(1)
>
> KADAM 2    nayi call: index 1, i phir index se
>            a   a   b
>                ^
>              index
>                i
>            length = 1 - 1 + 1 = 1   ->  "a"   palindrome
>            curr = [a, a]         ab solve(2)
>
> KADAM 3    nayi call: index 2, i = 2
>            a   a   b
>                    ^
>                  index
>                    i
>            length = 2 - 2 + 1 = 1   ->  "b"   palindrome
>            curr = [a, a, b]      ab solve(3)
>
> KADAM 4    index 3 = size, string khatam
>            ans me gaya [a, a, b]         wapas
>
> KADAM 5    wapas solve(2) wali call me (kadam 3 wali)
>            yahan chhoda tha:   index = 2, i = 2
>            wapas aate hi       curr = [a, a, b]
>            pop_back()          curr = [a, a]       b nikla, isi call ne daala tha
>            i++                 i = 3, string khatam, loop khatam
>                                ab ye call bhi wapas
>
> KADAM 6    wapas solve(1) wali call me (kadam 2 wali)
>            yahan chhoda tha:   index = 1, i = 1
>            wapas aate hi       curr = [a, a]
>            pop_back()          curr = [a]          doosra a nikla, isi call ne daala tha
>                                                    bacha pehla a, wo solve(0) ka hai
>
>            pehle               ab i++
>            a   a   b           a   a   b
>                ^                   ^   ^
>                i                   |   i
>              index               index
>
>            index 1 pe hi KHADA, sirf i 1 se 2 pe gaya
>            length = 2 - 1 + 1 = 2   ->  "ab"   palindrome nahi, chhodo
>            i++                 i = 3, loop khatam, wapas
>
> KADAM 7    wapas solve(0) wali call me (kadam 1 wali)
>            yahan chhoda tha:   index = 0, i = 0
>            wapas aate hi       curr = [a]
>            pop_back()          curr = []           pehla a nikla, isi call ne daala tha
>
>            pehle               ab i++
>            a   a   b           a   a   b
>            ^                   ^   ^
>            i                   |   i
>          index               index
>
>            index 0 pe hi KHADA, sirf i 0 se 1 pe gaya
>            length = 1 - 0 + 1 = 2   ->  "aa"   palindrome
>            curr = [aa]           ab solve(2)
>
> KADAM 8    nayi call: index 2, i = 2
>            length = 2 - 2 + 1 = 1   ->  "b"   palindrome
>            curr = [aa, b]        solve(3)  ->  ans me gaya [aa, b]
>            b nikla, loop khatam, wapas
>
> KADAM 9    wapas solve(0) wali call me
>            yahan chhoda tha:   index = 0, i = 1
>            aa nikla            curr = []
>            i++                 i = 2, index 0 pe hi
>            length = 2 - 0 + 1 = 3   ->  "aab"   palindrome nahi
>            i++                 i = 3, loop khatam
>
> ans = [[a, a, b], [aa, b]]
> ```
>
> **Copy pe yahan ruka tha (22-Dec):** `i = 1, index = 1` pe curr me akela a kaise, do a hone chahiye?
>
> `i = 1, index = 1` DO BAAR aata hai:
>
> ```
> andar jaate waqt     curr.push_back("a")     curr = [a, a]
> wapas aate waqt      curr.pop_back()         curr = [a]
> ```
>
> - `solve(...)` ke theek baad wali line `pop_back()` hai, use mat bhool.
> - **Jis call ne daala, wahi nikaalti hai.**
> - Har call ka apna `index` aur apna `i`. Wapas aaye to dono wahin mile jahan chhode the.
> - Phir `index` khada rehta, sirf `i++`. Isliye length 1 se 2 hui.
>
> </details>

### ▸ SUBSETS (LC-78)

**SAWAAL**

Ek array diya hai (sab number alag).
Iske saare subsets (khaali bhi) lautao.
Order kuch bhi chalega.

**Example 1**
```
Input:  nums = [1,2]
Output: [[],[1],[2],[1,2]]
Kyun:   har number pe do raaste: lo ya chhodo.
        1 chhodo, 2 chhodo -> []      1 lo, 2 chhodo -> [1]
        1 chhodo, 2 lo     -> [2]     1 lo, 2 lo     -> [1,2]
        2 x 2 = 4 subset.
```

**Example 2**
```
Input:  nums = [0]
Output: [[],[0]]
Kyun:   ek hi number: chhodo -> [], lo -> [0]. 2 subset.
```

**Example 3**
```
Input:  nums = [1,2,3]
Output: [[],[1],[2],[3],[1,2],[1,3],[2,3],[1,2,3]]
Kyun:   3 number, har ek lo ya chhodo -> 2 x 2 x 2 = 8 subset.
        khaali 1, akele 3, do-do wale 3, teeno wala 1 = 8.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> nums :  1   2   3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 8 subset:  []  [1]  [2]  [3]  [1,2]  [1,3]  [2,3]  [1,2,3]
> ```
>
> **▸ CODE KI TARAH CHAL** (ped bana, har node pe record, ek hi kaagaz pe likhte-mitaate)
>
> ```
> [ ]                      record
>  └─ +1  [1]              record
>          └─ +2  [1,2]     record
>                  └─ +3  [1,2,3]   record
>                  ... ab [1,3] chahiye
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. [1,2,3] ke baad [1,3] tak kaise pahunche: kaagaz se kya mitaya, aur kab?
> 2. [2] ke neeche 1 dobara kyun nahi aaya? Har call ka loop kis index se shuru hua?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har call ki PEHLI line `ans.push_back(temp)`:** har node ek subset.
> - **`for (i = index ...)`:** push -> `solve(i + 1)` -> pop (wapas aake mitao, agle i ko wahi jagah mile).
> - **`temp` bahar banao, by-ref:** sab calls ka EK kaagaz.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `temp.pop_back()` EXCLUDE call ke baad / bhool gaya (exclude me chipka rehta) · `temp` helper ke andar banaya (har call naya kaagaz)
>
> `[1,2,3]` ka for-loop ped: "index bhi peeche ja rahi hai, 2 se 1?" Nahi: har call ka apna `i` hai. 3 nikla to us call ka `i` 2 hi raha, `i++` se loop khatam; phir 2 nikla, upar wali call ka `i` 1 tha, `i++` -> 2 -> 3 aaya = `[1,3]`.
>
> Jo line chhooti thi: har nayi call ki PEHLI line = `ans.push_back(temp)` (record). "Pop back isliye ki recursion ne jitna tha sab kar liya."
>
> </details>

**CODE**
```cpp
void solve(vector<int> &nums, vector<vector<int>> &ans, int index, vector<int> &temp) {
    ans.push_back(temp);                    // HAR node = ek subset (alag base-case NAHI)
    for (int i = index; i < nums.size(); i++) {   // index se: peeche wale dobara nahi
        temp.push_back(nums[i]);            // CHOOSE
        solve(nums, ans, i + 1, temp);      // EXPLORE: i+1 -> agla aage se
        temp.pop_back();                    // UN-CHOOSE agle i se pehle: wahi jagah agle element ko mile
    }
}

vector<vector<int>> subsets(vector<int> &nums) {
    vector<vector<int>> ans;
    vector<int> temp;  // ★ BAHAR banao, by-ref pass: helper me banate to har call naya
    solve(nums, ans, 0, temp);              //   (ek SHARED path pe push / pop -> tabhi backtrack chalta)
    return ans;                             // 2^n subsets
}
// tree [1,2,3]: har edge pe neeche jaate PUSH, wapas aate POP. undo na karo -> galat subset
// ([1,2,3] -> pop3 -> [1,2] -> pop2 -> [1] -> loop aage +3 -> [1,3]). right side patli: node sirf aage pe branch
```

<details><summary>PURANA TAREEKA: lo / chhodo (ab nahi chalate, sirf yaad ke liye) (khol)</summary>

```cpp
void solve(vector<int> &nums, vector<vector<int>> &ans, int index, vector<int> &temp) {
    if (index >= nums.size()) {             // har element pe faisla ho gaya -> ek poora subset
        ans.push_back(temp);
        return;
    }
    temp.push_back(nums[index]);            // INCLUDE: le liya
    solve(nums, ans, index + 1, temp);      // index+1: agle element pe faisla
    temp.pop_back();  // ★ UN-CHOOSE, exclude se PEHLE: warna exclude me bhi chipka rehta
    solve(nums, ans, index + 1, temp);      // EXCLUDE: element chhod ke aage
}
```

</details>

<details><summary>RECURSION TREE purane lo / chhodo wale ka (nums=[1,2]) (khol)</summary>

```
── RECURSION TREE (nums=[1,2]) ── upar wale CODE ka: har element pe 2 raaste · ↓neeche = PUSH · ↑wapas = POP · RECORD sirf neeche (index >= n)

                           [ ]                          <- solve(index=0)
               ┌────────────┴────────────┐
           ↓+1 ↑pop1                  chhodo 1
               │                         │
              [1]                       [ ]             <- solve(index=1)
        ┌──────┴──────┐           ┌──────┴──────┐
    ↓+2 ↑pop2      chhodo 2   ↓+2 ↑pop2      chhodo 2
        │             │           │             │
      [1,2]          [1]         [2]           [ ]      <- solve(index=2) -> RECORD

order:  push 1 -> push 2 -> [1,2] record -> pop 2 -> [1] record
       -> pop 1 -> push 2 -> [2] record -> pop 2 -> [] record
ans = [1,2], [1], [2], []
```

</details>

**OLD FORM vs ALT FORM (loop me doosri solve kyun nahi):**

```
OLD FORM jaisa hi hai: wahan "chhodo" ke liye doosri solve(i+1) call thi,
yahan wahi kaam i++ karta hai (pop ke baad agla number = pichhla chhoda).
Isliye loop me doosri solve nahi likhte. Dono se wahi 8 subset.
```

**Milte-julte (mann ho to):** LC-1863 Sum of All Subset XOR Totals · LC-2044 Count Number of Maximum Bitwise-OR Subsets



<br>

<p align="center">████████████████</p>

<br>

### ▸ COMBINATIONS (LC-77)

**SAWAAL**

Do number n aur k diye hain.
1 se n tak ke numbers me se k number chunne ke saare tareeke lautao.
Order matter nahi karta, [1,2] aur [2,1] ek hi hain.

**Example 1**
```
Input:  n = 4, k = 2
Output: [[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]
Kyun:   1,2,3,4 me se 2 chuno.
        1 ke saath: [1,2] [1,3] [1,4]    2 ke saath: [2,3] [2,4]    3 ke saath: [3,4]
        [2,1] alag nahi gina, wo [1,2] hi hai. Kul C(4,2) = 6.
```

**Example 2**
```
Input:  n = 1, k = 1
Output: [[1]]
Kyun:   sirf 1 hai, 1 chunna hai -> ek hi tareeka [1].
```

**Example 3**
```
Input:  n = 3, k = 2
Output: [[1,2],[1,3],[2,3]]
Kyun:   1,2,3 me se 2: [1,2] [1,3] [2,3]. [2,1] / [3,1] / [3,2] wahi hain, dobara nahi.
```

**Example 4**
```
Input:  n = 3, k = 3
Output: [[1,2,3]]
Kyun:   3 me se 3 chunne hain -> sab lo, ek hi tareeka.
```

<details><summary>TASVEER (combinations e.g.) (dry run ke baad khol)</summary>

```
1 -> 2, 3, 4      [1,2] [1,3] [1,4]
2 -> 3, 4         [2,3] [2,4]
3 -> 4            [3,4]
4 -> aage koi nahi
Sirf aage wala chuna, isliye [2,1] kabhi nahi banta -> 3 + 2 + 1 = 6
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBSETS ka bhai.
- Subsets me har node pe record kiya tha. Yahan har node record karoge, ya kisi khaas node pe?
- copy pe n = 3, k = 2 chala: subsets wala ped banao (numbers 1, 2, 3). kaun se node jawab hain, kaun se nahi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> n = 4, k = 2       numbers:  1   2   3   4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 6:  [1,2]  [1,3]  [1,4]  [2,3]  [2,4]  [3,4]
> ```
>
> **▸ CODE KI TARAH CHAL** (subsets wala ped, record sirf jab size = k)
>
> ```
> [ ]
>  ├─ +1  [1]
>  │       ├─ +2  [1,2]   size 2 = k, record
>  │       ├─ +3  [1,3]   record
>  │       └─ +4  [1,4]   record
>  └─ +2  [2]
>          └─ ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Pehli call ka loop kis number se shuru, aur kis tak? 4 khud loop me aata?
> 2. [2] ke neeche 1 kyun nahi liya? [2,1] kyun nahi bana?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **base: `temp.size() == k` -> record, return** (subsets me har node, yahan sirf size k).
> - **`for (i = index; i <= n; i++)`:** numbers 1..n, `<=` se n bhi aata.
> - **caller `solve(n, k, ans, 1, temp)`**, aur andar `i + 1`: sirf aage wale, isliye [2,1] nahi banta.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `i < n` (n khud chhoot jaata) · caller `solve(n, k, ans, 0, temp)` (numbers 1..n hain)
>
> </details>

**CODE**
```cpp
void solve(int n, int k, vector<vector<int>> &ans, int index, vector<int> &temp) {
    if (temp.size() == k) {  // fixed-size combo poora (subsets har node pe, yahan sirf ==k)
        ans.push_back(temp);
        return;
    }
    for (int i = index; i <= n; i++) {     // 1..n numbers, index se aage (<= n: n khud bhi number)
        temp.push_back(i);                  // CHOOSE
        solve(n, k, ans, i + 1, temp);      // ★ EXPLORE (i+1 -> order nahi, aage hi)
                                            // ★ i+1 = agli call sirf AAGE wale number se: [2] ke neeche 3, 4 hi, 1 nahi = [2,1] nahi banta ([1,2] ban chuka)
        temp.pop_back();                    // UN-CHOOSE: agla i try karne se pehle path saaf
    }
}
// caller: solve(n, k, ans, 1, temp)  (1 se: numbers 1..n hain, 0 nahi)
// SUBSETS = start-aage, har node · COMBINATIONS = start-aage, size==k · PERM = used[] + loop 0, size==n
```

**Milte-julte (mann ho to):** LC-216 Combination Sum III



<br>

<p align="center">████████████████</p>

<br>

### ▸ COMBINATION SUM (LC-39)

**SAWAAL**

candidates[] (sab alag, sab positive) aur ek target diya hai.
Wo saare alag combination lautao jinka jod target ke barabar ho.
Ek number kitni bhi baar le sakte ho.

**Example 1**
```
Input:  candidates = [2,3,6,7], target = 7
Output: [[2,2,3],[7]]
Kyun:   2 + 2 + 3 = 7   (2 do baar liya, chalega)
        7         = 7   (akela)
        [2,3,2] / [3,2,2] wahi [2,2,3] hai, dobara nahi.
```

**Example 2**
```
Input:  candidates = [2,3,5], target = 8
Output: [[2,2,2,2],[2,3,3],[3,5]]
Kyun:   2 + 2 + 2 + 2 = 8
        2 + 3 + 3     = 8
        3 + 5         = 8
```

**Example 3**
```
Input:  candidates = [2], target = 1
Output: []
Kyun:   sirf 2 hai, wo akela hi 1 se bada. Koi jod 1 nahi banta.
```

<details><summary>TASVEER (combination sum e.g.) (dry run ke baad khol)</summary>

```
7 = 2 + 2 + 3        lo
7 = 7                lo
2 + 2 + 2 = 6, +2 = 8 -> 7 se bada, ruko
6 + ? = 7 ke liye 1 chahiye, hai hi nahi
[2,3,2], [3,2,2] = wahi [2,2,3] -> ek hi baar. Jawab = 2 combination.
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar COMBINATIONS ka bhai.
- Combinations me har number ek hi baar, aur size k pe ruke. Yahan number dobara le sakte: rukna kab, aur agli call kahan se?
- copy pe [2,3], target = 4 chala: combinations jaisa i + 1 bheja to [2,2] bana?

</details>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Combination Sum ko Coin Change samjha tha.**
>
> 1. Sawaal LIST maang raha hai ya GINTI / minimum?
> 2. List chahiye to DP table kaam aayegi ya ped pe har raasta likhna padega?
>
> Jawab neeche "Pehle kahan fisla tha" me.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (number kitni bhi baar le sakte, order badla to naya nahi)
>
> ```
> candidates :  2   3   6   7        target = 7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2:  [2, 2, 3]   [7]
> ```
>
> **▸ CODE KI TARAH CHAL** (ped bana, har node pe bacha target t)
>
> ```
> [ ] t=7
>  └─ +2  [2] t=5                  2 dobara le sakte
>          └─ +2  [2,2] t=3
>                  ├─ +2  [2,2,2] t=1  ->  +2  t=-1   minus, ruko
>                  └─ +3  [2,2,3] t=0                 record
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 2 lene ke baad agli call kis index se: wahi 0, ya 1? 1 se gaye to [2, 2, 3] ban paata?
> 2. t minus hote hi kahan rokoge: call ki sabse pehli line pe, ya kahin andar? Aur [3] ke neeche 2 kyun nahi aaya ([3,2,2] nahi bana)?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **recurse me `i` (i + 1 NAHI):** wahi number dobara le sakte.
> - **sabse upar base:** `target < 0` -> return (prune), `target == 0` -> record.
> - **`for (i = index ...)`:** peeche wale nahi, isliye [3,2,2] jaisa dohra nahi banta.
> - candidates positive -> t ghatta hi hai, infinite nahi.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> recurse me `i + 1` (2 dobara nahi, [2,2,3] chhoota) · `target < 0` prune neeche (bekaar deep)
>
> - 25-Sep grill (canteen kahani): Coin Change bola. Sawaal saare combination ki LIST maang raha = backtracking. "Kitne tareeke" / "kam se kam kitne" = DP. [2,3,6,7], target 7 -> [[2,2,3],[7]].
>
> </details>

**CODE**
```cpp
void solve2(vector<int> &candidates, int target, vector<vector<int>> &ans, int index,
            vector<int> &temp) {
    if (target < 0)
        return;                             // prune
    if (target == 0) {                      // for-loop form: target==0 pe turant record
        ans.push_back(temp);
        return;
    }
    for (int i = index; i < candidates.size(); i++) {   // start se: peeche wale nahi, combo repeat nahi
        temp.push_back(candidates[i]);      // CHOOSE
        solve2(candidates, target - candidates[i], ans, i, temp);   // ★ 'i' (i+1 NAHI) -> REUSE allowed
        temp.pop_back();                    // UN-CHOOSE
    }
}
// combinations se FARAK: (1) recurse 'i' na i+1 (2) base = target (0 = record, <0 = prune), size==k nahi
// candidates positive -> target ghatta -> infinite nahi
// caller: solve2(candidates, target, ans, 0, temp)
```

<details><summary>PURANA TAREEKA: lo / chhodo (ab nahi chalate, sirf yaad ke liye) (khol)</summary>

```cpp
void solve(vector<int> &nums, vector<vector<int>> &ans, int index, vector<int> &temp, int target) {
    if (target < 0)
        return;                             // overshoot: aage jaana bekaar (prune)
    if (index >= nums.size()) {             // end pe check
        if (target == 0)
            ans.push_back(temp);
        return;
    }
    temp.push_back(nums[index]);            // INCLUDE
    solve(nums, ans, index, temp, target - nums[index]);   // ★ index SAME: yahi element dobara le sakte
    temp.pop_back();                        // exclude se pehle undo: warna exclude path me bhi rehta
    solve(nums, ans, index + 1, temp, target);   // EXCLUDE: is candidate ko ab chhod diya
}
```

</details>

<details><summary>RECURSION TREE (candidates = [2,3,4], target = 6) (dry run ke baad khol)</summary>

```
── RECURSION TREE (for-loop wala, candidates = [2,3,4], target = 6) ── t = bacha target, sirf 2 wali side poori
   ↓+2 = neeche jaate push · ↑pop2 = wapas aate wahi pop · ek dabbe ke teer bayein se right = usi call ka i++ (0 -> 1 -> 2)
   i hi bheja (i+1 nahi) -> wahi number dobara le sakte

                                                              [ ]  t=6
                                                                  │
                                                            i=0 ↓+2 ↑pop2
                                                                  │
                                                              [2]  t=4
                        ┌─────────────────────────────────────────┼───────────────────────┐
                  i=0 ↓+2 ↑pop2                             i=1 ↓+3 ↑pop3           i=2 ↓+4 ↑pop4
                        │                                         │                       │
                   [2,2]  t=2                                [2,3]  t=1              [2,4]  t=0
        ┌───────────────┼───────────────┐                 ┌───────┴───────┐            ANSWER
  i=0 ↓+2 ↑pop2   i=1 ↓+3 ↑pop3   i=2 ↓+4 ↑pop4     i=1 ↓+3 ↑pop3   i=2 ↓+4 ↑pop4
        │               │               │                 │               │
     [2,2,2]         [2,2,3]         [2,2,4]           [2,3,3]         [2,3,4]
       t=0            t=-1            t=-2              t=-2            t=-3
     ANSWER           wapas           wapas             wapas           wapas

baaki do side bhi bilkul aise hi (upar wali call ka i 0 -> 1 -> 2):
   i=1 ↓+3 -> [3] t=3 -> teer i=1 se (i=0 nahi, isliye [3,2] kabhi nahi) -> [3,3] t=0 ANSWER, [3,4] t=-1 wapas
   i=2 ↓+4 -> [4] t=2 -> [4,4] t=-2 wapas

ans = [2,2,2], [2,4], [3,3]
```

</details>

**Milte-julte (mann ho to):** LC-377 Combination Sum IV · LC-518 Coin Change II (ginti, DP me)



<br>

<p align="center">████████████████</p>

<br>

### ▸ COMBINATION SUM II (LC-40)

**SAWAAL**

candidates[] (dohraaye number ho sakte hain) aur ek target diya hai.
Saare ALAG combination lautao jinka jod target ho.
Har index ek combination me zyada se zyada EK baar.

**Example 1**
```
Input:  candidates = [10,1,2,7,6,1,5], target = 8
Output: [[1,1,6],[1,2,5],[1,7],[2,6]]
Kyun:   index :  0   1  2  3  4  5  6
        value : 10   1  2  7  6  1  5
        1 do hain (index 1 aur 5), dono alag index -> [1,1,6] chalega (1+1+6 = 8).
        Par [1,7] sirf EK baar: index 1 wala 1 lo ya index 5 wala, combination wahi.
        Baaki: 1+2+5 = 8, 2+6 = 8.
```

**Example 2**
```
Input:  candidates = [2,5,2,1,2], target = 5
Output: [[1,2,2],[5]]
Kyun:   1 + 2 + 2 = 5 (teen 2 me se koi bhi do, combination ek hi) · 5 akela = 5.
```

**Example 3**
```
Input:  candidates = [1,1], target = 2
Output: [[1,1]]
Kyun:   dono 1 alag index -> 1 + 1 = 2. Ek hi combination.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar COMBINATION SUM ka bhai.
- Combination Sum me number kitni bhi baar le sakte the, aur sab number alag the. Yahan dono baatein badli: kya-kya badlega?
- copy pe [1,1,2], target = 3 chala: combination sum wala code lagao, [1,2] kitni baar bana? dohra kaise rokoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (har INDEX ek combination me ek hi baar, same combination do baar nahi)
>
> ```
> index      :  0   1   2   3   4   5   6
> candidates : 10   1   2   7   6   1   5        target = 8
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 4:  [1, 1, 6]   [1, 2, 5]   [1, 7]   [2, 6]
> ```
>
> **▸ CODE KI TARAH CHAL** (Combination Sum wala ped, agli call i + 1 se)
>
> ```
> [ ] t=8
>  ├─ index 1 ka 1  ->  index 3 ka 7   =  [1, 7]   record
>  └─ index 3 ka 7  ->  index 5 ka 1   =  [7, 1]   ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. [7, 1] alag combination hai? Dono 1 paas-paas baithe hote to dohra pakadna aasaan hota? Loop se pehle candidates ka kya karoge?
> 2. Ped me ek call ke andar doosra 1 kab lena hai ([1, 1, 6] chahiye) aur kab nahi (root pe lo to [1, 7] dobara)? Dono me farak kya, aur shart `i > 0` likhi to [1, 1, 6] bachta?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **pehle sort:** `[1, 1, 2, 5, 6, 7, 10]`, dohraaye number paas-paas aa gaye.
> - **`if (i != index && candidates[i] == candidates[i - 1]) continue;`** isi call me pichhle chakkar jaisa = skip. Call ka pehla chakkar (`i == index`) kabhi skip nahi, isliye [1] ke andar doosra 1 liya ([1, 1, 6] bacha). `i > 0` se wo bhi kat jaata.
> - **recurse `i + 1`:** har index ek hi baar.
>
> </details>

**CODE**
```cpp
void solve(vector<int> &candidates, int target, vector<vector<int>> &ans, int index, vector<int> &temp)
{
    if (target < 0)
        return;

    if (target == 0)
    {
        ans.push_back(temp);
        return;
    }

    for (int i = index; i < candidates.size(); i++)
    {
        if (i != index && candidates[i] == candidates[i - 1])        // ★ i != index: isi call me pichhle chakkar jaisa = skip; call ka pehla chakkar (i == index) kabhi skip nahi
            continue;                                                // ★ i > 0 NAHI: sorted [1,1,2,5,6,7,10] me [1] ke andar i=1 wala 1 bhi kat jaata, [1, 1, 6] gum
        temp.push_back(candidates[i]);                               // CHOOSE
        solve(candidates, target - candidates[i], ans, i + 1, temp); // EXPLORE (i + 1 -> ek baar)
        temp.pop_back();                                             // UN-CHOOSE
    }
}

vector<vector<int>> combinationSum2(vector<int> &candidates, int target)
{
    // pehle sort karo, taaki dupe aaju-baaju aa jaayein aur skip ho sakein. Warna [10, 1, 2, 7, 6, 1, 5] me
    // do 1 hain, to ek hi combination do baar aa jaata (target 8 pe 1, 2, 5 aur 1, 7; target 9 hota to 1, 2, 6)
    sort(begin(candidates), end(candidates));
    vector<vector<int>> ans;
    vector<int> temp;
    solve(candidates, target, ans, 0, temp);
    return ans;
}
```

<details><summary>RECURSION TREE (sorted [1,1,2,5,6,7,10], target = 8) (dry run ke baad khol)</summary>

```
── RECURSION TREE (sorted [1,1,2,5,6,7,10], target = 8) ── t = bacha target, sirf 1 wali side poori
   ↓+1 = neeche jaate push · ↑pop1 = wapas aate wahi pop · ek dabbe ke teer bayein se right = usi call ka i++
   pop USI call me hota jisne daala tha, phir USI call ka i++ (ek pop = ek hi kadam peeche)
   [1] ke andar i=1 pe 1 SKIP nahi (i == index, pehla number) · upar root pe i=1 wala 1 SKIP (i > index)

                                                                                                    [ ]  t=8
                                                                  ┌─────────────────────────────────────┼───────────────────────┐
                                                            i=0 ↓+1 ↑pop1                          i=1: 1 SKIP            i=2 ↓+2 ↑pop2
                                                                  │                              (i > index aur                 │
                                                              [1]  t=7                           pichhla bhi 1)             [2]  t=6
                    ┌───────────────────────────────┬─────────────┼───────────────┬───────────────┐                         aage same
              i=1 ↓+1 ↑pop1                   i=2 ↓+2 ↑pop2 i=3 ↓+5 ↑pop5   i=4 ↓+6 ↑pop6   i=5 ↓+7 ↑pop7
                    │                               │             │               │               │
               [1,1]  t=6                      [1,2]  t=5    [1,5]  t=2      [1,6]  t=1      [1,7]  t=0
      ┌─────────────┼─────────────┐                 │           wapas           wapas          ANSWER
i=2 ↓+2 ↑pop2 i=3 ↓+5 ↑pop5 i=4 ↓+6 ↑pop6     i=3 ↓+5 ↑pop5
      │             │             │                 │
   [1,1,2]       [1,1,5]       [1,1,6]           [1,2,5]
     t=4           t=1           t=0               t=0
    wapas         wapas        ANSWER            ANSWER

   jo dabbe nahi dikhaye (10, aur [1,2] ke aage 6, 7, 10) = target minus = wapas
   [2] side: [2,6] t=0 ANSWER · [5], [6], [7], [10] side se kuch nahi

ans = [1,1,6], [1,2,5], [1,7], [2,6]
```

</details>

**Milte-julte (mann ho to):** LC-47 Permutations II (wahi dohra skip)



<br>

<p align="center">████████████████</p>

<br>

### ▸ SUBSETS II (LC-90)

**SAWAAL**

nums[] (dohraaye number ho sakte hain).
Saare ALAG subsets lautao (khaali bhi).
Ek hi subset do baar nahi.

**Example 1**
```
Input:  nums = [1,2,2]
Output: [[],[1],[1,2],[1,2,2],[2],[2,2]]
Kyun:   index :  0  1  2
        nums  :  1  2  2
        dono 2 alag index -> [2,2] chalega.
        Par [1,2] sirf EK baar: index 1 wala 2 lo ya index 2 wala, subset wahi.
        Isliye 2 x 2 x 2 = 8 nahi, sirf 6.
```

**Example 2**
```
Input:  nums = [0]
Output: [[],[0]]
Kyun:   ek number: chhodo -> [], lo -> [0].
```

**Example 3**
```
Input:  nums = [2,2]
Output: [[],[2],[2,2]]
Kyun:   [2] ek hi baar (pehla 2 ho ya doosra, wahi). Dono lo -> [2,2].
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBSETS aur COMBINATION SUM II ka bhai.
- Subsets me sab number alag the. Yahan [1,2,2] pe subsets wala code chalao to kaunse subset do baar aate?
- copy pe [2,2] chala: Combination Sum II wala dohra rokne ka tareeka yahan lagao, [2,2] bachta ya kat jaata?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (sorted hai, dono 2 alag index pe)
>
> ```
> index :  0   1   2
> nums  :  1   2   2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 6:  []   [1]   [1, 2]   [1, 2, 2]   [2]   [2, 2]
> ```
>
> **▸ CODE KI TARAH CHAL** (subsets wala ped, HAR node pe record)
>
> ```
> call (index 0)  [ ]                          record
>  ├─ i=0  +1  call (index 1)  [1]             record
>  │    ├─ i=1  +2  call (index 2)  [1,2]      record
>  │    │    └─ i=2  +2  [1,2,2]               record     call (index 2) ka PEHLA chakkar
>  │    └─ i=2  +2  [1,2]  DOBARA ?                       call (index 1) ka DOOSRA chakkar, pichhle chakkar me bhi 2 tha
>  ├─ i=1  +2  call (index 2)  [2]             record
>  │    └─ i=2  +2  [2,2]  lena hai ?                     call (index 2) ka PEHLA chakkar
>  └─ i=2  +2  [2]  DOBARA ?                              call (index 0) ka TEESRA chakkar, pichhle chakkar me bhi 2 tha
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har chakkar pe Combination Sum II wala sawaal: isi call me pichhle chakkar jaisa number? [2] ke andar i = 2 (us call ka pehla chakkar) wala 2 lena hai ya nahi?
> 2. Loop ke andar temp me kaun jaata: is chakkar ka number, ya call ka shuru wala?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **pehle sort**, phir har call ki pehli line `ans.push_back(temp)`.
> - **`if (i != index && nums[i] == nums[i - 1]) continue;`** call ka pehla number kabhi skip nahi, isliye [2, 2] bacha.
> - **`temp.push_back(nums[i])`** (`i`, index nahi), recurse `i + 1`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> loop ke andar `temp.push_back(nums[index])` (har chakkar wahi pehla number)
>
> </details>

> [!IMPORTANT]
> **i aur index ALAG (debugger se dekha):**
> ```
>   index = us CALL ka shuru, poori call me wahi rehta (upar se aaya)
>   i     = for loop ka apna variable, LOCAL, har chakkar pe badalta (index se shuru)
>
>   pop ke baad wapas usi call me aaye -> uska index wahi, uska i wahi jahan chhoda tha -> phir i++
>   index == n -> for loop chalta hi nahi (i < n jhootha) -> call bahar -> peeche wali call me pop
> ```
> // for loop wale form me recurse `i + 1` (jo number abhi liya uske aage se). `index + 1` tab, jab for loop nahi (include / exclude form).
> // dupe check `i != index` isliye: loop khud i badha raha, index ko nahi chhoona; us call ka pehla number (i == index) kabhi skip nahi.
> // `i != index` (ab dono me, motu bhai 22-Dec) aur purana `i > index` = EK HI cheez: i hamesha index se shuru hota, kabhi chhota nahi, to "barabar nahi" = "bada". Jo yaad aaye wo likho.

**CODE**
```cpp
void solve(vector<int> &nums, vector<vector<int>> &ans, int index, vector<int> &temp)
{
    ans.push_back(temp);                                  // har node = ek subset
    for (int i = index; i < nums.size(); i++)
    {
        if (i != index && nums[i] == nums[i - 1])         // us call ka pehla number kabhi skip nahi
            continue;
        temp.push_back(nums[i]);                          // CHOOSE (i, index nahi)
                                                          // ★ nums[index] NAHI: har chakkar wahi pehla number; [1,2,2] me root ke i=1 pe bhi 1 jaata, [2] kabhi nahi banta
        solve(nums, ans, i + 1, temp);                    // EXPLORE (for loop me i + 1)
        temp.pop_back();                                  // UN-CHOOSE, phir isi call ka i++
    }
}

vector<vector<int>> subsetsWithDup(vector<int> &nums)
{
    sort(begin(nums), end(nums));                         // ★ pehle sort: dohraaye number paas-paas, tabhi nums[i] == nums[i - 1] pakadta
                                                          // ★ bina sort [2,1,2]: root ke i=2 pe pichhla 1 hai, skip nahi = [2] do baar
    vector<vector<int>> ans;
    vector<int> temp;
    solve(nums, ans, 0, temp);
    return ans;
}
```

**Milte-julte (mann ho to):** LC-491 Non-decreasing Subsequences



<br>

<p align="center">████████████████</p>

<br>

### ▸ PERMUTATIONS (LC-46)

**SAWAAL**

Ek array diya hai (sab number alag).
In numbers ko jitne alag-alag order me laga sakte ho, wo saare order (permutations) lautao.

**Example 1**
```
Input:  nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
Kyun:   pehli jagah koi bhi 3 me se, doosri pe bache 2 me se, teesri pe bacha 1.
        1 pehle -> [1,2,3] [1,3,2]
        2 pehle -> [2,1,3] [2,3,1]
        3 pehle -> [3,1,2] [3,2,1]      3 x 2 x 1 = 6.
```

**Example 2**
```
Input:  nums = [0,1]
Output: [[0,1],[1,0]]
Kyun:   0 pehle ya 1 pehle: 2 x 1 = 2 order.
```

**Example 3**
```
Input:  nums = [1]
Output: [[1]]
Kyun:   ek hi number, ek hi order.
```

<details><summary>TASVEER (permutations e.g.) (dry run ke baad khol)</summary>

```
jagah1    jagah2    jagah3
  1   ->    2   ->    3       [1,2,3]
      ->    3   ->    2       [1,3,2]
  2   ->    1   ->    3       [2,1,3]
      ->    3   ->    1       [2,3,1]
  3   ->    1   ->    2       [3,1,2]
      ->    2   ->    1       [3,2,1]
Har jagah pe wahi jo abhi tak nahi liya (peeche wala 1 bhi chalega). Order badla = naya jawab.
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBSETS ka bhai.
- Subsets me [1,2] aur [2,1] ek hi gine. Yahan dono alag hain: to har jagah pe kaun-kaun se number aa sakte?
- copy pe [1,2] pe subsets wala loop (index se aage) chala: [2,1] bana? pehli jagah 2 rakha to doosri jagah kaun bacha, ye kaise pata chalega?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (order badla = naya jawab: [1,2,3] aur [2,1,3] alag)
>
> ```
> nums :  1   2   3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 6:  [1,2,3]  [1,3,2]  [2,1,3]  [2,3,1]  [3,1,2]  [3,2,1]
> ```
>
> **▸ CODE KI TARAH CHAL** (ped bana, used = kaun le chuke)
>
> ```
> [ ]  used F F F
>  └─ +1  [1]  used T F F
>          ├─ 1 le chuke, chhodo
>          ├─ +2  [1,2]  used T T F  ->  +3  [1,2,3]  record
>          └─ +3  [1,3]  teesri jagah 2 lena hai: used[1] abhi kya hai?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har jagah pe kaun-kaun abhi tak nahi liya: loop kahan se chalega (peeche wala number bhi aa sakta)?
> 2. [1,2,3] se wapas aate waqt temp se 3, phir 2 hataya. used me kya kiya? Kitni cheezein undo karni hain?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **loop 0 se** (index se nahi): order matter, peeche wala bhi kisi jagah aa sakta.
> - **`if (used[i]) continue;`** jo le chuke wo skip.
> - **un-choose DONO:** `temp.pop_back()` aur `used[i] = false`.
> - base: `temp.size() == nums.size()` -> record.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> un-choose me sirf `temp.pop_back()` (`used` true hi reh gaya, aage band)
>
> </details>

**CODE**
```cpp
void solve(vector<int> &nums, vector<int> &temp, vector<bool> &used, vector<vector<int>> &ans) {
    if (temp.size() == nums.size()) {       // base = full length (poora arrangement)
        ans.push_back(temp);
        return;
    }
    for (int i = 0; i < nums.size(); i++) {  // ★ 0 se, start NAHI: order matter, peeche wala bhi kisi
                                            //   position pe
        if (used[i])
            continue;                       // already liya -> skip
        temp.push_back(nums[i]);            // CHOOSE
        used[i] = true;
        solve(nums, temp, used, ans);       // EXPLORE (i+1 nahi -> phir 0 se, used skip karta)
        temp.pop_back();                    // UN-CHOOSE: DONO undo
        used[i] = false;                    // ★   used false bhi: warna aage ke arrangements me ye band
    }
}
// caller: temp + used(n, false) BAHAR bana ke by-ref -> solve(nums, temp, used, ans). n! permutations.
// SUBSETS = 'start' (sirf AAGE, [1,2]==[2,1] repeat nahi) · PERMUTATION = used[] + loop 0 se, start NAHI
```

**Milte-julte (mann ho to):** LC-47 Permutations II · LC-1079 Letter Tile Possibilities



<br>

<p align="center">████████████████</p>

<br>

### ▸ PALINDROME PARTITIONING (LC-131)

**SAWAAL**

string s ko TUKDON me kaato, har tukda PALINDROME ho.
Aise SAARE tareeke lautao (har tareeka = tukdon ki list).

**Example 1**
```
Input:  s = "aab"
Output: [["a","a","b"],["aa","b"]]
Kyun:   a | a | b  -> a, a, b teeno palindrome     -> chalega
        aa | b     -> aa palindrome, b bhi          -> chalega
        a | ab     -> ab palindrome nahi            -> nahi
        aab        -> palindrome nahi               -> nahi
```

**Example 2**
```
Input:  s = "a"
Output: [["a"]]
Kyun:   ek character, khud palindrome. Ek hi tareeka.
```

**Example 3**
```
Input:  s = "aaa"
Output: [["a","a","a"],["a","aa"],["aa","a"],["aaa"]]
Kyun:   sab character same, to har tukda palindrome. Jaise bhi kaato chalega:
        a|a|a,  a|aa,  aa|a,  aaa = 4 tareeke.
```

**Example 4**
```
Input:  s = "abbab"
Output: 4 tareeke: [a,b,b,a,b], [a,bb,a,b], [a,b,bab], [abba,b]
Kyun:   palindrome tukde: har akela character, "bb", "bab", "abba".
        "ab", "bba", "abbab" palindrome nahi, un pe tukda nahi banta.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBSETS (for loop wala form) ka bhai.
- Subsets me har chakkar pe ek NUMBER uthaya. Yahan har chakkar pe kya uthaoge, aur uthane se pehle kaunsi jaanch?
- Agli call kahan se shuru hogi: `index + 1` ya `i + 1`?

</details>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Teen jagah atkega. Yaad mat kar, TEENO KO EXAMPLE PE RAKH KE DEKH.** (22-Dec, REDO_1: aise hi copy se nikla, tune kaha "trigger point chahiye, wo copy hai")
>
> **`i` = tukde ka AAKHRI akshar. `index` = tukde ka PEHLA akshar, wo wahin khada rehta, sirf `i` aage badhta.**
> ```
> s     :  a  a  b
> index :  0  1  2
> ```
>
> **1. LOOP KAHAN SE? `0`, `1` ya `index`?**
> ```
> "a" kata, phir ek aur "a" kata.   index = 2, bacha sirf "b"
> i = 0 se   ->  kaunsa akshar pehle uthega? wo kat chuka hai ya nahi?
> i = 1 se   ->  ?
> i = index  ->  ?
> ```
>
> **2. TUKDE KI LENGTH?**
> ```
> index = 0, i = 1   ->  tukda "aa".  ungli rakh ke gin: kitne akshar?   i - index kitna aaya, ek kam kyun?
> ```
>
> **3. AGLI `solve` ME KYA? `index`, `index + 1` ya `i + 1`?**
> ```
> index = 0 pe khade ho, "aa" kata, i = 1.   bacha "b", jo index 2 pe hai
> index      = ?
> index + 1  = ?
> i + 1      = ?       kaunsa "b" pe le jaata?
> ```
> Sirf "a" kaat ke mat dekhna: wahan `i = index`, to `index + 1` aur `i + 1` barabar aa jaate, dhokha ho jaata.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> - **`i = index`:** jo "a" kat gaya wo dobara nahi lana.
> - **`i - index + 1`:** 1 - 0 = 1, par `index` aur `i` dono akshar gine, isliye + 1.
> - **`i + 1`:** jahan tukda khatam, uske agle se.
> ```
> chala ke dekha, s = "aab":
> solve(index)       wahi jagah baar-baar, kabhi khatam nahi
> solve(index + 1)   [a, a, b]  [aa, a, b]     galat: "aa" ke baad ek "a" dobara aa gaya
> solve(i + 1)       [a, a, b]  [aa, b]        sahi
> ```
>
> </details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (har tukda palindrome ho)
>
> ```
> index:  0  1  2
> s    :  a  a  b
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2:  [a, a, b]   [aa, b]
> ```
>
> **▸ CODE KI TARAH CHAL** (ped bana, har `i` pe tukda = `index` se `i` tak)
>
> ```
> call index 0
>  ├─ i=0  "a"  palindrome  ->  call index 1
>  │                             ├─ i=1  "a"  ->  call index 2  ->  "b"  ->  index 3 khatam, record [a, a, b]
>  │                             └─ pop. is call ka i ab kahan? agla tukda kaunsa?
>  └─ i=?  "aa" palindrome  ->  agli call kahan se?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Wapas aane pe us call ka `i` peeche gaya ya wahin se `i++`?
> 2. `index` se `i` tak ka tukda nikaalne me `substr` ko length kitni doge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`for (i = index ...)`**, `isPalindrome(s, index, i)` tabhi kaat.
> - **`s.substr(index, i - index + 1)`**, agli call **`i + 1`** se.
> - **base `index >= s.size()`** -> poori string kat gayi, record.
> - pop ke baad usi call ka `i` wahin, bas `i++`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> - $\color{red}{\textbf{Galti:}}$ backtrack ke baad `i` ko PEECHE le jaana socha -> **Sahi:** us call ka `i` wahin khada milta, bas `i++` (peeche jaane ki koi line hi nahi). **Kyun:** `i` us call ka LOCAL hai; pop ke baad wapas usi call me, wahi `i`. (12-Dec, video me dekh ke pakda; 30-Nov subsets me bhi yahi)
> - $\color{red}{\textbf{Galti:}}$ `s.substr(index, index - i + 1)` -> **Sahi:** `s.substr(index, i - index + 1)`. **Kyun:** doosra hissa LENGTH hai, aur `i` aage hota hai. Galat wale pe ginti sahi aayi par lambe tukde KHAALI string ban gaye (`"bb"` -> `["",""]`). (12-Dec)
>
> </details>

**CODE**
```cpp
bool isPalindrome(string &s, int l, int r)
{
    while (l <= r)
    {
        if (s[l] != s[r])
            return false;
        l++;
        r--;
    }
    return true;
}

void solve(string &s, int index, vector<string> curr, vector<vector<string>> &ans)
{
    if (index >= s.size())                                // poori string kat gayi = ek tareeka
    {
        ans.push_back(curr);
        return;
    }
    for (int i = index; i < s.size(); i++)                // tukda = index se i tak, har length try
    {
        if (isPalindrome(s, index, i))                    // palindrome hai tabhi kaat
        {
            curr.push_back(s.substr(index, i - index + 1));   // ★ length = i - index + 1
            solve(s, i + 1, curr, ans);                   // agla tukda i ke baad se
            curr.pop_back();                              // ★ wapas aaye: isi call ka i wahin, phir i++
        }
    }
}

vector<vector<string>> partition(string s)
{
    vector<vector<string>> ans;
    vector<string> curr;
    solve(s, 0, curr, ans);
    return ans;
}
```

**Milte-julte (mann ho to):** LC-93 Restore IP Addresses



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: SUBSETS  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): GRID PATH (element choose / skip nahi, grid pe raasta: mark -> recurse -> un-mark) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: grid pe raasta. MARK -> 4 taraf -> UN-MARK (wapas aate hi).**
> Khaas lines:
> ```
> Word Search (LC-79)
> if (i < 0 || i >= m || j < 0 || j >= n || vis[i][j] || board[i][j] != word[index])
>     return false;                                  (sabse upar, bounds pehle)
> vis[i][j] = true;                                  (mark)
> index++;
> if (solve(i + 1, j) ||                             (neeche)
>     solve(i, j + 1) ||                             (right)
>     solve(i - 1, j) ||                             (upar)
>     solve(i, j - 1))                               (left)    || : ek true -> baaki call nahi
>     return true;
> vis[i][j] = false;                                 (UN-mark = BACKTRACK)
> return index == word.size();                       (aakhri character bhi mil gaya?)
>
> bahar, har cell pe:
>     if (board[i][j] == word[0]) {
>         if (solve(...) == true)                    (index 0 se)
>             return true;                           (mil gaya, bas)
>     }
> saare cell dekh lene ke BAAD:
>     return false;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `vis[i][j] = false` (un-mark) nahi likha tha.
>
> **Raasta:** board ek hi row ka, word `"AAB"`, sahi true.
>
> ```
> index :  0   1   2
> board :  B   A   A
>
> index 1 se chale     A, phir index 2 ka A, aage B nahi     fail, wapas aaye
> index 2 se chale     A, ab index 1 ka A chahiye
> ```
>
> - Un-mark kiya tha to index 1 ka A milega?
> - Un-mark nahi kiya to?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Un-mark kiya: milega. Index 2 ka A, index 1 ka A, index 0 ka B = true.
> - Nahi kiya: index 1 ka A band pada hai, galat false.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **BAHAR KA JAAL:** loop me `if (solve(...) == false) return false;` likha, aur ant me `return true`.
>
> **Raasta:** wahi board. Index 1 ka A fail hua, aur wahin `return false` kar diya.
>
> - Index 2 ke A ki baari aayi?
> - Ek cell ke fail hone se poora board fail ho gaya kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Baari hi nahi aayi, jabki jawab wahin se milta tha.
> - Nahi. Loop ke andar sirf `return true`.
> - `return false` tab, jab saare cell dekh liye.
>
> </details>

### ▸ WORD SEARCH (LC-79)

**SAWAAL**

Characters ki ek grid aur ek word diya hai.
Kya grid me paas-paas wale cells (upar, neeche, right, left) se chalte hue ye word ban sakta hai?
Ek cell ek hi baar use hoga. true ya false lautao.

**Example 1**
```
Input:  board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCCED"
Output: true
Kyun:   A B C E
        S F C S
        A D E E
        A, B, C (row 0) -> C neeche (row 1) -> E neeche (row 2) -> D left. Poora word ban gaya.
```

**Example 2**
```
Input:  board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCB"
Output: false
Kyun:   A, B, C (row 0) ke baad phir B chahiye. C ke paas sirf wahi B hai jo pehle le chuke.
        Ek cell do baar nahi, to word nahi banta.
```

**Example 3**
```
Input:  board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "SEE"
Output: true
Kyun:   S (row 1, last col) -> E neeche -> E left. Ban gaya.
```

**Example 4**
```
Input:  board = [["a"]], word = "a"
Output: true
Kyun:   ek hi cell "a", word bhi "a".
```

<details><summary>TASVEER (word search board) (dry run ke baad khol)</summary>

```
[A][B][C] E           ABCCED: A -> B -> C -> C (neeche) -> E (neeche) -> D (left) = true
 S  F [C] S
 A [D][E] E           ABCB: C ke baad B chahiye, paas wala B wahi pehle wala -> dobara nahi -> false
[ ] = ABCCED ka raasta. Teda-meda chal sakte, bas paas wala cell aur ek cell ek baar.
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (word = "ABCCED", paas wale cell: upar, neeche, left, right; ek raaste me ek cell ek baar)
>
> ```
>       c0 c1 c2 c3
>  r0 [ A  B  C  E ]
>  r1 [ S  F  C  S ]
>  r2 [ A  D  E  E ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true   ->  A (0,0) -> B (0,1) -> C (0,2) -> C (1,2) -> E (2,2) -> D (2,1)
> ```
>
> **▸ CODE KI TARAH CHAL** (har cell pe aate hi mark, phir 4 taraf)
>
> ```
> (0,0) A   word[0], mark      neeche S nahi, right B haan
> (0,1) B -> (0,2) C -> (1,2) C -> (2,2) E      sab mile, sab mark
> (2,1) D   word[5], mark      index ab 6 = length, chaaron taraf false  ->  ye call kya lautaye?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. D pe word poora mil gaya par chaaron taraf false aaya. Call ke ant me kya lautaoge ki true upar tak jaaye?
> 2. Koi raasta fail ho ke wapas aaye to marked cells ka kya? Aur bahar ka loop: KOI EK start mila to bas, false kab bolna?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ek `if`:** bahar / `vis` / character na mile -> `false`. Phir **mark**, `index++`, 4 calls `||` se.
> - **fail pe `vis[i][j] = false`** (un-mark). Row B A A, word "AAB": beech wale A ka fail raasta marked chhoda to aakhri A se chalte waqt beech wala A nahi le paate.
> - **ant me `return index == word.size()`:** D pe index 6 = length -> true.
> - **bahar ka loop:** true mila to `return true`; fail pe loop jaari. Board CAA / AAA / BCD, "AAB": (0,1) wala A fail, par (1,1) -> (1,0) -> (2,0) bacha tha. **`false` sirf saare start ke BAAD** ("Z" jaisa word ho hi nahi).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> loop me `if (solve(...) == false) return false;` (baaki start chhoote) · `exist()` ke end me `return true` (Z bhi "mila") · `vis[i][j] = false` (un-mark) nahi (cell band reh jaata)
>
> </details>

<details><summary>DRY-RUN "AAB" (dry run ke baad khol)</summary>

```
         C A A        loop pehle (0,1) wala A -> paas me B nahi -> fail -> purana code yahin FALSE
         A A A        jabki (1,1)->(1,0)->(2,0) = A A B  -> start bacha hi nahi try karne ko
         B C D
```

</details>

<details><summary>purani atak (Aug sheet) (dry run ke baad khol)</summary>

```
★ PURANI ATAK (Aug sheet): GALTI yahi atkaata tha: 4 DFS ko || me jodna (ek direction true -> baaki call hi nahi) + visited check bounds / mismatch ke saath EK hi if me.
```

</details>

**CODE**
```cpp
bool solve(vector<vector<char>> &board, const string &word, int index, int i, int j, int m, int n,
           vector<vector<bool>> &vis) {     // vis REFERENCE (&), copy nahi
    if (i < 0 || i >= m || j < 0 || j >= n || vis[i][j] || board[i][j] != word[index])
        return false;  // bounds PEHLE (warna board[i][j] bahar), visited bhi isi if me
    vis[i][j] = true;                       // mark PEHLE: is raaste me ye cell dobara na aaye
    index++;
    if (solve(board, word, index, i + 1, j, m, n, vis) ||   // || : ek true -> baaki call nahi
        solve(board, word, index, i, j + 1, m, n, vis) ||
        solve(board, word, index, i - 1, j, m, n, vis) ||
        solve(board, word, index, i, j - 1, m, n, vis))
        return true;
    vis[i][j] = false;                      // ★ BACKTRACK (un-mark): doosre raaste ke liye cell free
    return index == word.size() ? true : false;   // base: aakhri char match tabhi == size
}

bool exist(vector<vector<char>> &board, string word) {
    int m = board.size();
    int n = board[0].size();
    vector<vector<bool>> vis(m + 1, vector<bool>(n + 1, false));   // m x n kaafi (m+1 zaroori nahi)
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == word[0]) {   // pehla char mile tabhi DFS
                if (solve(board, word, 0, i, j, m, n, vis) == true)
                    return true;            // KOI EK mila = kaafi
            }
        }
    }
    return false;                           // ★ SAARE start try, kahin nahi -> tab false
}
// BUG-TRAP: loop me `if (solve(..) == false) return false;` -> pehla start fail hote hi poora false.
//   "AAB" on [CAA / AAA / BCD]: (0,1) ka A fail, par (1,1)->(1,0)->(2,0) = AAB tha. + ulta bug: word[0]
//   kahin na mila aur end me `return true` = jhootha "mila"
// ANY vs ALL: KOI EK? -> loop me true pe return, BAAD me false · SAB? -> loop me false pe return, BAAD
//   me true
// islands-DFS se FARAK: islands = fill / count. word search = mark + recurse + UN-mark + return-bubble
```

**Milte-julte (mann ho to):** LC-212 Word Search II · LC-1219 Path with Maximum Gold



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): GENERATE PARENTHESES, do alag if (open / close) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: har level pe do hi choice, `(` (open < n) aur `)` (close < open), dono alag `if`.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Generate Parentheses (LC-22)
> if (open == n && close == n) {
>     ans.push_back(path);
>     return;
> }
> if (open < n)                                      (do alag if: else if kyun nahi?)
>     solve(open + 1, close, path + '(', ans, n);
> if (close < open)
>     solve(open, close + 1, path + ')', ans, n);
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ doosre `if` ki jagah `else if` likha tha, aur dono pe `return solve(...)`.
>
> **Raasta:** n = 2, abhi "(" pe khade ho: open = 1, close = 0.
>
> - `open < n` sach hai?
> - `close < open` sach hai?
> - `else if` likha to dono me se kitni chali?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 < 2, sach.
> - 0 < 1, ye bhi sach.
> - Chali sirf pehli. "()()" kabhi nahi bana. Isliye do ALAG `if`, bina `return`.
>
> </details>
>
> Copy pe likh: n = 2. "" se ped chala, kitni string bani?
>
> <details><summary>Atak gaya? Khol</summary>
>
> 2: "(())" aur "()()".
>
> </details>

### ▸ GENERATE PARENTHESES (LC-22)

**SAWAAL**

Ek number n diya hai (n jode bracket).
n jodon se banne wale saare sahi (balanced) bracket strings lautao.

**Example 1**
```
Input:  n = 2
Output: ["(())","()()"]
Kyun:   2 '(' aur 2 ')' ko 6 tarah laga sakte ho. Sahi sirf wo jahan left se padhte hue
        ')' ki ginti kabhi '(' se aage na nikle:
        (())  ()()        -> sahi
        ())(  )(()  )()(  ))((  -> galat (kahin ')' pehle aage nikal gaya)
```

**Example 2**
```
Input:  n = 1
Output: ["()"]
Kyun:   ek jodi: "()" sahi, ")(" galat.
```

**Example 3**
```
Input:  n = 3
Output: ["((()))","(()())","(())()","()(())","()()()"]
Kyun:   3 '(' aur 3 ')' ke jitne order me ')' kabhi '(' se aage nahi nikalta, wo yahi 5 hain.
```

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Is sawaal ke do jaal, code se PEHLE copy pe chala.**
>
> **Jaal 1, beech me return:** n = 2 jodi bracket. Ye do line copy pe likho aur "" se ped chalao:
> ```
>     if (open < n)     return solve(open + 1, close, path + '(', ...);
>     if (close < open) solve(open, close + 1, path + ')', ...);
> ```
> "(" pe pahunche: pehli line chali aur return hua. Doosri line tak kabhi pahunche? Ped me kitni string bani, honi kitni thi?
>
> **Jaal 2, else if:** "(" pe khade ho (open 1, close 0). Ye code chalao:
> ```
>     if (open < n)          solve(... '(' ...);
>     else if (close < open) solve(... ')' ...);
> ```
> Dono shart sach hain: if / if se kitni daal nikalti, else if se kitni?
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **JAAL 1, EARLY RETURN 2ND BRANCH MAAR DETA:**
> ```
>     if (cond1) return solve(...);           // GALAT: function yahin exit -> neeche wali branch kabhi nahi
>     if (cond2) solve(...);
> ```
> // FIX: har branch bina return:  if (cond1) solve(...);  if (cond2) solve(...);
>
> // return HARMFUL sirf jab uske BAAD chalne wala code ho. LAST line pe return = safe.
>
> // BEECH me return = agla branch maar deta (void / non-void se lena-dena NAHI, FLOW ka rule).
>
> **JAAL 2, `else if` MAT LAGAO (dono branch ALAG if):**
> ```
>     if (cond1) solve(...);                  // sahi: dono chalti
>     if (cond2) solve(...);
> ```
> // else if = "ek mil gaya, bas" -> cond1 sach to cond2 KABHI nahi. backtracking = HAR combination banana.
>
> // dhoondhne wale code me else if theek (ek jawab). BANANE wale code me GALAT (saare jawab).
>
> </details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (sahi = left se padhte hue band kabhi khule se zyada nahi, ant me sab band)
>
> ```
> n = 2      (do jodi bracket: 2 '(' aur 2 ')')
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2:  "(())"   "()()"
> ```
>
> **▸ CODE KI TARAH CHAL** (ped bana, har node pe (open, close))
>
> ```
> ""  (0,0)       sirf '(' : band karne ko kuch khula nahi
>  └─ "("  (1,0)  '(' bhi lag sakta, ')' bhi
>       ├─ "(("  ->  "(()"  ->  "(())"   record
>       └─ "()"  ->  "()("  ->  "()()"   record
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "(" pe dono daal chalni chahiye. Doosri `if` ki jagah `else if` likha, ya pehli pe `return solve(...)`: ')' wali daal tak pahunchte?
> 2. ')' ki shart kis se tulna: n se, ya khule se? "" pe hi ')' lag jaata to kya banta?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`if (open < n)`** -> '(' daalo.
> - **ALAG `if (close < open)`** -> ')' daalo (else if nahi, dono sach ho sakti).
> - **base `open == n && close == n`** -> record. `path` by value (`path + '('`), pop nahi chahiye.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `else if` likha (doosri daal kati) · dono branch pe `return solve(...)` (pehle return pe function khatam)
>
> </details>

**CODE**
```cpp
void solve(int open, int close, string path, vector<string> &ans, int n) {   // path BY VALUE: path+'('
    if (open == n && close == n) {          //   naya copy -> pop_back nahi chahiye
        ans.push_back(path);                // base: saare khule + band (= path.size() == 2*n)
        return;
    }
    if (open < n)                           // '(' : n se zyada '(' nahi
        solve(open + 1, close, path + '(', ans, n);
    if (close < open)                       // ★ ')' : band utne hi jitne khule. ALAG if, else if NAHI:
        solve(open, close + 1, path + ')', ans, n);   //   dono sach ho sakti, tab DONO chalni chahiye
}  // return solve(..) MAT: '(' ke return se ')' branch kabhi nahi
// caller: solve(0, 0, "", ans, n). n=3 -> 5, n=4 -> 14 (kam aaye = koi branch kat rahi)
```

**Milte-julte (mann ho to):** LC-301 Remove Invalid Parentheses



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): LETTER COMBINATIONS, is DIGIT ke saare character pe for ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: har level = ek DIGIT, for loop us digit ke saare character pe, neeche `index + 1` (agla digit).** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Letter Combinations of a Phone Number (LC-17)
> if (index >= digits.size()) {
>     ans.push_back(temp);
>     return;
> }
> string str = mp[digits[index]];                    (mp['2'] = "abc", key character '2')
> for (int i = 0; i < str.size(); i++) {
>     temp.push_back(str[i]);
>     solve(index + 1, temp, mp, ans, digits);
>     temp.pop_back();
> }
> pehli call se pehle:  if (digits.size() == 0)
>                           return {};
> pehli call:  solve(0, temp, mp, ans, digits);
> ```
>
> **JAAL 1: index + 1 ki jagah i + 1 likha.** test case: digits = "23"
> ```
> index = 0, "abc", i = 0   temp = "a"     ->  solve(1)
> index = 1, "def", i = 0   temp = "ad"    ->  solve(0 + 1) = phir solve(1)
> index = 1, "def", i = 0   temp = "add"   ->  phir solve(1), kabhi khatam nahi
> ```
> Ab `index + 1` se chala:
>
> - "ad" ke baad index kitna hua?
> - Wahan kya hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - index = 2, digits ki size ke barabar.
> - Base case laga, "ad" ans me gaya, wapas.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **JAAL 2: KHAALI DIGITS.**
>
> **Raasta:** test case: digits = "", sahi output []
> ```
> solve(0):  index 0 >= size 0   ->   khaali temp record   ->   ans = [""]
> ```
> [""] nahi, [] chahiye. Kaunsi line chhoot gayi thi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> `if (digits.size() == 0) return {};`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `ans` GLOBAL rakha tha.
>
> **Raasta:** digits = "2" se function do baar bulao.
>
> - Pehli baar ke baad ans me kitne shabd?
> - Doosri baar shuru me ans khaali tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 shabd: a, b, c.
> - Nahi, wahi 3 pade the. Ab 6 ho gaye, galat.
> - `ans` function ke ANDAR banao.
>
> </details>

### ▸ LETTER COMBINATIONS OF A PHONE NUMBER (LC-17)

**SAWAAL**

2 se 9 tak ke digits ki ek string di hai.
Phone keypad pe har digit ke kuch character hote hain (2 = abc, 3 = def ...).
In digits se banne wale saare shabd lautao.
Khaali string pe khaali list.

**Example 1**
```
Input:  digits = "23"
Output: ["ad","ae","af","bd","be","bf","cd","ce","cf"]
Kyun:   2 = abc, 3 = def. Pehla character 2 se, doosra 3 se:
        a -> ad ae af     b -> bd be bf     c -> cd ce cf
        3 x 3 = 9 shabd.
```

**Example 2**
```
Input:  digits = ""
Output: []
Kyun:   koi digit nahi, to koi shabd nahi: khaali list.
```

**Example 3**
```
Input:  digits = "2"
Output: ["a","b","c"]
Kyun:   sirf 2 = abc, har character ek shabd.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (har digit se uska ek character, order se jodo)
>
> ```
> digits = "23"       keypad:  2 = "abc"   3 = "def"
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 9:  ad  ae  af  bd  be  bf  cd  ce  cf
> ```
>
> **▸ CODE KI TARAH CHAL** (ped bana: upar teer = index, kaunsa DIGIT; neeche teer = i, us digit ka kaunsa CHARACTER)
>
> ```
> KADAM 1     index = 0
>                  ↓
>     digits:     "2   3"
>     str = "abc",  i:  a   b   c          temp = ""
>                      /    |    \
>                   "a"    "b"    "c"       (har character ek daal)
>                    |
>              "a" ke neeche:  solve(index + 1)
>
> KADAM 2     index = 1
>                      ↓
>     digits:     "2   3"
>     str = "def",  i:  d   e   f          temp = "a"
>                      /    |    \
>                   "ad"   "ae"   "af"
>
> KADAM 3     index = 2  =  digits ki LENGTH (digit '2' nahi, ginti)
>                   ->  "ad" ans me.  phir pop, "ae", "af" ...
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye sawaal copy pe likh:
> 1. "a" pakad liya. Agla character "abc" ka b se aana chahiye, ya '3' ke "def" se?
> 2. Neeche jaate waqt `solve(i + 1)` ya `solve(index + 1)`? Kyun?
> 3. digits = "" ho to solve(index 0) pe index 0 = length 0, seedha record "" -> ans `[""]`. Sawaal kya maangta hai, khaali digits ka kya alag karoge?
> 4. ans kahan banaoge ki function do baar bulaane pe pichhla jawab na jude?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **i = isi digit ke character** (for loop, "abc" ke andar ghoomta). **index = agla DIGIT.** `i + 1` = isi "abc" ka agla = GALAT; `index + 1` = agla digit '3'.
> - **har call:** `string str = mp[digits[index]]`, har character ki ek daal: push -> `solve(index + 1)` -> pop.
> - **base `index >= digits.size()`** -> record.
> - **`digits` khaali -> khaali list** pehle hi lautao; **`ans` function ke andar** banao (global nahi).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `ans` GLOBAL rakha (do baar bulaane pe pichhle jud jaate) · `digits == ""` pe `[""]` (khaali list chahiye)
>
> </details>

**CODE**
```cpp
void solve(int index, string &temp, unordered_map<char, string> &mp, vector<string> &ans,
           string &digits) {
    if (index >= digits.size()) {           // saare digit ho gaye
        ans.push_back(temp);
        return;
    }
    string str = mp[digits[index]];         // is digit ke character
    for (int i = 0; i < str.size(); i++) {  // har character ek alag branch
        temp.push_back(str[i]);             // choose
        solve(index + 1, temp, mp, ans, digits);   // explore (agla digit)
        temp.pop_back();                    // un-choose: agle character se pehle path saaf
    }
}

vector<string> letterCombinations(string digits) {
    if (digits.size() == 0)
        return {};                          // ★ EDGE: "" -> khaali LIST, [""] nahi
    unordered_map<char, string> mp;         // key = char ('2'): digits[index] char hai -> seedha chalta
    mp['2'] = "abc";  mp['3'] = "def";  mp['4'] = "ghi";  mp['5'] = "jkl";
    mp['6'] = "mno";  mp['7'] = "pqrs"; mp['8'] = "tuv";  mp['9'] = "wxyz";
    vector<string> ans;  // ★ ans GLOBAL mat rakho: function do baar bula to pichhle jawab
    string temp = "";                       //   bhi jud jaate ("2" pe 3 ki jagah 12)
    solve(0, temp, mp, ans, digits);
    return ans;
}
```

**Milte-julte (mann ho to):** LC-784 Letter Case Permutation
