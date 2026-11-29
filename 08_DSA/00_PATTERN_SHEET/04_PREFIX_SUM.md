## PATTERN 4 — PREFIX SUM


> [!IMPORTANT]
> **BROAD IDEA:** running sum pehle se rakho -> range/left-right sum O(1) (baar-baar loop nahi).
>
> **KAB:** range sum baar-baar · "kitne subarray ka sum = K" (negative bhi) · left sum = right sum

**★ MILTE-JULTE** (max sum vs count sum == K): 00_SHURU me NAAM-SE-CONFUSE C dekh.

### 2 EDGE

> [!WARNING]
> **★ EDGE (prefix + hashmap, sum == K):** map[0] = 1 se SHURU karo. [3], K=3: bina iske poora-array wala case chhoot jaata.

> [!WARNING]
> **★ EDGE (C++ %):** minus % minus deta (-2 % 5 = -2) -> ((x % m) + m) % m  (divisible-by-k remainder).

#### ── FAMILY: "assign PEHLE, update BAAD" (pehle current index ka result rakho, PHIR running value badlo) ──



████████████████████████████████████████████████

### ▸ PIVOT INDEX

**SAWAAL** Ek array diya hai. Wo pehla index lautao jahan uske baayi taraf ke sabhi numbers ka jod, daayi taraf ke sabhi numbers ke jod ke barabar ho. Us index ka apna number kisi bhi taraf nahi gina jaata. Aisa index na mile to -1.

- **e.g.** `[1,7,3,6,5,6] -> 3`
- **kyun:** index 3 (6): left 1+7+3 = 11, right 5+6 = 11

> [!IMPORTANT]
> **CHAABI:** pehle `totalSum`; har i pe `rightSum = totalSum - leftSum - nums[i]`, `leftSum == rightSum` to i lautao.

> [!WARNING]
> **Galti:** `leftSum += nums[i]` check se pehle  ->  **Sahi:** check ke BAAD
> **Kyun:** khud ka number left me gin jaata, right me se bhi kat gaya.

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



████████████████████████████████████████████████

### ▸ PRODUCT EXCEPT SELF (LC-238)  = PIVOT jaisa "assign PEHLE, update BAAD", 2 pass

**SAWAAL** Ek array diya hai. Har index i ke liye ans[i] = baaki sabhi numbers ka guna (nums[i] ko chhod ke). Bhaag (division) nahi lagana, O(n) me karna hai.

- **e.g.** `[1,2,3,4] -> [24,12,8,6]`
- **kyun:** ans[1] = left 1 x right 3x4=12 -> 12; ans[0] = 2x3x4 = 24

> [!IMPORTANT]
> **CHAABI:** `ans[i] = left[i] * right[i]`.
>
> O(1) extra (follow-up): left ko seedha ans me likho, right-pass me ans[i] *= prod (alag right[] nahi)

> [!WARNING]
> **Galti:** pehle `prod *= nums[i]`, phir `left[i] = prod`  ->  **Sahi:** pehle assign, phir update
> **Kyun:** khud ka element bhi product me aa jaata.
>
> **Galti:** right pass se pehle `prod = 1` nahi kiya  ->  **Sahi:** `prod = 1` reset
> **Kyun:** left-pass ka bacha product saath aata.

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

---

── (STANDALONE — apni alag trick) ──



████████████████████████████████████████████████

### ▸ HIGHEST ALTITUDE  = running sum + max (simple prefix)

**SAWAAL** Ek cyclist 0 altitude se shuru karta hai. gain[i] batata hai ki agle point tak altitude kitni badhi ya ghati. Raste me sabse unchi altitude kitni thi, wo lautao.

- **e.g.** `[-5,1,5,0,-7] -> 1`
- **kyun:** altitude 0, -5, -4, 1, 1, -6 -> max 1

> [!WARNING]
> **Galti:** `maxi = INT_MIN`  ->  **Sahi:** `maxi = 0`
> **Kyun:** shuru ki altitude 0 bhi ginti, sab -ve ho to jawab 0.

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



████████████████████████████████████████████████

### ▸ SUBARRAY SUMS DIVISIBLE BY K (LC-974)  = SUBARRAY-SUM-K + REMAINDER-key

**SAWAAL** Ek array (plus aur minus dono) aur ek number k diya hai. Kitne lagaatar subarray hain jinka jod k se poora kat jaaye (sum % k == 0), wo ginti lautao.

- **e.g.** `[1,2,3], k=3 -> 3`
- **kyun:** [3]=3, [1,2]=3, [1,2,3]=6 -> teeno 3 se divide; [1],[2],[2,3]=5 nahi

> [!IMPORTANT]
> **CHAABI:** SUBARRAY-SUM-K ka code, bas key = `rem` (sum ki jagah): same remainder wale do prefix ka beech `% k == 0`.
>
> PREFIX kyun, single A[i] nahi: subarray CONTIGUOUS range -> do prefix ka farak = wahi subarray

> [!WARNING]
> **Galti:** `mp[0] = 1` nahi daala  ->  **Sahi:** shuru me `mp[0] = 1`
> **Kyun:** shuru se hi divisible wala tukda chhoot jaata.
>
> **Galti:** `rem = sum % k`  ->  **Sahi:** `((sum % k) + k) % k`
> **Kyun:** negative sum ka `%` negative aata, key galat.

**CODE**
```cpp
int subarraysDivByK(vector<int> &nums, int k) {   // count subarrays jinka sum % k == 0
    unordered_map<int, int> mp;
    int sum = 0, count = 0;
    mp[0] = 1;                              // ★ SEED (khaali prefix): shuru se hi divisible wala bhi gino
    for (auto &it : nums) {
        sum += it;                          // pehle sum += , PHIR rem nikaalo
        int rem = ((sum) % k + k) % k;      // ★ +k phir %k: negative sum ka % negative aata
        count += mp[rem];                   // = subarray-sum-k, bas KEY = remainder (sum ki jagah)
        mp[rem]++;
    }
    return count;
}
```



████████████████████████████████████████████████

### ▸ COUNT SUBARRAYS WITH XOR = K  = SUBARRAY-SUM-K, bas + ki jagah ^

**SAWAAL** Ek array aur ek number k diya hai. Kitne lagaatar subarray hain jinke saare numbers ka XOR theek k ke barabar ho, wo ginti lautao.

- **e.g.** `[4,2,2,6,4], k=6 -> 4`
- **kyun:** [4,2]=6, [2,2,6]=6, [6]=6, [4,2,2,6,4]=6 (4^4 aur 2^2 kat gaye) = 4

> [!IMPORTANT]
> **x ^ x = 0** (same number khud se XOR = gayab)
>
> (shuru se j tak XOR) ^ (shuru se i tak XOR) = beech ka XOR (common hissa kat gaya) -> idx 3 tak 4^2^2^6 = 2, idx 0 tak 4 -> 2 ^ 4 = 6 = [2,2,6]
>
> beech wala = k chahiye -> pichhla XOR = abhi ka XOR ^ k -> map me dekho kitni baar aaya -> idx 3 pe xorr = 2 -> 2 ^ 6 = 4 -> 4 pehle 2 baar (idx 0, idx 2) -> count += 2 ([2,2,6], [6])

> [!IMPORTANT]
> **CHAABI:** SUBARRAY-SUM-K ka copy: `count += mp[xorr ^ k]`, phir `mp[xorr]++`. (`a^b=c -> c^b=a`, isliye `- k` ki jagah `^ k`.)

**CODE**
```cpp
int subarrayXorK(vector<int> &nums, int k) {
    unordered_map<int, int> mp;
    mp[0] = 1;                              // shuru se hi XOR == k wala subarray bhi gino
    int xorr = 0, count = 0;
    for (auto &it : nums) {
        xorr ^= it;                         // abhi tak ka XOR
        count += mp[xorr ^ k];              // ★ pichhla XOR jo chahiye, kitni baar dikha
        mp[xorr]++;                         // abhi wala map me, lookup ke BAAD
    }
    return count;
}
```



████████████████████████████████████████████████

### ▸ COUNT SUBARRAYS WITH MAX == K  = BOUNDARY-index (2 pointer track, NO stack/SW)

**SAWAAL** Ek array aur ek number K diya hai. Kitne lagaatar subarray hain jinka sabse bada number theek K ho (na zyada, na kam), wo ginti lautao.

- **e.g.** `[8,2,1,3,4,5,1,10], K=3 -> 3`
- **kyun:** [2,1,3], [1,3], [3]; 8 aur 4 K se bade = deewar, unhe chhoo nahi sakte
- **e.g.** `[3,1,5,3,2], K=3 -> 4`
- **kyun:** 5 = deewar, array do kamron me toota: [3,1] aur [3,2].
- pehle kamre se [3], [3,1]; doosre se [3], [3,2]  (= 4). [1] aur [2] me 3 hai hi nahi, max kam.
- koi tukda deewar ke paar nahi jaata -> window chhoti-badi karne ka sawaal hi nahi, har kamra alag gino.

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

> [!IMPORTANT]
> **CHAABI:** K se bada = DEEWAR. Har i pe `lastWall` (aakhri deewar) aur `lastK` (aakhri K); `lastK > lastWall` to `count += lastK - lastWall`.

> [!WARNING]
> **Galti:** "subarray" dekh ke SW, "max" dekh ke stack, "count" dekh ke PQ  ->  **Sahi:** simple scan: aakhri deewar + aakhri K ka index
> **Kyun:** max ek FIXED K se compare hota, window chhoti-badi karne ka sawaal hi nahi.
>
> **Galti:** `lastWall = arr[i]` (value)  ->  **Sahi:** `lastWall = i` (index)
> **Kyun:** ginti index ke farak se banti.
>
> **Galti:** teesri `if (lastK > lastWall)` chhodi  ->  **Sahi:** `if (lastK > lastWall) count += lastK - lastWall`
> **Kyun:** deewar K ke baad aayi to farak NEGATIVE jud jaata (i = 6 pe 3 - 5 = -2, `[5,3,5]` pe bhi).
>
> **Galti:** `int count`  ->  **Sahi:** `long long count`
> **Kyun:** count ~n²/2 tak, int overflow.
>
> **Galti:** pehle count, phir `lastWall` / `lastK` update  ->  **Sahi:** har i pe pehle dono update, PHIR count
> **Kyun:** abhi wala index deewar / K ho to usi i pe ginti badalni chahiye.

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



████████████████████████████████████████████████

### ▸ DIFFERENCE ARRAY / RANGE UPDATE (LC-1109 Corporate Flight Bookings)  = prefix-sum ka ULTA · SWEEP-LINE (MEETING ROOMS II) ka sagaa bhai

**SAWAAL** n flights hain (1 se n). Har booking [first, last, seats] ka matlab: first se last tak har flight me itni seats book hui. Saari bookings ke baad har flight ki kul booked seats ka array lautao.

- **e.g.** `n=5, [[1,2,10],[2,3,20],[2,5,25]] -> [10,55,45,25,25]`
- **kyun:** flight 2 = 10+20+25 = 55; flight 3 = 20+25 = 45; flight 4, 5 = sirf 25

> [!IMPORTANT]
> **CHAABI:** sirf DO nishaan: `diff[start] += count`, `diff[end + 1] -= count`. Phir ek baar chalti-sum (`cummSum += diff[i]`) = har flight ka jawab.
>
> KAB: har RANGE pe kuch ADD karo, 20,000 range. seedha = O(range x length), chahiye O(n + ranges)

> [!WARNING]
> **Galti:** `vector<int> diff(n + 1)`  ->  **Sahi:** `diff(n + 2)`
> **Kyun:** `end + 1` = n+1 tak jaata, `n + 1` size pe crash.
>
> **Galti:** `diff[end] -= count`  ->  **Sahi:** `diff[end + 1] -= count`
> **Kyun:** range inclusive hai, `end` pe ghataya to aakhri flight chhoot gayi.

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


