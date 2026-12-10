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
> **Arpan bhai, copy nikaal.** Ye string likh: `"abba"` (har akshar ke neeche uska number, 0 se 3)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** string ka sabse lamba LAGAATAR tukda (substring) dhoondh jisme koi akshar do baar na aaye. Jawab = uski lambai.
> e.g. `"ab"`: a, b alag -> chalega, lambai 2. `"abb"`: b do baar -> nahi chalega.
>
> **2. Window i..j rakhenge, map me window ke har akshar ki ginti.** SW: j aage badhta, window kharab hui to i aage. Ab loop chala, string pe aage badh. Har j pe:
> - s[j] ko window me daal, map me uski ginti +1
> - s[j] ki ginti 1 se zyada (window me repeat)? -> left se s[i] nikaal, uski ginti -1, i aage
> - window ki lambai (j - i + 1) nikaal, ans me sabse badi yaad rakh
>
> Har j ki ek line bhar:
>
> ```
> j (s[j]) | kaun nikla, i | window | lambai | ans
> ---------+---------------+--------+--------+----
>          |               |        |        |
>          |               |        |        |
> ```
>
> **3.** j = 2 (doosra b) wali line pe ruk: left se a nikla, i = 1. Ab window me b kitni baar? Window theek hui? Ek nikaalna kaafi tha? Ek hi nikaal ke ruk jaata to j = 3 pe lambai kitni likhta?
>
> **4.** Isi j = 2 pe: ans PEHLE likh deta, nikaalna baad me, to kis window ki lambai likhi jaati? Usme repeat tha?
>
> **5.** Saari line bhar, ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `if (mp[s[j]] > 1)` (shrink me, ek se zyada nikalte) · `ans` shrink se pehle (window me repeat)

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
> **Arpan bhai, copy nikaal.** Ye string likh: `"AABABBA"`, k = 1 (har akshar ke neeche uska number, 0 se 6)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** zyada se zyada k akshar BADAL sakte ho (koi bhi akshar kuch bhi ban sakta). Sabse lamba lagaatar tukda chahiye jo badalne ke baad poora EK hi akshar ka ho jaaye. Jawab = uski lambai.
> e.g. `"AABA"` (0 se 3): ek B ko A bana -> `"AAAA"`, 1 badla, k = 1 -> chalega, lambai 4.
>
> **2. Window i..j rakhenge, map me window ke akshar ki ginti, aur maxFreq = window me sabse zyada aane wale akshar ki ginti.** SW: j aage badhta, window kharab hui to i aage. Ab loop chala, string pe aage badh. Har j pe:
> - s[j] window me daal, ginti +1, maxFreq update kar
> - window me kitne akshar badalne padenge, gin (kaise, step 3)
> - k se zyada? -> left se s[i] nikaal, ginti -1, i aage; jab tak theek na ho
> - lambai nikaal, maxLen me sabse badi
>
> Har j ki ek line bhar:
>
> ```
> j (s[j]) | window | maxFreq | badalne padenge | kaun nikla, i | maxLen
> ---------+--------+---------+-----------------+---------------+-------
>          |        |         |                 |               |
>          |        |         |                 |               |
> ```
>
> **3.** j = 3 wali line pe ruk: window `"AABA"`, A 3 baar. Kitne badalne padenge? Har window pe gin-gin ke nahi: lambai aur maxFreq se ek seedha hisaab kya banta?
>
> **4.** j = 4 wali line pe ruk: B joda, k se zyada badalne pade, A nikla, i = 1, window `"ABAB"`. Isme asli sabse zyada 2 baar, par maxFreq 3 hi pada hai. Ghata ke 2 karta to aur chhota karna padta? Na ghataya to aage kisi line pe maxLen galat BADA hua? Poori table dekh: ghatana zaroori hai?
>
> **5.** Saari line bhar, maxLen likh. Ab neeche code se mila.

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[1, 0, 0, 1, 1]`, k = 1 (har number ke neeche uska index)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** zyada se zyada k zero ko 1 bana sakte ho. Sabse lambi LAGAATAR 1 ki line kitni ban sakti?
> e.g. index 2 se 4 `[0, 1, 1]`: ek 0 palta -> `[1, 1, 1]`, lambai 3. Index 1 se 3 `[0, 0, 1]`: do zero, k = 1 -> nahi chalega.
>
> **2. Window i..j rakhenge, aur window me kitne zero hain (zeroCount).** SW: j aage badhta, window kharab hui to i aage. Ab loop chala, array pe aage badh. Har j pe:
> - nums[j] window me; zero hai to zeroCount +1
> - zeroCount k se zyada? -> left se nums[i] nikaal, i aage (zeroCount ka kya karna, tu dekh); jab tak theek na ho
> - lambai (j - i + 1) nikaal, ans me sabse badi
>
> Har j ki ek line bhar:
>
> ```
> j (nums[j]) | zeroCount | kaun nikla, i | lambai | ans
> ------------+-----------+---------------+--------+----
>             |           |               |        |
>             |           |               |        |
> ```
>
> **3.** j = 2 wali line pe ruk: zeroCount 2 > 1. Left se pehle nums[0] = 1 nikla. zeroCount ghataya? Window me asal me ab kitne zero bache? Har nikle number pe ghatana sahi hai? Har baar ghatata to aakhir me ans kitna aata?
>
> **4.** Saari line bhar, ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `zeroCount--` har baar shrink pe (sirf `nums[i] == 0` pe)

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[1, 2, 1, 3]` (ped ek line me, har number = us ped ke fal ka TYPE)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** tere paas 2 tokri, har tokri me sirf EK type ka fal. Kisi ped se shuru kar, right ki taraf lagaatar har ped se ek fal tod. Teesra type aaya to ruk. Zyada se zyada kitne fal?
> e.g. `[1, 2, 1]`: type 1 aur 2, do tokri me aa gaye -> 3. Poora `[1, 2, 1, 3]`: 3 type, teesri tokri nahi -> nahi chalega.
>
> **2. Window i..j rakhenge, map me window ke har type ki ginti.** SW: j aage badhta, window kharab hui to i aage. Ab loop chala, array pe aage badh. Har j pe:
> - fruits[j] window me, map me uski ginti +1
> - window me ALAG type 2 se zyada? (map se kaise dikhega, step 3) -> left se fruits[i] nikaal, ginti -1, i aage; jab tak theek na ho
> - lambai nikaal, ans me sabse badi
>
> Har j ki ek line bhar:
>
> ```
> j (fruits[j]) | map (type: ginti) | alag type | kaun nikla, i | lambai | ans
> --------------+-------------------+-----------+---------------+--------+----
>               |                   |           |               |        |
>               |                   |           |               |        |
> ```
>
> **3.** j = 2 wali line pe ruk: map {1: 2, 2: 1}. Alag type kitne? Map ki kaunsi cheez ye batati: kisi key ki ginti, ya kuch aur?
>
> **4.** j = 3 (3 aaya) wali line pe ruk: map {1: 2, 2: 1, 3: 1}, 3 type. Left se 1 nikla (1: 1), phir 2 nikla, 2 ki ginti 0. Ab map me kitni key dikhti? Tokri me asal me kitne type? 0 ginti wali key padi rahi to while kab rukta, i kahan tak bhaagta?
>
> **5.** Saari line bhar, ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* ginti 0 pe `mp.erase` nahi (0 wali key bhi `mp.size()` me)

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
> **Arpan bhai, copy nikaal.** Ye string likh: `"eceba"`, k = 2 (har akshar ke neeche uska number, 0 se 4)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** sabse lamba lagaatar tukda jisme zyada se zyada k ALAG akshar hon (ek akshar kitni bhi baar aa sakta). Jawab = uski lambai.
> e.g. `"ece"`: e, c = 2 alag -> chalega, lambai 3. `"eceb"`: e, c, b = 3 alag -> nahi chalega.
>
> **2. Upar FRUIT wala hi tareeka, bas 2 tokri ki jagah k.** Window i..j, map me har akshar ki ginti. Ab loop chala, string pe aage badh. Har j pe:
> - s[j] window me, ginti +1
> - alag akshar k se zyada? -> left se s[i] nikaal, ginti -1, i aage; jab tak theek na ho
> - lambai nikaal, ans me sabse badi
>
> Har j ki ek line bhar:
>
> ```
> j (s[j]) | map | alag kitne | kaun nikla, i | lambai | ans
> ---------+-----+------------+---------------+--------+----
>          |     |            |               |        |
>          |     |            |               |        |
> ```
>
> **3.** j = 3 (b aaya) wali line pe ruk: e, c, b = 3 alag. Left se e nikla (e: 1), abhi bhi 3. Phir c nikla, c ki ginti 0. Map ki key gin: c wali key ka kya kiya, tabhi alag 2 dikhenge?
>
> **4.** k = 1 se ek baar aur chala: jawab kya aaya?
>
> **5.** Saari line bhar, ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* ginti 0 pe `mp.erase` nahi (alag akshar galat gine)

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[1, 2, 1, 2, 3]`, k = 2 (har number ke neeche uska index)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** kitne LAGAATAR tukde (subarray) hain jinme THEEK k alag number hon (na kam, na zyada). Jawab = ginti.
> e.g. `[1, 2, 1]`: alag 1, 2 = 2 -> gino. `[1]`: sirf 1 alag -> nahi. `[1, 2, 3]` (2 se 4): 3 alag -> nahi.
>
> **2. SW seedha "zyada se zyada k alag" wale tukde gin leta (upar FRUIT / AT-MOST-K wali window).** Pehle wahi chala, atMost(nums, 2): window i..j, map me ginti. Ab loop chala, array pe aage badh. Har j pe:
> - nums[j] window me, ginti +1
> - alag 2 se zyada? -> left se nums[i] nikaal (ginti 0 ho to key hata), i aage; jab tak theek na ho
> - ab j pe KHATAM hone wale kitne tukde theek hain? wo ginti count me jodo (kitne, step 4)
>
> Har j ki ek line bhar:
>
> ```
> j (nums[j]) | window i..j | j pe khatam hone wale theek tukde | count
> ------------+-------------+-----------------------------------+------
>             |             |                                   |
>             |             |                                   |
> ```
>
> **3.** Ab sawaal "THEEK 2" maangta. atMost(2) ki ginti me kaun-kaun se tukde aa gaye jo theek 2 nahi (`[1]`, `[2]` jaise)? Unhe kaise hataoge? Wahi table ek aur baar, kis k ke saath bharna padega? Bhar.
>
> **4.** j = 2 pe window `[1, 2, 1]`: j pe khatam hone wale saare tukde likh (`[1]`, `[2, 1]`, ...), kitne bane? count me sirf 1 jodta to?
>
> **5.** count kis se shuru kiya? INT_MIN se shuru karta to atMost ka jawab sahi aata?
>
> **6.** k = 1 hota to doosra table kis k ka banta? Usme har j pe kya hota, count kitna? Uske liye alag if likhna padega?
>
> **7.** Dono count likh, jawab nikaal. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `atMostK` me `count = INT_MIN` (ginti 0 se) · k=1 ke liye alag special-case (`atMost(0)` khud 0)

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
> **Arpan bhai, copy nikaal.** Ye do string ek ke neeche ek likh: s = `"abcd"`, t = `"bcdf"`, maxCost = 3
>
> **1. Pehle sawaal dekh, kya maang raha hai:** s ke har akshar ko t ke USI jagah wale akshar me badalna hai. Ek jagah ka cost = dono akshar ka farak (a -> b = 1, a -> d = 3). Lagaatar tukda chuno jiska kul cost maxCost tak ho. Sabse lamba kitna?
> e.g. jagah 0: a -> b, cost 1. Jagah 3: d -> f, cost 2.
>
> **2. Pehle teesri line me har jagah ka cost likh. Ab us cost ki line pe window i..j, aur window ka kul cost.** SW: j aage badhta, window kharab hui to i aage. Ab loop chala. Har j pe:
> - cost[j] window ke jod me
> - jod maxCost se zyada? -> left ka cost[i] jod se ghata, i aage; jab tak theek na ho
> - lambai nikaal, ans me sabse badi
>
> Har j ki ek line bhar:
>
> ```
> j (cost[j]) | jod | kaun nikla, i | lambai | ans
> ------------+-----+---------------+--------+----
>             |     |               |        |
>             |     |               |        |
> ```
>
> **3.** j = 3 wali line pe ruk: jod kitna hua? Kaun-kaun nikla, i kahan ruka? Ab sirf cost ki line dekh: ye kaunsa purana sawaal hai, bas bhes badla?
>
> **4.** Saari line bhar, ans likh. Ab neeche code se mila.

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[2, 3, 1, 2, 4, 3]`, target = 7 (har number ke neeche uska index)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** sabse CHHOTA lagaatar tukda dhoondh jiska jod target (7) ya usse zyada ho. Jawab = uski lambai. Koi tukda na bane to 0. Saare number plus.
> e.g. `[2, 3, 1, 2]`: jod 8 >= 7 -> chalega, lambai 4. `[1, 2, 4]`: jod 7 -> lambai 3.
>
> **2. Window i..j, aur window ka jod. Yahan CHHOTA chahiye:** j aage badhta, window THEEK (jod >= 7) hote hi lambai likho, aur left se nikaal ke aur chhoti karke dekho. Ab loop chala, array pe aage badh. Har j pe:
> - nums[j] jod me
> - jod >= 7? -> abhi ki lambai likh (size me chhoti wali rakh), left se nums[i] ghata, i aage
>
> Har j ki ek line bhar:
>
> ```
> j (nums[j]) | jod | lambai likhi | kaun nikla, i | size
> ------------+-----+--------------+---------------+-----
>             |     |              |               |
>             |     |              |               |
> ```
>
> **3.** j = 4 (4) wali line pe ruk: jod 10. Ek nikaal ke ruk gaya: ab jod kitna, abhi bhi >= 7? Ek nikaalna kaafi tha? Har j pe ek hi nikaal ke rukta to aakhir me size kitna aata?
>
> **4.** `[1, 1, 1]`, target = 11 pe chala: koi window bani? size me kya pada reh gaya? Seedha wahi lauta diya to?
>
> **5.** Saari line bhar, size likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* seedha `return size` (koi window na bani to `INT_MAX`)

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

---


## FIXED size k (while ki jagah IF)



████████████████████████████████

### ▸ MAX SUM OF K (FIXED)
**SAWAAL**  `[2,1,5,1,3,2], k=3 -> 9`. Har size-k window ka sum, sabse bada.

kyun: window sums 8, 7, 9, 6 -> max 9 (5+1+3)
- **aur e.g.** `[1,9,-1,-2,7,3,-1,2], k=4 -> 13` · `[5], k=1 -> 5`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana: `[2, 1, 5, 1, 3, 2]`, k = 3 (har number ke neeche uska index)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** har k = 3 lambe lagaatar tukde ka jod nikaal. Sabse bada jod chahiye.
> e.g. `[2, 1, 5]` = 8. `[1, 5, 1]` = 7.
>
> **2. Size fix (k) hai, to IF wali window:** j aage badhta, window k ki hote hi jod likho aur left se ek nikaalo. Ab loop chala, array pe aage badh. Har j pe:
> - nums[j] jod me
> - window ki lambai k ho gayi? -> jod maxSum se mila (bada rakh), left se nums[i] ghata, i aage
>
> Har j ki ek line bhar:
>
> ```
> j (nums[j]) | jod | window poori? | maxSum | kaun nikla, i
> ------------+-----+---------------+--------+--------------
>             |     |               |        |
>             |     |               |        |
> ```
>
> **3.** `[-1, -2, -3]`, k = 2 pe chala: maxSum kis se shuru kiya? 0 se shuru karta to aakhir me kya aata? Sahi jawab kya hai?
>
> **4.** Saari line bhar, maxSum likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `maxSum = 0` (sab negative pe 0 aata)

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
> **Arpan bhai, copy nikaal.** Ye card line me bana: `[1, 2, 3, 4, 5, 6, 1]` (har number = card ke point), k = 3
>
> **1. Pehle sawaal dekh, kya maang raha hai:** har baar sirf KINARE se ek card utha sakte: ya shuru se, ya aakhri se. Kul k = 3 card uthane hain (dono kinare milake 3, har kinare se 3 nahi). Uthaye card ke point ka jod sabse bada chahiye.
> e.g. shuru se 1, phir aakhri se 1, phir aakhri se 6 -> 1 + 1 + 6 = 8.
>
> **2. Fixed size window lagegi (MAX SUM OF K wali, IF), par uthaye card lagaatar nahi baithe (kuch shuru me, kuch aakhri me), un pe seedha window nahi chalti.** Pehle saare tarike likh: shuru se 3 / shuru 2 + aakhri 1 / shuru 1 + aakhri 2 / aakhri se 3. Har tarike me jo card BACHE, unhe gol kar: kahan baithe, kitne, lagaatar hain?
>
> **3.** Ab jo lagaatar hai, us pe window chala (size wahi jo step 2 me dikha). Har j pe:
> - card[j] jod me
> - window poori hui? -> jod likh (sabse bada rakhoge ya sabse chhota, step 4), left se card[i] ghata, i aage
>
> Har j ki ek line bhar:
>
> ```
> j (card) | jod | window poori? | ab tak rakha | kaun nikla, i
> ---------+-----+---------------+--------------+--------------
>          |     |               |              |
>          |     |               |              |
> ```
>
> **4.** Saare card ka jod (Total) nikaal. Bache card ka jod + uthaye card ka jod = ? Uthaye ka jod sabse BADA chahiye, to bache ka jod sabse bada chahiye ya sabse chhota?
>
> **5.** Har kinare se 3 utha liye (shuru 3 + aakhri 3 = 6 card) to window kitni bachi? Sawaal kul 3 maangta ya har taraf 3?
>
> **6.** `[5, 1, 1, 2]`, k = 2 pe sirf aakhri se 2 uthaye to kitna aaya? Saare tarike gin ke sahi kitna?
>
> **7.** Jawab Total aur window wale jod se likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* sirf peeche se k card (aage + peeche mila ke) · har kinare se k, window `L - 2k` (kul k hi) · liye hue card pe seedha SW (wo lagaatar nahi)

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[1, 2, 1]`, k = 2 (har number ke neeche uska index)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** do BARABAR number dhoondh (do alag index pe) jinke index ka farak k ya usse kam ho. Mile to true, warna false.
> e.g. `[1, 2, 3, 1]`, k = 2: index 0 aur 3 pe 1, farak 3 > 2 -> ye jodi nahi chalegi.
>
> **2. Window me pichhle k number rakhenge, set me (turant pata chale "ye number pehle dikha?"). Size fix k -> IF wali window.** Ab loop chala, array pe aage badh. Har j pe:
> - nums[j] set me pehle se hai? -> true lautao
> - window i..j (nums[j] ko milake) k se lambi ho gayi? -> left wala nums[i] set se nikaal, i aage
> - nums[j] set me daal
>
> Har j ki ek line bhar:
>
> ```
> j (nums[j]) | set me mila? | kaun nikla, i | set (daalne ke baad)
> ------------+--------------+---------------+--------------------
>             |              |               |
>             |              |               |
> ```
>
> **3.** j = 1 wali line pe ruk: window ki lambai kitni, k kitna? Nikaalne ki shart `j - i + 1 > k` likhi ya `>= k`? `>= k` se chala to j = 2 pe 1 set me milta?
>
> **4.** j = 0 pe pehle nums[0] set me daal diya, phir dekha "set me hai?": kya mila? Kisse mila?
>
> **5.** `[4, 4]`, k = 0 pe isi loop se chala: kya lautaya? Farak 0 matlab same index, do alag jagah ki jodi ban sakti? Loop se pehle kya dekhna padega?
>
> **6.** Kis j pe kya lautaya, likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `k = 0` alag nahi sambhala (`[4,4], k=0` pe true) · pehle `insert`, phir `count` (khud se hi match)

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

---


## KITNE (ginti, length nahi)



████████████████████████████████

### ▸ SUBARRAY PRODUCT < K (LC-713)
**SAWAAL**  `[10,5,2,6], k=100 -> 8`. Positive numbers, kitne subarray jinka guna k se kam.

kyun: 4 akele + [10,5]=50, [5,2]=10, [2,6]=12, [5,2,6]=60 = 8; [10,5,2]=100 kam nahi
- **aur e.g.** `[1,2,3], k=0 -> 0` · `[1,1,1], k=2 -> 6`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana: `[10, 5, 2, 6]`, k = 100 (har number ke neeche uska index)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** kitne lagaatar tukde hain jinka GUNA k se KAM ho (barabar nahi chalega). Saare number plus. Jawab = ginti.
> e.g. `[5, 2]`: 5 x 2 = 10 < 100 -> gino. `[10, 5, 2]`: 100, barabar -> nahi.
>
> **2. Window i..j, aur window ka guna (prod).** SW: j aage badhta, window kharab (guna >= k) hui to i aage. Ab loop chala, array pe aage badh. Har j pe:
> - prod me nums[j] guna kar (prod kis se shuru, tu soch)
> - prod >= k? -> left wale nums[i] se prod me bhaag de, i aage; jab tak theek na ho
> - j pe KHATAM hone wale kitne theek tukde? count me jodo
>
> Har j ki ek line bhar:
>
> ```
> j (nums[j]) | prod | kaun nikla, i | j pe khatam hone wale | count
> ------------+------+---------------+-----------------------+------
>             |      |               |                       |
>             |      |               |                       |
> ```
>
> **3.** j = 3 (6) wali line pe ruk: window `[5, 2, 6]`. j pe khatam hone wale tukde likh: `[6]`, `[2, 6]`, ... kitne? Sab theek? Window ki lambai se kya rishta?
>
> **4.** `[1]`, k = 1 pe chala: prod 1 >= 1, 1 nikla, prod phir 1, i = 1. prod abhi bhi >= 1: agla kaun nikalta? Array me kuch bacha hai? Rukne ke liye aur kya dekhna padega?
>
> **5.** `[1, 2, 3]`, k = 0: koi guna 0 se kam ho sakta? Loop chalane se pehle hi jawab pata hai?
>
> **6.** Saari line bhar, count likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* shrink ki shart sirf `prod >= k` (`i <= j` bina) · `k = 0` ka check nahi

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
> **Arpan bhai, copy nikaal.** Ye do string likh: s = `"BDAB"`, t = `"AB"` (s ke har akshar ke neeche uska number, 0 se 3)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** s ka sabse CHHOTA lagaatar tukda dhoondh jisme t ke saare akshar hon, utni hi baar jitni t me (t = "AA" ho to do A chahiye). Na mile to "".
> e.g. `"BDA"` (0 se 2): B, A dono -> chalega, lambai 3. `"BD"`: A nahi -> nahi chalega.
>
> **2. Zaroorat wala map: mp me t ki ginti (A: 1, B: 1), count = abhi kitne akshar chahiye (shuru me t ki lambai). CHHOTA chahiye, to MIN SUBARRAY jaisa: window theek hote hi lambai likho aur left se chhota karte jao.** Ab loop chala, s pe aage badh. Har j pe:
> - s[j] t ka abhi-zaroori akshar hai (mp me ginti > 0)? -> count -1
> - mp me s[j] ki ginti ghata (sirf zaroori wale ki, ya har akshar ki? step 3)
> - count 0 (sab mil gaye)? -> lambai likh (chhoti mili to minLen aur shuru index yaad), left se s[i] nikaal: mp me +1, ab wo zaroori ban gaya (> 0) to count +1, i aage; jab tak count 0 rahe
>
> Har j ki line bhar, while ka har chakkar alag line:
>
> ```
> j (s[j]) | mp (A, B, D) | count | lambai, minLen, index | kaun nikla, i
> ---------+--------------+-------+-----------------------+--------------
>          |              |       |                       |
>          |              |       |                       |
> ```
>
> **3.** j = 1 (D) wali line pe ruk: D t me hai hi nahi. mp[D] ghataya ya chhod diya? Dono tarah aage chala: j = 3 pe shrink me D nikla, mp[D] +1 hua -> kitna bana, > 0? count badha? D kabhi zaroori tha? Dono tarah ka jawab likh, kaunsa sahi?
>
> **4.** Loop khatam: minLen aur index se string bana. `s = "a"`, `t = "aa"` pe koi window bani? Tab kya lautaoge?
>
> **5.** Jawab likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `mp[s[j]]--` `if` ke andar (t me na hone wala bhi minus)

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
> **Arpan bhai, copy nikaal.** Ye string likh: `"aaacb"` (har akshar ke neeche uska number, 0 se 4)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** kitne lagaatar tukde (substring) hain jinme a, b, c teeno kam se kam ek-ek baar hon. Jawab = ginti.
> e.g. `"acb"` (2 se 4): teeno -> gino. `"cb"`: a nahi -> nahi.
>
> **2. Upar MIN WINDOW wali hi machine, t = "abc" (mp me a: 1, b: 1, c: 1, count = 3).** Ab loop chala, string pe aage badh. Har j pe:
> - s[j] zaroori tha to count -1, mp me uski ginti ghata
> - count 0 (teeno mil gaye)? -> left se s[i] nikaal (mp +1, zaroori ban gaya to count +1), i aage; jab tak count 0 rahe
> - ab ans me jodo (kitna, step 3)
>
> Har j ki ek line bhar:
>
> ```
> j (s[j]) | count | kaun nikla | i kahan ruka | ans += | ans
> ---------+-------+------------+--------------+--------+----
>          |       |            |              |        |
>          |       |            |              |        |
> ```
>
> **3.** j = 4 (b) wali line pe ruk: shrink ke baad i kahan ruka? j pe khatam hone wale saare tukde likh: shuru 0 se, 1 se, ... 4 se. Kin me teeno hain: shuru 0 se i-1 tak wale, ya i se j tak wale? To ans me kitna jodoge, `j - i + 1` ya kuch aur?
>
> **4.** Saari line bhar, ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `ans += j - i + 1` (product < k wala)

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
> **Arpan bhai, copy nikaal.** Ye do string likh: s = `"cbab"`, p = `"ab"` (s ke har akshar ke neeche uska number, 0 se 3)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** ANAGRAM = wahi akshar, utni hi baar, kram kuch bhi (`"ba"` = `"ab"` ka anagram). s me jahan-jahan p ka anagram lagaatar baitha ho, uska SHURU index lautao.
> e.g. 0 se 1 `"cb"`: c to p me hai hi nahi -> nahi. 1 se 2 `"ba"` -> haan, index 1.
>
> **2. Window ka size fix = p ki lambai (2) -> IF wali window. mp1 = p ki ginti (ek baar), mp2 = window ki ginti.** Ab loop chala, s pe aage badh. Har j pe:
> - s[j] mp2 me +1
> - window 2 ki hui? -> mp1 == mp2 to i ans me likh; phir left wala s[i] mp2 me -1, i aage
>
> Har j ki ek line bhar:
>
> ```
> j (s[j]) | mp2 | window poori? | mp1 == mp2? | ans | kaun nikla, i
> ---------+-----+---------------+-------------+-----+--------------
>          |     |               |             |     |
>          |     |               |             |     |
> ```
>
> **3.** j = 1 ke baad c nikla, mp2 me c ki ginti 0. j = 2 pe mp2 me kya-kya pada hai? mp1 = {a: 1, b: 1} se barabar hoga? 0 wali key ka kya karna padega?
>
> **4.** Har window ka substring bana ke anagram check karta to har window pe kitna kaam? s 1 lakh lambi, p 50 hazaar ho to?
>
> **5.** Saari line bhar, ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* har window ka `substr` bana ke `isAnagram` (TLE) · ginti 0 pe `mp2.erase` nahi (`mp1 == mp2` kabhi nahi)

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
> **Arpan bhai, copy nikaal.** Ye do string likh: s1 = `"ab"`, s2 = `"xba"`
>
> **1. Pehle sawaal dekh, kya maang raha hai:** s2 me kahin s1 ka koi anagram (wahi akshar, utni hi baar, kram kuch bhi) LAGAATAR baitha hai? Haan to true, warna false.
> e.g. s2 = `"bxa"` hota: b aur a dono hain, par beech me x, lagaatar nahi -> false.
>
> **2. Upar FIND ALL ANAGRAMS wali hi window: fixed size, mp1 = ek string ki ginti, mp2 = window ki ginti (0 hui to key hata).** Window kis string pe chalegi aur size kitna, tu tay kar (step 3). Ab loop chala. Har j pe:
> - naya akshar mp2 me +1
> - window poori? -> mp1 == mp2? (mila to kya karna, step 4); left wala mp2 se -1 (0 ho to hata), i aage
>
> Har j ki ek line bhar:
>
> ```
> j (akshar) | mp2 | window poori? | mp1 == mp2? | kaun nikla, i
> -----------+-----+---------------+-------------+--------------
>            |     |               |             |
>            |     |               |             |
> ```
>
> **3.** Window kis string pe chalayi? s1 = "ab" pe chalata to kya dhoondh raha hota, aur dhoondhna kahan hai? mp1 kiski ginti, window ka size kitna?
>
> **4.** Find all anagrams me mila to index push kiya tha. Yahan kya lautana hai? Mila to aage chalna zaroori?
>
> **5.** Kis j pe kya lautaya, likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* window s1 pe chalayi (dhoondhna s2 me hai)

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[3, 1, 2, 0]`, k = 3 (har number ke neeche uska index)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** k = 3 lambi window shuru se aakhri tak ek-ek khisak. Har window ka sabse BADA number lautao.
> e.g. pehli window `[3, 1, 2]` -> 3.
>
> **2. Deque rakhenge (dono taraf se nikaal sakte): front pe window ka max, peeche ke chhote bekaar (aaj wala jab tak window me hai, wo max ban hi nahi sakte).** Deque me kya rakhoge, number ya kuch aur, step 3. Ab loop chala, i = 0 se aage. Har i pe:
> - front wala window se bahar chala gaya? -> pop_front
> - back wala nums[i] se chhota (ya barabar)? -> pop_back; jab tak aisa milta rahe
> - i wala back pe daal
> - pehli poori window ban chuki? -> front wala ans me likh
>
> Har i ki ek line bhar:
>
> ```
> i (nums[i]) | front se nikla | back se nikle | deque (front -> back) | ans me likha
> ------------+----------------+---------------+-----------------------+-------------
>             |                |               |                       |
>             |                |               |                       |
> ```
>
> **3.** i = 3 wali line pe ruk: front pe 3 (index 0 wala). Window `[1, 2, 0]` me wo hai? Kaise pata chalega ki front wala bahar chala gaya? `[3, 3, 1, 0]`, k = 3 pe deque me sirf number rakh ke chala: i = 3 pe bahar jaane wala (index 0) bhi 3, front pe bhi 3. Front nikaal diya to ans me kya gaya? Window `[3, 1, 0]` ka max kya hai? Sirf number kaafi, ya kuch aur rakhna padega?
>
> **4.** i = 0 se hi har i pe ans me likh diya to ans kitna lamba bana? Pehli poori window kis i pe banti hai, k se kya rishta?
>
> **5.** Kram ulta: i = 3 pe PEHLE ans likh diya, phir bahar wala nikaala aur 0 daala: ans me kya gaya, sahi kya?
>
> **6.** Saari line bhar, ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* record pehle, ya kram ulta (1 -> 2 -> 3) · deque me value (index chahiye) · har `i` pe record (`i >= k - 1` bina)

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

**Milte-julte (mann ho to):** LC-1438 Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit


