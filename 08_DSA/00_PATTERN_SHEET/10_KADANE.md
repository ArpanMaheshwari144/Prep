# PATTERN 10: KADANE

Ek value aage le chalo (chalta jod, ab tak ka sasta, ab tak ka guna), aur har kadam pe sabse bada likhte chalo. Ek hi chakkar.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| ek baar kharido, baad me becho, sabse zyada munafa | ab tak ka sabse sasta yaad rakho | Buy Sell Stock |
| lagaatar tukde ka SABSE BADA jod | chalta jod, minus hua to 0 se phir shuru | Max Subarray |
| lagaatar tukde ka sabse bada GUNA | sabse bade ke saath sabse chhota bhi chalao | Max Product |
| sabse bada \|jod\| | Max Product hi, `*` ki jagah `+` | Max Absolute Sum |
| GOL array me sabse bada jod | seedha wala, aur total - sabse chhota tukda | Circular |
| DO tukde jo ek doosre ko na chhuein | har i pe deewar: left ka best + right ka best | 2 Non-Overlapping |

**Kab NAHI:** jod THEEK k maanga ho (kitne tukde / sabse lamba) to ye nahi, prefix sum + map (04).

---

## 1. BEST TIME TO BUY AND SELL STOCK ([LC-121](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** prices[i] = din i ka daam · **SHART:** ek din kharido, uske BAAD ke kisi din becho · **LAUTANA:** sabse ZYADA munafa, na ho to 0

```
Input:  prices = [7,1,5,3,6,4]
Output: 5        (1 me kharida, 6 me becha)
```

**Pehchaan:** har din ko bechne ka din maano. Tab ek hi sawaal bachta: peeche sabse sasta kab tha?
Har din peeche ke saare din dobara nahi dekhne, wo ek number saath le chalo.

**TEMPLATE**

```
int ans = INT_MIN;
int minSoFar = INT_MAX;                      pehla din hi ise badal de.  0 rakha to kabhi hilega hi nahi

for (int i = 0; i < prices.size(); i++)
    minSoFar = min(minSoFar, prices[i]);     min PEHLE, munafa BAAD: ulta kiya to pehle din 7 - INT_MAX
    ans = max(ans, prices[i] - minSoFar);    aaj becho:  i = 2 pe 5 - 1 = 4,   i = 4 pe 6 - 1 = 5

return ans < 0 ? 0 : ans;
```

[CODE](../10_KADANE/01_buy_sell_stock.cpp)

---

## 2. MAXIMUM SUBARRAY ([LC-53](https://leetcode.com/problems/maximum-subarray/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) · **SHART:** lagaatar tukda, kam se kam ek number · **LAUTANA:** sabse BADA jod

```
Input:  nums = [-2,1,-3,4,-1,2,1,-5,4]
Output: 6        ([4,-1,2,1])
```

**Pehchaan:** "sabse bada jod". Peeche ka jod minus ho gaya to wo aage sirf bojh hai: use chhodo, yahin se naya shuru.

**TEMPLATE**

```
int maxSum = INT_MIN;                        0 nahi: kam se kam ek number lena hai, [-1] ka jawab -1
int sum = 0;

for (auto &it : nums)
    sum += it;
    maxSum = max(maxSum, sum);               max PEHLE, 0 karna BAAD: ulta kiya to [-3,-1,-2] pe 0, sahi -1
    if (sum < 0)
        sum = 0;                             minus jod aage bojh hai, chhod do

return maxSum;
```

```
nums :  -2    1   -3    4   -1    2    1   -5    4
sum  :  -2    1   -2    4    3    5    6    1    5         maxSum 6
         0         0                                       minus hua, agla 0 se shuru
```

[CODE](../10_KADANE/03_max_subarray.cpp)

---

## 3. MAXIMUM PRODUCT SUBARRAY ([LC-152](https://leetcode.com/problems/maximum-product-subarray/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) · **SHART:** lagaatar tukda · **LAUTANA:** sabse BADA guna

```
Input:  nums = [-2,3,-4]
Output: 24        (poora array)
```

**Pehchaan:** "sabse bada guna". Max Subarray ki tarah minus wale ko chhod nahi sakte: minus x minus = plus,
aaj ka sabse CHHOTA guna kal sabse BADA ban sakta hai. Isliye dono saath chalao.

**TEMPLATE** (yahi aage Max Absolute Sum me copy hoga)

```diff
  int mini = 1;                                guna me 1 se kuch nahi badalta
  int maxi = 1;
  int ans = INT_MIN;                           0 nahi: [-2] ka jawab -2

  for (int i = 0; i < nums.size(); i++)
-     int temp = max({nums[i], mini * nums[i], maxi * nums[i]});
      mini = min({nums[i], mini * nums[i], maxi * nums[i]});
      maxi = temp;
      ans = max(ans, maxi);                    ans alag: aage 0 ya minus aaya to maxi gir jaata hai

  return ans;
```

Teen umeedwar: `nums[i]` akela (yahin se naya shuru), purana sabse chhota x ye, purana sabse bada x ye.

**Ye laal kyun:** naya max `temp` me kyun, seedha `maxi` me kyun nahi? Neeche wali `mini` ki line ko PURANA maxi chahiye. Seedha likh diya to mini naye maxi se ban jaata.

```
nums = -3 -3 -3                 i = 1 pe aate waqt:  mini -3,  maxi -3

temp ke saath      temp = 9,    mini = min(-3,  9,  -3 x -3 = 9)   = -3        sahi
seedha maxi me     maxi = 9,    mini = min(-3,  9,   9 x -3 = -27) = -27       index 1 tak -27 banta hi nahi
                   i = 2 pe  -27 x -3 = 81 ban gaya.   81 aata, sahi 9
```

```
nums = -2  3  -4

i = 0    mini -2     maxi -2
i = 1    mini -6     maxi 3           -6 ko phenka nahi, mini me rakha
i = 2    mini -12    maxi 24          wahi -6 x -4 = 24
```

[CODE](../10_KADANE/02_max_product_subarray.cpp)

---

## 4. MAXIMUM ABSOLUTE SUM OF ANY SUBARRAY ([LC-1749](https://leetcode.com/problems/maximum-absolute-sum-of-any-subarray/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) · **SHART:** lagaatar tukda, jod ka minus hata do · **LAUTANA:** aisa sabse BADA jod

```
Input:  nums = [2,-5,1,-4,3,-2]
Output: 8        ([-5,1,-4] = -8)
```

**Pehchaan:** \|jod\| sabse bade jod se bhi aa sakta hai, sabse chhote (bahut minus) jod se bhi. Dono chahiye = Max Product wala dhaancha.

**Upar MAX PRODUCT copy kar, `*` ki jagah `+`, bas:**

```
if (n == 1) return abs(nums[0]);
int mini = 0, maxi = 0, ans = 0;             1 nahi, 0: jod me 0 se kuch nahi badalta.  Product wala 1 raha
                                             to wo khud jud jaata: [3,-1,-1] pe 4 aata, sahi 3
ans = max(ans, max(abs(mini), abs(maxi)));   maxi akela nahi: jawab mini se bhi aata hai
```

```
nums = 2 -5 1 -4

i = 0    mini 2      maxi 2
i = 1    mini -5     maxi -3
i = 2    mini -4     maxi 1
i = 3    mini -8     maxi -3          abs(-8) = 8,  jawab mini se aaya
```

[CODE](../10_KADANE/04_max_abs_sum.cpp)

---

## 5. MAXIMUM SUM CIRCULAR SUBARRAY ([LC-918](https://leetcode.com/problems/maximum-sum-circular-subarray/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** GOL array (aakhri ke baad phir pehla), minus bhi · **SHART:** lagaatar tukda, khaali nahi · **LAUTANA:** sabse BADA jod

```
Input:  nums = [5,-3,5]
Output: 10        (aakhri 5, phir ghoom ke pehla 5)
```

**Pehchaan:** jawab do tarah ka ho sakta hai. Bina ghoome = seedha Max Subarray.
Ghoom ke = dono kinare liye, beech ka ek tukda CHHODA. Sabse zyada tab bachega jab beech ka SABSE CHHOTA tukda chhodo: `total - minSum`.

**TEMPLATE**

