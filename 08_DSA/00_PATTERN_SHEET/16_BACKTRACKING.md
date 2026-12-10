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

#### ── FAMILY: SUBSETS-family (start-aage = kaunse; used[] = kis order) ──

> [!IMPORTANT]
> **KAB:** "SAARE" subsets / permutations / combinations · grid me word dhoondo · N-queens

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Grid me wapas aate cell ka kya: board ek row B A A, word "AAB" likho, neeche vis F F F. beech wale A se chalo, cell pe pahunchte hi vis T, aage dekho. raasta fail hua, wapas aaye par vis T hi chhoda. ab aakhri A se chalo: beech wale A pe ja sakte? AAB mila? wapas aate kya karna tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ★ DHYAAN: grid: visit mark -> explore -> UNMARK
>
> </details>



████████████████████████████████

### ▸ SUBSETS (LC-78)

**SAWAAL** Ek array diya hai (sab number alag). Iske saare subsets (khaali bhi) lautao, kram kuch bhi chalega.

- **e.g.** `[1,2] -> [], [1], [2], [1,2]`
- **kyun:** har element lo ya chhodo -> 2 x 2 = 4 subset
- **aur e.g.** `[0] -> [], [0]` · `[1,2,3] -> [], [1], [2], [3], [1,2], [1,3], [2,3], [1,2,3]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> nums = [1,2]          temp = [ ]
>               [ ]          <- solve(index 0)
>              /   \
>         1 lo ?    1 chhodo ?
> ```
>
> 1. sheet wala input: nums = [1,2]. temp = [] ek hi kaagaz: kahan banaoge, helper ke andar ya bahar? ans khaali.
> 2. solve(index 0): nums[0] temp me daalo, neeche solve(index 1).
> 3. wahan bhi nums[1] daalo, neeche. index kab record karta? karo, wapas.
> 4. wapas aaye: "chhodo" wali call se pehle temp ka kya karna? karo, phir chhodo wali call.
> 5. har level pe yahi. poora ped banao, har ↓ ↑ likho, ans gino.
> 6. sheet ke RECURSION TREE se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `temp.pop_back()` EXCLUDE call ke baad (ya bhool gaya)
>   **Copy pe:** [1] ke baad "2 lo" -> [1,2] record. ab "2 chhodo" wali daal pe temp me kya hona chahiye? pop abhi tak nahi hua to temp kya hai, record kya hua?
> - Pehle likha tha: `temp` helper ke andar banaya
>   **Copy pe:** har solve() call ke liye naya kaagaz bana diya. 1 wali call ne apne kaagaz pe push kiya, agli call ka kaagaz khaali. [1,2] kabhi ek kaagaz pe bana? kaagaz kahan ek baar banana tha?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `temp.pop_back()` EXCLUDE call ke baad (ya bhool gaya)  ->  **Sahi:** `pop_back()` EXCLUDE call se PEHLE  **Kyun:** warna exclude wale raaste me bhi wo element chipka rehta.
> - `temp` helper ke andar banaya  ->  **Sahi:** caller me EK baar banao, by-ref pass  **Kyun:** helper me banaya to har call ka naya `temp`, shared path pe push / pop hota hi nahi.
>
> </details>

