# PATTERN 2: SLIDING WINDOW

Lagaatar tukda (subarray / substring): j se ek-ek andar lo, window bigde to i se bahar nikaalo. Har element ek baar aata, ek baar jaata.

## `if` ya `while`? Bas dekho: sawaal ne window ki SIZE di hai ya nahi

```
SIZE DI hai      "lagaatar 3 din ki sabse zyada kamai"         ->  if       ek aaya, ek gaya
SIZE NAHI di     "sabse lambi substring, koi repeat na ho"     ->  while    kitne nikalenge pata nahi

[2 1 5] 1 3 2   ->   2 [1 5 1] 3 2   ->   2 1 [5 1 3] 2       size 3 hi rehti, bas khisakti
[a]   ->   [a b]   ->   [a b c]   ->   chhoti   ->   badi     size badalti rehti
```

Har `k` size nahi hota. "Lagaatar k din" me k size hai. "k character badal sakte ho" me k size NAHI hai.

<ins>**`k` DIKHA TO BHAAGO MAT. PEHLE POOCHHO: YE `k` HAI KISKA?**</ins>

```
"lagaatar k din"                              k = WINDOW ki size                           yahan, if
"k bulb badal sakte ho" / "k tarah ke"        k = CHHOOT ka                                yahan, while
"har dabbe me k cookie, koi bache nahi"       k = DABBE ka       jod k se poora kate       04 PREFIX SUM, remainder ka map
"jod theek k", minus bhi hain                 k = JOD ka         sum - k                   04 PREFIX SUM, jod ka map
```

---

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

# PARIVAAR 1: `while (KHARAB)` nikaalo (1 se 9)

Kaam ek hi: window kharab hui to left se nikaalo, jawab while ke BAAD likho (length, ya 6 aur 7 me ginti). Sawaal badalne pe sirf ye badalta hai ki "kharab" kya hai.

## 1. LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS ([LC-3](https://leetcode.com/problems/longest-substring-without-repeating-characters/))

Sabse lambi substring ki length nikaalo jisme koi character repeat na ho.

```
"abcabcbb"  ->  3   (abc)
"abcd"      ->  4   (abcd)
```

**Pehchaan:** substring + sabse lambi = sliding window. Basic wala, koi chhupi shart nahi.

**TEMPLATE** (parivaar 1 ke baaki sab isi ki copy hain)

```
map mp,  i = 0,  j = 0,  ans = INT_MIN
while (j < n)   mp[s[j]]++
    while (mp[s[j]] > 1)   mp[s[i]]--, i++       kitne nikalenge pata nahi, isliye while
    ans = max(ans, j - i + 1),  j++
return ans == INT_MIN ? 0 : ans                  khaali string ho to 0
```

[CODE](../02_SLIDING_WINDOW/03_longest_no_repeat.cpp)

---

## 2. LONGEST REPEATING CHARACTER REPLACEMENT ([LC-424](https://leetcode.com/problems/longest-repeating-character-replacement/))

Koi bhi k tak character badal ke sab same karne hain. Sabse lambi aisi substring ki length nikaalo.

```
"AABABBA",  k = 1   ->   4

A A B A       A 3 baar, B 1 baar.   4 - 3 = 1 badalna, k = 1 hai, chalega
```

**Pehchaan:** substring + sabse lambi = sliding window.

**`maxFreq` kyun?** Aankh ko dikh raha ki `AABA` me badalna B ko hai. Code ko nahi dikhta, wo aise ginta hai:

<ins>**`(j - i + 1) - maxFreq` = poori window me se sabse zyada wala hata do, jo bacha wahi badalna hai.**</ins>

**TEMPLATE** (upar NO-REPEAT hi, bas `maxFreq` naya)

```
map mp,  i = 0,  j = 0,  maxFreq = 0,  ans = INT_MIN
while (j < n)   mp[s[j]]++,   maxFreq = max(maxFreq, mp[s[j]])
    while (j - i + 1 - maxFreq > k)                 k se zyada badalne pad rahe
        mp[s[i]]--,   0 ho gaya to erase,   i++
    if (j - i + 1 - maxFreq <= k)   ans = max(ans, j - i + 1)
    j++
return ans
```

`maxFreq` ghataya nahi, phir bhi chalta hai, sirf isliye ki sabse LAMBI poochhi hai. KITNI poochha hota to galat aata.

[CODE](../02_SLIDING_WINDOW/04_char_replacement.cpp)

---

## 3. MAX CONSECUTIVE ONES III ([LC-1004](https://leetcode.com/problems/max-consecutive-ones-iii/))

0 / 1 ka array hai. k tak zero ko 1 bana sakte ho. Sabse lambe tukde ki length jisme sab 1 hon.

```
[1,1,1,0,0,0,1,1,1,1,0],  k = 2   ->   6      (index 4 se 9, do zero badle)
```

**Upar REPLACEMENT hi hai, bas `maxFreq` ki jagah `zeroCount`:**

```
REPLACEMENT      kitne badalne = length - maxFreq      koi bhi character badal sakte, isliye map
ONES III         kitne badalne = zeroCount             sirf 0 badalna hai, isliye map nahi
```

```
if (nums[j] == 0)  zeroCount++
while (zeroCount > k)   nums[i] == 0 ho to zeroCount--,   i++
ans = max(ans, j - i + 1),  j++
```

`ans` pe `if (zeroCount == k)` mat lagana. `[1,1,0]`, k = 2: zero ek hi hai, `if` kabhi sach nahi hoga, 0 aayega. Sahi 3.

[CODE](../02_SLIDING_WINDOW/05_max_consecutive_ones_III.cpp)

---

## 4. FRUIT INTO BASKETS ([LC-904](https://leetcode.com/problems/fruit-into-baskets/))

Line me ped hain, har ped pe ek type ka fruit. 2 basket hain, ek basket me ek hi type. Lagaatar pedon se zyada se zyada kitne fruit?

```
[0,1,2,2]   ->   3      [1,2,2]
```

**Pehchaan:** jawab `[1,2,2]` ko hi dekho. 1 ek taraf, 2 ek taraf, bhale 2 crore baar aaye, type do hi hain. <ins>**Yahi map hai, aur 2 uska size.**</ins>

**Upar NO-REPEAT hi, bas shart `mp.size() > 2`:**

```
mp[fruits[j]]++
while (mp.size() > 2)   mp[fruits[i]]--,   0 ho gaya to erase,   i++       erase nahi kiya to size ghatega nahi
ans = max(ans, j - i + 1),  j++
```

[CODE](../02_SLIDING_WINDOW/06_fruit_into_baskets.cpp)

---

## 5. LONGEST SUBSTRING WITH AT MOST K DISTINCT CHARACTERS (LC-340 Premium hai, iska [milta-julta GFG](https://www.geeksforgeeks.org/problems/longest-k-unique-characters-substring0853/1))

Sabse lambi substring ki length jisme zyada se zyada k alag character hon.

```
"eceba",  k = 2   ->   3      "ece"
```

**Upar FRUIT hi hai, poori template wahi.** Wahan zyada se zyada 2 alag the, yahan k:

```
while (mp.size() > k)
```

[CODE](../02_SLIDING_WINDOW/10_longest_k_distinct.cpp)

---

## 6. SUBARRAYS WITH K DIFFERENT INTEGERS ([LC-992](https://leetcode.com/problems/subarrays-with-k-different-integers/))

**Kitne** subarray hain jinme **theek k** (exactly k) alag number hon.

```
[1,2,1],  k = 2   ->   3      [1 2]  [2 1]  [1 2 1]
```

**TEMPLATE** (upar K DISTINCT hi, bas `ans = max` ki jagah ginti)

```diff
  atMostK(nums, k)
      count = 0                                          ginti hai, isliye 0 se. INT_MIN max ke liye tha
      while (j < n)   mp[nums[j]]++
          while (mp.size() > k)   mp[nums[i]]--,   0 ho gaya to erase,   i++
          count += j - i + 1,  j++                       j pe khatam hone wale saare tukde
      return count

- return atMostK(nums, k) - atMostK(nums, k - 1)
```

> [!CAUTION]
> **`k - 1` kyun?** Window "theek 2" gin hi nahi sakti, sirf "2 TAK" gin sakti hai. <ins>**2 tak me 1 wale bhi aa gaye, unhe hatao.**</ins>
>
> ```
> [1 2 1] ke saare tukde
>
> [1]    [2]    [1]             1 alag       3
> [1 2]  [2 1]  [1 2 1]         2 alag       3      yahi chahiye
>                               2 TAK        6
>
> 2 TAK  -  1 TAK  =  theek 2           6 - 3 = 3
> ```
>
> 10 litre doodh chahiye, 10 ki baalti nahi, 30 aur 20 ki hai: 30 bharo, 20 nikaal do, 10 bacha.

### Bhool gaya? Isi raaste se dobara chal

**1. Seedhi window se kyun nahi nikalta?** `[1 2 1 2]`, k = 2. Theek mila to gino, `j` badhao, `i` badhao:

```
[1 2]  1  2       gina 1
[1 2  1] 2        gina 2
 1 [2  1] 2       gina 3       yahan i++ kiya, pehla 1 haath se gaya
 1 [2  1  2]      gina 4
 1  2 [1  2]      gina 5       asli 6 hain, [1 2 1 2] CHHOOT gaya

teesri line pe i ko do kaam karne the:
0 pe ruko     taaki aage [1 2 1 2] ban sake
1 pe jao      taaki abhi [2 1] gin sakein               ek i, do jagah nahi
```

**2. Isliye sawaal badla: "theek 2" ki jagah "2 TAK".** Ab chhote bhi theek hain, `i` ko hilna nahi padta:

```
j = 0     [1]                         1
j = 1     [2]   [1 2]                 2
j = 2     [1]   [2 1]   [1 2 1]       3       jitni window ki length utne tukde  =  j - i + 1
                                kul   6
```

**3. Sirf itna pata hai: kul 6. Theek 2 wale chahiye. Ek number aur maang sakte ho, kaunsa?** 1 wale kitne: 3. 6 - 3 = 3.

**4. k = 3 ho to?** `[1 2 3]`, `j` aakhri 3 pe:

```
[1 2 3]     3 alag     chahiye
[2 3]       2 alag     ghus gaya
[3]         1 alag     ghus gaya         dono milke "2 tak", yaani phir k - 1
```

**5. `[1 2 3 1 2 3]`, k = 2.** Window 2 pe tikti hai, 3 aaya to slide, aur har `j` pe akela wala bhi saath chipak ke aata hai:

```
j     window     akela      2 wala
0     1          [1]
1     1 2        [2]        [1 2]
2     2 3        [3]        [2 3]
3     3 1        [1]        [3 1]
4     1 2        [2]        [1 2]
5     2 3        [3]        [2 3]
                 6 hatao    5 chahiye            11 - 6 = 5
```

Code ke paas koi condition nahi ki akela wala hata de, wo bas "2 se zyada nahi" samajhta hai. Isliye do baar chalao, ghata do.

**"Theek" yahan bhi aata hai, par `k - 1` nahi lagta:** sabse LAMBA jiska jod theek 7 = REDUCE X (neeche 9). KITNE jinka jod theek 7 = prefix sum + map (04).

[CODE](../02_SLIDING_WINDOW/16_subarrays_k_distinct.cpp)

---

## 7. SUBARRAY PRODUCT LESS THAN K ([LC-713](https://leetcode.com/problems/subarray-product-less-than-k/))

Positive number hain. **Kitne** subarray jinka guna k se KAM ho (barabar nahi).

```
[10, 5, 2, 6],  k = 100   ->   8
```

**Upar `atMostK` hi hai, bas map ki jagah guna.** Ghatana nahi padta: "k se kam" khud "TAK" wali baat hai, "theek" nahi maanga.

```
if (k == 0) return 0,   prod = 1                       0 se shuru kiya to guna hamesha 0
prod *= nums[j]
while (prod >= k && i <= j)   prod /= nums[i],   i++    i <= j: [1,1,1], k = 1 pe i array ke bahar chala jaata
count += j - i + 1,  j++
```

[CODE](../02_SLIDING_WINDOW/07_subarray_product_less_than_k.cpp)

---

## 8. GET EQUAL SUBSTRINGS WITHIN BUDGET ([LC-1208](https://leetcode.com/problems/get-equal-substrings-within-budget/))

`s` ke character ko `t` ke usi jagah wale me badalna hai, kharcha = letter ki doori. Kul kharcha `maxCost` tak ho, sabse lambi substring ki length.

```
s = "abcd",  t = "bcdf",  maxCost = 3   ->   3      kharcha 1 1 1 2, pehle teen ka jod 3
```

**Upar NO-REPEAT hi hai, bas map ki jagah kharche ka jod:**

```
cost += abs(s[j] - t[j])
while (cost > maxCost)   cost -= abs(s[i] - t[i]),   i++       i <= j nahi chahiye: sab nikla to jod 0, ruk jaata
ans = max(ans, j - i + 1),  j++
```

[CODE](../02_SLIDING_WINDOW/12_equal_substr_budget.cpp)

---

## 9. MINIMUM OPERATIONS TO REDUCE X TO ZERO ([LC-1658](https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/))

Positive number hain. Ek baar me sirf sabse left ya sabse right wala hata sakte ho. Hataye hue ka jod theek x ho. **Kam se kam** kitne hatane padenge? Na ho to -1.

```
[3, 2, 5, 1, 1, 4],  x = 9   ->   3
```

> [!CAUTION]
> <ins>**TRICK: `target = total - x`**</ins>  Ye bhool gaye to poora sawaal haath se gaya.
>
> Kinaron se x hatega, to beech me `total - x` bachega: 16 - 9 = 7. Ab hataane wale chhodo, **beech wala** dhoondho.
>
> ```
> 3 [2 5] 1 1 4         jod 7,   bache 2,   hataye 4
> 3 2 [5 1 1] 4         jod 7,   bache 3,   hataye 3      <-- ye
> ```
>
> <ins>**Kam se kam HATANE hain, to jo BACHENGE unki length zyada se zyada.**</ins>  Isliye sawaal "kam" bolta hai aur code me `max` hai.

**TEMPLATE** (upar BUDGET hi, kharche ki jagah jod)

```diff
- target = total - x
  currSum += nums[j]
  while (i <= j && currSum > target)   currSum -= nums[i],   i++       i <= j: x total se bada ho to target minus
  if (currSum == target)   maxLen = max(maxLen, j - i + 1)             theek target chahiye, while ke BAAD
  j++
  return maxLen == INT_MIN ? -1 : n - maxLen                           n - bache = hataye
```

<ins>**`>` YA `>=` ? RATNA NAHI. BAS LENGTH KAATNE SE PEHLE LENI HAI.**</ins>

```
while (currSum > target)                    while (currSum >= target)
    currSum -= nums[i],  i++                    if (currSum == target)  length YAHIN lo
if (currSum == target)  length YAHAN lo         currSum -= nums[i],  i++

target wali window kat-ti hi nahi,          target wali window bhi kat jaayegi,
isliye while ke BAAD                        isliye while ke ANDAR, kaatne se pehle
```

Dono sahi. `>=` me bas upar `if (target == 0) return n`, yaani sab hatane hain: `[1, 1]`, x = 2.
Neeche MIN SIZE SUBARRAY SUM (10) me bhi `>=` hai, isliye wahan bhi length while ke ANDAR.

