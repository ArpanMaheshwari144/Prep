## PATTERN 4 — PREFIX SUM

> [!CAUTION]
> ## Arpan bhai, ye PREFIX SUM hai.
>
> **BROAD IDEA:** running sum pehle se rakho -> range/left-right sum O(1) (baar-baar loop nahi).
>
> **Aasaan shabdon me:** chalta jod pehle se rakh lo, phir kisi bhi tukde ka jod ek ghatao se: `sum[j] - sum[i - 1]`.
>
> **Yaad hai?** Aaj (14-Dec) Product Except Self ka redo: left wala guna aur right wala guna, wahi prefix ka hi roop hai.

**Is file ke upar:** KAB · milte-julte (map me pehle 0 = PREFIX + MAP parivaar ke box me)

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** range sum baar-baar · "kitne subarray ka sum = K" (negative bhi) · left sum = right sum

<br>

---

<br>

**★ MILTE-JULTE** (max sum vs count sum == K): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE C dekh.




<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: ASSIGN PEHLE, UPDATE BAAD  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Find Pivot Index (LC-724) -> Product of Array Except Self (LC-238).**
>
> Dhaancha (dono me same, tera hi code): i pe khade ho, KHUD ko chhod ke left wala aur right wala. PEHLE use karo, PHIR apna jodo.
> ```
> Find Pivot Index (LC-724)
>     int totalSum = 0;
>     int leftSum = 0;
>     for (int &it : nums)
>         totalSum += it;                            (pehle poore array ka jod)
>     for (int i = 0; i < nums.size(); i++) {
>         int rightSum = totalSum - leftSum - nums[i];
>         if (leftSum == rightSum)                   (PEHLE milao)
>             return i;
>         leftSum += nums[i];                        (PHIR apna jodo)
>     }
>     return -1;                                     (koi index nahi mila)
>
>
> Product of Array Except Self (LC-238)              <- upar wala, bas jod ki jagah GUNA, aur do patti
>     vector<int> left(n, 1);
>     vector<int> right(n, 1);
>     vector<int> ans(n, 1);
>
>     int prod = 1;                                  (index 0 ke left me koi nahi)
>     for (int i = 0; i < n; i++) {
>         left[i] = prod;                            (PEHLE rakho: i ke left ka guna)
>         prod *= nums[i];                           (PHIR apna guna)
>     }
>
>     prod = 1;                                      (wapas 1: aakhri index ke right me koi nahi)
>     for (int i = n - 1; i >= 0; i--) {             (yahi kaam, peeche se)
>         right[i] = prod;
>         prod *= nums[i];
>     }
>
>     for (int i = 0; i < n; i++)
>         ans[i] = left[i] * right[i];
>     return ans;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find Pivot Index, LC-724):** `leftSum += nums[i]` check se PEHLE likha tha.
>
> **Raasta:** nums = [2, 1, -1]   (sahi 0). Ungli i = 0 (2) pe.
>
> - Uske left me koi hai?
> - Check ke waqt galat wale me leftSum kitna tha?
> - Sahi wale me kitna?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Koi nahi.
> - Galat wale me 2, khud ko pehle hi jod liya. Jawab -1 aaya.
> - Sahi wale me 0. Isliye pehle milao, PHIR `leftSum += nums[i];`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find Pivot Index, LC-724):** `rightSum = totalSum - leftSum` likha tha (25-Apr).
>
> **Raasta:** nums = [1, 7, 3, 6, 5, 6]   (sahi 3). Ungli i = 3 (6) pe. totalSum = 28, leftSum = 11.
>
> - Haath se gin: right me kitna hai?
> - Galat wala `totalSum - leftSum` kitna aaya?
> - Kaun extra gina gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 5 + 6 = 11.
> - 28 - 11 = 17.
> - Khud 6 extra gina. Isliye `totalSum - leftSum - nums[i]` = 28 - 11 - 6 = 11.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Product Except Self, LC-238) JAAL 1: order ulta.**
>
> **Raasta:** nums = [1, 2, 3, 4]   (sahi left = [1, 1, 2, 6])
>
> ```
> pehle prod *= nums[i], phir left[i] = prod:
> i = 0   prod = 1 * 1 = 1     left[0] = 1
> i = 1   prod = 1 * 2 = 2     left[1] = 2      (sahi 1)
> i = 2   prod = 2 * 3 = 6     left[2] = 6      (sahi 2)
> i = 3   prod = 6 * 4 = 24    left[3] = 24     (sahi 6)
> ```
>
> Yaad aaya? `left[i] = prod` aur `prod *= nums[i]` ki jagah badal do to `left[i]` me kya ghus jaata?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Khud `nums[i]` ghus jaata.
> - `left[i]` me sirf left wale chahiye. Isliye pehle rakho, phir apna guna karo.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Product Except Self, LC-238) JAAL 2: left pass khatam, seedha right pass.**
>
> **Raasta:** wahi nums = [1, 2, 3, 4]   (sahi ans = [24, 12, 8, 6])
>
> ```
> left pass ke baad     prod = 24
> i = 3   right[3] = 24       (sahi 1)       prod = 24 * 4  = 96
> i = 2   right[2] = 96       (sahi 4)       prod = 96 * 3  = 288
> i = 1   right[1] = 288      (sahi 12)      prod = 288 * 2 = 576
> i = 0   right[0] = 576      (sahi 24)
> ans = [576, 288, 192, 144]      (sahi [24, 12, 8, 6])
> ```
>
> - Index 3 ke right me koi hai?
> - To right[3] me 24 kahan se aa gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Koi nahi. right[3] = 1 hona chahiye.
> - 24 left pass ka bacha hua `prod` hai. Isliye right pass se pehle `prod = 1;`
>
> </details>

### ▸ FIND PIVOT INDEX (LC-724)

**SAWAAL**

Ek array diya hai.
Wo pehla index lautao jahan uske left ke sabhi numbers ka jod, right ke sabhi numbers ke jod ke barabar ho.
Us index ka apna number kisi bhi taraf nahi gina jaata.
Aisa index na mile to -1.

**Example 1**
```
Input:  nums = [1,7,3,6,5,6]
Output: 3
Kyun:   index :  0  1  2  3  4  5
        nums  :  1  7  3  6  5  6
        index 3 (6): left 1+7+3 = 11, right 5+6 = 11. Barabar, aur isse pehle koi index barabar nahi.
```

**Example 2**
```
Input:  nums = [1,2,3]
Output: -1
Kyun:   index 0: left 0, right 5.  index 1: left 1, right 3.  index 2: left 3, right 0.
        kahin barabar nahi, isliye -1.
```

**Example 3**
```
Input:  nums = [2,1,-1]
Output: 0
Kyun:   index 0 (2): left me kuch nahi = 0, right 1 + (-1) = 0. Barabar, isliye 0.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> nums :  1   7   3   6   5   6
> ```
>
> **▸ AANKH SE DEKH** (wo pehla index jiske left ka jod = right ka jod, khud kisi taraf nahi)
>
> ```
> index 3 (6):  left 1 + 7 + 3 = 11,  right 5 + 6 = 11   -> jawab 3
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> pehle poora jod:  1 + 7 + 3 + 6 + 5 + 6 = 28
> i = 0   aaya 1   left 0   right 27   barabar ? nahi
> i = 1   aaya 7   left 1   right 20   barabar ? nahi
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Right ko har index pe gin-gin ke nikaala? Poora jod 28, left, aur khud: inse right kaise banega?
> 2. i = 1 pe left 1 hai, 8 nahi: 7 left me kab judega, check se pehle ya baad?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **left chalta jod, 0 se shuru:** index 0 ke left me koi nahi.
> - **right = total - left - khud:** right ka alag loop nahi.
> - **`leftSum += nums[i]` check ke BAAD:** khud kisi taraf nahi gina jaata. Pehle jodta to `[2, 1, -1]` pe -1 aata (sahi 0).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `leftSum += nums[i]` check se pehle (khud left me gina)
>
> - 25-Apr: rightSum = total - leftSum likha, pivot khud bhi right me gin liya. [1,7,3,6,5,6] pe i = 3: aaya 28 - 11 = 17, sahi 28 - 11 - 6 = 11. right = total - left - nums[i].
>
> </details>

**CODE**
```cpp
int pivotIndex(vector<int> &nums) {         // index jahan left sum == right sum (khud kisi taraf nahi)
    int totalSum = 0;
    int leftSum = 0;
    for (int &it : nums)
        totalSum += it;                     // pehle poora total
    for (int i = 0; i < nums.size(); i++) {
        int rightSum = totalSum - leftSum - nums[i];   // ★ right = total - left - khud
        if (leftSum == rightSum)
            return i;                       // pehla aisa index
        leftSum += nums[i];                 // ★ leftSum BAAD me: check ke baad hi khud ko left me jodo
    }
    return -1;
}
```

**Milte-julte (mann ho to):** LC-1991 Find the Middle Index in Array



<br>

<p align="center">████████████████</p>

<br>

### ▸ PRODUCT OF ARRAY EXCEPT SELF (LC-238)

**SAWAAL**

Ek array diya hai.
Har index i ke liye ans[i] = baaki sabhi numbers ka guna (nums[i] ko chhod ke).
Division nahi lagana, O(n) me karna hai.

**Example 1**
```
Input:  nums = [1,2,3,4]
Output: [24,12,8,6]
Kyun:   ans[0] = 2 x 3 x 4 = 24      (1 ko chhod ke)
        ans[1] = left 1 x right 3x4 = 12
        ans[2] = 1 x 2 x 4 = 8,  ans[3] = 1 x 2 x 3 = 6
```

**Example 2**
```
Input:  nums = [-1,1,0,-3,3]
Output: [0,0,9,0,0]
Kyun:   index 2 pe 0 hai. Jo bhi index 0 ko saath gine, uska guna 0.
        sirf ans[2] me 0 chhoot-ta hai: -1 x 1 x -3 x 3 = 9.
```

**Example 3**
```
Input:  nums = [2,3]
Output: [3,2]
Kyun:   ans[0] = baaki sirf 3,  ans[1] = baaki sirf 2.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar PIVOT ka bhai.
- Pivot me left ka jod rakha aur khud ko check ke baad joda. Yahan left aur right ka guna chahiye: khud ko kab milaoge?
- copy pe [2,3] chala: har index pe left ka guna aur right ka guna alag-alag likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (division `/` mana)
>
> ```
> nums :  1   2   3   4
> ```
>
> **▸ AANKH SE DEKH** (har index pe baaki sabka guna)
>
> ```
> 1 -> 2 x 3 x 4 = 24    2 -> 1 x 3 x 4 = 12    3 -> 1 x 2 x 4 = 8    4 -> 1 x 2 x 3 = 6
> ```
>
> **▸ CODE KI TARAH CHAL** (left se, prod = 1)
>
> ```
> i = 0   aaya 1   left[0] = 1 likho      -> prod = 1 x 1 = 1
> i = 1   aaya 2   left[1] = 1 likho      -> prod = 1 x 2 = 2
> i = 2   aaya 3   left[2] = 2 likho      -> prod = 2 x 3 = 6
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. i = 1 pe pehle prod *= 2 karta, phir likhta, to left[1] kitna aata? Sahi hai?
> 2. Right walon ka guna kis disha se chaloge, aur prod kis number se shuru hoga?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **do pass:** left -> right me left guna, right -> left me right guna, `ans = left x right`.
> - **ASSIGN PEHLE, UPDATE BAAD:** warna khud bhi guna me aa jaata.
> - **right pass se pehle `prod = 1`:** left pass ka bacha 24 saath mat le jao.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> pehle `prod *= nums[i]`, phir `left[i] = prod` · right pass se pehle `prod = 1` nahi (left ka bacha saath)
>
> </details>

<br>

> [!IMPORTANT]
> **O(1) extra (follow-up):** left ko seedha ans me likho, right-pass me ans[i] *= prod (alag right[] nahi)

**CODE**
```cpp
vector<int> productExceptSelf(vector<int> &nums) {
    int n = nums.size();
    vector<int> left(n, 1);
    vector<int> right(n, 1);
    vector<int> ans(n, 1);
    int prod = 1;                           // prod=1 se: index 0 ke left me koi nahi
    for (int i = 0; i < n; i++) {
        left[i] = prod;                     // ★ ASSIGN PEHLE
        prod *= nums[i];                    // ★ UPDATE BAAD: warna khud ka element bhi product me
    }
    prod = 1;                               // reset: left-pass ka bacha product saath mat lao
    for (int i = n - 1; i >= 0; i--) {      // peeche se: n-1 se 0 tak
        right[i] = prod;                    // yahan bhi assign PEHLE
        prod *= nums[i];
    }
    for (int i = 0; i < n; i++)
        ans[i] = left[i] * right[i];        // combine
    return ans;
}
```

**Milte-julte (mann ho to):** LC-2574 Left and Right Sum Differences

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: ASSIGN PEHLE, UPDATE BAAD  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi, har ek ki apni alag trick) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: seedha running sum.**
> Khaas lines:
> ```
> Find the Highest Altitude (LC-1732)
> int sum = 0;
> int maxi = 0;                                      (shuru ki 0 height bhi gino)
> for (int i = 0; i < gain.size(); i++) {
>     sum += gain[i];
>     maxi = max(maxi, sum);
> }
> return maxi;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find the Highest Altitude, LC-1732):** `maxi = INT_MIN` rakha tha.
>
> **Raasta:** gain = [-4, -3, -2, -1, 4, 3, 2]   (sahi 0). Copy pe altitude ki line likh, shuru ka point bhi.
>
> - Sabse unchi kaunsi?
> - Wo loop ke `sum` me kabhi aati hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> shuru                0        <- loop se pehle, sum me kabhi nahi aata
> gain -4   sum =     -4
> gain -3   sum =     -7
> gain -2   sum =     -9
> gain -1   sum =    -10
> gain  4   sum =     -6
> gain  3   sum =     -3
> gain  2   sum =     -1        <- loop me sabse unchi yahi
> ```
>
> - Shuru wali 0 sabse unchi.
> - Kabhi nahi aati. Isliye INT_MIN se jawab -1 aaya. `maxi = 0` se 0 bhi gina jaata.
>
> </details>

### ▸ FIND THE HIGHEST ALTITUDE (LC-1732)

**SAWAAL**

Ek cyclist 0 altitude se shuru karta hai.
gain[i] batata hai ki agle point tak altitude kitni badhi ya ghati.
Raste me sabse unchi altitude kitni thi, wo lautao.

**Example 1**
```
Input:  gain = [-5,1,5,0,-7]
Output: 1
Kyun:   altitude :  0  -5  -4   1   1  -6
        sabse unchi 1.
```

**Example 2**
```
Input:  gain = [-4,-3,-2,-1,4,3,2]
Output: 0
Kyun:   altitude :  0  -4  -7  -9  -10  -6  -3  -1
        aage sab neeche hi rahi, sabse unchi shuru wali 0.
```

**Example 3**
```
Input:  gain = [1,2]
Output: 3
Kyun:   altitude :  0  1  3. Sabse unchi 3.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (cyclist altitude 0 se shuru)
>
> ```
> gain :  -5   1   5   0   -7
> ```
>
> **▸ AANKH SE DEKH** (raste me sabse unchi altitude)
>
> ```
> 0 -> -5 -> -4 -> 1 -> 1 -> -6      sabse unchi 1
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> shuru           altitude 0
> i = 0   gain -5   altitude 0 + (-5) = -5
> i = 1   gain 1    altitude -5 + 1 = -4
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Sabse unchi ko kis number se shuru karoge? Shuru ki altitude 0 bhi ek point hai ya nahi?
> 2. Altitude yaad rakhne ko array chahiye, ya kuch aur?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ek chalta jod:** `sum += gain[i]`, array nahi.
> - **`maxi = 0`:** shuru ki altitude 0 bhi ek point hai; sab minus ho to jawab 0.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `maxi = INT_MIN` (shuru ki altitude 0 chhooti)
>
> </details>

**CODE**
```cpp
int largestAltitude(vector<int> &gain) {    // running sum chalao, max track (simple prefix)
    int sum = 0;
    int maxi = 0;                           // ★ sum=0, maxi=0: shuru ki altitude 0 bhi gino (sab -ve -> 0)
    for (int i = 0; i < gain.size(); i++) {
        sum += gain[i];
        maxi = max(maxi, sum);
    }
    return maxi;
}
```

**Milte-julte (mann ho to):** LC-1480 Running Sum of 1d Array



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: PREFIX + MAP (ginti)  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 4 sawaal EK HI PARIVAAR ke: Subarray Sum Equals K (LC-560) -> Subarray Sums Divisible by K (LC-974) -> Count Subarrays with XOR K -> Longest Subarray with Sum K.**
>
> Chaaron me wahi khel: chalta jod, aur map me peeche ka jod. PEHLE dhoondho, PHIR apna daalo.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ SUBARRAY SUM EQUALS K (LC-560)

**SAWAAL**

Ek array aur ek number k diya hai.
Kitne lagaatar subarray hain jinka jod theek k ke barabar ho, wo ginti lautao.
Array me minus number bhi ho sakte hain.

**Example 1**
```
Input:  nums = [1,2,3], k = 3
Output: 2
Kyun:   [1,2] = 3 aur [3] = 3.
        baaki [1]=1, [2]=2, [2,3]=5, [1,2,3]=6, koi 3 nahi.
```

**Example 2**
```
Input:  nums = [1,1,1], k = 2
Output: 2
Kyun:   [1,1] (index 0-1) aur [1,1] (index 1-2). alag jagah = alag gine. = 2.
```

**Example 3**
```
Input:  nums = [1,-1,0], k = 0
Output: 3
Kyun:   [1,-1] = 0,  [0] = 0,  [1,-1,0] = 0.  = 3.
        (minus number ki wajah se lamba subarray bhi 0 pe wapas aa jaata hai.)
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `mp[0] = 1` nahi daala tha. `[1, 1, 1]`, k = 2: index 1 pe sum 2, sum - k = 0. Map me 0 na ho to shuru wala `[1, 1]` chhoot jaata, 1 aata (sahi 2).
>
> `mp[k - sum]` likha tha (Two Sum jaisa ulta). `[1, 2, 3]`, k = 3: index 2 pe sum 6. Kaatna 6 - 3 = 3 hai; `k - sum` = -3 kabhi bana hi nahi.

**SUM - K KYUN CHALTA HAI**

Hum dhadadhad aage chalte hain aur sum jodte jaate hain. sum = yahan tak ka poora jod. sum - k nikaalte hain: agar wo peeche kahin sum ban ke map me pada hai, to wahan ke BAAD se yahan tak ka jod theek k hai.

```
[1,2,3], k=3      shuru: mp = {0:1}
  i=0: sum = 1       1 - 3 = -2   map me nahi
  i=1: sum = 1+2 = 3 3 - 3 =  0   map me hai -> yahan tak ka sum 3 hai, aur sum me se 3 ghataya
                                    tabhi 0 aaya -> [1,2] ka jod 3              count = 1
  i=2: sum = 6       6 - 3 =  3   map me hai (i=1 pe sum 3 tha) -> uske baad se yahan tak = [3]
                                    ka jod 3                                     count = 2
```

Ye trick sirf un sawaalon me jahan "LAGAATAAR tukde ka jod = k" maanga ho. Tukda = abhi ka sum - peeche ka sum. To peeche ka sum = sum - k. Wahi map me dhoondte hain. Minus number aa sakte, isliye SW nahi.

**(Arpan, 9-Jun)** "3 - (3 - k) = k, bas yahi dhoondhna hai".

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> nums :  1  2  3,   k = 3            jawab 2         [1, 2]  aur  [3]
>
> mp = {shuru se yahan tak ka jod  ->  kitni baar aaya}
>
> mp[0] = 1;                          <- YAHAN FISLA THA (nahi daala: shuru wala [1, 2] chhoot jaata)
> int sum = 0,  count = 0;
>
> for (int i = 0; i < nums.size(); i++)
>     sum += nums[i];
>     count += mp[sum - k];           <- YAHAN FISLA THA (k - sum likha)
>                                        index 2 pe: sum 6, 6 - 3 = 3, wo index 1 pe bana tha  ->  [3] mila
>     mp[sum]++;                      PEHLE dhoondho, PHIR apna daalo
>
> return count;
> ```

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int subarraySum(vector<int> &nums, int k) { // prefix-sum + hashmap {prefixSum -> count}
    unordered_map<int, int> mp;
    int sum = 0, count = 0;
    mp[0] = 1;                              // ★ START zaroori: jab sum khud == k, tab prefix-0 chahiye
                                            //   e.g. [1,1,1], k=2: i=1 pe sum 2, sum-k = 0 -> mp[0] na ho to [1,1] (index 0-1) chhoot jaata, jawab 1 aata (sahi 2)
    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];                     // running sum
        count += mp[sum - k];               // ★ sum - k (k - sum NAHI): abhi 15 km - aakhri tukda 5 =
                                            //   10 pe tukda shuru -> "10 kitni baar dikha?" BADA pehle
                                            //   (two sum ka "target - x" ulta yahan mat lagao)
        mp[sum]++;                          // check ke BAAD daalo
                                            // ★ pehle daala to [1], k = 0 pe sum - k = 1 khud hi map me mil jaata = 1, sahi 0
    }
    return count;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal DIVISIBLE BY K (LC-974) me. Yahi code copy kar, bas sum ki jagah uska REM:
> ```
> int rem = (sum % k + k) % k;
> count += mp[rem];                   wahi rem pehle aaya = beech ka tukda k se poora kata
> mp[rem]++;
> ```

**Milte-julte (mann ho to):** LC-930 Binary Subarrays With Sum · LC-437 Path Sum III



<br>

<p align="center">████████████████</p>

<br>

### ▸ SUBARRAY SUMS DIVISIBLE BY K (LC-974)

**SAWAAL**

Ek array (plus aur minus dono) aur ek number k diya hai.
Kitne lagaatar subarray hain jinka jod k se poora kat jaaye (sum % k == 0), wo ginti lautao.

**Example 1**
```
Input:  nums = [1,2,3], k = 3
Output: 3
Kyun:   [3] = 3,  [1,2] = 3,  [1,2,3] = 6   -> teeno 3 se kat-te
        [1] = 1,  [2] = 2,    [2,3] = 5     -> nahi kat-te
```

**Example 2**
```
Input:  nums = [4,5,0,-2,-3,1], k = 5
Output: 7
Kyun:   [5], [5,0], [5,0,-2,-3], [0], [0,-2,-3], [-2,-3], [4,5,0,-2,-3,1]
        in saaton ka jod 5, 5, 0, 0, -5, -5, 5: sab 5 se kat-te.
```

**Example 3**
```
Input:  nums = [5], k = 9
Output: 0
Kyun:   ek hi subarray [5], jod 5, 9 se nahi kat-ta.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SUBARRAY SUM = K ka bhai.
- Wahan map me sum rakha aur sum - k dhoondha. Yahan "k se poora kate" chahiye: map me kya rakhoge, kya dhoondhoge?
- copy pe [4,5,0], k = 5 chala: har i pe sum aur uska 5 wala bacha likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SUBARRAY SUM K hi copy kar, bas map me jod nahi, uska rem
>
> ```
> nums :  1  2  3,   k = 3            jawab 3         [3]  [1, 2]  [1, 2, 3]
>
> mp[0] = 1;                          <- YAHAN FISLA THA (nahi daala)
>
> for (auto &it : nums)
>     sum += it;
>     int rem = (sum % k + k) % k;    <- YAHAN FISLA THA (+ k chhoda: minus sum pe minus rem, -1 % 3 = -1)
>                                     <- YAHAN FISLA THA (it % k liya, rem chalte SUM ka hota hai)
>     count += mp[rem];               <- YAHAN FISLA THA (sum - k dhoondha)
>                                        rem 1, 0, 0     mila 0, phir 1, phir 2  =  3
>     mp[rem]++;
>
> return count;
> ```
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (11-Aug)</summary>
>
> - `sum - k` map me dhoondha. `[4, 5, 0]`, k = 5: sum 4 ka rem 4, sum 9 ka bhi rem 4. Ghatane pe rem kat gaya: 9 - 4 = 5, beech ka tukda k se poora kata. Isliye WAHI rem dhoondho.
> - remainder A[i] % k (ek element ka) liya, running sum += A[i] chhoot gaya. Tukda = do jod ka farak, isliye rem jod ka.
> - `mp[0] = 1` nahi daala. `[3]`, k = 3: rem 0, map khaali, 0 aaya (sahi 1).
>
> </details>

**CODE**
```cpp
int subarraysDivByK(vector<int> &nums, int k) {   // count subarrays jinka sum % k == 0
    unordered_map<int, int> mp;
    int sum = 0, count = 0;
    mp[0] = 1;                              // ★ SEED (khaali prefix): shuru se hi divisible wala bhi gino
                                            //   e.g. [5], k=5: sum 5, remainder 0 -> mp[0] na ho to [5] gina hi nahi, jawab 0 aata (sahi 1)
    for (auto &it : nums) {
        sum += it;                          // pehle sum += , PHIR rem nikaalo
        int rem = ((sum) % k + k) % k;      // ★ +k phir %k: negative sum ka % negative aata
        count += mp[rem];                   // = subarray-sum-k, bas KEY = remainder (sum ki jagah)
        mp[rem]++;                          // ★ count ke BAAD: pehle ++ kiya to [5], k=5 pe khud ko bhi gin leta = 2, sahi 1
    }
    return count;
}
```

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal XOR K me. SUBARRAY SUM K hi copy kar, bas:
> ```
> sum += it      ki jagah  xorr ^= it
> mp[sum - k]    ki jagah  mp[xorr ^ k]
> ```

**Milte-julte (mann ho to):** LC-523 Continuous Subarray Sum



<br>

<p align="center">████████████████</p>

<br>

### ▸ COUNT SUBARRAYS WITH XOR K

**SAWAAL**

Ek array aur ek number k diya hai.
Kitne lagaatar subarray hain jinke saare numbers ka XOR theek k ke barabar ho, wo ginti lautao.

**Example 1**
```
Input:  nums = [4,2,2,6,4], k = 6
Output: 4
Kyun:   [4,2] = 6,  [2,2,6] = 6,  [6] = 6,  [4,2,2,6,4] = 6
        (poore me 4^4 aur 2^2 kat gaye, bacha 6). Kul 4.
```

**Example 2**
```
Input:  nums = [5,6,7,8,9], k = 5
Output: 2
Kyun:   [5] = 5, aur poora [5,6,7,8,9] = 5 (5^6=3, ^7=4, ^8=12, ^9=5).
        baaki kisi subarray ka XOR 5 nahi aata.
```

**Example 3**
```
Input:  nums = [1,1,1], k = 1
Output: 4
Kyun:   teen akele [1], aur [1,1,1] = 1.  [1,1] = 0, wo nahi gina.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SUBARRAY SUM = K aur DIVISIBLE BY K ka bhai.
- Subarray sum = k me beech ka jod = abhi ka sum - peeche ka sum. XOR me ye "ghatana" kaise hoga?
- copy pe [4,2,2], k = 2 chala: har i pe abhi tak ka XOR likh, phir dekh kaunse tukdon ka XOR 2 hai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SUBARRAY SUM K hi copy kar, bas jod ki jagah XOR
>
> ```
> nums :  4  2  2  6  4,   k = 6      jawab 4         [4, 2]  [2, 2, 6]  [6]  [4, 2, 2, 6, 4]
>
> mp[0] = 1;
>
> for (auto &it : nums)
>     xorr ^= it;
>     count += mp[xorr ^ k];          index 1 pe: 4 ^ 2 = 6,  6 ^ 6 = 0, mp me hai  ->  [4, 2] mila
>     mp[xorr]++;
>
> return count;
> ```

