## PATTERN 10 — KADANE (running value + max update)

> [!CAUTION]
> ## Arpan bhai, ye KADANE hai.
>
> **BROAD IDEA:** ek value AAGE carry karo (min/sum), har step MAX update. single pass, O(1) space.
>
> **Aasaan shabdon me:** ek value aage le chalo (sum / min), har kadam pe MAX update. Ek hi chakkar, extra jagah nahi.
>
> **Yaad hai?** 21-Nov raat tune kaha tha: sawaal khud apne raaz kholta hai. MAX maanga to minus wala peeche chhodna hi padega, isliye `max(nums[i], ...)` ratna nahi padta.

**Is file ke upar:** KAB · milte-julte

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** subarray ka MAX sum / product · stock ka ek baar kharido-becho

<br>

---

<br>

**★ MILTE-JULTE (max sum vs count sum == K):** 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE C dekh.

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): BUY / SELL, running min ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: ab tak ka sabse sasta din yaad rakho, aaj bechne ka munafa usi se.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ BEST TIME TO BUY AND SELL STOCK (LC-121)

**SAWAAL**

prices[i] din i ka share ka daam hai.
Ek din kharido aur uske baad ke kisi din becho.
Sabse zyada kitna munafa ho sakta hai, wo lautao. Munafa na ho to 0.

**Example 1**
```
Input:  prices = [7,1,5,3,6,4]
Output: 5
Kyun:   din    :  0  1  2  3  4  5
        prices :  7  1  5  3  6  4
        din 1 pe 1 me kharida, din 4 pe 6 me becha: 6 - 1 = 5.
        7 sabse mehenga hai par din 0 pe, kharidne se pehle; wahan bech nahi sakte.
```

**Example 2**
```
Input:  prices = [7,6,4,3,1]
Output: 0
Kyun:   daam roz girta hi gaya. Jis din bhi kharido, baad ka har din sasta. Munafa nahi, isliye 0.
```

**Example 3**
```
Input:  prices = [2,4,1]
Output: 2
Kyun:   2 me kharido, 4 me becho = 2.
        1 sabse sasta hai par aakhri din hai, uske baad bechne ka din hi nahi.
```

**Example 4**
```
Input:  prices = [1,2]
Output: 1
Kyun:   1 me kharido, agle din 2 me becho = 1.
```

<details><summary>Daam ki tasveer (dry run ke baad khol)</summary>

```
din:   0   1   2   3   4   5
daam:  7   1   5   3   6   4
           ^           ^
        kharido      becho      -> 6 - 1 = 5
7 sabse mehenga par din 0 pe, kharidne se PEHLE -> wahan bech hi nahi sakte
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> prices :  7  1  5  3  6  4                       jawab 5   (1 me kharida, 6 me becha)
>
> int ans = INT_MIN;
> int minSoFar = INT_MAX;                          pehla din hi sasta ban jaaye
>
> for (int i = 0; i < prices.size(); i++)
>     minSoFar = min(minSoFar, prices[i]);         min PEHLE:  i = 1 pe 1, aage 1 hi raha
>     ans = max(ans, prices[i] - minSoFar);        aaj becho:  i = 2 pe 5 - 1 = 4,  i = 4 pe 6 - 1 = 5
>
> return ans < 0 ? 0 : ans;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (har number = us din share ka daam)
>
> ```
> index :  0  1  2  3  4  5
> prices:  7  1  5  3  6  4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> index 1 pe 1 me kharida, index 4 pe 6 me becha  ->  5
> ```
>
> **▸ CODE KI TARAH CHAL** (har din ko bechne ka din maan)
>
> ```
> i = 0   aaya 7   peeche kuch nahi              -> aaj bech nahi sakte
> i = 1   aaya 1   peeche 7:  1 - 7              -> ghaata
> i = 2   aaya 5   peeche 7, 1:  sasta 1         -> munafa 4
> i = 4   aaya 6   peeche 7, 1, 5, 3 phir se dekhun?   -> ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har din peeche ke saare din dobara na dekhne padein, to kaunsa EK number yaad rakhna kaafi hai? Wo shuru me kya rakhoge ki pehla din hi use badal de?
> 2. Aaj ka daam pehle us number me milaoge ya munafa pehle nikaaloge? `[7, 6, 4, 3, 1]` (daam girte hi gaye) pe jawab 0 aana chahiye, seedha `ans` lautaya to?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ek number:** `minSoFar` = ab tak ka sabse sasta. Har din ek hi sawaal: aaj becha to peeche sabse sasta kab tha.
> - **`minSoFar = INT_MAX`:** pehla din hi use badal de (0 rakha to kabhi nahi badlega).
> - **min PEHLE, munafa BAAD:** `minSoFar = min(minSoFar, prices[i])`, phir `ans = max(ans, prices[i] - minSoFar)`. Ulta kiya to pehle din `prices[0] - INT_MAX` (bada minus).
> - **`return ans < 0 ? 0 : ans`:** sirf safety line. Is code me min PEHLE update hota, to `prices[i] - minSoFar` kabhi minus nahi: `[7, 6, 4, 3, 1]` pe har din 0, `ans` khud 0.
> - Yahan: i 4 pe 6 - 1 = 5.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> diff pehle, `minSoFar` update baad · `minSoFar = 0` (min kabhi nahi badla) · seedha `return ans` (girte daam pe minus)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Best Time to Buy and Sell Stock (LC-121)
> int ans = INT_MIN;
> int minSoFar = INT_MAX;                            (pehla din hi sasta ban jaaye)
> for (int i = 0; i < prices.size(); i++) {
>     minSoFar = min(minSoFar, prices[i]);           (min PEHLE)
>     ans = max(ans, prices[i] - minSoFar);          (aaj becho)
> }
> return ans < 0 ? 0 : ans;
> ```
>
> </details>
>
> **SHURUAAT KA JAAL (Buy and Sell, LC-121):** `minSoFar = 0` rakha to?
>
> test case: prices = [7, 1, 5, 3, 6, 4]   (sahi 5)
> ```
> din 0    min(0, 7) = 0      munafa 7 - 0 = 7       ans = 7
> din 1    min(0, 1) = 0      munafa 1 - 0 = 1       minSoFar kabhi hila hi nahi
> jawab 7   (GALAT, 0 me to kisi din share tha hi nahi)
> ```
>
> - `INT_MAX` se shuru kiya to din 0 ke baad minSoFar kitna?
> - Din 1 ke baad kitna?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - minSoFar = 7. Pehla daam INT_MAX se chhota hi hoga, isliye pehla din hi use badal deta.
> - minSoFar = 1. Yahi sabse sasta din, aage 6 pe becha to 5.
>
> </details>
>
> **ORDER KA JAAL (Buy and Sell, LC-121):** munafa pehle nikaala, `minSoFar` baad me badla, aur seedha `return ans` to?
>
> **Raasta:** `[7, 6, 4, 3, 1]`, sahi 0. Din 1 pe ungli rakh: aaj 6, minSoFar abhi bhi 7.
>
> - Munafa pehle nikaala to kitna?
> - Min pehle badla to kitna?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 6 - 7 = -1.
> - 6 - 6 = 0. Isliye min PEHLE, munafa kabhi minus nahi.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int maxProfit(vector<int> &prices) {        // aaj becho = aaj ka daam MINUS ab tak ka sasta
    int ans = INT_MIN;
    int minSoFar = INT_MAX;                 // INT_MAX: pehla din hi sasta ban jaaye
    for (int i = 0; i < prices.size(); i++) {
        minSoFar = min(minSoFar, prices[i]);        // ★ min PEHLE: diff minus nahi, sell buy ke BAAD
        ans = max(ans, prices[i] - minSoFar);
    }
    return ans < 0 ? 0 : ans;               // ★ sirf safety: min PEHLE update hota to diff kabhi minus nahi,
}                                           //   [7, 6, 4, 3, 1] pe har din 0 -> ans khud 0
// brute = saare pair (i<j), O(n^2). REDUNDANCY = har sell-din pe peeche ka sasta baar-baar
//   scan -> us min ko VARIABLE me CACHE -> O(n) (redundancy -> cache = running min)
```

</details>

**Milte-julte (mann ho to):** LC-122 Best Time to Buy and Sell Stock II · LC-2016 Maximum Difference Between Increasing Elements



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MAX SUBARRAY, running sum (Kadane ki neev) ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: chalta jod rakho, pehle max me lo, jod minus hua to 0 se phir shuru.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MAXIMUM SUBARRAY (LC-53)

**SAWAAL**

Ek array diya hai.
Lagaatar numbers ka aisa subarray (kam se kam ek number) chuno jiska jod sabse bada ho.
Wo jod lautao.

**Example 1**
```
Input:  nums = [-2,1,-3,4,-1,2,1,-5,4]
Output: 6
Kyun:   index :  0  1  2  3  4  5  6  7  8
        nums  : -2  1 -3  4 -1  2  1 -5  4
        subarray [4,-1,2,1] (index 3 se 6) = 6.
        pehle ke -2,1,-3 ka jod negative hai, unhe saath lena jod ghatata hai.
```

**Example 2**
```
Input:  nums = [1]
Output: 1
Kyun:   ek hi number, kam se kam ek lena hai, to wahi 1.
```

**Example 3**
```
Input:  nums = [5,4,-1,7,8]
Output: 23
Kyun:   poora array = 5 + 4 - 1 + 7 + 8 = 23.
        -1 se bachne ko todo to [5,4] = 9 ya [7,8] = 15, dono 23 se chhote.
```

**Example 4**
```
Input:  nums = [-3,-1,-2]
Output: -1
Kyun:   sab negative. Jitne zyada lo utna ghatega, to sabse bada akela number -1.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> nums :  -2  1  -3  4  -1  2  1  -5  4            jawab 6   [4, -1, 2, 1]
>
> int maxSum = INT_MIN;
> int sum = 0;
>
> for (auto &it : nums)
>     sum += it;                                   -3 pe:  1 - 3 = -2
>     maxSum = max(maxSum, sum);                   max PEHLE, reset BAAD
>     if (sum < 0)                                 -2 aage bojh, chhod do
>         sum = 0;                                 phir 4, 3, 5, 6   ->  maxSum 6
>
> return maxSum;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> index:   0  1   2  3   4  5  6   7  8
> nums :  -2  1  -3  4  -1  2  1  -5  4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 6.  [4, -1, 2, 1]  (index 3 se 6)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> i 0   -2    jod -2                      sabse bada -2     jod minus. Aage saath le jaaun?
> i 1    1    -2 saath = -1,  akela = 1   sabse bada 1
> i 2   -3    1 + (-3) = -2               sabse bada 1      jod phir minus
> i 3    4    -2 saath = 2,   akela = 4   -> ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Pichhla jod minus ho to use saath le jaane se kabhi fayda hai? Code me use "chhodoge" kaise?
> 2. Sabse bada kab likhoge, jod chhodne se PEHLE ya BAAD? i 0 pe -2 tha: sabse bada shuru me kya rakhoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **minus jod = bojh:** `sum += x`, phir `if (sum < 0) sum = 0` (naye sire se).
> - **max PEHLE, reset BAAD:** `maxSum = max(maxSum, sum)` pehle, warna sab minus wale array pe 0 aata.
> - **`maxSum = INT_MIN`:** kam se kam ek number lena hai; 0 se shuru kiya to i 0 ka -2 kabhi jawab nahi ban sakta.
> - Yahan: i 3 se jod 4, 3, 5, 6 -> sabse bada 6.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `sum < 0` reset pehle, max baad (all-negative pe 0) · `maxSum = 0` (`[-1]` pe 0)
>
> - 29-Sep grill (dukaan ka roz ka nafa-nuksaan [-2,1,-3,4,-1,2,1,-5,4], lagaatar dino ka sabse bada jod): "prefix hashing" bola. Sum EXACTLY k = prefix + hashmap; SABSE BADA jod = Kadane.
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Maximum Subarray (LC-53)
> int maxSum = INT_MIN;
> int sum = 0;
> for (auto &it : nums) {
>     sum += it;
>     maxSum = max(maxSum, sum);                     (max PEHLE)
>     if (sum < 0)                                   (reset BAAD)
>         sum = 0;
> }
> return maxSum;
> ```
>
> </details>
>
> **ORDER AUR SHURUAAT KA JAAL (Maximum Subarray, LC-53):** reset pehle aur max baad me, ya `maxSum = 0` se shuru kiya to?
>
> test case: nums = [-1]   (sahi -1)
> ```
> reset pehle, max baad:
>     sum = -1
>     reset               sum = 0
>     max                 maxSum = 0          (GALAT)
>
> maxSum = 0 se shuru:
>     max(0, -1)          maxSum = 0          (GALAT)
> ```
>
> - max PEHLE chalta to usne sum kitna dekha hota?
> - `maxSum = INT_MIN` se shuru hota to max kya aata?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - -1, asli jod. Reset uske BAAD.
> - max(INT_MIN, -1) = -1, sahi.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-1186 Maximum Subarray Sum with One Deletion



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: KADANE MIN + MAX  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Maximum Product Subarray (LC-152) -> Maximum Absolute Sum of Any Subarray (LC-1749).** Dil dono ka: MAX ke saath MIN bhi chalao, ek hi loop me.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MAXIMUM PRODUCT SUBARRAY (LC-152)

**SAWAAL**

Ek array diya hai.
Lagaatar numbers ka aisa subarray chuno jiska guna sabse bada ho, aur wo guna lautao.
Minus numbers bhi ho sakte hain.

**Example 1**
```
Input:  nums = [-2,3,-4]
Output: 24
Kyun:   poora array: -2 x 3 = -6 (sabse chhota), phir -6 x -4 = 24.
        minus x minus = plus, to do minus milke bada guna bana dete hain.
        baaki: [3] = 3, [3,-4] = -12. 24 sabse bada.
```

**Example 2**
```
Input:  nums = [2,3,-2,4]
Output: 6
Kyun:   [2,3] = 6. -2 ko saath lo to guna minus ho jaata hai (dusra minus hai hi nahi).
        [4] akela = 4. Isliye 6.
```

**Example 3**
```
Input:  nums = [-2,0,-1]
Output: 0
Kyun:   [-2] = -2, [-1] = -1, 0 wala koi bhi subarray = 0.
        -2 aur -1 ke beech 0 hai, dono ko saath lo to guna 0. Sabse bada 0.
```

**Example 4**
```
Input:  nums = [-1,-2,-3]
Output: 6
Kyun:   [-2,-3] = 6.  [-1,-2] = 2.  teeno = -6 (teen minus = minus). Sabse bada 6.
```

<details><summary>shuruaat + purani galti (24-Sep theek kiya) (dry run ke baad khol)</summary>

```
★ SHURUAAT (24-Sep theek kiya):  maxi = 1, mini = 1, ans = INT_MIN, loop i = 0 se
ans INT_MIN kyun: 0 se [-2] pe 0 aata, sahi -2
pehle maxi=mini=nums[0], ans=0, loop 1 se tha -> nums[0] AKELA kabhi ans me nahi gaya
-> [4,-3] pe 0 aata (sahi 4). niyam: loop 1 se ho to ans bhi nums[0] se; loop 0 se to 1 / INT_MIN se.
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MAX SUBARRAY ka bhai.
- Max subarray me jod minus hua to use bojh maan ke chhod diya tha. Guna me minus wale ko chhod doge to aage kya kho sakte ho?
- copy pe [-2,3,-4] chala: -4 aane se pehle sabse chhota guna kya tha, aur -4 se guna karke wo kya bana?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> nums :  -2  3  -4                                jawab 24   (poora array)
>
> int mini = 1;                                    guna me 1 se kuch nahi badalta
> int maxi = 1;
> int ans = INT_MIN;
>
> for (int i = 0; i < nums.size(); i++)            i = 1 tak:  mini -6,  maxi 3
>     int temp = max({nums[i], mini * nums[i], maxi * nums[i]});     i = 2:  -4,  24,  -12   ->  24
>     mini = min({nums[i], mini * nums[i], maxi * nums[i]});         purane maxi se, isliye temp   ->  -12
>     maxi = temp;                                                   24
>     ans = max(ans, maxi);                                          24
>
> return ans;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> index:   0  1   2
> nums :  -2  3  -4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> poora array:  -2 x 3 x -4  =  24
> ```
>
> **▸ CODE KI TARAH CHAL** (upar MAX SUBARRAY jaisa: yahan khatam hone wala sabse bada guna)
>
> ```
> i = 0   aaya -2   akela -2                     sabse bada -2
> i = 1   aaya 3    akela 3,  -2 x 3 = -6        sabse bada 3     (-6 chhod diya)
> i = 2   aaya -4   3 x -4 = -12,  akela -4      sabse bada -4 ?  par -2 x 3 x -4 = 24 !
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 24 kis se bana? i = 1 pe jo -6 chhoda tha, minus x minus ne kya kar diya? To har index pe kya-kya saath rakhoge, aur teen umeedwar kaun?
> 2. Naya sabse bada pehle likh diya, to sabse chhota kis se banega, purane ya naye se? `[-3, -3, -3]` pe chala, sahi 9.
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **sabse chhota bhi saath:** minus x minus = bada, aaj ka sabse chhota kal sabse bada ban sakta. Teen umeedwar: `nums[i]`, `mini * nums[i]`, `maxi * nums[i]`.
> - **`temp` me FREEZE:** naya max `temp` me, `mini` PURANE `maxi` se banao, phir `maxi = temp`.
> - **shuruaat:** `mini = maxi = 1`, `ans = INT_MIN`, loop 0 se. Loop 1 se ho to `ans` bhi `nums[0]` se, warna `[4, -3]` pe 0 (sahi 4).
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `maxi` pehle update, phir `mini` naye `maxi` se · `maxi = mini = nums[0]`, `ans = 0`, loop 1 se (`[4,-3]` pe 0)
>
> (22-Jul) `[2,-5,-2,-4,3]` pe 20 aaya (sahi 24): ek chalta `prod *= nums[i]` rakha. Wo -4 pe naye sire se shuru hi nahi kar sakta; har index pe max / min teen umeedwar se dobara banao
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Dhaancha = Maximum Product Subarray (tera hi code) (khol)</summary>
>
> ```
> int mini = 1, maxi = 1, ans = INT_MIN;             (guna me 1 se kuch nahi badalta)
> for (int i = 0; i < nums.size(); i++) {
>     int temp = max({nums[i], mini * nums[i], maxi * nums[i]});
>     mini = min({nums[i], mini * nums[i], maxi * nums[i]});      (purane maxi se, isliye temp)
>     maxi = temp;
>     ans = max(ans, maxi);
> }
> return ans;
> ```
>
> </details>
>
> **TEMP KA JAAL (Maximum Product Subarray, LC-152):** `maxi` pehle badal diya, phir `mini` NAYE maxi se bana to?
>
> test case: nums = [-3, -3, -3]   (sahi 9)
> ```
> bina temp, maxi pehle hi badal diya:
> i = 0    maxi = -3      mini = -3
> i = 1    maxi = 9       mini = NAYE 9 x -3 = -27          (sahi mini -3 tha)
> i = 2    maxi = -27 x -3 = 81                             (GALAT, teen number me 81 ban hi nahi sakta)
> ```
>
> **Copy pe likh:** `[2, -5, -2]` pe Max Product.
>
> - Har i pe mini aur maxi kya?
> - -2 aate hi kaun bada bana?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
>  2 pe      mini 2        maxi 2
> -5 pe      mini -10      maxi -5
> -2 pe      mini -2       maxi 20       (-10 x -2)
> ```
>
> - Sabse CHHOTA -10 hi -2 se guna hoke 20 bana.
>
> </details>
>
> <details><summary>Ab har sawaal me sirf "kya badla" (khol)</summary>
>
> ```
> Maximum Absolute Sum of Any Subarray (LC-1749)     <- upar wala, bas  *  ki jagah  +
>     int mini = 0, maxi = 0, ans = 0;               (jod me 0 se kuch nahi badalta)
>     if (n == 1)  return abs(nums[0]);
>     ans = max(ans, max(abs(mini), abs(maxi)));     (jawab mini se bhi aa sakta)
> ```
>
> </details>
>
> **ABS KA JAAL (Maximum Absolute Sum, LC-1749):** ans me sirf `abs(maxi)` dekha, `abs(mini)` nahi to?
>
> test case: nums = [2, -5, 1, -4, 3, -2]   (sahi 8)
> ```
> i = 3 pe   mini = -8,  maxi = -3
> ```
>
> - Sirf `abs(maxi)` dekha to yahan kitna mila?
> - Sahi 8 kis se bana?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sirf 3. Poore array me bhi sabse bada 3 hi aata (GALAT).
> - mini (-8) se. Isliye dono dekho: `max(abs(mini), abs(maxi))`
>
> </details>
>
> **SHURUAAT KA JAAL (DONO me: Maximum Product LC-152 aur Maximum Absolute Sum LC-1749):** `maxi = mini = nums[0]`, `ans = 0`, loop 1 se chalaya to? (24-Sep tak code aisa tha, phir theek kiya)
> ```
> Maximum Product         [4, -3]    0 aaya    (sahi 4)
> Maximum Absolute Sum    [9, -6]    6 aaya    (sahi 9)
> ```
>
> **Raasta:** pehle number (4 aur 9) pe ungli rakh.
>
> - Loop 1 se chala, to pehla number akela `ans` me kab gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kabhi nahi gaya. Isliye loop 0 se, aur shuruaat upar wali:
>
> ```
>              mini    maxi    ans
> guna me      1       1       INT_MIN
> jod me       0       0       0
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int maxProduct(vector<int> &nums) {         // neg*neg = BADA -> MIN bhi track (chhota kal sabse bada)
    int mini = 1;                           // SHURUAAT: mini = maxi = 1, ans = INT_MIN, loop 0 se
    int maxi = 1;                           //   (loop 1 se ho to ans bhi nums[0] se; warna [4,-3] pe 0)
    int ans = INT_MIN;                      // INT_MIN: 0 se [-2] pe 0 aata, sahi -2
    for (int i = 0; i < nums.size(); i++) {
        // ★ nums[i] AKELA bhi candidate = yahin se naye sire se shuru: [2,-5,-2,-4,3] me iske bina 20, sahi 24
        int temp = max({nums[i], mini * nums[i], maxi * nums[i]});   // ★ 3 candidate, temp me:
        mini = min({nums[i], mini * nums[i], maxi * nums[i]});       // FREEZE: min purane max se
        maxi = temp;                        // ★ max min ke BAAD
        ans = max(ans, maxi);               // (tera comment) ans alag kyun: aage 0 / minus aaya to maxi gir jaata, ab tak ka best yaad rahe
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal MAXIMUM ABSOLUTE SUM (LC-1749) me. Yahi code copy kar, bas:
> ```
> *                         ki jagah     +
> mini, maxi, ans shuru     ki jagah     teeno 0
> ans me maxi               ki jagah     max(abs(mini), abs(maxi))
> ```

**Milte-julte (mann ho to):** LC-1567 Maximum Length of Subarray With Positive Product



<br>

<p align="center">████████████████</p>

<br>

### ▸ MAXIMUM ABSOLUTE SUM OF ANY SUBARRAY (LC-1749)

**SAWAAL**

Ek array diya hai.
Kisi bhi lagaatar subarray ka jod lo aur uska absolute value (minus hata ke) dekho.
Sabse bada absolute jod lautao.

**Example 1**
```
Input:  nums = [2,-5,1,-4,3,-2]
Output: 8
Kyun:   [-5,1,-4] = -8, minus hatao to 8.
        sabse bada plus jod sirf 3 ([3]), to bada minus wala jeeta: 8.
```

**Example 2**
```
Input:  nums = [1,-3,2,3,-4]
Output: 5
Kyun:   [2,3] = 5, absolute 5.
        sabse bada minus jod -4 ([-4]), absolute 4. 5 bada, isliye 5.
```

**Example 3**
```
Input:  nums = [3,-1,-1]
Output: 3
Kyun:   [3] = 3. Minus wala [-1,-1] = -2, absolute sirf 2. Isliye 3.
```

<details><summary>shuruaat + purani galti (24-Sep theek kiya) (dry run ke baad khol)</summary>

```
★ SHURUAAT (24-Sep theek kiya): maxi = 0, mini = 0, ans = 0, loop i = 0 se · n==1 -> return abs(nums[0])
0 se theek kyun: + me 0 kuch nahi jodta, abs kabhi minus nahi
pehle maxi=mini=nums[0], ans=0, loop 1 se -> nums[0] akela chhoot jaata ([9,-6] pe 6, sahi 9);
aur n==1 pe abs nahi tha ([-7] pe -7, sahi 7).
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MAX PRODUCT ka bhai.
- Max product me har kadam pe bada aur chhota dono rakhe the. Yahan guna ki jagah jod, aur jawab |jod|: bada aur chhota dono ab bhi chahiye?
- copy pe [2,-5,1,-4] chala: sabse bada jod kitna, sabse chhota jod kitna? |jod| kis se bada aaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala MAXIMUM PRODUCT copy kar, `*` ki jagah `+`, aur bas ye badla
>
> ```diff
> nums :  2  -5  1  -4  3  -2                      jawab 8   [-5, 1, -4] = -8
>
> if (n == 1)
>     return abs(nums[0]);
>
> int mini = 0,  maxi = 0,  ans = 0;               jod me 0 se kuch nahi badalta
>
>     ans = max(ans, max(abs(mini), abs(maxi)));   i = 3:  mini -8,  maxi -3   ->  8
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0   1  2   3  4   5
> nums :  2  -5  1  -4  3  -2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [-5, 1, -4]  (index 1-3)  =  -8   ->  minus hata ke 8
> ```
>
> **▸ CODE KI TARAH CHAL** (yahan khatam hone wale subarray ke jod)
>
> ```
> i = 0   aaya 2    [2] = 2
> i = 1   aaya -5   [-5] = -5,   [2, -5] = -3
> i = 2   aaya 1    [1] = 1,     [-5, 1] = -4
> i = 3   aaya -4   [-5, 1, -4] = -8    -> sabse bada plus kitna tha, sabse chhota kitna?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. |jod| kis se bada aaya, sabse bade jod se ya sabse chhote se? To har index pe kya-kya saath rakhoge, aur `ans` kin dono se banega?
> 2. Shuru me kya rakhoge, loop kahan se (`[9, -6]` pe sahi 9)? `[-7]` (ek hi number) pe kya lautaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **upar MAX PRODUCT jaisa hi:** har index pe do cheez saath, yahan khatam hone wala sabse bada jod aur sabse chhota jod (guna ki jagah jod), `temp` me freeze.
> - **`ans = max(ans, max(abs(mini), abs(maxi)))`:** jawab sabse chhote jod se bhi aa sakta. Yahan -8 -> 8.
> - **shuruaat:** `mini = maxi = ans = 0`, loop 0 se (+ me 0 kuch nahi jodta). `n == 1` pe `abs(nums[0])`.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> sirf `abs(maxi)` · `maxi = mini = nums[0]`, `ans = 0`, loop 1 se (`[9,-6]` pe 6) · `n == 1` pe seedha `nums[0]` (`[-7]` pe -7)
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

---




<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: KADANE MIN + MAX  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): CIRCULAR, total - minSum ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: ghoom ke jaane wala subarray = poora total - beech ka sabse bura (minSum).** Do Kadane alag-alag chalao, ek max, ek min; dono ki jod wali line ek jaisi, bas max / min badla.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MAXIMUM SUM CIRCULAR SUBARRAY (LC-918)

**SAWAAL**

Ek gol (circular) array diya hai, matlab end ke baad shuru wala number aata hai.
Lagaatar numbers ka sabse bada jod lautao.
Gol ghoom ke bhi le sakte ho, khaali nahi chalega.

**Example 1**
```
Input:  nums = [5,-3,5]
Output: 10
Kyun:   index :  0  1  2
        nums  :  5 -3  5
        aakhri 5 (index 2) se ghoom ke pehla 5 (index 0): [5,5] = 10.
        seedha chalo to sabse bada sirf 7 (poora array). Ghoom ke -3 chhoot gaya.
```

**Example 2**
```
Input:  nums = [1,-2,3,-2]
Output: 3
Kyun:   [3] akela = 3.
        ghoom ke kuch bhi lo, saath me -2 aata hai: [3,-2,1] = 2, [-2,1] = -1. Isliye 3.
```

**Example 3**
```
Input:  nums = [-3,-2,-3]
Output: -2
Kyun:   sab negative, khaali nahi le sakte. Sabse bada akela number -2.
```

**Example 4**
```
Input:  nums = [3,-1,2,-1]
Output: 4
Kyun:   seedha: [3,-1,2] = 4.  ghoom ke: [2,-1,3] = 4. Dono 4.
        poora array sirf 3. Isliye 4.
```

<details><summary>Gol array ki tasveer (dry run ke baad khol)</summary>

```
5  -3   5  | 5  -3   5     (gol: aakhri 5 ke baad phir pehla 5)
       [5  | 5]            -> 5 + 5 = 10, lagaatar hai, beech ka -3 chhoot gaya
bina ghoome sabse bada 5 + (-3) + 5 = 7 hi tha, isliye ghoom ke 10
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MAX SUBARRAY (Kadane) se milta-julta.
- Seedha Kadane [5, -3, 5] pe chala: kya aaya? Gol hone se kaunsa naya tukda ban sakta jo seedhe me nahi tha?
- Wo gol tukda = poore array me se kya hata ke bana?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> nums :  5  -3  5     (gol)                       jawab 10   [5 | 5]
>
> maxKadaneK                                       sum = maxSum = nums[0],  loop i = 1 se
>     sum = max(sum + nums[i], nums[i]);           5,  2,  7
>     maxSum = max(maxSum, sum);                   maxSum 7
>
> minKadaneK                                       wahi, bas max ki jagah min
>     sum = min(sum + nums[i], nums[i]);           5,  -3,  2
>     minSum = min(minSum, sum);                   minSum -3
>
> int circularSum = totalSum - minSum;             7 - (-3) = 10,  beech ka sabse bura hata diya
> if (maxSum > 0)
>     return max(circularSum, maxSum);             max(10, 7) = 10
> return maxSum;                                   sab minus: poora - sabse chhota = 0 = khaali, galat
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (GOL: aakhri ke baad phir index 0 aata hai)
>
> ```
> index:  0   1  2
> nums :  5  -3  5
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> index 2 ka 5, phir ghoom ke index 0 ka 5  ->  10
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> bina ghoome (upar MAX SUBARRAY wala: i pe khatam hone wala sabse bada jod)
> i = 0   jod 5                                      sabse bada 5
> i = 1   5 + (-3) = 2   ya akela -3 ?   -> jod 2    sabse bada 5
> i = 2   2 + 5 = 7      ya akela 5 ?    -> jod 7    sabse bada 7
>
> ghoom ke
> [5 | 5] = 10                      beech ka kaunsa subarray chhoot gaya?
> poore jod (7) me se wo ghatao     -> kya bacha?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Ghoom ke sabse bada chahiye, to kaisa subarray chhodna sabse achha hai? Wo kaise nikaaloge, prefix jod se ya isi tareeke ka ulta? (Prefix jod 5, 2, 7 me -3 akela milta hai?)
> 2. `[-3, -2, -3]` pe poora - sabse chhota = 0: wo kis subarray ka jod hai, usme kitne number bache? Sahi -2.
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **do raaste:** bina ghoome sabse bada (Kadane), aur poora jod - sabse CHHOTA subarray.
> - **sabse chhota = Kadane ka MIN version** (`sum = min(sum + nums[i], nums[i])`), prefix jod se nahi.
> - **`if (maxSum > 0)` tabhi `max(circularSum, maxSum)`:** sab minus pe poora - sabse chhota = 0 = KHAALI subarray, galat; tab sirf `maxSum`.
> - Yahan: 7 - (-3) = 10.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> all-negative pe bhi `max(maxK, total - minK)` (khaali tukda) · `[5,-3,5]` pe maxK = 10 socha (-3 skip) · minK prefix-sum se (min bhi Kadane)
>
> Tera jod: ye 1423 (max points from cards, L-k) jaisa hai: beech ka MIN nikaalo, to bahar wala apne aap MAX. Total me se min ghata diya.
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Maximum Sum Circular Subarray (LC-918)
>
> maxKadaneK:   sum = maxSum = nums[0],   loop i = 1 se
>               sum = max(sum + nums[i], nums[i]);
>               maxSum = max(maxSum, sum);
>
> minKadaneK:   sum = minSum = nums[0],   loop i = 1 se
>               sum = min(sum + nums[i], nums[i]);
>               minSum = min(minSum, sum);
>
> totalSum = saare number ka jod
> maxSum = maxKadaneK(nums);
> minSum = minKadaneK(nums);
> int circularSum = totalSum - minSum;               (poora - beech ka sabse bura = ghoom ke)
> if (maxSum > 0)
>     return max(circularSum, maxSum);
> return maxSum;                                     (sab minus, neeche JAAL)
> ```
>
> </details>
>
> test case: nums = [5, -3, 5]   (sahi 10)
> ```
> seedha:     maxSum = 7
> ghoom ke:   [5]  -3  [5]      7 - (-3) = 10
> ```
>
> **MINSUM KA JAAL (Circular Subarray, LC-918):** sabse chhota subarray prefix jod se nikaala to?
>
> **Raasta:** wahi [5, -3, 5], sahi 10.
>
> ```
> number          5     -3      5
> prefix jod      5      2      7
> ```
>
> - Prefix jod me akela -3 kahin dikha?
> - 7 me se sabse chhota prefix ghata ke dekh, 10 aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi dikha.
> - 7 - 2 = 5, galat. Isliye min bhi Kadane se (`minKadaneK`).
>
> </details>
>
> **SAB MINUS KA JAAL (Circular Subarray, LC-918):** sab minus pe bhi `max(circularSum, maxSum)` lautaya to?
>
> test case: nums = [-3, -2, -3]   (sahi -2)
> ```
> totalSum                 -8
> minSum                   -8
> circularSum              -8 - (-8) = 0
> maxSum                   -2
> max(0, -2)               0   (GALAT)
> ```
>
> - Ye 0 kis subarray ka jod hai? Usme kitne number bache?
> - `if (maxSum > 0)` yahan sach hai? To kya lauta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - KHAALI subarray ka, koi number nahi bacha.
> - -2 > 0 nahi. Isliye `return maxSum;` = -2, sahi.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int maxKadaneK(vector<int> &nums) {
    int sum = nums[0];                      // init sum = maxSum = nums[0], loop 1 se (ya 0 + INT_MIN)
    int maxSum = nums[0];
    for (int i = 1; i < nums.size(); i++) {
        sum = max(sum + nums[i], nums[i]);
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
}
// house robber II jaisa "circular twist", par mechanism alag (HR-II = pehla / aakhri chhodo)
```

</details>

**Milte-julte (mann ho to):** LC-1191 K-Concatenation Maximum Sum



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): 2 NON-OVERLAPPING, bestLeft + bestRight ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: left se "0..i me kahin bhi sabse bada", right se "i..n-1 me kahin bhi sabse bada", phir har i pe left[i] + right[i + 1].** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ 2 MAX-SUM NON-OVERLAPPING SUBARRAYS (Google)

**SAWAAL**

Ek array diya hai.
Do subarray chuno jo lagaatar hon, khaali na hon, aur koi bhi number dono me na ho (non-overlapping; bagal-bagal chalega).
Dono ke jod ko milake sabse bada total lautao.

**Example 1**
```
Input:  nums = [1,2,-7,8,6,-4]
Output: 17
Kyun:   pehla [1,2] = 3, doosra [8,6] = 14. Beech ka -7 chhoda.
        3 + 14 = 17.
        agar [8] aur [6] alag-alag lo to 8 + 6 = 14, chhota.
```

**Example 2**
```
Input:  nums = [5,-1,5]
Output: 10
Kyun:   [5] aur [5], beech ka -1 chhod diya: 5 + 5 = 10.
        do alag subarray hain, to -1 ko kisi me lena hi nahi padta.
```

**Example 3**
```
Input:  nums = [1,1,1]
Output: 3
Kyun:   [1] aur [1,1]: 1 + 2 = 3.
        dono saath-saath (paas-paas) hain par koi number dono me nahi, to overlap nahi.
```

**Example 4**
```
Input:  nums = [-3,-1,-2]
Output: -3
Kyun:   sab negative, par do subarray lene hi hain (khaali nahi).
        sabse kam nuksaan: [-1] aur [-2] = -3.  ([-3] aur [-1] = -4, bura.)
```

<details><summary>SAAR (dry run ke baad khol)</summary>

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

</details>

<details><summary>overlap dekh (index 3) (dry run ke baad khol)</summary>

```
     val       : [  1   2  -7   8   6  -4 ]
     bestLeft  : [  1   3   3  (8) 14  14 ]   (0..i)          <- aage
     bestRight : [ 14  14  14 (14)  6  -4 ]   (i..n-1)        <- peeche, isliye bestRight[i+1] lo
     overlap dekh: index 3 pe bestLeft ka 8 AUR bestRight ka 14 -- dono me index 3 COMMON = do baar count (jhootha).
     isliye: left = [0..i], right = [i+1..n-1] -> ek AAGE shift -> index 3 dono me nahi. (ya left [0..i-1], right [i..n-1])
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MAX SUBARRAY ka bhai.
- Max subarray me ek hi tukda chahiye tha. Yahan do tukde jo ek-doosre ko na chhuein: beech me deewar kahan-kahan khadi ho sakti hai?
- copy pe [1,2,-7,8,6,-4] me deewar idx 1 ke baad khadi kar: left ka sabse bada tukda kitna, right ka kitna? har deewar pe ye dobara poora dhoondhoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (paanch function, har ek me array `ans`)
>
> ```diff
> nums :  1  2  -7  8  6  -4                       jawab 17   [1, 2] + [8, 6]
>
> STEP 1  maxEndingAtForLeft                       i pe hi KHATAM hone wala best
>     ans[0] = nums[0];                            phir i = 1 se
>     ans[i] = max(ans[i - 1] + nums[i], nums[i]);          1   3  -4   8  14  10
>
> STEP 2  bestLeftPrefix                           0..i me KAHIN bhi best,  temp = STEP 1
>     ans[0] = temp[0];                            phir i = 1 se
>     ans[i] = max(ans[i - 1], temp[i]);                    1   3   3   8  14  14
>
> STEP 3  maxEndingAtForRight                      STEP 1 ka ulta:  ans[n - 1] se shuru, i = n - 2 se 0
>     ans[i] = max(ans[i + 1] + nums[i], nums[i]);         10   9   7  14   6  -4
>
> STEP 4  bestRightPrefix                          STEP 2 ka ulta,  temp = STEP 3
>     ans[i] = max(ans[i + 1], temp[i]);                   14  14  14  14   6  -4
>
> STEP 5  maxTwoNonOverlap                         deewar i ke baad
>     int ans = INT_MIN;
>     for (int i = 0; i < n - 1; i++)              i + 1 array ke bahar na jaaye
>         ans = max(ans, bestForleft[i] + bestForRight[i + 1]);      i = 1:  3 + 14 = 17
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1    2  3  4
> nums :  2  1  -99  3  3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 9.  [2, 1] = 3  aur  [3, 3] = 6,  beech ka -99 chhoda
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> deewar index 0 ke baad    left (2) me sabse bada 2       right (1 -99 3 3) me sabse bada 6  total 8
> deewar index 1 ke baad    left (2 1) me sabse bada 3     right (-99 3 3) me sabse bada 6    total 9
> har deewar pe dono taraf saare subarray dobara ginu?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Dobara na ginna pade, to har index ke liye pehle se kya bhar ke rakhoge: left se "0..i me KAHIN bhi sabse bada", aur right se? Ye ek kadam me banega, ya pehle "yahin KHATAM hone wala" chahiye?
> 2. Deewar index 1 ke baad right ka hissa kis index se shuru hota hai? Right wala array us index ka padhoge ya ek aage ka? Deewar aakhri index 4 ke baad bhi khadi ho sakti?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **left:** pehle Kadane "i pe KHATAM" (`ans[i] = max(ans[i - 1] + nums[i], nums[i])`), phir uska chalta max = bestLeft `[2, 3, 3, 3, 6]`.
> - **right:** wahi ulta, peeche se = bestRight `[6, 6, 6, 6, 3]`.
> - **deewar:** `ans = max(ans, bestLeft[i] + bestRight[i + 1])`, i = 0 se n - 2. `i + 1` taaki koi index dono me na aaye. Yahan i 1 pe 3 + 6 = 9.
> - **`ans = INT_MIN`:** sab minus wale array pe 0 galat.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> sheet dekh ke seedha code (pehle copy) · aakhri loop ki had pe atka · `bestLeft[i] + bestRight[i]` (ek index do baar) · `ans = 0` (sab minus pe galat)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Paanch STEP = tere code ke paanch function, wahi naam (har function me array <code>ans</code>, pichhle ka array <code>temp</code>) (khol)</summary>
>
> ```
> 2 Max-Sum Non-Overlapping Subarrays (Google)
> test case: nums = [1, 2, -7, 8, 6, -4]
>
> STEP 1  maxEndingAtForLeft         "i pe hi KHATAM hone wala best" (Kadane, left se)
>     ans[0] = nums[0];                              phir i = 1 se
>     ans[i] = max(ans[i - 1] + nums[i], nums[i]);
>     ans = [1, 3, -4, 8, 14, 10]
>
> STEP 2  bestLeftPrefix             "0..i me KAHIN bhi sabse bada" (STEP 1 ka running max)
>     temp = maxEndingAtForLeft(nums);               <- JOD: STEP 1 ka ans hi yahan temp
>     ans[0] = temp[0];                              phir i = 1 se
>     ans[i] = max(ans[i - 1], temp[i]);
>     ans = [1, 3, 3, 8, 14, 14]
>
> STEP 3  maxEndingAtForRight        STEP 1 ka ULTA: "i se SHURU hone wala best" (i = n-2 se 0)
>     ans[n - 1] = nums[n - 1];
>     ans[i] = max(ans[i + 1] + nums[i], nums[i]);
>     ans = [10, 9, 7, 14, 6, -4]
>
> STEP 4  bestRightPrefix            STEP 2 ka ULTA: "i..n-1 me KAHIN bhi sabse bada" (i = n-2 se 0)
>     temp = maxEndingAtForRight(nums);              <- wahi JOD, ulti disha
>     ans[n - 1] = temp[n - 1];
>     ans[i] = max(ans[i + 1], temp[i]);
>     ans = [14, 14, 14, 14, 6, -4]
>
> STEP 5  maxTwoNonOverlap           DEEWAR (left = 0..i, right = i+1..n-1)
>     int ans = INT_MIN;                             (sab minus ho to jawab bhi minus)
>     for (int i = 0; i < n - 1; i++)
>         ans = max(ans, bestForleft[i] + bestForRight[i + 1]);   (i + 1 = koi index dono me nahi)
>     i = 1:  3 + 14 = 17
> ```
>
> </details>
>
> **STEP 5 KA JAAL, do jagah (2 Non-Overlapping, Google):** `bestForRight[i]` liya, `[i + 1]` nahi to? Aur loop kahan tak?
>
> **Raasta:** copy pe likh:
>
> ```
> index               0     1     2     3     4     5
> nums                1     2    -7     8     6    -4
> bestForleft         1     3     3     8    14    14
> bestForRight       14    14    14    14     6    -4
> ```
>
> - `bestForRight[i]` liya, `[i + 1]` nahi: i = 3 pe jod kya aata? Wo jhootha kyun?
> - i = 5 (aakhri) pe ungli rakh: `bestForRight[i + 1]` kaunsa index maangega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 8 + 14 = 22. Index 3 ka 8 dono me aa gaya, do baar gina.
> - Index 6, array ke bahar. Isliye `i < n - 1`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [1, 2, -7, 8, 6, -4]</b> (STEP 5: deewar i aur i + 1 ke beech)</summary>
>
> ```
> KADAM 1    i = 0, deewar i ke theek baad
>               1  |  2     -7     8     6     -4
>               ^     ^
>               i   i + 1
>            left = index 0 se 0,  right = index 1 se 5
>            bestForleft[0] + bestForRight[1] = 1 + 14 = 15
>            ans = 15
>
> KADAM 2    i = 1, deewar i ke theek baad
>               1     2  |  -7     8     6     -4
>                     ^      ^
>                     i    i + 1
>            left = index 0 se 1,  right = index 2 se 5
>            bestForleft[1] + bestForRight[2] = 3 + 14 = 17
>            ans = 17
>
> KADAM 3    i = 2, deewar i ke theek baad
>               1     2     -7  |  8     6     -4
>                            ^     ^
>                            i   i + 1
>            left = index 0 se 2,  right = index 3 se 5
>            bestForleft[2] + bestForRight[3] = 3 + 14 = 17
>            ans = 17   (wahi raha)
>
> KADAM 4    i = 3, deewar i ke theek baad
>               1     2     -7     8  |  6     -4
>                                  ^     ^
>                                  i   i + 1
>            left = index 0 se 3,  right = index 4 se 5
>            bestForleft[3] + bestForRight[4] = 8 + 6 = 14
>            ans = 17   (wahi raha)
>
> KADAM 5    i = 4, deewar i ke theek baad
>               1     2     -7     8     6  |  -4
>                                        ^      ^
>                                        i    i + 1
>            left = index 0 se 4,  right = index 5 se 5
>            bestForleft[4] + bestForRight[5] = 14 + (-4) = 10
>            ans = 17   (wahi raha)
>
>            i = 5 pe i + 1 = 6, array ke bahar. Isliye i < n - 1 pe ruke.
>            return 17
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-1031 Maximum Sum of Two Non-Overlapping Subarrays · LC-689 Maximum Sum of 3 Non-Overlapping Subarrays