**Yahan bhi "theek" hai, `k - 1` kyun nahi laga?** K Different me KITNE poochha tha, har `j` pe kai `i` chahiye the. Yahan sabse LAMBA poochha hai, ek `i` kaafi.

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

# PARIVAAR 2: `while (THEEK)` nikaalo (10 se 12)

Yahan ulta hai. Window THEEK hai tab tak nikaalo, aur length while ke ANDAR likho. (All Three me ginti hai, wo while ke baad.)

## 10. MINIMUM SIZE SUBARRAY SUM ([LC-209](https://leetcode.com/problems/minimum-size-subarray-sum/))

Positive number hain. **Sabse chhota** lagaatar tukda jiska jod target ya usse ZYADA ho, uski length. Na mile to 0.

```
[2, 3, 1, 2, 4, 3],  target = 7   ->   2      [4 3]
```

**TEMPLATE**

```
sum = 0,  i = 0,  j = 0,  size = INT_MAX
while (j < n)   sum += nums[j]
    while (sum >= target)                        theek hai tab tak chhoti karte jao
        size = min(size, j - i + 1)              ANDAR, nikaalne se PEHLE
        sum -= nums[i],  i++
    j++
return size == INT_MAX ? 0 : size
```

**Length while ke ANDAR kyun?** <ins>**Raaste ki har window khud ek jawab hai**</ins>, kyunki shart `>=` hai. Har ek ko naapo, chhoti karte jao:

```
j = 3    [2 3 1 2]  8         size 4
j = 4    [3 1 2 4]  10        size 4
         [1 2 4]    7         size 3
j = 5    [2 4 3]    9         size 3
         [4 3]      7         size 2      <-- sabse chhoti
         [3]        3         jawab nahi, while ruka.  Yahan naapte to 1 aata, galat
```

[CODE](../02_SLIDING_WINDOW/02_min_subarray_len.cpp)

---

## 11. MINIMUM WINDOW SUBSTRING ([LC-76](https://leetcode.com/problems/minimum-window-substring/))

`s` ka **sabse chhota** tukda jisme `t` ke saare character hon, kam se kam utni baar. Order koi bhi, beech me faltu chalega. Tukda khud lautao, na mile to "".

```
s = "ADOBECODEBANC",  t = "ABC"   ->   "BANC"

[ADOBEC] 6      [CODEBA] 6      [BANC] 4
```

> [!IMPORTANT]
> **TRICK: map me "window me kitne HAIN" nahi, <ins>"abhi kitne CHAHIYE"</ins>.** Isliye plus-minus ulta hai:
>
> ```
> t ki list        A 1   B 1   C 1        count = 3   kul kitne baaki
>
> mil gaya   ->   list se kaato      mp--
> haath se gaya -> wapas likho       mp++
>
> 0 se upar  =  chahiye          0  =  poora          minus  =  zyada pada hai
> ```

**TEMPLATE** (dhaancha MIN SIZE SUM ka hi, `sum >= target` ki jagah `count == 0`. Yahi aage ALL THREE me copy hoga)

```
t ka har character mp++,   count = t.size(),   i = 0,  j = 0,   minLen = INT_MAX,  index = 0
while (j < s.size())
    if (mp[s[j]] > 0) count--                    chahiye tha, mil gaya
    mp[s[j]]--                                   if ke BAHAR: faltu bhi minus me jaaye, warna nikalte waqt count galat badhega
    while (count == 0)                           sab mil gaye, chhoti karte jao
        len = j - i + 1,   len < minLen ho to  minLen = len,  index = i
        mp[s[i]]++
        if (mp[s[i]] > 0) count++                phir se chahiye ho gaya, window tooti, while rukega
        i++
    j++
return minLen == INT_MAX ? "" : s.substr(index, minLen)        start aur LENGTH
```

### Bhool gaya? Ek baar chala ke dekh

**B nikla to window theek rahi, C nikla to toot gayi. Kyun?**

```
                              A    B    C    count
shuru                         1    1    1      3
A, B, C mile                  0    0    0      0      [ADOBEC] 6
A nikla                       1    0    0      1      A phir chahiye, window tooti
aage doosra B aaya            1   -1    0      1      B zyada ho gaya
A mila                        0   -1    0      0      phir theek
pehla B nikla, phir E         0    0    0      0      ek B abhi bhi andar hai, window THEEK      [CODEBA] 6
C nikla                       0    0    1      1      C ek hi tha, ab chahiye, window TOOTI
C mila                        0    0    0      0      chhoti karte gaye                          [BANC] 4
```

[CODE](../02_SLIDING_WINDOW/11_min_window_substring.cpp)

---

## 12. NUMBER OF SUBSTRINGS CONTAINING ALL THREE CHARACTERS ([LC-1358](https://leetcode.com/problems/number-of-substrings-containing-all-three-characters/))

String me sirf a, b, c. **Kitni** substring me teeno kam se kam ek-ek baar hain?

```
"aaaacb"   ->   4      "aaaacb"   "aaacb"   "aacb"   "acb"
```

**Upar MIN WINDOW hi hai, `t = "abc"`.** minLen aur index hata do, bas ginti:

```diff
  while (count == 0)
      mp[s[i]]++,   mp[s[i]] > 0 ho to count++,   i++
- ans += i                                              while ke BAAHAR, har j pe EK baar
```

**`ans += i` kyun?** <ins>**Kitni jagah se SHURU kar sakte hain, wo gin rahe hain.**</ins>

```
a a a a c b

index 0 se     [a a a a c b]      teeno hain
index 1 se     [a a a c b]        teeno hain
index 2 se     [a a c b]          teeno hain
index 3 se     [a c b]            teeno hain
index 4 se     [c b]              a nahi, while yahin ruka, i = 4

theek shuru 0 1 2 3  =  4 jagah  =  i          index JODNE nahi (0+1+2+3 = 6), GINNE hain
```

**`i` to 0 1 2 3 4 chala, phir `+=` sabko jod kyun nahi deta?** `i` while ke ANDAR chala, tab `ans` chup tha. While ruka, tab ek baar juda:

```
j = 0 se 4       teeno nahi mile, i = 0                       ans += 0
j = 5 (b)        while me i 0 -> 1 -> 2 -> 3 -> 4, ruka       ans += 4  EK baar       ans = 4
j = 6 (ek a aur aaya)          i = 5                          ans += 5                ans = 9

+= alag-alag j ko jodta hai.  while ke andar likhte to 1 + 2 + 3 + 4 = 10, galat
```

`j - i + 1` yahan nahi: wo `[c b]` ki length hai, aur wo to kharab window hai.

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

# PARIVAAR 3: SIZE k diya hai, `if` (13 se 18)

Size pakka hai, isliye `while` nahi, `if`: ek aaya to ek hi gaya.

## 13. MAX SUM OF K ([GFG](https://www.geeksforgeeks.org/problems/max-sum-subarray-of-size-k5313/1))

Lagaatar **theek k** number ka sabse bada jod.

```
[2, 1, 5, 1, 3, 2],  k = 3   ->   9      [5 1 3]
```

**TEMPLATE** (yahi aage CARDS me copy hoga)

```
sum = 0,  i = 0,  j = 0,  maxSum = INT_MIN             0 nahi: sab minus hon to jawab bhi minus
while (j < n)   sum += nums[j]
    if (j - i + 1 >= k)                                size di hai, isliye while ki jagah if
        maxSum = max(maxSum, sum),   sum -= nums[i],   i++          pehle likho, phir nikaalo
    j++
return maxSum
```

[CODE](../02_SLIDING_WINDOW/01_max_sum_k.cpp)

---

## 14. MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS ([LC-1423](https://leetcode.com/problems/maximum-points-you-can-obtain-from-cards/))

Card line me hain. Har baar sirf sabse left ya sabse right wala utha sakte ho. Kul **theek k** card uthao, sabse zyada jod kitna?

```
[1, 2, 3, 4, 5, 6, 1],  k = 3   ->   12      right se 5 6 1
```

**TRICK:** uthaye hue bikhre ho sakte hain (kuch left, kuch right), par jo BACHE wo hamesha beech me lagaatar, `n - k` card.
<ins>**Uthana sabse ZYADA hai, to jo bacha uska jod sabse KAM.**</ins> `total - minSum`

```
total 22,  k = 3                [ ] = uthaye

[1  2  3] 4  5  6  1            bacha 16      uthaya 6
[1  2] 3  4  5  6 [1]           bacha 18      uthaya 4
[1] 2  3  4  5 [6  1]           bacha 14      uthaya 8
 1  2  3  4 [5  6  1]           bacha 10      uthaya 12      <-- ye
```

**TEMPLATE** (do function: `minSumK` = upar MAX SUM OF K, bas `max` ki jagah `min`)

```
maxScore(nums, k):
    total = saare card ka jod
    if (n - k == 0) return total                 saare utha liye, beech me kuch bacha hi nahi
    minSum = minSumK(nums, n - k)                size k nahi, n - k: jo beech me BACHE
    return total - minSum

minSumK(nums, k):
    sum = 0,  i = 0,  j = 0
    minSum = INT_MAX                             min dhoondhna hai. INT_MIN reh gaya to wahi sabse kam rahega
    while (j < n)
        sum += nums[j]
        if (j - i + 1 >= k)
            minSum = min(minSum, sum)
            sum -= nums[i],  i++
        j++
    return minSum
```

**REDUCE X ka bhai:** dono me kinaron se uthao, beech wala dhoondho.

```
REDUCE X      beech ka JOD pata (total - x)          LENGTH dhoondho, sabse lambi       while
CARDS         beech ki LENGTH pata (n - k)           JOD dhoondho, sabse kam            if
```

[CODE](../02_SLIDING_WINDOW/15_max_points_from_cards.cpp)

---

## 15. FIND ALL ANAGRAMS IN A STRING ([LC-438](https://leetcode.com/problems/find-all-anagrams-in-a-string/))

`s` badi, `p` chhoti. `s` me jahan-jahan `p` ka anagram hai (wahi character, order koi bhi), un sabke shuru ke index ki list.

```
s = "cbaebabacd",  p = "abc"   ->   [0, 6]      "cba" aur "bac"
```

**Pehchaan:** size `p` ne de di = `if`. Order nahi dekhna, sirf ginti same ho = map.

**TEMPLATE** (MAX SUM OF K hi, jod ki jagah ginti ka map. Yahi aage PERMUTATION me)

```
mp1 = p ki ginti,   mp2 = window ki ginti
while (j < s.size())   mp2[s[j]]++
    if (j - i + 1 == p.size())
        if (mp1 == mp2)   ans.push_back(i)
        mp2[s[i]]--,   0 ho gaya to erase,   i++          erase nahi kiya to {e: 0} pada rahega, index 6 wala "bac" chhoot jaata
    j++
return ans
```

**MIN WINDOW me EK map tha, yahan DO kyun?** Wahan window me faltu bhi chalta tha, to "kitne chahiye" ginna pada. Yahan size theek `p` jitni hai, faltu ki jagah hi nahi, to seedha dono map barabar dekh lo.

[CODE](../02_SLIDING_WINDOW/08_find_all_anagrams.cpp)

---

## 16. PERMUTATION IN STRING ([LC-567](https://leetcode.com/problems/permutation-in-string/))

`s2` me kahin `s1` ka koi permutation hai? Haan / na.

```
s1 = "ab",  s2 = "eidbaooo"   ->   true      "ba"
```

**Upar FIND ALL ANAGRAMS hi hai** (permutation = anagram). Bas index ki list nahi, mila to wahin `true`:

```diff
  mp1 = s1 ki ginti
- while (j < s2.size())                          window hamesha BADE pe, aur yahan bada s2 hai
      if (mp1 == mp2)   return true              push_back(i) ki jagah
  return false
```

**Ye laal kyun:** upar bada PEHLE likha tha (`s`, `p`), yahan bada BAAD me (`s1`, `s2`). Aankh band karke copy kiya to window chhote pe chal jaati.

[CODE](../02_SLIDING_WINDOW/09_permutation_in_string.cpp)

---

## 17. CONTAINS DUPLICATE II ([LC-219](https://leetcode.com/problems/contains-duplicate-ii/))

Koi do barabar number hain jinke index ka farak k TAK ho? Haan / na.

```
[1, 2, 3, 1],  k = 3   ->   true      index 0 aur 3
```

**Pehchaan:** seedha loop wala sawaal hai: "ye number pichhle k me dikha tha?" Window bas naam ki, pichhle k number ka SET.

**TEMPLATE**

```
if (k <= 0) return false,   st = khaali set
while (j < n)
    if (st me nums[j] hai)   return true                PEHLE dekho, daalna baad me, warna khud se hi mil jaata
    if (j - i + 1 > k)   st.erase(nums[i]),   i++       > k, >= nahi: farak theek k bhi chalta hai
    st.insert(nums[j]),   j++
return false
```

**Bina window ke bhi:** map me har number ka PICHHLA index. Number map me **pehle se ho** aur `j - mp[nums[j]] <= k` ho to true, phir `mp[nums[j]] = j`. Pehle se hai ya nahi, ye na dekha to `mp` naye number ka 0 de deta, `[1,2,3]` pe bhi true aa jaata.

[CODE](../02_SLIDING_WINDOW/17_contains_duplicate_within_k.cpp)

---

## 18. SLIDING WINDOW MAXIMUM ([LC-239](https://leetcode.com/problems/sliding-window-maximum/))

Size k ki window left se right khiskao. **Har window** ka sabse bada number batao.

```
[1, 3, -1, -3, 5, 3, 6, 7],  k = 3   ->   [3, 3, 5, 5, 6, 7]
```

> [!CAUTION]
> **TRICK: <ins>DEQUE, aur usme INDEX.</ins>** Deque bhool gaye to poora sawaal gaya.
>
> Jod me ek nikla to ghata dete the. Max nikal gaya to agla max kaun? Isliye line laga ke rakho, dono taraf se nikaalte hue:
>
> ```
> PEECHE se    naye se CHHOTE nikaalo       naye ke rehte wo kabhi max nahi banenge   (monotonic stack wali chaal)
> AAGE se      jo window se BAHAR gaya      dq.front() == i - k
>
> front hamesha sabse bada
> ```
>
> **`i - k` kyun?** k = 3, `i` = 4 pe window index 2 3 4 hai. `4 - 3 = 1`, wahi index abhi bahar gaya.

**TEMPLATE**

```diff
  har i pe
-     if (!dq.empty() && dq.front() == i - k)   dq.pop_front()
      while (!dq.empty() && nums[dq.back()] <= nums[i])   dq.pop_back()        dono me !dq.empty() PEHLE, warna crash
      dq.push_back(i)
      if (i >= k - 1)   ans.push_back(nums[dq.front()])                        pehli window k - 1 pe poori.  Sirf DEKHO, nikaalo mat
  return ans
```

### Bhool gaya? Ek baar chala ke dekh

```
i    aaya    aage se            peeche se         dq me (number)      ans
0     1                                           1                   -
1     3                         1 gaya            3                   -
2    -1                                           3 -1                3       window poori hui
3    -3      0 bahar, par wo                      3 -1 -3             3
             pehle hi nikal chuka
4     5      index 1 (3) gaya   -3, -1 gaye       5                   5
```

MIN chahiye ho to peeche wali shart ulti: `nums[dq.back()] >= nums[i]`.

[CODE](../02_SLIDING_WINDOW/14_sliding_window_maximum.cpp)

