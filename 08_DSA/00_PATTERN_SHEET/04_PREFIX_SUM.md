## PATTERN 4 — PREFIX SUM


> [!IMPORTANT]
> **BROAD IDEA:** running sum pehle se rakho -> range/left-right sum O(1) (baar-baar loop nahi).
>
> **KAB:** range sum baar-baar · "kitne subarray ka sum = K" (negative bhi) · left sum = right sum

**★ MILTE-JULTE** (max sum vs count sum == K): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE C dekh.

### 2 EDGE

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Sabse pehle map me kya rakhna: nums = [3], K = 3. map ka dabba aur sum ka dabba bana, map bilkul khaali se shuru kar, dry run kar: sum 3 hua, sum - K map me mila? count kitna aaya, aur [3] khud K hai ya nahi? ab map me pehle se 0 ek baar likh ke chala. dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **★ EDGE (prefix + hashmap, sum == K):** map[0] = 1 se SHURU karo. [3], K=3: bina iske poora-array wala case chhoot jaata.
>
> </details>

#### ── FAMILY: "assign PEHLE, update BAAD" (pehle current index ka result rakho, PHIR running value badlo) ──



████████████████████████████████

### ▸ PIVOT INDEX (LC-724)

**SAWAAL** Ek array diya hai. Wo pehla index lautao jahan uske baayi taraf ke sabhi numbers ka jod, daayi taraf ke sabhi numbers ke jod ke barabar ho. Us index ka apna number kisi bhi taraf nahi gina jaata. Aisa index na mile to -1.

- **e.g.** `[1,7,3,6,5,6] -> 3`
- **kyun:** index 3 (6): left 1+7+3 = 11, right 5+6 = 11
- **aur e.g.** `[1,2,3] -> -1` · `[2,1,-1] -> 0`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [1,2,1] ke teen dabbe bana, neeche index likh.
> 2. har i pe left ka jod aur right ka jod chahiye. har i pe dono dobara ginoge? kaunsi cheez ek baar pehle nikaal lo ki right bina gine mil jaaye? shuru me left me kuch hai?
> 3. i = 0 pe ungli rakh. rightSum nikaal: ungli wala number kis taraf gino? totalSum, leftSum aur nums[i] se right kaise banega?
> 4. leftSum aur rightSum milao. barabar nahi to ungli wala number ab left me jaayega: ye check se pehle hua ya baad?
> 5. i = 1, i = 2 pe yahi chala. kahan barabar hua, kya lautaya?
> 6. kahin barabar na ho to kya lautaoge? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `leftSum += nums[i]` check se pehle
>   **Copy pe:** [1,2,1] pe i=1 tak chalo, par leftSum me nums[1] check se pehle jod do, phir rightSum nikaalo. 2 kitni baar gina gaya, i=1 mila? dekh, jodna check se pehle ya baad.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `leftSum += nums[i]` check se pehle  ->  **Sahi:** check ke BAAD  **Kyun:** khud ka number left me gin jaata, right me se bhi kat gaya.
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
                                                       //   e.g. [1,7,3,6,5,6]  (sahi jawab 3), totalSum = 28:
                                                       //     i=2: leftSum 1+7 = 8, rightSum = 28 - 8 - 3 = 17 -> barabar nahi
                                                       //     i=3: leftSum 8+3 = 11, rightSum = 28 - 11 - 6 = 11 -> barabar -> 3
                                                       //     nums[i] nahi ghataya: i=3 pe rightSum = 28 - 11 = 17 != 11, aage bhi nahi -> -1 (GALAT)
        if (leftSum == rightSum)
            return i;                       // pehla aisa index
        leftSum += nums[i];                 // ★ leftSum BAAD me: check ke baad hi khud ko left me jodo
                                            //   e.g. [2,1,-1]  (sahi jawab 0), totalSum = 2:
                                            //     i=0: leftSum 0 (left me koi nahi), rightSum = 2 - 0 - 2 = 0 -> barabar -> 0
                                            //     pehle joda: i=0 pe leftSum 2, rightSum 2 - 2 - 2 = -2 -> nahi; aage bhi nahi -> -1 (GALAT)
    }
    return -1;
}
```

**Milte-julte (mann ho to):** LC-1991 Find the Middle Index in Array



████████████████████████████████

### ▸ PRODUCT EXCEPT SELF (LC-238)

**SAWAAL** Ek array diya hai. Har index i ke liye ans[i] = baaki sabhi numbers ka guna (nums[i] ko chhod ke). Bhaag (division) nahi lagana, O(n) me karna hai.

- **e.g.** `[1,2,3,4] -> [24,12,8,6]`
- **kyun:** ans[1] = left 1 x right 3x4=12 -> 12; ans[0] = 2x3x4 = 24
- **aur e.g.** `[-1,1,0,-3,3] -> [0,0,9,0,0]` · `[2,3] -> [3,2]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar PIVOT ka bhai.
- Pivot me left ka jod rakha aur khud ko check ke baad joda. Yahan left aur right ka guna chahiye: khud ko kab milaoge?
- copy pe [2,3] chala: har index pe left ka guna aur right ka guna alag-alag likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [2,3,4] likh. neeche left[] ke teen khaali dabbe aur prod ka dabba bana. index 0 ke baayi kaun hai, to prod kis se shuru?
> 2. i = 0: left[0] me kya aana chahiye (sirf baayi walon ka guna)? prod me nums[0] kab milaoge, left[0] likhne se pehle ya baad? dono kram chala ke dekh.
> 3. i = 1, i = 2 chala, left[] bhar.
> 4. right[] ke khaali dabbe bana. prod me abhi kya bacha hai, right shuru karne ko chalega? kis se shuru?
> 5. daayi se chala: kis i se shuru, kahan tak? right[i] likhna aur nums[i] milana, kaunsa pehle? left wala hi sawaal.
> 6. har dabbe pe left aur right se jawab nikaal, e.g. se milao. follow-up: alag left[] / right[] na rakhne ho to left kahan likhoge, right pass me prod kahan guna? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: pehle `prod *= nums[i]`, phir `left[i] = prod`
>   **Copy pe:** [2,3,4]: left[] ka dabba bharo, pehle prod *= nums[i] karke daala to left[0] kya aaya? index 0 ke left me kya hai? dekh, assign pehle ya update.
> - Pehle likha tha: right pass se pehle `prod = 1` nahi kiya
>   **Copy pe:** [2,3,4] pe left pass ke baad prod kitna bacha? usi prod se right[] bharna shuru karo to right[2] kya aaya; aakhri dabbe ke daayi koi hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - pehle `prod *= nums[i]`, phir `left[i] = prod`  ->  **Sahi:** pehle assign, phir update  **Kyun:** khud ka element bhi product me aa jaata.
> - right pass se pehle `prod = 1` nahi kiya  ->  **Sahi:** `prod = 1` reset  **Kyun:** left-pass ka bacha product saath aata.
>
> </details>

> [!IMPORTANT]
> O(1) extra (follow-up): left ko seedha ans me likho, right-pass me ans[i] *= prod (alag right[] nahi)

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
                                            //   e.g. [1,2,3,4]  (sahi left = [1,1,2,6]):
                                            //     i=0: left[0] = prod 1, phir prod = 1*1 = 1
                                            //     i=1: left[1] = 1, prod = 1*2 = 2
                                            //     i=2: left[2] = 2, prod = 2*3 = 6  ·  i=3: left[3] = 6
                                            //     pehle guna: left = [1,2,6,24] -> khud bhi andar (GALAT)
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

---

── (STANDALONE — apni alag trick) ──



████████████████████████████████

### ▸ HIGHEST ALTITUDE (LC-1732)

**SAWAAL** Ek cyclist 0 altitude se shuru karta hai. gain[i] batata hai ki agle point tak altitude kitni badhi ya ghati. Raste me sabse unchi altitude kitni thi, wo lautao.

- **e.g.** `[-5,1,5,0,-7] -> 1`
- **kyun:** altitude 0, -5, -4, 1, 1, -6 -> max 1
- **aur e.g.** `[-4,-3,-2,-1,4,3,2] -> 0` · `[1,2] -> 3`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. gain = [-2,3] likh. sum aur maxi ke do dabbe bana. cyclist kis altitude se shuru karta, dono dabbe kis se shuru?
> 2. i = 0: sum me gain[0] jod, maxi me dono me bada rakh.
> 3. i = 1: yahi kar.
> 4. altitude ki line kheench (shuru ka point bhi), sabse ooncha point maxi se milao. gain = [-2,-3] pe bhi chala ke dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `maxi = INT_MIN`
>   **Copy pe:** gain = [-2,-3]: 0 se pahaad ki line kheencho, har point ki altitude likho. maxi = INT_MIN se chalao to kya aaya? line pe sabse ooncha point kaunsa tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `maxi = INT_MIN`  ->  **Sahi:** `maxi = 0`  **Kyun:** shuru ki altitude 0 bhi ginti, sab -ve ho to jawab 0.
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



