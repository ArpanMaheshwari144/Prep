## PATTERN 2 — SLIDING WINDOW

> [!CAUTION]
> ## Arpan bhai, ye SLIDING WINDOW hai.
>
> **ONE SKELETON:** sirf 2 cheez badalti: (1) inner IF (fixed, ek remove) ya WHILE (variable, jab tak invalid) (2) "WINDOW BAD" kya + kya track. baaki dhaancha har baar SAME.
>
> **Aasaan shabdon me:** ek hi dhaancha: j aage badhao (andar lo), window kharab hui to i aage (bahar nikaalo), phir ans. Badalti sirf do cheez: IF ya WHILE, aur "kharab" kya hai.
>
> **Yaad hai?** 5-Dec tune khud kaha tha: "jo bole brute se min window ka code nikla, wo jhooth." Minus-plus, while, exit, ye sab pattern se aate hain, isliye dhaancha yaad rakh.

**Is file ke upar:** KAB · IF ya WHILE (RUK) · ek dhaancha · kab NAHI

<br>

---

<br>

> [!IMPORTANT]
> **KAB PEHCHANO:** CONTIGUOUS subarray/substring + "longest / shortest / max / min / COUNT" maanga -> SW socho.

<br>

---

<br>

### IF ya WHILE?

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **IF vs WHILE (ye confusion CLEAR kar) -> SAWAAL: "window ka SIZE fix hai, ya condition pe depend?"**
>
> ```
> IF     nums = [2,1,5], k = 2 :   [2 1] 5   ->   2 [1 5]                  ek andar, EK bahar. bas.
> WHILE  s = "abba", j = 2     :   [a b b]   ->   a [b b]   ->   a b [b]   ek andar, DO bahar (a, phir purana b)
> ```
>
> · $\color{orange}{\textbf{SIZE fix}}$ (koi number diya: k-elements ya p.length()) -> $\color{orange}{\textbf{IF}}$ (ek add, ek remove, size wahi rehta).   [Max-Sum-of-K · Anagram]
>
> · $\color{lime}{\textbf{SIZE condition pe}}$ (sum/distinct/repeat/product) -> $\color{lime}{\textbf{WHILE}}$ (jab tak invalid, ek se zyada nikal sakte).  [baaki sab]
>
> **Aasaan shabdon me:** size TAY hai to har kadam EK aaya, EK gaya -> ek `if` kaafi. Size tay nahi to ek naya aane pe pata nahi kitne nikaalne padenge -> `while`. Sawaal khud bata deta hai, ratna nahi.
>
> | Is file me | andar | `ans` kahan |
> |---|---|---|
> | Fixed Size K · Max Points from Cards · Contains Duplicate II · Find All Anagrams · Permutation in String | **IF** | if ke andar |
> | LAMBA WALE (saaton) · Subarray Product Less Than K | **WHILE** (kharab hai tab tak nikaalo) | while ke BAAD |
> | Minimum Size Subarray Sum · Minimum Window Substring | **WHILE** (theek hai tab tak nikaalo) | while ke ANDAR |
>
> **`ans` kahan, kyun (Arpan, 18-Dec sheet revise):**
> - **Lamba wale (Fruit Into Baskets):** `while` tab tak chalta jab tak window KHARAB (`mp.size() > 2`). Bahar aate hi window apne aap sahi, kuch karna nahi -> `ans` while ke BAAD.
> - **Chhota wale (Minimum Window Substring):** `while` tab tak chalta jab tak window SAHI. Aur chhoti mil sakti, har chhoti sahi window jawab ho sakti -> `ans` while ke ANDAR.

<br>

---

<br>

### ONE SKELETON (fixed + variable DONO isi pe -- ye poora khel)

[track] · [INVALID kab -> shrink] · [ans]

```
    i = 0, j = 0
    while (j < n):                     // EXPAND (j HAMESHA aage). [for(j..) == while(j<n){..;j++} -- SAME]
        arr[j] window me ADD           (tracker update: sum / map / zeros / product)
        while / if  (WINDOW BAD):      // SHRINK (i aage)
            arr[i] REMOVE (tracker update);  i++
        ans UPDATE
        j++
```

**KYA TRACK:** sum · freq-map (distinct=map.size / char-count) · zeros-count · product · maxFreq.

<br>

---

<br>

### Kab NAHI, aur ek edge

> [!WARNING]
> <details open><summary><b>COPY PE CHALAO (poore pattern ke liye)</b></summary>
>
> - jab number minus bhi hon, sum wali window: nums = [4,-2,1], sabse lambi subarray jiska sum <= 3. window chala, sum 3 se bada hote hi left se nikaal: kitni length mili? ab saare subarray ka sum haath se likh: [4,-2,1] ka sum kitna? window ne kya chhoda, baad me aaya -2 sum ko kya kar deta hai? dekh.
> - size fix ho to bhi toot-ta hai kya: wahi nums = [4,-2,1], size 2 ki window ka sabse bada sum dry run kar, haath se nikaale jawab se milao. dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **KAB NAHI:** variable window jisme SUM pe shrink ho (sum > k pe chhota karo), aur numbers NEGATIVE hon -> sum ghat jaata,
> "bada ho gaya, chhota karo" wala faisla toot jaata -> wahan prefix + map. Fixed size window negative ke saath bhi chalti.
>
> </details>
>
> </details>

<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: LAMBA WALE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 7 sawaal EK HI PARIVAAR ke: Longest Substring Without Repeating Characters (LC-3) -> Longest Repeating Character Replacement (LC-424) -> Max Consecutive Ones III (LC-1004) -> Fruit Into Baskets (LC-904) -> Longest Substring with At Most K Distinct Characters (LC-340) -> Subarrays with K Different Integers (LC-992) -> Get Equal Substrings Within Budget (LC-1208).**
>
> Dhaancha = Longest Substring Without Repeating Characters, LC-3 (tera hi code): kharab hote hi chhota karo, while ke BAAD ans
> ```
> unordered_map<char, int> mp;
> int i = 0, j = 0, ans = INT_MIN;
> while (j < s.size()) {
>     mp[s[j]]++;                                    <- (A) andar lo
>     while (mp[s[j]] > 1) {                         <- (B) kharab kab (yahan: j wala dohraaya)
>         mp[s[i]]--;                                <- (C) bahar karo
>         i++;
>     }
>     ans = max(ans, j - i + 1);
>     j++;
> }
> return ans == INT_MIN ? 0 : ans;                   (khaali string / array pe 0)
> ```
>
> **while kyun, if kyun nahi?** Window kharab hai to TAB TAK chhota karo jab tak theek na ho. Ek `i++` se theek ho jaaye, iski guarantee nahi.
>
> test case (Budget, LC-1208): s = "abcd", t = "bcdf", maxCost = 3   (cost: 1 1 1 2)
> ```
> j = 3   cost 3 + 2 = 5 > 3                     kharab
>         index 0 nikla (cost 1)  ->  4 > 3       abhi bhi kharab
>         index 1 nikla (cost 1)  ->  3 <= 3      theek, ruko  (i = 2)
>
> do baar nikaalna pada
> if hota to ek hi baar nikalta, window kharab hi reh jaati
> ```
>
> **if kab:** jab window ka SIZE tay ho (fixed k, jaise Max Sum of K): ek juda, ek nikla, bas ek baar.
>
> Ab baaki chhe me sirf (A) andar / (B) kharab / (C) bahar me kya badla:
> ```
> Longest Repeating Character Replacement (LC-424)
>     andar  :  mp[s[j]]++;
>               maxFreq = max(maxFreq, mp[s[j]]);
>     kharab :  j - i + 1 - maxFreq > k              (badalne wale character k se zyada)
>     bahar  :  mp[s[i]]--;
>               if (mp[s[i]] == 0)
>                   mp.erase(s[i]);
>
>
> Max Consecutive Ones III (LC-1004)                 <- map nahi, bas ek ginti
>     andar  :  if (nums[j] == 0)
>                   zeroCount++;
>     kharab :  zeroCount > k
>     bahar  :  if (nums[i] == 0)
>                   zeroCount--;
>
>
> Fruit Into Baskets (LC-904)
>     andar  :  mp[fruits[j]]++;
>     kharab :  mp.size() > 2                        (2 se zyada TYPE)
>     bahar  :  mp[fruits[i]]--;
>               if (mp[fruits[i]] == 0)
>                   mp.erase(fruits[i]);             (warna size jhooth bolega)
>
>
> Longest Substring with At Most K Distinct Characters (LC-340)     <- Fruit wala hi, bas
>     kharab :  mp.size() > k                        (2 ki jagah k)
>
>
> Subarrays with K Different Integers (LC-992)           <- At Most K wala hi, bas
>     ans ki jagah:  count += j - i + 1;             (length nahi, GINTI; count 0 se shuru, INT_MIN se nahi)
>     return atMostK(nums, k) - atMostK(nums, k - 1);
>
>
> Get Equal Substrings Within Budget (LC-1208)           <- map nahi, ek kharcha
>     andar  :  cost += abs(s[j] - t[j]);
>     kharab :  cost > maxCost
>     bahar  :  cost -= abs(s[i] - t[i]);
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Longest Substring Without Repeating Characters, LC-3):** chhota karne me `if (mp[s[j]] > 1)` likha tha
>
> **Raasta:** s = "abba"   (sahi jawab: 2).
>
> ```
> j = 2                 window "abb"     b do baar, kharab
> if se ek hi i++       window "bb"
> ```
>
> - Ungli rakh ke dekh: b abhi bhi do baar hai kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan. `if` ne dobara dekha hi nahi, aage "bba" ko 3 gin liya (galat).
> - `while (mp[s[j]] > 1)` chahiye, jab tak dohra b nikal na jaaye.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: LC-3, s = "abba"</b> (j kab khada, i kitni baar hila)</summary>
>
> ```
> KADAM 1    j = 0:   window "a"   theek   ->   ans likho, phir j++
>            length = j - i + 1 = 0 - 0 + 1 = 1,   ans = 1
>            pehle                     ab
>            a    b    b    a          a    b    b    a
>            ^                         ^    ^
>            i                         i    j
>            j
>            i 0 pe hi KHADA,  j 0 se 1
>
> KADAM 2    j = 1:   window "ab"   theek   ->   ans likho, phir j++
>            length = j - i + 1 = 1 - 0 + 1 = 2,   ans = 2
>            pehle                     ab
>            a    b    b    a          a    b    b    a
>            ^    ^                    ^         ^
>            i    j                    i         j
>            i 0 pe hi KHADA,  j 1 se 2
>
> KADAM 3    j = 2:   window "abb"   b 2 baar   ->   kharab, index 0 wala a nikalo, i++
>            pehle                     ab
>            a    b    b    a          a    b    b    a
>            ^         ^                    ^    ^
>            i         j                    i    j
>            i 0 se 1,  j 2 pe hi KHADA
>
> KADAM 4    j = 2:   window "bb"   b 2 baar   ->   ABHI BHI kharab, index 1 wala b nikalo, i++
>            pehle                     ab
>            a    b    b    a          a    b    b    a
>                 ^    ^                         ^
>                 i    j                         i
>                                                j
>            i 1 se 2,  j 2 pe hi KHADA
>
> KADAM 5    j = 2:   window "b"   theek   ->   ans likho, phir j++
>            length = j - i + 1 = 2 - 2 + 1 = 1,   ans = 2
>            pehle                     ab
>            a    b    b    a          a    b    b    a
>                      ^                         ^    ^
>                      i                         i    j
>                      j
>            i 2 pe hi KHADA,  j 2 se 3
>
> KADAM 6    j = 3:   window "ba"   theek   ->   ans likho, phir j++
>            length = j - i + 1 = 3 - 2 + 1 = 2,   ans = 2
>            pehle                     ab
>            a    b    b    a          a    b    b    a
>                      ^    ^                    ^
>                      i    j                    i
>                                      (j = 4, bahar)
>            i 2 pe hi KHADA,  j 3 se 4
>
> ans = 2
> ```
>
> Kadam 3 aur 4: `j` ek hi jagah khada, `i` do baar hila. Isliye while.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Longest Repeating Character Replacement, LC-424):** chhota karte waqt `i` galat jagah gaya, `s[i]` string ke bahar (crash)
>
> **Raasta:** s = "AABABBA", k = 1. Jab window kharab ho, `i` wale character pe ungli rakh. Uski ginti ghatani hai, aur `i` aage bhi karna hai.
>
> - Pehle kaunsa?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pehle `mp[s[i]]--` (0 hua to erase), SABSE BAAD me `i++`.
> - Pehle `i++` kiya to `s[i]` agla character ban jaata.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Max Consecutive Ones III, LC-1004):** `zeroCount--` har baar kiya, `nums[i] == 0` dekhe bina
>
> **Raasta:** nums = [1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0], k = 2   (sahi jawab: 6). j = 5 pe teesra 0 aaya, index 0 nikla.
>
> - Index 0 pe 1 tha ya 0?
> - Window me ab kitne 0 bache? Haath se gin.
> - Galat wale `zeroCount` ne kitna bola?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 tha.
> - 0 abhi bhi 3 hi hain.
> - 2 bola, isliye while ruk gaya aur jawab 9 aaya (galat). `zeroCount--` sirf `nums[i] == 0` pe.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Max Consecutive Ones III, LC-1004):** ans pe `if (zeroCount == k)` lagaya tha
>
> **Raasta:** nums = [1, 1, 0], k = 2   (sahi jawab: 3).
>
> - Poore array me 0 kitne?
> - k ke barabar kabhi hue?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sirf ek.
> - Kabhi nahi, isliye jawab 0 aata (galat).
> - while ke baad window hamesha theek hai, ans bina kisi if ke.
>
> </details>
>
> **Max Consecutive Ones III (LC-1004) me bhi if ya while?** nums = [1, 0, 0], k = 1. j = 2 pe doosra 0 aaya.
>
> - Zero wapas 1 karne ko `i` kitni baar khiskana pada?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> index 0 nikla (1)     zero abhi bhi 2
> index 1 nikla (0)     zero 1, theek
> ```
>
> - Do baar, isliye while.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Fruit Into Baskets LC-904, aur At Most K Distinct LC-340):** ginti 0 hone pe `mp.erase` nahi kiya tha
>
> **Raasta:** fruits = [0, 1, 2, 2]. j = 2 pe 3 type, kharab.
>
> ```
> index 0 nikla     window [1, 2]     mp = {0: 0, 1: 1, 2: 1}
> ```
>
> - Map me keys gin: `mp.size()` kitna bolega?
> - Window me asli type kitne?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 bolega.
> - Asli 2.
> - Ginti 0 hote hi `mp.erase(fruits[i])`, warna while rukta hi nahi.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Subarrays with K Different Integers, LC-992):** `count = INT_MIN` se shuru kiya tha. Ye GINTI hai, 0 se.
>
> **Subarrays with K Different Integers (LC-992):** Exactly K ko seedha kyun nahi gin sakte, `atMostK(k) - atMostK(k - 1)` kyun?
>
> **Raasta:** copy pe nums = [1, 2, 1], k = 2. Saare subarray likh, har ek ke alag number gin.
>
> - "Zyada se zyada 2" alag wale kitne?
> - "Zyada se zyada 1" alag wale kitne?
> - Theek 2 wale kitne?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> [1]          1 alag
> [2]          1 alag
> [1]          1 alag
> [1, 2]       2 alag
> [2, 1]       2 alag
> [1, 2, 1]    2 alag
> ```
>
> - Zyada se zyada 2 wale: 6 (saare).
> - Zyada se zyada 1 wale: 3 (upar ke teen).
> - Theek 2 wale = 6 - 3 = 3.
>
> **Seedha kyun nahi:**
>
> - Theek k pe ye saaf nahi hota ki window kab chhoti karni hai.
> - Zyada se zyada k pe saaf hai: k se zyada hua to chhoti karo.
>
> </details>
>
> <br>
>
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Ye padh (LAMBA WALE parivaar ki chaabi).**
>
> **KEY:** shrink ke BAAD window $\color{orange}{\textbf{HAMESHA valid}}$ -> ans UNCONDITIONAL (koi if(==k) nahi).
>
> **LENGTH ya COUNT:** length -> max(ans, j-i+1) · subarray COUNT -> count += (j-i+1) (window size).

### ▸ LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (LC-3)

**SAWAAL**

Sabse lambi substring jisme koi char repeat na ho.
Uski length lautao.

**Example 1**
```
Input:  s = "abcabcbb"
Output: 3
Kyun:   "abc" me teeno alag = 3.
        "abca" lo to 'a' do baar, repeat. isse lamba koi substring bina repeat nahi.
```

**Example 2**
```
Input:  s = "bbbbb"
Output: 1
Kyun:   har jagah 'b' hi hai. "bb" lete hi repeat, isliye akela "b" = 1.
```

**Example 3**
```
Input:  s = "pwwkew"
Output: 3
Kyun:   "wke" me teeno alag = 3.
        "pwke" substring nahi (lagaatar nahi, beech me w chhoot gaya), wo subsequence hai.
```

**Example 4**
```
Input:  s = ""
Output: 0
Kyun:   khaali string, koi substring hi nahi.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> s :  a  b  c  a  b  c  b  b
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3  ->  "abc", koi character do baar nahi
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> j = 0..2   a b c       sab alag                      length 3
> j = 3      a aaya      "abca"  a do baar   -> left se a nikla: "bca"
> j = 6      b aaya      "abcb"  b do baar   -> left se a nikla: "bcb"   b abhi bhi do baar
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. j = 6 pe ek nikaal ke ruk gaya to `"bcb"` ki length likhi jaati: left se kab TAK nikaaloge, aur length kab likhoge?
> 2. Window me kaun character kitni baar hai, ye kis DS me rakhoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {character -> ginti}:** `mp[s[j]]++`.
> - **`while (mp[s[j]] > 1)`:** j = 6 pe a aur b DONO nikle, tab `"cb"` theek hua. `if` ek hi nikaalta.
> - **length shrink ke BAAD:** `ans = max(ans, j - i + 1)`, window theek hone ke baad.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `if (mp[s[j]] > 1)` (shrink me, ek se zyada nikalte) · `ans` shrink se pehle (window me repeat)
>
> </details>

**CODE**
```cpp
int lengthOfLongestSubstring(string s) {
    if (s.empty())
        return 0;
    int ans = INT_MIN;
    unordered_map<char, int> mp;
    int i = 0, j = 0;
    while (j < s.size()) {
        mp[s[j]]++;                         // window me add
        // ★ "abba": a aur purana b, dono nikaalo. if -> 3, sahi 2
        while (mp[s[j]] > 1) {              // INVALID: current char (s[j]) repeat
            mp[s[i]]--;                     // left shrink jab tak repeat khatam
            i++;
        }
        ans = max(ans, j - i + 1);          // valid window length (shrink ke BAAD record)
        j++;
    }
    return ans == INT_MIN ? 0 : ans;        // khaali string -> INT_MIN reh jaata -> 0
}
```

**Milte-julte (mann ho to):** LC-1695 Maximum Erasure Value



<br>

<p align="center">████████████████</p>

<br>

### ▸ LONGEST REPEATING CHARACTER REPLACEMENT (LC-424)
**SAWAAL**

Max k char badal ke sabse lambi window jisme sab same.
Uski length lautao.

**Example 1**
```
Input:  s = "AABABBA", k = 1
Output: 4
Kyun:   index : 0 1 2 3 4 5 6
        s     : A A B A B B A
        "AABA" (index 0..3) me ek B ko A banao -> "AAAA" = 4.
        5 lambi koi bhi window lo, usme 2 char badalne padenge, k = 1 se zyada.
```

**Example 2**
```
Input:  s = "ABAB", k = 2
Output: 4
Kyun:   dono B ko A banao -> "AAAA". poori string = 4.
```

**Example 3**
```
Input:  s = "AAAB", k = 0
Output: 3
Kyun:   k = 0, kuch badal nahi sakte. pehle se same wali sabse lambi "AAA" = 3.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NO-REPEAT ka bhai.
- No-repeat me window kab kharab hoti thi? Yahan k character badal sakte ho, to window kab kharab maanoge?
- copy pe "ABAB", k = 1 chala: har j pe window likh, usme kitne character badalne padte, aur kab window chhoti karni padi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 2)
>
> ```
> s :  A  B  A  B
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 4  ->  do B ko A bana do: "AAAA"
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> j = 0   "A"      length 1   sabse zyada wala 1 (A)   badalne 0
> j = 1   "AB"     length 2   sabse zyada wala 1       badalne 1
> j = 2   "ABA"    length 3   sabse zyada wala 2 (A)   badalne 1
> j = 3   "ABAB"   length 4   sabse zyada wala 2       badalne ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har j pe gin-gin ke nahi: length aur sabse zyada wala, in do se "kitne badalne" seedha kaise niklega?
> 2. Har character ki ginti kahan rakhoge, aur "sabse zyada wala" har j pe kaise update hoga?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {character -> ginti}** + `maxFreq = max(maxFreq, mp[s[j]])`.
> - **badalne = `j - i + 1 - maxFreq`:** j = 3 pe 4 - 2 = 2 <= k, window theek. k se zyada ho to `while` me left se nikaalo.
> - **maxFreq kabhi ghatao mat** (neeche CORE TRICK).
> - (Arpan, 18-Jun): "`j - i + 1 - maxFreq` check, saaf dikh raha, kitna badiya hai. Achha question, yaad rahega."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> (18-Jun) pehle run pe crash (string index bahar): shrink me left (`i`) galat jagah gaya, `s[i]` string ke bahar. Dry run se pakda.
>
> </details>

<br>

> [!IMPORTANT]
> **CORE TRICK (non-obvious):** maxFreq kabhi GHATAO mat (shrink pe recompute nahi). window best-length
> se chhoti hoti hi nahi (sirf badhti/slide) -> stale/purana maxFreq bhi answer kharab nahi karta.

```
"AABABBA", k=1:
  j=3: "AABA" (i = 0) -> maxFreq = 3 (A) -> 4 - 3 = 1 <= 1 -> maxLen = 4
  j=4: B joda -> "AABAB" -> 5 - 3 = 2 > 1 -> A nikala, i = 1 -> "ABAB"
  "ABAB" me asli sabse zyada = 2 (A 2, B 2), par maxFreq = 3 hi raha (ghataya nahi)
  4 - 3 = 1 <= 1 -> maxLen = max(4, 4) = 4 -> kuch nahi badla
  window 4 se chhoti hoti hi nahi -> purana maxFreq maxLen ko galat bada nahi karta
  maxLen 5 tabhi banega jab koi char sach me 4 baar aaye (maxFreq = 4)
```

**CODE**
```cpp
int characterReplacement(string s, int k) {
    unordered_map<char, int> mp;
    int maxLen = INT_MIN, maxFreq = INT_MIN, i = 0, j = 0;
    while (j < s.size()) {
        mp[s[j]]++;
        maxFreq = max(maxFreq, mp[s[j]]);   // maxFreq update PEHLE, phir windowLen - maxFreq check
        // ★ length - sabse zyada wala = kitne badalne padenge
        while (j - i + 1 - maxFreq > k) {   // INVALID: k se zyada badalne padenge -> left shrink
            mp[s[i]]--;
            if (mp[s[i]] == 0)
                mp.erase(s[i]);             // 0 hua to key hatao (DISTINCT gino to zaroori)
            i++;                            // ginti kam karne ke BAAD hi left aage
        }
        if (j - i + 1 - maxFreq <= k)       // VALID -> maxLen update
            maxLen = max(maxLen, j - i + 1);
        j++;
    }
    return maxLen;
}
```

**Milte-julte (mann ho to):** LC-2024 Maximize the Confusion of an Exam



<br>

<p align="center">████████████████</p>

<br>

### ▸ MAX CONSECUTIVE ONES III (LC-1004)
**SAWAAL**

Max k zero ko 1 bana ke sabse lambi 1 ki line.
Uski length lautao.

**Example 1**
```
Input:  nums = [1,1,1,0,0,0,1,1,1,1,0], k = 2
Output: 6
Kyun:   index : 0 1 2 3 4 5 6 7 8 9 10
        nums  : 1 1 1 0 0 0 1 1 1 1 0
        index 4..9 = 0,0,1,1,1,1: do zero flip -> 6 lagaatar 1.
        shuru ke 1,1,1 se jodna ho to beech ke teeno 0 flip karne padenge, k = 2 se zyada.
```

**Example 2**
```
Input:  nums = [0,0,1,1,0,0,1,1,1,0,1,1,0,0,0,1,1,1,1], k = 3
Output: 10
Kyun:   index 2..11 = 1,1,0,0,1,1,1,0,1,1: isme teen zero (index 4, 5, 9).
        teeno flip -> 10 lagaatar 1.
```

**Example 3**
```
Input:  nums = [0,0,0], k = 0
Output: 0
Kyun:   koi 1 hai hi nahi, aur k = 0, ek bhi zero flip nahi kar sakte. = 0.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NO-REPEAT ka bhai.
- No-repeat me map me character gine. Yahan window kharab hai ya nahi, ye jaanne ke liye kya ginna kaafi hai?
- copy pe [1,0,1,0,1], k = 1 chala: har j pe window aur ab tak ki sabse lambi length likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 2)
>
> ```
> nums :  1  1  1  0  0  0  1  1  1  1  0
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 6  ->  [0, 0, 1, 1, 1, 1] (index 4-9), do zero palte
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> j = 0..4   1 1 1 0 0   zero 2 = k, chalega          length 5
> j = 5      0 aaya      zero 3 > k   -> left se 1 nikla, 1 nikla, 1 nikla ... zero abhi bhi 3
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. j = 5 pe teen 1 nikle, zero ki ginti ghati? Left se kab TAK nikaaloge, aur ginti kab ghategi?
> 2. Window ke liye map chahiye, ya ek ginti kaafi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ek ginti `zeroCount`:** map nahi, sirf zero gino.
> - **`while (zeroCount > k)`:** ginti sirf `nums[i] == 0` pe ghatao. j = 5 pe left index 4 pe ruka (teen 1 aur ek 0 nikla).
> - **ans bina shart:** shrink ke baad window hamesha theek.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `zeroCount--` har baar shrink pe (sirf `nums[i] == 0` pe) · grill 11-Dec: pehle LC-424 wala "max frequency" socha; yahan sirf 0 ki ginti (`[0,0,0,1]`, k=1 pe max frequency 3 deti, sahi 2)
>
> Purani line `if (zeroCount == k)`: `[1,1,0]`, k=2 pe 0 aaya, sahi 3. Zero k tak ho sakte hain, k se ZYADA hon tabhi chhota karo.
>
> </details>

<br>

> [!IMPORTANT]
> **CORE LEARNING:** ans UNCONDITIONAL update (bina kisi shart ke).
>
> kyun: upar while(zeroCount>k) shrink ke BAAD window HAMESHA valid (<=k) -> yahan pahunchte hi valid -> condition faltu.

**CODE**
```cpp
int longestOnes(vector<int> &nums, int k) {
    int ans = INT_MIN;                      // INT_MIN: end me check karke khaali array pe 0
    int zeroCount = 0;
    int i = 0, j = 0;
    while (j < nums.size()) {
        if (nums[j] == 0)
            zeroCount++;                    // window me zero add
        while (zeroCount > k) {             // INVALID: k se zyada zero (flip nahi kar sakte)
            if (nums[i] == 0)
                zeroCount--;                // left ka zero nikla to count kam
            i++;                            // zero check ke BAAD aage (pehle i++ to galat element dekhta)
        }
        ans = max(ans, j - i + 1);          // UNCONDITIONAL (koi if nahi)
                                            // ★ if (zeroCount == k) lagaya tha: [1,1,0], k=2 pe zero 1 hi hai, if kabhi sach nahi
                                            // ★ = 0 aaya, sahi 3. Zero k tak chalte hain, k se ZYADA pe hi while chhota karta
        j++;
    }
    return ans == INT_MIN ? 0 : ans;
}
```

**Milte-julte (mann ho to):** LC-485 Max Consecutive Ones · LC-1493 Longest Subarray of 1's After Deleting One Element



<br>

<p align="center">████████████████</p>

<br>

### ▸ FRUIT INTO BASKETS (LC-904)
**SAWAAL**

2 basket, har basket me ek type.
Lagaatar pedon ki sabse lambi line.

**Example 1**
```
Input:  fruits = [1,2,3,2,2]
Output: 4
Kyun:   [2,3,2,2] me sirf 2 type (2, 3) = 4.
        shuru wala 1 jodo to 3 type ho jaate, 2 basket me nahi aayenge.
```

**Example 2**
```
Input:  fruits = [1,2,1]
Output: 3
Kyun:   sirf 2 type (1, 2), poori line le lo = 3.
```

**Example 3**
```
Input:  fruits = [0,1,2,2]
Output: 3
Kyun:   [1,2,2] me 2 type = 3.
        poori line [0,1,2,2] me 3 type, nahi chalega.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NO-REPEAT ka bhai.
- No-repeat me window tab kharab jab ek character do baar aaya. Yahan kharab kab, aur wo map se kaise dikhega?
- copy pe [0,1,2,2] chala: kis j pe teesra type aaya, aur left se kitne nikaalne pade?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (har number = ped ke fal ka TYPE, 2 tokri)
>
> ```
> fruits :  1  2  1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3  ->  teeno ped, sirf type 1 aur 2
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> j = 0   1   tokri: 1 ek baar           alag type 1
> j = 1   2   tokri: 1 ek, 2 ek          alag type 2
> j = 2   1   tokri: 1 do baar, 2 ek     alag type ?   length 3
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Type aur uski ginti dono rakhe, aur "kitne ALAG type" seedha bata de: kaunsa DS?
> 2. j = 2 pe 1 do baar aaya par type 2 hi rahe: window kharab kab maanoge, ginti se ya alag type se?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {type -> ginti}:** alag type = `mp.size()`.
> - **`while (mp.size() > 2)`:** left se nikaalo.
> - **ginti 0 hui to `mp.erase`:** warna 0 wali key bhi `mp.size()` me gini jaati.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> ginti 0 pe `mp.erase` nahi (0 wali key bhi `mp.size()` me)
>
> </details>

**CODE**
```cpp
int totalFruit(vector<int> &fruits) {
    int ans = INT_MIN;
    unordered_map<int, int> mp;
    int i = 0, j = 0;
    while (j < fruits.size()) {
        mp[fruits[j]]++;                    // window me add
        // ★ ginti nahi, ALAG type kitne = mp.size()
        while (mp.size() > 2) {             // INVALID: 2 se zyada distinct
                                            // (tera comment) LONGEST wale me yahan `if` bhi chal jaata: ek aaya ek gaya, size wahi,
                                            //   window bas khiskti. [1,2,1,3,4]: j = 3 pe [2,1,3] (3 type, galat) par size 3 = best 3,
                                            //   jawab phir bhi 3. COUNT (count += j - i + 1) ya SABSE CHHOTI wale me sirf `while`.
            mp[fruits[i]]--;
            // ★ erase nahi kiya to size 3 hi rehta, loop rukta nahi, i array ke bahar -> crash
            if (mp[fruits[i]] == 0)
                mp.erase(fruits[i]);        // count 0 -> ERASE
            i++;                            // erase check ke BAAD hi left aage
        }
        ans = max(ans, j - i + 1);          // shrink ke BAAD record: window ab <=2 distinct
        j++;
    }
    return ans == INT_MIN ? 0 : ans;
}
```

**Milte-julte (mann ho to):** LC-159 Longest Substring with At Most Two Distinct Characters



<br>

<p align="center">████████████████</p>

<br>

### ▸ LONGEST SUBSTRING WITH AT MOST K DISTINCT CHARACTERS (LC-340)
**SAWAAL**

Sabse lambi substring jisme zyada se zyada k alag char.
Uski length lautao.

**Example 1**
```
Input:  s = "eceba", k = 2
Output: 3
Kyun:   "ece" me sirf e, c (2 alag) = 3.
        "eceb" lo to e, c, b = 3 alag ho jaate, k = 2 se zyada.
```

**Example 2**
```
Input:  s = "aa", k = 1
Output: 2
Kyun:   sirf ek alag char 'a', poori string chalegi = 2.
```

**Example 3**
```
Input:  s = "abaccc", k = 2
Output: 4
Kyun:   "accc" me a, c (2 alag) = 4.
        "aba" me bhi 2 alag par length 3. "baccc" me b, a, c = 3 alag, nahi chalega.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar FRUIT ka bhai.
- Fruit me zyada se zyada 2 type. Yahan k type: code me kya badlega, kya wahi rahega?
- copy pe "aabcb", k = 2 chala: har j pe window aur usme alag character ki ginti likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 2)
>
> ```
> index:  0  1  2  3  4
> s    :  e  c  e  b  a
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3  ->  "ece" (index 0-2), sirf e aur c
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> index 0..2   e c e   e 2 baar, c 1   2 alag            length 3
> index 3      b       e, c, b = 3 alag, kharab  -> left se e nikla (e: 1), abhi bhi 3 alag
>                      left se c nikla, c ki ginti 0  -> ab alag kitne?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. c ki ginti 0 hui. c wali entry padi rahi to alag kitne gine jaayenge?
> 2. Upar FRUIT wala hi sawaal, bas 2 ki jagah k. Wahi DS? k = 1 se ek baar aur chala: kya aaya?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **FRUIT ka hi code:** map {character -> ginti}, alag = `mp.size()`.
> - **`while (mp.size() > k)`:** fruit me 2, yahan k. Left se nikaalo.
> - **ginti 0 hui to `mp.erase`:** warna 0 wali key bhi alag me gini jaati.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> ginti 0 pe `mp.erase` nahi (alag character galat gine)
>
> </details>

**CODE**
```cpp
int totalFruit(string &s, int k) {
    int ans = INT_MIN;
    unordered_map<int, int> mp;
    int i = 0, j = 0;
    while (j < s.size()) {
        mp[s[j]]++;
        while (mp.size() > k) {             // ★ fruit me 2, yahan k
            mp[s[i]]--;
            if (mp[s[i]] == 0)
                mp.erase(s[i]);
            i++;
        }
        ans = max(ans, j - i + 1);
        j++;
    }
    return ans == INT_MIN ? 0 : ans;
}

int longestKDistinct(string s, int k) {
    return totalFruit(s, k);
}
```

**Milte-julte (mann ho to):** LC-2958 Length of Longest Subarray With at Most K Frequency



<br>

<p align="center">████████████████</p>

<br>

### ▸ SUBARRAYS WITH K DIFFERENT INTEGERS (LC-992)
**SAWAAL**

Kitne lagaatar subarray hain jinme theek k alag number hon.

**Example 1**
```
Input:  nums = [1,2,1,2,3], k = 2
Output: 7
Kyun:   theek 2 alag wale:
        [1,2] [2,1] [1,2] [2,3]  [1,2,1] [2,1,2]  [1,2,1,2]   = 7.
        [1,2,3] me 3 alag, nahi gina.
```

**Example 2**
```
Input:  nums = [1,2,1,3,4], k = 3
Output: 3
Kyun:   theek 3 alag wale: [1,2,1,3] [2,1,3] [1,3,4] = 3.
```

**Example 3**
```
Input:  nums = [1,1,1], k = 1
Output: 6
Kyun:   har subarray me sirf 1 hai (1 alag), to saare gine:
        length 1: 3,  length 2: 2,  length 3: 1.  3 + 2 + 1 = 6.
```

**SAAR**

```
   atMostK = fruit ka code, bas max ki jagah COUNT (ans += j-i+1).
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar FRUIT / AT-MOST-K ka bhai.
- Upar "zyada se zyada k alag" wali sabse lambi window thi. Yahan "theek k alag" wale kitne: kis j pe window chhoti karni hai, ye theek k pe saaf tay hota hai?
- copy pe [1,2,1], k = 2: saare subarray haath se likh, har ek ke alag number gin. "zyada se zyada 2" wale kitne, "theek 2" wale kitne?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 2)
>
> ```
> nums :  1  2  1  2  3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 7  ->  [1,2] [2,1] [1,2] [2,3] [1,2,1] [2,1,2] [1,2,1,2]
> ```
>
> **▸ CODE KI TARAH CHAL** (upar AT-MOST-K wali window, j pe KHATAM hone wale gin)
>
> ```
> j = 0   [1]       yahan khatam: [1]                        +1
> j = 1   [1,2]     yahan khatam: [2] [1,2]                  +2
> j = 2   [1,2,1]   yahan khatam: [1] [2,1] [1,2,1]          +3    <- [1] [2] [1] bhi gine gaye
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har j pe kitne jude, window ki length se kya rishta? Ye window "theek 2" gin rahi hai ya "zyada se zyada 2"?
> 2. Jo 1 alag wale ghus gaye, unhe hatane ke liye yahi window kis k se ek baar aur chalaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`atMostK` me `count += j - i + 1`:** ginti 0 se shuru.
> - **theek k = `atMost(k) - atMost(k - 1)`:** yahan 12 - 5 = 7.
> - **k = 1 pe** `atMost(0)` apne aap 0, alag if nahi.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `atMostK` me `count = INT_MIN` (ginti 0 se) · k=1 ke liye alag special-case (`atMost(0)` khud 0)
>
> </details>

<br>

> [!IMPORTANT]
> **CHAAL:** "exactly K" seedha SW se count ganda (boundary saaf nahi).
> atMost(k) = "0..k distinct wale SAB" ; atMost(k-1) = "0..k-1 wale sab" ; ghata do -> exactly k.
> (jaise  <=5  -  <=1  =  2..5)
>
> **WHY (bucket):** atMost(k) = CUMULATIVE dabba = (distinct=1) + (distinct=2) + ... + (distinct=k).
> atMost(k-1) = wahi bina aakhri layer.  ghata do -> sirf (distinct=k) bacha (baaki cancel).
> jaise bade dabbe me se chhota nikaalo -> extra layer = exactly k.

<details><summary>DRY [1,2,1,2,3], k=2 (dry run ke baad khol)</summary>

```
DRY  : [1,2,1,2,3], k=2   -- atMost(2) = konse subarray?
           distinct=1 (5):  [1] [2] [1] [2] [3]
           distinct=2 (7):  [1,2] [2,1] [1,2] [2,3] [1,2,1] [2,1,2] [1,2,1,2]   <- ANSWER
           atMost(2) = 5 + 7 = 12  (distinct 1 aur 2 dono gine)
           atMost(1) = 5           (sirf distinct=1)
           12 - 5 = 7 ✓            (distinct=1 dono me tha -> cancel, sirf exactly-2 bache)
```

</details>

**FAMILY:** fruit-into-baskets · longest-k-distinct · (koi bhi "exactly K" -> atMost(k)-atMost(k-1))

**CODE**
```cpp
int atMostK(vector<int> &fruits, int k) {
    int i = 0, j = 0, count = 0;            // ★ count 0 se (INT_MIN NAHI): ye GINTI hai, neeche += j - i + 1 judta
    unordered_map<int, int> mp;
    while (j < fruits.size()) {
        mp[fruits[j]]++;
        while (mp.size() > k) {             // K se zyada distinct -> shrink
            mp[fruits[i]]--;
            if (mp[fruits[i]] == 0)
                mp.erase(fruits[i]);        // erase: warna 0-count key bhi mp.size() me ginti
            i++;
        }
        count += j - i + 1;                 // is j pe khatam hone wale valid subarray
        j++;                                // count jodne ke BAAD aage badho
    }
    return count;
}

int subarraysWithKDistinct(vector<int> &nums, int k) {
    // ★ exactly k seedha nahi banta: [1,2,1,2,3], k=2 pe atMost(2) - atMost(1) = 12 - 5 = 7. k=1 pe atMost(0) apne aap 0
    return atMostK(nums, k) - atMostK(nums, k - 1);   // atMost(k) = distinct 1 + 2 + .. + k ka dabba;
                                                       // atMost(k-1) bina aakhri layer -> exactly k
}
```

**Milte-julte (mann ho to):** LC-930 Binary Subarrays With Sum · LC-1248 Count Number of Nice Subarrays



<br>

<p align="center">████████████████</p>

<br>

### ▸ GET EQUAL SUBSTRINGS WITHIN BUDGET (LC-1208)
**SAWAAL**

s ke char ko t me badalne ki cost `|s[i]-t[i]|`.
Kul cost budget ke andar, sabse lambi window.

**Example 1**
```
Input:  s = "abcd", t = "bcdf", maxCost = 3
Output: 3
Kyun:   index : 0 1 2 3
        s     : a b c d
        t     : b c d f
        cost  : 1 1 1 2
        pehle 3 ka 1+1+1 = 3 <= 3, chalega. chaaron ka 5 > 3, nahi.
```

**Example 2**
```
Input:  s = "abcd", t = "cdef", maxCost = 3
Output: 1
Kyun:   cost: 2 2 2 2. ek akela = 2 <= 3. koi bhi do = 4 > 3. isliye 1.
```

**Example 3**
```
Input:  s = "abcd", t = "acde", maxCost = 0
Output: 1
Kyun:   cost: 0 1 1 1. budget 0, sirf index 0 ('a' = 'a', cost 0) chalega = 1.
```

**Example 4**
```
Input:  s = "krrgw", t = "zjxss", maxCost = 19
Output: 2
Kyun:   cost: k->z 15, r->j 8, r->x 6, g->s 12, w->s 4.
        do-do ke jod: 23, 14, 18, 16. 14 <= 19 chalega.
        teen-teen ke jod: 29, 26, 22, sab 19 se zyada. isliye 2.
```

<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

```
  s      a  b  c  d
  t      b  c  d  f
  cost   1  1  1  2        (har jagah |s[i] - t[i]|)

        [1  1  1] 2        jod 3 <= 3  -> length 3   <- answer
        [1  1  1  2]       jod 5 >  3  -> nahi
  t="cdef": cost 2 2 2 2 -> do saath = 4 > 3, akela 2 hi chalta -> 1
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX CONSECUTIVE ONES III ka bhai.
- Wahan window me zero gine aur k se milaya. Yahan window me kya jodoge, aur kis se milaoge?
- copy pe s = "ab", t = "cd", maxCost = 2 chala: pehle cost ki line bana, phir window chala.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (maxCost = 3, do string ek ke neeche ek)
>
> ```
> index:  0  1  2  3
> s    :  a  b  c  d
> t    :  b  c  d  f
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3  ->  index 0-2, cost 1 + 1 + 1 = 3
> ```
>
> **MATHS (pattern nahi, pehle se pata):** ek index ka cost = dono character ka farak `abs(s[i] - t[i])` (a -> b = 1, d -> f = 2).
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> index 0..2   cost 1, 1, 1   jod 3, budget ke andar        length 3
> index 3      d -> f, cost 2   jod 5, kharab  -> left se index 0 ka 1 nikla: jod 4, abhi bhi 3 se zyada
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Index 3 pe left se kab tak nikaalega? Left kahan ruka?
> 2. Ab sirf cost wali line dekh: ye upar ka kaunsa sawaal hai, bas bhes badla? Usme window ke liye kya rakha tha?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **string ke bhes me "jod <= k" wala sawaal:** window me `cost += abs(s[j] - t[j])`.
> - **`while (cost > maxCost)`:** left ka cost ghatao, `i++`. Ek nikaal ke ruk nahi sakte.
> - **length shrink ke BAAD:** `ans = max(ans, j - i + 1)`.
>
> </details>

**CODE**
```cpp
int equalSubstring(string s, string t, int maxCost) {
    int i = 0, j = 0, cost = 0, ans = INT_MIN;
    while (j < t.size()) {
        // ★ string ke bhes me "sum <= k" wala sawaal
        cost += abs(s[j] - t[j]);
        while (cost > maxCost) {            // INVALID -> WHILE shrink
            cost -= abs(s[i] - t[i]);
            i++;
        }
        ans = max(ans, j - i + 1);
        j++;
    }
    return ans;
}
```

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: LAMBA WALE  ────────────</b></p>

<br>
<br>
<br>
<br>


<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: CHHOTI GINTI (SUM / GUNA)  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Minimum Size Subarray Sum (LC-209) -> Subarray Product Less Than K (LC-713).** Dono me map nahi, bas ek chalti ginti (sum / guna) aur `while`. Tere shabd (14-Dec): "MCM / Burst jaisa: ek me sum aur min, doosre me guna aur count."
>
> Dhaancha = Minimum Size Subarray Sum (tera hi code):
> ```
> Minimum Size Subarray Sum (LC-209)
> int sum = 0, size = INT_MAX, i = 0, j = 0;
> while (j < n) {
>     sum += nums[j];
>     while (sum >= target) {                        (THEEK hai tab tak chhota karo)
>         size = min(size, j - i + 1);               (ans while ke ANDAR, min)
>         sum -= nums[i];
>         i++;
>     }
>     j++;
> }
> return size == INT_MAX ? 0 : size;                 (kabhi theek hua hi nahi = 0)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Minimum Size Subarray Sum, LC-209):** `minLen = 0` (upar wala `size`) se shuru kiya tha
>
> **Raasta:** target = 4, nums = [1, 4, 4]   (sahi jawab: 1).
>
> - Pehli baar window 2 lambi mili: min(0, 2) kitna aaya?
> - Phir 1 lambi mili: min(0, 1) kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 0.
> - Phir 0. Hamesha 0 hi aata (galat).
> - Chhota dhoondhna hai to `INT_MAX` se shuru.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Minimum Size Subarray Sum, LC-209):** chhota karne me `if (sum >= target)` likha tha
>
> **Raasta:** wahi [1, 4, 4], target = 4.
>
> ```
> j = 1     window [1, 4]     sum 5     length 2 likhi, phir 1 nikla
>           window [4]        sum 4     4 >= 4, abhi bhi theek
> ```
>
> - Aur chhota ho sakta tha kya?
> - `if` ne dobara dekha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan, akela [4] = 1 lambi.
> - Nahi, `if` ek hi baar dekhta, jawab 2 aata (galat). `while` chahiye.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: LC-209, nums = [1, 4, 4], target = 4</b> (theek hai tab tak i chalta, j khada)</summary>
>
> ```
> KADAM 1    nums[0] = 1 andar   ->   sum = 1 < 4, abhi theek nahi, sirf j++
>            1    4    4
>            ^
>            i
>            j
>
> KADAM 2    nums[1] = 4 andar   ->   sum = 5 >= 4, theek, ab chhota karo
>            1    4    4
>            ^    ^
>            i    j
>
> KADAM 3    sum = 5 >= 4   ->   pehle likho, phir index 0 nikalo, i++
>            length = j - i + 1 = 1 - 0 + 1 = 2,   size = 2
>            pehle                     ab
>            1    4    4               1    4    4
>            ^    ^                         ^
>            i    j                         i
>                                           j
>            i 0 se 1,  j 1 pe hi KHADA,   sum = 5 - 1 = 4
>
> KADAM 4    sum = 4 >= 4   ->   pehle likho, phir index 1 nikalo, i++
>            length = j - i + 1 = 1 - 1 + 1 = 1,   size = 1
>            pehle                     ab
>            1    4    4               1    4    4
>                 ^                         ^    ^
>                 i                         j    i
>                 j
>            i 1 se 2,  j 1 pe hi KHADA,   sum = 4 - 4 = 0
>            0 < 4, while ruka, ab j++
>
> KADAM 5    nums[2] = 4 andar   ->   sum = 4 >= 4, theek, ab chhota karo
>            1    4    4
>                      ^
>                      i
>                      j
>
> KADAM 6    sum = 4 >= 4   ->   pehle likho, phir index 2 nikalo, i++
>            length = j - i + 1 = 2 - 2 + 1 = 1,   size = 1
>            pehle                     ab
>            1    4    4               1    4    4
>                      ^                         ^
>                      i                         j
>                      j               (i = 3, bahar)
>            i 2 se 3,  j 2 pe hi KHADA,   sum = 4 - 4 = 0
>            0 < 4, while ruka, ab j++
>
> size = 1
> ```
>
> </details>
>
> Ab sirf "kya badla":
> ```
> Subarray Product Less Than K (LC-713)              <- sum ki jagah guna, while ULTA
>     if (k == 0)
>         return 0;
>     int count = 0;
>     int i = 0, j = 0, prod = 1;                    (guna 0 se shuru kiya to sab 0)
>     while (j < nums.size()) {
>         prod *= nums[j];
>         while (prod >= k && i <= j) {              (KHARAB hai tab tak)
>             prod /= nums[i];
>             i++;
>         }
>         count += j - i + 1;                        (while ke BAAD, ginti)
>         j++;
>     }
>     return count;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal: Subarray Product Less Than K (LC-713) ke while me sirf `prod >= k` rakha.** test case: nums = [1, 1, 1], k = 1   (sahi jawab: 0)
> ```
> j = 0   prod 1 >= 1   index 0 nikla   prod 1   i = 1
>         prod 1 >= 1   index 1 nikla   prod 1   i = 2     (index 1 to window me aaya bhi nahi tha)
>         prod 1 >= 1   index 2 nikla   prod 1   i = 3
>         prod 1 >= 1   nums[3], array ke bahar
> ```
>
> - i ko kahan tak hi jaane dena hai?
> - To while me doosri shart kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - j tak hi, uske aage window khaali hai.
> - `i <= j`: poori line `while (prod >= k && i <= j)`.
>
> </details>
>
> **Minimum Size Subarray Sum (LC-209) me ans while ke ANDAR kyun, aur Subarray Product (LC-713) me while ke BAAD kyun?**
>
> **Raasta:** dono ke while ki shart padh.
>
> - Jab tak while chal raha hai, window THEEK hai ya KHARAB?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - LC-209: while chalta tab tak window THEEK. Isliye andar hi likho.
> - LC-713: while chalta tab tak window KHARAB. Theek hoti while ke baad, isliye baad me gino.
>
> </details>

### ▸ MINIMUM SIZE SUBARRAY SUM (LC-209)
**SAWAAL**

Positive numbers.
sum >= target wala sabse chhota subarray, uski length lautao.

**Example 1**
```
Input:  target = 7, nums = [2,3,1,2,4,3]
Output: 2
Kyun:   [4,3] = 7 >= 7, length 2.
        akela koi number 7 tak nahi pahunchta, to 1 length ka nahi milega.
```

**Example 2**
```
Input:  target = 4, nums = [1,4,4]
Output: 1
Kyun:   akela [4] = 4 >= 4, length 1. isse chhota ho hi nahi sakta.
```

**Example 3**
```
Input:  target = 11, nums = [1,1,1,1,1,1,1,1]
Output: 0
Kyun:   poore array ka sum bhi 8 hai, 11 tak nahi pahunchta. koi subarray nahi = 0.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (target = 7)
>
> ```
> nums :  2  3  1  2  4  3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2  ->  [4, 3], jod 7
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> j = 3   jod 8 >= 7    [2,3,1,2] length 4   -> left se 2 nikla: jod 6, ruk
> j = 4   jod 10 >= 7   [3,1,2,4] length 4   -> left se 3 nikla: jod 7, abhi bhi theek
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. j = 4 pe ek nikaal ke ruk jaata to kya chhoot-ta? Left se kab TAK nikaaloge, aur length kab-kab likhoge?
> 2. Sabse chhoti length kis number se shuru karoge, aur koi window bani hi nahi to kya lautaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`while (sum >= target)`:** theek hai tab tak length likho aur chhota karo. Length while ke ANDAR (LAMBA wale me BAAD thi).
> - **`size = INT_MAX` se shuru,** ant me `INT_MAX` hi bacha to 0.
> - (Arpan, 10-Jun, apna `[2,2,4,3]`): "jod target se bada, 2 hata, abhi bhi bada, phir chhota karo, `[4,3]` bacha. Isse pata chala while lagna hai: chhoti se chhoti window chahiye."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> seedha `return size` (koi window na bani to `INT_MAX`)
>
> Shrink me `sum -= nums[i]` bhool gaya: sum kabhi ghata nahi, loop kabhi ruka nahi. Mujhe bataane se mana kiya tha, dry run se khud pakda.
>
> `minLen = 0` se shuru kiya: `min(0, ...)` hamesha 0 deta. `INT_MAX` se shuru.
>
> (3-Jun) shrink me `if` likh raha tha; `while` chahiye, kyunki usse bhi chhoti window mil sakti.
>
> </details>

<br>

> [!IMPORTANT]
> **LONGEST vs SHORTEST (yahi confusion ki JAD -- window BADA chahiye ya CHHOTA):**
>
> LONGEST  (jaise no-repeat): window BADA chahiye -> shrink SIRF jab INVALID ho (validity wapas laane ko) ->
> record BAAHAR (shrink ke BAAD, valid window ki length).
>
> SHORTEST (ye / min-window):  window CHHOTA chahiye -> VALID hote hi record + shrink (chhota karte jao jab tak valid) ->
> record ANDAR (shrink loop ke andar, har step).   <- YE wahi.

**CODE**
```cpp
int minSubArrayLen(int target, vector<int> &nums) {
    int sum = 0;
    int size = INT_MAX;                     // INT_MAX: min se ghatega; koi window na bani to end me 0
    int i = 0, j = 0;
    while (j < nums.size()) {
        sum += nums[j];                     // window add (expand)
        // ★ ULTA: theek hai tab tak chhota karo, ans ANDAR nikaalne se pehle
        while (sum >= target) {             // VALID hote hi -> record + SHRINK (aur chhota dhoondo)
            size = min(size, j - i + 1);    //   record ANDAR (shrink loop ke andar)
            sum -= nums[i];                 //   left shrink
            i++;
        }
        j++;                                // shrink loop ke BAHAR: har j pe ek baar aage
    }
    return size == INT_MAX ? 0 : size;      // koi valid window nahi -> 0 · target=11, [1,1,1] -> 0
}
```

**Milte-julte (mann ho to):** LC-862 Shortest Subarray with Sum at Least K (minus number, dhaancha alag)



<br>

<p align="center">████████████████</p>

<br>

### ▸ SUBARRAY PRODUCT LESS THAN K (LC-713)
**SAWAAL**

Positive numbers.
Kitne subarray jinka guna k se kam.

**Example 1**
```
Input:  nums = [10,5,2,6], k = 100
Output: 8
Kyun:   4 akele: [10] [5] [2] [6]
        do wale: [10,5]=50, [5,2]=10, [2,6]=12
        teen wala: [5,2,6]=60
        4 + 3 + 1 = 8.  [10,5,2]=100, 100 se kam nahi, nahi gina.
```

**Example 2**
```
Input:  nums = [1,2,3], k = 0
Output: 0
Kyun:   positive numbers ka guna kam se kam 1, kabhi 0 se kam nahi. = 0.
```

**Example 3**
```
Input:  nums = [1,1,1], k = 2
Output: 6
Kyun:   har subarray ka guna 1 < 2, saare gine:
        length 1: 3,  length 2: 2,  length 3: 1.  = 6.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 100)
>
> ```
> nums :  10  5  2  6
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 8  ->  [10] [5] [2] [6] [10,5] [5,2] [2,6] [5,2,6]
>        ([10,5,2] = 100, kam nahi)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> j = 0   10   guna 10          yahan khatam: [10]             +1
> j = 1   5    guna 50          yahan khatam: [5] [10,5]       +2
> j = 2   2    guna 100 >= k    kharab -> left se 10 nikla, guna 10, window [5,2]
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. j = 2 pe window theek hone ke baad yahan khatam hone wale theek kitne? Window ki length se rishta? j = 3 tak jod, 8 aaya?
> 2. Guna kis number se shuru karoge? Aur left se kab tak nikaaloge, sirf guna dekh ke ya kuch aur bhi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`count += j - i + 1`:** 1 + 2 + 2 + 3 = 8.
> - **`prod = 1` se shuru** (0 se sab 0).
> - **`while (prod >= k && i <= j)`:** i, j se aage na bhaage. **k = 0** pe seedha 0.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> shrink ki shart sirf `prod >= k` (`i <= j` bina) · `k = 0` ka check nahi
>
> "Isme while hai, par ye to fixed lagta, if kyun nahi?" Window ka size fixed nahi: prod >= k hai tab tak chhota karte jao = while.
>
> </details>

<br>

> [!WARNING]
> **▸ COPY PE CHALA: DONO ME `k` HAI, PAR MATLAB ALAG**
>
> ```
> Max Sum of K             nums = [2, 1, 5]      k = 2
> Subarray Product < K     nums = [1, 1, 10]     k = 10
> ```
>
> Dono me window ki bracket bana ke chala.
>
> - Pehle me window kitni badi rehti? `k` se kya rishta?
> - Doosre me `k` se kya milate ho, length ya guna?
> - Doosre me j = 2 pe kitne nikaalne pade?
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> - Pehle me hamesha 2 badi. `k` = SIZE, tay hai. Ek juda, ek nikla -> IF.
> - Doosre me guna. `k` = product ki LIMIT, size nahi -> WHILE.
> - j = 2 pe teen baar:
>
> ```
> 10 aaya          prod 10      10 >= 10
> 1 nikla          prod 10      abhi bhi 10 >= 10
> 1 nikla          prod 10      abhi bhi 10 >= 10
> 10 nikla         prod 1       ab ruke, window khaali
> ```
>
> Same letter `k`, alag matlab.
>
> </details>

<br>

> [!IMPORTANT]
> **GINTI KYUN (j-i+1):**  window [i..j] valid hai, to j pe KHATAM hone wale ye sab bhi valid:
> [j], [j-1..j], ... [i..j]  =  j-i+1 subarray  (ye ginti bahut count-Q me lagti)

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

```
DRY-RUN [10,5,2,6], k=100:
    j=0  prod 10               window [10]          +1   count 1
    j=1  prod 50               window [10,5]        +2   count 3
    j=2  prod 100 >= 100 -> 10 hatao, prod 10       +2   count 5   ([5,2],[2])
    j=3  prod 60               window [5,2,6]       +3   count 8
```

</details>

**CODE**
```cpp
int numSubarrayProductLessThanK(vector<int> &nums, int k) {
    if (k == 0)
        return 0;                           // nums >=1: product kabhi < 0 nahi, koi subarray nahi
    int count = 0;
    int i = 0, j = 0, prod = 1;             // guna 1 se shuru, 0 se sab 0
    while (j < nums.size()) {
        prod *= nums[j];
        // ★ i <= j: [1,1,1], k=1 pe i bahar bhaagta
        while (prod >= k && i <= j) {       // INVALID (prod >= k) -> shrink
            prod /= nums[i];                // left wala guna se bahar: divide karo
            i++;                            // divide ke BAAD hi left aage
        }
        // ★ j pe khatam hone wale saare: [j], [j-1..j] .. [i..j]
        count += j - i + 1;
        j++;                                // count ke BAAD aage badho
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-2302 Count Subarrays With Score Less Than K



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: CHHOTI GINTI (SUM / GUNA)  ────────────</b></p>

<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: FIXED SIZE K  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Max Sum of K (fixed) -> Maximum Points You Can Obtain from Cards (LC-1423).**
>
> Dhaancha (tera hi code): size FIX hai, isliye while ki jagah IF
> ```
> Max Sum of K
>     int sum = 0;
>     int maxSum = INT_MIN;
>     int i = 0, j = 0;
>     while (j < nums.size()) {
>         sum += nums[j];
>         if (j - i + 1 >= k) {
>             maxSum = max(maxSum, sum);
>             sum -= nums[i];
>             i++;
>         }
>         j++;
>     }
>     return maxSum;
>
>
> Maximum Points You Can Obtain from Cards (LC-1423)                <- upar wala, bas ULTA socho
>     edges se k uthaye  =  beech ki (n - k) wali subarray CHHOD di
>
>     int Total = 0;
>     for (int i = 0; i < nums.size(); i++)
>         Total += nums[i];                          (saare card ka jod)
>     if (nums.size() - k == 0)
>         return Total;                              (saare card uthaye)
>     int minSum = minSumK(nums, nums.size() - k);
>     return Total - minSum;
>
>     minSumK = upar wala Max Sum of K hi, bas do line:
>         int minSum = INT_MAX;
>         minSum = min(minSum, sum);
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal 1: Max Sum of K me `maxSum = 0` se shuru kiya.** test case: nums = [-1, -2, -3], k = 2   (sahi jawab: -3)
> ```
> [-1, -2]   sum -3   max(0, -3) = 0
> [-2, -3]   sum -5   max(0, -5) = 0
> jawab 0   (GALAT, 0 kisi window ka sum hai hi nahi)
> ```
>
> - Sahi -3 aane ke liye maxSum kis se shuru?
> - minSumK me minSum kis se?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `maxSum = INT_MIN`.
> - `minSum = INT_MAX`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Maximum Points You Can Obtain from Cards, LC-1423):** har edge se k samajh ke beech ki window `n - 2k` li thi
>
> **Raasta:** cardPoints = [1, 2, 3, 4, 5, 6, 1], k = 3. Front se 2 aur back se 1 uthao.
>
> - Haath me KUL kitne card?
> - Table pe beech me kitne bache?
> - Galat wala `n - 2k` kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kul 3, dono edge milake.
> - 7 - 3 = 4 bache.
> - 7 - 6 = 1 aaya (galat). Isliye window `n - k`.
>
> </details>
>
> **Jaal 2: Cards (LC-1423) me saare card uthaye.** test case: cardPoints = [9, 7, 7, 9, 7, 7, 9], k = 7   (sahi jawab: 55)
> ```
> n - k == 0 ka check nahi tha:
> n - k = 0  ->  minSumK(nums, 0) bulaya
> j - i + 1 >= 0  har baar sach  ->  ek-ek card hi window ban gaya
> sabse chhota card 7  ->  minSum = 7
> 55 - 7 = 48   (GALAT)
> ```
>
> - Kuch chhoda hi nahi, to minSumK bulana tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi bulana. `n - k == 0` ho to seedha `return Total`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: Cards (LC-1423), cardPoints = [1, 2, 3, 4, 5, 6, 1], k = 3</b> (beech ki n - k wali window khiskti)</summary>
>
> ```
>            window = n - k = 7 - 3 = 4      Total = 22
>
> KADAM 1    j 0 se 3 tak chala, window poori:   sum = 1 + 2 + 3 + 4 = 10
>            size = j - i + 1 = 3 - 0 + 1 = 4,   minSum = 10
>            pehle                             ab
>            1   2   3   4   5   6   1         1   2   3   4   5   6   1
>            ^           ^                         ^           ^
>            i           j                         i           j
>            index 0 nikla, sum = 10 - 1 = 9,   i 0 se 1,  j 3 se 4
>
> KADAM 2    nums[4] = 5 andar:   sum = 2 + 3 + 4 + 5 = 14
>            size = j - i + 1 = 4 - 1 + 1 = 4,   minSum = 10
>            pehle                             ab
>            1   2   3   4   5   6   1         1   2   3   4   5   6   1
>                ^           ^                         ^           ^
>                i           j                         i           j
>            index 1 nikla, sum = 14 - 2 = 12,   i 1 se 2,  j 4 se 5
>
> KADAM 3    nums[5] = 6 andar:   sum = 3 + 4 + 5 + 6 = 18
>            size = j - i + 1 = 5 - 2 + 1 = 4,   minSum = 10
>            pehle                             ab
>            1   2   3   4   5   6   1         1   2   3   4   5   6   1
>                    ^           ^                         ^           ^
>                    i           j                         i           j
>            index 2 nikla, sum = 18 - 3 = 15,   i 2 se 3,  j 5 se 6
>
> KADAM 4    nums[6] = 1 andar:   sum = 4 + 5 + 6 + 1 = 16
>            size = j - i + 1 = 6 - 3 + 1 = 4,   minSum = 10
>            pehle                             ab
>            1   2   3   4   5   6   1         1   2   3   4   5   6   1
>                        ^           ^                         ^
>                        i           j                         i
>                                              (j = 7, bahar)
>            index 3 nikla, sum = 16 - 4 = 12,   i 3 se 4,  j 6 se 7
>
> minSum = 10,   jawab = Total - minSum = 22 - 10 = 12
> ```
>
> </details>

### ▸ MAX SUM OF K (FIXED)
**SAWAAL**

Har size-k window ka sum, sabse bada.

**Example 1**
```
Input:  nums = [2,1,5,1,3,2], k = 3
Output: 9
Kyun:   [2,1,5] = 8,  [1,5,1] = 7,  [5,1,3] = 9,  [1,3,2] = 6.
        sabse bada 9 (5+1+3).
```

**Example 2**
```
Input:  nums = [1,9,-1,-2,7,3,-1,2], k = 4
Output: 13
Kyun:   size-4 window ke sum: 7, 13, 7, 7, 11.
        sabse bada 13 = [9,-1,-2,7].
```

**Example 3**
```
Input:  nums = [5], k = 1
Output: 5
Kyun:   ek hi window [5], sum 5.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 3)
>
> ```
> nums :  2  1  5  1  3  2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 9  ->  [5, 1, 3]   (baaki jod 8, 7, 6)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> j = 2   [2,1,5]   jod 8   window poori -> 8 likh, left se 2 nikla
> j = 3   [1,5,1]   jod 7   -> 7 likh, left se 1 nikla
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har j pe left se kitne nikle, ek ya baar-baar? To `if` ya `while`?
> 2. Window poori kab maanoge, aur jod pehle likhoge ya pehle left nikaaloge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **size fix -> `if (j - i + 1 >= k)`:** ek juda, ek nikla.
> - **order:** pehle `maxSum = max(maxSum, sum)`, phir `sum -= nums[i]; i++`.
> - **`maxSum = INT_MIN` se shuru** (sab minus ho to 0 galat), aur ant me `return maxSum`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `maxSum = 0` (sab negative pe 0 aata)
>
> (8-Jun) `return maxSum` likhna bhool gaya (crash) · max ka check galat order me: sirf pehli window pakdi, 8 aaya, sahi 9. Dry run se khud pakda.
>
> </details>

**CODE**
```cpp
int maxSumK(vector<int> &nums, int k) {
    int sum = 0;
    // ★ 0 se shuru kiya to [-1,-2,-3], k=2 -> 0, sahi -3
    int maxSum = INT_MIN;                   // INT_MIN: sab negative ho to bhi sahi max
    int i = 0, j = 0;
    while (j < nums.size()) {
        sum += nums[j];                     // j pe add
        if (j - i + 1 >= k) {               // IF: size fix, ek juda to ek nikla
            maxSum = max(maxSum, sum);      // FULL window -> record
            sum -= nums[i];                 // phir 1 remove
            i++;
        }
        j++;
    }
    return maxSum;
}
```

**Milte-julte (mann ho to):** LC-643 Maximum Average Subarray I · LC-1343 Number of Sub-arrays of Size K and Average Greater than or Equal to Threshold



<br>

<p align="center">████████████████</p>

<br>

### ▸ MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS (LC-1423)
**SAWAAL**

Dono edges se kul k card lo, sum sabse bada.

**Example 1**
```
Input:  cardPoints = [1,2,3,4,5,6,1], k = 3
Output: 12
Kyun:   front se 3:            1+2+3 = 6
        front 2 + back 1:      1+2+1 = 4
        front 1 + back 2:      1+6+1 = 8
        back se 3:             5+6+1 = 12   <- sabse bada
```

**Example 2**
```
Input:  cardPoints = [2,2,2], k = 2
Output: 4
Kyun:   koi bhi 2 card lo, 2+2 = 4.
```

**Example 3**
```
Input:  cardPoints = [9,7,7,9,7,7,9], k = 7
Output: 55
Kyun:   k = poori length, saare card lene padenge. kul jod = 55.
```

**Example 4**
```
Input:  cardPoints = [1,1000,1], k = 1
Output: 1
Kyun:   sirf edge se le sakte: pehla 1 ya aakhri 1.
        beech ka 1000 edge pe nahi, use nahi le sakte.
```

**SAAR**

```
Q: sirf DONO ENDS (front/back) se TOTAL k cards lo -> unka sum MAXIMIZE.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX SUM OF K ka bhai.
- Max sum of k me lagaatar k ka sabse bada jod tha. Yahan liye hue card lagaatar hain? jo nahi liye, wo kaise pade hain?
- copy pe [5,1,1,5], k = 2 chala: edges se 2 lene ke saare tarike likh, har tarike me bache card kahan aur kitne?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 3, edges se kul 3 card)
>
> ```
> card :  1  2  3  4  5  6  1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 12  ->  peeche se 5 + 6 + 1
> ```
>
> **▸ CODE KI TARAH CHAL** (har tarika: liye [ ], aur BACHE)
>
> ```
> shuru 3              [1 2 3] 4 5 6 1      liye 6    bache: 4 5 6 1
> shuru 2 + aakhri 1   [1 2] 3 4 5 6 [1]    liye 4    bache: 3 4 5 6
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har tarike me bache card kitne, kahan baithe, lagaataar hain? Wo ginti 7 aur 3 se kaise niklegi?
> 2. Saare card ka jod 22. Liye sabse bada chahiye, to bache ka jod kaisa chahiye, aur us pe upar ki kaunsi window?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **bache = beech ki lagaataar window, size `L - k` = 4.**
> - **us window ka MIN jod** (upar MAX SUM OF K, max ki jagah min) = 10 -> 22 - 10 = 12.
> - **k = L** ho to window bachi hi nahi: seedha Total.
> - (Arpan, 24-Aug): "mast question, L-k pakda. Main baar-baar L-2k kar raha tha, hahaha. Ab DSA se wo dar khatam, ab pyaar."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> sirf peeche se k card (aage + peeche mila ke) · har edge se k, window `L - 2k` (kul k hi) · liye hue card pe seedha SW (wo lagaatar nahi)
>
> </details>

<details><summary>RECOGNITION + DRY RUN (dry run ke baad khol)</summary>

> **★ RECOGNITION (jab question AISE sound kare):** "dono end se k cards lo, sum MAX" -> ye SIGNAL hai.
>
> k UTHANE ki tension MAT lo -> ULTA jo BACHTA hai (beech ka L-k) usko MIN kar do -> answer apne-aap.
>
> flip ke baad "ye problem THA HI NAHI" -> plain MAX-SUM-K ki MIN-version + (Total - min). bas.

**DRY RUN: [1,2,3,4,5,6,1], k=3 -> 12**
```
cards:   1  2  3  4  5  6  1          7 card, 3 lene hain, sirf edges se        [ ] = liye

L - k KYUN:  3 card edges se lene ke saare tarike

  tarika 1:  [1  2  3] 4  5  6  1       bache: 4 5 6 1 = 16    liye = 22 - 16 = 6
  tarika 2:  [1  2] 3  4  5  6 [1]      bache: 3 4 5 6 = 18    liye = 22 - 18 = 4
  tarika 3:  [1] 2  3  4  5 [6  1]      bache: 2 3 4 5 = 14    liye = 22 - 14 = 8
  tarika 4:   1  2  3  4 [5  6  1]      bache: 1 2 3 4 = 10    liye = 22 - 10 = 12   <- sabse bada

  har tarike me BACHE = 7 - 3 = 4 card, hamesha BEECH me, LAGAATAR   ->  window size = L - k = 4

MINIMUM KYUN:  saare card ka jod (Total = 22) fix hai, badalta nahi.
               liye + bache = 22   ->   liye = 22 - bache
               bache jitna KAM, liye utna ZYADA   (bache 10 -> liye 12 · bache 18 -> liye 4)
               isliye bache ka MINIMUM dhoondho, liye apne aap MAXIMUM.

  minSumK(nums, 4) = upar wala MAX SUM OF K (FIXED) hi hai, bas max ki jagah MIN.
  yahan isliye aaya: tujhe size 4 ki window ka MINIMUM chahiye = 10

answer = Total - minSum = 22 - 10 = 12   (tarika 4: peeche ke 5 + 6 + 1)
```

> = MAX-SUM-SIZE-K (pattern-01) ka cousin -- SAME fixed-window mechanic, bas 3 DELTA:
> (a) window size = L-k  (b) MAX ki jagah MIN dhoondho  (c) answer = Total - min.

</details>

**FAMILY:** fixed-size SW + COMPLEMENT trick ("kya NAHI liya" gino). trap = k cards TOTAL (dono end milake), na har end se k.

**CODE**
```cpp
int minSumK(vector<int> &nums, int k) {
    int sum = 0;
    int minSum = INT_MAX;
    int i = 0, j = 0;
    while (j < nums.size()) {
        sum += nums[j];
        if (j - i + 1 >= k) {
            minSum = min(minSum, sum);
            sum -= nums[i];
            i++;
        }
        j++;
    }
    return minSum;
}

int maxScore(vector<int> &nums, int k) {
    int Total = 0;
    for (int i = 0; i < nums.size(); i++)
        Total += nums[i];
    if (nums.size() - k == 0)
        return Total;                       // saare card liye
    // ★ jo NAHI liye wo beech ki lagaatar window (size n-k)
    int minSum = minSumK(nums, nums.size() - k);
    return Total - minSum;
}
```

**Milte-julte (mann ho to):** LC-1658 Minimum Operations to Reduce X to Zero



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: FIXED SIZE K  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): CONTAINS DUPLICATE II, k ki window me set ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: k ki window ka set; naya number set me pehle se mila = true; window k se badi hui to purana set se nikalo; check ke BAAD daalo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Contains Duplicate II (LC-219)
> if (k <= 0)
>     return false;
> int i = 0, j = 0;
> unordered_set<int> st;
> while (j < nums.size()) {
>     if (st.count(nums[j]) > 0)                     (PEHLE check)
>         return true;
>     if (j - i + 1 > k) {                           (window k se badi)
>         st.erase(nums[i]);
>         i++;
>     }
>     st.insert(nums[j]);                            (PHIR daalo)
>     j++;
> }
> return false;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal: k = 0 ka check nahi likha.** test case: nums = [4, 4], k = 0   (sahi jawab: false, farak 1 > 0)
> ```
> j = 0   4 set me nahi
>         window 1 > 0  ->  index 0 nikala, i = 1
>         phir 4 daala                               set = {4}
> j = 1   4 set me mila  ->  true   (GALAT)
> ```
>
> - k = 0 pe do alag index ki jodi ban bhi sakti hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi. Loop se PEHLE hi: `if (k <= 0) return false;`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Contains Duplicate II, LC-219):** pehle `insert` kiya, phir `count` dekha
>
> **Raasta:** nums = [1, 2, 3, 1, 2, 3], k = 2   (sahi jawab: false). j = 0 pe 1 set me daala, phir poocha "1 set me hai?"
>
> - Kaun mila: koi purana 1, ya khud?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Khud hi mil gaya, pehle hi kadam pe true (galat).
> - Pehle `count` dekho, phir `insert`.
>
> </details>

### ▸ CONTAINS DUPLICATE II (LC-219)
**SAWAAL**

Do barabar number jinka index ka farak <= k.
Aisi jodi hai to true, warna false.

**Example 1**
```
Input:  nums = [1,2,3,1], k = 3
Output: true
Kyun:   index 0 aur 3 dono pe 1, farak 3 <= 3.
        (k = 0 hota to |i-j| <= 0 matlab same index, jodi ban hi nahi sakti.)
```

**Example 2**
```
Input:  nums = [1,0,1,1], k = 1
Output: true
Kyun:   index 2 aur 3 dono pe 1, farak 1 <= 1.
```

**Example 3**
```
Input:  nums = [1,2,3,1,2,3], k = 2
Output: false
Kyun:   1 (index 0, 3), 2 (index 1, 4), 3 (index 2, 5): har jodi ka farak 3.
        3 > 2, koi jodi nahi chalti.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX SUM OF K ka bhai.