**CODE**
```cpp
void solve(vector<int> &nums, vector<vector<int>> &ans, int index, vector<int> &temp) {
    if (index >= nums.size()) {             // har element pe faisla ho gaya -> ek poora subset
        ans.push_back(temp);
        return;
    }
    temp.push_back(nums[index]);            // INCLUDE: le liya
    solve(nums, ans, index + 1, temp);      // index+1: agle element pe faisla
    temp.pop_back();  // ★ UN-CHOOSE, exclude se PEHLE: warna exclude me bhi chipka rehta
                                            //   e.g. [1,2]  (sahi jawab [1,2] [1] [2] []):
                                            //     solve(0): push 1 -> temp [1] -> solve(1): push 2 -> [1,2] -> record [1,2]
                                            //     wapas solve(1): pop -> [1] -> exclude -> record [1]
                                            //     wapas solve(0): pop -> [] -> exclude -> [2] record, pop -> [] record
                                            //     pop na ho: temp saaf nahi hota -> [1,2] [1,2] [1,2,2] [1,2,2] (GALAT)
    solve(nums, ans, index + 1, temp);      // EXCLUDE: element chhod ke aage
}

vector<vector<int>> subsets(vector<int> &nums) {
    vector<vector<int>> ans;
    vector<int> temp;  // ★ BAHAR banao, by-ref pass: helper me banate to har call naya
    solve(nums, ans, 0, temp);              //   (ek SHARED path pe push / pop -> tabhi backtrack chalta)
    return ans;                             // 2^n subsets (har element in / out = power set)
}
```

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

```
OLD FORM jaisa hi hai: wahan "chhodo" ke liye doosri solve(i+1) call thi,
yahan wahi kaam i++ karta hai (pop ke baad agla number = pichhla chhoda).
Isliye loop me doosri solve nahi likhte. Dono se wahi 8 subset.
```

```cpp
// ALT FORM (start-loop), same output:
void solve(vector<int> &nums, vector<vector<int>> &ans, int index, vector<int> &temp) {
    ans.push_back(temp);                    // HAR node = ek subset (alag base-case NAHI)
    for (int i = index; i < nums.size(); i++) {   // index se: peeche wale dobara nahi
        temp.push_back(nums[i]);            // CHOOSE
        solve(nums, ans, i + 1, temp);      // EXPLORE: i+1 -> agla aage se
        temp.pop_back();                    // UN-CHOOSE agle i se pehle: wahi jagah agle element ko mile
    }
}
// tree [1,2,3]: har edge pe neeche jaate PUSH, wapas aate POP. undo na karo -> galat subset
// ([1,2,3] -> pop3 -> [1,2] -> pop2 -> [1] -> loop aage +3 -> [1,3]). right side patli: node sirf aage
//   pe branch
```

**Milte-julte (mann ho to):** LC-1863 Sum of All Subset XOR Totals · LC-2044 Count Number of Maximum Bitwise-OR Subsets



████████████████████████████████

### ▸ COMBINATIONS (LC-77)

**SAWAAL** Do number n aur k diye hain. 1 se n tak ke numbers me se k number chunne ke saare tareeke lautao. Kram matter nahi karta, [1,2] aur [2,1] ek hi hain.

- **e.g.** `n=4, k=2 -> [1,2],[1,3],[1,4],[2,3],[2,4],[3,4]`
- **kyun:** [2,1] = [1,2] same -> sirf aage wale chuno -> C(4,2) = 6
- **aur e.g.** `n=1, k=1 -> [1]` · `n=3, k=2 -> [1,2],[1,3],[2,3]` · `n=3, k=3 -> [1,2,3]`