████████████████████████████████

### ▸ SUBARRAY SUMS DIVISIBLE BY K (LC-974)

**SAWAAL** Ek array (plus aur minus dono) aur ek number k diya hai. Kitne lagaatar subarray hain jinka jod k se poora kat jaaye (sum % k == 0), wo ginti lautao.

- **e.g.** `[1,2,3], k=3 -> 3`
- **kyun:** [3]=3, [1,2]=3, [1,2,3]=6 -> teeno 3 se divide; [1],[2],[2,3]=5 nahi
- **aur e.g.** `[4,5,0,-2,-3,1], k=5 -> 7` · `[5], k=9 -> 0`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

03 HASHING ke SUBARRAY SUM = K ka bhai.
- Wahan map me sum rakha aur sum - k dhoondha. Yahan "k se poora kate" chahiye: map me kya rakhoge, kya dhoondhoge?
- copy pe [4,5,0], k = 5 chala: har i pe sum aur uska 5 wala bacha likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [2,-3], k = 3 (jawab 1). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, 03 HASHING sheet ka SUBARRAY SUM = K hi.** Bas map ki key = remainder.
>
> **Jaal:** `mp[0] = 1` daala? sum -1 ka remainder C++ me kya, haath se kya? [-3] gina gaya? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `mp[0] = 1` nahi daala
>   **Copy pe:** [3], k = 3 pe khaali prefix wala dabba mat likho: sum 3, bacha 0, map me 0 pehle se hai? count kitna aaya, aur [3] khud 3 se katta hai? dekh.
> - Pehle likha tha: `rem = sum % k`
>   **Copy pe:** [2,-3] pe sum 2, -1. haath se -1 ka 3 wala bacha kya hai (kitna jodo ki 3 ka guna bane)? C++ -1 % 3 kya deta? dono key same bani, [-3] gina gaya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `mp[0] = 1` nahi daala  ->  **Sahi:** shuru me `mp[0] = 1`  **Kyun:** shuru se hi divisible wala tukda chhoot jaata.
> - `rem = sum % k`  ->  **Sahi:** `((sum % k) + k) % k`  **Kyun:** negative sum ka `%` negative aata, key galat.
>
> </details>

> [!IMPORTANT]
> PREFIX kyun, single A[i] nahi: subarray CONTIGUOUS range -> do prefix ka farak = wahi subarray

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
                                            //   e.g. [-1,2], k=2  (sahi jawab 1: [2]):
                                            //     shuru: mp[0] = 1
                                            //     sum = -1: rem = (-1 % 2 + 2) % 2 = 1 -> mp[1] = 0 -> count 0, mp[1] = 1
                                            //     sum = 1: rem 1 -> mp[1] = 1 -> count 1 ([2])
                                            //     +k nahi: pehla rem -1, doosra 1 -> match nahi -> 0 (GALAT)
        count += mp[rem];                   // = subarray-sum-k, bas KEY = remainder (sum ki jagah)
        mp[rem]++;
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-523 Continuous Subarray Sum



████████████████████████████████

### ▸ COUNT SUBARRAYS WITH XOR

**SAWAAL** Ek array aur ek number k diya hai. Kitne lagaatar subarray hain jinke saare numbers ka XOR theek k ke barabar ho, wo ginti lautao.

- **e.g.** `[4,2,2,6,4], k=6 -> 4`
- **kyun:** [4,2]=6, [2,2,6]=6, [6]=6, [4,2,2,6,4]=6 (4^4 aur 2^2 kat gaye) = 4
- **aur e.g.** `[5,6,7,8,9], k=5 -> 2` · `[1,1,1], k=1 -> 4`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBARRAY SUMS DIVISIBLE BY K, aur 03 HASHING ke SUBARRAY SUM = K ka bhai.
- Subarray sum = k me beech ka jod = abhi ka sum - peeche ka sum. XOR me ye "ghatana" kaise hoga?
- copy pe [4,2,2], k = 2 chala: har i pe abhi tak ka XOR likh, phir dekh kaunse tukdon ka XOR 2 hai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [5], k = 0 (jawab 0). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, 03 HASHING sheet ka SUBARRAY SUM = K hi.** `+` ki jagah `^`, `sum - k` ki jagah `xorr ^ k`.
>
> **Jaal:** khud ko map me dhoondhne se PEHLE likh diya to [5], k = 0 pe kitne gine? dekh.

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
                                            //   e.g. [5,6], k=6  (sahi jawab 1: [6]):
                                            //     shuru: mp[0] = 1
                                            //     it=5: xorr 5, xorr ^ k = 5^6 = 3 -> mp[3] = 0 -> count 0, mp[5] = 1
                                            //     it=6: xorr 5^6 = 3, 3^6 = 5 -> mp[5] = 1 -> count 1  (a ^ b = k  <=>  a = b ^ k)
                                            //     mp[xorr] dekha: mp[5] = 0, mp[3] = 0 -> 0 (GALAT)
        mp[xorr]++;                         // abhi wala map me, lookup ke BAAD
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-1442 Count Triplets That Can Form Two Arrays of Equal XOR



████████████████████████████████

### ▸ COUNT SUBARRAYS WITH MAX == K

**SAWAAL** Ek array aur ek number K diya hai. Kitne lagaatar subarray hain jinka sabse bada number theek K ho (na zyada, na kam), wo ginti lautao.

- **e.g.** `[8,2,1,3,4,5,1,10], K=3 -> 3`
- **kyun:** [2,1,3], [1,3], [3]; 8 aur 4 K se bade = deewar, unhe chhoo nahi sakte
- **e.g.** `[3,1,5,3,2], K=3 -> 4`
- **kyun:** 5 = deewar, array do kamron me toota: [3,1] aur [3,2].
- pehle kamre se [3], [3,1]; doosre se [3], [3,2]  (= 4). [1] aur [2] me 3 hai hi nahi, max kam.
- koi tukda deewar ke paar nahi jaata -> window chhoti-badi karne ka sawaal hi nahi, har kamra alag gino.
- **aur e.g.** `[3,3], K=3 -> 3` · `[1,2], K=3 -> 0`

### tasveer (K se bada = DEEWAR)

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

### purani galti (7-Nov REDO_2)

```
★ 7-Nov REDO_2 ki galti: lastWall = arr[i] likha (8, 4...)  ->  INDEX chahiye (0, 4...), ginti index se banti
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: arr = [3,1,5,3,2], K = 3 (jawab 4). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> lastWall = -1, lastK = -1   (value  ya  index?)
> count: int ya long long?
> for i
>     > K -> lastWall = i;   == K -> lastK = i     update pehle  ya  count pehle?   <- [3]: [3] gina?
>     if (lastK > lastWall) guard?  count += lastK - lastWall   <- [3,5], i = 1: kya juda?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: "subarray" dekh ke SW, "max" dekh ke stack, "count" dekh ke PQ
>   **Copy pe:** [3,5,3] pe compare kis se hota, ek fixed K se ya window ke andar ke max se? koi tukda deewar paar karta hai? window chhoti-badi karne ki zaroorat dikhi? dekh.
> - Pehle likha tha: `lastWall = arr[i]` (value)
>   **Copy pe:** [3,5,3] pe lastWall me value 5 likho, lastK me index 2. 2 - 5 kya nikla? tukde ginne me value ka kya kaam? dekh.
> - Pehle likha tha: teesri `if (lastK > lastWall)` chhodi
>   **Copy pe:** [3,5] pe i=1: lastK 0, lastWall 1. seedha lastK - lastWall jodo to count me kya gaya? deewar K ke baad aayi to koi tukda bana? dekh.
> - Pehle likha tha: `int count`
>   **Copy pe:** paper pe nahi dikhega: n lakh ho to tukde lagbhag n x n / 2, wo count ke type me samaate hain? dekh.
> - Pehle likha tha: pehle count, phir `lastWall` / `lastK` update
>   **Copy pe:** [3] pe i=0: pehle count karo (lastK, lastWall abhi dono -1), phir update. [3] gina gaya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - "subarray" dekh ke SW, "max" dekh ke stack, "count" dekh ke PQ  ->  **Sahi:** simple scan: aakhri deewar + aakhri K ka index  **Kyun:** max ek FIXED K se compare hota, window chhoti-badi karne ka sawaal hi nahi.
> - `lastWall = arr[i]` (value)  ->  **Sahi:** `lastWall = i` (index)  **Kyun:** ginti index ke farak se banti.
> - teesri `if (lastK > lastWall)` chhodi  ->  **Sahi:** `if (lastK > lastWall) count += lastK - lastWall`  **Kyun:** deewar K ke baad aayi to farak NEGATIVE jud jaata (i = 6 pe 3 - 5 = -2, `[5,3,5]` pe bhi).
> - `int count`  ->  **Sahi:** `long long count`  **Kyun:** count ~n²/2 tak, int overflow.
> - pehle count, phir `lastWall` / `lastK` update  ->  **Sahi:** har i pe pehle dono update, PHIR count  **Kyun:** abhi wala index deewar / K ho to usi i pe ginti badalni chahiye.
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
        if (arr[i] == K)
            lastK = i;
        if (lastK > lastWall)               // ★ guard: warna lastK - lastWall NEGATIVE ([5,3,5] pe dikhta)
                                            //   e.g. [5,3,5], K=3  (sahi jawab 1: [3]):
                                            //     i=0 (5): lastWall 0, lastK -1 -> lastK < lastWall -> kuch nahi
                                            //     i=1 (3): lastK 1 -> 1 - 0 = 1 -> count 1
                                            //     i=2 (5): lastWall 2 -> lastK 1 < lastWall 2 -> kuch nahi
                                            //     guard nahi: -1 + 1 + -1 = -1 (GALAT)
            count += lastK - lastWall;      // start choices = lastWall+1 .. lastK
                                            //   e.g. [1,3,2], K=3  (sahi jawab 4):
                                            //     i=1 (3): lastWall -1, lastK 1 -> 1 - (-1) = 2 ([1,3], [3]) -> count 2
                                            //     i=2 (2): lastK 1 -> 2 ([1,3,2], [3,2]) -> count 4
                                            //     i - lastWall gina: 1 + 2 + 3 = 6 ([1], [2] bhi gin liye, unka max 3 nahi) (GALAT)
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-795 Number of Subarrays with Bounded Maximum



████████████████████████████████

### ▸ CORPORATE FLIGHT BOOKINGS / RANGE UPDATE (LC-1109)

**SAWAAL** n flights hain (1 se n). Har booking [first, last, seats] ka matlab: first se last tak har flight me itni seats book hui. Saari bookings ke baad har flight ki kul booked seats ka array lautao.

- **e.g.** `n=5, [[1,2,10],[2,3,20],[2,5,25]] -> [10,55,45,25,25]`
- **kyun:** flight 2 = 10+20+25 = 55; flight 3 = 20+25 = 45; flight 4, 5 = sirf 25
- **aur e.g.** `n=2, [[1,2,10],[2,2,15]] -> [10,25]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke MEETING ROOMS II ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: n = 2, bookings = [[1,2,5]] (jawab [5,5]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> diff(n+1  ya  n+2)                         <- end + 1 = 3: wo dabba hai?
> for booking: diff[start] += count,  diff[end  ya  end+1] -= count   <- flight 2 bhi booking me thi?
> chalti-sum: i = 1 .. n, ans me
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `vector<int> diff(n + 1)`
>   **Copy pe:** n = 2, [1,2,5] pe diff(n + 1) ke dabbe 0 1 2 likho. utarne ka nishaan end + 1 pe = kaunsa index? wo dabba hai? dekh.
> - Pehle likha tha: `diff[end] -= count`
>   **Copy pe:** [1,2,5] pe minus diff[end] = diff[2] pe lagao, chalti-sum chalao. flight 2 pe kitne log aaye, booking me flight 2 thi ya nahi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `vector<int> diff(n + 1)`  ->  **Sahi:** `diff(n + 2)`  **Kyun:** `end + 1` = n+1 tak jaata, `n + 1` size pe crash.
> - `diff[end] -= count`  ->  **Sahi:** `diff[end + 1] -= count`  **Kyun:** range inclusive hai, `end` pe ghataya to aakhri flight chhoot gayi.
>
> </details>

> [!IMPORTANT]
> KAB: har RANGE pe kuch ADD karo, 20,000 range. seedha = O(range x length), chahiye O(n + ranges)

### DRY-RUN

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
                                            //   e.g. bookings [[1,2,10]], n=3  (sahi jawab [10,10,0]):
                                            //     diff[1] += 10, diff[3] -= 10 -> diff = [0,10,0,-10,0]
                                            //     cummSum: flight 1 = 10, flight 2 = 10, flight 3 = 0
                                            //     diff[end] (2) pe ghataya: [10,0,0] -> flight 2 chhoot gayi (GALAT)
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


