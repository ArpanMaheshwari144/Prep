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

> [!TIP]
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

> [!TIP]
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

> [!TIP]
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



████████████████████████████████████████████████

### ▸ LC-3 LONGEST SUBSTRING NO-REPEAT  = variable window + freq-map

**SAWAAL**  `"abcabcbb" -> 3`. Sabse lambi substring jisme koi char repeat na ho.
kyun: "abc" me teeno alag = 3; agla a aate hi repeat, isse lamba koi substring nahi

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "abcab". Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar tukda + koi akshar dohra nahi + sabse lamba -> variable window + ginti ka map
>
> </details>
>
> 1. mp lo. i, j = 0, ans.
> 2. while j: s[j] ko mp me ++.
> 3. s[j] dohra gaya? to left se nikaal: mp[s[i]]--, i++. if kaafi ya while? ("abba" pe dekh)
> 4. window theek: lambai ans me max.
> 5. j++. Khaali string pe ans me kya bacha, kya lautaoge? dekh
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
        j++;
    }
    return ans == INT_MIN ? 0 : ans;        // khaali string -> INT_MIN reh jaata -> 0
}
```



████████████████████████████████████████████████

### ▸ LC-424 CHAR REPLACEMENT (LONGEST)  = variable window + freq-map (k badal sakte)
**SAWAAL**  `"AABABBA", k=1 -> 4`. Max k char badal ke sabse lambi window jisme sab same.

kyun: "AABA" (index 0..3) me ek B ko A banao -> "AAAA" = 4

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "AABABBA", k = 1. Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar tukda + k akshar badal sakte + sabse lamba -> variable window + ginti map + maxFreq (badalne padenge = lambai - sabse zyada wala)
>
> </details>
>
> 1. mp lo. maxFreq, maxLen, i, j = 0.
> 2. while j: s[j] ko mp me ++, maxFreq update.
> 3. lambai - maxFreq > k? to left se nikaal: mp[s[i]]--, i++, jab tak theek na ho.
> 4. theek window: lambai maxLen me max.
> 5. j++. Shrink me maxFreq ghatana padega? j = 4 ke baad dono tarah chala, maxLen badla? dekh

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



████████████████████████████████████████████████

### ▸ LC-1004 MAX CONSECUTIVE ONES III  = LC-3 ka bhai: variable window + zeros-count (k flips)
**SAWAAL**  `[1,1,1,0,0,0,1,1,1,1,0], k=2 -> 6`. Max k zero ko 1 bana ke sabse lambi 1 ki line.

kyun: index 4..9 = 0,0,1,1,1,1: do zero flip -> 6 lagaatar 1

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,0,0,1], k = 1. Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar 1 + k zero palat sakte + sabse lamba -> variable window + zeroCount
>
> </details>
>
> 1. zeroCount, ans, i, j = 0.
> 2. while j: nums[j] zero hai to zeroCount++.
> 3. zeroCount > k: left se nikaal. nums[i] zero tha to zeroCount--, phir i++. (kram ulta kiya to? dekh)
> 4. lambai ans me max. Yahan koi shart lagi?
> 5. j++.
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



████████████████████████████████████████████████

### ▸ FRUIT INTO BASKETS  = longest subarray with AT MOST 2 DISTINCT
**SAWAAL**  `[1,2,3,2,2] -> 4`. 2 basket, har basket me ek type. Lagaatar pedon ki sabse lambi line.

kyun: [2,3,2,2] me sirf 2 type (2,3) = 4; shuru wala 1 jodo to 3 type ho jaate

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: fruits = [1,2,1,3]. Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar + zyada se zyada 2 alag type + sabse lamba -> variable window + map
>
> </details>
>
> 1. mp lo. ans, i, j = 0.
> 2. while j: fruits[j] ko mp me ++.
> 3. window kharab kab: ginti dekhoge ya mp me kuch aur? kharab to left se: mp[fruits[i]]--. 0 hua to? i++.
> 4. lambai ans me max.
> 5. j++.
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



████████████████████████████████████████████████

### ▸ LONGEST AT-MOST-K DISTINCT  = FRUIT ka GENERAL version (2 ki jagah k)
**SAWAAL**  `"eceba", k=2 -> 3`. Sabse lambi substring jisme zyada se zyada k alag char.

kyun: "ece" me sirf e,c (2 alag) = 3; "eceb" me 3 alag ho jaate

> [!TIP]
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



████████████████████████████████████████████████

### ▸ LC-992 SUBARRAYS WITH EXACTLY K DISTINCT  = FRUIT (atMost-k) x2, ghata do  [exactly-K trick]
**SAWAAL**  `[1,2,1,2,3], k=2 -> 7`. Kitne lagaatar subarray hain jinme theek k alag number hon.

**SAAR**
```
   atMostK = fruit ka code, bas max ki jagah COUNT (ans += j-i+1).
```

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,1,2,3], k = 2. Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> "theek EXACTLY k alag" pe window ka shrink faisla nahi banta -> atMost(k) - atMost(k - 1), atMost = fruit wala window
>
> </details>
>
> 1. atMost(k) bana: fruit ka code, bas ans ki jagah count.
> 2. while j: mp ++. mp.size() > k to shrink: --, 0 pe?, i++.
> 3. count me kya jodoge: j pe khatam hone wale theek subarray kitne?
> 4. j++. return count.
> 5. jawab = atMost(k) - atMost(?). k = 1 pe atMost(0) kya deta, alag shart chahiye? dekh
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



████████████████████████████████████████████████

### ▸ LC-1208 EQUAL SUBSTRING WITHIN BUDGET  = longest-subarray-sum <= k (string ke bhes me)
**SAWAAL**  `s="abcd", t="bcdf", maxCost=3 -> 3`. s ke char ko t me badalne ki cost `|s[i]-t[i]|`. Kul cost budget ke andar, sabse lambi window.

kyun: cost = [1,1,1,2]; pehle 3 ka 1+1+1 = 3 <= 3; chaaron ka 5 > 3

e.g. s="abcd", t="cdef", maxCost=3 -> 1

```
  s      a  b  c  d
  t      b  c  d  f
  cost   1  1  1  2        (har jagah |s[i] - t[i]|)

        [1  1  1] 2        jod 3 <= 3  -> lambai 3   <- answer
        [1  1  1  2]       jod 5 >  3  -> nahi
  t="cdef": cost 2 2 2 2 -> do saath = 4 > 3, akela 2 hi chalta -> 1
```

> [!TIP]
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



████████████████████████████████████████████████

### ▸ LC-209 MIN SUBARRAY LEN (>=TARGET)  = SHORTEST window (longest se ULTA)
**SAWAAL**  `target=7, [2,3,1,2,4,3] -> 2` ([4,3]). Positive numbers, sum >= target wala sabse chhota subarray.

kyun: [4,3] = 7 >= 7, length 2; akela koi number 7 tak nahi pahunchta

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,1], target = 3. Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar + sum >= target + sabse CHHOTA -> variable window, theek hai tab tak chhota karo
>
> </details>
>
> 1. sum = 0, size = ? (min ke liye), i, j = 0.
> 2. while j: sum += nums[j].
> 3. while sum >= target: size me min (record pehle ya ghatana pehle? dono chala), sum -= nums[i], i++.
> 4. j++.
> 5. koi window nahi bani to size me kya bacha, kya lautaoge? dekh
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
            size = min(size, j - i + 1);    //   record ANDAR (shrink loop ke andar)
            sum -= nums[i];                 //   left shrink
            i++;
        }
        j++;                                // shrink loop ke BAHAR: har j pe ek baar aage
    }
    return size == INT_MAX ? 0 : size;      // koi valid window nahi -> 0 · target=11, [1,1,1] -> 0
}
```

---


## FIXED size k (while ki jagah IF)



████████████████████████████████████████████████

### ▸ MAX SUM OF K (FIXED)  = fixed window size-k + running sum
**SAWAAL**  `[2,1,5,1,3,2], k=3 -> 9`. Har size-k window ka sum, sabse bada.

kyun: window sums 8, 7, 9, 6 -> max 9 (5+1+3)

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [2,1,5,1], k = 2 likh; sum aur maxSum ka column. maxSum shuru kya?
> 2. j ka number sum me jod
> 3. window poori hui? j - i + 1 se nikaal
> 4. poori to teen kaam: record, purana ghatao, i aage. kis kram me? chala
> 5. ant tak chala
> 6. sab negative ([-1,-2,-3]) pe maxSum ki shuru wali value chalegi? dekh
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



████████████████████████████████████████████████

### ▸ LC-1423 MAX POINTS FROM CARDS  = MAX-SUM-SIZE-K (01) + COMPLEMENT-twist
**SAWAAL**  `[1,2,3,4,5,6,1], k=3 -> 12` (peeche se 5+6+1). Dono kinaron se kul k card lo, sum sabse bada.

kyun: back se 3 = 1+6+5 = 12; front 3 = 6, mix (1+2+1 = 4, 1+1+6 = 8) kam

**SAAR**
```
Q: sirf DONO ENDS (front/back) se TOTAL k cards lo -> unka sum MAXIMIZE.
```

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,3,4,5,6,1], k = 3. Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> sirf kinaron se k card -> jo NAHI liye wo beech ki lagaatar window (size n - k) -> Total - sabse chhota window sum
>
> </details>
>
> 1. Total nikaal.
> 2. n - k == 0 to?
> 3. minSumK(nums, n - k): fixed window. sum += nums[j]; window poori to minSum me min, sum -= nums[i], i++. minSum shuru me?
> 4. j++.
> 5. return Total - minSum.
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
    return Total - minSum;
}
```



████████████████████████████████████████████████

### ▸ LC-219 CONTAINS DUPLICATE II  = fixed-window (size k) + HashSet
**SAWAAL**  `[1,2,3,1], k=3 -> true`. Do barabar number jinka index ka farak <= k.

kyun: index 0 aur 3 dono pe 1, farak 3 <= 3
  k=0: |i-j|<=0 matlab same index, jodi ban hi nahi sakti

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [1,2,3,1], k = 2 likh; set ka column
> 2. j pe pehle check: nums[j] set me hai?
> 3. set me kitne pichhle number rakhne hain ki duplicate mile to farak apne aap <= k ho? window (i..j) kitni badi ho to nums[i] hatao? j - i + 1 se nikaal
> 4. ab nums[j] daalo
> 5. har j ke baad set likh, ant tak chala. check aur daalna ulta kiya to j = 0 pe kya hota? dekh
> 6. nums = [4,4], k = 0 chala: j = 1 pe set me kya pada hai, jawab kya aaya? farak 0 ya kam kabhi hoga? shuru me kya kar do? dekh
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

---


## KITNE (ginti, length nahi)



████████████████████████████████████████████████

### ▸ SUBARRAY PRODUCT < K  = variable window + COUNT (running product)
**SAWAAL**  `[10,5,2,6], k=100 -> 8`. Positive numbers, kitne subarray jinka guna k se kam.

kyun: 4 akele + [10,5]=50, [5,2]=10, [2,6]=12, [5,2,6]=60 = 8; [10,5,2]=100 kam nahi

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [10,5,2,6], k = 100. Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lagaatar + guna < k + KITNE (ginti) -> variable window + har j pe count me jodo
>
> </details>
>
> 1. k == 0 to? prod shuru me kitna? count, i, j = 0.
> 2. while j: prod *= nums[j].
> 3. while prod >= k (ek shart aur? [1], k = 1 pe dekh): prod /= nums[i], i++.
> 4. count me jodo: j pe khatam hone wale kitne?
> 5. j++.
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

---


## ZAROORAT WALA MAP (t ke saare char chahiye; code me ye `mp` hai: t ke har char ki ginti, window me aaya to --, gaya to ++)



████████████████████████████████████████████████

### ▸ LC-76 MIN WINDOW SUBSTRING (Hard)  -- need-map + COUNT, answer = MIN-track, loop ke ANDAR
**SAWAAL**  `s="ADOBECODEBANC", t="ABC" -> "BANC"`. s ki sabse chhoti window jisme t ke saare akshar utni hi baar hon jitni baar t me hain (count ke saath; t="AA" ho to do A chahiye). Na mile to "".

kyun: "ADOBEC" (6) bhi A,B,C rakhta, par "BANC" (4) sabse chhota

**FAMILY** need-map + COUNT (t ke SAARE char chahiye -- --/++ MIRROR):
LC-76 + LC-1358 ka EXPAND+SHRINK bilkul SAME. FARAK = answer KAHAN (LC-76 loop-ANDAR · LC-1358 loop-BAAD).

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "ADOBEC", t = "ABC". Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> t ke saare akshar (ginti ke saath) + sabse chhoti window -> zaroorat wala map (mp) + count + theek hai tab tak chhota karo
>
> </details>
>
> 1. mp me t ke akshar gino. count = t ki size, minLen = ?, index.
> 2. while j: mp[s[j]] > 0 tha to count--. mp[s[j]]-- (if ke andar ya bahar? D pe dekh).
> 3. while count == 0: lambai minLen se chhoti? to minLen aur index save.
> 4. mp[s[i]]++. 0 se upar gaya to count++. i++.
> 5. j++. minLen badla hi nahi to kya lautaoge? warna index se minLen ka tukda.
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



████████████████████████████████████████████████

### ▸ LC-1358 SUBSTRINGS WITH ALL THREE (a, b, c)  = LC-76 ka SAME code, answer = COUNT, loop ke BAAD
**SAWAAL**  `"abcabc" -> 10`. Kitne substring jinme a, b, c teeno.

e.g. "aaacb" -> 3 · kyun: "aaacb", "aacb", "acb" me teeno; "cb" ya usse chhote me a nahi = 3

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "abcabc". Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> a, b, c teeno chahiye -> LC-76 ka same code, sirf jawab ki jagah badli
>
> </details>
>
> 1. mp me "abc" gino. count = 3, ans = 0.
> 2. while j: LC-76 jaisa: mp[s[j]] > 0 to count--, mp[s[j]]--.
> 3. while count == 0: mp[s[i]]++, 0 se upar to count++, i++.
> 4. ans me kya jodoge, lambai ya kuch aur? (ruk ke dekh: kaunse start j tak theek the)
> 5. j++.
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
        j++;
    }
    return ans;
}

int numberOfSubstrings(string s) {
    return minWindow(s, "abc");             // t = "abc" (count = 3)
}
```

---


## ANAGRAM (fixed size = p ki length)



████████████████████████████████████████████████

### ▸ LC-438 FIND ALL ANAGRAMS  = FIXED window (p ki length) + do map ki ginti (PARENT)  = LC-76 ka bhai
**SAWAAL**  `s="cbaebabacd", p="abc" -> [0,6]`. s me p ke saare anagram ki start index.

kyun: s[0..2]="cba" aur s[6..8]="bac" dono "abc" ke anagram

**SAAR**
```
LC-76 se farak: wahan EK map me t ki ginti, aana-jaana pe usi map ko ghatao-badhao; yahan DO map.
```

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "cbaeb", p = "abc". Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> lambai fix (p jitni) + andar ki ginti milani -> fixed window + do map (mp1 = p ki ginti, mp2 = window ki ginti)
>
> </details>
>
> 1. mp1, mp2 lo. p ke akshar mp1 me gino (bas ek baar).
> 2. i, j = 0, ans khaali.
> 3. while j: s[j] ko mp2 me ++.
> 4. if window == p ki size:
>    mp1 == mp2 to ans me i.
>    s[i] mp2 se --. 0 hua to? (mp1 me wo hai hi nahi). i++.
> 5. j++. Ant tak chala, ans likh.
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
                mp2.erase(s[i] - 'a');
            i++;
        }
        j++;
    }
    return ans;
}
```



████████████████████████████████████████████████

### ▸ LC-567 PERMUTATION IN STRING  = FIND-ALL-ANAGRAMS ka EXACT same code
**SAWAAL**  `s1="ab", s2="eidbaooo" -> true`. Kya s2 me s1 ka koi anagram (permutation) lagaatar substring ban ke maujood hai? true ya false.

kyun: s2[3..4]="ba" = "ab" ka permutation

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s1 = "ab", s2 = "xab". Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> s2 me s1 ka koi permutation = lambai fix + ginti milani -> anagram ka same code
>
> </details>
>
> 1. mp1, mp2 lo. s1 ke akshar mp1 me gino.
> 2. i, j = 0. Window kis string pe chalegi?
> 3. while j: s2[j] ko mp2 me ++.
> 4. if window == s1 ki size:
>    mp1 == mp2 to? (sawaal kya maangta)
>    s2[i] mp2 se --. 0 hua to? i++.
> 5. j++. Loop khatam, kuch na mila to?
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



████████████████████████████████████████████████

### ▸ LC-239 SLIDING WINDOW MAXIMUM  = monotonic DEQUE of INDICES (monotonic stack + front-expiry)
**SAWAAL**  `[1,3,-1,-3,5,3,6,7], k=3 -> [3,3,5,5,6,7]`. Har k size ki window ka sabse bada number lautao.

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

> [!TIP]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,3,-1,-3,5,3,6,7], k = 3. Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> har window ka MAX + window sarakti -> deque (aage sabse bada)
>
> </details>
>
> 1. dq lo: value rakhoge ya index? ans khaali.
> 2. for i: front window se bahar gaya (front == ?)? to pop_front. (khaali dq pe front padh sakte?)
> 3. peeche ke chhote (aur barabar?) pop_back. Phir i daalo.
> 4. window poori (i >= ?) to ans me front wala value.
> 5. Har i ki line likh, sheet ki deque tasveer se milao.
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
            ans.push_back(nums[dq.front()]);
    }
    return ans;
}
```