```
1 -> 2, 3, 4      [1,2] [1,3] [1,4]
2 -> 3, 4         [2,3] [2,4]
3 -> 4            [3,4]
4 -> aage koi nahi
Sirf aage wala chuna, isliye [2,1] kabhi nahi banta -> 3 + 2 + 1 = 6
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBSETS ka bhai.
- Subsets me har node pe record kiya tha. Yahan har node record karoge, ya kisi khaas node pe?
- copy pe n = 3, k = 2 chala: subsets wala ped banao (numbers 1, 2, 3). kaun se node jawab hain, kaun se nahi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> n = 4, k = 2      numbers:  ?  ?  ?  ?
> temp = [ ]
>             [ ]
>          /  |  |  \
>         ?   ?  ?   ?
> ```
>
> 1. sheet wala input: n = 4, k = 2. numbers kahan se kahan tak? likho, temp = [].
> 2. caller ka index kya likhoge?
> 3. loop i index se kahan tak (n shaamil?): daalo, neeche, nikaalo. neeche ka loop kahan se shuru?
> 4. temp kitna ho to record?
> 5. ped banao, sab gino. sheet ki kataar (1 -> 2,3,4 ...) se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `i < n`
>   **Copy pe:** n = 3, k = 2: loop `i < 3` me i kaun-kaun bane? [1,3] aur [2,3] bane?
> - Pehle likha tha: caller `solve(n, k, ans, 0, temp)`
>   **Copy pe:** n = 2, k = 1: caller 0 se chalaya to pehla push kaunsa number? jawab me kya aaya? numbers kahan se shuru hote hain?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `i < n`  ->  **Sahi:** `i <= n`  **Kyun:** `n` khud bhi ek number hai, chhoot jaata.
> - caller `solve(n, k, ans, 0, temp)`  ->  **Sahi:** `solve(n, k, ans, 1, temp)`  **Kyun:** numbers 1..n hain, 0 nahi.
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

```
7 = 2 + 2 + 3        lo
7 = 7                lo
2 + 2 + 2 = 6, +2 = 8 -> 7 se bada, ruko
6 + ? = 7 ke liye 1 chahiye, hai hi nahi
[2,3,2], [3,2,2] = wahi [2,2,3] -> ek hi baar. Jawab = 2 combination.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar COMBINATIONS ka bhai.
- Combinations me har number ek hi baar, aur size k pe ruke. Yahan number dobara le sakte: rukna kab, aur agli call kahan se?
- copy pe [2,3], target = 4 chala: combinations jaisa i + 1 bheja to [2,2] bana?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> candidates = [2,3,4]      target = 6
>             [ ]  t=6
>           /   |   \
>         +2   +3   +4
>        t=?   t=?  t=?
> ```
>
> 1. sheet wala input: candidates = [2,3,4], target = 6. temp = [].
> 2. har node pe bacha target likho. minus to? (ye check kahan likhoge?) 0 to?
> 3. loop i index se: daalo, bacha target ghata ke neeche. agli call kis i se? [2,2,2] banne ke liye socho.
> 4. wapas aake nikaalo, agla i.
> 5. poora ped, har ↓ ↑ likho. [3,2] kyun nahi bana?
> 6. sheet ke RECURSION TREE se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: recurse me `i + 1`
>   **Copy pe:** candidates = [2,3], target = 4: [2] liya, t = 2. `i + 1` se agli call me kaun aa sakta? [2,2] bana?
> - Pehle likha tha: `target < 0` prune neeche
>   **Copy pe:** candidates = [2], target = 1: [2] t = -1. check neeche hai to t = -1 pe bhi 2 lete gaye (index wahi): t = -3, -5 ... ye kab rukta? check kahan hona chahiye tha?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - recurse me `i + 1`  ->  **Sahi:** `i` (include / exclude form me `index` same)  **Kyun:** `i + 1` se 2 dobara nahi le sakte, `[2,2,3]` chhoot jaata.
> - `target < 0` prune neeche  ->  **Sahi:** `if (target < 0) return;` sabse upar  **Kyun:** warna target minus hone ke baad bhi recursion bekaar gehra jaata.
>
> </details>

**CODE**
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
                                                           //   e.g. [2,3,6,7], target 7  (sahi jawab [2,2,3], [7]):
                                                           //     solve(index 0, target 7): 2 liya -> solve(index 0, target 5)  (index SAME: 2 phir le sakte)
                                                           //     solve(index 0, target 5): 2 liya -> solve(index 0, target 3)
                                                           //     target 3 pe 2 chhoda -> index 1: 3 liya -> target 0 -> [2,2,3] record
                                                           //     2, 3, 6 sab chhode -> index 3: 7 liya -> target 0 -> [7] record
                                                           //     index+1 likho: har number ek hi baar -> [2,2,3] kabhi nahi banta -> sirf [7] (GALAT)
    temp.pop_back();                        // exclude se pehle undo: warna exclude path me bhi rehta
    solve(nums, ans, index + 1, temp, target);   // EXCLUDE: is candidate ko ab chhod diya
}

// ALT FORM (for-loop), same output:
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
// caller: solve(nums, ans, 0, temp, target)  ya  solve2(candidates, target, ans, 0, temp)
```

```
── RECURSION TREE (for-loop wala, candidates = [2,3,4], target = 6) ── t = bacha target, sirf 2 wali side poori
   ↓+2 = neeche jaate push · ↑pop2 = wapas aate wahi pop · ek dabbe ke teer bayein se daayein = usi call ka i++ (0 -> 1 -> 2)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> candidates = [10,1,2,7,6,1,5]      target = 8
> pehle ke baad:  [ ?, ?, ?, ?, ?, ?, ? ]
>             [ ]  t=8
>           /  |  \  ...
>          ?   ?   ?
> ```
>
> 1. sheet wala input: [10,1,2,7,6,1,5], target = 8. pehle kya karoge, kyun? karke likho.
> 2. root call: har node pe bacha target likho, minus to wapas, 0 to record. loop index se.
> 3. pehla 1 lo, neeche call. agli call kis i se (har number ek baar)? us call ka index aur i likho.
> 4. us call me doosra 1 aaya: lo to kya banta, pehle ban chuka? root pe doosra 1 aaya: lo to kya banta? dono jagah farak kya hai, kaagaz pe likhe i / index dekh ke khud bata
> 5. sirf 1 wali side poori banao, phir [2] side.
> 6. ans likho, koi dohra? sheet ke RECURSION TREE se milao. dekh.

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
                                                                     //   e.g. [1,1,2], target 3  (sahi jawab [1,2]):
                                                                     //     solve(index 0): i=0 (pehla 1) liya -> solve(index 1, target 2)
                                                                     //     solve(index 1): i=1 (doosra 1) -> target 1, aage nahi banta · i=2 (2) -> target 0 -> [1,2] record
                                                                     //     wapas solve(index 0): i=1 (doosra 1): i > index aur pichhle jaisa -> SKIP
                                                                     //     skip na ho: i=1 wala 1 + 2 -> [1,2] phir se -> [1,2], [1,2] (GALAT)
                                                                     //     'i > 0' likho: [1,1,6] target 8 me doosra 1 bhi skip -> [1,1,6] gaayab (GALAT)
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

```
── RECURSION TREE (sorted [1,1,2,5,6,7,10], target = 8) ── t = bacha target, sirf 1 wali side poori
   ↓+1 = neeche jaate push · ↑pop1 = wapas aate wahi pop · ek dabbe ke teer bayein se daayein = usi call ka i++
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> nums = [1,2,2]
>             [ ]          <- record kab?
>           /  |  \
>          1   2   2 (?)
> ```
>
> 1. nums = [1,2,2] likho (sorted hai?).
> 2. solve(index 0): record kab, har node pe ya neeche?
> 3. loop i index se: daalna kaunsa number, nums[i] ya nums[index]? daalo, neeche (kis i se?), nikaalo.
> 4. har call ka index aur loop ka i kaagaz pe likhte chalo.
> 5. doosra 2 kab chhodna: root pe i = 2 aur [1] wali call me? kab nahi chhodna: [2] wali call me i = index?
> 6. ans gino, koi dohra? [2,2] bana? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: loop ke andar `temp.push_back(nums[index])`
>   **Copy pe:** nums = [1,2], root call index = 0. loop i = 1 wale chakkar me kaunsa number daalna tha? `nums[index]` se kaunsa daala? [2] bana?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - loop ke andar `temp.push_back(nums[index])`  ->  **Sahi:** `temp.push_back(nums[i])`  **Kyun:** for loop me har chakkar ka number `i` pe hai; `index` pe likha to har chakkar me wahi pehla number daalta rahega.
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
> // `i != index` (yahan) aur `i > index` (combination sum II) = EK HI cheez: i hamesha index se shuru hota, kabhi chhota nahi, to "barabar nahi" = "bada". Jo yaad aaye wo likho.

**CODE**
```cpp
void solve(vector<int> &nums, vector<vector<int>> &ans, int index, vector<int> &temp)
{
    ans.push_back(temp);                                  // har node = ek subset
    for (int i = index; i < nums.size(); i++)
    {
        if (i != index && nums[i] == nums[i - 1])         // us call ka pehla number kabhi skip nahi
                                                          //   e.g. [1,2,2]  (sahi jawab [] [1] [1,2] [1,2,2] [2] [2,2]):
                                                          //     solve(index 0): [] record · i=0: 1 liya -> solve(index 1): [1] record
                                                          //     solve(index 1): i=1 (pehla 2) -> [1,2], [1,2,2] record · i=2 (doosra 2): i != index, same -> SKIP
                                                          //     wapas solve(index 0): i=1 (pehla 2) -> [2], [2,2] record · i=2: SKIP
                                                          //     skip na ho: doosra 2 bhi chalta -> [1,2] aur [2] dobara -> 8 subset (GALAT)
                                                          //     'i > 0' likho: solve(index 2) me i=2 bhi skip -> [1,2,2], [2,2] gaayab (GALAT)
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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBSETS ka bhai.
- Subsets me [1,2] aur [2,1] ek hi gine. Yahan dono alag hain: to har jagah pe kaun-kaun se number aa sakte?
- copy pe [1,2] pe subsets wala loop (index se aage) chala: [2,1] bana? pehli jagah 2 rakha to doosri jagah kaun bacha, ye kaise pata chalega?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> nums = [1,2,3]        used = [F, F, F]
> jagah1    jagah2    jagah3
>  [ ]       [ ]       [ ]
> ```
>
> 1. sheet wala input: nums = [1,2,3]. temp = [], used = [F,F,F] likho.
> 2. pehla khaana: loop kahan se? jo used F hai use daalo, used T karo, neeche.
> 3. neeche ka loop kahan se shuru? used T wale ka kya?
> 4. temp kitna lamba ho to record?
> 5. wapas aate kya-kya undo karna, sirf pop kaafi? used kataar dekho.
> 6. sab raaste chalao, sheet ki jagah1-jagah2-jagah3 kataar se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: un-choose me sirf `temp.pop_back()`
>   **Copy pe:** nums = [1,2]: [1,2] bana, wapas aaye, sirf pop kiye. used = [T,T] hi raha. ab pehle khaane me 2 rakha, doosre me 1 aa sakta? [2,1] bana?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - un-choose me sirf `temp.pop_back()`  ->  **Sahi:** `temp.pop_back()` + `used[i] = false` dono  **Kyun:** `used` true hi reh gaya to aage ke arrangements me wo element band.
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

#### ── FAMILY: GRID PATH (element choose / skip nahi, grid pe raasta: mark -> recurse -> un-mark) ──

### ▸ WORD SEARCH (LC-79)

**SAWAAL** Aksharon ki ek grid aur ek word diya hai. Kya grid me paas-paas wale cells (upar, neeche, daayein, baayein) se chalte hue ye word ban sakta hai? Ek cell ek hi baar use hoga. true ya false lautao.

- **e.g.** `board ABCE/SFCS/ADEE: "ABCCED" -> true, "ABCB" -> false`
- **kyun:** A,B,C (row 0) -> C neeche -> E neeche -> D left · ABCB me wahi B dobara lagta
- **aur e.g.** `board ABCE/SFCS/ADEE: "SEE" -> true` · `board a: "a" -> true`

```
[A][B][C] E           ABCCED: A -> B -> C -> C (neeche) -> E (neeche) -> D (left) = true
 S  F [C] S
 A [D][E] E           ABCB: C ke baad B chahiye, paas wala B wahi pehle wala -> dobara nahi -> false
[ ] = ABCCED ka raasta. Teda-meda chal sakte, bas paas wala cell aur ek cell ek baar.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> board:  A  B  C  E          word = "ABCCED"
>         S  F  C  S
>         A  D  E  E
> vis  :  F  F  F  F
>         F  F  F  F
>         F  F  F  F
> ```
>
> 1. sheet wala input: board ABCE / SFCS / ADEE, word "ABCCED". grid banao, vis grid sab F.
> 2. har cell pe: word ka pehla akshar milta? to wahan se chalo.
> 3. har cell pe khade hoke jaanch: grid ke bahar? pehle aa chuke? akshar alag? sabse pehle kaunsi (warna kya padhoge)?
> 4. paas hua to mark, agla akshar, chaaron taraf. koi taraf true laayi to?
> 5. koi nahi laayi to wapas jaane se pehle mark ka kya? word poora kab hua?
> 6. sheet ka DRY-RUN "AAB" (CAA / AAA / BCD) bhi chalao: pehla A fail hua to agla start? kahin na mila to ant me kya? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: loop me `if (solve(...) == false) return false;`
>   **Copy pe:** A B / A C, word "AC": (0,0) wala A fail hua. wahin return false kiya to (1,0) wala A try hua? jawab kya tha?
> - Pehle likha tha: `exist()` ke end me `return true`
>   **Copy pe:** word "Z": grid me Z kahin nahi, loop me kuch nahi hua. end me true diya, Z mila tha?
> - Pehle likha tha: `vis[i][j] = false` (un-mark) nahi
>   **Copy pe:** board ek row B A A, word "AAB": idx 1 wale A se chalo -> idx 2 A -> aage B nahi, fail. un-mark nahi kiya to idx 1, 2 ka vis kya hai? ab idx 2 wale A se idx 1 pe ja sakte? AAB mila?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - loop me `if (solve(...) == false) return false;`  ->  **Sahi:** loop me sirf true pe `return true`, loop ke BAAD `return false`  **Kyun:** pehla start fail hote hi poora false, baaki start dekhe hi nahi (neeche DRY-RUN "AAB").
> - `exist()` ke end me `return true`  ->  **Sahi:** end me `return false`  **Kyun:** `word[0]` kahin na mila to loop kuch nahi karta, aur `return true` = jhootha "mila".
> - `vis[i][j] = false` (un-mark) nahi  ->  **Sahi:** 4 call ke baad `vis[i][j] = false`  **Kyun:** warna wo cell doosre raaste ke liye band reh jaata.
>
> </details>

### DRY-RUN "AAB"

```
         C A A        loop pehle (0,1) wala A -> paas me B nahi -> fail -> purana code yahin FALSE
         A A A        jabki (1,1)->(1,0)->(2,0) = A A B  -> start bacha hi nahi try karne ko
         B C D
```

### purani atak (Aug sheet)

```
★ PURANI ATAK (Aug sheet): GALTI yahi atkaata tha: 4 DFS ko || me jodna (ek direction true -> baaki call hi nahi) + visited check bounds / mismatch ke saath EK hi if me.
```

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
                                                  //   e.g. board [A B] (ek row), word "AB"  (sahi jawab true):
                                                  //     solve(index 0, cell A): A == word[0] -> vis, index = 1 -> right wale B pe solve(index 1)
                                                  //     solve(index 1, cell B): B == word[1] -> vis, index = 2
                                                  //     B ke padosi: bahar / A visited -> sab false (word[2] = '\0', koi cell match nahi)
                                                  //     sab false -> un-mark B, return index 2 == word.size() 2 -> true -> A tak true wapas
                                                  //     yahan 'return false' ho: aakhri B match hoke bhi false -> "AB" nahi mila (GALAT)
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



████████████████████████████████

#### ── FAMILY: CONSTRAINT / LEVEL choices (har step pe choice, rule ya level se) ──

### ▸ GENERATE PARENTHESES (LC-22)

**SAWAAL** Ek number n diya hai (n jode bracket). n jodon se banne wale saare sahi (balanced) bracket strings lautao.

- **e.g.** `n=2 -> ["(())", "()()"]`
- **kyun:** 2 '(' + 2 ')' ke sirf yahi 2 jahan ')' kabhi '(' se aage nahi nikalta ("())(" galat)
- **aur e.g.** `n=1 -> ["()"]` · `n=3 -> ["((()))","(()())","(())()","()(())","()()()"]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> n = 2
>           ""   (open 0, close 0)
>          /  \
>      "(" ?   ")" ?
> ```
>
> 1. n = 2: open 0, close 0, path "" likho. ped banao.
> 2. '(' kab tak daal sakte?
> 3. ')' kab daal sakte: "())(" banao, kahan bigda, close kis se aage nikla?
> 4. ek node pe dono sach ho to kitni daal niklengi? dono likho.
> 5. record kab? sab patte gino. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `else if` likha
>   **Copy pe:** "(" pe open = 1, close = 0: dono rule check karo, dono sach? else if se kaunsi daal bani, kaunsi nahi? "()()" bana?
> - Pehle likha tha: dono branch pe `return solve(...)`
>   **Copy pe:** "" se `return solve(...'(')`: wo call poori hoke wapas aayi, phir ')' wali line tak pahunche? n = 2 pe kitni string bani?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `else if` likha  ->  **Sahi:** dono alag `if`  **Kyun:** `open < n` aur `close < open` dono ek saath sach ho sakte hain, aur dono raaste banane hain.
> - dono branch pe `return solve(...)`  ->  **Sahi:** sirf `solve(...)`, return nahi  **Kyun:** pehle `return` pe function khatam, doosra branch chalta hi nahi, isliye sirf 1 string banti.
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
                                                      //   e.g. n = 1  (sahi jawab "()"):
                                                      //     solve(open 0, close 0, ""): open 0 < 1 -> '(' · close 0 < open 0? nahi -> ')' nahi
                                                      //     solve(open 1, close 0, "("): close 0 < open 1 -> ')' -> "()" record
                                                      //     'close < n' likho: pehle step pe 0 < 1 -> ')' -> phir '(' -> ")(" bhi record (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> digits = "23"      2 = abc     3 = def
>              ""      <- index 0
>           /  |  \
>          ?   ?   ?
> ```
>
> 1. digits khaali ho to kitne shabd banne chahiye? pehle kya lautaoge?
> 2. map likho 2 = abc, 3 = def. temp = "", ans kahan banaoge, bahar ya function ke andar?
> 3. solve(index 0): digits[index] ke akshar nikaalo, har akshar pe: daalo, agle index pe neeche, nikaalo.
> 4. index kahan pahunche to record?
> 5. "23" ka ped banao, gino. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `ans` GLOBAL rakha
>   **Copy pe:** function ko "2" ke saath do baar bulao, ans bahar ka hai. doosri baar ke baad ans me kitne shabd? hone kitne chahiye?
> - Pehle likha tha: `digits == ""` pe `[""]`
>   **Copy pe:** digits = "": index 0, size 0, base sach? temp "" push hua to jawab kya bana? koi ank nahi to kitne shabd hone chahiye?
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `ans` GLOBAL rakha  ->  **Sahi:** `ans` function ke andar, `solve()` me reference se  **Kyun:** ek hi program me function do baar bula to pichhle jawab bhi jud jaate ("2" pe 3 ki jagah 12).
> - `digits == ""` pe `[""]`  ->  **Sahi:** `return {};` (khaali LIST)  **Kyun:** check na ho to base turant `""` push kar deta, jabki koi ank nahi to koi shabd nahi.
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


