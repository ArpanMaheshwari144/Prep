## PATTERN 2 — SLIDING WINDOW


> [!IMPORTANT]
> **KAB PEHCHANO:** CONTIGUOUS subarray/substring + "longest / shortest / max / min / COUNT" maanga -> SW socho.

### IF ya WHILE?

> [!IMPORTANT]
> **IF vs WHILE (ye confusion CLEAR kar) -> SAWAAL: "window ka SIZE fix hai, ya condition pe depend?"**
>
> · SIZE fix (koi number diya: k-elements ya p.length()) -> IF (ek add, ek remove, size wahi rehta).   [Max-Sum-of-K · Anagram]
>
> · SIZE condition pe (sum/distinct/repeat/product) -> WHILE (jab tak invalid, ek se zyada nikal sakte).  [baaki sab]

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - dono sawaal me k ek hi cheez hai: Max-Sum-of-K me nums = [2,1,5], k = 2 · Product < K me nums = [1,1,10], k = 10. dono me window ki bracket bana ke dry run kar: pehle me window kitni badi rehti, k se kya rishta? doosre me k se kya milate ho, lambai ya guna? j = 2 pe kitne nikaalne pade? dekh kahan ek nikalna kaafi aur kahan baar-baar.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> TRAP -- `k` ka matlab dekh: Max-Sum-size-K me k = SIZE (fix -> IF); Subarray-Product<K me k = product LIMIT (size NAHI -> WHILE). same letter `k`, alag matlab.
>
> </details>

### ONE SKELETON (fixed + variable DONO isi pe -- ye poora khel)

```
 [track] · [INVALID kab -> shrink] · [ans]

    i = 0, j = 0
    while (j < n):                     // EXPAND (j HAMESHA aage). [for(j..) == while(j<n){..;j++} -- SAME]
        arr[j] window me ADD           (tracker update: sum / map / zeros / product)
        while / if  (WINDOW BAD):      // SHRINK (i aage)
            arr[i] REMOVE (tracker update);  i++
        ans UPDATE
        j++
    -> sirf 2 cheez badalti: (1) inner IF (fixed, ek remove) ya WHILE (variable, jab tak invalid)
                             (2) "WINDOW BAD" kya + kya track. baaki dhaancha har baar SAME.
```

> [!IMPORTANT]
> **KEY:** shrink ke BAAD window HAMESHA valid -> ans UNCONDITIONAL (koi if(==k) nahi).
>
> **LENGTH ya COUNT:** length -> max(ans, j-i+1) · subarray COUNT -> count += (j-i+1) (window size).

**KYA TRACK:** sum · freq-map (distinct=map.size / char-count) · zeros-count · product · maxFreq.

### 2 TYPE

```
   (a) FIXED window   -> size k DIYA hai. i/j pointer: sum += nums[j]; jab (j-i+1) >= k -> track + left hatao (sum -= nums[i], i++).
   (b) VARIABLE window-> size condition se. TEMPLATE:
          for j in arr:  window me arr[j] add (update tracker)
                         while (INVALID): left[i] hatao (tracker update), i++
                         ans update  (length = j-i+1, ya count += j-i+1)
```

### Kab NAHI, aur ek edge

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - jab number minus bhi hon, sum wali window: nums = [4,-2,1], sabse lambi subarray jiska sum <= 3. window chala, sum 3 se bada hote hi left se nikaal: kitni lambai mili? ab saare subarray ka sum haath se likh: [4,-2,1] ka sum kitna? window ne kya chhoda, baad me aaya -2 sum ko kya kar deta hai? dekh.
> - size fix ho to bhi toot-ta hai kya: wahi nums = [4,-2,1], size 2 ki window ka sabse bada sum dry run kar, haath se nikaale jawab se milao. dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **KAB NAHI:** variable window jisme SUM pe shrink ho (sum > k pe chhota karo), aur numbers NEGATIVE hon -> sum ghat jaata,
> "bada ho gaya, chhota karo" wala faisla toot jaata -> wahan prefix + map. Fixed size window negative ke saath bhi chalti.
>
> </details>

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - shrink me ginti 0 ho jaaye to map me us key ka kya: fruits = [1,2,3], zyada se zyada 2 alag type. mp ka column bana, dry run kar: j = 2 pe left se 1 nikla, mp me 1 ki ginti kitni bachi? ab mp.size() kitna dikhata, aur window me asal me kitne alag type? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ★ EDGE (variable window): shrink me count 0 ho jaye to map se ERASE karo, warna map.size() jhooth bolega.
>
> </details>

---

## LAMBA wale (kharab hote hi chhota karo, while ke BAAD ans = max)



████████████████████████████████

### ▸ LONGEST SUBSTRING NO-REPEAT (LC-3)

**SAWAAL**  `"abcabcbb" -> 3`. Sabse lambi substring jisme koi char repeat na ho.
kyun: "abc" me teeno alag = 3; agla a aate hi repeat, isse lamba koi substring nahi
- **aur e.g.** `"bbbbb" -> 1` · `"pwwkew" -> 3` · `"" -> 0`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "abba" (jawab 2). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar tukda + koi akshar dohra nahi + sabse lamba -> variable window + ginti ka map
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp, i, j, ans
> while (j < n)
>     mp[s[j]]++
>     if  ya  while (mp[s[j]] > 1)       <- j = 2 pe b dohra: ek nikla, window me b abhi do baar?
>         mp[s[i]]--   0 hua to erase? zaroori?   <- shart mp.size() pe hai ya ek akshar ki ginti pe?
>         i++                            <- if se: j = 3 pe lambai kitni likhi?
>     ans = max(ans, j-i+1)  shrink se pehle ya baad?   <- j = 2 pe pehle likha to window me repeat?
>     j++
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: shrink me `if (mp[s[j]] > 1)`
>   **Copy pe:** s = "abba": j = 2 pe b dohra. if se left se sirf ek nikla: window me b abhi bhi do baar? phir j = 3 pe kitni lambai likh di? dekh.
> - Pehle likha tha: `ans` shrink se pehle
>   **Copy pe:** s = "abba": j = 2 pe shrink se pehle lambai likh di (j - i + 1). us window me repeat tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - shrink me `if (mp[s[j]] > 1)`  ->  **Sahi:** `while (mp[s[j]] > 1)`  **Kyun:** ek se zyada char nikaalne pad sakte (a aur purana b dono); `"abba"` pe `if` se 3 aata, sahi 2.
> - `ans` shrink se pehle  ->  **Sahi:** shrink ke baad `ans = max(ans, j - i + 1)`  **Kyun:** shrink se pehle window me repeat hai, galat lambai gin jaati.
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
                                            //   e.g. i=1, j=3  (sahi lambai 3):
                                            //     window me index 1, 2, 3 = 3 dabbe
                                            //     j - i + 1 = 3 - 1 + 1 = 3
                                            //     sirf j - i likha -> 2, ek dabba kam (GALAT)
        j++;
    }
    return ans == INT_MIN ? 0 : ans;        // khaali string -> INT_MIN reh jaata -> 0
}
```

**Milte-julte (mann ho to):** LC-1695 Maximum Erasure Value



████████████████████████████████

### ▸ CHAR REPLACEMENT (LONGEST) (LC-424)
**SAWAAL**  `"AABABBA", k=1 -> 4`. Max k char badal ke sabse lambi window jisme sab same.

kyun: "AABA" (index 0..3) me ek B ko A banao -> "AAAA" = 4
- **aur e.g.** `"ABAB", k=2 -> 4` · `"AAAB", k=0 -> 3`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NO-REPEAT ka bhai.
- No-repeat me window kab kharab hoti thi? Yahan k akshar badal sakte ho, to window kab kharab maanoge?
- copy pe "ABAB", k = 1 chala: har j pe window likh, usme kitne akshar badalne padte, aur kab window chhoti karni padi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "AABABBA", k = 1 (jawab 4). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar tukda + k akshar badal sakte + sabse lamba -> variable window + ginti map + maxFreq (badalne padenge = lambai - sabse zyada wala)
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp, maxFreq, maxLen, i, j
> while (j < n)
>     mp[s[j]]++, maxFreq = max(maxFreq, mp[s[j]])
>     while ((j-i+1) - maxFreq > k)      <- badalne padenge = lambai - sabse zyada wala
>         mp[s[i]]--   0 hua to erase? zaroori?   <- shart mp.size() pe hai ya lambai / maxFreq pe?
>         i++   maxFreq ghatao ya nahi?  <- j = 4 ke baad dono tarah chala, maxLen badla?
>     maxLen = max(maxLen, j-i+1)
>     j++
> ```

> [!IMPORTANT]
> **CORE TRICK (non-obvious):** maxFreq kabhi GHATAO mat (shrink pe recompute nahi). window best-length
> se chhota hota hi nahi (sirf badhta/slide) -> stale/purana maxFreq bhi answer kharab nahi karta.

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
                                            //   e.g. "AABABBA", k=1  (sahi jawab 4):
                                            //     j=3: window "AABA", lambai 4 - maxFreq 3 (A) = 1 badlo <= k -> theek, maxLen 4
                                            //     j=4: window "AABAB", 5 - 3 = 2 badlo > k -> i++ -> i=1, "ABAB"
                                            //     j=5, j=6 pe bhi lambai 4 hi -> jawab 4
                                            //     "AABAB" bhi le liya: 5, par 2 B badalne padte, k sirf 1 (GALAT)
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



████████████████████████████████

### ▸ MAX CONSECUTIVE ONES III (LC-1004)
**SAWAAL**  `[1,1,1,0,0,0,1,1,1,1,0], k=2 -> 6`. Max k zero ko 1 bana ke sabse lambi 1 ki line.

kyun: index 4..9 = 0,0,1,1,1,1: do zero flip -> 6 lagaatar 1
- **aur e.g.** `[0,0,1,1,0,0,1,1,1,0,1,1,0,0,0,1,1,1,1], k=3 -> 10` · `[0,0,0], k=0 -> 0`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NO-REPEAT ka bhai.
- No-repeat me map me akshar gine. Yahan window kharab hai ya nahi, ye jaanne ke liye kya ginna kaafi hai?
- copy pe [1,0,1,0,1], k = 1 chala: har j pe window aur ab tak ki sabse lambi lambai likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,0,0,1], k = 1 (jawab 2). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar 1 + k zero palat sakte + sabse lamba -> variable window + zeroCount
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> zeroCount, ans, i, j
> while (j < n)
>     if (nums[j] == 0)  zeroCount++
>     while (zeroCount > k)
>         har baar zeroCount--  ya  sirf nums[i] == 0 pe   <- j = 2: left se 1 nikla, [0,0] me zero kitne?
>         i++  (check se pehle ya baad?)
>     ans = max(ans, j-i+1)   koi shart lagegi?
>     j++
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: shrink pe har baar `zeroCount--`
>   **Copy pe:** nums = [1,0,0], k = 1: j = 2 pe zeroCount 2. left se 1 nikla aur zeroCount-- kiya. window [0,0] me asal zero kitne, count kya keh raha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - shrink pe har baar `zeroCount--`  ->  **Sahi:** sirf `nums[i] == 0` pe `zeroCount--`  **Kyun:** 1 nikla to zero ki ginti nahi badalti.
>
> </details>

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
        j++;
    }
    return ans == INT_MIN ? 0 : ans;
}
```

**Milte-julte (mann ho to):** LC-485 Max Consecutive Ones · LC-1493 Longest Subarray of 1's After Deleting One Element



████████████████████████████████

### ▸ FRUIT INTO BASKETS (LC-904)
**SAWAAL**  `[1,2,3,2,2] -> 4`. 2 basket, har basket me ek type. Lagaatar pedon ki sabse lambi line.

kyun: [2,3,2,2] me sirf 2 type (2,3) = 4; shuru wala 1 jodo to 3 type ho jaate
- **aur e.g.** `[1,2,1] -> 3` · `[0,1,2,2] -> 3`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar NO-REPEAT ka bhai.
- No-repeat me window tab kharab jab ek akshar do baar aaya. Yahan kharab kab, aur wo map se kaise dikhega?
- copy pe [0,1,2,2] chala: kis j pe teesra type aaya, aur left se kitne nikaalne pade?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: fruits = [1,2,1,3] (jawab 3). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar + zyada se zyada 2 alag type + sabse lamba -> variable window + map
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp, ans, i, j
> while (j < n)
>     mp[fruits[j]]++
>     while (mp.size() > 2)              <- ginti dekhoge ya mp.size()?
>         mp[fruits[i]]--
>         0 hua to: chhod do  ya  erase  <- j = 3: 2 nikla, mp.size() kitna dikhata, asal me kitne type?
>         i++
>     ans = max(ans, j-i+1)
>     j++
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: count 0 hone pe key map me chhod di
>   **Copy pe:** fruits = [1,2,3]: j = 2 pe 1 nikla, mp {1:0, 2:1, 3:1}. mp.size() kitna? while rukta? i kahan tak bhaagta? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - count 0 hone pe key map me chhod di  ->  **Sahi:** `if (mp[x] == 0) mp.erase(x)`  **Kyun:** 0 wali key bhi `mp.size()` me gini jaati, distinct galat; size 3 hi rehta, loop nahi rukta, `i` bahar -> crash.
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



████████████████████████████████

### ▸ LONGEST AT-MOST-K DISTINCT (LC-340)
**SAWAAL**  `"eceba", k=2 -> 3`. Sabse lambi substring jisme zyada se zyada k alag char.

kyun: "ece" me sirf e,c (2 alag) = 3; "eceb" me 3 alag ho jaate
- **aur e.g.** `"aa", k=1 -> 2` · `"abaccc", k=2 -> 4`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar FRUIT ka bhai.
- Fruit me zyada se zyada 2 type. Yahan k type: code me kya badlega, kya wahi rahega?
- copy pe "aabcb", k = 2 chala: har j pe window aur usme alag akshar ki ginti likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "eceba" likh; mp ka column
> 2. fruit wala kadam-kadam chala, zyada se zyada 2 alag
> 3. ab k = 1 se dobara chala: window kab toot-ti?
> 4. k = 3 se dobara chala
> 5. teeno baar shrink ki shart likh: kya badla?
> 6. code me kaunsi ek cheez badli, baaki wahi? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: count 0 hone pe key map me chhod di
>   **Copy pe:** s = "abc", k = 2: a nikla, mp {a:0, b:1, c:1}. mp.size() kitna dikhata, alag akshar asal me kitne? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - count 0 hone pe key map me chhod di  ->  **Sahi:** `mp.erase(s[i])`  **Kyun:** 0 wali key bhi `mp.size()` me gini jaati, distinct galat.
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



████████████████████████████████

### ▸ SUBARRAYS WITH EXACTLY K DISTINCT (LC-992)
**SAWAAL**  `[1,2,1,2,3], k=2 -> 7`. Kitne lagaatar subarray hain jinme theek k alag number hon.
- **aur e.g.** `[1,2,1,3,4], k=3 -> 3` · `[1,1,1], k=1 -> 6`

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,1,2,3], k = 2 (jawab 7). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> "theek EXACTLY k alag" pe window ka shrink faisla nahi banta -> atMost(k) - atMost(k - 1), atMost = fruit wala window
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> atMost(k): mp, count, i, j        <- count shuru 0 ya INT_MIN? (ginti hai ya max?)
>     while (j < n)
>         mp[nums[j]]++
>         while (mp.size() > k)  --, 0 pe erase, i++
>         count += j-i+1  ya  max(...)   <- j pe khatam hone wale theek subarray kitne?
>         j++
> jawab = atMost(k) - atMost(?)      <- k = 1 pe atMost(0) kya deta? alag if chahiye?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `atMostK` me `count = INT_MIN` (max wale template se copy)
>   **Copy pe:** atMostK me count INT_MIN se shuru karke [1,2], k = 1 chalao: count += ... ant me kya aata? ginti kis number se shuru hoti hai? dekh.
> - Pehle likha tha: k=1 ke liye alag special-case
>   **Copy pe:** nums = [1,2], k = 1: atMostK(nums, 0) chalao: har j pe daalte hi kya hota, count me kitna judta? alag if ki zaroorat bachi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `atMostK` me `count = INT_MIN` (max wale template se copy)  ->  **Sahi:** `count = 0`  **Kyun:** ye ginti hai; INT_MIN se k=1 pe garbage.
> - k=1 ke liye alag special-case  ->  **Sahi:** koi special-case nahi, seedha subtraction  **Kyun:** `atMost(0)` apne aap 0 aata.
>
> </details>

> [!IMPORTANT]
> **CHAAL:** "exactly K" seedha SW se count ganda (boundary saaf nahi).
> atMost(k) = "0..k distinct wale SAB" ; atMost(k-1) = "0..k-1 wale sab" ; ghata do -> exactly k.
> (jaise  <=5  -  <=1  =  2..5)
>
> **WHY (bucket):** atMost(k) = CUMULATIVE dabba = (distinct=1) + (distinct=2) + ... + (distinct=k).
> atMost(k-1) = wahi bina aakhri layer.  ghata do -> sirf (distinct=k) bacha (baaki cancel).
> jaise bade dabbe me se chhota nikaalo -> extra layer = exactly k.

### DRY [1,2,1,2,3], k=2

```
DRY  : [1,2,1,2,3], k=2   -- atMost(2) = konse subarray?
           distinct=1 (5):  [1] [2] [1] [2] [3]
           distinct=2 (7):  [1,2] [2,1] [1,2] [2,3] [1,2,1] [2,1,2] [1,2,1,2]   <- ANSWER
           atMost(2) = 5 + 7 = 12  (distinct 1 aur 2 dono gine)
           atMost(1) = 5           (sirf distinct=1)
           12 - 5 = 7 ✓            (distinct=1 dono me tha -> cancel, sirf exactly-2 bache)