```diff
  maxKadaneK:                                  sum = maxSum = nums[0],  loop i = 1 se
      sum = max(sum + nums[i], nums[i]);       pichhle me judo ya akela naya shuru, jo bada.  Max Subarray
      maxSum = max(maxSum, sum);               wali hi baat, doosre roop me.       5   2   7       maxSum 7

  minKadaneK:                                  wahi, max ki jagah min.  Prefix jod se nahi nikalta
      sum = min(sum + nums[i], nums[i]);
      minSum = min(minSum, sum);                                                   5  -3   2       minSum -3

  maxSubarraySumCircular:
      totalSum = saare numbers ka jod          7
      int circularSum = totalSum - minSum;     7 - (-3) = 10
-     if (maxSum > 0)
          return max(circularSum, maxSum);     max(10, 7) = 10
      return maxSum;
```

**Ye laal kyun:** sab number minus hon to sabse chhota tukda POORA array hi hai. Use chhoda to kuch bacha hi nahi: `total - minSum` = 0 = khaali tukda, jo mana hai.

```
nums = -3 -2 -3

maxSum = -2        minSum = -8 (poora array)        totalSum = -8
circularSum = -8 - (-8) = 0                         0 kisi tukde ka jod nahi, kuch liya hi nahi

if na hota to max(0, -2) = 0 aata.   Sahi -2.
```

[CODE](../10_KADANE/08_max_circular_subarray.cpp)

---

## 6. 2 MAX-SUM NON-OVERLAPPING SUBARRAYS

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) · **SHART:** DO lagaatar tukde, dono khaali nahi, koi number dono me nahi (bagal-bagal chalega) · **LAUTANA:** dono ke jod ka sabse BADA total

```
Input:  nums = [1,2,-7,8,6,-4]
Output: 17        ([1,2] = 3  aur  [8,6] = 14)
```

**Pehchaan:** do tukde jo ek doosre ko na chhuein = beech me kahin ek DEEWAR. Deewar ke left ka sabse bada tukda + right ka sabse bada tukda.
Har deewar pe dono taraf dobara nahi dhoondhna: left ka best aur right ka best pehle se array me bhar lo.

**TEMPLATE** (paanch function, har ek me array `ans`)

```diff
  STEP 1  maxEndingAtForLeft                   i pe hi KHATAM hone wala best (Kadane, har index ka array me)
      ans[0] = nums[0];                        phir i = 1 se
      ans[i] = max(ans[i - 1] + nums[i], nums[i]);              1   3  -4   8  14  10

  STEP 2  bestLeftPrefix                       0..i me KAHIN bhi best = STEP 1 ka chalta max.   temp = STEP 1
      ans[0] = temp[0];                        phir i = 1 se
      ans[i] = max(ans[i - 1], temp[i]);                        1   3   3   8  14  14

  STEP 3  maxEndingAtForRight                  STEP 1 ka ulta: i se SHURU hone wala best
      ans[n - 1] = nums[n - 1];                phir i = n - 2 se 0 tak
      ans[i] = max(ans[i + 1] + nums[i], nums[i]);             10   9   7  14   6  -4

  STEP 4  bestRightPrefix                      STEP 2 ka ulta: i..n-1 me KAHIN bhi best.   temp = STEP 3
      ans[n - 1] = temp[n - 1];                phir i = n - 2 se 0 tak
      ans[i] = max(ans[i + 1], temp[i]);                       14  14  14  14   6  -4

  STEP 5  maxTwoNonOverlap                     deewar i ke theek baad
      int ans = INT_MIN;                       0 nahi: sab minus hon to jawab bhi minus
      for (int i = 0; i < n - 1; i++)          n - 1 se pehle ruko: neeche i + 1 array ke bahar na jaaye
-         ans = max(ans, bestForleft[i] + bestForRight[i + 1]);
```

> [!CAUTION]
> **YE LAAL KYUN: right wala `i + 1`, `i` nahi**
>
> Left wala 0..i ka best hai, right wala bhi i se shuru hua to index i dono tukdon me aa sakta hai.

```
bestForleft  :   1    3    3    8   14   14
bestForRight :  14   14   14   14    6   -4

i = 1    bestForleft[1] + bestForRight[2]  =  3 + 14  =  17       [1 2]  aur  [8 6],  sahi
i = 3    bestForleft[3] + bestForRight[3]  =  8 + 14  =  22       [8]  aur  [8 6]:  8 do baar gin gaya, galat
```

STEP 1 se STEP 2 kyun: STEP 1 sirf "i pe KHATAM" wala deta hai. Deewar ke left me best kahin bhi khatam ho sakta hai, isliye uska chalta max.

[CODE](../10_KADANE/07_two_max_nonoverlap_subarrays.cpp)
