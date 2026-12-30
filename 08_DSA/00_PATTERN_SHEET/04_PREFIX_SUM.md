# PATTERN 4: PREFIX SUM

Shuru se yahan tak ka jod chalta rakho. Kisi bhi tukde ka jod = abhi ka jod - peeche ka jod.

<ins>**`k` DIKHA TO BHAAGO MAT. PEHLE POOCHHO: YE `k` HAI KISKA?**</ins>

```
"har dabbe me k cookie, koi bache nahi"       k = DABBE ka       jod k se poora kate       yahan, remainder ka map
"jod theek k", minus bhi hain                 k = JOD ka         sum - k                   yahan, jod ka map
"lagaatar k din"                              k = WINDOW ki size                           02 SLIDING WINDOW
"k bulb badal sakte ho" / "k tarah ke"        k = CHHOOT ka                                02 SLIDING WINDOW
```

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
| kam se kam 2 number ka tukda, k se poora kate, HAI YA NAHI | map: rem -> pehla index, `mp[0] = -1` | Continuous Subarray Sum |
| kitne tukde ka sabse bada number theek K | deewar ka index, K ka index | Max == K |

**Kab NAHI:** jod SABSE BADA maanga = Kadane (10). Sab number positive aur jod ki had (>= / <=) = sliding window (02). Minus aate hi window nahi chalti, tab yahi.

---

# PARIVAAR 1: chalta jod, map nahi (1 se 3)

## 1. FIND PIVOT INDEX ([LC-724](https://leetcode.com/problems/find-pivot-index/))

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

## 2. PRODUCT OF ARRAY EXCEPT SELF ([LC-238](https://leetcode.com/problems/product-of-array-except-self/))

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

## 3. FIND THE HIGHEST ALTITUDE ([LC-1732](https://leetcode.com/problems/find-the-highest-altitude/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** gain[i] = agle point tak kitna chadha ya utra (minus bhi) · **SHART:** shuru altitude 0 se · **LAUTANA:** raaste ki sabse UNCHI altitude

```
Input:  gain = [-5,1,5,0,-7]
Output: 1

altitude:  0   -5   -4   1   1   -6         sabse bada 1
```

gain ka jod chalate jao, har kadam pe max lete jao.
max 0 se shuru, INT_MIN se nahi: shuru ki altitude 0 bhi ginti me hai.

[CODE](../04_PREFIX_SUM/02_highest_altitude.cpp)

---

# PARIVAAR 2: chalta jod + map (4 se 8)

## 4. SUBARRAY SUM EQUALS K ([LC-560](https://leetcode.com/problems/subarray-sum-equals-k/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** lagaatar tukda, jod THEEK k · **LAUTANA:** KITNE tukde

```
Input:  nums = [4,2,5], k = 7
Output: 1        ([2,5])
```

**Ye Two Sum hi hai.**

```
Two Sum       2   +   7      =   9          target = 9,   7 pe khade ho,    chahiye  target - nums[i]
yahan       | 4 | + | 2 5 |  =  11          sum = 11,     tukda k = 7,      chahiye  ____
```

Two Sum me do number mil ke target bante the. Yahan do HISSE mil ke sum bante hain: aage chhoota hua + tukda.
Target ki jagah sum (shuru se yahan tak ka jod), nums[i] ki jagah k. Jo nikla, use map me dhoondho.

```
map me kya      Two Sum:  mp[nums[i]] = i       index maanga tha
                yahan:    mp[sum]++             KITNE maanga hai, isliye ginti

mp[0] kyun      k = 6 pe chala ke dekh:   4 2 | 5       sum 6 pe aaya, 6 - 6 = 0 chahiye.
                tukda bilkul shuru se hai, aage kuch chhoota hi nahi.  Ye 0 map me pehle se na ho to [4,2] ginne se rah jaata
```

**Pehchaan:** "kitne tukde" + "jod theek k" + minus number.
Sliding window nahi: window tab chalti jab andar lene se jod badhe aur nikaalne se ghate. Minus aate hi ye toot jaata, jod bada ho gaya to left se nikaalun ya rukun (aage ka minus khud ghata dega), koi batane wala nahi.

**TEMPLATE** (yahi aage Divisible, XOR, Longest me copy hoga)