```

**FAMILY:** fruit-into-baskets · longest-k-distinct · (koi bhi "exactly K" -> atMost(k)-atMost(k-1))

**CODE**
```cpp
int atMostK(vector<int> &fruits, int k) {
    int i = 0, j = 0, count = 0;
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
                                            //   e.g. [1,2,1], k=2  (sahi jawab 6):
                                            //     j=0, i=0: [1] -> count += 1
                                            //     j=1, i=0: [2], [1,2] -> count += 2
                                            //     j=2, i=0: [1], [2,1], [1,2,1] -> count += 3 -> 6
                                            //     sirf += 1 (poori window ek hi) -> 3 (GALAT)
        j++;                                // count jodne ke BAAD aage badho
    }
    return count;
}

int subarraysWithKDistinct(vector<int> &nums, int k) {
    // ★ exactly k seedha nahi banta: 12 - 5 = 7. k=1 pe atMost(0) apne aap 0
    return atMostK(nums, k) - atMostK(nums, k - 1);   // atMost(k) = distinct 1 + 2 + .. + k ka dabba;
                                                       // atMost(k-1) bina aakhri layer -> exactly k
}
```

**Milte-julte (mann ho to):** LC-930 Binary Subarrays With Sum · LC-1248 Count Number of Nice Subarrays



████████████████████████████████

### ▸ EQUAL SUBSTRING WITHIN BUDGET (LC-1208)
**SAWAAL**  `s="abcd", t="bcdf", maxCost=3 -> 3`. s ke char ko t me badalne ki cost `|s[i]-t[i]|`. Kul cost budget ke andar, sabse lambi window.

kyun: cost = [1,1,1,2]; pehle 3 ka 1+1+1 = 3 <= 3; chaaron ka 5 > 3

e.g. s="abcd", t="cdef", maxCost=3 -> 1
- **aur e.g.** `s="abcd", t="acde", maxCost=0 -> 1` · `s="krrgw", t="zjxss", maxCost=19 -> 2`

```
  s      a  b  c  d
  t      b  c  d  f
  cost   1  1  1  2        (har jagah |s[i] - t[i]|)

        [1  1  1] 2        jod 3 <= 3  -> lambai 3   <- answer
        [1  1  1  2]       jod 5 >  3  -> nahi
  t="cdef": cost 2 2 2 2 -> do saath = 4 > 3, akela 2 hi chalta -> 1
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX CONSECUTIVE ONES III ka bhai.
- Wahan window me zero gine aur k se milaya. Yahan window me kya jodoge, aur kis se milaoge?
- copy pe s = "ab", t = "cd", maxCost = 2 chala: pehle cost ki line bana, phir window chala.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "abcd" aur t = "bcdf" ek ke neeche ek likh
> 2. teesri line: har jagah ka cost nikaal (s aur t ka farak)
> 3. ab cost ki line pe window: j ka cost jod
> 4. maxCost se zyada? to left ka cost ghata, i aage. ek baar kaafi ya baar-baar? dekh
> 5. lambai nikaal, ans me max
> 6. ye kaunsa purana sawaal hai? dekh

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

---


## CHHOTA wala (theek rahe tab tak chhota karo, ans while ke ANDAR = min)



████████████████████████████████

### ▸ MIN SUBARRAY LEN (>=TARGET) (LC-209)
**SAWAAL**  `target=7, [2,3,1,2,4,3] -> 2` ([4,3]). Positive numbers, sum >= target wala sabse chhota subarray.

kyun: [4,3] = 7 >= 7, length 2; akela koi number 7 tak nahi pahunchta
- **aur e.g.** `target=4, [1,4,4] -> 1` · `target=11, [1,1,1,1,1,1,1,1] -> 0`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,1], target = 3 (jawab 2). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar + sum >= target + sabse CHHOTA -> variable window, theek hai tab tak chhota karo
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> sum, size, i, j                    <- size shuru me kya? (min chahiye)
> while (j < n)
>     sum += nums[j]
>     while (sum >= target)          <- theek hai tab tak chhota karo
>         size = min(size, j-i+1)  ghatane se pehle ya baad?   <- j = 1 pe dono tarah chala
>         sum -= nums[i], i++
>     j++
> return size  ya  (size == INT_MAX ? 0 : size)   <- isi array pe target = 5: koi window bani?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: seedha `return size`
>   **Copy pe:** target = 11, nums = [1,1,1]: koi window 11 tak pahunchi? size ka shuru wala value hi lauta diya to kya aaya? sawaal na mile to kya maangta? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - seedha `return size`  ->  **Sahi:** `size == INT_MAX ? 0 : size`  **Kyun:** koi window na bani to `INT_MAX` bachta (`target=11, [1,1,1] -> 0`).
>
> </details>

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
                                            //   e.g. target=4, [1,1,1,4]  (sahi jawab 1):
                                            //     j=3: sum = 1+1+1+4 = 7 >= 4
                                            //     while: lambai 4 record, 1 nikla (sum 6) -> 3, 1 nikla (5) -> 2, 1 nikla (4) -> 1 ([4])
                                            //     if hota: lambai 4 record, ek 1 nikla, j khatam -> jawab 4 (GALAT)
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

---


## FIXED size k (while ki jagah IF)



████████████████████████████████

### ▸ MAX SUM OF K (FIXED)
**SAWAAL**  `[2,1,5,1,3,2], k=3 -> 9`. Har size-k window ka sum, sabse bada.

kyun: window sums 8, 7, 9, 6 -> max 9 (5+1+3)
- **aur e.g.** `[1,9,-1,-2,7,3,-1,2], k=4 -> 13` · `[5], k=1 -> 5`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [-1,-2,-3], k = 2 (jawab -3). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lambai fix (k) + sabse bada jod -> fixed window, ek juda to ek nikla
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> sum, maxSum, i, j                  <- maxSum shuru 0 ya INT_MIN? isi pe dekh
> while (j < n)
>     sum += nums[j]
>     if  ya  while (window poori, size k)   <- size fix: ek nikaalna kaafi?
>         maxSum = max(...)  ->  sum -= nums[i]  ->  i++   kram kya?
>     j++
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `maxSum = 0`
>   **Copy pe:** nums = [-1,-2,-3], k = 2: windows ke sum likho. maxSum 0 se shuru kiya to ant me kya? koi window 0 thi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `maxSum = 0`  ->  **Sahi:** `maxSum = INT_MIN`  **Kyun:** sab negative ho to 0 aata: `[-1,-2,-3], k=2` pe sahi -3.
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



████████████████████████████████

### ▸ MAX POINTS FROM CARDS (LC-1423)
**SAWAAL**  `[1,2,3,4,5,6,1], k=3 -> 12` (peeche se 5+6+1). Dono kinaron se kul k card lo, sum sabse bada.

kyun: back se 3 = 1+6+5 = 12; front 3 = 6, mix (1+2+1 = 4, 1+1+6 = 8) kam
- **aur e.g.** `[2,2,2], k=2 -> 4` · `[9,7,7,9,7,7,9], k=7 -> 55` · `[1,1000,1], k=1 -> 1`

**SAAR**
```
Q: sirf DONO ENDS (front/back) se TOTAL k cards lo -> unka sum MAXIMIZE.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX SUM OF K ka bhai.
- Max sum of k me lagaatar k ka sabse bada jod tha. Yahan liye hue card lagaatar hain? jo nahi liye, wo kaise pade hain?
- copy pe [5,1,1,5], k = 2 chala: kinaron se 2 lene ke saare tarike likh, har tarike me bache card kahan aur kitne?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,3,4,5,6,1], k = 3 (jawab 12). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> sirf kinaron se k card -> jo NAHI liye wo beech ki lagaatar window (size n - k) -> Total - sabse chhota window sum
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> Total
> if (n - k == 0)  return ?          <- saare card liye to?
> window size = n-k  ya  n-2k        <- 7 card, kul 3 liye: bache kitne, kahan?
> minSum  ya  maxSum us window ka    <- bache kam to liye zyada?
>     (MAX SUM OF K wala hi, minSum shuru me?)
> return Total - minSum
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: sirf peeche se k card
>   **Copy pe:** nums = [100,1,1,1,1], k = 2: sirf peeche se liye to jod? aage se liye to? dekh kaunse tarike chhoot gaye.
> - Pehle likha tha: har kinare se k (window `L - 2k`)
>   **Copy pe:** nums = [1,2,3,4,5], k = 2: har kinare se 2 maan ke beech ki window kitni lambi? par kul card 2 hi lene the: bache asal me kitne? dekh.
> - Pehle likha tha: liye hue card pe seedha SW
>   **Copy pe:** nums = [1,2,3,4,5], k = 2: [1] aur [5] liye, ye lagaatar hain? window lagaatar pe hi chalti: lagaatar kaun hai, liye ya bache? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - sirf peeche se k card  ->  **Sahi:** aage + peeche mila ke k, saare tarike  **Kyun:** `[100,1,1,1,1], k=2` pe aage ke 2 = 101 best.
> - har kinare se k (window `L - 2k`)  ->  **Sahi:** dono kinaron se mila ke kul k, window `L - k`  **Kyun:** liye card kul k hain, bache `L - k` beech me lagaatar.
> - liye hue card pe seedha SW  ->  **Sahi:** bache hue beech wale pe SW (min), answer = Total - min  **Kyun:** liye card dono kinaron pe hain, lagaatar nahi.
>
> </details>

> [!IMPORTANT]
> **★ RECOGNITION (jab question AISE sound kare):** "dono end se k cards lo, sum MAX" -> ye SIGNAL hai.
>
> k UTHANE ki tension MAT lo -> ULTA jo BACHTA hai (beech ka L-k) usko MIN kardo -> answer apne-aap.
>
> flip ke baad "ye problem THA HI NAHI" -> plain MAX-SUM-K ki MIN-version + (Total - min). bas.

**DRY RUN: [1,2,3,4,5,6,1], k=3 -> 12**
```
cards:   1  2  3  4  5  6  1          7 card, 3 lene hain, sirf kinaron se      [ ] = liye

L - k KYUN:  3 card kinaron se lene ke saare tarike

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

> [!IMPORTANT]
> = MAX-SUM-SIZE-K (pattern-01) ka cousin -- SAME fixed-window mechanic, bas 3 DELTA:
> (a) window size = L-k  (b) MAX ki jagah MIN dhundo  (c) answer = Total - min.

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
                                            //   e.g. [1,2,3,4,5,6,1], k=3  (sahi jawab 12):
                                            //     Total = 22, n = 7 -> beech me na liye = 7 - 3 = 4 card
                                            //     4-size sabse chhoti window = 1+2+3+4 = 10
                                            //     jawab = 22 - 10 = 12 (liye 5, 6, 1)
                                            //     size k (3) daala: 1+2+3 = 6 -> 22 - 6 = 16 (GALAT, itna ban hi nahi sakta)
    return Total - minSum;
}
```

**Milte-julte (mann ho to):** LC-1658 Minimum Operations to Reduce X to Zero



████████████████████████████████

### ▸ CONTAINS DUPLICATE II (LC-219)
**SAWAAL**  `[1,2,3,1], k=3 -> true`. Do barabar number jinka index ka farak <= k.

kyun: index 0 aur 3 dono pe 1, farak 3 <= 3
  k=0: |i-j|<=0 matlab same index, jodi ban hi nahi sakti
- **aur e.g.** `[1,0,1,1], k=1 -> true` · `[1,2,3,1,2,3], k=2 -> false`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX SUM OF K ka bhai.
- Max sum of k me window ka sum rakha. Yahan window me kya rakhoge ki "ye number pichhle k me dikha?" turant pata chale?
- copy pe [1,2,1], k = 1 chala: har j pe window me kaun-kaun hai, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,3,1], k = 2 (jawab true). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> do barabar number, farak <= k -> pichhle k number ka set, fixed window
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> shuru me k pe koi check?           <- isi array pe k = 0: jawab kya hona, code kya deta?
> st, i, j
> while (j < n)
>     nums[j] st me? -> true    check pehle ya insert pehle?   <- j = 0 pe insert pehle kiya to 1 kis se mila?
>     if (j-i+1 > k)  st.erase(nums[i]), i++   <- set me kitne pichhle rakhne?
>     st.insert(nums[j])
>     j++
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `k = 0` ko alag nahi sambhala
>   **Copy pe:** nums = [4,4], k = 0: k wala check hata ke chalao. j = 1 pe 4 set me hai? farak 1 <= 0 hai? dekh.
> - Pehle likha tha: pehle `insert`, phir `count` check
>   **Copy pe:** nums = [1,2], k = 1: j = 0 pe pehle insert kiya phir count(1): kis se mila? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `k = 0` ko alag nahi sambhala  ->  **Sahi:** shuru me `if (k <= 0) return false`  **Kyun:** check window chhoti hone se pehle hota, pichhla element abhi set me; `[4,4], k=0` pe true aa jaata (sahi false).
> - pehle `insert`, phir `count` check  ->  **Sahi:** check PEHLE, insert BAAD  **Kyun:** warna number khud se hi match.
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
                                            //   e.g. [1,2,1], k=2  (sahi jawab true):
                                            //     j=0: st {} -> 1 daala
                                            //     j=1: st {1}, window 2 > k nahi -> 2 daala
                                            //     j=2: st {1,2} me 1 mila -> true (index 0 aur 2, doori 2)
                                            //     >= likha: j=1 pe hi 1 nikal gaya, j=2 pe st {2} -> false (GALAT)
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

---


## KITNE (ginti, length nahi)



████████████████████████████████

### ▸ SUBARRAY PRODUCT < K (LC-713)
**SAWAAL**  `[10,5,2,6], k=100 -> 8`. Positive numbers, kitne subarray jinka guna k se kam.

kyun: 4 akele + [10,5]=50, [5,2]=10, [2,6]=12, [5,2,6]=60 = 8; [10,5,2]=100 kam nahi
- **aur e.g.** `[1,2,3], k=0 -> 0` · `[1,1,1], k=2 -> 6`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [10,5,2,6], k = 100 (jawab 8). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar + guna < k + KITNE (ginti) -> variable window + har j pe count me jodo
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> if (k == 0) ?                      <- koi guna 0 se kam ho sakta?
> prod, count, i, j                  <- prod shuru 0 ya 1?
> while (j < n)
>     prod *= nums[j]
>     while (prod >= k   aur kuch?)  <- [1], k = 1: 1 nikla, prod phir 1, i kahan bhaagta?
>         prod /= nums[i], i++
>     count += j-i+1  ya  max(...)   <- j = 2 pe kitne? ([5,2], [2])
>     j++
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: shrink ki shart sirf `prod >= k`
>   **Copy pe:** nums = [1], k = 1: prod 1 >= 1 -> 1 nikla, i = 1. prod abhi bhi 1, shart phir sach. i ab j se aage: ab kya nikaaloge, nums[1]? dekh.
> - Pehle likha tha: `k = 0` ka check nahi
>   **Copy pe:** k = 0: koi bhi guna (sab number >= 1) 0 se kam ho sakta? to jawab kitna, aur loop chalane ki zaroorat? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - shrink ki shart sirf `prod >= k`  ->  **Sahi:** `prod >= k && i <= j`  **Kyun:** k = 1 pe khaali window ka prod 1 rehta, 1 >= 1 sach, loop array ke bahar (`[1], k=1 -> 0`).
> - `k = 0` ka check nahi  ->  **Sahi:** shuru me `if (k == 0) return 0`  **Kyun:** koi bhi guna 0 se kam nahi, koi subarray nahi banta.
>
> </details>

> [!IMPORTANT]
> **GINTI KYUN (j-i+1):**  window [i..j] valid hai, to j pe KHATAM hone wale ye sab bhi valid:
> [j], [j-1..j], ... [i..j]  =  j-i+1 subarray  (ye ginti bahut count-Q me lagti)

### DRY-RUN

```
DRY-RUN [10,5,2,6], k=100:
    j=0  prod 10               window [10]          +1   count 1
    j=1  prod 50               window [10,5]        +2   count 3
    j=2  prod 100 >= 100 -> 10 hatao, prod 10       +2   count 5   ([5,2],[2])
    j=3  prod 60               window [5,2,6]       +3   count 8
```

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

---


## ZAROORAT WALA MAP (t ke saare char chahiye; code me ye `mp` hai: t ke har char ki ginti, window me aaya to --, gaya to ++)



████████████████████████████████

### ▸ MIN WINDOW SUBSTRING (LC-76, Hard)
**SAWAAL**  `s="ADOBECODEBANC", t="ABC" -> "BANC"`. s ki sabse chhoti window jisme t ke saare akshar utni hi baar hon jitni baar t me hain (count ke saath; t="AA" ho to do A chahiye). Na mile to "".

kyun: "ADOBEC" (6) bhi A,B,C rakhta, par "BANC" (4) sabse chhota
- **aur e.g.** `s="a", t="a" -> "a"` · `s="a", t="aa" -> ""`

**FAMILY** need-map + COUNT (t ke SAARE char chahiye -- --/++ MIRROR):
LC-76 + LC-1358 ka EXPAND+SHRINK bilkul SAME. FARAK = answer KAHAN (LC-76 loop-ANDAR · LC-1358 loop-BAAD).

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "DA", t = "A" (jawab "A"). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> t ke saare akshar (ginti ke saath) + sabse chhoti window -> zaroorat wala map (mp) + count + theek hai tab tak chhota karo
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp (t ki ginti), count = t.size(), minLen, index   <- minLen shuru me?
> while (j < n)
>     if (mp[s[j]] > 0)  count--
>     mp[s[j]]--   if ke andar ya bahar?     <- D t me nahi: uska column ghata?
>     while (count == 0)
>         len < minLen ? minLen, index save   <- record hatane se pehle ya baad?
>         mp[s[i]]++,  > 0 hua to count++     <- D gaya to count badha? D zaroori tha?
>         i++
>     j++
> return minLen badla hi nahi ? "" : s.substr(index, minLen)
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `mp[s[j]]--` `if` ke andar
>   **Copy pe:** s = "DA", t = "A": D aaya to column sirf if ke andar ghataya (D t me nahi, to ghata hi nahi, 0). shrink me D gaya, column +1 -> 1 > 0 -> count++. D zaroori tha kya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `mp[s[j]]--` `if` ke andar  ->  **Sahi:** `mp[s[j]]--` `if` ke bahar, har char pe  **Kyun:** t me na hone wala char (D) minus me nahi gaya, shrink me `++` pe `> 0` ban ke count++ galat.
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
                                            //   e.g. s="xa", t="a"  (sahi jawab "a"):
                                            //     j=0 (x): mp[x] = -1 (t me nahi, phir bhi minus)
                                            //     j=1 (a): mp[a] 1 -> 0, count 0 -> "xa" save
                                            //     shrink: x gaya, mp[x] -1 -> 0, > 0 nahi -> count 0 hi -> "a" save
                                            //     -- if ke andar: mp[x] 0 hi raha, x gaya to 1 > 0 -> count++ -> jawab "xa" (GALAT)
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



████████████████████████████████

### ▸ SUBSTRINGS WITH ALL THREE (a, b, c) (LC-1358)
**SAWAAL**  `"abcabc" -> 10`. Kitne substring jinme a, b, c teeno.

e.g. "aaacb" -> 3 · kyun: "aaacb", "aacb", "acb" me teeno; "cb" ya usse chhote me a nahi = 3
- **aur e.g.** `"abc" -> 1`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MIN WINDOW ka bhai.
- Min window me t ke saare akshar wali sabse chhoti window chahiye thi. Yahan t kya hai, aur jawab lambai hai ya ginti?
- copy pe "abc" chala: shrink ke baad i kahan khada, aur kaunse start wale substring me teeno the?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "aaacb" (jawab 3). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> a, b, c teeno chahiye -> LC-76 ka same code, sirf jawab ki jagah badli
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> LC-76 wala hi: mp("abc"), count = 3, ans
> while (j < n)
>     76 jaisa count-- / mp--
>     while (count == 0)  mp[s[i]]++, > 0 to count++, i++
>     ans += j-i+1  ya  i ?          <- j = 4: shrink ke baad i = 3; kaunse start theek the?
>     j++
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `ans += j - i + 1` (product < k wala)
>   **Copy pe:** s = "aaacb", j = 4: shrink ke baad i = 3. j - i + 1 = 2 wale substring "cb", "b" likho. inme a hai? asal me kaunse gine jaane chahiye the? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `ans += j - i + 1` (product < k wala)  ->  **Sahi:** `ans += i`  **Kyun:** shrink window ko invalid tak le jaata, ab start 0..i-1 saare valid = i.
>
> </details>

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
                                            //   e.g. "abcabc"  (sahi jawab 10):
                                            //     j=2 ("abc"): shrink ke baad i=1 -> ans += 1 ("abc")
                                            //     j=3 ("abca"): i=2 -> ans += 2 ("abca", "bca")
                                            //     j=4: += 3  ·  j=5: += 4 -> 0+0+1+2+3+4 = 10
                                            //     j - i + 1 likha: bachi (adhoori) window gin li -> 11 (GALAT)
        j++;
    }
    return ans;
}

int numberOfSubstrings(string s) {
    return minWindow(s, "abc");             // t = "abc" (count = 3)
}
```

**Milte-julte (mann ho to):** LC-2962 Count Subarrays Where Max Element Appears at Least K Times

---


## ANAGRAM (fixed size = p ki length)



████████████████████████████████

### ▸ FIND ALL ANAGRAMS (LC-438)
**SAWAAL**  `s="cbaebabacd", p="abc" -> [0,6]`. s me p ke saare anagram ki start index.

kyun: s[0..2]="cba" aur s[6..8]="bac" dono "abc" ke anagram
- **aur e.g.** `s="abab", p="ab" -> [0,1,2]`

