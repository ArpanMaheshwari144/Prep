# PATTERN 4: PREFIX SUM

Shuru se yahan tak ka jod chalta rakho. Kisi bhi tukde ka jod = abhi ka jod - peeche ka jod.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| left ka jod = right ka jod | totalSum + chalta leftSum | Pivot Index |
| khud ko chhod ke sabka guna, division mana | left ka guna x right ka guna | Product Except Self |
| chalte jod ka sabse bada | `sum +=`, phir max | Highest Altitude |
| KITNE tukde ka jod theek k, minus bhi hain | map: jod -> kitni baar, `mp[0] = 1` | Subarray Sum K |
| kitne tukde k se poore kat-te | map: rem -> kitni baar | Divisible by K |
| kitne tukde ka XOR k | map: xor -> kitni baar | XOR K |
| SABSE LAMBA tukda, jod theek k | map: jod -> pehla index, `mp[0] = -1` | Longest Sum K |
| sabse lamba tukda jisme do cheez BARABAR (jeet / haar) | ek ko +1, doosre ko -1, phir Longest Sum K, k = 0 | Longest Sum K |
| kitne tukde ka sabse bada number theek K | deewar ka index, K ka index | Max == K |

**Kab NAHI:** jod SABSE BADA maanga = Kadane (10). Sab number positive aur jod ki had (>= / <=) = sliding window (02). Minus aate hi window nahi chalti, tab yahi.

---

## 1. FIND PIVOT INDEX (LC-724)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **SHART:** left ke sab ka jod = right ke sab ka jod, us index ka apna number kisi taraf nahi · **LAUTANA:** PEHLA aisa index, na mile to -1

```
Input:  nums = [1,7,3,6,5,6]
Output: 3        (left 1 + 7 + 3 = 11, right 5 + 6 = 11)
```

**Pehchaan:** "left ka jod = right ka jod". Right ka jod alag se nahi nikaalna: total me se left aur khud ko ghata do.

```
total = 28

i    khud    left              right
0     1       0       28 -  0 - 1 = 27
1     7       1       28 -  1 - 7 = 20
2     3       8       28 -  8 - 3 = 17
3     6      11       28 - 11 - 6 = 11        barabar, return 3
```

**TEMPLATE** (yahi soch aage Product Except Self me: pehle use karo, phir apna jodo)

```
int totalSum = saare numbers ka jod;
int leftSum = 0;

for (int i = 0; i < nums.size(); i++)
    int rightSum = totalSum - leftSum - nums[i];     total me se left hatao, khud ko hatao
    if (leftSum == rightSum) return i;
    leftSum += nums[i];                      jaanch ke BAAD, warna pivot khud left me gin jaata

return -1;
```

[CODE](../04_PREFIX_SUM/01_pivot_index.cpp)

---

## 2. PRODUCT OF ARRAY EXCEPT SELF (LC-238)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **SHART:** division nahi lagana, O(n) · **LAUTANA:** naya array, ans[i] = nums[i] ko chhod ke baaki sabka guna

```
Input:  nums = [1,2,3,4]
Output: [24,12,8,6]
```

**Pehchaan:** "khud ko chhod ke" = mere left wale sab x mere right wale sab.
Sabka guna nikaal ke khud se bhaag dena mana hai (aur 0 ho to bhaag chalta bhi nahi).

**TEMPLATE** = Pivot wali soch (pehle likho, phir apna milao), jod ki jagah guna, aur do baar: left se, phir right se

```
int n = nums.size();
vector<int> left(n, 1), right(n, 1), ans(n, 1);

int prod = 1;                                index 0 ke left me koi nahi, guna me 1 se kuch nahi badalta
for (int i = 0; i < n; i++)
    left[i] = prod;                          PEHLE likho, phir guna: khud andar nahi ghusna chahiye
    prod *= nums[i];                         left  =  1   1   2   6

prod = 1;                                    wapas 1, warna left ka bacha 24 saath chala jaata
for (int i = n - 1; i >= 0; i--)
    right[i] = prod;
    prod *= nums[i];                         right =  24  12  4   1

for (int i = 0; i < n; i++)
    ans[i] = left[i] * right[i];             24  12  8  6
return ans;
```

Extra jagah O(1) maange to: left ko seedha ans me likho, right wale chakkar me `ans[i] *= prod`.

[CODE](../04_PREFIX_SUM/03_product_except_self.cpp)

---

## 3. FIND THE HIGHEST ALTITUDE (LC-1732)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** gain[i] = agle point tak kitna chadha ya utra (minus bhi) · **SHART:** shuru altitude 0 se · **LAUTANA:** raaste ki sabse UNCHI altitude

```
Input:  gain = [-5,1,5,0,-7]
Output: 1        (altitude: 0  -5  -4  1  1  -6)
```

**Pehchaan:** altitude = gain ka chalta jod. Bas uska sabse bada.

**TEMPLATE**

```
int sum = 0;
int maxi = 0;                                INT_MIN nahi: shuru ki altitude 0 bhi ginti me hai.
                                             [-4,-3,-2,-1,4,3,2] pe INT_MIN se -1 aata, sahi 0
for (int i = 0; i < gain.size(); i++)
    sum += gain[i];
    maxi = max(maxi, sum);

return maxi;
```

[CODE](../04_PREFIX_SUM/02_highest_altitude.cpp)

---

## 4. SUBARRAY SUM EQUALS K (LC-560)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** lagaatar tukda, jod THEEK k · **LAUTANA:** KITNE tukde

```
Input:  nums = [1,2,3], k = 3
Output: 2        ([1,2] aur [3])
```

**Pehchaan:** "kitne tukde" + "jod theek k" + minus number.
Sliding window nahi: window tab chalti jab andar lene se jod badhe aur nikaalne se ghate. Minus aate hi ye toot jaata, jod bada ho gaya to left se nikaalun ya rukun (aage ka minus khud ghata dega), koi batane wala nahi.
Isliye: har index pe poochho, "peeche kahan-kahan jod `sum - k` tha?" Wahan ke BAAD se yahan tak ka tukda theek k ka hai.

**TEMPLATE** (yahi aage Divisible, XOR, Longest me copy hoga)

```diff
  unordered_map<int, int> mp;                  shuru se yahan tak ka jod  ->  kitni baar bana
  int sum = 0, count = 0;
- mp[0] = 1;

  for (int i = 0; i < nums.size(); i++)
      sum += nums[i];
      count += mp[sum - k];                    sum - k, k - sum nahi (neeche dekh)
      mp[sum]++;                               PEHLE dhoondho, PHIR apna daalo.  Ulta kiya to [1], k = 0 pe
                                               sum - k = 1 khud hi map me mil jaata: 1 aata, sahi 0
  return count;
```

**Ye laal kyun:** kuch bhi lene se PEHLE ka jod 0 hai. Wo bhi ek "peeche ka jod" hai, index -1 pe khada, aur ek baar ban chuka hai. Map me ginti rakhte hain, isliye 1.

```
index :   -1     0     1     2
nums  :          1     2     3           k = 3
sum   :    0     1     3     6

i = 1    sum 3,   3 - 3 = 0 chahiye      wo index -1 wala 0 hai     ->  [1 2]   (shuru se yahan tak)
i = 2    sum 6,   6 - 3 = 3 chahiye      index 1 pe bana tha        ->  [3]

mp[0] = 1 na ho to shuru se shuru hone wala [1 2] chhoot jaata:  1 aata, sahi 2.
```

**`sum - k` kyun, `k - sum` kyun nahi**

```
tukde ka jod  =  abhi ka sum  -  peeche ka sum  =  k        to        peeche ka sum  =  sum - k

Two Sum me "target - x" dhoondhte the.  Yahan ulta hai: bada (abhi ka sum) pehle, usme se k ghatao.
```

[CODE](../04_PREFIX_SUM/07_subarray_sum_k.cpp)

---

## 5. SUBARRAY SUMS DIVISIBLE BY K (LC-974)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** lagaatar tukda, jod k se POORA KATE · **LAUTANA:** KITNE tukde

```
Input:  nums = [1,2,3], k = 3
Output: 3        ([3], [1,2], [1,2,3])
```

**Pehchaan:** "kitne tukde" + "k se poora kate" = Subarray Sum K hi, bas map me jod nahi, jod ka rem.

**Upar SUBARRAY SUM K copy kar, bas:**

```
int rem = (sum % k + k) % k;                 rem chalte SUM ka, ek number ka nahi.
                                             + k: C++ me minus ka % minus aata (-1 % 3 = -1), key galat banti
count += mp[rem];                            sum - k nahi, WAHI rem dhoondho
mp[rem]++;
```

**WAHI rem kyun**

```
nums = 4 5 0,  k = 5

i = 0    sum 4     rem 4
i = 1    sum 9     rem 4      wahi rem pehle bhi aaya.  Ghataya to rem kat gaya:  9 - 4 = 5,  [5] poora kata

do jagah ka rem same  =  beech ke tukde ka jod k se poora kat-ta hai.
mp[0] = 1 yahan bhi:  rem 0 = shuru se yahan tak ka jod khud kat gaya.  [5], k = 5 pe iske bina 0 aata, sahi 1
```

[CODE](../04_PREFIX_SUM/04_subarray_sums_div_k.cpp)

---

## 6. COUNT SUBARRAYS WITH XOR K

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + k · **SHART:** lagaatar tukda, saare number ka XOR THEEK k · **LAUTANA:** KITNE tukde

```
Input:  nums = [4,2,2,6,4], k = 6
Output: 4        ([4,2], [2,2,6], [6], [4,2,2,6,4])
```

**Pehchaan:** "kitne tukde" + "XOR theek k" = Subarray Sum K hi, bas jod ki jagah XOR.

**Upar SUBARRAY SUM K copy kar, bas:**

```
xorr ^= it;                                  sum += ki jagah
count += mp[xorr ^ k];                       sum - k ki jagah.  XOR me "ghatana" bhi XOR hi hai:  x ^ x = 0
mp[xorr]++;
```

```
beech ka XOR  =  abhi ka ^ peeche ka  =  k        to        peeche ka  =  abhi ka ^ k

index 3 pe:   xorr = 4 ^ 2 ^ 2 ^ 6 = 2,    2 ^ 6 = 4,    4 pehle 2 baar bana (index 0 aur 2 pe)
              count += 2      ->      [2 2 6]  aur  [6]
```

[CODE](../04_PREFIX_SUM/05_subarray_xor_k.cpp)

---

## 7. LONGEST SUBARRAY WITH SUM K

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** lagaatar tukda, jod THEEK k · **LAUTANA:** sabse LAMBE ki length, na mile to 0

```
Input:  nums = [1,-1,5,-2,3], k = 3
Output: 4        ([1,-1,5,-2])
```

**Pehchaan:** "sabse lamba" + "jod theek k" + minus = Subarray Sum K, bas ginti nahi, length chahiye.
Length ke liye ye jaanna hai ki `sum - k` KAHAN bana tha. To map me "kitni baar" ki jagah INDEX.

**Upar SUBARRAY SUM K copy kar, bas map me ginti nahi, index:**

```diff
  unordered_map<int, int> mp;                  jod  ->  wo jod PEHLI baar kis index pe bana
- mp[0] = -1;

  if (mp.count(sum - k))                       count() se poochho: seedha mp[sum - k] padha to na hone pe 0
      ans = max(ans, i - mp[sum - k]);         milta, jo index 0 jaisa dikhta.   + 1 nahi (neeche dekh)
  if (!mp.count(sum))                          sirf PEHLI baar likho: shuru jitna peeche, tukda utna lamba
      mp[sum] = i;
  return ans;                                  ans 0 se shuru
```

**Ye laal kyun:** Sum K me map ginti rakhta tha, isliye `mp[0] = 1`. Yahan map INDEX rakhta hai, aur jod 0 index -1 pe khada tha. `1` copy reh gaya to length galat.

```
index :   -1     0     1     2     3     4
nums  :          1    -1     5    -2     3          k = 3
sum   :    0     1     0     5     3     6

i = 3    sum 3,   3 - 3 = 0,   wo index -1 pe       length = 3 - (-1) = 4     [1 -1 5 -2], ungli se gino: chaar

mp[0] = 0 rakhte to 3 - 0 = 3, ek kam.      mp[0] = 1 reh jaata to 3 - 1 = 2.
+ 1 nahi lagta: map wala index tukde me shaamil nahi, tukda uske BAAD se shuru hota hai.
```

**Pehla index hi kyun rakhte**

```
i = 1    sum phir 0 bana.   mp[0] pehle se -1 hai, use mat chhedo.
         likh dete to mp[0] = 1,   phir i = 3 pe length 3 - 1 = 2.   Sahi 4.
```

**"Jeet aur haar BARABAR wala sabse lamba tukda" bhi yahi hai**

```
nateeja :   J   J   J   H   H   J   H            J = +1,  H = -1,  k = 0
sum     :   1   2   3   2   1   2   1
            ^                       ^
            yahan 1                 phir 1        beech me +1 aur -1 barabar kat gaye,  length 6 - 0 = 6
```

Window yahan nahi chalti: J aaya to left badhaun ya right, koi batane wala nahi, +1 aur -1 dono hain.

[CODE](../04_PREFIX_SUM/08_longest_subarray_sum_k.cpp)

**Chaaron bhai ek nazar me**

| | Sum K | Divisible by K | XOR K | Longest Sum K |
|---|---|---|---|---|
| maanga kya | kitne, jod k | kitne, k se kate | kitne, XOR k | sabse lamba, jod k |
| map ki key | sum | rem | xorr | sum |
| map ki value | kitni baar | kitni baar | kitni baar | pehla index |
| shuru me | `mp[0] = 1` | `mp[0] = 1` | `mp[0] = 1` | `mp[0] = -1` |
| dhoondho kya | `mp[sum - k]` | `mp[rem]` | `mp[xorr ^ k]` | `mp.count(sum - k)` |
| jawab | `count +=` wo ginti | `count +=` wo ginti | `count +=` wo ginti | `max(ans, i - index)` |
| apna daalo | `mp[sum]++` | `mp[rem]++` | `mp[xorr]++` | pehli baar ho tabhi `mp[sum] = i` |

---

## 8. COUNT SUBARRAYS WITH MAX == K

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + K · **SHART:** lagaatar tukda, sabse bada number THEEK K · **LAUTANA:** KITNE tukde

```
Input:  arr = [8,2,1,3,4,5,1,10], K = 3
Output: 3        ([2,1,3], [1,3], [3])
```

**Pehchaan:** "subarray" dekh ke window ya "max" dekh ke stack mat pakdo, ek seedha chakkar kaafi hai.
K se bada number = DEEWAR, tukda use chhoo nahi sakta. Aur tukde me ek K hona zaroori hai, warna max K se chhota.

**TEMPLATE**

```
int lastWall = -1, lastK = -1;               aakhri deewar ka index, aakhri K ka index.
                                             -1 = array ke theek bahar.  0 rakha to [3,3] pe 1 aata, sahi 3
long long count = 0;                         tukde bahut ban sakte hain, int me nahi samaate

for (int i = 0; i < arr.size(); i++)
    if (arr[i] > K) lastWall = i;            INDEX rakho, number nahi: neeche index hi ghatane hain
    if (arr[i] == K) lastK = i;              dono PEHLE badlo, phir gino.  Ulta: [1,3], K = 3 pe 0, sahi 2
    if (lastK > lastWall)                    K deewar ke BAAD aaya ho tabhi.  Ye if na ho to minus jud jaata
        count += lastK - lastWall;           i pe khatam hone wale tukde (neeche dekh)

return count;
```

**`lastK - lastWall` kya gin raha hai**

```
index :  0   1   2   3   4   5   6   7
arr   :  8   2   1   3   4   5   1   10          K = 3

i = 3    lastWall 0,  lastK 3      tukda i pe khatam ho, 3 ko andar rakhe, 8 ko na chhue:
                                   shuru index 1, 2 ya 3 se   =   3 - 0   =   3        [2 1 3]  [1 3]  [3]
i = 4    4 > 3,  lastWall 4        3 ab deewar ke peeche reh gaya.   3 > 4 nahi, kuch nahi juda
i = 6    lastK 3,  lastWall 5      if na hota to 3 - 5 = -2 jud jaata
```

[CODE](../04_PREFIX_SUM/06_count_subarrays_max_k.cpp)
