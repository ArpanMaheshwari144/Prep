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
> **COPY PE DRY RUN** · nums = [1,7,3,6,5,6] (sheet band, copy khol, pen utha)
> 1. totalSum khud nikaal. leftSum kis se shuru?
> 2. Har i ki ek line bhar, jab tak mil na jaaye:
>
> ```
> i | nums[i] | leftSum | rightSum | barabar? | leftSum (check ke baad)
> --+---------+---------+----------+----------+------------------------
>   |         |         |          |          |
>   |         |         |          |          |
>   |         |         |          |          |
> ```
>
> 3. Table me i = 3 pe dekh: rightSum me nums[i] na ghatate to kitna aata, barabar hota?
> 4. Kya lautaya? kahin barabar na ho to? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `leftSum += nums[i]` check se pehle (khud left me gina)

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
> **COPY PE DRY RUN** · nums = [1,2,3,4] (sheet band, copy khol, pen utha)
> 1. prod kis se shuru (index 0 ke baayi kaun)? khud soch.
> 2. Left pass, har i ki ek line:
>
> ```
> i | left[i] = prod | prod *= nums[i]
> --+----------------+----------------
>   |                |
>   |                |
> ```
>
> 3. Right pass se pehle prod ka kya karoge? Peeche se har i ki ek line:
>
> ```
> i | right[i] = prod | prod *= nums[i]
> --+-----------------+----------------
>   |                 |
>   |                 |
> ```
>
> 4. Pehle `prod *= nums[i]` karte, phir left[i] likhte, to left[0] kya aata?
> 5. Har i pe left[i] x right[i] = ? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* pehle `prod *= nums[i]`, phir `left[i] = prod` · right pass se pehle `prod = 1` nahi (left ka bacha saath)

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
> **COPY PE DRY RUN** · gain = [-5,1,5,0,-7] (sheet band, copy khol, pen utha)
> 1. Cyclist kis altitude se shuru? sum aur maxi kis se shuru, khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | gain[i] | sum | maxi
> --+---------+-----+-----
>   |         |     |
>   |         |     |
>   |         |     |
> ```
>
> 3. gain = [-2,-3] pe chala: maxi INT_MIN se shuru karte to kya aata? shuru wala 0 gina?
> 4. Loop khatam pe maxi kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `maxi = INT_MIN` (shuru ki altitude 0 chhooti)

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
> **MATHS (pattern nahi, pehle se pata):** bacha hamesha 0 se k-1: `(x % k + k) % k`.
> C++ me `-1 % 3` = -1 deta; fix se `(-1 + 3) % 3` = 2 (-1 aur 2, dono 3 ke guna se utne hi door).
>
> **COPY PE DRY RUN** · nums = [2,-3,1], k = 3 (sheet band, copy khol, pen utha)
> 1. mp me shuru me kya rakhoge? sum, count kis se shuru, khud soch.
> 2. Har number ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> it | sum | rem | mp[rem] (count me) | count | mp
> ---+-----+-----+--------------------+-------+---
>    |     |     |                    |       |
>    |     |     |                    |       |
>    |     |     |                    |       |
> ```
>
> 3. Aakhri line pe sum 0, rem 0. `mp[0] = 1` na daalte to count me kya judta? poora [2,-3,1] gina jaata?
> 4. Loop khatam pe count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `mp[0] = 1` nahi daala · `rem = sum % k` (minus sum pe minus bacha)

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
> **MATHS (pattern nahi, pehle se pata):** `x ^ x = 0`, aur `a ^ b = k` ho to `a = b ^ k`.
> 4 ^ 2 = 6 -> 4 = 2 ^ 6.
>
> **COPY PE DRY RUN** · nums = [4,2,2,6,4], k = 6 (sheet band, copy khol, pen utha)
> 1. mp me shuru me kya rakhoge? xorr, count kis se shuru, khud soch.
> 2. Har number ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> it | xorr | xorr ^ k | mp[xorr ^ k] (count me) | count | mp
> ---+------+----------+-------------------------+-------+---
>    |      |          |                         |       |
>    |      |          |                         |       |
>    |      |          |                         |       |
> ```
>
> 3. nums = [5], k = 0 pe chala: `mp[xorr]++` lookup se PEHLE kar dete to count kitna aata, sahi kya?
> 4. Loop khatam pe count kya bacha? Ab neeche code se mila.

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
> **COPY PE DRY RUN** · arr = [2,3,4,3,1], K = 3 (sheet band, copy khol, pen utha)
> 1. lastWall aur lastK me value rakhoge ya index, kis se shuru? count ka type? khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | arr[i] | lastWall | lastK | lastK > lastWall? | count += | count
> --+--------+----------+-------+-------------------+----------+------
>   |        |          |       |                   |          |
>   |        |          |       |                   |          |
>   |        |          |       |                   |          |
> ```
>
> 3. Table me i = 2 pe dekh: guard (`lastK > lastWall`) na hota to count me kya judta?
> 4. Loop khatam pe count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* "subarray" dekh ke SW, "max" dekh ke stack, "count" dekh ke PQ (simple scan kaafi) · `lastWall = arr[i]` (value, index chahiye) · teesri `if (lastK > lastWall)` chhodi (minus judta) · `int count` (n²/2, `long long`) · pehle count, phir `lastWall` / `lastK` update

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
            count += lastK - lastWall;      // start choices = lastWall+1 .. lastK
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
> **COPY PE DRY RUN** · n = 3, bookings = [[1,2,10],[2,3,5]] (sheet band, copy khol, pen utha)
> 1. diff ka size khud soch: end + 1 sabse bada kitna ho sakta?
> 2. Har booking ki ek line:
>
> ```
> booking | diff[start] += | diff[end + 1] -= | diff
> --------+----------------+------------------+-----
>         |                |                  |
>         |                |                  |
> ```
>
> 3. Ab chalti-sum, har flight ki ek line:
>
> ```
> i | diff[i] | cummSum | ans
> --+---------+---------+----
>   |         |         |
>   |         |         |
>   |         |         |
> ```
>
> 4. `diff[end]` pe ghata dete to flight 2 pe kitne aate? booking [1,2,10] me flight 2 thi?
> 5. Loop khatam pe ans kya bana? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `vector<int> diff(n + 1)` (end + 1 pe crash) · `diff[end] -= count` (aakhri flight chhooti)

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