**SAAR**
```
LC-76 se farak: wahan EK map me t ki ginti, aana-jaana pe usi map ko ghatao-badhao; yahan DO map.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke MIN WINDOW ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "cab", p = "ab" (jawab [1]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lambai fix (p jitni) + andar ki ginti milani -> fixed window + do map (mp1 = p ki ginti, mp2 = window ki ginti)
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp1 (p ki ginti, ek baar), mp2, i, j
> while (j < n)
>     mp2[s[j]]++
>     if  ya  while (j-i+1 == p.size())   <- window fix: ek nikaalna kaafi?
>         mp1 == mp2 ? ans me i
>         mp2[s[i]]--, 0 hua to: chhod do  ya  erase
>                                         <- c gaya: mp2 {c:0, a:1, b:1} aur mp1 {a:1, b:1} barabar?
>         i++
>     j++
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: har window ka `substr` bana ke `isAnagram`
>   **Copy pe:** s = "cbaeb", p = "abc": har window ka substr banao aur poora gino. har baar kitne akshar dobara gine? s lamba ho to? dekh aana-jaana se kya bachta.
> - Pehle likha tha: 0 hone pe key map me chhod di
>   **Copy pe:** s = "cab", p = "ab": pehli window "ca" ke baad c gaya -> mp2 {c:0, a:1}. agli window "ab" pe mp2 {c:0, a:1, b:1} aur mp1 {a:1, b:1} barabar dikhte? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - har window ka `substr` bana ke `isAnagram`  ->  **Sahi:** do map, aana +1, jaana -1  **Kyun:** har baar ginti dobara banti, LeetCode pe TLE.
> - 0 hone pe key map me chhod di  ->  **Sahi:** `if (mp2[x] == 0) mp2.erase(x)`  **Kyun:** 0 wali key padi rehti, `mp1 == mp2` kabhi sach nahi.
>
> </details>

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
            if (mp1 == mp2)                 // dono map barabar = anagram -> START-index push
                ans.push_back(i);
            mp2[s[i] - 'a']--;              // ★ i gaya -> -1
            if (mp2[s[i] - 'a'] == 0)       // ★ 0 hua to ERASE, warna 0 wali key padi rehti aur mp1 == mp2 kabhi nahi
                                            //   e.g. s="xab", p="ab"  (sahi jawab [1]):
                                            //     i=0, j=1: window "xa" -> mp2 {x:1, a:1} != mp1 -> x gaya, x:0
                                            //     erase hua: i=1, j=2: "ab" -> mp2 {a:1, b:1} == mp1 -> push 1
                                            //     erase nahi: mp2 {a:1, b:1, x:0} != mp1 -> [] (GALAT)
                mp2.erase(s[i] - 'a');
            i++;
        }
        j++;
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-30 Substring with Concatenation of All Words



████████████████████████████████

### ▸ PERMUTATION IN STRING (LC-567)
**SAWAAL**  `s1="ab", s2="eidbaooo" -> true`. Kya s2 me s1 ka koi anagram (permutation) lagaatar substring ban ke maujood hai? true ya false.

kyun: s2[3..4]="ba" = "ab" ka permutation
- **aur e.g.** `s1="ab", s2="eidboaoo" -> false`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar FIND ALL ANAGRAMS ka bhai.
- Find all anagrams me har mile pe start index jodte gaye. Yahan kya lautana hai, aur mila to aage chalna zaroori hai?
- copy pe s1 = "ab", s2 = "eidboaoo" chala: har window ki ginti s1 ki ginti se mili?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s1 = "ab", s2 = "xba" (jawab true). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> s2 me s1 ka koi permutation = lambai fix + ginti milani -> anagram ka same code
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp1 (s1 ki ginti), mp2, i, j
> while (j < s1.size()  ya  s2.size())   <- dhoondhna kisme hai?
>     anagram wala hi; mila to: push  ya  return true
> return false
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: window s1 pe chalayi
>   **Copy pe:** s1 = "ab", s2 = "xba": window s1 pe chalayi to "ab" khud se hi milega: s2 dekha bhi? dhoondhna kisme hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - window s1 pe chalayi  ->  **Sahi:** window s2 pe, size `s1.size()`  **Kyun:** s1 ka permutation s2 ke andar dhoondhna hai.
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
    while (j < s2.size()) {
        mp2[s2[j] - 'a']++;                 // ★ j aaya -> +1
        if (j - i + 1 == s1.size()) {
            if (mp1 == mp2)
                return true;                // <- DELTA: push ki jagah return true
            mp2[s2[i] - 'a']--;             // ★ i gaya -> -1
            if (mp2[s2[i] - 'a'] == 0)      // ★ 0 hua to ERASE
                mp2.erase(s2[i] - 'a');
            i++;
        }
        j++;
    }
    return false;                           // loop-baad: koi na mila
}
```

---


## WINDOW KA MAX (deque)



████████████████████████████████

### ▸ SLIDING WINDOW MAXIMUM (LC-239)
**SAWAAL**  `[1,3,-1,-3,5,3,6,7], k=3 -> [3,3,5,5,6,7]`. Har k size ki window ka sabse bada number lautao.
- **aur e.g.** `[1], k=1 -> [1]` · `[9,11], k=2 -> [11]` · `[4,-2], k=2 -> [4]`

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
front (baaye) se purana nikalta  ·  back (daaye) se chhote nikalte, naya aata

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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [3,1,2], k = 2 (jawab [3,2]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> har window ka MAX + window sarakti -> deque (aage sabse bada)
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> dq: value ya index?                <- i = 2: 3 bahar gaya, value se kaise pata?
> for i
>     1) dq.front() == i - k ? pop_front    (khaali dq pe front padh sakte?)
>     2) nums[dq.back()] < ya <= nums[i] ? pop_back;  push_back(i)
>     3) har i pe  ya  i >= k-1 pe  ans me nums[dq.front()]   <- i = 0 pe window poori thi?
>     kram 1-2-3, ya record pehle?   <- i = 2 pe pehle record kiya to max kya aaya?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: record pehle, ya kram ulta
>   **Copy pe:** nums = [3,1,2], k = 2: i = 2 pe pehle record karo (front pe 3), phir purana hatao. window [1,2] ka max 3 hai? dekh kaunsa kaam pehle.
> - Pehle likha tha: deque me value
>   **Copy pe:** nums = [3,1,2], k = 2: deque me value rakho [3,1]. i = 2 pe front 3 window se bahar gaya ya nahi, i - k se kaise milaoge? dekh.
> - Pehle likha tha: har `i` pe record
>   **Copy pe:** nums = [3,1,2], k = 2: i = 0 pe bhi record kiya to ans me kya aaya? tab window poori thi? pehli poori window kis i pe banti? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - record pehle, ya kram ulta  ->  **Sahi:** (1) front-expiry -> (2) peeche ke chhote pop + push -> (3) record, record hamesha LAST  **Kyun:** kram ulta to purana bahar wala ya naya aane se pehle ka max record ho jaata.
> - deque me value  ->  **Sahi:** deque me INDEX  **Kyun:** kaun window se bahar gaya ye index se hi pata chalta.
> - har `i` pe record  ->  **Sahi:** sirf `i >= k - 1` pe record  **Kyun:** pehli poori window index k-1 pe banti.
>
> </details>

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
        dq.push_back(i);
        if (i >= k - 1)                     // 3) record. kram 1 -> 2 -> 3 hi (k-1 = pehle poore window ka aakhri index)
                                            //   e.g. [3,1,2,0], k=3  (sahi jawab [3,2]):
                                            //     i=2: pehli poori window [0..2], 2 >= k-1 -> record 3
                                            //     i=3: front index 0 == 3-3 -> pop (3 bahar) -> record 2
                                            //     i >= k likha: i=2 pe record nahi -> [2] (GALAT)
                                            //     == i-k wala pop nahi: i=3 pe bhi 3 -> [3,3] (GALAT)
            ans.push_back(nums[dq.front()]);
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-1438 Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit


