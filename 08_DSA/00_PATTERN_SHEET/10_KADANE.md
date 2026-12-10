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
> **Arpan bhai, copy nikaal.** Ye array bana: `[7, 1, 5, 3, 6, 4]` (har number = us din share ka daam, din 0 se)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** ek din kharido, uske BAAD kisi din becho. Munafa = bechne ka daam - kharidne ka. Sabse zyada munafa kitna? Munafa ho hi na to 0.
> e.g. din 1 pe 1 me kharida, din 4 pe 6 me becha -> munafa 5. Din 0 ka 7 sabse mehenga, par usse pehle kuch kharida hi nahi, wahan bech nahi sakte.
>
> **2. Kadane: ek cheez aage carry karo, har din max update. Yahan carry = ab tak ka sabse SASTA daam (minSoFar).** Ab loop chala, din pe aage badh. Har din pe:
> - minSoFar ko aaj ke daam se milao, chhota rakho
> - aaj becha to munafa = aaj ka daam - minSoFar
> - ans = ab tak ka sabse bada munafa
>
> Har din ki ek line bhar:
>
> ```
> i | prices[i] | minSoFar | prices[i] - minSoFar | ans
> --+-----------+----------+----------------------+----
>   |           |          |                      |
>   |           |          |                      |
> ```
>
> **3.** minSoFar aur ans shuru me kya? minSoFar = 0 rakha: kabhi kisi daam se chhota hua? ans kya aaya? 0 rupaye ka share kis din tha?
>
> **4.** `[7, 6, 4, 3, 1]` (daam girte hi gaye) pe chala, par har din PEHLE munafa nikaal, PHIR minSoFar badal: din 1 ka munafa kya aaya, aakhri ans kya? Seedha ans lautaya to sawaal ka jawab mila?
>
> **5.** ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* diff pehle, `minSoFar` update baad · `minSoFar = 0` (min kabhi nahi badla) · seedha `return ans` (girte daam pe minus)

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[-2, 1, -3, 4, -1, 2, 1, -5, 4]`
>
> **1. Pehle sawaal dekh, kya maang raha hai:** lagaatar numbers ka tukda chuno (kam se kam ek number) jiska JOD sabse bada ho. Wo jod lautao.
> e.g. [4, -1, 2, 1] = 6. Peeche ke -2, 1, -3 saath liye to jod ghatega.
>
> **2. Kadane: running sum aage carry karo, har number pe maxSum update. Pichhla jod minus ho gaya to wo bojh hai: phenk do, sum phir 0 se.** Ab loop chala. Har number pe:
> - sum me aaj ka number jod
> - maxSum ko sum se milao, bada rakho
> - sum minus ho gaya? -> sum = 0 (agle ke liye)
>
> Har number ki ek line bhar:
>
> ```
> it | sum += it | maxSum | sum < 0? | sum (agle ke liye)
> ---+-----------+--------+----------+-------------------
>    |           |        |          |
>    |           |        |          |
> ```
>
> **3.** `[-3, -1, -2]` (sab minus) pe chala, par minus wala reset maxSum se PEHLE kar: maxSum kya bana? Kisi tukde ka jod wo hai? Sahi -1.
>
> **4.** maxSum shuru me 0 rakha: `[-1]` pe kya lautaya? Kam se kam ek number to lena hi hai.
>
> **5.** maxSum likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `sum < 0` reset pehle, max baad (all-negative pe 0) · `maxSum = 0` (`[-1]` pe 0)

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[-2, 3, -4]`
>
> **1. Pehle sawaal dekh, kya maang raha hai:** lagaatar numbers ka tukda chuno jiska GUNA sabse bada ho. Minus number bhi hain.
> e.g. -2 x 3 = -6 (sabse chhota), phir -6 x -4 = 24 -> poora array, jawab 24.
>
> **2. Kadane, par guna me minus x minus = bada. Isliye har i pe do cheez carry: maxi (i pe khatam hone wala sabse bada guna) aur mini (sabse chhota).** Ab loop chala. Har i pe:
> - teen umeedwar likh: nums[i] akela, mini x nums[i], maxi x nums[i]
> - teeno me sabse bada = naya maxi, sabse chhota = naya mini
> - ans = ab tak ka sabse bada maxi
>
> Har i ki ek line bhar (teeno umeedwar pehle, phir temp / mini / maxi):
>
> ```
> i | nums[i] | mini * nums[i] | maxi * nums[i] | temp | mini | maxi | ans
> --+---------+----------------+----------------+------+------+------+----
>   |         |                |                |      |      |      |
>   |         |                |                |      |      |      |
> ```
>
> **3.** mini, maxi, ans shuru me kya, aur loop kis i se? Ek tareeka: maxi = mini = nums[0], ans = 0, loop 1 se. `[4, -3]` pe chala: ans kya aaya? 4 akela bhi to tukda hai, wo kabhi ans me gaya?
>
> **4.** `[-3, -3, -3]` pe chala, par naya maxi PEHLE likh diya, phir mini ke teen umeedwar usi NAYE maxi se banaye: i = 1 pe mini kya bana, i = 2 pe maxi kya? Sahi jawab 9 se mila. mini banate waqt kaunsa maxi chahiye tha, purana ya naya?
>
> **5.** ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `maxi` pehle update, phir `mini` naye `maxi` se · `maxi = mini = nums[0]`, `ans = 0`, loop 1 se (`[4,-3]` pe 0)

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
> **Arpan bhai, copy nikaal.** Ye array bana: `[2, -5, 1, -4, 3, -2]`
>
> **1. Pehle sawaal dekh, kya maang raha hai:** kisi bhi lagaatar tukde ka jod lo, phir minus hata ke dekho (absolute). Sabse bada absolute jod lautao.
> e.g. [-5, 1, -4] = -8, minus hata ke 8. Sabse bada plus wala tukda sirf 3, to yahan minus wala jeeta.
>
> **2. Upar MAX PRODUCT wala hi dhaancha: har i pe maxi (i pe khatam sabse bada JOD) aur mini (sabse chhota jod), guna ki jagah jod.** Ab loop chala. Har i pe:
> - teen umeedwar: nums[i] akela, mini + nums[i], maxi + nums[i]
> - sabse bada = naya maxi, sabse chhota = naya mini (product jaisa, purane se hi)
> - ans update kar (kis se, wo step 3)
>
> Har i ki ek line bhar:
>
> ```
> i | nums[i] | temp | mini | maxi | abs(mini) | abs(maxi) | ans
> --+---------+------+------+------+-----------+-----------+----
>   |         |      |      |      |           |           |
>   |         |      |      |      |           |           |
> ```
>
> **3.** ans sirf abs(maxi) se banaya: aakhir me kitna aaya? 8 table ke kis khaane me dikha tha?
>
> **4.** mini, maxi, ans shuru me kya, loop kis i se? Ek tareeka: maxi = mini = nums[0], ans = 0, loop 1 se. `[9, -6]` pe chala: kya aaya? Sahi 9. 9 akela kabhi ans me gaya?
>
> **5.** `[-7]` (ek hi number) pe seedha nums[0] lautaya: kya aaya? Sawaal kya maangta hai?
>
> **6.** ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* sirf `abs(maxi)` · `maxi = mini = nums[0]`, `ans = 0`, loop 1 se (`[9,-6]` pe 6) · `n == 1` pe seedha `nums[0]` (`[-7]` pe -7)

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
> **Arpan bhai, copy nikaal.** Ye array bana, GOL: `[5, -3, 5]` (aakhri 5 ke baad phir pehla 5 aata hai)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** lagaatar tukda chuno (gol ghoom ke bhi le sakte, khaali nahi chalega) jiska jod sabse bada ho.
> e.g. aakhri 5 ke baad ghoom ke pehla 5: [5 | 5] = 10, lagaatar hai.
>
> **2. Do raaste: (a) bina ghoome = upar wala Kadane, max wala. (b) ghoom ke = kaise, wo step 3. Uske liye ek Kadane MIN wala bhi (sabse chhota jod), aur poore array ka jod (totalSum).** Pehle totalSum nikaal. Ab loop chala, dono Kadane saath-saath. Har i pe:
> - max wala: aaj pichhle tukde me judo ya akela naya shuru, jo BADA; maxSum update
> - min wala: wahi, par jo CHHOTA; minSum update
>
> Har i ki ek line bhar:
>
> ```
> i | nums[i] | sum (max) | maxSum | sum (min) | minSum
> --+---------+-----------+--------+-----------+-------
>   |         |           |        |           |
>   |         |           |        |           |
> ```
>
> **3.** Ghoom ke wala tukda [5 | 5] liya to beech ka kaunsa tukda chhoot gaya? totalSum me se wo chhoota tukda ghatao to kya bacha? To ghoom ke sabse bada jod chahiye to kaisa tukda chhodna sabse achha? circularSum kitna aaya, aur kya lautaya?
>
> **4.** `[-3, -2, -3]` (sab minus) pe chala: circularSum kitna aaya? Wo kis tukde ka jod hai, usme kitne number bache? Sahi -2. To circularSum pe kab bharosa nahi?
>
> **5.** `[5, -3, 5]` pe bina ghoome: -3 ko beech se nikaal ke 5 + 5 = 10 le sakte? Wo lagaatar hai?
>
> **6.** minSum ko prefix jod se nikaala (5, 2, 7 me sabse chhota): kya aaya? -3 akela bhi to ek tukda hai, wo mila?
>
> **7.** max wale me "judo ya naya shuru" ki jagah hamesha judo: `[-3, 4, -1, 2]` pe maxSum kya aaya? Sahi 5.
>
> **8.** Jawab likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* all-negative pe bhi `max(maxK, total - minK)` (khaali tukda) · `[5,-3,5]` pe maxK = 10 socha (-3 skip) · minK prefix-sum se (min bhi Kadane)

**CODE**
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
> **Arpan bhai, copy nikaal.** Ye array bana: `[5, -1, 5]` (neeche index 0, 1, 2)
>
> **1. Pehle sawaal dekh, kya maang raha hai:** do lagaatar tukde chuno, dono khaali nahi, aur ek-doosre ko CHHUEIN nahi (koi index dono me nahi). Dono ke jod milake sabse bada total.
> e.g. [5] aur [5], beech ka -1 chhoda: 5 + 5 = 10.
>
> **2. Beech me ek DEEWAR: deewar ke left ka sabse bada tukda + right ka sabse bada tukda. Har deewar pe dobara dhoondhna mehenga, isliye pehle Kadane se chaar khaane bhar lo:**
> - maxEndingAtForLeft[i] = jo tukda i pe KHATAM ho, uska sabse bada jod (Kadane, aage se)
> - bestLeftPrefix[i] = 0..i me KAHIN bhi sabse bada (upar wale ka running max)
> - maxEndingAtForRight[i] = jo tukda i se SHURU ho, uska sabse bada jod (Kadane, peeche se)
> - bestRightPrefix[i] = i..n-1 me KAHIN bhi sabse bada (peeche se running max)
>
> Code ke kram me bhar (pehle maxEndingAtForLeft ka khaana, phir bestLeftPrefix, phir maxEndingAtForRight, phir bestRightPrefix):
>
> ```
> i | nums[i] | maxEndingAtForLeft | bestLeftPrefix | maxEndingAtForRight | bestRightPrefix
> --+---------+--------------------+----------------+---------------------+----------------
> 0 |         |                    |                |                     |
> 1 |         |                    |                |                     |
> 2 |         |                    |                |                     |
> ```
>
> Ab deewar chala. Har i pe:
> - deewar i ke theek BAAD khadi kar: left = 0..i, right = deewar ke baad ka hissa
> - left ka best + right ka best jod
> - ans = sabse bada jod
>
> ```
> i | bestForleft[i] | bestForRight[i + 1] | jod | ans
> --+----------------+---------------------+-----+----
>   |                |                     |     |
>   |                |                     |     |
> ```
>
> **3.** Chaaron helper ka pehla khaana (base) kis index pe bharoge, aur loop kis taraf chalega? ans shuru me kya?
>
> **4.** i = 0 pe `bestForRight[i + 1]` ki jagah `bestForRight[i]` joda: kitna aaya? Index 0 ka 5 kitni baar gina gaya?
>
> **5.** Deewar ka loop i = 2 tak chalaya: `bestForRight[i + 1]` kaunsa index padhta, array me hai? Aakhri deewar kahan khadi ho sakti hai?
>
> **6.** ans shuru me 0 rakha: `[-3, -1, -2]` pe kya aaya? Sahi -3.
>
> **7.** ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* sheet dekh ke seedha code (pehle copy) · aakhri loop ki had pe atka · `bestLeft[i] + bestRight[i]` (ek index do baar) · `ans = 0` (sab minus pe galat)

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


