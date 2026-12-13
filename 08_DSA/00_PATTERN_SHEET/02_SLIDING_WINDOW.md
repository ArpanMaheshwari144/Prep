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
> - dono sawaal me k ek hi cheez hai: Max-Sum-of-K me nums = [2,1,5], k = 2 · Product < K me nums = [1,1,10], k = 10. dono me window ki bracket bana ke dry run kar: pehle me window kitni badi rehti, k se kya rishta? doosre me k se kya milate ho, lambai ya guna? j = 2 pe kitne nikaalne pade? dekh kahan ek nikaalna kaafi hai aur kahan baar-baar.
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
> ★ EDGE (variable window): shrink me count 0 ho jaaye to map se ERASE karo, warna map.size() jhooth bolega.
>
> </details>

---

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: LAMBA WALE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 7 sawaal EK HI PARIVAAR ke: No-Repeat -> Char Replacement -> Max Ones III -> Fruit Baskets -> At-Most-K Distinct -> Exactly K Distinct -> Equal Substring Budget.**
> (kharab hote hi chhota karo, while ke BAAD ans = max)
> Saancha (tera hi code):
> ```
> no-repeat     mp[s[j]]++;   while (mp[s[j]] > 1) { mp[s[i]]--; i++; }   ans = max(ans, j - i + 1);
>
> char replace  mp[s[j]]++;   maxFreq = max(maxFreq, mp[s[j]]);
>               while (j - i + 1 - maxFreq > k) { mp[s[i]]--; i++; }
>
> max ones III  if (nums[j] == 0) zeroCount++;
>               while (zeroCount > k) { if (nums[i] == 0) zeroCount--; i++; }
>
> fruit         mp[fruits[j]]++;
>               while (mp.size() > 2) { mp[fruits[i]]--; if (mp[fruits[i]] == 0) mp.erase(fruits[i]); i++; }
>
> at-most-k     while (mp.size() > k)   <- upar wala fruit, 2 ki jagah k
>
> exactly k     count += j - i + 1;   return atMostK(nums, k) - atMostK(nums, k - 1);
>               <- upar wala at-most-k
>
> budget        cost += abs(s[j] - t[j]);
>               while (cost > maxCost) { cost -= abs(s[i] - t[i]); i++; }
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".



████████████████████████████████

### ▸ LONGEST SUBSTRING NO-REPEAT (LC-3)

**SAWAAL**  `"abcabcbb" -> 3`. Sabse lambi substring jisme koi char repeat na ho.
kyun: "abc" me teeno alag = 3; agla a aate hi repeat, isse lamba koi substring nahi
- **aur e.g.** `"bbbbb" -> 1` · `"pwwkew" -> 3` · `"" -> 0`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye string likh:
>
> ```
> index:  0  1  2  3
> s    :  a  b  b  a
> ```
>
> **Sawaal:** sabse lamba lagaataar substring jisme koi akshar do baar na aaye. Jawab = uski lambai.
> Jawab 2 hona chahiye: `"ab"` (index 0-1) ya `"ba"` (index 2-3).
>
> **Chal, saath chalte hain.** Window ka left aur right dekhta ja, aur window me kaun akshar kitni baar hai.
>
> **index 0:** a aaya. Window `"a"`, sab alag. Lambai 1.
>
> **index 1:** b aaya. Window `"ab"`, sab alag. Lambai 2.
>
> **index 2:** b aaya. Window `"abb"`, b do baar, window kharab. Left se a nikla: `"bb"`. b abhi bhi do baar.
> Ek nikaal ke ruk jaaye to? Isi `"bb"` ke saath index 3 pe a daal: window `"bba"`, lambai kitni likhi jaati? Jawab to 2 hai.
>
> **Dekha?** Har index pe ek hi sawaal: naya akshar aaya, koi do baar ho gaya, to left se kab TAK nikaalna? Aur lambai kab likhoge, window theek hone se pehle ya baad?
> Window me kaun akshar kitni baar hai, ye kis DS me rakhoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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
> **Arpan bhai, copy nikaal.** Ye string likh, k = 1:
>
> ```
> index:  0  1  2  3  4
> s    :  A  A  B  A  B
> ```
>
> **Sawaal:** zyada se zyada k akshar BADAL sakte ho (koi bhi akshar kuch bhi ban sakta). Sabse lamba lagaataar substring chahiye jo badalne ke baad poora EK hi akshar ka ho jaaye. Jawab = uski lambai.
> Jawab 4 hona chahiye: `"AABA"` (index 0-3), ek B ko A bana -> `"AAAA"`.
>
> **Chal, saath chalte hain.** Window dekhta ja, usme kaun akshar kitni baar, aur kitne badalne padenge.
>
> **index 0:** A. Window `"A"`, kuch nahi badalna. Lambai 1.
>
> **index 1:** A. Window `"AA"`, kuch nahi badalna. Lambai 2.
>
> **index 2:** B. Window `"AAB"`, A 2 baar, B ko A bana: 1 badla, k = 1, chalega. Lambai 3.
>
> **index 3:** A. Window `"AABA"`, A 3 baar, phir 1 badla. Lambai 4.
> Har window pe gin-gin ke nahi: lambai 4 aur sabse zyada wala 3, inse "kitne badalne" seedha kaise niklega?
>
> **index 4:** B. Window `"AABAB"`, 2 badalne padenge, k se zyada. Left se A nikla: `"ABAB"`, ab A 2 aur B 2.
> Sabse zyada wala tu ab bhi 3 maan ke chala to kya hua, aur 2 karke chala to kya? Kisi bhi tarah jawab 4 se upar gaya?
>
> **Dekha?** Har index pe ek hi sawaal: is window me kitne badalne padenge, aur wo k se zyada to left se kab tak nikaalna.
> Aisa kaunsa DS jo window ke har akshar ki ginti rakhe? Aur "sabse zyada wala" ek alag number me rakhoge, to nikalte waqt usko ghatana zaroori hai?
>
> **Ab code likh, neeche wale code se mila.**

<details><summary>CORE TRICK (dry run ke baad khol)</summary>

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

</details>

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
> **Arpan bhai, copy nikaal.** Ye array bana, k = 1:
>
> ```
> index:  0  1  2  3  4
> nums :  1  0  0  1  1
> ```
>
> **Sawaal:** zyada se zyada k zero ko 1 bana sakte ho. Sabse lamba lagaataar 1 wala subarray kitna ban sakta?
> Jawab 3 hona chahiye: `[0, 1, 1]` (index 2-4), ek 0 palta -> `[1, 1, 1]`.
>
> **Chal, saath chalte hain.** Window dekhta ja, aur usme kitne zero hain.
>
> **index 0:** 1. Window `[1]`, zero 0. Lambai 1.
>
> **index 1:** 0. Window `[1, 0]`, ek zero, k = 1, chalega. Lambai 2.
>
> **index 2:** 0. Window `[1, 0, 0]`, do zero, kharab. Left se index 0 wala 1 nikla: `[0, 0]`, abhi bhi do zero.
> Wo 1 nikla tab zero ki ginti ghatayi? Kab ghategi? Aur kab tak nikaalna?
>
> **index 3, 4:** khud chala. Lambai 3 tak pahunchi?
>
> **Dekha?** Har index pe ek hi sawaal: window me zero k se zyada ho gaye to left se kab tak nikaalna, aur nikalte waqt ginti kab ghategi.
> Yahan window ke liye map chahiye, ya ek ginti kaafi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `zeroCount--` har baar shrink pe (sirf `nums[i] == 0` pe) · grill 11-Dec: pehle LC-424 wala "max frequency" socha; yahan sirf 0 ki ginti (`[0,0,0,1]`, k=1 pe max frequency 3 deti, sahi 2)
>
> Purani line `if (zeroCount == k)`: `[1,1,0]`, k=2 pe 0 aaya, sahi 3. Zero k tak ho sakte hain, k se ZYADA hon tabhi chhota karo.
>
> </details>

<details><summary>CORE LEARNING: ans bina shart update (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **CORE LEARNING:** ans UNCONDITIONAL update (bina kisi shart ke).
>
> kyun: upar while(zeroCount>k) shrink ke BAAD window HAMESHA valid (<=k) -> yahan pahunchte hi valid -> condition faltu.

</details>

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
> **Arpan bhai, copy nikaal.** Ped ek line me, har number = us ped ke fal ka TYPE:
>
> ```
> index :  0  1  2  3
> fruits:  1  2  1  3
> ```
>
> **Sawaal:** tere paas 2 tokri, har tokri me sirf EK type ka fal. Kisi ped se shuru kar, right ki taraf lagaataar har ped se ek fal tod. Teesra type aaya to ruk. Zyada se zyada kitne fal?
> Jawab 3 hona chahiye: `[1, 2, 1]` (index 0-2), type 1 aur 2.
>
> **Chal, saath chalte hain.** Window dekhta ja, aur usme har type kitni baar.
>
> **index 0:** type 1. Tokri: 1 ek baar. Lambai 1.
>
> **index 1:** type 2. Tokri: 1 ek, 2 ek. Do type, chalega. Lambai 2.
>
> **index 2:** type 1. Tokri: 1 do baar, 2 ek. Abhi bhi do type. Lambai 3.
>
> **index 3:** type 3. Teen type, kharab. Left se 1 nikla: 1 ab ek baar, abhi bhi teen type. Left se 2 nikla: 2 ki ginti 0.
> Ab tokri me asal me kitne type? Tera likha "2: 0" bhi gina gaya to kitne dikhenge, aur tu kab tak nikaalta rahega?
>
> **Dekha?** Har index pe ek hi sawaal: window me ALAG type kitne.
> Aisa kaunsa DS jo type aur uski ginti dono rakhe, aur jisse alag type seedha gine ja sakein? Ginti 0 wale type ka us DS me kya karoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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
> **Arpan bhai, copy nikaal.** Ye string likh, k = 2:
>
> ```
> index:  0  1  2  3  4
> s    :  e  c  e  b  a
> ```
>
> **Sawaal:** sabse lamba lagaataar substring jisme zyada se zyada k ALAG akshar hon (ek akshar kitni bhi baar aa sakta). Jawab = uski lambai.
> Jawab 3 hona chahiye: `"ece"` (index 0-2), sirf e aur c.
>
> **Chal, saath chalte hain.** Window dekhta ja, aur usme har akshar kitni baar.
>
> **index 0:** e. 1 alag. Lambai 1.
>
> **index 1:** c. e, c = 2 alag. Lambai 2.
>
> **index 2:** e. e 2 baar, c 1. Abhi bhi 2 alag. Lambai 3.
>
> **index 3:** b. e, c, b = 3 alag, kharab. Left se e nikla (e: 1), abhi bhi 3 alag. Left se c nikla, c ki ginti 0.
> Ab alag kitne? c wali entry padi rahi to kitne gine jaayenge?
>
> **index 4:** khud chala. Jawab 3 se upar gaya?
>
> **Dekha?** Upar FRUIT wala hi sawaal, bas 2 ki jagah k: window me ALAG kitne.
> Wahi DS, aur ginti 0 wali entry ka wahi kaam? k = 1 se ek baar aur chala: kya aaya?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> ginti 0 pe `mp.erase` nahi (alag akshar galat gine)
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

<details><summary>SAAR (dry run ke baad khol)</summary>

```
   atMostK = fruit ka code, bas max ki jagah COUNT (ans += j-i+1).
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar FRUIT / AT-MOST-K ka bhai.
- Upar "zyada se zyada k alag" wali sabse lambi window thi. Yahan "theek k alag" wale kitne: kis j pe window chhoti karni hai, ye theek k pe saaf tay hota hai?
- copy pe [1,2,1], k = 2: saare subarray haath se likh, har ek ke alag number gin. "zyada se zyada 2" wale kitne, "theek 2" wale kitne?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, k = 2:
>
> ```
> index:  0  1  2
> nums :  1  2  1
> ```
>
> **Sawaal:** kitne subarray hain jinme THEEK k alag number hon (na kam, na zyada). Jawab = ginti.
> Jawab 3 hona chahiye: `[1, 2]` (index 0-1), `[2, 1]` (index 1-2), `[1, 2, 1]` (index 0-2).
>
> **Chal, saath chalte hain.** Upar AT-MOST-K wali window chala, aur har index pe dekh ki yahan KHATAM hone wale kaun se subarray bane.
>
> **index 0:** 1. Window `[1]`. Yahan khatam: `[1]`.
>
> **index 1:** 2. Window `[1, 2]`, 2 alag, theek. Yahan khatam: `[2]`, `[1, 2]`.
>
> **index 2:** 1. Window `[1, 2, 1]`, abhi bhi 2 alag. Yahan khatam: `[1]`, `[2, 1]`, `[1, 2, 1]`.
> Har index pe kitne subarray khatam hue, aur window ki lambai se kya rishta? Inme kaun theek 2 wale, aur kaun sirf "zyada se zyada 2" wale?
>
> **Dekha?** Ye window seedha "zyada se zyada k alag" wale gin leti, "theek k" wale nahi.
> Jo 1 alag wale (`[1]`, `[2]`, `[1]`) bhi gine gaye, unhe kaise hataoge? Wahi window kis k se ek baar aur chalaoge?
> Ginti kis se shuru karoge? Aur k = 1 hota to wo doosri window kis k se chalti, uske liye alag if chahiye?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `atMostK` me `count = INT_MIN` (ginti 0 se) · k=1 ke liye alag special-case (`atMost(0)` khud 0)
>
> </details>

<details><summary>CHAAL (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **CHAAL:** "exactly K" seedha SW se count ganda (boundary saaf nahi).
> atMost(k) = "0..k distinct wale SAB" ; atMost(k-1) = "0..k-1 wale sab" ; ghata do -> exactly k.
> (jaise  <=5  -  <=1  =  2..5)
>
> **WHY (bucket):** atMost(k) = CUMULATIVE dabba = (distinct=1) + (distinct=2) + ... + (distinct=k).
> atMost(k-1) = wahi bina aakhri layer.  ghata do -> sirf (distinct=k) bacha (baaki cancel).
> jaise bade dabbe me se chhota nikaalo -> extra layer = exactly k.

</details>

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

<details><summary>FAMILY note (dry run ke baad khol)</summary>

**FAMILY:** fruit-into-baskets · longest-k-distinct · (koi bhi "exactly K" -> atMost(k)-atMost(k-1))

</details>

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

<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

```
  s      a  b  c  d
  t      b  c  d  f
  cost   1  1  1  2        (har jagah |s[i] - t[i]|)

        [1  1  1] 2        jod 3 <= 3  -> lambai 3   <- answer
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
> **Arpan bhai, copy nikaal.** Ye do string ek ke neeche ek likh, maxCost = 3:
>
> ```
> index:  0  1  2  3
> s    :  a  b  c  d
> t    :  b  c  d  f
> ```
>
> **Sawaal:** s ke har akshar ko t ke USI index wale akshar me badalna hai. Ek index ka cost = dono akshar ka farak (a -> b = 1, d -> f = 2). Lagaataar substring chuno jiska kul cost maxCost tak ho. Sabse lamba kitna?
> Jawab 3 hona chahiye: index 0-2, cost 1 + 1 + 1 = 3.
>
> **Chal, saath chalte hain.** Har index ka cost likh, aur window ka kul cost dekhta ja.
>
> **index 0:** a -> b, cost 1. Window ka jod 1. Lambai 1.
>
> **index 1:** b -> c, cost 1. Jod 2. Lambai 2.
>
> **index 2:** c -> d, cost 1. Jod 3, budget ke andar. Lambai 3.
>
> **index 3:** d -> f, cost 2. Jod 5, kharab. Left se index 0 ka 1 nikla: jod 4, abhi bhi 3 se zyada.
> Kab tak nikaalega? Left kahan ruka?
>
> **Dekha?** Har index pe ek hi sawaal: jod budget ke andar hai, nahi to left se kab tak.
> Ab sirf cost wali line dekh: ye upar ka kaunsa sawaal hai, bas bhes badla? Usme window ke liye kya rakha tha?
>
> **Ab code likh, neeche wale code se mila.**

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


#### ── AKELA SAWAAL (koi parivaar nahi): CHHOTA wala (theek rahe tab tak chhota karo, ans while ke ANDAR = min) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: CHHOTA wala, theek hai tab tak chhota karo.**
> Saancha (tera hi code):
> ```
> min len   sum += nums[j];
>           while (sum >= target) { size = min(size, j - i + 1);   sum -= nums[i];   i++; }
>           return size == INT_MAX ? 0 : size;
> ```



████████████████████████████████

### ▸ MIN SUBARRAY LEN (>=TARGET) (LC-209)
**SAWAAL**  `target=7, [2,3,1,2,4,3] -> 2` ([4,3]). Positive numbers, sum >= target wala sabse chhota subarray.

kyun: [4,3] = 7 >= 7, length 2; akela koi number 7 tak nahi pahunchta
- **aur e.g.** `target=4, [1,4,4] -> 1` · `target=11, [1,1,1,1,1,1,1,1] -> 0`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, target = 7:
>
> ```
> index:  0  1  2
> nums :  1  1  6
> ```
>
> **Sawaal:** sabse CHHOTA lagaataar subarray jiska jod target ya usse zyada ho. Jawab = uski lambai, koi na bane to 0. Saare number plus.
> Jawab 2 hona chahiye: `[1, 6]` (index 1-2), jod 7.
>
> **Chal, saath chalte hain.** Window dekhta ja aur uska jod.
>
> **index 0:** 1. Jod 1, 7 se kam.
>
> **index 1:** 1. Jod 2, kam.
>
> **index 2:** 6. Jod 8, window `[1, 1, 6]` theek, lambai 3. Left se 1 nikla: `[1, 6]`, jod 7, abhi bhi theek.
> Ek nikaal ke ruk jaata to jawab kya aata? Kab tak nikaaloge, aur lambai kab-kab likhoge?
>
> **Dekha?** Har index pe ek hi sawaal: window theek ho gayi, to aur chhoti ho sakti hai?
> Upar LAMBA wale sawaalon me lambai kahan likhi thi, yahan kahan likhoge?
> `[1, 1, 1]`, target = 11 pe koi window bani hi nahi: jo size bacha, wahi lauta doge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> seedha `return size` (koi window na bani to `INT_MAX`)
>
> Shrink me `sum -= nums[i]` bhool gaya: sum kabhi ghata nahi, loop kabhi ruka nahi. Mujhe bataane se mana kiya tha, dry run se khud pakda.
>
> </details>

<details><summary>LONGEST vs SHORTEST (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **LONGEST vs SHORTEST (yahi confusion ki JAD -- window BADA chahiye ya CHHOTA):**
>
> LONGEST  (jaise no-repeat): window BADA chahiye -> shrink SIRF jab INVALID ho (validity wapas laane ko) ->
> record BAAHAR (shrink ke BAAD, valid window ki length).
>
> SHORTEST (ye / min-window):  window CHHOTA chahiye -> VALID hote hi record + shrink (chhota karte jao jab tak valid) ->
> record ANDAR (shrink loop ke andar, har step).   <- YE wahi.

</details>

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


<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: FIXED SIZE K  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Max Sum of K -> Max Points from Cards -> Contains Duplicate II.**
> (while ki jagah IF)
> Saancha (tera hi code):
> ```
> max sum k     sum += nums[j];
>               if (j - i + 1 >= k) { maxSum = max(maxSum, sum); sum -= nums[i]; i++; }
>
> cards         return Total - minSumK(nums, nums.size() - k);        <- upar wala, max ki jagah min
>
> contains II   if (st.count(nums[j]) > 0) return true;
>               if (j - i + 1 > k) { st.erase(nums[i]); i++; }   st.insert(nums[j]);
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".



████████████████████████████████

### ▸ MAX SUM OF K (FIXED)
**SAWAAL**  `[2,1,5,1,3,2], k=3 -> 9`. Har size-k window ka sum, sabse bada.

kyun: window sums 8, 7, 9, 6 -> max 9 (5+1+3)
- **aur e.g.** `[1,9,-1,-2,7,3,-1,2], k=4 -> 13` · `[5], k=1 -> 5`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, k = 2:
>
> ```
> index:  0   1   2
> nums : -1  -2  -3
> ```
>
> **Sawaal:** har k lambe lagaataar subarray ka jod nikaal. Sabse bada jod chahiye.
> Jawab -3 hona chahiye: `[-1, -2]` (index 0-1).
>
> **Chal, saath chalte hain.** Window dekhta ja aur uska jod.
>
> **index 0:** -1. Jod -1. Window abhi 1 ki, k = 2 poori nahi.
>
> **index 1:** -2. Jod -3. Window `[-1, -2]` poori, pehla jod -3.
>
> **index 2:** -3 juda, window 3 ki ho jaati, to left se -1 nikla. Window `[-2, -3]`, jod -5.
> Sabse bada -3. Tu sabse bade ko kis number se shuru karta? 0 se shuru kiya to aakhir me kya bacha?
>
> **Dekha?** Size fix hai: har index pe ek juda, ek nikla. Upar ki tarah baar-baar nikaalna padta hai, ya ek kaafi?
> Window poori kab maanoge, aur jod kab likhoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `maxSum = 0` (sab negative pe 0 aata)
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

<details><summary>SAAR (dry run ke baad khol)</summary>

```
Q: sirf DONO ENDS (front/back) se TOTAL k cards lo -> unka sum MAXIMIZE.
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX SUM OF K ka bhai.
- Max sum of k me lagaatar k ka sabse bada jod tha. Yahan liye hue card lagaatar hain? jo nahi liye, wo kaise pade hain?
- copy pe [5,1,1,5], k = 2 chala: kinaron se 2 lene ke saare tarike likh, har tarike me bache card kahan aur kitne?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye card line me bana (har number = card ke point), k = 2:
>
> ```
> index:  0  1  2  3
> card :  5  1  1  2
> ```
>
> **Sawaal:** har baar sirf KINARE se ek card utha sakte: ya shuru se, ya aakhri se. Kul k card uthane hain (dono kinare milake k, har kinare se k nahi). Uthaye card ka jod sabse bada chahiye.
> Jawab 7 hona chahiye: shuru se 5, aakhri se 2.
>
> **Chal, saath chalte hain.** Har tarika likh: kaun se card liye, aur kaun se BACHE.
>
> **tarika 1:** shuru se 2: `[5, 1]` liye, jod 6. Bache `[1, 2]` (index 2-3).
>
> **tarika 2:** shuru 1 + aakhri 1: `5` aur `2` liye, jod 7. Bache `[1, 1]` (index 1-2).
>
> **tarika 3:** aakhri se 2: `[1, 2]` liye, jod 3. Bache `[5, 1]` (index 0-1).
> Teeno me bache card dekh: kahan baithe, kitne, lagaataar hain? Saare card ka jod 9 hai: liye + bache = 9. Liye sabse bada chahiye, to bache ka jod kaisa chahiye?
>
> **Dekha?** Liye card lagaataar nahi baithe, un pe seedha window nahi chalti. Bache card jis shakal me baithe hain, us pe upar ki kaunsi window chalti?
> Usme sabse bada dhoondhoge ya sabse chhota? Aur saare card le liye (k = poori lambai) to window kitni bachi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> sirf peeche se k card (aage + peeche mila ke) · har kinare se k, window `L - 2k` (kul k hi) · liye hue card pe seedha SW (wo lagaatar nahi)
>
> </details>

<details><summary>RECOGNITION + DRY RUN (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **★ RECOGNITION (jab question AISE sound kare):** "dono end se k cards lo, sum MAX" -> ye SIGNAL hai.
>
> k UTHANE ki tension MAT lo -> ULTA jo BACHTA hai (beech ka L-k) usko MIN kar do -> answer apne-aap.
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
> (a) window size = L-k  (b) MAX ki jagah MIN dhoondho  (c) answer = Total - min.

</details>

<details><summary>FAMILY note (dry run ke baad khol)</summary>

**FAMILY:** fixed-size SW + COMPLEMENT trick ("kya NAHI liya" gino). trap = k cards TOTAL (dono end milake), na har end se k.

</details>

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
> **Arpan bhai, copy nikaal.** Ye array bana, k = 2:
>
> ```
> index:  0  1  2
> nums :  1  2  1
> ```
>
> **Sawaal:** do BARABAR number dhoondh (do alag index pe) jinke index ka farak k ya usse kam ho. Mile to true, warna false.
> Jawab true hona chahiye: index 0 aur 2 pe 1, farak 2.
>
> **Chal, saath chalte hain.** Har index pe dekh: ye number pichhle k number me dikha?
>
> **index 0:** 1. Peeche kuch nahi.
>
> **index 1:** 2. Peeche sirf 1, 2 nahi dikha.
>
> **index 2:** 1. Peeche 2 tak: index 0 aur 1. Index 0 pe 1 mila, true.
> Index 0 pe tu 1 ko PEHLE rakh deta, phir dekhta "1 pehle dikha?", to kya milta? Kab dekhoge, kab rakhoge?
>
> **Dekha?** Har index pe ek hi sawaal: ye number pichhle k me dikha? Aisa kaunsa DS jo turant bataye "pehle dikha ya nahi"?
> `[1, 2, 3, 1]`, k = 2 pe index 3 tak index 0 wala 1 bahar hona chahiye: kab nikaaloge, window kitni lambi hone pe?
> Aur `[4, 4]`, k = 0: farak 0 matlab same index, do alag index ki jodi ban sakti?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: FIXED SIZE K  ────────────</b></p>

<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): KITNE (ginti, length nahi) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: KITNE (ginti, length nahi).**
> Saancha (tera hi code):
> ```
> product   if (k == 0) return 0;   prod *= nums[j];
>           while (prod >= k && i <= j) { prod /= nums[i];   i++; }
>           count += j - i + 1;                           (j pe khatam hone wale saare)
> ```



████████████████████████████████

### ▸ SUBARRAY PRODUCT < K (LC-713)
**SAWAAL**  `[10,5,2,6], k=100 -> 8`. Positive numbers, kitne subarray jinka guna k se kam.

kyun: 4 akele + [10,5]=50, [5,2]=10, [2,6]=12, [5,2,6]=60 = 8; [10,5,2]=100 kam nahi
- **aur e.g.** `[1,2,3], k=0 -> 0` · `[1,1,1], k=2 -> 6`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, k = 100:
>
> ```
> index:   0  1  2
> nums :  10  5  2
> ```
>
> **Sawaal:** kitne lagaataar subarray hain jinka GUNA k se KAM ho (barabar nahi chalega). Saare number plus. Jawab = ginti.
> Jawab 5 hona chahiye: `[10]`, `[5]`, `[2]`, `[10, 5]`, `[5, 2]`.
>
> **Chal, saath chalte hain.** Window dekhta ja, uska guna, aur har index pe yahan KHATAM hone wale theek subarray.
>
> **index 0:** 10. Guna 10 < 100. Yahan khatam: `[10]`.
>
> **index 1:** 5. Guna 50. Yahan khatam: `[5]`, `[10, 5]`.
>
> **index 2:** 2. Guna 100, kharab. Left se 10 nikla: guna 10, window `[5, 2]`.
> Yahan khatam hone wale theek subarray likh: `[2]`, `[5, 2]` ... kitne? Window ki lambai se kya rishta? Har index ka jodta ja: 5 aaya?
>
> **Dekha?** Har index pe ek hi sawaal: window theek hone ke baad, yahan khatam hone wale theek kitne. Guna kis number se shuru kiya?
> `[1]`, k = 1: 1 nikla, guna phir 1, abhi bhi kharab. Ab nikaalne ko kuch bacha? Rukne ke liye aur kya dekhna?
> `[1, 2, 3]`, k = 0: koi guna 0 se kam ho sakta?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> shrink ki shart sirf `prod >= k` (`i <= j` bina) · `k = 0` ka check nahi
>
> "Isme while hai, par ye to fixed lagta, if kyun nahi?" Window ka size fixed nahi: prod >= k hai tab tak chhota karte jao = while.
>
> </details>

<details><summary>GINTI KYUN (j-i+1) (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **GINTI KYUN (j-i+1):**  window [i..j] valid hai, to j pe KHATAM hone wale ye sab bhi valid:
> [j], [j-1..j], ... [i..j]  =  j-i+1 subarray  (ye ginti bahut count-Q me lagti)

</details>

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

---


<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: ZAROORAT WALA MAP  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Min Window Substring -> Substrings With All Three.**
> (t ke saare char chahiye: aaya to --, gaya to ++)
> Saancha (tera hi code):
> ```
> min window    if (mp[s[j]] > 0) count--;   mp[s[j]]--;
>               while (count == 0) { len record; mp[s[i]]++; if (mp[s[i]] > 0) count++; i++; }
> all three     ans += i;   return minWindow(s, "abc");
>               <- upar wala min window, record ki jagah ginti
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".



████████████████████████████████

### ▸ MIN WINDOW SUBSTRING (LC-76, Hard)
**SAWAAL**  `s="ADOBECODEBANC", t="ABC" -> "BANC"`. s ki sabse chhoti window jisme t ke saare akshar utni hi baar hon jitni baar t me hain (count ke saath; t="AA" ho to do A chahiye). Na mile to "".

kyun: "ADOBEC" (6) bhi A,B,C rakhta, par "BANC" (4) sabse chhota
- **aur e.g.** `s="a", t="a" -> "a"` · `s="a", t="aa" -> ""`

<details><summary>FAMILY note (dry run ke baad khol)</summary>

**FAMILY** need-map + COUNT (t ke SAARE char chahiye -- --/++ MIRROR):
LC-76 + LC-1358 ka EXPAND+SHRINK bilkul SAME. FARAK = answer KAHAN (LC-76 loop-ANDAR · LC-1358 loop-BAAD).

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye string likh, t = `"AB"`:
>
> ```
> index:  0  1  2  3
> s    :  B  D  A  B
> ```
>
> **Sawaal:** s ka sabse CHHOTA lagaataar substring jisme t ke saare akshar hon, utni hi baar jitni t me (t = "AA" ho to do A chahiye). Na mile to "".
> Jawab `"AB"` hona chahiye (index 2-3).
>
> **Chal, saath chalte hain.** Dekhta ja: t ke kaun se akshar abhi bhi chahiye, aur kitne.
>
> **index 0:** B. B chahiye tha, mil gaya. Ab sirf A chahiye.
>
> **index 1:** D. t me D hai hi nahi.
>
> **index 2:** A. A bhi mil gaya, ab kuch nahi chahiye. Window `"BDA"` theek, lambai 3. Chhota karke dekh: left se B nikla, B phir chahiye. Window `"DA"`.
>
> **index 3:** B. Mil gaya, window `"DAB"` theek, lambai 3. Left se D nikla: `"AB"`, abhi bhi theek, lambai 2. Left se A nikla: A phir chahiye.
> D nikla tab "chahiye" wali ginti badhi? D kabhi chahiye tha? Index 1 pe D aaya tab uski zaroorat me kuch likha tha, ya chhod diya? Dono tarah chala: nikalte waqt D "chahiye" ban jaata hai?
>
> **Dekha?** Har index pe ek hi sawaal: abhi bhi kuch chahiye? Window theek hote hi kab tak chhota karna, aur lambai kab likhni?
> Aisa kaunsa DS jo t ke har akshar ki baaki zaroorat rakhe? Jo akshar t me hai hi nahi, uski entry ka kya karoge?
> s = `"a"`, t = `"aa"`: koi window bani hi nahi, tab kya lautaoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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
> **Arpan bhai, copy nikaal.** Ye string likh:
>
> ```
> index:  0  1  2  3  4
> s    :  a  a  a  c  b
> ```
>
> **Sawaal:** kitne lagaataar substring hain jinme a, b, c teeno kam se kam ek-ek baar hon. Jawab = ginti.
> Jawab 3 hona chahiye: `"aaacb"` (0-4), `"aacb"` (1-4), `"acb"` (2-4).
>
> **Chal, saath chalte hain.** Dekhta ja: a, b, c me se abhi kya chahiye.
>
> **index 0, 1, 2:** a, a, a. b aur c abhi bhi chahiye.
>
> **index 3:** c. Ab sirf b chahiye.
>
> **index 4:** b. Teeno mil gaye, window `"aaacb"`. Chhota kar: a nikla, `"aacb"` theek. a nikla, `"acb"` theek. a nikla, `"cb"`, a gaya, kharab. Left ab index 3 pe ruka.
> Index 4 pe khatam hone wale substring: shuru 0, 1, 2, 3, 4 se. Kin me teeno hain? Left jahan ruka, us index se kya rishta?
>
> **Dekha?** Upar MIN WINDOW wali hi machine, t = "abc". Bas yahan lambai nahi, ginti chahiye.
> Kharab hone tak chhota kiya, to theek wale shuru kahan the? PRODUCT < K me `j - i + 1` joda tha, yahan bhi wahi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `ans += j - i + 1` (product < k wala)
>
> `ans += i` while ke ANDAR likhna chaha. Sahi: while ke BAAD. Shrink poora hone ke baad hi start 0..i-1 sab theek hote hain (`"ababcc"` pe chala ke dekh).
>
> </details>

<details><summary>WHY ans += i (dry run ke baad khol)</summary>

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

</details>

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

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: ANAGRAM  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Find All Anagrams -> Permutation in String.**
> (fixed size = p ki length)
> Saancha (tera hi code):
> ```
> anagrams      mp2[s[j] - 'a'] += 1;
>               if (j - i + 1 == p.size()) { if (mp1 == mp2) ans.push_back(i); mp2[s[i] - 'a']--; i++; }
> permutation   if (mp1 == mp2) return true;   <- upar wala, push ki jagah return true
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".



████████████████████████████████

### ▸ FIND ALL ANAGRAMS (LC-438)
**SAWAAL**  `s="cbaebabacd", p="abc" -> [0,6]`. s me p ke saare anagram ki start index.

kyun: s[0..2]="cba" aur s[6..8]="bac" dono "abc" ke anagram
- **aur e.g.** `s="abab", p="ab" -> [0,1,2]`

<details><summary>SAAR (dry run ke baad khol)</summary>

```
LC-76 se farak: wahan EK map me t ki ginti, aana-jaana pe usi map ko ghatao-badhao; yahan DO map.
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke MIN WINDOW ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye string likh, p = `"ab"`:
>
> ```
> index:  0  1  2  3
> s    :  c  b  a  b
> ```
>
> **Sawaal:** ANAGRAM = wahi akshar, utni hi baar, kram kuch bhi (`"ba"` = `"ab"` ka anagram). s me jahan-jahan p ka anagram lagaataar baitha ho, uska SHURU index lautao.
> Jawab `[1, 2]` hona chahiye: `"ba"` (index 1-2) aur `"ab"` (index 2-3).
>
> **Chal, saath chalte hain.** Window ki lambai fix = p ki lambai (2). p ki ginti: a 1, b 1. Window ki ginti saath likhta ja.
>
> **index 0:** c. Window `"c"`, abhi 2 ki nahi.
>
> **index 1:** b. Window `"cb"`: c 1, b 1. p ki ginti se nahi mili. Left se c nikla, c ki ginti 0.
>
> **index 2:** a. Window `"ba"`: c 0, b 1, a 1.
> p ki ginti {a: 1, b: 1} se barabar hai? "c: 0" wali entry ka kya?
>
> **index 3:** khud chala, index 2 juda?
>
> **Dekha?** Har index pe ek hi sawaal: window ki ginti p ki ginti se mili?
> Har window ka substring bana ke check karta, to s 1 lakh aur p 50 hazaar lamba ho to kitna kaam? Do aise DS jinko seedha `==` se mila sako, aur 0 wali entry ka kya karoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> har window ka `substr` bana ke `isAnagram` (TLE) · ginti 0 pe `mp2.erase` nahi (`mp1 == mp2` kabhi nahi)
>
> Pehla version: `if (j - i + 1 == p.size() && isAnagram(s.substr(i, j - i + 1), p))`, har window pe naya substr + poora check. Phir map me +1 / -1 wala bana.
>
> </details>

<details><summary>FIXED window: WHILE nahi, ek IF kaafi (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **★ FIXED window = WHILE nahi, ek IF kaafi:** window poori (p.size()) hote hi usi if me i++, neeche j++ ->
> window hamesha p.size() ki rehti, isse badi kabhi nahi. isliye map banaya: dono barabar size, seedha mp1 == mp2.

</details>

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
> **Arpan bhai, copy nikaal.** Ye do string likh, s1 = `"ab"`:
>
> ```
> index:  0  1  2
> s2   :  x  b  a
> ```
>
> **Sawaal:** s2 me kahin s1 ka koi anagram (wahi akshar, utni hi baar, kram kuch bhi) LAGAATAAR baitha hai? Haan to true, warna false.
> Jawab true hona chahiye: `"ba"` (s2 ke index 1-2).
>
> **Chal, saath chalte hain.** Window ki lambai fix (kitni?), aur window ki ginti saath likhta ja.
>
> **index 0:** x. Window `"x"`.
>
> **index 1:** b. Window `"xb"`, s1 ki ginti {a: 1, b: 1} se nahi mili. Left se x nikla.
>
> **index 2:** a. Window `"ba"`, mil gayi!
> Ab aage chalna zaroori hai? Kya lautaoge? Upar FIND ALL ANAGRAMS me mila to kya kiya tha?
>
> **Dekha?** Upar wali hi window: har index pe ek hi sawaal, window ki ginti s1 ki ginti se mili?
> Window kis string pe chalayi, s1 pe ya s2 pe? s1 pe chalata to kya dhoondh raha hota, aur dhoondhna kahan hai?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> window s1 pe chalayi (dhoondhna s2 me hai)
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

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: ANAGRAM  ────────────</b></p>

<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): WINDOW KA MAX (deque) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: deque, do alag hatana.**
> Saancha (tera hi code):
> ```
> 1 bahar   if (!dq.empty() && dq.front() == i - k) dq.pop_front();
> 2 bekaar  while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
> 3 record  dq.push_back(i);   if (i >= k - 1) ans.push_back(nums[dq.front()]);
> ```



████████████████████████████████

### ▸ SLIDING WINDOW MAXIMUM (LC-239)
**SAWAAL**  `[1,3,-1,-3,5,3,6,7], k=3 -> [3,3,5,5,6,7]`. Har k size ki window ka sabse bada number lautao.
- **aur e.g.** `[1], k=1 -> [1]` · `[9,11], k=2 -> [11]` · `[4,-2], k=2 -> [4]`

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
> **Arpan bhai, copy nikaal.** Ye array bana, k = 3:
>
> ```
> index:  0  1  2  3
> nums :  3  1  2  0
> ```
>
> **Sawaal:** k lambi window shuru se aakhri tak ek-ek khisak. Har window ka sabse BADA number lautao.
> Jawab `[3, 2]` hona chahiye: `[3, 1, 2]` (index 0-2) ka 3, `[1, 2, 0]` (index 1-3) ka 2.
>
> **Chal, saath chalte hain.** Ek line rakh jisme sirf wo number hon jo aage chal ke max ban sakte; front pe sabse bada.
>
> **index 0:** 3. Line: 3.
>
> **index 1:** 1. 3 se chhota, par 3 window se jaane ke baad max ban sakta. Line: 3, 1.
>
> **index 2:** 2. 1 se bada: ab 1 kabhi max nahi banega, kyunki 2 uske baad tak window me rahega. 1 line se gaya. Line: 3, 2. Pehli window `[3, 1, 2]` poori: max 3.
>
> **index 3:** 0. Window `[1, 2, 0]`. Line ke front pe 3 khada hai.
> Wo 3 window me hai? Kaise pata chalega ki front wala window se bahar chala gaya? `[3, 3, 1, 0]` pe line me sirf number rakhe to front wala 3 kaunsa, bahar wala ya andar wala?
>
> **Dekha?** Har index pe ek hi sawaal: kaun bekaar hua (peeche se), kaun window se bahar (front se), aur window poori hui to front.
> Aisa kaunsa DS jo dono taraf se nikaal sake? Usme number rakhoge ya kuch aur?
> Pehli poori window kis index pe bani, k se kya rishta? Aur index 3 pe pehle ans likh diya, phir bahar wala nikaala, to kya gaya?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> record pehle, ya kram ulta (1 -> 2 -> 3) · deque me value (index chahiye) · har `i` pe record (`i >= k - 1` bina)
>
> </details>

<details><summary>CORE (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **CORE :** nums[i] aaya -> usse CHHOTE back-wale BEKAAR (jab tak nums[i] zinda, wo max ban hi nahi sakte) -> pop_back.

</details>

<details><summary>FAMILY note (dry run ke baad khol)</summary>

**FAMILY:** MIN chahiye -> pop_back condition ULTA (nums[back] >= nums[i]).

</details>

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


