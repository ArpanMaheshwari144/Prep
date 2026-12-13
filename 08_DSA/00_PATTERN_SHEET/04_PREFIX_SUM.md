## PATTERN 4 — PREFIX SUM


> [!IMPORTANT]
> **BROAD IDEA:** running sum pehle se rakho -> range/left-right sum O(1) (baar-baar loop nahi).
>
> **KAB:** range sum baar-baar · "kitne subarray ka sum = K" (negative bhi) · left sum = right sum

**★ MILTE-JULTE** (max sum vs count sum == K): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE C dekh.

### 2 EDGE

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - Sabse pehle map me kya rakhna hai: nums = [3], K = 3. Map ka dabba aur sum ka dabba bana, map bilkul khaali se shuru kar, aur dry run kar: sum 3 hua, sum - K map me mila? Count kitna aaya, aur [3] khud K hai ya nahi? Ab map me pehle se 0 ek baar likh ke chala, aur dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **★ EDGE (prefix + hashmap, sum == K):** map[0] = 1 se SHURU karo. [3], K=3: bina iske poora-array wala case chhoot jaata.
>
> </details>



████████████████████████████████

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: ASSIGN PEHLE, UPDATE BAAD  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Pivot Index -> Product Except Self.**
> Saancha (tera hi code):
> ```
> pivot     int rightSum = totalSum - leftSum - nums[i];   if (leftSum == rightSum)   return i;
>           leftSum += nums[i];
> product   left[i] = prod;   prod *= nums[i];
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ PIVOT INDEX (LC-724)

**SAWAAL** Ek array diya hai. Wo pehla index lautao jahan uske left ke sabhi numbers ka jod, right ke sabhi numbers ke jod ke barabar ho. Us index ka apna number kisi bhi taraf nahi gina jaata. Aisa index na mile to -1.

- **e.g.** `[1,7,3,6,5,6] -> 3`
- **kyun:** index 3 (6): left 1+7+3 = 11, right 5+6 = 11
- **aur e.g.** `[1,2,3] -> -1` · `[2,1,-1] -> 0`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2
> nums :  1  2  1
> ```
>
> **Sawaal:** wo pehla index jiske LEFT ke saare numbers ka jod = RIGHT ke saare numbers ka jod. Us index ka apna number kisi taraf nahi gina jaata. Na mile to -1.
> Jawab 1 hona chahiye: index 1 (2) pe left 1, right 1.
>
> **Chal, saath chalte hain.** Pehle poore array ka jod likh: 4. Ab har index pe left ka jod aur right ka jod.
>
> **index 0:** left me koi nahi: 0. Right: 2 + 1 = 3. Barabar nahi.
>
> **index 1:** left: 1. Right: 1. Barabar, jawab 1.
> Right ko har baar gin-gin ke nikaala. Poora jod 4, left 1, aur khud 2: inse right seedha kaise niklega?
> Aur index 1 pe check se PEHLE 2 ko left me jod deta to left kitna aata, barabar milta?
>
> **Dekha?** Har index pe ek hi sawaal: left ka jod kitna, right ka kitna.
> Left chalte-chalte kaise banega, aur khud wala number usme kab judega, check se pehle ya baad? `[1, 2, 3]` pe kya lautaoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `leftSum += nums[i]` check se pehle (khud left me gina)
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
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2
> nums :  2  3  4
> ```
>
> **Sawaal:** har index pe baaki SAARE numbers ka guna (khud ko chhod ke). Bhaag (/) lagana mana.
> Jawab `[12, 8, 6]` hona chahiye: index 0 pe 3 x 4, index 1 pe 2 x 4, index 2 pe 2 x 3.
>
> **Chal, saath chalte hain.** Har index pe LEFT walon ka guna aur RIGHT walon ka guna alag likh.
>
> **index 0:** left me koi nahi: guna kitna maanoge? Right: 3 x 4 = 12. Jawab 12.
>
> **index 1:** left: 2. Right: 4. Jawab 8.
>
> **index 2:** left: 2 x 3 = 6. Right me koi nahi. Jawab 6.
> Left ka guna chalte-chalte banta: index 1 ka left 2, index 2 ka 2 x 3. Index 1 ka apna 3 kab guna karoge, left likhne se pehle ya baad?
> Right peeche se chalaoge: shuru me guna kitna hona chahiye? Left wala bacha guna saath le gaye to index 2 ka right kitna aata?
>
> **Dekha?** Har index pe ek hi sawaal: left ka guna kitna, right ka kitna, phir dono ka guna.
> Dono chalte-chalte kaise banaoge, kitne loop, kis disha me?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> pehle `prod *= nums[i]`, phir `left[i] = prod` · right pass se pehle `prod = 1` nahi (left ka bacha saath)
>
> </details>

<details><summary>O(1) extra (follow-up) (dry run ke baad khol)</summary>

> [!IMPORTANT]
> O(1) extra (follow-up): left ko seedha ans me likho, right-pass me ans[i] *= prod (alag right[] nahi)

</details>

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

---

#### ── AKELA SAWAAL (koi parivaar nahi, har ek ki apni alag trick) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: seedha running sum.**
> Saancha (tera hi code):
> ```
> altitude   int sum = 0;   int maxi = 0;          (shuru ki 0 bhi gino)
>            sum += gain[i];   maxi = max(maxi, sum);
> ```



████████████████████████████████

### ▸ HIGHEST ALTITUDE (LC-1732)

**SAWAAL** Ek cyclist 0 altitude se shuru karta hai. gain[i] batata hai ki agle point tak altitude kitni badhi ya ghati. Raste me sabse unchi altitude kitni thi, wo lautao.

- **e.g.** `[-5,1,5,0,-7] -> 1`
- **kyun:** altitude 0, -5, -4, 1, 1, -6 -> max 1
- **aur e.g.** `[-4,-3,-2,-1,4,3,2] -> 0` · `[1,2] -> 3`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye gain ka array bana (har number = agle point tak altitude kitni badhi (+) ya ghati (-)):
>
> ```
> index:  0   1
> gain : -2  -3
> ```
>
> **Sawaal:** cyclist altitude 0 se shuru karta. Har point pe altitude = pichhli altitude + gain. Raste me sabse unchi altitude kitni thi?
> Jawab 0 hona chahiye: shuru wala point hi sabse uncha.
>
> **Chal, saath chalte hain.** Har point ki altitude likhta ja.
>
> **shuru:** altitude 0.
>
> **index 0:** gain -2. Altitude -2.
>
> **index 1:** gain -3. Altitude -5.
> Sabse unchi kaunsi thi? Shuru wala 0 gina? Sabse unchi ko tu kis number se shuru karta, INT_MIN se? Tab jawab kya aata?
>
> **Dekha?** Har index pe altitude = pichhli + gain: ye kaunsa chalta hua jod hai?
> Sabse unchi wali ginti me shuru ka point kaise aayega?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: PREFIX + MAP (ginti)  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Subarray Sums Divisible by K -> Count Subarrays with XOR.**
> (03 HASHING ke Subarray Sum = K ka hi saancha, bas KEY badli)
> Saancha (tera hi code):
> ```
> div by k   mp[0] = 1;   sum += it;   int rem = ((sum) % k + k) % k;   count += mp[rem];
>            mp[rem]++;
> xor        mp[0] = 1;   xorr ^= it;   count += mp[xorr ^ k];   mp[xorr]++;
>            <- upar wala, + ki jagah ^
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".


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
> **Arpan bhai, copy nikaal.** Ye array bana, k = 3:
>
> ```
> index:  0   1  2
> nums :  2  -3  1
> ```
>
> **Sawaal:** kitne lagaataar subarray hain jinka jod k se POORA kat jaaye (jod % k == 0; jod 0 bhi chalega). Number minus bhi ho sakte. Jawab = ginti.
> Jawab 2 hona chahiye: `[-3]` (index 1) aur `[2, -3, 1]` (index 0-2, jod 0).
>
> **MATHS (pattern nahi, pehle se pata):** bacha hamesha 0 se k-1: `(x % k + k) % k`.
> C++ me `-1 % 3` = -1 deta; fix se `(-1 + 3) % 3` = 2 (-1 aur 2, dono 3 ke guna se utne hi door).
>
> **Chal, saath chalte hain.** Shuru se jod likhta ja, aur har jod ka 3 wala bacha (MATHS wala).
>
> **index 0:** jod 2, bacha 2. Abhi koi subarray nahi kata.
>
> **index 1:** jod -1, bacha 2. Arre, `[-3]` khud 3 se kat-ta hai. Pichhla jod 2 tha, ab -1: farak -3, yahi subarray.
> Dono ke bache dekh: kya dikha?
>
> **index 2:** jod 0, bacha 0. Poora `[2, -3, 1]` kat-ta hai, shuru se, peeche kuch nahi chhoda.
> Is bache 0 jaisa bacha peeche kab tha?
>
> **Dekha?** Har index pe ek hi sawaal: abhi ke bache jaisa bacha peeche kitni baar aaya.
> Aisa kaunsa DS jo "bacha" aur "wo kitni baar aaya" dono rakh le? Index 2 wala shuru ka 0 bhi us DS me kaise aayega?
> Aur bacha seedha `sum % k` se nikaala to index 1 pe C++ kya deta, index 0 ke 2 se milta?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `mp[0] = 1` nahi daala · `rem = sum % k` (minus sum pe minus bacha)
>
> </details>

<details><summary>PREFIX kyun, single A[i] nahi (dry run ke baad khol)</summary>

> [!IMPORTANT]
> PREFIX kyun, single A[i] nahi: subarray CONTIGUOUS range -> do prefix ka farak = wahi subarray

</details>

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
> **Arpan bhai, copy nikaal.** Ye array bana, k = 6:
>
> ```
> index:  0  1  2
> nums :  4  2  6
> ```
>
> **Sawaal:** kitne lagaataar subarray hain jinke saare numbers ka XOR theek k ho. Jawab = ginti.
> Jawab 2 hona chahiye: `[4, 2]` (index 0-1) aur `[6]` (index 2).
>
> **MATHS (pattern nahi, pehle se pata):** `x ^ x = 0`, aur `a ^ b = k` ho to `a = b ^ k`.
> 4 ^ 2 = 6 -> 4 = 2 ^ 6.
>
> **Chal, saath chalte hain.** Shuru se XOR likhta ja.
>
> **index 0:** XOR 4. Abhi koi subarray k nahi bana.
>
> **index 1:** XOR 4 ^ 2 = 6. Arre, 6 = k! Subarray `[4, 2]` mil gaya.
> Ye shuru se poora hai, yaani peeche kuch nahi hataya: peeche ka XOR **0** tha, tabhi poora 6 bana.
>
> **index 2:** XOR 6 ^ 6 = 0. Ab `[6]` ka XOR bhi k hai.
> Abhi ke 0 me se peeche ka kaunsa XOR hatao (MATHS wala) ki 6 bache? Wo pehle kabhi aaya tha? Kis index pe?
>
> **Dekha?** Har index pe ek hi sawaal: abhi ke XOR me se peeche ka kaunsa XOR hatao ki k bache, aur wo peeche kitni baar aaya.
> Count nikaalna hai, to aisa kaunsa DS jo "XOR" aur "wo kitni baar aaya" dono rakh le?
> Index 1 wala **0** bhi us DS me kaise aayega? Aur abhi wala XOR DS me PEHLE daal ke dhoondha to `[5]`, k = 0 pe kya milta?
>
> **Ab code likh, neeche wale code se mila.**

<details><summary>x ^ x = 0 (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **x ^ x = 0** (same number khud se XOR = gayab)
>
> (shuru se j tak XOR) ^ (shuru se i tak XOR) = beech ka XOR (common hissa kat gaya) -> idx 3 tak 4^2^2^6 = 2, idx 0 tak 4 -> 2 ^ 4 = 6 = [2,2,6]
>
> beech wala = k chahiye -> pichhla XOR = abhi ka XOR ^ k -> map me dekho kitni baar aaya -> idx 3 pe xorr = 2 -> 2 ^ 6 = 4 -> 4 pehle 2 baar (idx 0, idx 2) -> count += 2 ([2,2,6], [6])

</details>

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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: PREFIX + MAP (ginti)  ────────────</b></p>

<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): COUNT SUBARRAYS WITH MAX == K, lastWall aur lastK ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: K se bada = deewar (lastWall), K mila to lastK; lastK deewar ke baad ho to count += lastK - lastWall.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> max == K    if (arr[i] > K) lastWall = i;   if (arr[i] == K) lastK = i;
>             if (lastK > lastWall) count += lastK - lastWall;
> ```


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
> **Arpan bhai, copy nikaal.** Ye array bana, K = 3:
>
> ```
> index:  0  1  2  3
> arr  :  2  3  4  3
> ```
>
> **Sawaal:** kitne lagaataar subarray hain jinka sabse BADA number theek K ho (na zyada, na kam). Jawab = ginti.
> Jawab 3 hona chahiye: `[2, 3]` (index 0-1), `[3]` (index 1), `[3]` (index 3).
>
> **Chal, saath chalte hain.** Har index pe dekh: yahan KHATAM hone wale kaun se subarray hain jinka max theek 3 hai.
>
> **index 0:** 2. `[2]` ka max 2. Kuch nahi.
>
> **index 1:** 3. `[3]`, `[2, 3]`: dono ka max 3. 2 mile.
>
> **index 2:** 4. 4 > 3: jis subarray me 4 aaya, uska max 3 reh hi nahi sakta. Kuch nahi. Ye DEEWAR hai.
>
> **index 3:** 3. `[3]` theek. `[4, 3]` nahi, `[3, 4, 3]` nahi, `[2, 3, 4, 3]` nahi. 1 mila.
> Index 1 pe shuru 0 ya 1 se ho sakta tha, index 3 pe sirf 3 se. Shuru kis cheez pe ruka, aur kahan tak gaya? Ye ginti kin do cheezon se niklegi? Unka number yaad rakhoge ya index?
>
> **Dekha?** Har index pe ek hi sawaal: yahan khatam hone wale kitne subarray deewar ke paar nahi gaye aur 3 tak pahunche.
> Index 2 pe deewar abhi aayi, aakhri 3 uske pehle: dono ko seedha ghataya to kya juda? Jodne se pehle kya dekhna? Kram kya: pehle jodna, ya pehle yaad rakhna?
> Array 1 lakh lamba, saare number K: ginti kitni badi, `int` me aayegi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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

<br>


#### ── AKELA SAWAAL (koi parivaar nahi): CORPORATE FLIGHT BOOKINGS, diff array + running sum ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: start pe += count, end + 1 pe -= count, phir running sum hi har din ka jawab.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> flights     diff[start] += count;   diff[end + 1] -= count;
>             cummSum += diff[i];   ans.push_back(cummSum);
> ```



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
> **Arpan bhai, copy nikaal.** n = 3 flights (1, 2, 3), bookings: `[[1, 2, 10], [2, 3, 5]]`
>
> ```
> flight :  1   2   3
> ```
>
> **Sawaal:** har booking [first, last, seats] = flight first se last tak (DONO shamil) har flight me itni seats book. Saari bookings ke baad har flight ki kul seats ka array.
> Jawab `[10, 15, 5]` hona chahiye: flight 1 me 10, flight 2 me 10 + 5, flight 3 me 5.
>
> **Chal, saath chalte hain.** Har booking pe poori range mat bhar: sirf nishaan laga ki asar kahan shuru hua, kahan khatam. Phir flight 1 se chalta jod.
>
> **booking [1, 2, 10]:** flight 1 pe +10. Asar flight 2 tak.
>
> **booking [2, 3, 5]:** flight 2 pe +5. Asar flight 3 tak.
>
> **chalta jod:** flight 1: 10. Flight 2: 10 + 5 = 15. Flight 3: pehli booking ka 10 abhi bhi jod me baitha hai.
> Wo 10 flight 3 me tha? Pehli booking ka minus kis flight pe lagana tha, 2 pe ya 3 pe? Doosri booking ka minus kahan gaya?
>
> **Dekha?** Har booking pe ek hi sawaal: asar kahan shuru, kahan khatam, aur minus theek kis flight pe.
> Nishaan kis cheez me rakhoge, aur wo kitni badi ho ki aakhri flight ki booking ka minus bhi samaye?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `vector<int> diff(n + 1)` (end + 1 pe crash) · `diff[end] -= count` (aakhri flight chhooti)
>
> </details>

<details><summary>KAB: har range pe ADD (dry run ke baad khol)</summary>

> [!IMPORTANT]
> KAB: har RANGE pe kuch ADD karo, 20,000 range. seedha = O(range x length), chahiye O(n + ranges)

</details>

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

<details><summary>SWEEP-LINE se rishta (note) (dry run ke baad khol)</summary>

**★★ SWEEP-LINE se RISHTA** (Arpan ne khud jod diya — "dono same hain, bas do farak"): code ke neeche comment me.

</details>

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


