# PATTERN 2: SLIDING WINDOW

Lagaatar tukda (subarray / substring): j se ek-ek andar lo, window bigde to i se bahar nikaalo. Har element ek baar aata, ek baar jaata.

## Sawaal dekh ke pehchaan

> [!IMPORTANT]
> $\color{red}{\textbf{SABSE PEHLE: number me MINUS hai aur JOD ki shart hai? Window NAHI.}}$ Seedha prefix sum + map (04).
> `3 4 -7 3 1 3`, jod theek 7: 3 + 4 = 7 mila, phir -7 aaya to jod 0. Ab i badhaun ya j? Window bata hi nahi sakti.
> (Size k pehle se diya ho to minus me bhi window chalti.)
>
> **YAHAN RUKO. Sliding Window kahani me chhupti hai. Kahani se bas do cheez nikaalo:**
>
> 1. **LAUTANA kya hai?** sabse lamba, sabse chhota, kitne, ya size k pehle se diya. Isse table mili.
> 2. **SHART kya hai?** Isse us table ki line mili.
>
> Dono se pehle: tukda LAGAATAR hona chahiye.

**1. SABSE LAMBA lautana hai** : `while (kharab)` nikaalo, length while ke BAAD

| Kahani me aise aayega | Kharab kab | Sawaal |
|---|---|---|
| koi cheez dobara na aaye | jo abhi aaya wo do baar | No-Repeat |
| k badal ke sab ek jaise karne hain | length - sabse zyada wala `> k` | Replacement |
| k kharab din (0) chal jaayenge | 0 ki ginti `> k` | Ones III |
| sirf 2 ya k TARAH ki cheez rakh sakte | `mp.size() > k` | Fruit, K Distinct |
| kharcha budget ke andar | kharcha `> budget` | Budget |
| dono KINARON se uthao, jod theek x, kam se kam cheez | beech ka jod `> total - x` | Reduce X |

**2. SABSE CHHOTA lautana hai** : `while (theek)` nikaalo, length while ke ANDAR

| Kahani me aise aayega | Theek kab | Sawaal |
|---|---|---|
| kam se kam kitne lagaatar din me target poora | `sum >= target` | Min Size Sum |
| sabse chhota hissa jisme list ki SAARI cheez hon | `count == 0` | Min Window |

**3. KITNE lautana hai** : yahin sabse zyada phisalta hai, shart ka ek shabd ginti badal deta

| Kahani me aise aayega | Ginti | Sawaal |
|---|---|---|
| $\color{red}{\textbf{THEEK / EXACTLY}}$ k tarah ki, **theek** k mirchi wali | $\color{red}{\textbf{(k tak) - (k - 1 tak)}}$ | K Different |
| k SE KAM, k TAK | `count += j - i + 1` | Product |
| a, b, c teeno KAM SE KAM ek-ek baar | `ans += i` | All Three |

**4. SIZE pehle se diya hai** : `while` nahi, `if`. Ek aaya to ek hi gaya

| Kahani me aise aayega | Window me kya | Sawaal |
|---|---|---|
| lagaatar k din ka sabse bada jod | jod | Max Sum of K |
| dono KINARON se k card uthao | beech ke `n - k` ka sabse KAM jod | Cards |
| akshar wahi, order koi bhi (size = us string ki length) | ginti ka map | Anagrams, Permutation |
| har k din ka sabse BADA number | deque | Window Max |
| wahi number k kadam ke andar dobara? | pichhle k ka set | Duplicate II |

---

# PARIVAAR 1: `while (KHARAB)` nikaalo

Kaam ek hi: window kharab hui to left se nikaalo, jawab while ke BAAD likho (length, ya 6 aur 7 me ginti). Sawaal badalne pe sirf ye badalta hai ki "kharab" kya hai.

## 1. LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS (LC-3)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string · **SHART:** lagaatar tukda, koi character repeat nahi · **LAUTANA:** sabse LAMBE ki length, khaali string pe 0

```
Input:  s = "abcabcbb"
Output: 3        ("abc")
```

**Pehchaan:** lagaatar tukda + "sabse lamba" = window. Jo character abhi aaya wahi do baar ho gaya = kharab.

**TEMPLATE** (parivaar 1 ke baaki sab isi ki copy hain)

```
unordered_map<char, int> mp;                 window me kaun kitni baar
int ans = INT_MIN, i = 0, j = 0;

while (j < s.size())
    mp[s[j]]++;
    while (mp[s[j]] > 1)                     kharab = jo abhi aaya wahi do baar.  while kyun: neeche
        mp[s[i]]--;                          0 pe erase nahi chahiye: shart mp[s[j]] dekhti, mp.size() nahi
        i++;                                 ghatane ke BAAD, warna s[i] agla character ban jaata
    ans = max(ans, j - i + 1);               while ke BAAD, bina if: while ruka matlab window ab theek hai
    j++;

return ans == INT_MIN ? 0 : ans;             khaali string pe loop chala hi nahi, to 0
```

**`if` kyun nahi, `while` kyun**

```
s = a b b a,   j = 2 (doosra b aaya)

[a b b]    b do baar, a nikla       ->  a [b b]    b ab bhi do baar, purana b nikla  ->  a b [b]    theek

ek aaya, DO nikle.  if hota to a [b b] pe hi ruk jaata, aur aage [b b a] = 3 likh deta.  Sahi 2.
```

[CODE](../02_SLIDING_WINDOW/03_longest_no_repeat.cpp)

---

## 2. LONGEST REPEATING CHARACTER REPLACEMENT (LC-424)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string + k · **SHART:** lagaatar tukda, koi bhi k TAK character badal ke sab same · **LAUTANA:** sabse LAMBE ki length

```
Input:  s = "AABABBA", k = 1
Output: 4        ("AABA" me ek B ko A banaya)
```

**Pehchaan:** "sabse lambi" + "k badal sakte" = window. Window me jo sabse zyada baar hai use rakho, baaki sab badlo.

**Upar NO-REPEAT copy kar, bas kharab tab jab k se zyada badalne padein:**

```
int maxLen = INT_MIN, maxFreq = INT_MIN;
mp[s[j]]++;
maxFreq = max(maxFreq, mp[s[j]]);            window me sabse zyada wala kitni baar aaya

while (j - i + 1 - maxFreq > k)              length - maxFreq = kitne badalne padenge.  k se zyada = kharab
    mp[s[i]]--;
    if (mp[s[i]] == 0) mp.erase(s[i]);
    i++;                                     yahan maxFreq ghatana NAHI (neeche dekh)

if (j - i + 1 - maxFreq <= k)                NO-REPEAT me ye if nahi tha.  Yahan bhi hamesha sach hota hai:
    maxLen = max(maxLen, j - i + 1);         while isi shart ko theek karke nikla hai
return maxLen;
```

**Character nikla, phir bhi `maxFreq` ghataya nahi. Galat kyun nahi hota**

```
"AABABBA", k = 1

j = 3   [A A B A]        maxFreq 3,   4 - 3 = 1 <= 1                    maxLen 4
j = 4   [A A B A B]      5 - 3 = 2 > 1,  A nikla                        window [A B A B]
        [A B A B] me asli sabse zyada 2 hai, par maxFreq 3 hi raha
        4 - 3 = 1 <= 1,  max(4, 4) = 4                                  kuch nahi badla

Purana maxFreq zyada se zyada wahi length dobara likhwata hai jo pehle mil chuki.
maxLen 5 tabhi banega jab koi character sach me 4 baar aaye, aur tab maxFreq khud 4 ho jaata.
```

[CODE](../02_SLIDING_WINDOW/04_char_replacement.cpp)

---

## 3. MAX CONSECUTIVE ONES III (LC-1004)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** 0 / 1 ka array + k · **SHART:** lagaatar tukda, k TAK zero ko 1 bana ke sab 1 · **LAUTANA:** sabse LAMBE ki length

```
Input:  nums = [1,1,1,0,0,0,1,1,1,1,0], k = 2
Output: 6        (index 4 se 9: do zero badle)
```

**Pehchaan:** "sabse lambi" + "k zero badal sakte" = window jisme zero k tak hon.
LC-424 wala `maxFreq` yahan nahi: wahan KOI BHI character badal sakte the, yahan sirf 0 ko 1.
`[0,0,0,1]`, k = 1 pe wo code 4 deta, sahi 2.

**Upar NO-REPEAT copy kar, bas map ki jagah zero ki ek ginti:**

```
int zeroCount = 0;                           map nahi: kharab hai ya nahi, ye zero ki ginti hi bata deti
if (nums[j] == 0) zeroCount++;               mp[s[j]]++ ki jagah

while (zeroCount > k)                        kharab = zero k se zyada
    if (nums[i] == 0) zeroCount--;           har baar nahi: 0 nikla tabhi ghatao
    i++;

ans = max(ans, j - i + 1);                   bina if.  Zero k se KAM hon to bhi window theek hai:
                                             "== k" ka if lagaya to [1,1,0], k = 2 pe 0 aata, sahi 3
```

[CODE](../02_SLIDING_WINDOW/05_max_consecutive_ones_III.cpp)

---

## 4. FRUIT INTO BASKETS (LC-904)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** har ped ka fruit type, 2 basket (ek basket me ek hi type) · **SHART:** lagaatar ped, 2 TAK alag type · **LAUTANA:** sabse LAMBE tukde ki length

```
Input:  fruits = [0,1,2,2]
Output: 3        ([1,2,2])
```

**Pehchaan:** kahani hata do: "sabse lamba tukda jisme zyada se zyada 2 alag type".

**Upar NO-REPEAT copy kar, bas kharab tab jab 2 se zyada type:**

```
mp[fruits[j]]++;

while (mp.size() > 2)                        mp.size() = window me kitne alag type
    mp[fruits[i]]--;
    if (mp[fruits[i]] == 0)                  ginti 0 = ye type window me raha hi nahi, key hatao.
        mp.erase(fruits[i]);                 Na hatao to size 3 hi rehta, while rukta nahi, i bahar
    i++;
```

[CODE](../02_SLIDING_WINDOW/06_fruit_into_baskets.cpp)

---

## 5. LONGEST SUBSTRING WITH AT MOST K DISTINCT CHARACTERS (LC-340)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string + k · **SHART:** lagaatar tukda, k TAK alag character · **LAUTANA:** sabse LAMBE ki length

```
Input:  s = "eceba", k = 2
Output: 3        ("ece")
```

**Pehchaan:** Fruit hi hai, 2 basket ki jagah k.

**Upar FRUIT copy kar, bas:**

```
while (mp.size() > k)                        2 ki jagah k
```

[CODE](../02_SLIDING_WINDOW/10_longest_k_distinct.cpp)

---

## 6. SUBARRAYS WITH K DIFFERENT INTEGERS (LC-992)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + k · **SHART:** lagaatar tukda, THEEK k alag number · **LAUTANA:** KITNE tukde

```diff
- KITNE + EXACTLY K alag   ->   seedhi window toot jaati hai   ->   (K tak)  -  (K - 1 tak)

  "theek" shabd in do me bhi aata hai, par yahan K - 1 NAHI lagana:
  sabse LAMBA tukda jiska JOD theek 7   ->   window, andar if (sum == 7)       REDUCE X, neeche 9
  KITNE tukde jinka JOD theek 7         ->   prefix sum + map                  SUBARRAY SUM K, file 04
```

```
Input:  nums = [1,2,1,2,3], k = 2
Output: 7        ([1,2] [2,1] [1,2] [2,3] [1,2,1] [2,1,2] [1,2,1,2])
```

**Pehchaan:** $\color{red}{\textbf{KITNE + THEEK k alag}}$

- **"Theek k" pe seedhi window nahi banti:** tay hi nahi ki kab chhoti karni hai. `> k` ko `>= k` karke dekho: `[1 2 1]`, k = 2 pe window akele `[1]` tak sikud jaati, `[1 2 1]` aur `[2 1]` kabhi ginte hi nahi.
- **"k TAK" pe saaf tay hai:** k se zyada hua to chhoti karo.
- $\color{orange}{\textbf{To k TAK wala do baar banao, aur ghatao.}}$

**TEMPLATE** = theek upar wala K DISTINCT, bas lambai ki jagah ginti, aur do baar bulao

```diff
  int atMostK(vector<int> &fruits, int k)      0 se k TAK alag number wale saare tukde gino
      int i = 0, j = 0, count = 0;             0 se shuru, INT_MIN nahi: ye GINTI hai, neeche += hota hai
      unordered_map<int, int> mp;
      while (j < fruits.size())
          mp[fruits[j]]++;
          while (mp.size() > k)                k se zyada alag = kharab
              mp[fruits[i]]--;
              if (mp[fruits[i]] == 0) mp.erase(fruits[i]);
              i++;
          count += j - i + 1;                  BAS YE BADLA (max ki jagah): j pe KHATAM hone wale tukde
          j++;
      return count;

  int subarraysWithKDistinct(vector<int> &nums, int k)
-     return atMostK(nums, k) - atMostK(nums, k - 1);
```

> [!CAUTION]
> **KITNE + THEEK k ALAG  =  `atMostK(k) - atMostK(k - 1)`**
>
> ```
> [1, 2, 1]     theek 2 alag chahiye,  j aakhri 1 pe khada
>
> j pe khatam hone wale:    [1,2,1]    2 alag
>                           [2,1]      2 alag
>                           [1]        1 alag     <--  ye GHUS GAYA, yahi k - 1 wala hai
> ```
>
> Window "2 TAK" gin sakti hai, "THEEK 2" nahi. Isliye jo k - 1 wale ghus gaye, unhe ghata do.

```
nums = 1 2 1,  k = 2                saare 6 tukde, har ek me kitne alag number

[1]   [2]   [1]                         1          "2 tak" me ye bhi gin gaye
[1 2]   [2 1]   [1 2 1]                 2          sirf ye chahiye

atMostK(2)  =  1 wale + 2 wale  =  3 + 3  =  6
atMostK(1)  =  1 wale           =  3
ghatao                          =  3               sirf theek 2 wale bache

Upar wale example [1,2,1,2,3] me:  atMostK(2) = 12,  atMostK(1) = 5,  12 - 5 = 7.
k = 1 ho to atMostK(0) apne aap 0 deta hai, alag se kuch nahi likhna.
```

**`count += j - i + 1` kya gin raha hai**

```
nums = 1 2 1,   atMostK(nums, 2)

j = 0   window [1]          j pe khatam hone wale:   [1]                         + 1
j = 1   window [1 2]                                 [2]   [1 2]                 + 2
j = 2   window [1 2 1]                               [1]   [2 1]   [1 2 1]       + 3      count = 6

window [i..j] theek hai, to usme se left se kuch bhi kaato, alag number kam hi honge: wo bhi theek.
j pe khatam hone wale tukde shuru ho sakte hain i, i + 1, ... j se  =  j - i + 1 tukde.
Har tukda ek hi j pe khatam hota hai, isliye koi do baar nahi ginta.
```

[CODE](../02_SLIDING_WINDOW/16_subarrays_k_distinct.cpp)

---

## 7. SUBARRAY PRODUCT LESS THAN K (LC-713)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** positive number + k · **SHART:** lagaatar tukda, guna k se KAM (barabar nahi) · **LAUTANA:** KITNE tukde

```
Input:  nums = [10,5,2,6], k = 100
Output: 8
```

**Pehchaan:** "kitne" + "k se kam" = "k tak" wali ginti, ek hi baar me. Ghatana nahi padta.
k diya hai phir bhi `while`: k yahan SIZE nahi, guna ki LIMIT hai. `[1,1,10]`, k = 10 pe 10 aaya to teeno nikle.

**Upar atMostK copy kar, bas map ki jagah guna:**

```
if (k == 0) return 0;                        positive ka guna kam se kam 1, 0 se chhota hota hi nahi
int prod = 1;                                0 se shuru kiya to guna hamesha 0
prod *= nums[j];

while (prod >= k && i <= j)                  kharab = guna k ya usse bada.
    prod /= nums[i];                         i <= j: [1,1,1], k = 1 pe guna 1 hi rehta, k se kam nahi hota,
    i++;                                     i array ke bahar chala jaata

count += j - i + 1;                          wahi line
```

```
[10, 5, 2, 6], k = 100

j = 0   prod 10               window [10]            + 1      [10]
j = 1   prod 50               window [10 5]          + 2      [5]  [10 5]
j = 2   prod 100, 10 nikla    window [5 2]           + 2      [2]  [5 2]
j = 3   prod 60               window [5 2 6]         + 3      [6]  [2 6]  [5 2 6]          count = 8
```

[CODE](../02_SLIDING_WINDOW/07_subarray_product_less_than_k.cpp)

---

## 8. GET EQUAL SUBSTRINGS WITHIN BUDGET (LC-1208)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string s, t + maxCost · **SHART:** lagaatar tukda, s ko t banane ka kul kharcha maxCost TAK (ek index ka `|s[i] - t[i]|`) · **LAUTANA:** sabse LAMBE ki length

```
Input:  s = "abcd", t = "bcdf", maxCost = 3
Output: 3        (kharcha 1 1 1 2, pehle teen ka jod 3)
```

**Pehchaan:** string ke bhes me "jod <= k wala sabse lamba tukda". Character se matlab nahi, bas har index ka kharcha.

**Upar NO-REPEAT copy kar, bas map ki jagah ek jod:**

```
int cost = 0;
cost += abs(s[j] - t[j]);                    is index ka kharcha:  a -> b = 1,  d -> f = 2

while (cost > maxCost)                       kharab = jod budget se zyada.
    cost -= abs(s[i] - t[i]);                while: naya 2 ka aaya, left me 1-1 wale, ek nikaalna kaafi nahi
    i++;
```

[CODE](../02_SLIDING_WINDOW/12_equal_substr_budget.cpp)

---

## 9. MINIMUM OPERATIONS TO REDUCE X TO ZERO (LC-1658)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** positive number + x · **SHART:** ek baar me sabse left ya sabse right wala hatao, hataye hue ka jod THEEK x · **LAUTANA:** sabse KAM kitne number hataye, na ho to -1

```
Input:  nums = [3,2,5,1,1,4], x = 9
Output: 3        (left se 3, 2 aur right se 4)
```

**Pehchaan:** kinaron se x uthana hai, to beech me `total - x` bachega. Kam number hatane hain = beech me SABSE LAMBI window jiska jod theek `total - x`.

**Upar BUDGET copy kar, bas:**

```
int target = totalSum - x;                   16 - 9 = 7, beech me itna bachna chahiye
currSum += nums[j];                          cost ki jagah

while (i <= j && currSum > target)           kharab = jod target se zyada.
    currSum -= nums[i];                      i <= j: x total se bada ho to target minus, jod usse kam nahi,
    i++;                                     i array ke bahar chala jaata

if (currSum == target)                       "theek" maanga hai, isliye == wala if.  while ke BAAD
    maxLen = max(maxLen, j - i + 1);         [2 5] = 2,  phir [5 1 1] = 3

return maxLen == INT_MIN ? -1 : n - maxLen;  6 - 3 = 3.  Koi window mili hi nahi to -1
```

`==` while ke BAAD hi: while ke andar jod abhi target se bada hai. (Neeche LC-209 me `>=` hai, wahan while ke andar bhi window sahi.)

[CODE](../02_SLIDING_WINDOW/18_min_ops_reduce_x_to_zero.cpp)

**Parivaar 1 ek nazar me** (K Different = K Distinct wali line, bas ginti)

| | andar (j aaya) | kharab kab | bahar (i gaya) |
|---|---|---|---|
| No-Repeat | `mp[s[j]]++` | `mp[s[j]] > 1` | `mp[s[i]]--` |
| Replacement | `mp[s[j]]++`, maxFreq | `j - i + 1 - maxFreq > k` | `mp[s[i]]--` |
| Ones III | 0 ho to `zeroCount++` | `zeroCount > k` | 0 ho to `zeroCount--` |
| Fruit | `mp[fruits[j]]++` | `mp.size() > 2` | `mp[fruits[i]]--`, 0 pe erase |
| K Distinct | `mp[s[j]]++` | `mp.size() > k` | `mp[s[i]]--`, 0 pe erase |
| Budget | `cost += abs(s[j] - t[j])` | `cost > maxCost` | `cost -= abs(s[i] - t[i])` |
| Reduce X | `currSum += nums[j]` | `currSum > target` | `currSum -= nums[i]` |

---

# PARIVAAR 2: `while (THEEK)` nikaalo

Yahan ulta hai. Window THEEK hai tab tak nikaalo, aur length while ke ANDAR likho. (All Three me ginti hai, wo while ke baad.)

## 10. MINIMUM SIZE SUBARRAY SUM (LC-209)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** positive number + target · **SHART:** lagaatar tukda, jod KAM SE KAM target (>=) · **LAUTANA:** sabse CHHOTE ki length, na mile to 0

```
Input:  target = 7, nums = [2,3,1,2,4,3]
Output: 2        ([4,3])
```

**Pehchaan:** "sabse chhota" + jod ki shart. Numbers positive hain: andar lo to jod badhega, nikaalo to ghatega, isliye i ko kabhi peeche nahi jaana padta.

**TEMPLATE**

```
int sum = 0, i = 0, j = 0;
int size = INT_MAX;                          0 nahi, warna min hamesha 0 deta

while (j < nums.size())
    sum += nums[j];
    while (sum >= target)                    THEEK hai tab tak chhoti karo (parivaar 1 me KHARAB tak)
        size = min(size, j - i + 1);         while ke ANDAR, nikaalne se PEHLE: abhi window theek hai
        sum -= nums[i];
        i++;
    j++;

return size == INT_MAX ? 0 : size;           koi window bani hi nahi (target 11, sab 1) to 0
```

**Length while ke ANDAR kyun, aur `if` kyun nahi**

```
nums = 1 4 4,  target = 4

j = 1   [1 4]   sum 5 >= 4     size 2,   1 nikla, sum 4
        [4]     sum 4 >= 4     size 1,   4 nikla, sum 0, while ruka

while ke baad window khaali hai, wahan likhne ko theek window bachi hi nahi.
if hota to [1 4] pe ek baar nikaal ke aage badh jaata, [4] akela kabhi nahi naapta.  2 aata, sahi 1.
```

[CODE](../02_SLIDING_WINDOW/02_min_subarray_len.cpp)

---

## 11. MINIMUM WINDOW SUBSTRING (LC-76)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string s + t · **SHART:** s ka lagaatar tukda, t ka har character KAM SE KAM utni baar jitni t me · **LAUTANA:** sabse CHHOTA tukda (string khud), na mile to ""

```
Input:  s = "ADOBECODEBANC", t = "ABC"
Output: "BANC"
```

**Pehchaan:** "sabse chhoti window jisme ye sab ho" = theek upar wala while, bas "theek" jaanchne ko ek map aur ek ginti.
`mp` = kaun character abhi kitna CHAHIYE. `count` = kul kitne baaki. Har kadam poora map nahi dekhna, `count == 0` bata deta sab mil gaye.

**TEMPLATE** (yahi aage ALL THREE me copy hoga)

```
unordered_map<char, int> mp;
for (auto &it : t) mp[it]++;
int i = 0, j = 0, count = t.size(), minLen = INT_MAX, index = 0;

while (j < s.size())
    if (mp[s[j]] > 0) count--;               ye chahiye tha, mil gaya
    mp[s[j]]--;                              if ke BAHAR: faltu character bhi minus me jaate (neeche dekh)

    while (count == 0)                       sab mil gaye, ab chhoti karo
        int len = j - i + 1;
        if (len < minLen) { minLen = len; index = i; }       pehle likho: abhi window theek hai
        mp[s[i]]++;                          aaya tha to --, gaya to ++
        if (mp[s[i]] > 0) count++;           0 se upar = ye chahiye tha, ab kam pad gaya.  while rukega
        i++;
    j++;

return minLen == INT_MAX ? "" : s.substr(index, minLen);     start aur LENGTH.  substr sirf ant me ek baar
```

**`mp[s[j]]--` if ke BAHAR kyun: faltu character minus me**

```
s = A D O B E C O D E B A N C,  t = "ABC"         mp shuru:  A 1,  B 1,  C 1,   count 3

j = 0..5    A mila (count 2),  D O E faltu: -1 -1 -1,  B mila (1),  C mila (0)       [ADOBEC] = 6
i = 0       A nikla: 0 -> 1, 0 se upar = chahiye tha, count 1, while ruka
j = 6..10   O D E dobara: -2 -2 -2,   B extra: 0 -> -1,   A mila (count 0)           window index 1..10
i = 1..5    D O nikle: -2 -> -1, faltu the.   B nikla: -1 -> 0, 0 se upar nahi (doosra B andar hai).
            E nikla.   C nikla: 0 -> 1, count 1, while ruka                          sabse chhoti ab bhi 6
j = 11, 12  N faltu,  C mila (count 0)
i = 6..9    O D E nikle,  [BANC] = 4, index 9.   B nikla: 0 -> 1, count 1

minus = "zaroorat se zyada pada hai".  Aise character nikalte waqt ++ hoke bhi 0 se upar nahi aate,
isliye count nahi badhta.  -- if ke andar hota to D nikalte hi 0 -> 1 ho jaata, count galat badh jaata.
```

[CODE](../02_SLIDING_WINDOW/11_min_window_substring.cpp)

---

## 12. NUMBER OF SUBSTRINGS CONTAINING ALL THREE CHARACTERS (LC-1358)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string, sirf a, b, c · **SHART:** lagaatar tukda, teeno KAM SE KAM ek-ek baar · **LAUTANA:** KITNE tukde

```
Input:  s = "aaacb"
Output: 3        ("aaacb", "aacb", "acb")
```

**Pehchaan:** "kitne" + "sab maujood" = Min Window, t = "abc". Yahan ulta hai: chhoti window me teeno hain to usse BADI har window me bhi hain.

**Upar MIN WINDOW (LC-76) copy kar, bas length ki jagah ginti:**

```diff
  return minWindow(s, "abc");                  t pakka "abc"

  int ans = 0;                                 minLen, index aur length wala if hata do
  while (count == 0)                           andar ab sirf nikaalna
      mp[s[i]]++;
      if (mp[s[i]] > 0) count++;
      i++;
- ans += i;                                    while ke BAAD, har j pe
  return ans;
```

**Ye laal kyun:** K Different aur Product me `j - i + 1` tha, yahan `i`. While ke baad i wahan khada hai jahan se teeno poore nahi hote. Usse pehle ka har shuru theek tha, aur aise shuru theek i hain.

```
s = a a a c b       j = 4 (b aaya), teeno mil gaye, ab i nikaalta hai

index 0 ka a nikla      a ab bhi do bache
index 1 ka a nikla      a ab bhi ek bacha
index 2 ka a nikla      a khatam, count 1, while ruka            i = 3

i se pehle ke shuru 0, 1, 2:   [aaacb]  [aacb]  [acb]   teeno me a b c the   =   3   =   i
j - i + 1 = 2 to [c b] ki length hai, wo bachi hui KHARAB window hai.

"abcabc" me har j pe i = 0 0 1 2 3 4,  jod 10.
```

[CODE](../02_SLIDING_WINDOW/13_substrings_all_three.cpp)

**Teeno ginti ek nazar me**

| | "k se kam" / "k tak" | "theek k" | "sab maujood" |
|---|---|---|---|
| sawaal | Product (713), atMostK | K Different (992) | All Three (1358) |
| ginti ki line | `count += j - i + 1` | `atMostK(k) - atMostK(k - 1)` | `ans += i` |
| kya gin rahi | j pe KHATAM hone wale | "k tak" me se "k - 1 tak" hatao | i se pehle SHURU hone wale |
| chalti kyun | window theek, to andar ka har chhota tukda theek | "theek k" seedha nahi banta | chhoti me sab hai, to badi me bhi |
| while kab chalta | window KHARAB hai tab tak | window KHARAB hai tab tak | window THEEK hai tab tak |

---

# PARIVAAR 3: SIZE k diya hai, `if`

Size pakka hai, isliye `while` nahi, `if`: ek aaya to ek hi gaya.

## 13. MAX SUM OF K

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** lagaatar tukda, size THEEK k · **LAUTANA:** sabse BADA jod

```
Input:  nums = [2,1,5,1,3,2], k = 3
Output: 9        ([5,1,3])
```

**Pehchaan:** k = window ka SIZE. Naya jod poora dobara nahi nikaalna: ek jodo, ek ghatao.

**TEMPLATE** (yahi aage CARDS me copy hoga)

```
int sum = 0, i = 0, j = 0;
int maxSum = INT_MIN;                        0 nahi: [-1,-2,-3], k = 2 ka jawab -3 hai

while (j < nums.size())
    sum += nums[j];
    if (j - i + 1 >= k)                      window poori hui.  if: ek juda to ek hi niklega
        maxSum = max(maxSum, sum);           pehle likho, phir nikaalo
        sum -= nums[i];
        i++;
    j++;

return maxSum;
```

[CODE](../02_SLIDING_WINDOW/01_max_sum_k.cpp)

---

## 14. MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS (LC-1423)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** card ke number + k · **SHART:** sirf dono KINARON se uthao, kul THEEK k card · **LAUTANA:** uthaye hue ka sabse BADA jod

```
Input:  cardPoints = [1,2,3,4,5,6,1], k = 3
Output: 12        (right se 5 + 6 + 1)
```

**Pehchaan:** uthaye hue card lagaatar nahi (kuch left se, kuch right se). Par jo NAHI uthaye wo beech me lagaatar hain, hamesha n - k.

**Upar MAX SUM OF K copy kar (naam minSumK), bas max ki jagah min:**

```
int minSum = INT_MAX;                        maxSum = INT_MIN ki jagah
minSum = min(minSum, sum);                   max ki jagah

maxScore:
Total = saare card ka jod
if (nums.size() - k == 0) return Total;      saare uthane hain, beech me kuch bacha hi nahi.  Ye na ho to
                                             size 0 ki window ek card "bacha" maan leti aur wo ghat jaata
int minSum = minSumK(nums, nums.size() - k); n - k:  dono kinaron se KUL k uthaye (n - 2k nahi)
return Total - minSum;                       Total pakka hai.  Bacha sabse KAM = uthaya sabse ZYADA
```

**Bache hue hamesha beech me, lagaatar**

```
1 2 3 4 5 6 1,  k = 3        Total 22        [ ] = uthaye

[1  2  3] 4  5  6  1         bache  4 5 6 1 = 16       uthaye 22 - 16 = 6
[1  2] 3  4  5  6 [1]        bache  3 4 5 6 = 18       uthaye 4
[1] 2  3  4  5 [6  1]        bache  2 3 4 5 = 14       uthaye 8
 1  2  3  4 [5  6  1]        bache  1 2 3 4 = 10       uthaye 12      sabse kam bacha, sabse zyada uthaya
```

[CODE](../02_SLIDING_WINDOW/15_max_points_from_cards.cpp)

---

## 15. FIND ALL ANAGRAMS IN A STRING (LC-438)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string s (badi) + p (chhoti) · **SHART:** s ka lagaatar tukda jo p ka anagram ho · **LAUTANA:** jahan-jahan shuru hua, saare index ki LIST

```
Input:  s = "cbaebabacd", p = "abc"
Output: [0, 6]        ("cba" aur "bac")
```

**Pehchaan:** anagram = order nahi, sirf ginti same. Har window ki length p jitni hi = size pakka = `if`.
Har window ko sort ya naya substr banaya to TLE. Ginti ka map ek jodo, ek ghatao.

**TEMPLATE** = MAX SUM OF K jaisa, bas jod ki jagah ginti ka map (yahi aage PERMUTATION me copy hoga)

```
unordered_map<char, int> mp1;                p ki ginti, sirf EK baar
unordered_map<char, int> mp2;                window ki ginti
for (int i = 0; i < p.size(); i++) mp1[p[i] - 'a'] += 1;

while (j < s.size())
    mp2[s[j] - 'a'] += 1;
    if (j - i + 1 == p.size())
        if (mp1 == mp2) ans.push_back(i);    POORI ginti barabar = anagram.  i = window ka shuru
        mp2[s[i] - 'a']--;
        if (mp2[s[i] - 'a'] == 0)            0 wali key hatao, warna {e: 0} pada rehta
            mp2.erase(s[i] - 'a');           aur mp1 == mp2 phir kabhi sach nahi hota
        i++;
    j++;

return ans;
```

Min Window me EK map tha (kitna CHAHIYE), usi ko ghatate-badhate the. Yahan DO map, dono barabar size ke, isliye seedha `mp1 == mp2`.

[CODE](../02_SLIDING_WINDOW/08_find_all_anagrams.cpp)

---

## 16. PERMUTATION IN STRING (LC-567)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string s1 (chhoti) + s2 (badi) · **SHART:** s2 ka lagaatar tukda jo s1 ka koi bhi permutation ho · **LAUTANA:** haan / na

```
Input:  s1 = "ab", s2 = "eidbaooo"
Output: true        ("ba", index 3 se 4)
```

**Pehchaan:** permutation = anagram. Upar wala hi sawaal, bas mila ya nahi batana hai.

**Upar FIND ALL ANAGRAMS copy kar, bas:**

```diff
  for (int i = 0; i < s1.size(); i++) mp1[s1[i] - 'a']++;      ginti s1 ki (upar p ki thi)
- while (j < s2.size())                                        window s2 pe (upar s pe thi)
      mp2[s2[j] - 'a']++;                                      andar har jagah s2
      if (j - i + 1 == s1.size())                              size s1 ka
          if (mp1 == mp2) return true;                         push_back(i) ki jagah
  return false;                                                loop khatam, kahin nahi mila
```

**Ye laal kyun:** window hamesha BADE pe, kyunki dhoondhna bade me hai. Aur naam ulte hain: upar BADA pehle likha tha (s, p), yahan CHHOTA pehle (s1, s2). Aankh band karke s ki jagah s1 likha to ginti aur window ulat jaate hain.

```
Find All Anagrams     (s, p)        s BADA,  p chhota        window s pe,    mp1 = p ki ginti
Permutation           (s1, s2)      s1 chhota,  s2 BADA      window s2 pe,   mp1 = s1 ki ginti

ulta likha (window s1 pe, ginti s2 ki) to "ab", "eidbaooo" pe false aata.  Sahi true.
```

[CODE](../02_SLIDING_WINDOW/09_permutation_in_string.cpp)

---

## 17. CONTAINS DUPLICATE II (LC-219)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + k · **SHART:** do barabar number, index ka farak k TAK (<= k) · **LAUTANA:** haan / na

```
Input:  nums = [1,2,3,1], k = 3
Output: true        (index 0 aur 3)
```

**Pehchaan:** "farak <= k" = pichhle k number ki window. "Ye number pichhle k me dikha?" turant chahiye = window ka SET.

**TEMPLATE**

```
if (k <= 0) return false;                    farak 0 = wahi index, jodi nahi banti.  [4,4], k = 0 pe false
int i = 0, j = 0;
unordered_set<int> st;                       pichhle k number

while (j < nums.size())
    if (st.count(nums[j]) > 0)               PEHLE jaancho.  j = 3 pe 1 pehle se set me
        return true;
    if (j - i + 1 > k)                       > k, MAX SUM OF K jaisa >= k nahi: farak theek k bhi chalega,
        st.erase(nums[i]);                   to set me pichhle k number chahiye.  >= pe upar wala false aata
        i++;
    st.insert(nums[j]);                      jaanch ke BAAD daalo, warna number khud se hi mil jaata
    j++;

return false;
```

[CODE](../02_SLIDING_WINDOW/17_contains_duplicate_within_k.cpp)

---

## 18. SLIDING WINDOW MAXIMUM (LC-239)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** lagaatar tukda, size THEEK k · **LAUTANA:** HAR window ka sabse BADA number, naya array

```
Input:  nums = [1,3,-1,-3,5,3,6,7], k = 3
Output: [3,3,5,5,6,7]
```

**Pehchaan:** size pakka, par jod ki tarah "ek ghatao" nahi chalta: max nikal gaya to agla max kaun? Isliye umeedwaron ki line rakho = deque.
Peeche se chhote nikaalna wahi monotonic stack wali chaal hai. Naya sirf ye ki aage se purana index bhi nikalta hai.

**TEMPLATE**

```diff
  deque<int> dq;                               INDEX rakho, value nahi: kaun bahar gaya, index se pata chalta
                                               front = sabse bada,  back = sabse naya
  for (int i = 0; i < nums.size(); i++)        chaaron kaam isi order me
-     if (!dq.empty() && dq.front() == i - k)  front ka INDEX window se bahar: AAGE se nikaalo.
          dq.pop_front();                      if: har i pe ek hi index bahar jaata
      while (!dq.empty() && nums[dq.back()] <= nums[i])
          dq.pop_back();                       naye se chhote PEECHE se: naye ke rehte ye kabhi max nahi banenge
      dq.push_back(i);
      if (i >= k - 1)                          pehli window index k - 1 pe poori hoti hai
          ans.push_back(nums[dq.front()]);

  return ans;
```

> [!CAUTION]
> **YE LAAL KYUN: `dq.front() == i - k`**
>
> i pe khadi window `i - k + 1` se `i` tak hai. `i - k` usse theek ek peeche = abhi-abhi bahar gaya. Aage se bahar wala jaata hai, peeche se chhota.

```
nums = 1 3 -1 -3 5 3 6 7,  k = 3      i = 4 (5 aaya),   dq = [1, 2, 3]  yaani  3  -1  -3

1. front index 1 == i - k = 1         window ab index 2 se 4, index 1 bahar:  AAGE se gaya    dq = [2, 3]
2. -3 <= 5,  -1 <= 5                  5 ke rehte ye kabhi max nahi banenge:  PEECHE se gaye   dq = []
3. push 4                                                                                     dq = [4]
4. 4 >= k - 1 = 2                     ans me nums[4] = 5
```

Naya aate hi usse chhote hat jaate, isliye dq me bade se chhota order rehta, front sabse bada.
MIN chahiye ho to peeche wali shart ulti: `nums[dq.back()] >= nums[i]`.

[CODE](../02_SLIDING_WINDOW/14_sliding_window_maximum.cpp)

