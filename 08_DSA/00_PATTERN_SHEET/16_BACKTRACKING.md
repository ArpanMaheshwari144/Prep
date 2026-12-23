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
> Tera nikala: for-loop me index bahar jaane ki fikr nahi, `i < n` har baar khud check karta, alag base case nahi.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `temp.pop_back()` EXCLUDE call ke baad / bhool gaya (exclude me chipka rehta) · `temp` helper ke andar banaya (har call naya kaagaz)
>
> `[1,2,3]` ka for-loop ped: "index bhi peeche ja rahi hai, 2 se 1?" Nahi: har call ka apna `i` hai. 3 nikla to us call ka `i` 2 hi raha, `i++` se loop khatam; phir 2 nikla, upar wali call ka `i` 1 tha, `i++` -> 2 -> 3 aaya = `[1,3]`.
>
> Jo line chhooti thi: har nayi call ki PEHLI line = `ans.push_back(temp)` (record). "Pop back isliye ki recursion ne jitna tha sab kar liya."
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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (nums copy pe likh, phir har line ke neeche wala temp / i / index chala; atka tabhi neeche CODE khol)
>
> ```
> index :  0   1   2
> nums  :  1   2   3          8 subset:  []  [1]  [2]  [3]  [1,2]  [1,3]  [2,3]  [1,2,3]
>
> ans, temp khaali            temp = EK hi kaagaz, sab calls usi pe likhte-mitaate
>                             BAHAR banao, by-ref     <- YAHAN FISLA THA (helper ke andar banaya)
>
> pehli call: solve(nums, ans, 0, temp)
>         0 = index           loop kahan se shuru
>
>
> STEP 1: ans.push_back(temp);                         har call ki PEHLI line
>                                                      <- YAHAN FISLA THA (chhoot gayi thi)
>         solve(0) aayi       [ ]    record            khaali bhi ek subset
>         solve(1) aayi       [1]    record            [1] khud ek jawab, aage jaane se pehle likho
>
>         alag base case nahi                          index == n pe loop chalta hi nahi
>
>
> STEP 2: for (int i = index; i < nums.size(); i++)
>         index se kyun: [2] ke neeche 1 dobara nahi, [2,1] wahi [1,2] hai
>
>     1 wali call ke andar dekh:                       temp          i    index
>                                                      [1]           1    1
>
>     temp.push_back(nums[i]);                         CHOOSE
>         2 daala                                      [1, 2]        1    1
>
>     solve(nums, ans, i + 1, temp);                   EXPLORE, i + 1 kyun: 2 le liya, ab uske aage se
>         solve(2) aayi, record                        [1, 2]        2    2
>         3 daala, solve(3) me record                  [1, 2, 3]     2    2
>         3 nikla, i++ se loop khatam                  [1, 2]        3    2
>
>     temp.pop_back();                                 UN-CHOOSE     <- YAHAN FISLA THA (bhool gaya)
>         1 wali call me wapas, 2 nikla                [1]           1    1
>                                                      i wahin KHADA mila, peeche nahi jaata
>
>     i++                                              usi call ka agla number
>         3 daala                                      [1, 3]        2    1      yahan [1,3] bana
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **har call me record kyun:** saare subsets chahiye, to har adhoora temp bhi khud ek jawab hai.
> - **loop `index` se kyun:** order matter nahi karta. Sirf aage wale lo, to dohra banta hi nahi.
> - **pop kyun:** kaagaz ek hi hai. Agla number usi jagah baithega jahan pichhla tha.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche ke chhe bhai me. Sab me push -> solve -> pop wahi, bas ye badla:
> ```
> COMBINATIONS (LC-77)
>     sawaal       1 se n me se k number chuno, saare tareeke
>     kyun wahi    order matter nahi, sirf aage wale lo
>     badla 1      record sirf jab temp.size() == k, phir return      (har call me nahi)
>     badla 2      loop  i <= n  tak, push me number khud i           (nums hai hi nahi)
>     badla 3      pehli call 1 se, 0 se nahi
>
> COMBINATION SUM (LC-39)
>     sawaal       jod = target, ek number kitni bhi baar
>     kyun wahi    order matter nahi, sirf aage wale lo
>     badla 1      target < 0 pe return, target == 0 pe record + return
>     badla 2      solve(i + 1)  ki jagah  solve(i), target me se number ghata ke   (dobara le sakte)
>
> COMBINATION SUM II (LC-40)
>     sawaal       jod = target, dohraaye number, har index ek hi baar
>     kyun wahi    Combination Sum hi, par agli call phir i + 1
>     badla        pehle sort, loop me  i != index && candidates[i] == candidates[i - 1]  ->  continue
>
> SUBSETS II (LC-90)
>     sawaal       saare ALAG subsets, par nums me dohraaye number
>     kyun wahi    Subsets hi, har call me record
>     badla        pehle sort, loop me  i != index && nums[i] == nums[i - 1]  ->  continue
>
> PERMUTATIONS (LC-46)
>     sawaal       saare order, [1,2] aur [2,1] alag
>     kyun wahi    push -> solve -> pop wahi
>     badla 1      record sirf jab temp.size() == nums.size(), phir return
>     badla 2      loop har baar 0 se, index hai hi nahi
>     badla 3      used[]: le chuke to continue. Lete waqt true, wapas aate waqt false
>
> PALINDROME PARTITIONING (LC-131)
>     sawaal       string ko tukdon me kaato, har tukda palindrome
>     kyun wahi    loop index se, agli call i + 1 se
>     badla 1      number ki jagah TUKDA:  s.substr(index, i - index + 1)
>     badla 2      push se pehle jaanch:   isPalindrome(s, index, i)
>     badla 3      record sirf jab index >= s.size(), phir return
> ```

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `i < n` (n khud chhoot jaata) · caller `solve(n, k, ans, 0, temp)` (numbers 1..n hain)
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

<details><summary>TASVEER (combinations e.g.) (dry run ke baad khol)</summary>

```
1 -> 2, 3, 4      [1,2] [1,3] [1,4]
2 -> 3, 4         [2,3] [2,4]
3 -> 4            [3,4]
4 -> aage koi nahi
Sirf aage wala chuna, isliye [2,1] kabhi nahi banta -> 3 + 2 + 1 = 6
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SUBSETS ka bhai.
- Subsets me har node pe record kiya tha. Yahan har node record karoge, ya kisi khaas node pe?
- copy pe n = 3, k = 2 chala: subsets wala ped banao (numbers 1, 2, 3). kaun se node jawab hain, kaun se nahi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SUBSETS hi copy kar, bas teen jagah badla
>
> ```
> n = 4, k = 2       numbers:  1   2   3   4         (Subsets + sirf k size wale)
> 6 jawab:  [1,2]  [1,3]  [1,4]  [2,3]  [2,4]  [3,4]
>
>
> pehli call: solve(n, k, ans, 1, temp)
>         1 = index           numbers 1 se shuru       <- YAHAN FISLA THA (0 likha tha)
>
>
> STEP 1: temp.size() == k    ->  ans.push_back(temp);
>                                 return;              Subsets me HAR call record thi
>         [1]                     size 1               abhi nahi, aage jao
>         [1, 2]                  size 2 = k           record, return
>
>
> STEP 2: for (int i = index; i <= n; i++)             <= kyun: 4 khud bhi number hai
>                                                      <- YAHAN FISLA THA (i < n likha tha)
>
>     temp.push_back(i);                               nums hai hi nahi, number khud i
>
>     solve(n, k, ans, i + 1, temp);  aur  temp.pop_back();       Subsets wale hi
>
>                                                      temp          i    index
>         2 wali call me 3 daala, size 2, record       [2, 3]        3    3
>                                                      index 3 se shuru, isliye [2,1] nahi banta
> ```

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> recurse me `i + 1` (2 dobara nahi, [2,2,3] chhoota) · `target < 0` prune neeche (bekaar deep)
>
> - 25-Sep grill (canteen kahani): Coin Change bola. Sawaal saare combination ki LIST maang raha = backtracking. "Kitne tareeke" / "kam se kam kitne" = DP. [2,3,6,7], target 7 -> [[2,2,3],[7]].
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