<br>

> [!IMPORTANT]
> **x ^ x = 0** (same number khud se XOR = gayab)
>
> (shuru se j tak XOR) ^ (shuru se i tak XOR) = beech ka XOR (common hissa kat gaya) -> idx 3 tak 4^2^2^6 = 2, idx 0 tak 4 -> 2 ^ 4 = 6 = [2,2,6]
>
> beech wala = k chahiye -> pichhla XOR = abhi ka XOR ^ k -> map me dekho kitni baar aaya -> idx 3 pe xorr = 2 -> 2 ^ 6 = 4 -> 4 pehle 2 baar (idx 0, idx 2) -> count += 2 ([2,2,6], [6])

**CODE**
```cpp
int subarrayXorK(vector<int> &nums, int k) {
    unordered_map<int, int> mp;
    mp[0] = 1;                              // shuru se hi XOR == k wala subarray bhi gino
                                            //   e.g. [4], k=4: xor 4, 4^k = 0 -> mp[0] na ho to [4] chhoot jaata, jawab 0 aata (sahi 1)
    int xorr = 0, count = 0;
    for (auto &it : nums) {
        xorr ^= it;                         // abhi tak ka XOR
        count += mp[xorr ^ k];              // ★ pichhla XOR jo chahiye, kitni baar dikha
        mp[xorr]++;                         // abhi wala map me, lookup ke BAAD
                                            // ★ pehle daalta to [5], k = 0 pe xorr ^ k = 5 khud hi mil jaata = 1 ginta, sahi 0
    }
    return count;
}
```

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal LONGEST SUBARRAY WITH SUM K me. SUBARRAY SUM K hi copy kar, bas ginti ki jagah LENGTH:
> ```
> mp me kitni baar nahi, PEHLA index
> mp[0] = 1      ki jagah  mp[0] = -1
> ```

**Milte-julte (mann ho to):** LC-1442 Count Triplets That Can Form Two Arrays of Equal XOR



<br>

<p align="center">████████████████</p>

<br>

### ▸ LONGEST SUBARRAY WITH SUM K

**SAWAAL**

Ek array aur ek number k diya hai (minus number bhi ho sakte hain).
Sabse lamba lagaatar subarray dhoondo jiska jod theek k ho, aur uski length lautao.
Koi na mile to 0.

**Example 1**
```
Input:  nums = [3,-1,4,-2,2,1], k = 4
Output: 5
Kyun:   [-1,4,-2,2,1] ka jod 4, length 5.
        [4] bhi 4 hai par length sirf 1. poora array 7 hai, 4 nahi.
```

**Example 2**
```
Input:  nums = [1,-1,5,-2,3], k = 3
Output: 4
Kyun:   [1,-1,5,-2] ka jod 3, length 4.
        [5,-2] bhi 3 par length 2. poora array 6 hai, 3 nahi.
```

**Example 3**
```
Input:  nums = [-2,-1,2,1], k = 1
Output: 2
Kyun:   [-1,2] ka jod 1, length 2. [1] bhi 1 par length 1.
        3 ya 4 lambi koi bhi window ka jod 1 nahi banta.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> har baar `mp[sum] = i` (baad wala index, tukda chhota) · length `i - mp[sum - k] + 1` (wo index tukde me nahi)

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SUBARRAY SUM = K ka bhai.
- Upar jod k wale tukde gine. Yahan sabse lamba chahiye: map me ginti ki jagah kya rakhna kaam aayega?
- copy pe [2,-2,3], k = 3 chala: har i pe sum, sum - k aur tukde ki length likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SUBARRAY SUM K hi copy kar, bas map me ginti nahi, INDEX (tera 13-Dec wala)
>
> ```
> index :  0   1   2   3   4
> nums  :  1  -1   5  -2   3          k = 3,  jawab 4  =  index 0 se 3 tak  [1, -1, 5, -2]
> sum   :  1   0   5   3   6
>
> mp = {sum  ->  wo sum PEHLI baar kis index pe bana}
>
> mp[0] = -1;                         sum 0 to shuru se pehle hi tha. Index 0 se ek pehle = -1
>
> for (int i = 0; i < nums.size(); i++)
>     sum += nums[i];
>
>     if (mp.count(sum - k))
>         ans = max(ans, i - mp[sum - k]);
>
>             index 3 pe khade ho:    sum = 3,   sum - k = 3 - 3 = 0
>             0 kahan bana tha?       mp[0] = -1, yaani shuru se pehle
>             length = i - mp[0]  =  index 3 - (-1)  =  4
>
>             <- YAHAN FISLA THA (+ 1 likha, 5 aa jaata)
>
>     if (!mp.count(sum))
>         mp[sum] = i;                <- YAHAN FISLA THA (har baar likha)
>             index 1 pe sum phir 0 bana. Likh dete to mp[0] = 1, length 3 - 1 = 2 reh jaati
>
> return ans;
> ```
>
> **-1 hi kyun, 0 kyun nahi:** ungli se gin, index 0, 1, 2, 3 = chaar number. `mp[0] = 0` rakhte to 3 - 0 = 3, ek number kam. -1 se 3 - (-1) = 4, sahi.

<details><summary>Dry run, [3,-1,4,-2,2,1], k = 4 (dry run ke baad khol)</summary>

```
Wahi trick: dhadadhad chalo, sum jodo, sum - k map me dhoondo. Mila to wahan ke baad se yahan tak jod = k.
Bas yahan map me PEHLA index rakha, to length = i - mp[sum - k].

[3,-1,4,-2,2,1], k=4      shuru: mp = {0:-1}

i  num  sum  sum-k  map me?          length        ans   map me daala
0   3    3    -1    nahi             -             0     3:0
1  -1    2    -2    nahi             -             0     2:1
2   4    6     2    haan, index 1    2-1 = 1       1     6:2
3  -2    4     0    haan, index -1   3-(-1) = 4    4     4:3
4   2    6     2    haan, index 1    4-1 = 3       4     (6 pehle se, skip)
5   1    7     3    haan, index 0    5-0 = 5       5     7:5

i=3: sum 4, 4 - 4 = 0 -> shuru se yahan tak jod 4 -> [3,-1,4,-2], length 4
i=5: sum 7, 7 - 4 = 3 -> 3 index 0 pe pada -> index 0 ke baad se yahan tak jod 4
     -> [-1,4,-2,2,1], length 5 - 0 = 5
```

</details>

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int longestSubarraySumK(vector<int> &nums, int k) { // prefix-sum + hashmap {prefixSum -> pehla index}
    unordered_map<int, int> mp;
    mp[0] = -1;                             // ★ index -1: shuru se hi jod k ho to length i - (-1) = i + 1
                                            //   e.g. [1,2,3], k=3: i=1 pe sum 3, sum-k = 0 -> mp[0] = -1 se length 1-(-1) = 2 ([1,2]); bina iske sirf [3] = 1
                                            //   e.g. (Arpan, 13-Dec redo) [1,-1,5,-2,3], k=3: i=3 pe sum 3, sum-k = 0. Tukda index 0 se 3 = [1,-1,5,-2], lambai 4.
                                            //        mp[0] = 0 rakha to 3 - 0 = 3 (galat). mp[0] = -1 to 3 - (-1) = 4 (sahi)
    int sum = 0;
    int ans = 0;
    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];                     // running sum
        if (mp.count(sum - k)) {            // sum - k pehle dikha? to wahan ke baad se i tak jod = k
            ans = max(ans, i - mp[sum - k]);// ★ length = i - us index (+1 nahi, wo index tukde me nahi)
        }
        if (!mp.count(sum))                 // ★ override se bachao: PEHLA index hi rakho,
            mp[sum] = i;                    //   baad wala likh diya to tukda chhota ho jaayega
                                            //   e.g. [0,0,0], k=0 (sahi 3): sum har baar 0. Guard NAHI to mp[0] = 0, phir 1, phir 2 likhta;
                                            //        i=2 pe length 2 - 1 = 1 (galat). Guard HAI to mp[0] = -1 hi rehta; i=2 pe 2 - (-1) = 3
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar SUBARRAY SUM K me. Iske neeche koi bhai nahi, parivaar yahin khatam.

**Milte-julte (mann ho to):** LC-525 Contiguous Array



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: PREFIX + MAP (ginti)  ────────────</b></p>

<br>
<br>
<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): COUNT SUBARRAYS WITH MAX == K, lastWall aur lastK ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: K se bada = deewar (lastWall), K mila to lastK; lastK deewar ke baad ho to count += lastK - lastWall.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Count Subarrays with Max == K
> int lastWall = -1;                                 (abhi koi deewar nahi)
> int lastK = -1;                                    (abhi koi K nahi)
> long long count = 0;                               (n^2 / 2 tak jaata, int me nahi samata)
> for (int i = 0; i < arr.size(); i++) {
>     if (arr[i] > K)
>         lastWall = i;                              (DEEWAR, isse paar nahi; INDEX rakho, value nahi)
>     if (arr[i] == K)
>         lastK = i;
>     if (lastK > lastWall)
>         count += lastK - lastWall;
> }
> return count;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Count Subarrays with Max == K):** `lastWall = arr[i]` likha tha (7-Nov REDO_2).
>
> **Raasta:** arr = [8, 2, 1, 3, 4, 5, 1, 10], K = 3   (sahi 3). Ungli i = 3 (3) pe.
>
> - Tukda index 1, 2 ya 3 se shuru ho sakta. Kitne tukde?
> - Galat wale me lastWall = 8. `lastK > lastWall` sach hua?
> - Sahi wale me lastWall kitna, aur `lastK - lastWall` kitna?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 tukde.
> - 3 > 8 jhooth. count 0 hi reh gaya.
> - lastWall = 0 (8 ka INDEX). 3 - 0 = 3. Isliye `lastWall = i;`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Count Subarrays with Max == K):** `if (lastK > lastWall)` chhod diya tha.
>
> **Raasta:** wahi arr, ungli i = 4 (4) pe. lastK = 3, lastWall = 4.
>
> - Seedha ghata ke jod diya to count me kya juda?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 - 4 = -1 juda, ginti ghat gayi.
> - K deewar ke BAAD ho tabhi jodo: `if (lastK > lastWall)`.
>
> </details>
>
> **JAAL (Count Subarrays with Max == K): lastWall shuru me kya?**
>
> **Raasta:** arr = [3, 3], K = 3   (sahi 3: [3], [3], [3, 3])
>
> ```
> lastWall = 0 se shuru kiya:
> i = 0   lastK = 0     0 > 0 ?  nahi                      count = 0
> i = 1   lastK = 1     1 > 0 ?  haan, count += 1 - 0      count = 1      (sahi 3)
> ```
>
> - Is arr me deewar hai kya?
> - 0 rakha to deewar kahan khadi maan li? Sahi me kahan honi chahiye?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Hai hi nahi.
> - 0 rakha to deewar pehle 3 pe hi maan li. Sahi jagah -1, array ke theek bahar (lastK bhi wahin se).
>
> ```
> lastWall = -1 se shuru kiya:
> i = 0   lastK = 0     0 > -1 ?  haan, count += 0 - (-1)      count = 1
> i = 1   lastK = 1     1 > -1 ?  haan, count += 1 - (-1)      count = 3
> ```
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: arr = [8, 2, 1, 3, 4, 5, 1, 10], K = 3</b> (deewar kahan, K kahan khada)</summary>
>
> ```
> shuru      lastWall = -1, lastK = -1     (dono array ke theek bahar)
>
> KADAM 1    i = 0    8 > 3, DEEWAR
>   index        0     1     2     3     4     5     6     7
>   arr          8     2     1     3     4     5     1     10
>                ^
>                i
>             lastWall
>            lastWall -1 se 0 pe gayi, lastK -1 pe hi KHADA
>            lastK > lastWall ?   -1 > 0   nahi      count = 0
>
> KADAM 2    i = 1    2 chhota hai, na deewar na K
>   index        0     1     2     3     4     5     6     7
>   arr          8     2     1     3     4     5     1     10
>                ^     ^
>             lastWall i
>            dono apni jagah KHADE, sirf i aage gaya
>            lastK > lastWall ?   -1 > 0   nahi      count = 0
>
> KADAM 3    i = 2    1 chhota hai, na deewar na K
>   index        0     1     2     3     4     5     6     7
>   arr          8     2     1     3     4     5     1     10
>                ^           ^
>             lastWall       i
>            dono apni jagah KHADE, sirf i aage gaya
>            lastK > lastWall ?   -1 > 0   nahi      count = 0
>
> KADAM 4    i = 3    3 == 3, K mila
>   index        0     1     2     3     4     5     6     7
>   arr          8     2     1     3     4     5     1     10
>                ^                 ^
>             lastWall             i
>                                lastK
>            lastK -1 se 3 pe gaya, lastWall 0 pe hi KHADI
>            lastK > lastWall ?   3 > 0   haan   ->  count += 3 - 0 = 3      count = 3
>
> KADAM 5    i = 4    4 > 3, DEEWAR
>   index        0     1     2     3     4     5     6     7
>   arr          8     2     1     3     4     5     1     10
>                                  ^     ^
>                                lastK   i
>                                     lastWall
>            lastWall 0 se 4 pe gayi, lastK 3 pe hi KHADA
>            lastK > lastWall ?   3 > 4   nahi      count = 3
>
> i = 5, 6, 7 pe bhi lastK 3 pe hi KHADA, deewar uske aage. Kuch nahi juda.
> count = 3
> ```
>
> 3 pe khade ho to tukda deewar ke theek baad (index 1) se lekar 3 tak kahin se bhi shuru: index 1, 2, 3. Yahi `lastK - lastWall`.
>
> </details>

### ▸ COUNT SUBARRAYS WITH MAX == K

**SAWAAL**

Ek array aur ek number K diya hai.
Kitne lagaatar subarray hain jinka sabse bada number theek K ho (na zyada, na kam), wo ginti lautao.

**Example 1**
```
Input:  nums = [8,2,1,3,4,5,1,10], K = 3
Output: 3
Kyun:   [2,1,3], [1,3], [3]
        8 aur 4 K se bade = deewar, unhe chhoo nahi sakte.
        4 ke baad 5, 1, 10: wahan 3 hai hi nahi, kuch nahi bana.
```

**Example 2**
```
Input:  nums = [3,1,5,3,2], K = 3
Output: 4
Kyun:   5 = deewar, array do kamron me toota: [3,1] aur [3,2].
        pehle kamre se [3], [3,1]; doosre se [3], [3,2]  (= 4). [1] aur [2] me 3 hai hi nahi, max kam.
        koi tukda deewar ke paar nahi jaata, har kamra alag gino.
```

**Example 3**
```
Input:  nums = [3,3], K = 3
Output: 3
Kyun:   [3] (pehla), [3] (doosra), [3,3]. Teeno ka max 3.
```

**Example 4**
```
Input:  nums = [1,2], K = 3
Output: 0
Kyun:   3 kahin hai hi nahi, kisi subarray ka max 3 nahi ban sakta.
```

<details><summary>tasveer (K se bada = DEEWAR) (dry run ke baad khol)</summary>

```
[8, 2, 1, 3, 4, 5, 1, 10],  K = 3      (K se bada = DEEWAR)

 10 |                                  #
  8 | #                                #
  5 | #                     #          #
  4 | #                 #   #          #
  3 | #           [3]   #   #          #   <- K wali line
  2 | #     #     [3]   #   #          #
  1 | #     #  #  [3]   #   #   #      #
    +----------------------------------------
idx   0     1  2   3    4   5   6      7
     WALL   .  .   K  WALL WALL .    WALL
     |<-- kamra -->|

8 kyun:    8 > K = DEEWAR. jis tukde me 8 aaya, uska max 3 nahi rahega -> 8 ke paar nahi jaana.   lastWall = 0
3 kyun:    3 == K. tukde me 3 hona zaroori, warna max 3 se chhota.                         lastK = 3
8 se 3:    tukda 8 ke BAAD shuru ho aur 3 tak jaaye  ->  shuru index 1, 2 ya 3
count:     3 - 0 = 3   ->   [2,1,3]  [1,3]  [3]
aage 4, 5, 10 bhi deewar, unke baad koi 3 nahi -> kuch nahi juda.   answer = 3
```

```
[3, 1, 5, 3, 2],  K = 3
i=0 (3):  3 == K -> lastK = 0  ->  0 > -1  ->  count += 0 - (-1) = 1  ->  count = 1   [3]
i=1 (1):  kuch nahi badla, lastK = 0, lastWall = -1  ->  count += 1  ->  count = 2   [3,1]
i=2 (5):  5 > K -> lastWall = 2  ->  lastK = 0 > 2 nahi  ->  kuch nahi juda  ->  count = 2
i=3 (3):  3 == K -> lastK = 3  ->  3 > 2  ->  count += 3 - 2 = 1  ->  count = 3   [3]
i=4 (2):  kuch nahi badla, lastK = 3, lastWall = 2  ->  count += 1  ->  count = 4   [3,2]
answer = 4
```

</details>

<details><summary>purani galti (7-Nov REDO_2) (dry run ke baad khol)</summary>

```
★ 7-Nov REDO_2 ki galti: lastWall = arr[i] likha (8, 4...)  ->  INDEX chahiye (0, 4...), ginti index se banti
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** K = 3
>
> ```
> arr :  8   2   1   3   4   5   1   10
> ```
>
> **▸ AANKH SE DEKH** (kaunse subarray ka sabse bada theek 3)
>
> ```
> [2, 1, 3]     [1, 3]     [3]     -> 3
> ```
>
> **▸ CODE KI TARAH CHAL** (har index = subarray yahan KHATAM)
>
> ```
> i = 0       aaya 8      8 > 3 -> WALL (deewar)                count 0
> i = 1, 2    aaye 2, 1   3 abhi aaya hi nahi                   count 0
> i = 3       aaya 3      [3], [1, 3], [2, 1, 3] theek, 8 ke paar nahi   count 3
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. i = 3 pe 3 kin do cheezon se nikla? Unka number yaad rakhoge ya index?
> 2. i = 4 pe 4 aaya: un do ko seedha ghataya to kya aata? Jodne se pehle kya dekhoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **K se bada = DEEWAR:** `lastWall` = aakhri index jahan `> K`, `lastK` = aakhri index jahan `== K`, dono -1 se.
> - **pehle update, phir `if (lastK > lastWall) count += lastK - lastWall`:** i = 4 pe 3 - 4 = -1, guard bina minus judta.
> - **`long long count`:** saare K ho to ginti n²/2.
> - **simple scan:** SW / stack / PQ nahi.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> "subarray" dekh ke SW, "max" dekh ke stack, "count" dekh ke PQ (simple scan kaafi) · `lastWall = arr[i]` (value, index chahiye) · teesri `if (lastK > lastWall)` chhodi (minus judta) · `int count` (n²/2, `long long`) · pehle count, phir `lastWall` / `lastK` update
>
> </details>

**CODE**
```cpp
long long countSubarraysMaxK(vector<int> &arr, int K) {
    int lastWall = -1;                      // aakhri index jahan arr[i] > K  (-1: abhi koi wall nahi)
    int lastK = -1;                         // aakhri index jahan arr[i] == K (-1: abhi koi K nahi)
    long long count = 0;                    // ★ LONG LONG: count ~n^2/2 (5e9) -> int overflow
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] > K)
            lastWall = i;                   // pehle lastWall / lastK update, PHIR count
                                            // ★ pehle count kiya to [1,3], K=3 pe i = 1 ka 3 abhi lastK me nahi = 0 aata, sahi 2
        if (arr[i] == K)
            lastK = i;
        if (lastK > lastWall)               // ★ guard: warna lastK - lastWall NEGATIVE ([5,3,5] pe dikhta)
                                            // ★ K = 3: i = 0 pe lastK -1, lastWall 0 -> -1 - 0 = -1 jud jaata
            count += lastK - lastWall;      // start choices = lastWall+1 .. lastK
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-795 Number of Subarrays with Bounded Maximum



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): CORPORATE FLIGHT BOOKINGS, diff array + running sum ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: start pe += count, end + 1 pe -= count, phir running sum hi har din ka jawab.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Corporate Flight Bookings (LC-1109)
> vector<int> diff(n + 2);                           (end = n ho to end + 1 = n + 1 index pe likhna hai)
> for (auto &it : bookings) {
>     int start = it[0];
>     int end = it[1];
>     int count = it[2];
>     diff[start] += count;
>     diff[end + 1] -= count;                        (end + 1: end wali flight bhi shaamil)
> }
> vector<int> ans;
> int cummSum = 0;
> for (int i = 1; i <= n; i++) {                     (flight 1 se n tak)
>     cummSum += diff[i];
>     ans.push_back(cummSum);
> }
> return ans;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Corporate Flight Bookings, LC-1109):** `diff(n + 1)` banaya tha, crash.
>
> **Raasta:** n = 5, booking [2, 5, 25].
>
> - Uska minus kis index pe likha jaata hai?
> - `diff(n + 1)` me aakhri index kaunsa hai?
> - 0 se gin ke kitne khaane chahiye?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - end + 1 = 6 pe.
> - Aakhri index 5. 6 array ke bahar, isliye crash.
> - 0 se 6 = 7 khaane = n + 2. Isliye `diff(n + 2)`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Corporate Flight Bookings, LC-1109):** `diff[end] -= count` likha tha.
>
> **Raasta:** sirf booking [1, 2, 10] le. Ungli flight 2 pe.
>
> - Flight 2 me seat book hui thi ya nahi?
> - Minus flight 2 pe hi likha to chalta jod wahan kitna?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Hui thi, 10 seat.
> - 0 aaya (sahi 10). Aakhri flight chhoot gayi.
> - Minus AGLI flight se likho: end + 1 = 3.
>
> </details>

### ▸ CORPORATE FLIGHT BOOKINGS (LC-1109)

**SAWAAL**

n flights hain (1 se n).
Har booking [first, last, seats] ka matlab: first se last tak har flight me itni seats book hui.
Saari bookings ke baad har flight ki kul booked seats ka array lautao.

**Example 1**
```
Input:  n = 5, bookings = [[1,2,10],[2,3,20],[2,5,25]]
Output: [10,55,45,25,25]
Kyun:   flight 1 = sirf 10
        flight 2 = 10 + 20 + 25 = 55
        flight 3 = 20 + 25 = 45
        flight 4, 5 = sirf 25
```

**Example 2**
```
Input:  n = 2, bookings = [[1,2,10],[2,2,15]]
Output: [10,25]
Kyun:   flight 1 = sirf 10.  flight 2 = 10 + 15 = 25.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

15 INTERVALS ke MEETING ROOMS II se milta-julta (wahan shuru pe +1, khatam PE hi -1 likha tha).
- Yahan booking [2, 5, 25] ke liye kis flight pe +25 likhoge, aur -25 kahan?
- Saare + / - likhne ke baad har flight ki kul seats kaise nikaaloge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** n = 5 flights (1 se 5)
>
> ```
> bookings :  [1, 2, 10]   [2, 3, 20]   [2, 5, 25]      (first se last tak, DONO shamil)
> ```
>
> **▸ AANKH SE DEKH** (har flight ki kul seats)
>
> ```
> flight 1 -> 10   flight 2 -> 10 + 20 + 25 = 55   flight 3 -> 20 + 25 = 45   flight 4, 5 -> 25
> ```
>
> **▸ CODE KI TARAH CHAL** (poori range mat bhar, sirf shuru pe nishaan, phir chalta jod)
>
> ```
> booking [1, 2, 10]   flight 1 pe +10
> booking [2, 3, 20]   flight 2 pe +20
> booking [2, 5, 25]   flight 2 pe +25
> chalta jod           flight 1 = 10,  flight 2 = 55,  flight 3 = 55 ?  (sahi 45)
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Flight 3 me pehli booking ka 10 kyun aa gaya? Uska minus kis flight pe lagaoge, 2 pe ya 3 pe? Aur 20 wali ka?
> 2. 25 wali booking flight 5 tak hai: uska minus kahan jaayega, aur nishaan wali cheez kitni badi honi chahiye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **diff array:** `diff[start] += count`, `diff[end + 1] -= count` (last bhi shamil, isliye AGLE se hatao).
> - **size `n + 2`:** end + 1 sabse bada n + 1.
> - **chalta jod `i = 1` se `n` tak = jawab:** flight 1 se shuru, `diff[0]` me kuch nahi jaata.
> - **line sweep se rishta (Arpan, 19-Sep):** "same line sweep hai, bas wahan map tha yahan array, wahan end tha yahan end + 1".
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `vector<int> diff(n + 1)` (end + 1 pe crash) · `diff[end] -= count` (aakhri flight chhooti)
>
> </details>

<br>

> [!IMPORTANT]
> **KAB:** har RANGE pe kuch ADD karo, 20,000 range. seedha = O(range x length), chahiye O(n + ranges)

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

```
DRY-RUN  n=5, bookings=[[1,2,10],[2,3,20],[2,5,25]]:
    diff:   idx  1    2    3    4    5    6
                +10  +20  -10  -20   .   -25
                     +25
            ---------------------------------
            net  +10  +45  -10  -20   0   -25
    run :        10   55   45   25   25
    ans = [10, 55, 45, 25, 25]
```

</details>

**★★ SWEEP-LINE se RISHTA** (Arpan ne khud jod diya — "dono same hain, bas do farak"): code ke neeche comment me.

**CODE**
```cpp
vector<int> corpFlightBookings(vector<vector<int>> &bookings, int n) {
    vector<int> diff(n + 2);                // ★ n+2: end+1 sabse bada n+1 ho sakta (n+1 rakha to crash)
    for (auto &it : bookings) {
        int start = it[0];
        int end = it[1];
        int count = it[2];
        diff[start] += count;               // yahan se shuru
        diff[end + 1] -= count;             // ★ +1: last din bhi inclusive, uske AGLE din se hatao
    }
    vector<int> ans;
    int cummSum = 0;                        // chalti-sum abhi khaali
    // ★ i = 1 se kyun: flight 1 se shuru, to start (diff[start]) bhi 1 se hi likha, diff[0] me kabhi kuch nahi jaata
    //   i <= n kyun: n flights, flight n tak jawab chahiye; diff[n+1] me sirf aakhri "-" hai, wo jawab nahi
    for (int i = 1; i <= n; i++) {
        cummSum += diff[i];
        ans.push_back(cummSum);
    }
    return ans;
}
// SWEEP-LINE se farak (machine EK, teen cheez badalti):
//   rakho : meeting rooms = map (time bada / bikhra, 10^9) · yahan = plain array (index chhota, 1..n)
//   ghatao: meeting rooms [start,end) exclusive -> -1 at end
//           yahan [first,last] inclusive -> -count at end+1
//           (inclusive me end pe ghataya = aakhri element chhoot gaya)
//   nikalo: meeting rooms = chalti-sum ka MAX ("kitne kamre")
//           yahan = poora array ("har flight ka total")
// FAMILY: range-add · range-flip · car-pooling · "kitne ek-saath"
//   (JP OA bank me 3-4 baar: "Interval Flip Operations", "Minimum Cores", "Maximum Concurrent Tasks")
```

**Milte-julte (mann ho to):** LC-1094 Car Pooling · LC-370 Range Addition