```
unordered_map<int, int> mp;                  sum -> kitni baar bana
int sum = 0, count = 0;
mp[0] = ____;                                k = 6 pe [4,2] ginna chahiye

for (int i = 0; i < nums.size(); i++)
    sum += ____;
    count += mp[ ____ ];
    mp[ ____ ]++;                            dhoondhne ke BAAD
return count;
```

[CODE](../04_PREFIX_SUM/07_subarray_sum_k.cpp)

---

## 5. SUBARRAY SUMS DIVISIBLE BY K ([LC-974](https://leetcode.com/problems/subarray-sums-divisible-by-k/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** lagaatar tukda, jod k se POORA KATE · **LAUTANA:** KITNE tukde

```
Input:  nums = [2,4,1,3], k = 5
Output: 2        ([4,1] aur poora [2,4,1,3])
```

**Hashing (03) ka PAIRS DIVISIBLE BY K hi hai, bas:**

```
              Pairs                      Divisible

maanga        kitni JODI                 kitne TUKDE
rem           it ka rem                  sum += it,  phir sum ka rem        (formula wahi)
dhoondho      mp[(k - rem) % k]          mp[rem]
rakho         mp[rem]++                  mp[rem]++
shuru me      khaali map                 mp[0] = 1
```

`k - rem` wahan isliye kyunki pair dhoondhna tha. Yahan pair nahi, isliye seedha `rem`.

[CODE](../04_PREFIX_SUM/04_subarray_sums_div_k.cpp)

---

## 6. COUNT SUBARRAYS WITH XOR K ([GFG](https://www.geeksforgeeks.org/problems/count-subarray-with-given-xor/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + k · **SHART:** lagaatar tukda, saare number ka XOR THEEK k · **LAUTANA:** KITNE tukde

```
Input:  nums = [4,2,2,6,4], k = 6
Output: 4        ([4,2], [2,2,6], [6], [4,2,2,6,4])
```

**Upar wala SUBARRAY SUM K hi hai, bas:**

```
              Sum K                     XOR K

maanga        tukde ka JOD k            tukde ka XOR k
jodo          sum += it                 xorr ^= it
dhoondho      mp[sum - k]               mp[xorr ^ k]
rakho         mp[sum]++                 mp[xorr]++
shuru me      mp[0] = 1                 mp[0] = 1
```

`+` ka ulta `-` hota hai. XOR ka ulta khud XOR hota hai (Single Number me `x ^ x = 0`), isliye ghatane ki jagah bhi `^`.

[CODE](../04_PREFIX_SUM/05_subarray_xor_k.cpp)

---

## 7. LONGEST SUBARRAY WITH SUM K ([GFG](https://www.geeksforgeeks.org/problems/longest-sub-array-with-sum-k0809/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** lagaatar tukda, jod THEEK k · **LAUTANA:** sabse LAMBE ki length, na mile to 0

```
Input:  nums = [1,-1,5,-2,3], k = 3
Output: 4        ([1,-1,5,-2])
```

**Upar wala SUBARRAY SUM K hi hai. Bas count nahi, ans:**

```
ans = max(ans, i - mp[sum - k])              sum - k map me ho tabhi
```

`i` me se ghatana hai, to map me kitni baar nahi, INDEX rakho. Usi se do line badalti hain:

```
mp[0] = -1                                   loop se PEHLE. Kuch lene se pehle ka jod 0, wo index 0 se bhi ek pehle
mp[sum] = i                                  pehli baar aaya ho tabhi: index jitna peeche, tukda utna lamba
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

## 8. CONTINUOUS SUBARRAY SUM ([LC-523](https://leetcode.com/problems/continuous-subarray-sum/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (0 ya bade) + k · **SHART:** lagaatar tukda, kam se kam DO number, jod k se poora kate · **LAUTANA:** hai ya nahi, true / false

```
Input:  nums = [23,2,4,6,7], k = 6
Output: true        ([2,4])
```

**Do sawaal ka milaap: DIVISIBLE se remainder, LONGEST se index**

```
              Divisible            Longest                  ye

map me        rem                  sum                      rem
saath me      kitni baar           pehla index              pehla index
shuru me      mp[0] = 1            mp[0] = -1               mp[0] = -1
jawab         count += mp[rem]     max(ans, i - index)      i - index >= 2  to true
```

rem pehle se map me ho to index mat badlo: jitna purana index, utna lamba tukda.

[CODE](../04_PREFIX_SUM/09_continuous_subarray_sum.cpp)

---

# AKELA: Max == K (9)

## 9. COUNT SUBARRAYS WITH MAX == K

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