<details><summary>TASVEER (combination sum e.g.) (dry run ke baad khol)</summary>

```
7 = 2 + 2 + 3        lo
7 = 7                lo
2 + 2 + 2 = 6, +2 = 8 -> 7 se bada, ruko
6 + ? = 7 ke liye 1 chahiye, hai hi nahi
[2,3,2], [3,2,2] = wahi [2,2,3] -> ek hi baar. Jawab = 2 combination.
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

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
> Jawab upar "TU YAHAN FISLA THA" wale dabbe me.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SUBSETS hi copy kar, bas do jagah badla: record kab, agli call me kya
>
> ```
> index      :  0   1   2   3                    (number kitni bhi baar le sakte,
> candidates :  2   3   6   7        target = 7   order badla to naya nahi)
>                                    2 jawab:  [2, 2, 3]   [7]
>
> pehli call: solve2(candidates, target, ans, 0, temp)
>         target = 7          kitna jod abhi BACHA, har number pe ghatega
>         0      = index      loop kahan se shuru
>
>
> STEP 1: kab rukna                                    temp            target
>
>     target < 0        ->  return;
>         2, 2, 2, 2 uthaye                            [2, 2, 2, 2]    -1        minus, ruko
>         sabse upar kyun: neeche rakha to bekaar deep jaata     <- YAHAN FISLA THA
>
>     target == 0       ->  ans.push_back(temp);
>                           return;
>         2, 2, 3 uthaye                               [2, 2, 3]       0         record
>
>
> STEP 2: for (int i = index; i < candidates.size(); i++)
>         index se kyun: [3] ke neeche 2 nahi aata, isliye [3,2,2] jaisa dohra nahi banta
>
>     temp.push_back(candidates[i]);                   temp            target    i    index
>         2 daala                                      [2]             5         0    0
>
>     solve2(candidates, target - candidates[i], ans, i, temp);
>         i kyun, i + 1 nahi: 2 dobara le sakte        <- YAHAN FISLA THA (i + 1 se [2,2,3] chhoota)
>         agli call index 0 se, phir 2 daala           [2, 2]          3         0    0
>
>     temp.pop_back();                                 Subsets wala hi
>
> candidates positive, isliye target ghatta hi hai, kabhi infinite nahi
> ```

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar SUBSETS me, aur neeche wale COMBINATION SUM II (LC-40) me.
> ```
> COMBINATION SUM II (LC-40)
> sawaal       jod = target hi, bas dohraaye number hain aur har index ek hi baar
> kyun wahi    target ghatao, minus pe ruko, 0 pe record
> badla 1      pehli call se pehle sort
> badla 2      loop me push se pehle  i != index && candidates[i] == candidates[i - 1]  ->  continue
> badla 3      agli call me  i  ki jagah  i + 1
> ```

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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar COMBINATION SUM ka bhai.
- Combination Sum me number kitni bhi baar le sakte the, aur sab number alag the. Yahan dono baatein badli: kya-kya badlega?
- copy pe [1,1,2], target = 3 chala: combination sum wala code lagao, [1,2] kitni baar bana? dohra kaise rokoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala COMBINATION SUM hi copy kar, bas teen jagah badla
>
> ```
> index      :  0   1   2   3   4   5   6        (har INDEX ek combination me ek hi baar,
> candidates : 10   1   2   7   6   1   5         same combination do baar nahi)
> target = 8          4 jawab:  [1, 1, 6]   [1, 2, 5]   [1, 7]   [2, 6]
>
>
> pehli call se PEHLE:  sort(begin(candidates), end(candidates));
>
>         index      :  0   1   2   3   4   5   6
>         candidates :  1   1   2   5   6   7  10
>
>         Sort se same number paas-paas aa jaate hain, tabhi [i] == [i - 1] unhe pakadta hai.
>         bina sort:   index 1 ka 1, index 3 ka 7  =  [1, 7]
>                      index 3 ka 7, index 5 ka 1  =  [7, 1]     wahi combination dobara
>
>
> STEP 1: target < 0 return, target == 0 record + return          Combination Sum wala hi
>
>
> STEP 2: loop index se, push se PEHLE ek jaanch
>
>     if (i != index && candidates[i] == candidates[i - 1])
>         continue;                                    temp            target    i    index
>
>         pehli call, i = 1 ka 1                       [ ]             8         1    0     SKIP
>             isi call me pichhla chakkar bhi 1 tha, lo to [1, 7] dobara
>
>         [1] wali call, i = 1 ka 1                    [1, 1]          6         1    1     LO
>             i == index, call ka PEHLA chakkar, kabhi skip nahi
>             i > 0 likha to ye bhi kat jaata, [1, 1, 6] gum
>
>     push aur pop wahi, bas agli call me i ki jagah i + 1:
>
>     solve(candidates, target - candidates[i], ans, i + 1, temp);
>         i + 1 kyun: har index ek hi baar
>         [1, 1] wali call index 2 se, 6 daala         [1, 1, 6]       0         4    2     record
> ```

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> loop ke andar `temp.push_back(nums[index])` (har chakkar wahi pehla number)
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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SUBSETS aur COMBINATION SUM II ka bhai.
- Subsets me sab number alag the. Yahan [1,2,2] pe subsets wala code chalao to kaunse subset do baar aate?
- copy pe [2,2] chala: Combination Sum II wala dohra rokne ka tareeka yahan lagao, [2,2] bachta ya kat jaata?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SUBSETS hi copy kar, bas do jagah badla
>
> ```
> index :  0   1   2          (sorted hai, dono 2 alag index pe)
> nums  :  1   2   2          6 jawab:  []   [1]   [1, 2]   [1, 2, 2]   [2]   [2, 2]
>
>
> pehli call se PEHLE:  sort(begin(nums), end(nums));
>         Sort se same number paas-paas aa jaate hain, tabhi [i] == [i - 1] unhe pakadta hai.
>
>
> STEP 1: ans.push_back(temp);                         Subsets wala hi, HAR call me record
>
>
> STEP 2: loop index se, push se PEHLE ek jaanch
>
>     if (i != index && nums[i] == nums[i - 1])
>         continue;                                    temp          i    index
>
>         [1] wali call, i = 1 ka 2                    [1, 2]        1    1     LO, pehla chakkar
>
>         [1] wali call, i = 2 ka 2                    [1]           2    1     SKIP, doosra chakkar
>             pichhle chakkar me bhi 2 tha, lo to [1, 2] dobara
>
>         [2] wali call, i = 2 ka 2                    [2, 2]        2    2     LO, pehla chakkar
>             i == index, call ka pehla number kabhi skip nahi
>
>         pehli call, i = 2 ka 2                       [ ]           2    0     SKIP, teesra chakkar
>             pichhle chakkar me bhi 2 tha, lo to [2] dobara
>
>     temp.push_back(nums[i]);                         <- YAHAN FISLA THA (nums[index] likha tha)
>         pehli call, i = 1, 2 daala                   [2]           1    0
>             (isi ke baad upar wali "[2] wali call" chali)
>             nums[index] = nums[0] = 1, har chakkar wahi 1, [2] kabhi nahi banta
>
>     solve(nums, ans, i + 1, temp);  aur  temp.pop_back();       Subsets wale hi
> ```

> [!IMPORTANT]
> **i aur index ALAG (debugger se dekha):**
> ```
>   index = us CALL ka shuru, poori call me wahi rehta (upar se aaya)
>   i     = for loop ka apna variable, LOCAL, har chakkar pe badalta (index se shuru)
>
>   pop ke baad wapas usi call me aaye -> uska index wahi, uska i wahi jahan chhoda tha -> phir i++
>   index == n -> for loop chalta hi nahi (i < n jhootha) -> call bahar -> peeche wali call me pop
> ```
> // for loop wale form me recurse `i + 1` (jo number abhi liya uske aage se). `index + 1` tab, jab for loop nahi (include / exclude form), ya loop kisi AUR cheez pe ho (Letter Combinations: i = akshar, index = digit).
> // dupe check `i != index` isliye: loop khud i badha raha, index ko nahi chhoona; us call ka pehla number (i == index) kabhi skip nahi.
> // `i != index` (ab dono me, motu bhai 22-Dec) aur purana `i > index` = EK HI cheez: i hamesha index se shuru hota, kabhi chhota nahi, to "barabar nahi" = "bada". Jo yaad aaye wo likho.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> un-choose me sirf `temp.pop_back()` (`used` true hi reh gaya, aage band)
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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SUBSETS ka bhai.
- Subsets me [1,2] aur [2,1] ek hi gine. Yahan dono alag hain: to har jagah pe kaun-kaun se number aa sakte?
- copy pe [1,2] pe subsets wala loop (index se aage) chala: [2,1] bana? pehli jagah 2 rakha to doosri jagah kaun bacha, ye kaise pata chalega?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SUBSETS hi copy kar, bas teen jagah badla: record kab, loop 0 se, used[]
>
> ```
> index :  0   1   2          (order badla = naya jawab: [1,2,3] aur [2,1,3] alag)
> nums  :  1   2   3          6 jawab:  [1,2,3]  [1,3,2]  [2,1,3]  [2,3,1]  [3,1,2]  [3,2,1]
>
> used = nums.size() saare false       used[i] = nums[i] le chuke?
> temp aur used BAHAR banao, by-ref
>
> pehli call: solve(nums, temp, used, ans)             index hai hi nahi
>
>
> STEP 1: temp.size() == nums.size()    ->  ans.push_back(temp);
>                                           return;
>         [1, 2]                  size 2               abhi nahi, aage jao
>         [1, 2, 3]               size 3               record, return
>
>
> STEP 2: for (int i = 0; i < nums.size(); i++)        har baar 0 se, index se nahi
>         0 se kyun: [2] ke baad peeche wala 1 bhi aa sakta, [2,1,3]
>
>     [1] wali call ke andar dekh:                     temp          used       i
>
>     if (used[i])
>         continue;
>         1 le chuke, chhodo                           [1]           T F F      0
>
>     temp.push_back(nums[i]);
>     used[i] = true;                                  lete waqt DO kaam
>         2 daala                                      [1, 2]        T T F      1
>
>     solve(nums, temp, used, ans);                    i + 1 nahi bheja, loop phir 0 se chalega
>
>     temp.pop_back();
>     used[i] = false;                                 wapas bhi DONO   <- YAHAN FISLA THA (ye line)
>         [1] wali call me wapas, 2 nikla              [1]           T F F      1
>                                                      used[1] F hua, tabhi [1, 3, 2] ban paya
> ```

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - $\color{red}{\textbf{Galti:}}$ backtrack ke baad `i` ko PEECHE le jaana socha -> **Sahi:** us call ka `i` wahin khada milta, bas `i++` (peeche jaane ki koi line hi nahi). **Kyun:** `i` us call ka LOCAL hai; pop ke baad wapas usi call me, wahi `i`. (12-Dec, video me dekh ke pakda; 30-Nov subsets me bhi yahi)
> - $\color{red}{\textbf{Galti:}}$ `s.substr(index, index - i + 1)` -> **Sahi:** `s.substr(index, i - index + 1)`. **Kyun:** doosra hissa LENGTH hai, aur `i` aage hota hai. Galat wale pe ginti sahi aayi par "bb" wala tukda KHAALI string ban gaya (`"bb"` -> `[["b","b"], [""]]`, sahi `[["b","b"], ["bb"]]`). (12-Dec)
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
> <details><summary><b>BOARD PE DRY RUN: s = "aab"</b> (left me curr, right ke kone me i aur index)</summary>
>
> ```
> curr           kya hua                                  i    index
> -----------------------------------------------------------------
> [ ]            solve(0) shuru                           0      0
> [a]            pehla a push_back hua
>
> [a]            solve(1) call gayi                       1      1
> [a, a]         doosra a push_back hua
>
> [a, a]         solve(2) call gayi                       2      2
> [a, a, b]      b push_back hua
>
> [a, a, b]      solve(3) call gayi                       -      3
>                string khatam, ans me gaya [a, a, b]
>
> ------------   ab recursion WAPAS   -----------------------------
>
> [a, a, b]      solve(2) pe wapas aaye                   2      2
> [a, a]         b pop_back hua
>                i++   loop khatam                        3      2
>
> [a, a]         solve(1) pe wapas aaye                   1      1
> [a]            doosra a pop_back hua
>                i++   length = 2 - 1 + 1 = 2             2      1
>                      "ab" palindrome nahi
>                i++   loop khatam                        3      1
>
> [a]            solve(0) pe wapas aaye                   0      0
> [ ]            pehla a pop_back hua
>                i++   length = 1 - 0 + 1 = 2             1      0
>                      "aa" palindrome haan
> [aa]           aa push_back hua
>
> ------------   phir se AAGE   -----------------------------------
>
> [aa]           solve(2) call gayi                       2      2
> [aa, b]        b push_back hua
>
> [aa, b]        solve(3) call gayi                       -      3
>                string khatam, ans me gaya [aa, b]
>
> ------------   phir WAPAS   -------------------------------------
>
> [aa, b]        solve(2) pe wapas aaye                   2      2
> [aa]           b pop_back hua
>                i++   loop khatam                        3      2
>
> [aa]           solve(0) pe wapas aaye                   1      0
> [ ]            aa pop_back hua
>                i++   length = 2 - 0 + 1 = 3             2      0
>                      "aab" palindrome nahi
>                i++   loop khatam                        3      0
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
> - **Jo number `solve( )` me gaya, wahi `index` bana, aur `i` bhi wahin se shuru** (Arpan). `solve(2)` -> 2, 2.
> - `solve(...)` ke theek baad wali line `pop_back()` hai, use mat bhool.
> - **Jis call ne daala, wahi nikaalti hai.**
> - Har call ka apna `index` aur apna `i`. Wapas aaye to dono wahin mile jahan chhode the.
> - Phir `index` khada rehta, sirf `i++`. Isliye length 1 se 2 hui.
>
> </details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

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
> **▸ COPY + TEMPLATE** = upar wala SUBSETS hi, bas number ki jagah TUKDA (s copy pe likh, phir har line ke neeche wala chala; atka tabhi neeche CODE khol)
>
> ```
> index :  0   1   2                              (har tukda palindrome ho)
> s     :  a   a   b                              2 jawab:  [a, a, b]   [aa, b]
>
>
> isPalindrome(s, l, r)                           helper: tukda l se r tak
>
>     jab tak l <= r
>         s[l] != s[r]      ->  return false;
>         l++;
>         r--;
>     return true;
>         "aa"   a aur a same       true
>         "ab"   a aur b alag       false
>
>
> pehli call: solve(s, 0, curr, ans)
>         0 = index         tukde ka PEHLA akshar
>
>
> STEP 1: kab rukna
>
>     index >= s.size()     ->  ans.push_back(curr);
>                               return;
>         solve(3)              poori string kat gayi, [a, a, b] record
>                               Subsets me har call record thi, yahan sirf poori katne pe
>
>
> STEP 2: for (int i = index; i < s.size(); i++)       i = tukde ka AAKHRI akshar
>         index se kyun: jo kat gaya wo dobara nahi lana
>
>     isPalindrome(s, index, i) sach ho TABHI ye teen line, warna seedha i++
>
>     solve(0) ke andar dekh, "aa" wala tukda:         curr          i    index
>                                                      [ ]           1    0
>
>     curr.push_back(s.substr(index, i - index + 1));
>         aa daala                                     [aa]          1    0
>         length = 1 - 0 + 1 = 2                       + 1 kyun: index aur i DONO akshar gine
>                                                      <- YAHAN FISLA THA (index - i + 1 likha tha)
>
>     solve(s, i + 1, curr, ans);                      i + 1 kyun: tukda i pe khatam, agla uske baad
>                                                      index + 1 = 1 bheja to "a" dobara aa jaata
>         solve(2) aayi, b daala, solve(3) me record   [aa, b]       2    2
>         b nikla                                      [aa]          2    2
>
>     curr.pop_back();
>         solve(0) me wapas, aa nikla                  [ ]           1    0
>                                                      i wahin KHADA mila, phir bas i++
>                                                      <- YAHAN FISLA THA (i ko peeche le jaana socha)
>     i++
>         "aab" palindrome nahi, kuch nahi daala       [ ]           2    0
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **loop kyun:** pehla tukda "a" ho, "aa" ho ya "aab", pehle se nahi pata. Isliye `i` se har length try karo.
> - **jaanch push se pehle kyun:** ek bhi tukda palindrome nahi to wo poora raasta bekaar.
> - **`solve(i + 1)` kyun:** ek tukda kat gaya, bachi string pe wahi sawaal dobara.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar SUBSETS me. Iske neeche koi bhai nahi, parivaar yahin khatam.

**Milte-julte (mann ho to):** LC-93 Restore IP Addresses



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: SUBSETS  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): GRID PATH (element choose / skip nahi, grid pe raasta: mark -> recurse -> un-mark) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: grid pe raasta. MARK -> 4 taraf -> UN-MARK (wapas aate hi).**
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> loop me `if (solve(...) == false) return false;` (baaki start chhoote) · `exist()` ke end me `return true` (Z bhi "mila") · `vis[i][j] = false` (un-mark) nahi (cell band reh jaata)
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
> **▸ COPY + TEMPLATE** (board copy pe likh, phir har STEP ke neeche wala cell chala; atka tabhi neeche CODE khol)
>
> ```
> word = "ABCCED"          paas wale cell: upar, neeche, left, right; ek raaste me ek cell ek baar
>
>       c0 c1 c2 c3
>  r0 [ A  B  C  E ]
>  r1 [ S  F  C  S ]       true  ->  A (0,0) -> B (0,1) -> C (0,2)
>  r2 [ A  D  E  E ]                 -> C (1,2) -> E (2,2) -> D (2,1)
>
> m = row, n = col
> vis = m x n saare false             is raaste me kaunse cell le chuke
>
> pehli call: solve(board, word, 0, i, j, m, n, vis)
>         0    = index      word ka kaunsa character dhoondh rahe
>         i, j = cell       jahan board[i][j] == word[0]
>
>
> STEP 1: kab false                bahar wali jaanch PEHLE, warna board[i][j] hi bahar
>
>     board ke bahar  ||  vis[i][j]  ||  board[i][j] != word[index]      ->  return false;
>         (1,0) S           word[1] = B chahiye     alag character
>         (3,2)             E ke neeche             board ke bahar
>         (1,2) C           E ke upar               vis, isi raaste me le chuke
>
>     board ke bahar = i < 0  ||  i >= m  ||  j < 0  ||  j >= n
>
>
> STEP 2: vis[i][j] = true;                         MARK: is raaste me ye cell dobara na aaye
>         index++;
>         (0,0) A           index 0 se 1
>         (2,1) D           index 5 se 6
>
>
> STEP 3: chaaron taraf solve, || se jode           koi EK true  ->  return true;
>
>         neeche (i + 1, j)  ||  right (i, j + 1)  ||  upar (i - 1, j)  ||  left (i, j - 1)
>         (0,0) A           neeche S false, right B true, baaki do call gayi hi nahi
>         (2,1) D           chaaron taraf false, neeche STEP 4 pe jao
>
>
> STEP 4: vis[i][j] = false;                        UN-MARK, wapas aate hi     <- YAHAN FISLA THA
>         row B A A, word "AAB":  beech wale A ka raasta fail hua
>         mark chhoda to aakhri A se chalte waqt beech wala A nahi le paate
>
>
> STEP 5: return index == word.size();              aakhri character bhi mil gaya?
>         (2,1) D           index 6 = length 6      true, upar tak yahi jaata
>
>
> STEP 6: exist(board, word): har cell (i, j) pe loop
>
>     board[i][j] == word[0]  &&  solve(...) == true    ->  return true;      KOI EK start mila = bas
>         (0,0) A           mil gaya, true
>
>         fail pe loop JAARI, yahan return false nahi         <- YAHAN FISLA THA
>         board CAA / AAA / BCD, word "AAB":  (0,1) wala A fail,
>         par (1,1) -> (1,0) -> (2,0) bacha tha
>
>     loop ke BAAD   ->  return false;               saare start dekh liye, "Z" jaisa word ho hi nahi
>                                                    <- YAHAN FISLA THA (return true likha tha)
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **chaar call kyun:** agla character kis taraf hai, pehle se nahi pata. Chaaron dekho, ek mila to bas.
> - **un-mark kyun:** ek raaste me band cell doosre raaste me kaam aa sakta.
> - **bahar loop kyun:** word kisi bhi cell se shuru ho sakta.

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

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-212 Word Search II · LC-1219 Path with Maximum Gold



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): GENERATE PARENTHESES, do alag if (open / close) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: har level pe do hi choice, `(` (open < n) aur `)` (close < open), dono alag `if`.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `else if` likha (doosri daal kati) · dono branch pe `return solve(...)` (pehle return pe function khatam)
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
> **▸ COPY + TEMPLATE** (n copy pe likh, phir har STEP ke neeche wala path chala; atka tabhi neeche CODE khol)
>
> ```
> n = 2      do jodi bracket: 2 '(' aur 2 ')'          2 jawab:  "(())"   "()()"
> sahi = left se padhte hue band kabhi khule se zyada nahi, ant me sab band
>
> pehli call: solve(0, 0, "", ans, n)
>         0  = open         kitne '(' lag chuke
>         0  = close        kitne ')' lag chuke
>         "" = path         BY VALUE, path + '(' naya copy, isliye pop nahi chahiye
>
>
> STEP 1: open == n && close == n    ->  ans.push_back(path);
>                                        return;
>                                                      path          open   close
>         saare khule, saare band, record              "(())"        2      2
>
>
> STEP 2: if (open < n)
>             solve(open + 1, close, path + '(', ans, n);
>
>         "" pe    0 < 2 haan                          "("           1      0
>         "(" pe   1 < 2 haan                          "(("          2      0
>         "((" pe  2 < 2 nahi                          2 '(' lag chuke, ab sirf ')' bacha
>
>         solve se pehle return NAHI                   <- YAHAN FISLA THA (return solve(...) likha)
>         return lagaya to STEP 3 tak pahunche hi nahi
>
>
> STEP 3: if (close < open)                            ALAG if   <- YAHAN FISLA THA (else if likha)
>             solve(open, close + 1, path + ')', ans, n);
>
>         "" pe    0 < 0 nahi                          band karne ko kuch khula nahi, ")" galat
>         "((" pe  0 < 2 haan                          "(()"         2      1
>         "(()" pe 1 < 2 haan                          "(())"        2      2      record
>
>         wapas "(" pe, path wahi "(" mila (copy tha)  "("           1      0
>         "(" pe   0 < 1 haan                          "()"          1      1
>             phir '(' laga, phir ')'                  "()()"        2      2      record
>
>         else if hota to "(" pe sirf STEP 2 chalta, "()()" kabhi nahi banta
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **do `if` kyun:** har jagah do hi choice, '(' ya ')'. Dono sach ho sakti, to dono chalni chahiye.
> - **`open < n` kyun:** kul n hi '(' hain.
> - **`close < open` kyun, `close < n` nahi:** jitne khule utne hi band ho sakte. Warna ")(" jaisa ban jaata.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-301 Remove Invalid Parentheses



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): LETTER COMBINATIONS, is DIGIT ke saare character pe for ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: har level = ek DIGIT, for loop us digit ke saare character pe, neeche `index + 1` (agla digit).** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `ans` GLOBAL rakha (do baar bulaane pe pichhle jud jaate) · `digits == ""` pe `[""]` (khaali list chahiye)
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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (digits aur keypad copy pe likh, phir har STEP ke neeche wala chala; atka tabhi neeche CODE khol)
>
> ```
> digits = "23"       keypad:  2 = "abc"   3 = "def"       (har digit se uska ek character, order se)
> 9 jawab:  ad  ae  af  bd  be  bf  cd  ce  cf
>
>
> digits.size() == 0    ->  return {};                 khaali LIST     <- YAHAN FISLA THA
>         chhoda to solve(0) me index 0 = length 0, seedha "" record, ans = [""]
>
> mp = character -> string                             key CHARACTER '2', number 2 nahi
>         mp['2'] = "abc"    mp['3'] = "def"     mp['4'] = "ghi"    mp['5'] = "jkl"
>         mp['6'] = "mno"    mp['7'] = "pqrs"    mp['8'] = "tuv"    mp['9'] = "wxyz"
>
> ans, temp = "" function ke ANDAR                     <- YAHAN FISLA THA (ans global rakha tha)
>         global hota to do baar bulaane pe pichhla jawab jud jaata
>
> pehli call: solve(0, temp, mp, ans, digits)
>         0 = index         kaunsa DIGIT, pehla
>
>
> STEP 1: kab rukna
>
>     index >= digits.size()    ->  ans.push_back(temp);
>                                   return;
>         solve(2)              index 2 = digits ki LENGTH (digit '2' nahi, ginti), "ad" record
>
>
> STEP 2: string str = mp[digits[index]];              IS digit ke character
>         index 0           digits[0] = '2'            str = "abc"
>         index 1           digits[1] = '3'            str = "def"
>
>
> STEP 3: for (int i = 0; i < str.size(); i++)         i = isi digit ka kaunsa CHARACTER
>
>     solve(1) ke andar dekh, "a" pehle se pakda hai:  temp          i    index
>                                                      "a"           0    1
>
>     temp.push_back(str[i]);
>         d daala                                      "ad"          0    1
>
>     solve(index + 1, temp, mp, ans, digits);
>         solve(2) aayi, "ad" record                   "ad"          -    2
>         index + 1 kyun, i + 1 nahi: agla DIGIT chahiye. i + 1 = 0 + 1 = phir solve(1), khatam nahi
>
>     temp.pop_back();
>         solve(1) me wapas, d nikla                   "a"           0    1
>
>     i++
>         e daala                                      "ae"          1    1
> ```
>
> <details open><summary>TASVEER: upar teer = index, kaunsa DIGIT; neeche teer = i, us digit ka kaunsa CHARACTER</summary>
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
> </details>

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **do cheez kyun, `i` aur `index`:** `index` digit pe chalta, `i` us digit ke character pe.
> - **loop 0 se kyun:** har digit ka apna string hai, uske saare character chahiye.
> - **pop kyun:** "ad" ke baad "ae" chahiye. d na nikla to "ade" ban jaata.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-784 Letter Case Permutation
