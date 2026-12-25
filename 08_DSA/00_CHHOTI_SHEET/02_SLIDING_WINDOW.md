# SLIDING WINDOW: CHHOTI SHEET (pehchaan ke liye)

Code ke liye badi sheet 02. Yahan har sawaal me teen line: sawaal, example jahan trick dikhti hai, aur ANCHOR.

Sawaal padh ke pehle ye dekh. Isi se hissa tay hota hai:

| Sawaal me ye dikha | Hissa |
|---|---|
| "sabse lamba" | 1 |
| "sabse chhota" | 2 |
| "kitne" | 3 |
| window ka size k diya hai | 4 |
| left ya right kinare se uthana hai | 5 |
| minus number aur jod saath | sliding window nahi, prefix sum + map |

## 1. "SABSE LAMBA" maanga

Kaam ek hi: window kharab hui to left se nikaalo, length while ke BAAD. Farak sirf ye ki "kharab" kya hai.

```
Koi character repeat na ho.                                              LC-3 No-Repeat
    a b b a          j = 2:  [a b b]  ->  a [b b]  ->  a b [b]           ek aaya, do nikle
    ANCHOR   while (mp[s[j]] > 1)                 kharab = jo abhi aaya wahi do baar

Zyada se zyada k character badal ke sab same.                            LC-424 Character Replacement
    [A A B A B],  k = 1      length 5, A teen baar, to 5 - 3 = 2 badalne padenge. 2 > 1
    ANCHOR   while (j - i + 1 - maxFreq > k)      kharab = badalne wale k se zyada

Zyada se zyada k zero ko 1 bana ke 1 ki line.                            LC-1004 Consecutive Ones III
    1 1 1 0 0 [0],  k = 2    teesra zero aaya. Left se tab tak nikaalo jab tak ek zero na nikle
    ANCHOR   while (zeroCount > k)                kharab = zero k se zyada. Map nahi, ek ginti

Do basket, har basket me ek type.                                        LC-904 Fruit
    0 1 [2] 2                teesra type aaya, 0 nikla. Jawab [1 2 2] = 3
    ANCHOR   while (mp.size() > 2)                kharab = 2 se zyada type

Zyada se zyada k alag character.                                         LC-340 At Most K Distinct
    e c e [b] a,  k = 2      teesra character b aaya, left se e aur c nikle
    ANCHOR   while (mp.size() > k)                Fruit hi hai, 2 ki jagah k

s ko t banane ka kharcha budget ke andar.                                LC-1208 Budget
    kharcha 1 1 1 [2],  budget 3     jod 5 ho gaya, left se do nikle, bacha [1 2]
    ANCHOR   while (cost > maxCost)               kharab = jod budget se zyada. Map nahi, ek jod
```

## 2. "SABSE CHHOTA" maanga

Yahan ulta hai: window THEEK hai tab tak nikaalo, aur length while ke ANDAR likho.

```
Positive numbers, jod >= target wala sabse chhota tukda.                 LC-209 Min Size Subarray Sum
    [2 3 1 2] 4 3,  target 7     jod 8, theek. Length 4 likho, phir 2 nikaalo. Jawab [4 3] = 2
    ANCHOR   while (sum >= target)                andar hi  size = min(size, j - i + 1)

s ki sabse chhoti window jisme t ke saare character.                     LC-76 Min Window
    [A D O B E C] O D E B A N C,  t = ABC     C aate hi teeno mil gaye, length 6. Jawab "BANC"
    ANCHOR   while (count == 0)                   mp = kaun kitna CHAHIYE,  count = kitne baaki
```

## 3. "KITNE" maanga

Teeno me ginti hai, par teeno ki line alag hai.

```
Kitne tukde jinka guna k se KAM.                                         LC-713 Product Less Than K
    10 [5 2] 6,  k = 100     window [5 2] theek. 2 pe KHATAM hone wale: [2] aur [5 2] = 2 tukde
    ANCHOR   count += j - i + 1                   window theek, to j pe khatam hone wale sab theek

Kitne tukde jinme THEEK k alag number.                                   LC-992 K Different
    1 2 1,  k = 2            2 tak alag wale 6.  1 tak alag wale 3: [1] [2] [1].  Theek 2 wale 6 - 3 = 3
    ANCHOR   atMostK(k) - atMostK(k - 1)          seedha nahi banta: "theek k" pe window kab chhoti karun, tay nahi

Kitne substring jinme a, b, c TEENO maujood.                             LC-1358 All Three
    a a a [c b]              b aate hi teeno mile, i chal ke index 3 pe ruka. Shuru 0, 1, 2 theek = 3
    ANCHOR   ans += i                             Min Window ka code. while ke BAAD, i se pehle ke saare shuru theek
```

- **"k se kam" / "k tak":** j pe KHATAM hone wale gino, `j - i + 1`.
- **"sab maujood":** i se pehle SHURU hone wale gino, `i`.
- **"theek k":** do baar bulao aur ghatao.

## 4. Window ka SIZE k diya hai

Size pakka hai, isliye `while` nahi, `if`: ek aaya to ek hi gaya.

```
Har k size ki window ka jod, sabse bada.                                 Max Sum of K
    2 1 5 1 3 2,  k = 3      [2 1 5] = 8  ->  [1 5 1] = 7  ->  [5 1 3] = 9
    ANCHOR   if (j - i + 1 >= k)                  pehle jawab likho, phir left wala nikaalo

s me p ke saare anagram kahan shuru hote hain.                           LC-438 Find All Anagrams
    [c b a] e b a [b a c] d,  p = abc         index 0 aur index 6
    ANCHOR   if (mp1 == mp2) ans.push_back(i)     do map: mp1 = p ki ginti, mp2 = window ki ginti

Kya s2 me s1 ka koi anagram hai.                                         LC-567 Permutation in String
    s1 = ab,  s2 = e i d [b a] o o o
    ANCHOR   if (mp1 == mp2) return true          438 hi hai. s1 chhota hai, window s2 pe chalti hai

Do barabar number jinke index ka farak <= k.                             LC-219 Contains Duplicate II
    1 2 3 [1],  k = 3        aakhri 1 aaya to set me pehle se 1 tha = true
    ANCHOR   if (st.count(nums[j]) > 0)           k ki window ka SET: pehle jaancho, purana nikaalo, phir daalo

Har k size ki window ka sabse bada number.                               LC-239 Sliding Window Maximum
    1 3 -1 -3 [5],  k = 3    5 aaya: 3 window se bahar, AAGE se gaya.  -1 aur -3 chhote, PEECHE se gaye
    ANCHOR   deque me INDEX                       aage se purana (if), peeche se chhote (while), front = jawab
```

## 5. Left ya right KINARE se uthana hai

Kinaron se uthaya, to jo BACHA wo beech me lagaatar pada hai. Window us bache hue pe lagao.

```
Dono kinaron se kul k card, jod sabse bada.                              LC-1423 Cards
    [1 2 3 4] 5 6 1,  k = 3      beech me 7 - 3 = 4 bache. Sabse kam bacha 10, to 22 - 10 = 12
    ANCHOR   Total - minSumK(nums, n - k)         k card diye = size pakka = if

Kinaron se number hata ke x ko theek 0 karo, kam se kam kitne.           LC-1658 Reduce X to Zero
    3 2 [5 1 1] 4,  x = 9        16 - 9 = 7 beech me bachna chahiye. Sabse lambi [5 1 1], to 6 - 3 = 3
    ANCHOR   target = total - x                   jod diya = while. Jawab n - maxLen
```