- Max sum of k me window ka sum rakha. Yahan window me kya rakhoge ki "ye number pichhle k me dikha?" turant pata chale?
- copy pe [1,2,1], k = 1 chala: har j pe window me kaun-kaun hai, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 3)
>
> ```
> nums :  1  2  3  1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true  ->  index 0 aur 3 pe 1, farak 3 <= 3
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> j = 0   1   pichhle k me dikha? nahi     rakh: 1
> j = 1   2   nahi                         rakh: 1 2
> j = 2   3   nahi                         rakh: 1 2 3
> j = 3   1   pichhle k me dikha?  ...
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "Pehle dikha ya nahi" turant bata de: kaunsa DS? Aur j = 0 pe pehle dekhoge ya pehle rakhoge?
> 2. Rakhe hue me sirf pichhle k hi rehne chahiye: window kitni lambi hone pe left wala nikaaloge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **set:** `st.count(nums[j])`, j = 3 pe 1 mila -> true.
> - **check PEHLE, daalo BAAD:** warna number khud se hi mil jaata.
> - **`if (j - i + 1 > k)`** pe left nikaalo (size fix -> if). **k = 0** pe seedha false.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `k = 0` alag nahi sambhala (`[4,4], k=0` pe true) · pehle `insert`, phir `count` (khud se hi match)
>
> </details>

**CODE**
```cpp
bool containsNearbyDuplicate(vector<int> &nums, int k) {
    if (k <= 0)
        return false;                       // [4,4], k=0 -> false
    int i = 0, j = 0;
    unordered_set<int> st;
    while (j < nums.size()) {
        if (st.count(nums[j]) > 0)
            return true;                    // check PEHLE
        if (j - i + 1 > k) {
            st.erase(nums[i]);
            i++;
        }
        // ★ check ke BAAD daalo, warna khud se hi match
        st.insert(nums[j]);
        j++;
    }
    return false;
}
```

**Milte-julte (mann ho to):** LC-217 Contains Duplicate · LC-220 Contains Duplicate III

<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: ZAROORAT WALA MAP  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Minimum Window Substring (LC-76) -> Number of Substrings Containing All Three Characters (LC-1358).**
>
> Dhaancha (tera hi code): `mp` = abhi kitne CHAHIYE, `count` = kitne baaki
> ```
> Minimum Window Substring (LC-76)
>     for (auto &it : t)
>         mp[it]++;
>     int i = 0, j = 0, count = t.size(), minLen = INT_MAX, index = 0;
>     while (j < s.size()) {
>         if (mp[s[j]] > 0)                          (zaroorat wala aaya)
>             count--;
>         mp[s[j]]--;
>         while (count == 0) {                       (sab mil gaye)
>             int len = j - i + 1;
>             if (len < minLen) {                    (pehle likho, phir chhota karo)
>                 minLen = len;
>                 index = i;
>             }
>             mp[s[i]]++;
>             if (mp[s[i]] > 0)                      (zaroorat wala gaya)
>                 count++;
>             i++;
>         }
>         j++;
>     }
>     return minLen == INT_MAX ? "" : s.substr(index, minLen);
>
>
> Number of Substrings Containing All Three Characters (LC-1358)    <- upar wala, bas
>     t = "abc", ans = 0
>     while (count == 0) ke andar record NAHI
>     while ke BAAD:  ans += i;                      (i se pehle ke saare shuru = sahi)
>     return ans;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Minimum Window (LC-76): `mp[s[j]]--` ko if ke ANDAR rakha, sirf zaroorat wale pe ghataya.** test case: s = "ADOBECODEBANC", t = "ABC"
> ```
> j = 1           D aaya, zaroorat ka nahi   mp[D] = 0 hi raha
> j = 7           D phir aaya                mp[D] = 0 hi raha
> window 1..10    i = 1 pe D nikla           mp[D] = 1 > 0  ->  count = 1
>                 "D chahiye"   (GALAT, t me D hai hi nahi)
> ant me "ADOBEC" lauta, sahi "BANC"
> ```
>
> Ab if ke BAHAR rakh ke chala:
>
> - Do D aane ke baad mp[D] kitna?
> - Ek D nikla to kitna? 0 se bada hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - -2.
> - -1. 0 se bada nahi hua, to count nahi badha.
> - Isliye `mp[s[j]]--` if ke BAHAR, `count--` sirf if ke andar.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Number of Substrings Containing All Three Characters, LC-1358):** `ans += j - i + 1` likha tha
>
> **Raasta:** s = "abc"   (sahi jawab: 1).
>
> ```
> j = 0     window "a"     i = 0     j - i + 1 = 1 jud gaya
> j = 2     while ke baad  i = 1
> ```
>
> - j = 0 wale "a" me b, c hain kya?
> - j = 2 pe teeno wale kitne start the?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, 1 galat juda.
> - Sirf index 0, yaani 1 start. Aur `i` bhi 1 hai.
> - Isliye while ke BAAD `ans += i`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: LC-1358, s = "aaacb"</b> (while ke baad i kahan khada, isliye ans += i)</summary>
>
> ```
>            shuru:   mp a = 1, b = 1, c = 1,   count = 3
>
> KADAM 1    j = 0, a aaya   ->   zaroorat ka tha, count ghata
>            mp a = 0, b = 1, c = 1,   count = 2
>            pehle                     ab
>            a   a   a   c   b         a   a   a   c   b
>            ^                         ^   ^
>            i                         i   j
>            j
>            ans += i = 0   ->   ans = 0,   i 0 pe hi KHADA,  j 0 se 1
>
> KADAM 2    j = 1, a aaya   ->   zaroorat ka nahi, count wahi
>            mp a = -1, b = 1, c = 1,   count = 2
>            pehle                     ab
>            a   a   a   c   b         a   a   a   c   b
>            ^   ^                     ^       ^
>            i   j                     i       j
>            ans += i = 0   ->   ans = 0,   i 0 pe hi KHADA,  j 1 se 2
>
> KADAM 3    j = 2, a aaya   ->   zaroorat ka nahi, count wahi
>            mp a = -2, b = 1, c = 1,   count = 2
>            pehle                     ab
>            a   a   a   c   b         a   a   a   c   b
>            ^       ^                 ^           ^
>            i       j                 i           j
>            ans += i = 0   ->   ans = 0,   i 0 pe hi KHADA,  j 2 se 3
>
> KADAM 4    j = 3, c aaya   ->   zaroorat ka tha, count ghata
>            mp a = -2, b = 1, c = 0,   count = 1
>            pehle                     ab
>            a   a   a   c   b         a   a   a   c   b
>            ^           ^             ^               ^
>            i           j             i               j
>            ans += i = 0   ->   ans = 0,   i 0 pe hi KHADA,  j 3 se 4
>
> KADAM 5    j = 4, b aaya   ->   zaroorat ka tha, count ghata
>            mp a = -2, b = 0, c = 0,   count = 0
>            a   a   a   c   b
>            ^               ^
>            i               j
>            teeno mil gaye, ab i nikalna shuru
>
> KADAM 6    index 0 wala a nikla   ->   mp a = -1, 0 se bada nahi, teeno ab bhi andar
>            pehle                     ab
>            a   a   a   c   b         a   a   a   c   b
>            ^               ^             ^           ^
>            i               j             i           j
>            i 0 se 1,  j 4 pe hi KHADA
>
> KADAM 7    index 1 wala a nikla   ->   mp a = 0, 0 se bada nahi, teeno ab bhi andar
>            pehle                     ab
>            a   a   a   c   b         a   a   a   c   b
>                ^           ^                 ^       ^
>                i           j                 i       j
>            i 1 se 2,  j 4 pe hi KHADA
>
> KADAM 8    index 2 wala a nikla   ->   mp a = 1, 0 se bada, count = 1, while ruka
>            pehle                     ab
>            a   a   a   c   b         a   a   a   c   b
>                    ^       ^                     ^   ^
>                    i       j                     i   j
>            i 2 se 3,  j 4 pe hi KHADA
>            while ke BAAD   ->   ans += i   ->   ans = 3
>            i ke pehle ke start:  index 0, 1, 2  =  3  =  i
>
> ans = 3
> ```
>
> </details>

### ▸ MINIMUM WINDOW SUBSTRING (LC-76, Hard)
**SAWAAL**

s ki sabse chhoti window jisme t ke saare character utni hi baar hon jitni baar t me hain
(count ke saath; t="AA" ho to do A chahiye).
Na mile to "".

**Example 1**
```
Input:  s = "ADOBECODEBANC", t = "ABC"
Output: "BANC"
Kyun:   "ADOBEC" (6) bhi A, B, C rakhta hai, par "BANC" (4) sabse chhota.
```

**Example 2**
```
Input:  s = "a", t = "a"
Output: "a"
Kyun:   poori s hi t hai, "a".
```

**Example 3**
```
Input:  s = "a", t = "aa"
Output: ""
Kyun:   t me do 'a' chahiye, s me ek hi 'a' hai. window ban hi nahi sakti = "".
```

**FAMILY** need-map + COUNT (t ke SAARE char chahiye -- --/++ MIRROR):
LC-76 + LC-1358 ka EXPAND+SHRINK bilkul SAME. FARAK = answer KAHAN (LC-76 loop-ANDAR · LC-1358 loop-BAAD).

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **MIK ki video wala board yaad kar** ([Minimum Window Substring, codestorywithMIK](https://www.youtube.com/watch?v=3Bp3OVD1EGc)): upar `s` ki patti, uspe `i` aur `j` ke teer, side me `t = "ABC" <- CountRequired` circle me, kone me MAP ki table jo har kadam pe badalti. "j safar pe nikla", "i rescue pe aaya", "j bhaiya, bacha-khucha dhoondh ke lao".
>
> **▸ COPY PE LIKH**
>
> ```
> s:  0 1 2 3 4 5 6 7 8 9 10 11 12
>     A D O B E C O D E B A  N  C          t = "ABC"
>
> Patti ke neeche do cheezein bana (MIK jaisi):
>   1. kone me MAP ki table: t ke har character ki ginti
>   2. side me circle: CountRequired = ?  (t me kitne character chahiye)
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> "BANC"   ("ADOBEC" me bhi teeno, par length 6)
> ```
>
> **▸ CODE KI TARAH CHAL** (copy pe, ek-ek character)
>
> ```
> KADAM 1 - j ko safar pe bhej (j = 0 se)
>   Har character pe copy pe do kaam:
>     (a) "kya ye CHAHIYE?"  map me > 0 hai?  haan -> circle me kya karega?
>     (b) map me iski ginti kya karega? (D, O jaisa naya aaye to table me nayi row bana)
>   Jaise hi circle 0 ho -> RUK. Window pe dabba bana, length likh.
>
> KADAM 2 - i ko rescue pe bhej (window chhoti karo)
>   Length likh, phir jo character bahar gaya uski ginti map me badal.
>   Kab circle phir badhega? Wahin i ko rok.
>
> KADAM 3 - j ko phir bhej ("jo chhoota, dhoondh ke la")
>   Phir KADAM 1, phir KADAM 2... jab tak j patti ke bahar na nikle.
>   Har baar length + start index likhte chal. Sabse chhoti kaunsi?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. t ke har character ki baaki zaroorat kahan rakhoge? D, O ki entry me kya likhoge, aur nikalte waqt D "chahiye" ban jaana chahiye?
> 2. Window theek hote hi kab tak chhota karoge, aur length kab likhoge? (j = 12 pe `"ODEBANC"` se `"BANC"` tak chala.)
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ek map me t ki ginti + `count = t.size()`:** aaya `--`, gaya `++` (MIRROR).
> - **`mp[s[j]]--` if ke BAHAR:** D, O bhi minus me jaate, isliye nikalte waqt kabhi "chahiye" nahi bante.
> - **`while (count == 0)`:** pehle length likho, phir nikaalo. Koi window na bani to `""`.
> - **start index yaad rakho, substr sirf ANT me ek baar** (MIK: beech me baar-baar substr = slow).
>
> Pehle yahan ye teen line thi (t ka kya abhi CHAHIYE):
> ```
> j = 0   A   chahiye: B, C
> j = 3   B   chahiye: C            (D, O beech me aaye, t me hain hi nahi)
> j = 5   C   kuch nahi chahiye     "ADOBEC" length 6 -> left se A nikla, A phir chahiye
> ```
>
> </details>
>
> <details><summary>MIK ki video wali POORI kahani (copy wala dry run ke baad khol)</summary>
>
> ```
> PEHLE DO NIYAM (bas yahi poora code hai)
>
>   j ka kaam (dhoondhna):  har character se poochho, "kya tum humein CHAHIYE?"
>                           map me > 0 hai  ->  haan, chahiye tha  ->  CountRequired--
>                           aur har haal me us character ki ginti --
>                           (D, O jaise faltu bhi minus me jaate: -1 matlab "nahi chahiye")
>
>   i ka kaam (rescue):     CountRequired = 0 hote hi window mil gayi -> length likho
>                           jo nikla uski ginti ++
>                           > 0 ho gayi = "arre, ye to chahiye tha!" -> CountRequired++, i ruk jaata
>
> BOARD:   0 1 2 3 4 5 6 7 8 9 10 11 12
>      s = A D O B E C O D E B A  N  C        t = "ABC"   CountRequired = (3)
>
> Map shuru:   A:1  B:1  C:1
>
> SCENE 1 - j safar pe nikla
>   j=0  A  chahiye?  haan   A:1->0    CountRequired = 2
>   j=1  D  chahiye?  nahi   D:0->-1
>   j=2  O  chahiye?  nahi   O:0->-1
>   j=3  B  chahiye?  haan   B:1->0    CountRequired = 1
>   j=4  E  chahiye?  nahi   E:0->-1
>   j=5  C  chahiye?  haan   C:1->0    CountRequired = 0   <- window mil gayi!
>
> SCENE 2 - i rescue pe aaya
>   window 0..5 "ADOBEC" = 6   (sabse chhota abhi, start 0)
>   i=0  A nikla   A:0->1   > 0 ho gaya = "ye to chahiye tha!"   CountRequired = 1
>   i ruk gaya. "j bhaiya, aage jao, A dhoondh ke lao."
>
> SCENE 3 - j phir nikla
>   j=6  O  nahi   O:-1->-2
>   j=7  D  nahi   D:-1->-2
>   j=8  E  nahi   E:-1->-2
>   j=9  B  nahi   B:0->-1      (B to pehle se window me hai, ye extra)
>   j=10 A  haan   A:1->0     CountRequired = 0   <- window mil gayi!
>
> SCENE 4 - i rescue pe aaya
>   window 1..10 = 10    i=1  D nikla  D:-2->-1   faltu tha, chalo aage
>   window 2..10 =  9    i=2  O nikla  O:-2->-1   faltu tha
>   window 3..10 =  8    i=3  B nikla  B:-1->0    0 hi hua, > 0 nahi (doosra B abhi andar hai)
>   window 4..10 =  7    i=4  E nikla  E:-2->-1   faltu tha
>   window 5..10 =  6    i=5  C nikla  C:0->1     > 0 = "ye to chahiye tha!"   CountRequired = 1
>   6 se chhota nahi mila. i ruk gaya. "j bhaiya, C dhoondh ke lao."
>
> SCENE 5 - j phir nikla
>   j=11 N  nahi   N:0->-1
>   j=12 C  haan   C:1->0     CountRequired = 0   <- window mil gayi!
>
> SCENE 6 - i rescue pe aaya
>   window 6..12 "ODEBANC" = 7   i=6  O nikla  O:-1->0
>   window 7..12 "DEBANC"  = 6   i=7  D nikla  D:-1->0
>   window 8..12 "EBANC"   = 5   NAYA CHHOTA, start 8    i=8  E nikla  E:-1->0
>   window 9..12 "BANC"    = 4   NAYA CHHOTA, start 9    i=9  B nikla  B:0->1  "chahiye tha!"  CountRequired = 1
>   "j bhaiya, aage jao"... j bahar = safar khatam.
>
> JAWAB:  start 9, length 4  ->  s.substr(9, 4) = "BANC"
> ```
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `mp[s[j]]--` `if` ke andar (t me na hone wala bhi minus)
>
> </details>

**CODE**
```cpp
string minWindow(string s, string t) {
    unordered_map<char, int> mp;
    for (auto &it : t)
        mp[it]++;                           // need-map: t ke har char pe mp[c]++
    int i = 0, j = 0, count = t.size(), minLen = INT_MAX, index = 0;
    while (j < s.size()) {                  // OUTER: j (right) aage
        if (mp[s[j]] > 0)
            count--;                        // t-char mila -> ek zaroorat puri
        // ★ IF ke BAHAR: t me na hone wale char bhi minus me, warna shrink pe count++ galat
        mp[s[j]]--;                         //   (andar rakha to D-ASYMMETRY BUG)
        while (count == 0) {                // INNER: VALID -> shrink + SAVE (chhota wala: theek hai tab tak)
            int len = j - i + 1;
            if (len < minLen) {             // record PEHLE: abhi [i..j] valid, i++ ke baad shayad nahi
                minLen = len;
                index = i;
            }
            mp[s[i]]++;                     // aaya --, gaya ++ (MIRROR)
            if (mp[s[i]] > 0)
                count++;                    // >0 hua = t ka zaroori char gaya, count++
            i++;
        }
        j++;                                // shrink ke BAAD agla char lo
    }
    return minLen == INT_MAX ? "" : s.substr(index, minLen);   // INT_MAX bacha = koi valid window nahi -> ""
                                                                // s="a", t="aa" -> ""
}
```

**Milte-julte (mann ho to):** LC-1234 Replace the Substring for Balanced String



<br>

<p align="center">████████████████</p>

<br>

### ▸ NUMBER OF SUBSTRINGS CONTAINING ALL THREE CHARACTERS (LC-1358)
**SAWAAL**

Kitne substring jinme a, b, c teeno.

**Example 1**
```
Input:  s = "abcabc"
Output: 10
Kyun:   index 2 pe khatam:  "abc"                                -> 1
        index 3 pe khatam:  "abca", "bca"                        -> 2
        index 4 pe khatam:  "abcab", "bcab", "cab"               -> 3
        index 5 pe khatam:  "abcabc", "bcabc", "cabc", "abc"     -> 4
        1 + 2 + 3 + 4 = 10.
```

**Example 2**
```
Input:  s = "aaacb"
Output: 3
Kyun:   "aaacb", "aacb", "acb" me teeno.
        "cb" ya usse chhote me 'a' nahi. = 3.
```

**Example 3**
```
Input:  s = "abc"
Output: 1
Kyun:   sirf poori string "abc" me teeno hain. = 1.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MIN WINDOW ka bhai.
- Min window me t ke saare character wali sabse chhoti window chahiye thi. Yahan t kya hai, aur jawab length hai ya ginti?
- copy pe "abc" chala: shrink ke baad i kahan khada, aur kaunse start wale substring me teeno the?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1  2  3  4
> s    :  a  a  a  c  b
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3  ->  "aaacb" (0-4), "aacb" (1-4), "acb" (2-4)
> ```
>
> **▸ CODE KI TARAH CHAL** (a, b, c me se abhi kya chahiye)
>
> ```
> index 0..2   a a a   chahiye: b, c
> index 3      c       chahiye: b
> index 4      b       teeno mile "aaacb" -> a nikla "aacb" theek, a nikla "acb" theek,
>                      a nikla "cb" kharab. left index 3 pe ruka
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Index 4 pe khatam hone wale substring: shuru 0, 1, 2, 3, 4 se. Kin me teeno hain? Left jahan ruka, us index se kya rishta?
> 2. Kharab hone tak chhota kiya, to theek wale shuru kahan the? PRODUCT < K me `j - i + 1` joda tha, yahan bhi wahi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **upar MIN WINDOW wali hi machine, t = "abc":** bas yahan length nahi, ginti chahiye.
> - **`while (count == 0)` me kharab hone tak chhota karo,** length record nahi.
> - **`ans += i` while ke BAAD:** shuru 0..i-1 sab theek the. Yahan 3 (shuru 0, 1, 2). `j - i + 1` NAHI.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `ans += j - i + 1` (product < k wala)
>
> `ans += i` while ke ANDAR likhna chaha. Sahi: while ke BAAD. Shrink poora hone ke baad hi start 0..i-1 sab theek hote hain (`"abcabc"` pe chala ke dekh).
>
> </details>

<br>

> [!IMPORTANT]
> **WHY ans += i:** shrink window INVALID tak le jaata -> ab [0..i-1] SAARE valid left-starts -> ginti = i.
> "abcabc": har j pe i = 0,0,1,2,3,4 -> jod 10

```
"abcabc", har j pe substring jo j pe khatam, start 0..i-1:
  j=0 'a' -> i = 0 -> +0 -> koi nahi
  j=1 'b' -> i = 0 -> +0 -> koi nahi
  j=2 'c' -> i = 1 -> +1 -> "abc"
  j=3 'a' -> i = 2 -> +2 -> "abca", "bca"
  j=4 'b' -> i = 3 -> +3 -> "abcab", "bcab", "cab"
  j=5 'c' -> i = 4 -> +4 -> "abcabc", "bcabc", "cabc", "abc"
  ans = 0 + 0 + 1 + 2 + 3 + 4 = 10
```

**CODE**
```cpp
int minWindow(string s, string t) {
    unordered_map<char, int> mp;
    for (auto &it : t)
        mp[it]++;
    int i = 0, j = 0, count = t.size(), ans = 0;
    while (j < s.size()) {
        if (mp[s[j]] > 0)
            count--;
        mp[s[j]]--;                         // EXPAND (same)
        while (count == 0) {                // INNER: shrink to INVALID
            mp[s[i]]++;
            if (mp[s[i]] > 0)
                count++;
            i++;
        }
        // ★ j-i+1 NAHI. while ke baad start 0..i-1 sab theek the -> i
        ans += i;                           // outer ke ANDAR, inner-while ke BAAD -> har j pe
        j++;
    }
    return ans;
}

int numberOfSubstrings(string s) {
    return minWindow(s, "abc");             // t = "abc" (count = 3)
}
```

**Milte-julte (mann ho to):** LC-2962 Count Subarrays Where Max Element Appears at Least K Times

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: ZAROORAT WALA MAP  ────────────</b></p>

<br>
<br>
<br>
<br>


<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: ANAGRAM  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Find All Anagrams in a String (LC-438) -> Permutation in String (LC-567).**
>
> Dhaancha (tera hi code): size FIX = p ki length, isliye IF; do map milao
> ```
> Find All Anagrams in a String (LC-438)
>     int i = 0, j = 0;
>     mp1 = p ki ginti,   mp2 = window ki ginti
>     for (int i = 0; i < p.size(); i++)             (loop se pehle, ek baar)
>         mp1[p[i] - 'a'] += 1;                      (key mp2 jaisi hi, warna dono kabhi barabar nahi)
>     while (j < s.size()) {
>         mp2[s[j] - 'a'] += 1;
>         if (j - i + 1 == p.size()) {
>             if (mp1 == mp2)
>                 ans.push_back(i);
>             mp2[s[i] - 'a']--;
>             if (mp2[s[i] - 'a'] == 0)
>                 mp2.erase(s[i] - 'a');             (warna mp1 == mp2 kabhi sach nahi)
>             i++;
>         }
>         j++;
>     }
>     return ans;
>
>
> Permutation in String (LC-567)                     <- upar wala, bas
>     ans.push_back(i)  ki jagah  return true;       (loop khatam, kahin nahi mila  ->  return false;)
>     DHYAAN: naam ulte. s1 = CHHOTA (upar ka p), s2 = BADA (upar ka s)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find All Anagrams, LC-438):** ginti 0 hone pe `mp2.erase` nahi kiya tha
>
> **Raasta:** s = "cbaebabacd", p = "abc"   (sahi: [0, 6]). Window "bac" (index 6..8) pe:
>
> ```
> mp1 = {a: 1, b: 1, c: 1}
> mp2 = {a: 1, b: 1, c: 1, e: 0}
> ```
>
> - Dono ki keys gin: barabar hain?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, e ki 0 wali key padi hai. Isliye index 6 chhoot jaata, sirf [0] aata (galat).
> - 0 hote hi `mp2.erase(s[i] - 'a')`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Permutation in String, LC-567):** window s1 pe chalayi, ginti me s2 bhar diya
>
> **Raasta:** s1 = "ab", s2 = "eidbaooo". Sawaal ki line padh.
>
> - Kaun kiske ANDAR dhoondhna hai?
> - Kiske neeche "ginti" likhoge, kiske neeche "window"?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - s1 (chhota) ko s2 (bada) ke andar.
> - s1 = ginti, `mp1` me ek baar. s2 = window usi pe chalegi.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Permutation in String, LC-567):** sirf EK character ki ginti milayi thi
>
> **Raasta:** s1 = "ab", s2 = "eidboaoo"   (sahi jawab: false). Window "oa" me a ek baar, s1 me bhi a ek baar.
>
> - Window me b kahan hai?
> - Itne se "mil gaya" bol sakte?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - b hai hi nahi.
> - Nahi bol sakte. Poori ginti milao: `mp1 == mp2`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: LC-567, s1 = "ab", s2 = "eidbaooo"</b> (window s2 pe, size hamesha 2)</summary>
>
> ```
>            mp1 = {a: 1, b: 1}      window size = s1 ki length = 2
>
> KADAM 1    window "e"   size = j - i + 1 = 0 - 0 + 1 = 1, abhi chhoti   ->   sirf j++
>            pehle                               ab
>            e   i   d   b   a   o   o   o       e   i   d   b   a   o   o   o
>            ^                                   ^   ^
>            i                                   i   j
>            j
>            i 0 pe hi KHADA,  j 0 se 1
>
> KADAM 2    window "ei"   mp2 = {e: 1, i: 1}   ->   mp1 jaisa nahi
>            size = j - i + 1 = 1 - 0 + 1 = 2   ->   index 0 wala e nikla, mp2 = {i: 1}
>            pehle                               ab
>            e   i   d   b   a   o   o   o       e   i   d   b   a   o   o   o
>            ^   ^                                   ^   ^
>            i   j                                   i   j
>            i 0 se 1,  j 1 se 2
>
> KADAM 3    window "id"   mp2 = {d: 1, i: 1}   ->   mp1 jaisa nahi
>            size = j - i + 1 = 2 - 1 + 1 = 2   ->   index 1 wala i nikla, mp2 = {d: 1}
>            pehle                               ab
>            e   i   d   b   a   o   o   o       e   i   d   b   a   o   o   o
>                ^   ^                                   ^   ^
>                i   j                                   i   j
>            i 1 se 2,  j 2 se 3
>
> KADAM 4    window "db"   mp2 = {b: 1, d: 1}   ->   mp1 jaisa nahi
>            size = j - i + 1 = 3 - 2 + 1 = 2   ->   index 2 wala d nikla, mp2 = {b: 1}
>            pehle                               ab
>            e   i   d   b   a   o   o   o       e   i   d   b   a   o   o   o
>                    ^   ^                                   ^   ^
>                    i   j                                   i   j
>            i 2 se 3,  j 3 se 4
>
> KADAM 5    window "ba"   mp2 = {a: 1, b: 1}   ->   mp1 ke barabar, return true
>            e   i   d   b   a   o   o   o
>                        ^   ^
>                        i   j
>            size = j - i + 1 = 4 - 3 + 1 = 2
>
> jawab true
> ```
>
> </details>

### ▸ FIND ALL ANAGRAMS IN A STRING (LC-438)
**SAWAAL**

s me p ke saare anagram ki start index.

**Example 1**
```
Input:  s = "cbaebabacd", p = "abc"
Output: [0,6]
Kyun:   index : 0 1 2 3 4 5 6 7 8 9
        s     : c b a e b a b a c d
        s[0..2] = "cba" aur s[6..8] = "bac", dono "abc" ke anagram.
        baaki 3 lambi window me ya to 'e' / 'd' hai, ya koi character do baar.
```

**Example 2**
```
Input:  s = "abab", p = "ab"
Output: [0,1,2]
Kyun:   s[0..1] = "ab", s[1..2] = "ba", s[2..3] = "ab": teeno "ab" ke anagram.
```

**SAAR**

```
LC-76 se farak: wahan EK map me t ki ginti, aana-jaana pe usi map ko ghatao-badhao; yahan DO map.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MIN WINDOW se milta-julta (dono me p ke character ginne hain), par iski apni trick.
- Min window me window kabhi badi kabhi chhoti hoti thi. Yahan har window ki length kitni rahegi?
- copy pe "cbaebabacd" me pehli window "cba" bana: agle kadam me kaunsa character nikla, kaunsa aaya, ginti kaise badli?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (p = `"abc"`)
>
> ```
> s :  c  b  a  e  b  a  b  a  c  d
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [0, 6]  ->  "cba" (index 0-2) aur "bac" (index 6-8)
> ```
>
> **▸ CODE KI TARAH CHAL** (p ki ginti: a 1, b 1, c 1 · window length fix = 3)
>
> ```
> j = 2   "cba"   a 1, b 1, c 1        mili -> 0 likh, left se c nikla: c 0
> j = 3   "bae"   a 1, b 1, c 0, e 1   ...
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har window ka substring bana ke check karoge, ya do ginti ko seedha `==` se milaoge? s bahut lamba ho to kitna kaam?
> 2. j = 3 pe "c 0" wali entry padi rahi, to j = 8 pe `"bac"` ki ginti p ki ginti se `==` hogi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **do map:** p ki ginti ek baar, window ki ginti jodte-ghatate. Mili to `i` push (0 aur 6).
> - **`if (j - i + 1 == p.size())`:** size fix, ek IF.
> - **nikalte waqt 0 hua to `erase`:** warna `mp1 == mp2` kabhi nahi.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> har window ka `substr` bana ke `isAnagram` (TLE) · ginti 0 pe `mp2.erase` nahi (`mp1 == mp2` kabhi nahi)
>
> Pehla version: `if (j - i + 1 == p.size() && isAnagram(s.substr(i, j - i + 1), p))`, har window pe naya substr + poora check. Phir map me +1 / -1 wala bana.
>
> </details>

<br>

> [!IMPORTANT]
> **★ FIXED window = WHILE nahi, ek IF kaafi:** window poori (p.size()) hote hi usi if me i++, neeche j++ ->
> window hamesha p.size() ki rehti, isse badi kabhi nahi. isliye map banaya: dono barabar size, seedha mp1 == mp2.

**CODE**
```cpp
vector<int> findAnagrams(string s, string p) {
    vector<int> ans;
    int i = 0, j = 0;
    unordered_map<char, int> mp1;           // p ki ginti, sirf EK baar
    unordered_map<char, int> mp2;           // window ki ginti, jodte-ghatate
    for (int i = 0; i < p.size(); i++)
        mp1[p[i] - 'a'] += 1;
    while (j < s.size()) {
        mp2[s[j] - 'a'] += 1;               // ★ j aaya -> +1
        if (j - i + 1 == p.size()) {        // == : window poora p-size hua tabhi check
                                            // IF kyun, WHILE nahi: size TAY (p.size()), har kadam EK aaya EK gaya -> ek hi hatana
            if (mp1 == mp2)                 // dono map barabar = anagram -> START-index push
                ans.push_back(i);
            mp2[s[i] - 'a']--;              // ★ i gaya -> -1
            if (mp2[s[i] - 'a'] == 0)       // ★ 0 hua to ERASE, warna 0 wali key padi rehti aur mp1 == mp2 kabhi nahi
                mp2.erase(s[i] - 'a');
            i++;
        }
        j++;
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-30 Substring with Concatenation of All Words



<br>

<p align="center">████████████████</p>

<br>

### ▸ PERMUTATION IN STRING (LC-567)
**SAWAAL**

Kya s2 me s1 ka koi anagram (permutation) lagaatar substring ban ke maujood hai?
true ya false.

**Example 1**
```
Input:  s1 = "ab", s2 = "eidbaooo"
Output: true
Kyun:   index : 0 1 2 3 4 5 6 7
        s2    : e i d b a o o o
        s2[3..4] = "ba" = "ab" ka permutation.
```

**Example 2**
```
Input:  s1 = "ab", s2 = "eidboaoo"
Output: false
Kyun:   'b' (index 3) aur 'a' (index 5) dono hain, par beech me 'o' hai, lagaatar nahi.
        koi bhi 2 lambi substring "ab" ya "ba" nahi.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar FIND ALL ANAGRAMS ka bhai.
- Find all anagrams me har mile pe start index jodte gaye. Yahan kya lautana hai, aur mila to aage chalna zaroori hai?
- copy pe s1 = "ab", s2 = "eidboaoo" chala: har window ki ginti s1 ki ginti se mili?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (s1 = `"ab"`)
>
> ```
> s2 :  e  i  d  b  a  o  o  o
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true  ->  "ba" (s2 ke index 3-4)
> ```
>
> **▸ CODE KI TARAH CHAL** (s1 ki ginti: a 1, b 1 · window length fix = 2)
>
> ```
> j = 1   "ei"   nahi mili   left se e nikla
> j = 2   "id"   nahi mili   left se i nikla
> j = 3   "db"   nahi mili   left se d nikla
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Window kis string pe chalaoge, s1 ya s2? Aur "mili" kaise dekhoge, ek character milake ya poori ginti?
> 2. j = 4 pe `"ba"` mili: ab aage chalna zaroori hai? Upar FIND ALL ANAGRAMS me mili to push kiya tha, yahan kya?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **window s2 pe, size = s1 ki length.**
> - **poori ginti `mp1 == mp2`:** sirf ek character nahi.
> - **mili -> `return true`,** ant tak na mili -> false. 0 hua to `erase`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> window s1 pe chalayi (dhoondhna s2 me hai)
>
> (18-Jun) window ki ginti aur s1 ki ginti me sirf EK character milaya. Anagram tabhi jab POORI ginti barabar.
>
> (20-Dec REDO_1) 438 ke "s, p" dimaag me the, sawaal poora padha hi nahi; mp me s2 bhar diya. **Galti:** bada string ginti me, chhote pe window. **Sahi:** s1 = CHHOTA (438 ka p), s2 = BADA (438 ka s). **Kyun:** naam s1 / s2 se nahi pata chalta kaun chhota, sawaal ki line padho.
>
> </details>

**CODE**
```cpp
bool checkInclusion(string s1, string s2) {
    unordered_map<char, int> mp1;           // s1 ki ginti, EK baar
    unordered_map<char, int> mp2;           // window ki ginti
    for (int i = 0; i < s1.size(); i++)
        mp1[s1[i] - 'a']++;
    int i = 0, j = 0;
    while (j < s2.size()) {                 // ★ window s2 pe (s1 pe NAHI): dhoondhna s2 me hai, s1 ki sirf ginti (mp1)
        mp2[s2[j] - 'a']++;                 // ★ j aaya -> +1
        if (j - i + 1 == s1.size()) {
            if (mp1 == mp2)                 // ★ POORI ginti barabar (map == map). Sirf EK character milaya tha = galat
                return true;                // <- DELTA: push ki jagah return true
            mp2[s2[i] - 'a']--;             // ★ i gaya -> -1
            if (mp2[s2[i] - 'a'] == 0)      // ★ 0 hua to ERASE, warna 0 wali key padi rehti aur mp1 == mp2 kabhi nahi
                mp2.erase(s2[i] - 'a');
            i++;
        }
        j++;
    }
    return false;                           // loop-baad: koi na mila
}
```

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: ANAGRAM  ────────────</b></p>

<br>
<br>
<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): WINDOW KA MAX (deque) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: deque, do alag hatana.**
> **Deque me INDEX hai, value nahi.** Isiliye `dq.front() == i - k`: index se hi pata chalta kaun window se bahar gaya.
> Khaas lines (isi order me):
> ```
> Sliding Window Maximum (LC-239)
> 1.  if    (!dq.empty() && dq.front() == i - k)          ->  pop_front    (window se BAHAR, front = sabse purana INDEX)
> 2.  while (!dq.empty() && nums[dq.back()] <= nums[i])   ->  pop_back     (BEKAAR, kabhi max nahi banenge)
> 3.  dq.push_back(i);                                      (INDEX daalo, value nahi)
> 4.  if (i >= k - 1)                      ->  ans.push_back(nums[dq.front()]);
> ```
> test case: nums = [1, 3, -1, -3, 5, 3, 6, 7], k = 3, i = 4 (nums[4] = 5)
> ```
> i = 4 se pehle   dq = [1, 2, 3]        (value 3, -1, -3)
> window ab        index 2..4            i - k = 4 - 3 = 1
> 1.  front 1 == 1                ->  pop_front       dq = [2, 3]
>     (value rakhi hoti to front = 3.  3 == 1?  nahi  ->  3 bahar hi nahi jaata, jabki wo window me hai hi nahi)
> 2.  -3 <= 5 pop,  -1 <= 5 pop   ->  dq = []
> 3.  push 4                      ->  dq = [4]
> 4.  4 >= 2                      ->  ans me nums[4] = 5
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Sliding Window Maximum, LC-239):** "`dq.size() == i - k` ho to `pop_back`" socha tha
>
> **Raasta:** upar wala i = 4. dq = [1, 2, 3], size 3, par i - k = 1. Window ab index 2..4.
>
> - dq me se kaunsa index bahar gaya?
> - Wo kis taraf khada hai, front ya back?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Index 1, sabse purana.
> - Front pe.
> - Size nahi, front ka INDEX milao: `if (dq.front() == i - k) dq.pop_front();`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal: `k - 1` ya `k + 1`?** copy pe dekh, test case wahi (k = 3, sahi output 6 number [3, 3, 5, 5, 6, 7]): pehli poori window [1, 3, -1] kis index pe khatam hoti? `k + 1` likha to kitni window chhooti?
>
> <details><summary>Dekh liya? Ab milao</summary>
>
> pehli window index 0..2, yaani `i = 2 = k - 1`. `i >= k + 1` = 4 se record kiya to output [5, 5, 6, 7]: pehli do window (3, 3) chhoot gayi.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [1, 3, -1, -3, 5, 3, 6, 7], k = 3</b> (front kis index pe, i kis index pe)</summary>
>
> ```
> KADAM 1    i = 0, nums[i] = 1      dq = []
>            1      3      -1     -3     5      3      6      7
>            ^
>            i
>            1. dq khaali
>            2. koi pop nahi
>            3. push 0   ->   dq = [0]
>            4. 0 >= 2 nahi, window abhi poori nahi
>
> KADAM 2    i = 1, nums[i] = 3      dq = [0]
>            1      3      -1     -3     5      3      6      7
>            ^      ^
>            front  i
>            1. i - k = 1 - 3 = -2,   front 0   ->   window ke andar
>            2. 1 <= 3 pop
>            3. push 1   ->   dq = [1]
>            4. 1 >= 2 nahi, window abhi poori nahi
>
> KADAM 3    i = 2, nums[i] = -1      dq = [1]
>            1      3      -1     -3     5      3      6      7
>                   ^      ^
>                   front  i
>            1. i - k = 2 - 3 = -1,   front 1   ->   window ke andar
>            2. koi pop nahi
>            3. push 2   ->   dq = [1, 2]
>            4. 2 >= 2   ->   ans me nums[1] = 3
>
> KADAM 4    i = 3, nums[i] = -3      dq = [1, 2]
>            1      3      -1     -3     5      3      6      7
>                   ^             ^
>                   front         i
>            1. i - k = 3 - 3 = 0,   front 1   ->   window ke andar
>            2. koi pop nahi
>            3. push 3   ->   dq = [1, 2, 3]
>            4. 3 >= 2   ->   ans me nums[1] = 3
>
> KADAM 5    i = 4, nums[i] = 5      dq = [1, 2, 3]
>            1      3      -1     -3     5      3      6      7
>                   ^                    ^
>                   front                i
>            1. i - k = 4 - 3 = 1,   front 1 == 1   ->   window se BAHAR, pop_front, dq = [2, 3]
>            2. -3 <= 5 pop,  -1 <= 5 pop
>            3. push 4   ->   dq = [4]
>            4. 4 >= 2   ->   ans me nums[4] = 5
>
> KADAM 6    i = 5, nums[i] = 3      dq = [4]
>            1      3      -1     -3     5      3      6      7
>                                        ^      ^
>                                        front  i
>            1. i - k = 5 - 3 = 2,   front 4   ->   window ke andar
>            2. koi pop nahi
>            3. push 5   ->   dq = [4, 5]
>            4. 5 >= 2   ->   ans me nums[4] = 5
>
> aage bhi yahi, ans = [3, 3, 5, 5, 6, 7]
> ```
>
> </details>

### ▸ SLIDING WINDOW MAXIMUM (LC-239)
**SAWAAL**

Har k size ki window ka sabse bada number lautao.

**Example 1**
```
Input:  nums = [1,3,-1,-3,5,3,6,7], k = 3
Output: [3,3,5,5,6,7]
Kyun:   [1,3,-1]  -> 3
        [3,-1,-3] -> 3
        [-1,-3,5] -> 5
        [-3,5,3]  -> 5
        [5,3,6]   -> 6
        [3,6,7]   -> 7
```

**Example 2**
```
Input:  nums = [1], k = 1
Output: [1]
Kyun:   ek hi window [1], bada 1.
```

**Example 3**
```
Input:  nums = [9,11], k = 2
Output: [11]
Kyun:   ek hi window [9,11], bada 11.
```

**Example 4**
```
Input:  nums = [4,-2], k = 2
Output: [4]
Kyun:   ek hi window [4,-2], bada 4.
```

<details><summary>Tasveer + deque dry run (dry run ke baad khol)</summary>

```
  [1   3  -1] -3   5   3   6   7      max 3
   1  [3  -1  -3]  5   3   6   7      max 3
   1   3  [-1 -3   5]  3   6   7      max 5
   1   3  -1  [-3  5   3]  6   7      max 5
   1   3  -1  -3  [5   3   6]  7      max 6
   1   3  -1  -3   5  [3   6   7]     max 7
  window ek-ek khisakti, har window ka ek max -> n - k + 1 = 6 number
```

```
deque (dono taraf khula) me INDEX:value
front (left) se purana nikalta  ·  back (right) se chhote nikalte, naya aata

                 front                back
                 =====================
+0:1               0:1
                 =====================
+1:3               1:3                  -> (0:1)
                 =====================
+2:-1              1:3  2:-1                               max 3
                 =====================
+3:-3              1:3  2:-1  3:-3                         max 3
                 =====================
+4:5    (1:3) <-   4:5                  -> (3:-3) (2:-1)   max 5
                 =====================
+5:3               4:5  5:3                                max 5
                 =====================
+6:6               6:6                  -> (5:3) (4:5)     max 6
                 =====================
+7:7               7:7                  -> (6:6)           max 7
                 =====================

ans = [3, 3, 5, 5, 6, 7]
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (k = 3)
>
> ```
> nums :  1  3  -1  -3  5  3  6  7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [3, 3, 5, 5, 6, 7]
> ```
>
> **▸ CODE KI TARAH CHAL** (ek line jisme sirf wo jo aage max ban sakte, front pe sabse bada)
>
> ```
> i = 0   1    line: 1
> i = 1   3    1 se bada -> 1 bekaar     line: 3
> i = 2   -1   line: 3, -1               pehli window poori -> max 3
> i = 3   -3   line: 3, -1, -3           max 3
> i = 4   5    window ab index 2-4, front pe 3 (index 1) khada ...
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. i = 4 pe front wala 3 window me hai? Line me sirf number rakhe to kaise pata chalega wo bahar gaya?
> 2. Dono taraf se nikaal sake: kaunsa DS? Aur i = 4 pe teen kaam (bahar wala hatao, peeche ke chhote hatao, max likho) kis order me?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **deque me INDEX:** `dq.front() == i - k` to `pop_front` (i = 4 pe index 1 gaya).
> - **peeche ke `<=` wale `pop_back`:** i = 4 pe -3, -1 gaye, line: 5.
> - **`i >= k - 1` se record,** order 1 -> 2 -> 3.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> record pehle, ya order ulta (1 -> 2 -> 3) · deque me value (index chahiye) · har `i` pe record (`i >= k - 1` bina)
>
> (20-Dec raat, 4 mahine baad bina sheet yaad kiya: monotonic deque, peeche se `<=` pop, `i >= k - 1` pe front = jawab, teeno khud)
> - **Galti:** "agar `dq.size() == i - k` to `pop_back`". -> **Sahi:** `if (dq.front() == i - k) dq.pop_front();` **Kyun:** [1, 3, -1, -3, 5], k = 3, i = 4: deque me index [1, 2, 3], window ab 2..4. Bahar gaya index 1 = `i - k`, aur wo sabse purana = AAGE (front). Size 3 hai, 1 nahi, isliye size milane se kabhi nahi nikalta.
> - (21-Dec REDO_2, 12/12; pseudo me phir "size 3 rahe" aaya, copy pe [1, 3, -1, -3] chala ke khud `front == i - k` pakda) **Galti:** `if (i >= k + 1)` pe ans. -> **Sahi:** `i >= k - 1`. **Kyun:** k = 3, pehli poori window [1, 3, -1] = index 0..2, yaani `i = 2 = k - 1`. `k + 1` = 4 se do window chhoot jaati.
>
> </details>

<br>

> [!IMPORTANT]
> **CORE :** nums[i] aaya -> usse CHHOTE back-wale BEKAAR (jab tak nums[i] zinda, wo max ban hi nahi sakte) -> pop_back.

**FAMILY:** MIN chahiye -> pop_back condition ULTA (nums[back] >= nums[i]).

**CODE**
```cpp
vector<int> maxSlidingWindow(vector<int> &nums, int k) {
    vector<int> ans;
    // ★ INDEX rakho, value nahi: kaun window se bahar gaya ye index se pata chalta
    // INDICES, values DECREASING -> front = max
    deque<int> dq;
    for (int i = 0; i < nums.size(); i++) {
        if (!dq.empty() && dq.front() == i - k)   // 1) window se bahar (==i-k) -> hata
            dq.pop_front();                       //    (!dq.empty() pehle: khaali deque pe front() crash)
        // ★ 2) peeche ke chhote bekaar, kabhi max nahi banenge. MIN chahiye to >=
        while (!dq.empty() && nums[dq.back()] <= nums[i])
            dq.pop_back();                  // <= : barabar wala purana bhi bekaar, naya zyada der tikega
                                            // (tera comment) peeche se chhote nikaalna = wahi monotonic STACK wali chaal (Next Greater);
                                            //   deque ka naya hissa sirf aage se purana index hatana
        dq.push_back(i);
        if (i >= k - 1)                     // 3) record. order 1 -> 2 -> 3 hi (k-1 = pehle poore window ka aakhri index)
            ans.push_back(nums[dq.front()]);
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-1438 Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit


