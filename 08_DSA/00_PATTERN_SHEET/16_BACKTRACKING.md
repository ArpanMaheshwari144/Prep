## PATTERN 16 — BACKTRACKING (choose / explore / un-choose)


> [!IMPORTANT]
> **KAB:** "saare subsets / permutations / combinations", "N-queens", "har combination try karo".

> [!IMPORTANT]
> **BROAD IDEA:** saari possibilities explore -> solution EK-EK step build;
> galat lage -> PEECHE aao (backtrack) -> agla raasta.
>
> **MAZE:** raasta pakdo -> dead-end -> WAPAS last-junction -> doosra try. har element pe CHOICE(s).
>
> **DECISION TREE:** har node = choice-point; har leaf tak ka raasta = ek possible answer.

> [!IMPORTANT]
> **TEMPLATE (3 step):** CHOOSE (path me daalo) -> EXPLORE (aage recurse)
> -> UN-CHOOSE (pop / undo -> agli choice).

### 2 FORMS = SAME cheez, alag likhawat (dono me core: CHOOSE -> EXPLORE -> UN-CHOOSE):

```
   A) INCLUDE / EXCLUDE : 2 call (liya / nahi liya), record BASE (index == n) pe
   B) FOR-LOOP (start)  : loop se har element pe branch, record HAR node pe, alag base nahi
                          (index == n -> loop chalta hi nahi -> khud ruk jaata)
```

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Beech me return: n = 2 jodi bracket. ye do line copy pe likho aur "" se ped chalao:
> ```
>     if (open < n)     return solve(open + 1, close, path + '(', ...);
>     if (close < open) solve(open, close + 1, path + ')', ...);
> ```
> - "(" pe pahunche: pehli line chali aur return hua. doosri line tak kabhi pahunche? ped me kitni string bani, honi kitni thi? ab return wali line function ki sabse aakhri line ho, uske baad kuch chalna bacha tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **GOTCHA 1 — EARLY RETURN 2ND BRANCH MAAR DETA:**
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
> </details>

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - else if: n = 2 jodi bracket, "(" pe khade ho (open 1, close 0). ye code chalao:
> ```
>     if (open < n)          solve(... '(' ...);
>     else if (close < open) solve(... ')' ...);
> ```
> - dono shart sach hain: if / if se kitni daal nikalti, else if se kitni? kitni string bani? ab sirf ek cheez dhoondhni ho (word grid me hai ya nahi), wahan else if se kuch chhoota? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **GOTCHA 2 — `else if` MAT LAGAO (dono branch ALAG if):**
> ```
>     if (cond1) solve(...);                  // sahi: dono chalti
>     if (cond2) solve(...);
> ```
> // else if = "ek mil gaya, bas" -> cond1 sach to cond2 KABHI nahi. backtracking = HAR combination banana.
>
> // dhoondhne wale code me else if theek (ek jawab). BANANE wale code me GALAT (saare jawab).
>
> </details>

> [!IMPORTANT]
> **KAB:** "SAARE" subsets / permutations / combinations · grid me word dhoondho · N-queens

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Grid me wapas aate cell ka kya: board ek row B A A, word "AAB" likho, neeche vis F F F. beech wale A se chalo, cell pe pahunchte hi vis T, aage dekho. raasta fail hua, wapas aaye par vis T hi chhoda. ab aakhri A se chalo: beech wale A pe ja sakte? AAB mila? wapas aate kya karna tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ★ DHYAAN: grid: visit mark -> explore -> UNMARK
>
> </details>



<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: SUBSETS  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 7 sawaal EK HI PARIVAAR ke: Subsets -> Combinations -> Combination Sum -> Combination Sum II -> Subsets II -> Permutations -> Palindrome Partitioning.**
> Saancha (tera hi code):
> ```
> (tera nikala: for-loop me index bahar jaane ki fikr nahi, `i < n` har baar khud check karta, alag base case nahi)
>
> subsets       ans.push_back(temp);   for (int i = index; i < nums.size(); i++)
>               { temp.push_back(nums[i]);   solve(nums, ans, i + 1, temp);   temp.pop_back(); }
>
> combinations  for (int i = index; i <= n; i++)   solve(n, k, ans, i + 1, temp);
>               (if (temp.size() == k) pe ans.push_back(temp))
>
> comb sum      if (target == 0) { ans.push_back(temp); return; }   for (int i = index; ...)
>               solve2(candidates, target - candidates[i], ans, i, temp);    <- upar subsets, bas i + 1 ki jagah i (dobara le sakte)
>
> comb sum II   ??? (input me ek hi number do baar aa sakta hai: loop se PEHLE kya karoge?)
>               if (i > index && candidates[i] == candidates[i - 1])  continue;
>               solve(candidates, target - candidates[i], ans, i + 1, temp);
>
> subsets II    ??? (yahan bhi wahi baat, loop se PEHLE?)
>               ans.push_back(temp);   if (i != index && nums[i] == nums[i - 1])  continue;
>               solve(nums, ans, i + 1, temp);
>
> permutations  for (int i = 0; i < nums.size(); i++)   if (used[i])  continue;
>               used[i] = true;   solve(nums, temp, used, ans);   used[i] = false;
>
> palindrome    if (isPalindrome(s, index, i))
>               { curr.push_back(s.substr(index, i - index + 1));   solve(s, i + 1, curr, ans);
>               curr.pop_back(); }
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ SUBSETS (LC-78)

**SAWAAL** Ek array diya hai (sab number alag). Iske saare subsets (khaali bhi) lautao, kram kuch bhi chalega.

- **e.g.** `[1,2] -> [], [1], [2], [1,2]`
- **kyun:** har element lo ya chhodo -> 2 x 2 = 4 subset
- **aur e.g.** `[0] -> [], [0]` · `[1,2,3] -> [], [1], [2], [3], [1,2], [1,3], [2,3], [1,2,3]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja. Copy pe likh:**
>
> ```
> nums :  1   2   3
> ```
>
> **Aankh se dekh:** 8 subset: `[]  [1]  [2]  [3]  [1,2]  [1,3]  [2,3]  [1,2,3]`.
>
> **Ab code ki tarah ek-ek karke chal (ped bana, har node pe record, ek hi kaagaz pe likhte-mitaate):**
>
> ```
> [ ]                      record
>  └─ +1  [1]              record
>          └─ +2  [1,2]     record
>                  └─ +3  [1,2,3]   record
>                  ... ab [1,3] chahiye
> ```
>
> **Pattern aaya?** Haan -> seedha code likh.
> Nahi -> ye do sawaal copy pe likh:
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
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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

kram:  push 1 -> push 2 -> [1,2] record -> pop 2 -> [1] record
       -> pop 1 -> push 2 -> [2] record -> pop 2 -> [] record
ans = [1,2], [1], [2], []
```

</details>

<details><summary>OLD FORM vs ALT FORM (loop me doosri solve kyun nahi) (dry run ke baad khol)</summary>

```
OLD FORM jaisa hi hai: wahan "chhodo" ke liye doosri solve(i+1) call thi,
yahan wahi kaam i++ karta hai (pop ke baad agla number = pichhla chhoda).
Isliye loop me doosri solve nahi likhte. Dono se wahi 8 subset.
```

</details>

**Milte-julte (mann ho to):** LC-1863 Sum of All Subset XOR Totals · LC-2044 Count Number of Maximum Bitwise-OR Subsets



████████████████████████████████

### ▸ COMBINATIONS (LC-77)

**SAWAAL** Do number n aur k diye hain. 1 se n tak ke numbers me se k number chunne ke saare tareeke lautao. Kram matter nahi karta, [1,2] aur [2,1] ek hi hain.

- **e.g.** `n=4, k=2 -> [1,2],[1,3],[1,4],[2,3],[2,4],[3,4]`
- **kyun:** [2,1] = [1,2] same -> sirf aage wale chuno -> C(4,2) = 6
- **aur e.g.** `n=1, k=1 -> [1]` · `n=3, k=2 -> [1,2],[1,3],[2,3]` · `n=3, k=3 -> [1,2,3]`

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
> **Arpan bhai, sab bhool ja. Copy pe likh:** n = 4, k = 2 (numbers 1, 2, 3, 4)
>
> **Aankh se dekh:** 6: `[1,2]  [1,3]  [1,4]  [2,3]  [2,4]  [3,4]`.
>
> **Ab code ki tarah ek-ek karke chal (subsets wala ped, record sirf jab size = k):**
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
> **Pattern aaya?** Haan -> seedha code likh.
> Nahi -> ye do sawaal copy pe likh:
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
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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
        temp.pop_back();                    // UN-CHOOSE: agla i try karne se pehle path saaf
    }
}
// caller: solve(n, k, ans, 1, temp)  (1 se: numbers 1..n hain, 0 nahi)
// SUBSETS = start-aage, har node · COMBINATIONS = start-aage, size==k · PERM = used[] + loop 0, size==n
```

**Milte-julte (mann ho to):** LC-216 Combination Sum III



████████████████████████████████

### ▸ COMBINATION SUM (LC-39)

**SAWAAL** candidates[] (sab alag, sab positive) aur ek target diya hai. Wo saare alag combination lautao jinka jod target ke barabar ho. Ek number kitni bhi baar le sakte ho.

- **e.g.** `[2,3,6,7], target=7 -> [[2,2,3],[7]]`
- **kyun:** 2+2+3 = 7 (2 dobara liya) · 7 akela = 7
- **aur e.g.** `[2,3,5], target=8 -> [2,2,2,2],[2,3,3],[3,5]` · `[2], target=1 -> []`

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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye likh: candidates = `[2, 3, 6, 7]`, target = 7
>
> **Sawaal:** aise number chuno jinka jod target ho. Ek number kitni bhi baar le sakte. Ek combination ek hi baar: kram badalne se naya nahi.
> Jawab 2 hone chahiye: `[2, 2, 3]` aur `[7]`.
>
> **Chal, saath chalte hain.** Upar wale CODE ka lo / chhodo ped, har call me bacha target t saath chalega.
>
> **index 0 (2), t 7:** 2 lo -> temp [2], t 5. 2 dobara le sakte hain na. Agli call kis index se: wahi 0, ya 1? Agar 1 se gaye to [2, 2, 3] ban paata?
>
> **temp [2, 2], t 3:** 2 phir lo -> t 1, phir 2 -> t -1. Minus me gaya, yahan rukna hai. Ye jaanch sabse upar ho, ya sirf "index aakhir tak" wale `if` ke andar? "Lo" wali call index wahi rakhti hai: andar hoti to ye kab rukti?
>
> **temp [2, 2], t 3:** 2 chhodo -> index 1 (3): 3 lo -> t 0. Baaki (6, 7) chhodte hue index aakhir tak, t 0 -> record [2, 2, 3].
>
> **[7]:** 2, 3, 6 chhodo, 7 lo -> t 0, record.
>
> **Dekha?** Har call pe ek hi sawaal: ye number lo, ya chhod ke agle pe jao. Lene ke baad index badle ya na badle?
> Aur t minus hote hi kahan rokoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> recurse me `i + 1` (2 dobara nahi, [2,2,3] chhoota) · `target < 0` prune neeche (bekaar gehra)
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



████████████████████████████████

### ▸ COMBINATION SUM II (LC-40)

**SAWAAL** candidates[] (dohraaye number ho sakte hain) aur ek target diya hai. Saare ALAG combination lautao jinka jod target ho. Har index ek combination me zyada se zyada EK baar.

- **e.g.** `[10,1,2,7,6,1,5], target=8 -> [1,1,6], [1,2,5], [1,7], [2,6]`
- **kyun:** dono 1 alag index hain, isliye `[1,1,6]` chalega. Par `[1,7]` sirf EK baar (pehle 1 se ho ya doosre 1 se, combination wahi).
- **aur e.g.** `[2,5,2,1,2], target=5 -> [1,2,2], [5]` · `[1,1], target=2 -> [1,1]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar COMBINATION SUM ka bhai.
- Combination Sum me number kitni bhi baar le sakte the, aur sab number alag the. Yahan dono baatein badli: kya-kya badlega?
- copy pe [1,1,2], target = 3 chala: combination sum wala code lagao, [1,2] kitni baar bana? dohra kaise rokoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye likh: candidates = `[10, 1, 2, 7, 6, 1, 5]`, target = 8
>
> **Sawaal:** jod target ho. Yahan number dohraaye ho sakte (do 1 hain); har INDEX ek combination me ek hi baar. Same combination do baar nahi.
> Jawab 4 hone chahiye: `[1, 1, 6]`, `[1, 2, 5]`, `[1, 7]`, `[2, 6]`.
>
> **Chal, saath chalte hain.** Combination Sum wala loop form, par har index ek hi baar, to agli call i + 1 se.
>
> **bina kuch kiye:** index 1 ka 1 + index 3 ka 7 = [1, 7]. Root pe 7 (index 3) se chalo to aage index 5 ka 1: [7, 1]. Ye alag combination hai? Dono 1 paas-paas baithe hote to dohra pakadna aasaan hota? Loop se pehle candidates ka kya karoge?
>
> **ab [1, 1, 2, 5, 6, 7, 10]. root, i = 0:** pehla 1 lo -> [1], t 7, agli call index 1.
>
> **[1] wali call, i = 1:** doosra 1. Lo to [1, 1] -> aage [1, 1, 6]. Ye chahiye.
>
> **wapas root, i = 1:** doosra 1 phir. Lo to [1, 2, 5], [1, 7] dobara banenge, jo i = 0 wale 1 se ban chuke. Upar [1] wali call me isi 1 ko liya, yahan nahi lena: dono me farak kya hai?
>
> **Dekha?** Har chakkar pe ek hi sawaal: ye number isi call me pichhle chakkar jaisa hai? Isi call ka pehla chakkar ho to? Baad wala ho to?
> Shart `i > 0` likhi to [1, 1, 6] bachta?
>
> **Ab code likh, neeche wale code se mila.**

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
        if (i > index && candidates[i] == candidates[i - 1])
            continue;
        temp.push_back(candidates[i]);                               // CHOOSE
        solve(candidates, target - candidates[i], ans, i + 1, temp); // EXPLORE (i + 1 -> ek baar)
        temp.pop_back();                                             // UN-CHOOSE
    }
}

vector<vector<int>> combinationSum2(vector<int> &candidates, int target)
{
    // sort kardo dupe skip aaju baaju ke warna 10, 1, 2, 7, 6, 1, 5 isme 1,2, 6 and 1,2,,6 do baar aaj jayega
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



████████████████████████████████

### ▸ SUBSETS II (LC-90)

**SAWAAL** nums[] (dohraaye number ho sakte hain). Saare ALAG subsets lautao (khaali bhi). Ek hi subset do baar nahi.

- **e.g.** `[1,2,2] -> [], [1], [1,2], [1,2,2], [2], [2,2]`
- **kyun:** dono 2 alag index hain, isliye `[2,2]` chalega. Par `[1,2]` sirf EK baar (pehle 2 se ho ya doosre 2 se, subset wahi).
- **aur e.g.** `[0] -> [], [0]` · `[2,2] -> [], [2], [2,2]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBSETS aur COMBINATION SUM II ka bhai.
- Subsets me sab number alag the. Yahan [1,2,2] pe subsets wala code chalao to kaunse subset do baar aate?
- copy pe [2,2] chala: Combination Sum II wala dohra rokne ka tareeka yahan lagao, [2,2] bachta ya kat jaata?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array likh: `[1, 2, 2]` (sorted hai)
>
> **Sawaal:** saare ALAG subset (khaali bhi). Dono 2 alag index pe hain, par ek hi subset do baar nahi.
> Jawab 6 hone chahiye: `[]`, `[1]`, `[1, 2]`, `[1, 2, 2]`, `[2]`, `[2, 2]`.
>
> **Chal, saath chalte hain.** Subsets wala loop form: HAR call pe temp record, phir aage wale numbers pe daal.
>
> **root (index 0):** record [ ]. i = 0: 1 lo -> call index 1, record [1].
>
> **index 1 wali call:** i = 1: 2 lo -> call index 2, record [1, 2]. Uske andar i = 2: 2 lo -> record [1, 2, 2].
>
> **wapas index 1 wali call, i = 2:** doosra 2. Lo to [1, 2] phir banega. Ye chakkar is call ka pehla nahi, aur pichhla bhi 2: lena hai?
>
> **wapas root, i = 1:** 2 lo -> record [2]. Andar i = 2 (us call ka pehla chakkar): 2 lo -> record [2, 2]. **root, i = 2:** phir 2?
>
> **Dekha?** Har chakkar pe Combination Sum II wala hi sawaal: isi call me pichhle chakkar jaisa number?
> Aur loop ke andar temp me kaun jaata: is chakkar ka number, ya call ka shuru wala?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> loop ke andar `temp.push_back(nums[index])` (har chakkar wahi pehla number)
>
> </details>

<details><summary>i aur index ALAG (debugger se dekha) (dry run ke baad khol)</summary>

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
> // `i != index` (yahan) aur `i > index` (combination sum II) = EK HI cheez: i hamesha index se shuru hota, kabhi chhota nahi, to "barabar nahi" = "bada". Jo yaad aaye wo likho.

</details>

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
        solve(nums, ans, i + 1, temp);                    // EXPLORE (for loop me i + 1)
        temp.pop_back();                                  // UN-CHOOSE, phir isi call ka i++
    }
}

vector<vector<int>> subsetsWithDup(vector<int> &nums)
{
    sort(begin(nums), end(nums));
    vector<vector<int>> ans;
    vector<int> temp;
    solve(nums, ans, 0, temp);
    return ans;
}
```

**Milte-julte (mann ho to):** LC-491 Non-decreasing Subsequences



████████████████████████████████

### ▸ PERMUTATIONS (LC-46)

**SAWAAL** Ek array diya hai (sab number alag). In numbers ko jitne alag-alag kram me laga sakte ho, wo saare kram (permutations) lautao.

- **e.g.** `[1,2,3] -> [1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]`
- **kyun:** pehli jagah 3 choice, doosri 2, teesri 1 -> 3x2x1 = 6
- **aur e.g.** `[0,1] -> [0,1],[1,0]` · `[1] -> [1]`

<details><summary>TASVEER (permutations e.g.) (dry run ke baad khol)</summary>

```
jagah1    jagah2    jagah3
  1   ->    2   ->    3       [1,2,3]
      ->    3   ->    2       [1,3,2]
  2   ->    1   ->    3       [2,1,3]
      ->    3   ->    1       [2,3,1]
  3   ->    1   ->    2       [3,1,2]
      ->    2   ->    1       [3,2,1]
Har jagah pe wahi jo abhi tak nahi liya (peeche wala 1 bhi chalega). Kram badla = naya jawab.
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
> **Arpan bhai, copy nikaal.** Ye array likh: `[1, 2, 3]`
>
> **Sawaal:** saare KRAM (permutation). Kram badla = naya jawab: [1,2,3] aur [2,1,3] alag.
> Jawab 6 hone chahiye: `[1,2,3]`, `[1,3,2]`, `[2,1,3]`, `[2,3,1]`, `[3,1,2]`, `[3,2,1]`.
>
> **Chal, saath chalte hain.** Har jagah pe koi bhi number jo abhi tak nahi liya. used kataar: kaun le chuke.
>
> **pehli jagah:** temp [ ], used [F, F, F]. 1 lo -> temp [1], used [T, F, F].
>
> **doosri jagah:** 1 le chuke, chhodo. 2 lo -> [1, 2], used [T, T, F]. Teesri jagah sirf 3 bacha -> [1, 2, 3], record.
>
> **wapas doosri jagah:** ab 3 lo -> [1, 3]. Teesri jagah 2 lena hai: used[1] abhi kya hai? Wapas aate waqt temp se 2 hataya tha, used me kya kiya?
>
> **aage:** [1, 3, 2] record. Phir pehli jagah 2, phir 3 se.
>
> **Dekha?** Har jagah pe ek hi sawaal: kaun-kaun abhi tak nahi liya. Loop kahan se chalega (peeche wala number bhi aa sakta)?
> Aur wapas aate waqt kitni cheezein undo karni hain?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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



████████████████████████████████

### ▸ PALINDROME PARTITIONING (LC-131)

**SAWAAL** string s ko TUKDON me kaato, har tukda PALINDROME ho. Aise SAARE tareeke lautao (har tareeka = tukdon ki list).

- **e.g.** `"aab" -> [a, a, b], [aa, b]`
- **kyun:** `a`, `a`, `b` teeno palindrome; `aa` bhi palindrome. `aab` / `ab` nahi, isliye un pe kaat nahi.
- **aur e.g.** `"a" -> [a]` · `"aaa" -> [a,a,a], [a,aa], [aa,a], [aaa]` · `"abbab" -> 4 tareeke`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBSETS (for loop wala form) ka bhai.
- Subsets me har chakkar pe ek NUMBER uthaya. Yahan har chakkar pe kya uthaoge, aur uthane se pehle kaunsi jaanch?
- Agli call kahan se shuru hogi: `index + 1` ya `i + 1`?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye string likh, index ke saath:
>
> ```
> index:  0  1  2
> s    :  a  a  b
> ```
>
> **Sawaal:** saare tareeke jisme har tukda palindrome ho. Jawab 2: `[a, a, b]` aur `[aa, b]`.
>
> **Chal, saath chalte hain.** Call index 0 se shuru, loop `i` index se aage badhta, har `i` pe tukda = `index` se `i` tak.
>
> **call index 0, i = 0:** tukda `a`, palindrome. Lo -> call index 1.
>
> **call index 1, i = 1:** tukda `a`. Lo -> call index 2 -> tukda `b` lo -> index 3 = string khatam, ek tareeka mila `[a, a, b]`.
>
> **wapas call index 1:** pop hua. Ab is call ka `i` kahan khada hai? Agla tukda kaunsa banega, aur wo palindrome hai?
>
> **wapas call index 0:** iska `i` ab kahan? Tukda `aa` bana, palindrome. Lo -> agli call kahan se?
>
> **Dekha?** Wapas aane pe us call ka `i` peeche gaya ya wahin se `i++`?
> Aur `index` se `i` tak ka tukda nikaalne me `substr` ko lambai kitni doge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> - **Galti:** backtrack ke baad `i` ko PEECHE le jaana socha -> **Sahi:** us call ka `i` wahin khada milta, bas `i++` (peeche jaane ki koi line hi nahi). **Kyun:** `i` us call ka LOCAL hai; pop ke baad wapas usi call me, wahi `i`. (12-Dec, video me dekh ke pakda; 30-Nov subsets me bhi yahi)
> - **Galti:** `s.substr(index, index - i + 1)` -> **Sahi:** `s.substr(index, i - index + 1)`. **Kyun:** doosra hissa LAMBAI hai, aur `i` aage hota hai. Galat wale pe ginti sahi aayi par lambe tukde KHAALI string ban gaye (`"bb"` -> `["",""]`). (12-Dec)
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
    for (int i = index; i < s.size(); i++)                // tukda = index se i tak, har lambai try
    {
        if (isPalindrome(s, index, i))                    // palindrome hai tabhi kaat
        {
            curr.push_back(s.substr(index, i - index + 1));   // ★ lambai = i - index + 1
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

████████████████████████████████

#### ── AKELA SAWAAL (koi parivaar nahi): GRID PATH (element choose / skip nahi, grid pe raasta: mark -> recurse -> un-mark) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: grid pe raasta, mark -> 4 taraf -> un-mark.**
> Saancha (tera hi code):
> ```
> word search   if (bahar || vis[i][j] || board[i][j] != word[index]) return false;
>               vis[i][j] = true;   index++;
>               if (4 calls || se jude) return true;
>               vis[i][j] = false;                 (BACKTRACK)
>               bahar: har cell pe if (board[i][j] == word[0]) solve(...)
> ```

### ▸ WORD SEARCH (LC-79)

**SAWAAL** Aksharon ki ek grid aur ek word diya hai. Kya grid me paas-paas wale cells (upar, neeche, right, left) se chalte hue ye word ban sakta hai? Ek cell ek hi baar use hoga. true ya false lautao.

- **e.g.** `board ABCE/SFCS/ADEE: "ABCCED" -> true, "ABCB" -> false`
- **kyun:** A,B,C (row 0) -> C neeche -> E neeche -> D left · ABCB me wahi B dobara lagta
- **aur e.g.** `board ABCE/SFCS/ADEE: "SEE" -> true` · `board a: "a" -> true`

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
> **Arpan bhai, copy nikaal.** Ye board bana, word = "ABCCED":
>
> ```
>       c0 c1 c2 c3
>  r0 [ A  B  C  E ]
>  r1 [ S  F  C  S ]
>  r2 [ A  D  E  E ]
> ```
>
> **Sawaal:** board pe paas-paas wale cell (upar, neeche, left, right) pe chalte hue word ke akshar kram se mil jaayein? Ek raaste me ek cell ek hi baar.
> Jawab true hona chahiye: A (0,0) -> B (0,1) -> C (0,2) -> C (1,2) -> E (2,2) -> D (2,1).
>
> **Chal, saath chalte hain.** Har cell pe aate hi mark (is raaste me le liya), phir 4 taraf aage.
>
> **(0,0) A:** word[0], mark. Neeche S nahi, right B haan.
>
> **(0,1) B, (0,2) C, neeche (1,2) C, neeche (2,2) E:** sab mile, sab mark.
>
> **(2,2) se left (2,1) D:** word[5], mark. Index ab 6 = word ki lambai. Aage koi akshar bacha hi nahi, chaaron taraf false. Ye call kya lautaye? Word to poora mil gaya.
>
> **board CAA / AAA / BCD, word "AAB":** bahar ka loop pehle (0,1) wala A try karta, wo fail. Loop yahin false lauta de? (1,1) -> (1,0) -> (2,0) = A A B bacha tha. Aur jo word board me hai hi nahi ("Z"), loop ke ant me kya lautaoge?
>
> **row B A A, word "AAB":** beech wale A se gaya raasta fail, cells marked hi chhod diye. Ab aakhri A se chalte waqt beech wala A le paate?
>
> **Dekha?** Har call: mark, aage, aur fail ho ke wapas aate waqt kya? Bahar ka loop: KOI EK start mila to bas. False kab bolna?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: CONSTRAINT / LEVEL CHOICES  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Generate Parentheses -> Letter Combinations.**
> Saancha (tera hi code):
> ```
> parentheses  if (open < n)  solve(open + 1, close, path + '(', ans, n);
>              if (close < open)  solve(open, close + 1, path + ')', ans, n);
> letter comb  string str = mp[digits[index]];   for (int i = 0; i < str.size(); i++)
>              temp.push_back(str[i]);   solve(index + 1, temp, mp, ans, digits);   temp.pop_back();
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ GENERATE PARENTHESES (LC-22)

**SAWAAL** Ek number n diya hai (n jode bracket). n jodon se banne wale saare sahi (balanced) bracket strings lautao.

- **e.g.** `n=2 -> ["(())", "()()"]`
- **kyun:** 2 '(' + 2 ')' ke sirf yahi 2 jahan ')' kabhi '(' se aage nahi nikalta ("())(" galat)
- **aur e.g.** `n=1 -> ["()"]` · `n=3 -> ["((()))","(()())","(())()","()(())","()()()"]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** n = 2 (do jodi bracket)
>
> **Sawaal:** 2 '(' aur 2 ')' se saari SAHI (balanced) string. Sahi = left se padhte hue kabhi band, khule se zyada na ho, aur ant me sab band.
> Jawab 2 hone chahiye: `"(())"` aur `"()()"`.
>
> **Chal, saath chalte hain.** Har call me open (kitne '(' daale), close (kitne ')' daale), path.
>
> **"" (0, 0):** sirf '(' lag sakta, band karne ko kuch khula nahi. -> "(".
>
> **"(" (1, 0):** '(' bhi lag sakta (2 se kam), ')' bhi (ek khula hai). Dono daal chalni chahiye. Doosri `if` ki jagah `else if` likha, ya pehli pe `return solve(...)`: ')' wali daal tak pahunchte?
>
> **"((" -> "(()" -> "(())":** record. **"()" -> "()(" -> "()()":** record.
>
> **Dekha?** Har call pe do alag sawaal: '(' lag sakta? ')' lag sakta? Dono aazaad: dono sach to dono daal.
> ')' ki shart kis se tulna: n se, ya khule se? "" pe hi ')' lag jaata to kya banta?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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



████████████████████████████████

### ▸ LETTER COMBINATIONS OF A PHONE NUMBER (LC-17)

**SAWAAL** 2 se 9 tak ke ankon ki ek string di hai. Phone keypad pe har ank ke kuch akshar hote hain (2 = abc, 3 = def ...). In ankon se banne wale saare shabd lautao. Khaali string pe khaali list.

- **e.g.** `"23" -> [ad,ae,af,bd,be,bf,cd,ce,cf]`
- **kyun:** 2 = abc, 3 = def -> har akshar ke saath har akshar = 3 x 3 = 9
- **aur e.g.** `"" -> []` · `"2" -> [a,b,c]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** digits = "23". Keypad likh: 2 = "abc", 3 = "def".
>
> **Sawaal:** har ank se uska ek akshar chuno, kram se jodo. Saare shabd lautao. digits khaali ho to khaali list.
> Jawab 9 shabd: ad, ae, af, bd, be, bf, cd, ce, cf.
>
> **Chal, saath chalte hain.** index = kaunsa ank chal raha. Us ank ke har akshar pe ek daal.
>
> **index 0:** ank '2', akshar "abc". 'a' lo -> temp "a", index 1.
>
> **index 1:** ank '3', akshar "def". 'd' -> "ad", index 2 = lambai, record. Hatao, 'e' -> "ae", 'f' -> "af".
>
> **wapas index 0:** 'a' hatao, 'b' -> bd, be, bf. 'c' -> cd, ce, cf. 9 shabd.
>
> **digits = "":** solve(index 0) pe index 0 = lambai 0, seedha record "" -> ans `[""]`. Sawaal kya maangta hai?
>
> **Dekha?** Har call pe: is ank ke har akshar ki ek daal. Khaali digits ka kya alag karoge?
> Aur ans kahan banaoge ki function do baar bulaane pe pichhla jawab na jude?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `ans` GLOBAL rakha (do baar bulaane pe pichhle jud jaate) · `digits == ""` pe `[""]` (khaali list chahiye)
>
> </details>

**CODE**
```cpp
void solve(int index, string &temp, unordered_map<char, string> &mp, vector<string> &ans,
           string &digits) {
    if (index >= digits.size()) {           // saare ank ho gaye
        ans.push_back(temp);
        return;
    }
    string str = mp[digits[index]];         // is ank ke akshar
    for (int i = 0; i < str.size(); i++) {  // har akshar ek alag branch
        temp.push_back(str[i]);             // choose
        solve(index + 1, temp, mp, ans, digits);   // explore (agla ank)
        temp.pop_back();                    // un-choose: agle akshar se pehle path saaf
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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: CONSTRAINT / LEVEL CHOICES  ────────────</b></p>
