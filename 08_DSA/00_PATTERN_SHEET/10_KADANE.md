## PATTERN 10 — KADANE (running value + max update)


> [!IMPORTANT]
> **BROAD IDEA:** ek value AAGE carry karo (min/sum), har step MAX update. single pass, O(1) space.
>
> **KAB:** subarray ka MAX sum / product · stock ka ek baar kharido-becho

### Circular ka edge

**★ MILTE-JULTE (max sum vs count sum == K):** 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE C dekh.



████████████████████████████████

### ▸ BUY/SELL STOCK (LC-121)

**SAWAAL** prices[i] din i ka share ka daam hai. Ek din kharido aur uske baad ke kisi din becho. Sabse zyada kitna munafa ho sakta hai, wo lautao. Munafa na ho to 0.

- **e.g.** `[7,1,5,3,6,4] -> 5`
- **kyun:** din 1 pe 1 me kharida, din 4 pe 6 me becha = 5; pehle-chhota baad-bada ka isse bada farak nahi
- **aur e.g.** `[7,6,4,3,1] -> 0` · `[2,4,1] -> 2` · `[1,2] -> 1`

```
din:   0   1   2   3   4   5
daam:  7   1   5   3   6   4
           ^           ^
        kharido      becho      -> 6 - 1 = 5
7 sabse mehenga par din 0 pe, kharidne se PEHLE -> wahan bech hi nahi sakte
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. prices = [3,8,1,5] ki line bana (din 0-3). har din becho to kis din khareeda hona chahiye tha? har din peeche poora na dekhna pade, iske liye chalte-chalte kya yaad rakhoge? uski line bana, aur "ans" ki line
> 2. jo yaad rakh rahe aur ans, shuru me kya likhoge? soch: din 0 ka daam pehla wala ban sake, aur ans kisi bhi munafe se chhota ho
> 3. har din do kaam: jo yaad rakha use update karna, aur "aaj becha to kitna" nikaal ke ans se milaana. din 0 pe dono kram me likh ke dekh: kis kram me munafa ek ajeeb bada minus aata?
> 4. jo kram theek laga, usse din 1, 2, 3 ke khaane bhar
> 5. din 1 (daam 8) ke munafe me kaunsa sasta gina, aur wo din 1 tak ka hi hai? dekh
> 6. aakhri ans likh; [5,3] pe bhi chala: munafa na ho to kya lautana chahiye, aur tera ans kya bola? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: diff pehle, `minSoFar` update baad
>   **Copy pe:** [7,1,5] pe pehle diff, baad me min karke chalao: din 0 pe minSoFar abhi INT_MAX, to diff = 7 - INT_MAX = ? ye kis din kharida, kis din becha? ab ulta kram karke din 0 ka diff dekh, kaunsa kram sasta-pehle-bechna-baad wala hai?
> - Pehle likha tha: `minSoFar = 0`
>   **Copy pe:** [7,1,5] pe minSoFar = 0 se chalao: min(0, 7), min(0, 1), min(0, 5) likho. neeche wali line me 0 ke alawa kabhi kuch aaya? jawab kya nikla, aur 0 rupaye ka daam kis din tha, dekh
> - Pehle likha tha: seedha `return ans`
>   **Copy pe:** [5,3] (girta daam) pe diff-pehle wala kram chalao: din 1 pe 3 - 5 = ?, ans kya bacha (INT_MIN se shuru tha)? sawaal "munafa na ho to" kya lautane ko kehta, aur tera ans wahi hai? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - diff pehle, `minSoFar` update baad  ->  **Sahi:** min update PEHLE, diff BAAD  **Kyun:** becho kharidne ke BAAD hi; ulta kiya to diff minus / aaj ka daam khud se.
> - `minSoFar = 0`  ->  **Sahi:** `minSoFar = INT_MAX`  **Kyun:** pehla din hi sasta ban jaaye; 0 se min kabhi update nahi hota.
> - seedha `return ans`  ->  **Sahi:** `return ans < 0 ? 0 : ans`  **Kyun:** munafa na ho to 0 chahiye.
>
> </details>

**CODE**
```cpp
int maxProfit(vector<int> &prices) {        // aaj becho = aaj ka daam MINUS ab tak ka sasta
    int ans = INT_MIN;
    int minSoFar = INT_MAX;                 // INT_MAX: pehla din hi sasta ban jaaye
    for (int i = 0; i < prices.size(); i++) {
        minSoFar = min(minSoFar, prices[i]);        // ★ min PEHLE: diff minus nahi, sell buy ke BAAD
        ans = max(ans, prices[i] - minSoFar);
    }
    return ans < 0 ? 0 : ans;
}
// brute = saare pair (i<j), O(n^2). REDUNDANCY = har sell-din pe peeche ka sasta baar-baar
//   scan -> us min ko VARIABLE me CACHE -> O(n) (redundancy -> cache = running min)
```

**Milte-julte (mann ho to):** LC-122 Best Time to Buy and Sell Stock II · LC-2016 Maximum Difference Between Increasing Elements



████████████████████████████████

### ▸ MAX SUBARRAY SUM (LC-53)

**SAWAAL** Ek array diya hai. Lagaatar numbers ka aisa subarray (kam se kam ek number) chuno jiska jod sabse bada ho, aur wo jod lautao.

- **e.g.** `[-2,1,-3,4,-1,2,1,-5,4] -> 6`
- **kyun:** [4,-1,2,1] = 6; pehle ke -2,1,-3 ka jod negative, unhe saath lena sum ghatata
- **aur e.g.** `[1] -> 1` · `[5,4,-1,7,8] -> 23` · `[-3,-1,-2] -> -1`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [2,-3,4] ki line bana, neeche do khaali line "sum" aur "maxSum"
> 2. sum aur maxSum shuru me kya likhoge? [-1] jaise array pe bhi sahi aaye, aisa kya?
> 3. har number pe teen kaam: sum me jodna, maxSum ko sum se milaana, sum minus ho to us bojh ka kuch karna. abhi koi bhi kram chun ke 2, -3, 4 ke khaane bhar
> 4. -3 ke baad sum minus hua: use 4 ke saath le jaata to kya milta, chhod ke kya mila? bojh ka kya karna chahiye tha?
> 5. ab [-1] pe chala, "maxSum milaana" aur "bojh chhodna" dono kram me: kis kram me maxSum -1 aaya, kis me nahi? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `sum < 0` reset pehle, max baad
>   **Copy pe:** [-1] pe pehle `sum < 0` reset karo, phir maxSum = max(maxSum, sum): maxSum me kya gaya? [-1] me subarray kaun-kaun se ban sakte, unka jod kya? dono milao, dekh
> - Pehle likha tha: `maxSum = 0`
>   **Copy pe:** [-1] pe maxSum = 0 se chalao: max(0, -1) kya bacha? kya 0 kisi subarray ka jod hai, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `sum < 0` reset pehle, max baad  ->  **Sahi:** `maxSum = max(maxSum, sum)` PEHLE, reset BAAD  **Kyun:** reset pehle kiya to all-negative me 0 max me chala jaata.
> - `maxSum = 0`  ->  **Sahi:** `maxSum = INT_MIN`  **Kyun:** all-negative `[-1]` pe 0 aata, sahi -1.
>
> </details>

**CODE**
```cpp
int maxSubArray(vector<int> &nums) {        // running sum NEGATIVE = bojh -> sum = 0
    int maxSum = INT_MIN;                   // ★ INT_MIN: all-negative [-1] bhi pakde
    int sum = 0;                            // 0 se: abhi tak kuch joda nahi
    for (auto &it : nums) {
        sum += it;
        maxSum = max(maxSum, sum);          // ★ max PEHLE, reset BAAD: warna all-negative [-1] pe 0 aata
        if (sum < 0)
            sum = 0;
    }
    return maxSum;
}
```

**Milte-julte (mann ho to):** LC-1186 Maximum Subarray Sum with One Deletion



████████████████████████████████

#### ── FAMILY: flip ho to MIN bhi + 3 candidate + FREEZE (temp) · 53 sum · 152 product · 1749 abs ──

### ▸ MAX PRODUCT SUBARRAY (LC-152)

**SAWAAL** Ek array diya hai. Lagaatar numbers ka aisa subarray chuno jiska guna sabse bada ho, aur wo guna lautao. Minus numbers bhi ho sakte hain.

- **e.g.** `[-2,3,-4] -> 24`
- **kyun:** -2 x 3 = -6 (sabse chhota), phir x -4 = 24; neg x neg = bada, isliye min bhi saath rakhna
- **aur e.g.** `[2,3,-2,4] -> 6` · `[-2,0,-1] -> 0` · `[-1,-2,-3] -> 6`

### shuruaat + purani galti (24-Sep theek kiya)

```
★ SHURUAAT (24-Sep theek kiya):  maxi = 1, mini = 1, ans = INT_MIN, loop i = 0 se
ans INT_MIN kyun: 0 se [-2] pe 0 aata, sahi -2
pehle maxi=mini=nums[0], ans=0, loop 1 se tha -> nums[0] AKELA kabhi ans me nahi gaya
-> [4,-3] pe 0 aata (sahi 4). niyam: loop 1 se ho to ans bhi nums[0] se; loop 0 se to 1 / INT_MIN se.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX SUBARRAY ka bhai.
- Max subarray me jod minus hua to use bojh maan ke chhod diya tha. Guna me minus wale ko chhod doge to aage kya kho sakte ho?
- copy pe [-2,3,-4] chala: -4 aane se pehle sabse chhota guna kya tha, aur -4 se guna karke wo kya bana?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [-2,3,-4] ki line bana, neeche teen khaali line "maxi", "mini", "ans"
> 2. maxi, mini, ans shuru me kya likhoge? -2 akela bhi umeedwar bane aur [-2] pe ans -2 aaye, aisa kya? loop kis index se?
> 3. -2 pe soch: guna yahan kaise khatam ho sakta, akela -2, ya pichhle bade ke saath, ya pichhle chhote ke saath? teeno nikaal ke likh
> 4. teeno me se bada maxi me, chhota mini me jaana hai. pehle maxi khaana bhar diya to mini ke umeedwar kis maxi se banenge? aisa kya karoge ki dono khaane purane maxi se banein?
> 5. 3 aur -4 pe yahi; -4 pe maxi pehle bhar ke mini nikaal, aur purane maxi se bhi: dono milao, kaunsa sahi?
> 6. ans kis khaane se, kab badalta? aakhri ans likh; [4,-3] pe bhi chala: 4 akela kab ans me gaya? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `maxi` pehle update, phir `mini` naye `maxi` se
>   **Copy pe:** [-2,3,-4] me -4 pe pehle maxi = 24 likh do, phir mini usi naye maxi se banao: mini kya aaya? purane maxi (3) se banta to kya aata? dono likh ke milao, mini ko kaunsa maxi chahiye tha?
> - Pehle likha tha: `maxi = mini = nums[0]`, `ans = 0`, loop 1 se
>   **Copy pe:** [4,-3] pe maxi = mini = 4, ans = 0, loop 1 se chalao: ans kya nikla? akela [4] kab ans me gaya? aur [-2] pe ans = 0 se kya aata? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `maxi` pehle update, phir `mini` naye `maxi` se  ->  **Sahi:** naya max `temp` me FREEZE, `mini` purane `maxi` se, phir `maxi = temp`  **Kyun:** `mini` ko PURANA `maxi` chahiye; `maxi` pehle badla to wo candidate kho jaata.
> - `maxi = mini = nums[0]`, `ans = 0`, loop 1 se  ->  **Sahi:** `maxi = mini = 1`, `ans = INT_MIN`, loop 0 se  **Kyun:** `nums[0]` akela kabhi ans me nahi gaya, `[4,-3]` pe 0 aata (sahi 4); `ans = 0` se `[-2]` pe 0, sahi -2.
>
> </details>

**CODE**
```cpp
int maxProduct(vector<int> &nums) {         // neg*neg = BADA -> MIN bhi track (chhota kal sabse bada)
    int mini = 1;                           // SHURUAAT: mini = maxi = 1, ans = INT_MIN, loop 0 se
    int maxi = 1;                           //   (loop 1 se ho to ans bhi nums[0] se; warna [4,-3] pe 0)
    int ans = INT_MIN;                      // INT_MIN: 0 se [-2] pe 0 aata, sahi -2
    for (int i = 0; i < nums.size(); i++) {
        int temp = max({nums[i], mini * nums[i], maxi * nums[i]});   // ★ 3 candidate, temp me:
        mini = min({nums[i], mini * nums[i], maxi * nums[i]});       // FREEZE: min purane max se
        maxi = temp;                        // ★ max min ke BAAD
                                            //   e.g. [-3,-3,-3]  (sahi jawab 9):
                                            //     i=0 (-3): temp -3, mini -3, maxi -3
                                            //     i=1 (-3): temp = max(-3, 9, 9) = 9, mini = min(-3, 9, 9) = -3, maxi 9
                                            //     i=2 (-3): temp = max(-3, 9, -27) = 9, mini -27, maxi 9 -> ans 9
                                            //     temp na ho: i=1 pe maxi 9 PEHLE badla -> mini = min(-3, 9, 9 * -3) = -27 (jhootha)
                                            //     -> i=2 pe maxi = -27 * -3 = 81 (GALAT)
        ans = max(ans, maxi);
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-1567 Maximum Length of Subarray With Positive Product



████████████████████████████████

### ▸ MAX ABSOLUTE SUM (LC-1749)

**SAWAAL** Ek array diya hai. Kisi bhi lagaatar subarray ka jod lo aur uska absolute value (minus hata ke) dekho. Sabse bada absolute jod lautao.

- **e.g.** `[2,-5,1,-4,3,-2] -> 8`
- **kyun:** [-5,1,-4] = -8, |-8| = 8; sabse bada positive tukda sirf 3, to bada-negative jeeta
- **aur e.g.** `[1,-3,2,3,-4] -> 5` · `[3,-1,-1] -> 3`

### shuruaat + purani galti (24-Sep theek kiya)

```
★ SHURUAAT (24-Sep theek kiya): maxi = 0, mini = 0, ans = 0, loop i = 0 se · n==1 -> return abs(nums[0])
0 se theek kyun: + me 0 kuch nahi jodta, abs kabhi minus nahi
pehle maxi=mini=nums[0], ans=0, loop 1 se -> nums[0] akela chhoot jaata ([9,-6] pe 6, sahi 9);
aur n==1 pe abs nahi tha ([-7] pe -7, sahi 7).
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX PRODUCT ka bhai.
- Max product me har kadam pe bada aur chhota dono rakhe the. Yahan guna ki jagah jod, aur jawab |jod|: bada aur chhota dono ab bhi chahiye?
- copy pe [2,-5,1,-4] chala: sabse bada jod kitna, sabse chhota jod kitna? |jod| kis se bada aaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [1,-3] ki line bana, neeche teen khaali line "maxi", "mini", "ans"
> 2. maxi, mini, ans shuru me kya likhoge? jod me aisa kya jo kuch na bigaade? loop kis index se? [9,-6] pe bhi soch, 9 akela ginna chahiye
> 3. 1 pe soch: jod yahan kaise khatam ho sakta, akela, pichhle bade ke saath, pichhle chhote ke saath? teeno nikaal; bada maxi me, chhota mini me (max product me purana maxi kaise bachaya tha?)
> 4. -3 pe yahi: maxi aur mini dono likh, dono ka minus hata ke number bhi likh
> 5. sawaal sabse bada |jod| maangta: ans ke liye kis khaane (ya khaanon) ko dekhoge? -3 pe kaunsa jeeta? likh
> 6. [-7] (akela) pe kya lautaoge, sawaal minus ke baare me kya kehta? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: sirf `abs(maxi)`
>   **Copy pe:** [1,-3] pe har step sirf abs(maxi) ans me dalo: ans kya bana? chhote khaane me kya pada tha, uska minus hata ke kitna? dekh
> - Pehle likha tha: `maxi = mini = nums[0]`, `ans = 0`, loop 1 se
>   **Copy pe:** [9,-6] pe maxi = mini = 9, ans = 0, loop 1 se chalao: ans kya nikla? akela 9 kab gina gaya, dekh
> - Pehle likha tha: `n == 1` pe seedha `nums[0]`
>   **Copy pe:** [-7] pe seedha nums[0] lautao: kya aaya? sawaal minus hata ke kya maangta, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - sirf `abs(maxi)`  ->  **Sahi:** `max(abs(mini), abs(maxi))`  **Kyun:** jawab min-sum (bada negative) se bhi aa sakta.
> - `maxi = mini = nums[0]`, `ans = 0`, loop 1 se  ->  **Sahi:** `maxi = mini = ans = 0`, loop 0 se  **Kyun:** `nums[0]` akela chhoot jaata (`[9,-6]` pe 6, sahi 9).
> - `n == 1` pe seedha `nums[0]`  ->  **Sahi:** `return abs(nums[0])`  **Kyun:** `[-7]` pe -7 aata, sahi 7.
>
> </details>

**CODE**
```cpp
int maxAbsoluteSum(vector<int> &nums) {     // = MAX PRODUCT skeleton, 2 tweak: * -> +, ans me ABS
    int n = nums.size();
    if (n == 1)
        return abs(nums[0]);                // n==1 pe abs ([-7] -> 7)
    int mini = 0;                           // SHURUAAT: 0, 0, 0, loop 0 se: + me 0 kuch nahi jodta, abs
    int maxi = 0;                           //   kabhi minus nahi (loop 1 se tha to [9,-6] pe 6, sahi 9)
    int ans = 0;
    for (int i = 0; i < n; i++) {
        int temp = max({nums[i], mini + nums[i], maxi + nums[i]});
        mini = min({nums[i], mini + nums[i], maxi + nums[i]});       // temp FREEZE, product jaisa
        maxi = temp;
        ans = max(ans, max(abs(mini), abs(maxi)));   // ★ answer minSum se bhi aa sakta -> abs dono
    }
    return ans;                             // [2,-5,1,-4,3,-2] -> [-5,1,-4] = -8 -> 8
}
```

---

── (STANDALONE — apni alag trick) ──



████████████████████████████████

### ▸ MAX SUM CIRCULAR SUBARRAY (LC-918)

**SAWAAL** Ek gol (circular) array diya hai, matlab end ke baad shuru wala number aata hai. Lagaatar numbers ka sabse bada jod lautao (gol ghoom ke bhi le sakte ho, khaali nahi chalega).

- **e.g.** `[5,-3,5] -> 10`
- **kyun:** wrap: last 5 + first 5 = 10; total 7 - min-subarray (-3) = 10
- **aur e.g.** `[1,-2,3,-2] -> 3` · `[-3,-2,-3] -> -2` · `[3,-1,2,-1] -> 4`

```
5  -3   5  | 5  -3   5     (gol: aakhri 5 ke baad phir pehla 5)
       [5  | 5]            -> 5 + 5 = 10, lagaatar hai, beech ka -3 chhoot gaya
bina ghoome sabse bada 5 + (-3) + 5 = 7 hi tha, isliye ghoom ke 10
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke MAX SUBARRAY ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [5,-3,5] (jawab 10). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, Kadane DO baar:** ek max ke liye, ek min ke liye. Min me bhi wahi formula, `sum = min(sum + x, x)`, shuru `nums[0]` se (prefix se NAHI). Ghoom ke wala = total - minSum. maxSum > 0 ho to dono me bada, warna maxSum.
>
> **Jaal:** [-2,-1] pe total - minSum = 0 aaya: us tukde me kitne number bache? ghoom ke wala jawab kab bekaar? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: all-negative pe bhi `max(maxK, total - minK)`
>   **Copy pe:** [-2,-1] pe totalSum, minSum, maxSum likho: total - minSum kitna aaya? wo kis tukde ka jod hai, usme kitne number bache? khaali tukda chalega kya, dekh
> - Pehle likha tha: `[5,-3,5]` pe maxK = 10 socha (-3 skip)
>   **Copy pe:** [5,-3,5] pe maxKadaneK ek-ek step chalao (sum, maxSum likho): kya -3 kabhi chhoot paaya? maxSum asal me kitna aaya, aur 10 phir kahan se aata? dekh
> - Pehle likha tha: minK prefix-sum se
>   **Copy pe:** maxKadaneK ke bagal me minKadaneK likho aur [5,-3,5] pe dono chalao: dono me farak kya hai, sirf max / min ka? minSum me -3 aaya? to min tukda dhoondhne ke liye naya tareeka chahiye tha kya, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - all-negative pe bhi `max(maxK, total - minK)`  ->  **Sahi:** `maxK < 0` to sirf `maxK` return  **Kyun:** min-subarray = poora array, `total - minK = 0` (EMPTY), aur empty subarray allowed nahi.
> - `[5,-3,5]` pe maxK = 10 socha (-3 skip)  ->  **Sahi:** maxK = 7, minK = -3, total = 7, wrap = 7 - (-3) = 10  **Kyun:** seedhe Kadane me -3 skip nahi hota (5,-3,5 contiguous); 10 sirf WRAP se aata.
> - minK prefix-sum se  ->  **Sahi:** Kadane-MIN: `cur = min(nums[i], cur + nums[i]); minK = min(minK, cur)`  **Kyun:** min subarray bhi Kadane hi hai, bas max ki jagah min.
>
> </details>

**CODE**
```cpp
int maxKadaneK(vector<int> &nums) {
    int sum = nums[0];                      // init sum = maxSum = nums[0], loop 1 se (ya 0 + INT_MIN)
    int maxSum = nums[0];
    for (int i = 1; i < nums.size(); i++) {
        sum = max(sum + nums[i], nums[i]);
                                            //   e.g. [-3,4,-1,2]  (sahi jawab 5):
                                            //     shuru: sum -3, maxSum -3
                                            //     i=1 (4): max(-3 + 4 = 1, 4) = 4 -> naya shuru, maxSum 4
                                            //     i=2 (-1): max(3, -1) = 3 · i=3 (2): max(5, 2) = 5 -> maxSum 5
                                            //     sirf sum + nums[i]: sum 1, 0, 2 -> maxSum 2 (GALAT)
        maxSum = max(maxSum, sum);
    }
    return maxSum;
}

int minKadaneK(vector<int> &nums) {         // Kadane ka MIN version (prefix-sum se NAHI)
    int sum = nums[0];                      // init nums[0], loop 1 se (ya 0 + INT_MAX)
    int minSum = nums[0];
    for (int i = 1; i < nums.size(); i++) {
        sum = min(sum + nums[i], nums[i]);
        minSum = min(minSum, sum);
    }
    return minSum;
}

int maxSubarraySumCircular(vector<int> &nums) {
    int totalSum = 0;
    for (int i = 0; i < nums.size(); i++)
        totalSum += nums[i];
    int maxSum = maxKadaneK(nums);
    int minSum = minKadaneK(nums);
    int circularSum = totalSum - minSum;    // ★ wrap = poora - sabse bura (min) beech ka chunk
    if (maxSum > 0)
        return max(circularSum, maxSum);    // normal: dono me bada. [5,-3,5]: 7, 7-(-3)=10 -> 10
    return maxSum;                          // ★ sab non-positive: total-min = 0 = EMPTY, galat
                                            //   e.g. [-3,-2,-3]  (sahi jawab -2):
                                            //     totalSum -8, maxSum -2, minSum -8
                                            //     circularSum = -8 - (-8) = 0 (= poora hata diya, khaali)
                                            //     maxSum > 0? nahi -> return maxSum = -2
                                            //     ye check na ho: max(0, -2) = 0 (GALAT, khaali subarray chalta nahi)
}
// house robber II jaisa "circular twist", par mechanism alag (HR-II = pehla / aakhri chhodo)
```

**Milte-julte (mann ho to):** LC-1191 K-Concatenation Maximum Sum



████████████████████████████████

### ▸ 2 MAX-SUM NON-OVERLAPPING SUBARRAYS (Google)

**SAWAAL** Ek array diya hai. Do subarray chuno jo lagaatar hon, khaali na hon, aur ek-doosre ko na chhuein (non-overlapping). Dono ke jod ko milake sabse bada total lautao.

- **e.g.** `[1,2,-7,8,6,-4] -> 17`
- **kyun:** [1,2] = 3 aur [8,6] = 14, beech ka -7 chhoda; 3 + 14 = 17
- **aur e.g.** `[5,-1,5] -> 10` · `[1,1,1] -> 3` · `[-3,-1,-2] -> -3`

**SAAR**
```
nums = [ 1 , 2 , -7 , 8 , 6 , -4 ]      jawab = 17
index    0   1    2   3   4    5

==============================================================
STEP 1: maxEndingAtForLeft            (aage chalo  0 -> n-1)
==============================================================
KYUN: har i pe "jo subarray i pe hi KHATAM ho" uska best sum.
      (kadane, bas har index ka jawab array me rakh lo)

base : ans[0] = nums[0]          loop : i = 1 .. n-1
rule : ans[i] = max( nums[i] , ans[i-1] + nums[i] )
                     akela naya    pichhle me judo

  i=0   ans[0] = nums[0] = 1
  i=1   ans[0]=1  --+-->  1 + 2  = 3   vs akela 2    -> 3  (juda)
  i=2   ans[1]=3  --+-->  3 + -7 = -4  vs akela -7   -> -4 (juda)
  i=3   ans[2]=-4 --+-->  -4 + 8 = 4   vs akela 8    -> 8  (naya shuru)
  i=4   ans[3]=8  --+-->  8 + 6  = 14  vs akela 6    -> 14 (juda)
  i=5   ans[4]=14 --+-->  14 + -4 = 10 vs akela -4   -> 10 (juda)

  ans = [ 1 , 3 , -4 , 8 , 14 , 10 ]
          |___ ye RETURN hua  -->  STEP 2 me 'temp'

==============================================================
STEP 2: bestLeftPrefix                (aage chalo  0 -> n-1)
==============================================================
KYUN: STEP 1 sirf "i pe KHATAM" deta. Hume chahiye "0..i ke
      andar KAHIN bhi" ka best = STEP 1 ka running max.

temp : STEP 1 ka array  [ 1 , 3 , -4 , 8 , 14 , 10 ]
base : ans[0] = temp[0]          loop : i = 1 .. n-1
rule : ans[i] = max( ans[i-1] , temp[i] )
                     pichhla best   aaj ka

  i=0   ans[0] = temp[0] = 1
  i=1   ans[0]=1  vs temp[1]=3    -> 3
  i=2   ans[1]=3  vs temp[2]=-4   -> 3   (pichhla hi bada, wahi chala)
  i=3   ans[2]=3  vs temp[3]=8    -> 8
  i=4   ans[3]=8  vs temp[4]=14   -> 14
  i=5   ans[4]=14 vs temp[5]=10   -> 14

  bestLeft = [ 1 , 3 , 3 , 8 , 14 , 14 ]

==============================================================
STEP 3: maxEndingAtForRight           (peeche chalo  n-1 -> 0)
==============================================================
KYUN: STEP 1 ka ULTA. har i pe "jo subarray i se SHURU ho"
      uska best sum. Right wala hissa isi se banega.

base : ans[n-1] = nums[n-1]      loop : i = n-2 .. 0
rule : ans[i] = max( nums[i] , ans[i+1] + nums[i] )
                     akela naya    AGLE me judo

  i=5   ans[5] = nums[5] = -4
  i=4   ans[5]=-4 --+-->  -4 + 6 = 2   vs akela 6    -> 6  (naya)
  i=3   ans[4]=6  --+-->  6 + 8  = 14  vs akela 8    -> 14 (juda)
  i=2   ans[3]=14 --+-->  14 + -7 = 7  vs akela -7   -> 7  (juda)
  i=1   ans[2]=7  --+-->  7 + 2  = 9   vs akela 2    -> 9  (juda)
  i=0   ans[1]=9  --+-->  9 + 1  = 10  vs akela 1    -> 10 (juda)

  ans = [ 10 , 9 , 7 , 14 , 6 , -4 ]
          |___ ye RETURN hua  -->  STEP 4 me 'temp'

==============================================================
STEP 4: bestRightPrefix               (peeche chalo  n-1 -> 0)
==============================================================
KYUN: STEP 3 sirf "i se SHURU" deta. Hume chahiye "i..n-1 ke
      andar KAHIN bhi" ka best = STEP 3 ka running max, peeche se.

temp : STEP 3 ka array  [ 10 , 9 , 7 , 14 , 6 , -4 ]
base : ans[n-1] = temp[n-1]      loop : i = n-2 .. 0
rule : ans[i] = max( ans[i+1] , temp[i] )
                     agla best      aaj ka

  i=5   ans[5] = temp[5] = -4
  i=4   ans[5]=-4 vs temp[4]=6    -> 6
  i=3   ans[4]=6  vs temp[3]=14   -> 14
  i=2   ans[3]=14 vs temp[2]=7    -> 14
  i=1   ans[2]=14 vs temp[1]=9    -> 14
  i=0   ans[1]=14 vs temp[0]=10   -> 14

  bestRight = [ 14 , 14 , 14 , 14 , 6 , -4 ]

==============================================================
STEP 5: maxTwoNonOverlap   (DEEWAR / WALL)
==============================================================
KYUN: har i pe deewar: left = 0..i ka best, right = i+1..n-1
      ka best. i+1 isliye ki koi index dono me na aaye.

ans = INT_MIN      loop : i = 0 .. n-2    (i < n - 1)
rule : ans = max( ans , bestLeft[i] + bestRight[i+1] )

  ★ loop n-2 tak: andar bestRight[i+1] padhna hai,
    i = n-1 gaya to i+1 = n = array ke bahar.

            bestLeft:  1    3    3    8   14   14
                       |    |    |    |    |
                       |    \    \    \    \
                       |     \    \    \    \
           bestRight: 14   14   14   14    6   -4
                       (i ke saath i+1 wala, tirchha)

  i=0   bestLeft[0]=1  + bestRight[1]=14  = 15
  i=1   bestLeft[1]=3  + bestRight[2]=14  = 17   <-- MAX
  i=2   bestLeft[2]=3  + bestRight[3]=14  = 17
  i=3   bestLeft[3]=8  + bestRight[4]=6   = 14
  i=4   bestLeft[4]=14 + bestRight[5]=-4  = 10

  jawab = 17   ([1,2] = 3  +  [8,6] = 14)
```

### overlap dekh (index 3)

```
     val       : [  1   2  -7   8   6  -4 ]
     bestLeft  : [  1   3   3  (8) 14  14 ]   (0..i)          <- aage
     bestRight : [ 14  14  14 (14)  6  -4 ]   (i..n-1)        <- peeche, isliye bestRight[i+1] lo
     overlap dekh: index 3 pe bestLeft ka 8 AUR bestRight ka 14 -- dono me index 3 COMMON = do baar count (jhootha).
     isliye: left = [0..i], right = [i+1..n-1] -> ek AAGE shift -> index 3 dono me nahi. (ya left [0..i-1], right [i..n-1])
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX SUBARRAY ka bhai.
- Max subarray me ek hi tukda chahiye tha. Yahan do tukde jo ek-doosre ko na chhuein: beech me deewar kahan-kahan khadi ho sakti hai?
- copy pe [1,2,-7,8,6,-4] me deewar idx 1 ke baad khadi kar: baayein ka sabse bada tukda kitna, daayein ka kitna? har deewar pe ye dobara poora dhoondhoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [-5,10,10] (jawab 20). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> maxEndingAtForLeft (aage):    ans[i] = max(ans[i-1] + nums[i], nums[i])   base kis index pe?
> bestLeftPrefix (aage):        ans[i] = max(ans[i-1], temp[i])
> maxEndingAtForRight (peeche): ans[i] = max(ans[i+1] + nums[i], nums[i])   base kis index pe?
> bestRightPrefix (peeche):     ans[i] = max(ans[i+1], temp[i])
> ans = 0  ya  INT_MIN                                    <- [-1,-2]: asli jod kitna?
> for i = 0 .. (n-1  ya  n-2)
>     ans = max(ans, bestForleft[i] + bestForRight[i]  ya  [i+1])   <- i = 1: 10 kitni baar gina?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: sheet dekh ke seedha code
>   **Copy pe:** code se pehle [-5,10,10] pe chaaron line copy pe bharo, phir har function ka loop isi kaagaz se milao kaunsa loop aage se, kaunsa peeche se, kiska base kaunsa index? kaagaz pe dikha? dekh
> - Pehle likha tha: aakhri loop ki had pe atka
>   **Copy pe:** [-5,10,10] pe deewar i = 0, 1, 2 pe khadi karke dekho: i = 2 pe right me kaunsa index padhna pada, array me hai? aur right = akela aakhri 10 wala split kis i pe aaya? loop kahan tak chale, dekh
> - Pehle likha tha: `bestLeft[i] + bestRight[i]`
>   **Copy pe:** [-5,10,10] pe i = 1 pe bestLeft[1] + bestRight[1] jodo: kitna aaya? index 1 wala 10 kitni baar gina gaya? do non-overlap tukde me ek number do baar aa sakta? dekh
> - Pehle likha tha: `ans = 0`
>   **Copy pe:** [-1,-2] pe ans = 0 se chalao: kya nikla? -1 aur -2 dono lene zaroori the to asli jod kitna, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - sheet dekh ke seedha code  ->  **Sahi:** pehle copy pe array chala (5 step), phir code  **Kyun:** seedha likha to detail fisalti.
> - aakhri loop ki had pe atka  ->  **Sahi:** `i < n - 1` (i sirf n-2 tak)  **Kyun:** andar `bestRight[i + 1]` padhna hai, `i + 1` bahar na jaaye; aakhri split `[-5,10,10] -> 20` bhi aaye.
> - `bestLeft[i] + bestRight[i]`  ->  **Sahi:** `bestLeft[i] + bestRight[i + 1]`  **Kyun:** `bestRight[i]` me index i dono taraf, do baar gina (22 jhootha).
> - `ans = 0`  ->  **Sahi:** `ans = INT_MIN`  **Kyun:** sab minus pe 0 galat.
>
> </details>

**CODE**
```cpp
vector<int> maxEndingAtForLeft(vector<int> &nums) {      // STEP 1: kadane per index (aage)
    int n = nums.size();
    vector<int> ans(n, 0);
    ans[0] = nums[0];                       // index 0 pe khatam = sirf nums[0], isliye loop 1 se
    for (int i = 1; i < n; i++)
        ans[i] = max(ans[i - 1] + nums[i], nums[i]);   // pichhle me judo ya akela naya shuru, jo bada
    return ans;
}

vector<int> bestLeftPrefix(vector<int> &nums) {          // STEP 2: STEP 1 ka running max (aage)
    int n = nums.size();
    vector<int> temp = maxEndingAtForLeft(nums);
    vector<int> ans(n, 0);
    ans[0] = temp[0];                       // 0 tak ka best = khud temp[0]
    for (int i = 1; i < n; i++)
        ans[i] = max(ans[i - 1], temp[i]);  // 0..i ka best = pichhla best ya temp[i]
    return ans;
}

vector<int> maxEndingAtForRight(vector<int> &nums) {     // STEP 3: STEP 1 ka mirror (peeche)
    int n = nums.size();
    vector<int> ans(n, 0);
    ans[n - 1] = nums[n - 1];               // last pe khatam = sirf wahi; right part peeche se banta
    for (int i = n - 2; i >= 0; i--)
        ans[i] = max(ans[i + 1] + nums[i], nums[i]);   // agle (i+1) me judo ya akela shuru
    return ans;
}

vector<int> bestRightPrefix(vector<int> &nums) {         // STEP 4: STEP 3 ka running max (peeche)
    int n = nums.size();
    vector<int> temp = maxEndingAtForRight(nums);
    vector<int> ans(n, 0);
    ans[n - 1] = temp[n - 1];
    for (int i = n - 2; i >= 0; i--)        // peeche bharo: ans[i+1] pehle se ready chahiye
        ans[i] = max(ans[i + 1], temp[i]);  // i..n-1 ka best = agla best ya temp[i]
    return ans;
}

int maxTwoNonOverlap(vector<int> &nums) {   // STEP 5: WALL
    int n = nums.size();
    vector<int> bestForleft = bestLeftPrefix(nums);
    vector<int> bestForRight = bestRightPrefix(nums);
    int ans = INT_MIN;                      // INT_MIN: sab minus ho to jod bhi minus, 0 se galat
    for (int i = 0; i < n - 1; i++)         // ★ n-2 tak: i+1 bahar na jaaye; aakhri split (right = akela
        ans = max(ans, bestForleft[i] + bestForRight[i + 1]);   // ★   last) bhi aaye: [-5,10,10] -> 20
    return ans;                             // i+1 = NON-OVERLAP: bestRight[i] liya to index i dono me =
}                                           //   do baar gina ([..,8,..] + [14..] = 22 jhootha)
// [1,2,-7,8,6,-4]: maxEndAt [1,3,-4,8,14,10] · bestLeft [1,3,3,8,14,14]
//   bestRight [14,14,14,14,6,-4] · i=1: 3 + 14 = 17
```

**Milte-julte (mann ho to):** LC-1031 Maximum Sum of Two Non-Overlapping Subarrays · LC-689 Maximum Sum of 3 Non-Overlapping Subarrays


