# PATTERN 07: BINARY SEARCH

mid nikaalo, EK tulna se tay karo kaunsa aadha phenkna hai. Range array ke index ki ho sakti hai (1 se 16), ya JAWAB ki: speed, capacity, din (17 se 22).

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| sorted + target ka index | mid ko target se milao | Binary Search |
| sorted + na mile to kahan baithega | wahi, ant me `return low` | Search Insert |
| sorted + number dohraye, pehla / aakhri | mila to ruko mat: ans me likho, aage dekho | First and Last |
| sorted + "x se chhote / bade kitne" | lower_bound / upper_bound, bade = n - index | Bound, Spells and Potions, Max Team Size |
| kitne number chun sakte ho ki JOD had me rahe | sort, chalta jod, phir bound | Limited Sum |
| waqt <= t me sabse bada | AAKHRI wala loop, `==` ki jagah `<=` | Time Map |
| matrix jo ek lambi sorted line hai | `mid / col`, `mid % col` | 2D Matrix |
| ghuma hua sorted + target | mid ko `nums[low]` se: kaunsa aadha sorted | Search in Rotated |
| ghuma hua sorted + sabse chhota | mid ko `nums[high]` se, `high = mid` | Find Min, Find Min II |
| sorted nahi, par O(log n) + choti | mid ko `nums[mid + 1]` se | Find Peak |
| sorted + x ke sabse paas k number | BS window ke START pe | K Closest |
| sorted + sab do baar, ek akela | mid even / odd + `nums[mid - 1]` | Single Element |
| "kam se kam X jisse kaam ho jaaye" | JAWAB pe BS, pehla HAAN | Koko, Ship, Split, Bouquets |
| "sabse kam ko zyada se zyada karo" | JAWAB pe BS, aakhri HAAN | Cows |
| har element ka saathi, had ke andar sabse door | sorted copy + har element pe BS | Soldiers |
| do sorted array ka median, O(log) | BS "A se kitne left me" pe | Median |

**Kab NAHI:** aadha phenkne ki pakki wajah na ho (na sorted, na "X se hua to X + 1 se bhi hoga") to BS nahi. "Ek TIME pe kitne saath" = line sweep (15 INTERVALS).

---

## `high = mid - 1` ya `high = mid`?

**Mid dekh liya, ab uski zaroorat nahi** (jawab nahi hai, ya `ans` me likh liya):

```
while (low <= high)
    high = mid - 1                Binary Search, First and Last, Rotated, Koko aur uske bhai
```

<ins>**Mid KHUD jawab ho sakta hai, aur kahin likha nahi:**</ins>

```
while (low < high)
    high = mid                    Find Min, Find Peak, K Closest
```

```
[3, 1, 2]  me sabse chhota.   mid 1 pe 1 mila, wahi jawab hai
           high = mid - 1  kiya to 1 haath se gaya, jawab 3 aata.   Isliye high = mid
```

---

# PARIVAAR 1: seedhi binary search (1 se 5)

## 1. BINARY SEARCH ([LC-704](https://leetcode.com/problems/binary-search/))

Sorted number me target ka index do. Na mile to -1.

```
[-1, 0, 3, 5, 9, 12], target 9   ->   4
```

```
low = 0,  high = n - 1
while (low <= high)
    mid = low + (high - low) / 2
    if (nums[mid] == target)       return mid
    else if (nums[mid] < target)   low = mid + 1
    else                           high = mid - 1
return -1
```

[CODE](../07_BINARY_SEARCH/01_binary_search.cpp)

---

## 2. SEARCH INSERT POSITION ([LC-35](https://leetcode.com/problems/search-insert-position/))

Sorted number me target ka index do. Na mile to wo index do jahan target baithega.

```
[1, 3, 5, 6], target 2   ->   1
```

**Upar BINARY SEARCH copy kar, bas:**

```
return low

kyun :  mid 1 (3) bada, high = 0.   mid 0 (1) chhota, low = 1.   low 3 pe khada hai: 2 yahin baithega
```

[CODE](../07_BINARY_SEARCH/02_search_insert_position.cpp)

---

## 3. SEARCH A 2D MATRIX ([LC-74](https://leetcode.com/problems/search-a-2d-matrix/))

Har row sorted, aur har row ka pehla number pichhli row ke aakhri se bada. Target hai? true / false.

```
 1   3   5   7
10  11  16  20        target 3   ->   true
23  30  34  60
```

<ins>**TRICK: row ke peeche row jodo to poori matrix EK lambi sorted line hai.**</ins>

**Upar BINARY SEARCH copy kar, bas:**

```
high = row * col - 1
nums[mid] ki jagah  matrix[mid / col][mid % col]
return mid / -1  ki jagah  true / false

kyun col :  line ka index 5 = 11.   ek row me 4 khaane:  5 / 4 = row 1,  5 % 4 = column 1.   matrix[1][1] = 11
```

[CODE](../07_BINARY_SEARCH/07_search_2d_matrix.cpp)

---

## 4. FIND FIRST AND LAST POSITION ([LC-34](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/))

Sorted number hain, dohraye bhi. Target ka PEHLA aur AAKHRI index do. Na mile to {-1, -1}.

```
index :   0  1  2  3  4  5
nums  :   5  7  7  8  8  10        target 8   ->   {3, 4}
```

**Dikkat:** normal BS pehli baar me index 4 wala 8 pakad leta hai aur ruk jaata hai. Par pehla 8 to index 3 pe hai.

<ins>**TRICK: 8 mila to likh lo, par ruko mat. Pehla chahiye to LEFT me aur dekho, aakhri chahiye to RIGHT me.**</ins>

```
PEHLA 8 dhoondho
mid 2 :  7 chhota hai              RIGHT jao
mid 4 :  8 mila, ans[0] = 4        LEFT jao, shayad aur pehle bhi ho
mid 3 :  8 mila, ans[0] = 3        LEFT jao, ab kuch bacha nahi          pehla = 3

AAKHRI 8 dhoondho
mid 2 :  7 chhota hai              RIGHT jao
mid 4 :  8 mila, ans[1] = 4        RIGHT jao, shayad aur aage bhi ho
mid 5 :  10 bada hai               LEFT jao, ab kuch bacha nahi          aakhri = 4
```

**TEMPLATE**

```
ans = {-1, -1}

BINARY SEARCH
    if (nums[mid] == target)
        ans[0] = mid
        high = mid - 1              LEFT

low = 0,  high = n - 1              dobara shuru se

BINARY SEARCH
    if (nums[mid] == target)
        ans[1] = mid
        low = mid + 1               RIGHT

return ans
```

[CODE](../07_BINARY_SEARCH/03_first_last_position.cpp)

---

## 5. TIME BASED KEY-VALUE STORE ([LC-981](https://leetcode.com/problems/time-based-key-value-store/))

Do function banane hain:

```
set(key, value, time)     is time pe key ki ye value rakh do.   Time hamesha badhta hi aayega
get(key, time)            is time pe key ki value kya thi?      Kuch na rakha ho to ""
```

```
set(foo, bar, 1)
set(foo, bar2, 2)
set(foo, bar3, 4)
set(foo, bar4, 6)            foo  ->  {1, bar}  {2, bar2}  {4, bar3}  {6, bar4}

get(foo, 5)   ->   bar3      4 pe bar3 rakha, 6 pe badlega.  5 pe bar3 hi chal raha hai
```

**Dikkat:** 5 list me hai hi nahi, to `== 5` kabhi nahi milega.

<ins>**TRICK: time <= 5 mila to ans likh lo, aur RIGHT jao: shayad 5 ke aur paas wala, better mil jaaye.**</ins>

```
mid 1 :  2 <= 5  haan      ans = bar2       RIGHT jao, better dhoondho
mid 2 :  4 <= 5  haan      ans = bar3       better mila.  RIGHT jao
mid 3 :  6 <= 5  nahi                       LEFT jao, khatam

jawab bar3
```

**TEMPLATE**

```
mp :  key  ->  {time, value} ki list

set
    mp[key].push_back({timestamp, value})

get
    if (key mp me nahi)   return ""
    ans = ""

    BINARY SEARCH  (us key ki list pe)
        if (temp[mid].first <= timestamp)
            ans = temp[mid].second
            low = mid + 1
        else
            high = mid - 1

    return ans
```

[CODE](../07_BINARY_SEARCH/13_time_based_key_value_store.cpp)

---

# PARIVAAR 2: BOUND (6 se 10)

## 6. LOWER / UPPER BOUND (C++ STL) ([GFG lower](https://www.geeksforgeeks.org/problems/implement-lower-bound/1), [GFG upper](https://www.geeksforgeeks.org/problems/implement-upper-bound/1))

### LOWER BOUND KYUN, UPPER BOUND KYUN

<ins>**RATNA NAHI: CHHOTA ARRAY LO, DONO BOUND NIKAAL KE DEKHO, JO HAATH KI GINTI SE MILE WAHI.**</ins>

```
index    0   1   2   3   4   5   6
         1   2   3   3   4   5   6          x = 3

LOWER BOUND   PEHLA  >= 3     index 2      BARABAR BHI CHALEGA
UPPER BOUND   PEHLA  >  3     index 4      SIRF BADE CHAHIYE
```

**KITNE HAIN? (n = 7)**

```
3 YA 3 SE BADE     n - LOWER   =  7 - 2  =  5       3 3 4 5 6
SIRF 3 SE BADE     n - UPPER   =  7 - 4  =  3       4 5 6

3 YA 3 SE CHHOTE   UPPER       =  4                 1 2 3 3
SIRF 3 SE CHHOTE   LOWER       =  2                 1 2
```

**BS KIS TARAF JAAYE? MIL GAYA TO JEB ME RAKHO, PHIR:**

```
PEHLA CHAHIYE  (>= x)     ans = mid,  high = mid - 1      PEECHE JAO     SPELLS
AAKHRI CHAHIYE (<= x)     ans = mid,  low  = mid + 1      AAGE JAO       SOLDIERS
```

### DONO KAISE CHALTE HAIN

Sirf SORTED list pe. Left se chalo, jo PEHLA number shart poori kare uska INDEX. Mila to wahin ruko.

<ins>**lower_bound(x) = pehla number jo `>= x`**</ins> (barabar bhi chalega)

<ins>**upper_bound(x) = pehla number jo `> x`**</ins> (barabar nahi chalega)

```
index :   0    1    2    3    4
v     :   10   20   20   30   40          x = 20

lower_bound(20)                           upper_bound(20)
index 0 :  10 >= 20   nahi                index 0 :  10 > 20   nahi
index 1 :  20 >= 20   haan, ruko          index 1 :  20 > 20   nahi, barabar hai
           jawab 1                        index 2 :  20 > 20   nahi, barabar hai
                                          index 3 :  30 > 20   haan, ruko
                                                     jawab 3
```

**Ginti isse kaise banti hai**

```
10 | 20   20   30   40        20 se CHHOTE  =  line ke left me 1     =  lower_bound
10   20   20 | 30   40        20 se BADE    =  line ke right me 2    =  n - upper_bound  =  5 - 3
```

**TEMPLATE**

```
lb = lower_bound(v.begin(), v.end(), x) - v.begin()
ub = upper_bound(v.begin(), v.end(), x) - v.begin()

koi na mile (x = 50)  ->  n deta hai, yahan 5.  -1 nahi
```

**NUMBER ARRAY ME HAI HI NAHI TO?**

```
index    0   1   2   3
         2   7   9   18            n = 4

x = 1      SABSE CHHOTE SE BHI CHHOTA    dono index 0         upper - 1 = -1    ANDAR KOI NAHI, YE DEKH LENA
x = 8      BEECH ME                      dono index 2         upper - 1 =  1    7
x = 54     SABSE BADE SE BHI BADA        dono index 4 (n)     upper - 1 =  3    18
```

Code file nahi, ye STL hai. Chalta hua neeche SOLDIERS aur MAX TEAM SIZE me.

---

## 7. STRENGTH OF SOLDIERS (Telstra iMocha OA)

Har soldier ka ek badla dhoondho, baaki soldiers me se. Badla uske 3 GUNA tak hi taakatwar ho sakta hai, aur farak SABSE BADA ho. Barabar farak pe zyada taakat wala, koi na mile to 0.

```
[18, 7, 9, 2]   ->   [2, 18, 18, 0]

soldier 7 :   7 x 3 = 21 tak.     18 se farak 11,  9 se 2,  2 se 5        badla 18
soldier 2 :   2 x 3 = 6 tak.      18, 7, 9 teeno bade                     koi nahi, 0
```

Sorted line me sabse bada farak hamesha KINARE pe milta hai: ya sabse chhota, ya 3 guna tak ka sabse bada. Bas ye do dekho.

<ins>**Dono farak ISI soldier se: `nums[i]` dono me wahi rehta hai, sirf kinara badalta hai.**</ins>

```
soldier 18 khada hai,  dummy = 2 7 9 18,  j = 3

diff   =  nums[i] - dummy[j]   =  18 - 18  =  0         right kinara: limit tak ka sabse bada
diff2  =  nums[i] - dummy[0]   =  18 - 2   =  16        left kinara: sorted hai, sabse chhota index 0 pe hi
                                                        16 bada, badla 2
```

```
dummy = 2 7 9 18

soldier 7  :  limit 21, j = 3.    18 tak 11,  2 tak 5        diff bada       18
soldier 18 :  limit 54, j = 3.    18 tak 0,   2 tak 16       diff2 bada      2
soldier 2  :  limit 6.   mid 1 (7) > 6, high = 0.   low 0, high 0:  mid 0 (2) <= 6, j = 0        0
              while (low < high) hota to yahin ruk jaata, index 0 dekha hi nahi, j = -1, dummy[-1] bahar

1 2 3 4 5, soldier 3 :  5 tak 2,  1 tak 2,  barabar          bada wala       5
```

```
dummy = nums ki copy, sort           copy kyun: jawab original order me dena hai
for har nums[i]
    limit = 3 * nums[i]

    BINARY SEARCH dummy pe, low = 0, high = n - 1
        if (dummy[mid] <= limit)
            j = mid,  low = mid + 1              limit tak ka sabse BADA chahiye
        else
            high = mid - 1

    if (j == 0)
        push 0                                   limit tak bas soldier khud hai
    else
        diff  = abs(nums[i] - dummy[j])          bade kinare se
        diff2 = abs(nums[i] - dummy[0])          chhote kinare se
        if (diff >= diff2)  push dummy[j]        barabar pe zyada taakat wala
        else                push dummy[0]
```

<ins>**POORE BINARY SEARCH KI JAGAH YE EK LINE BHI CHALEGI: `j = UPPER BOUND(limit) - 1`**</ins>

```
index    0   1   2   3   4   5
dummy    2   3   6   6   8   20

             lower    upper    upper - 1    chahiye
limit 6        2        4          3           3
limit 9        5        5          4           4

upper = limit se bada PEHLA, yaani range ke bahar.   Ek peeche = range ka aakhri = j
j = upper_bound(dummy.begin(), dummy.end(), limit) - dummy.begin() - 1
```

[CODE](../07_BINARY_SEARCH/15_strength_of_soldiers.cpp)

---

## 8. SUCCESSFUL PAIRS OF SPELLS AND POTIONS ([LC-2300](https://leetcode.com/problems/successful-pairs-of-spells-and-potions/))

Har spell ke liye batao: kitne potions ke saath `spell * potion >= success` banta hai?

```
spells = 5 1 3,   potions = 1 2 3 4 5,   success = 7     ->   4 0 3
```

**DO ARRAY DIYE HAIN, BINARY SEARCH KAHAN SE AAYA?** Ek spell uthao, poori line likho:

```
index        0    1    2    3    4
potions      1    2    3    4    5
spell 5      5   10   15   20   25          success = 7
             nahi | haan haan haan haan     index 1 ke baad SAB haan

5 - 1 = 4                                   ek-ek ginna nahi pada, bas PEHLA haan chahiye
```

<ins>**NAHI NAHI | HAAN HAAN HAAN DIKHA = PEHLA HAAN DHOONDHO = BINARY SEARCH (lower_bound).**</ins> Ye line tabhi banti hai jab potions SORTED ho, isliye pehle sort.

<ins>**TRICK: JISKO ARRAY ME DHOONDHNA HAI, USE SAWAAL KI SHART ME AKELA KAR DO. MULTIPLY HAI TO DIVIDE.**</ins>

```
SOLDIERS    x <= 3 * nums[i]             x pehle se akela             upper_bound - 1
POTIONS     spell * x >= success         x akela nahi
            x >= success / spell         spell udhar gaya, ab akela   lower_bound
```

Har spell ko har potion se multiply kiya to 1 lakh x 1 lakh, bahut zyada. Divide = har spell pe bas ek baar.

<ins>**DIVIDE UPAR WALA (ceil), KOKO JAISA:**</ins>

```
spell 3,  success 7        7 / 3 = 2.33
neeche wala 2  :  3 x 2 = 6      kam pad gaya
upar wala   3  :  3 x 3 = 9      chal gaya        lower_bound(3) = index 2,   5 - 2 = 3
```

```
sort(potions)
for har spells[i]
    long long minPotion = ceil((double)success / spells[i])       (double) na lagaya to 7 / 3 pehle hi 2
                      ya  (success + spells[i] - 1) / spells[i]   dono ek hi baat
    k = lower_bound(potions, minPotion) - begin                   koi na mile to k = n, jawab 0
    ans[i] = n - k                                                k se aakhir tak sab chalenge
```

[CODE](../07_BINARY_SEARCH/20_spells_and_potions.cpp)

---

## 9. LONGEST SUBSEQUENCE WITH LIMITED SUM ([LC-2389](https://leetcode.com/problems/longest-subsequence-with-limited-sum/))

Har query ke liye: zyada se zyada kitne number chun sakte ho, jinka jod query ya usse kam rahe?

```
nums = 4 5 2 1,   queries = 3 10 21     ->   2 3 4
```

<ins>**SAWAAL JOD KO TOL RAHA HAI? TO ARRAY KO JOD KA BANA DO.**</ins>

```
index      0  1  2  3
sort       1  2  4  5        zyada number chahiye, to chhote pehle uthao
jod        1  3  7  12       chalta jod: nums[i] += nums[i - 1]
```

**UPPER BOUND KYUN?** Sort kiya, jod lagaya, ab usme 3 dhoondhne chale:

```
haath se   1 + 2 = 3                          2 number chune, jawab 2 chahiye
lower      3 khud index 1 pe baitha hai       1 aaya, ek kam
upper      3 ke aage nikal ke index 2         2 aaya, haath se mil gaya, yahi lo
```

```
sort(nums)
for i = 1 se:     nums[i] += nums[i - 1]
har query pe:     ans me daalo   upper_bound(nums, query) - begin
```

[CODE](../07_BINARY_SEARCH/21_longest_subsequence_limited_sum.cpp)

---

## 10. MAXIMUM TEAM SIZE (HackerRank)

Har bande ka start aur end time diya hai. Team me kam se kam EK banda aisa ho jo baaki SAB se overlap kare. Sabse badi team kitni?

```
start = [1, 6, 4, 3, 1],  end = [2, 7, 5, 8, 2]   ->   3
```

```
time          1   2   3   4   5   6   7   8
[1,2]         |===|                                       3 se pehle khatam, hatao
[1,2]         |===|                                       3 se pehle khatam, hatao
[3,8]                 |===================|               IS PE KHADE HAIN
[4,5]                     |===|                           saath
[6,7]                             |===|                   saath

kul 5  -  2 hataye  =  3
```

<ins>**TRICK: ek bande pe khade ho. Jo mere aane se PEHLE khatam, aur jo mere jaane ke BAAD shuru, unhe hatao.**</ins>

**[3, 8] pe khade ho. Dono array sort kar lo, phir:**

```
3 ko END me dekho     mere aane se pehle kaun khatam?
                      end sorted :    2  2 | 5  7  8          3 se chhote   =  lower_bound(3)        =  2

8 ko START me dekho   mere jaane ke baad kaun shuru?
                      start sorted :  1  1  3  4  6 |         8 se bade     =  5 - upper_bound(8)    =  0

5 - 2 - 0 = 3
```

Jiska end mere start ke BARABAR hai wo us pal mujhse mil leta hai, use nahi hatana. Isliye sirf 3 se CHHOTE.

```
[1,3] [3,5] [5,7]   ->   3          END me upper_bound likha to 2
```

**TEMPLATE**

```
s = startTime ki copy, sort                      copy kyun: asli array se banda i ka start aur end uthana hai
e = endTime ki copy, sort

for har banda i
    lb = lower_bound(e, startTime[i])            start ko END me
    up = n - upper_bound(s, endTime[i])          end ko START me
    ans = max(ans, n - up - lb)

return ans
```

**Dhyan:** "ek WAQT pe sabse zyada kitne" maange to Line Sweep (15). Yahan "ek BANDE se kitne mile" hai.

[CODE](../07_BINARY_SEARCH/18_maximum_team_size.cpp)

---

# PARIVAAR 3: ROTATED (11 se 13)

## 11. SEARCH IN ROTATED SORTED ARRAY ([LC-33](https://leetcode.com/problems/search-in-rotated-sorted-array/))

Sorted array kisi jagah se ghuma hua hai. Target ka index do, na mile to -1.

```
[4, 5, 6, 7, 0, 1, 2], target 0   ->   4
```

```
BINARY SEARCH
    if (nums[mid] == target)   return mid

    if (nums[low] <= nums[mid])                              left sorted hai
                                                             <= kyun : [7] me low aur mid EK HI khaane pe, 7 <= 7
                                                             sirf < likha to andar aata hi nahi
        if (target >= nums[low] && target <= nums[mid])      >= kyun : [3, 4, 5] me 3 dhoondho, wo low pe HI baitha hai
            high = mid - 1                                   sirf > likha to right chale jaate, 3 kabhi nahi milta
        else
            low = mid + 1

    else                                                     right sorted hai
        if (target >= nums[mid] && target <= nums[high])
            low = mid + 1                                    isi me hai
        else
            high = mid - 1

return -1
```

[CODE](../07_BINARY_SEARCH/04_search_rotated.cpp)

---

## 12. FIND MINIMUM IN ROTATED SORTED ARRAY ([LC-153](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/))

Sorted array kisi jagah se ghuma hua hai. Sabse chhota NUMBER do.

```
[3, 4, 5, 1, 2]   ->   1
```

<ins>**TRICK: mid ko HIGH se compare karo, low se kabhi nahi.**</ins>

```
                    HIGH se                          LOW se
3 4 5 1 2           5 > 2   to right jao             5 > 3
1 2 3 4 5           3 < 5   to left jao              3 > 1

                    dono me alag jawab, sahi         dono me "mid bada", pata hi nahi kidhar jaayein
```

**TEMPLATE**

```
while (low < high)
    if (nums[mid] > nums[high])
        low = mid + 1                 chhota number right me hai
    else
        high = mid                    mid khud sabse chhota ho sakta hai

return nums[low]
```

[CODE](../07_BINARY_SEARCH/05_find_min_rotated.cpp)

---

## 13. FIND MINIMUM IN ROTATED SORTED ARRAY II ([LC-154](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/))

Wahi sawaal, bas ab number DOHRAYE bhi ho sakte hain.

```
[3, 1, 3, 3, 3]   ->   1
```

**Upar FIND MIN copy kar, bas ek case aur:**

```
if (nums[mid] > nums[high])        low = mid + 1
else if (nums[mid] < nums[high])   high = mid
else                               high--               mid aur high BARABAR
```

<ins>**TRICK: mid aur high barabar aa jaayein to aadha mat phenko, sirf `high--`.**</ins>

```
3 1 3 3 3       mid = 3, high = 3       chhota LEFT me hai
2 2 2 0 2       mid = 2, high = 2       chhota RIGHT me hai

barabar pe pata hi nahi kidhar jaayein.  Par high ko hatane me nuksaan nahi: wahi number mid pe bhi rakha hai
```

**`low++` kyun nahi?** Compare mid aur high ko kiya hai, low ko dekha hi nahi. Wo khud sabse chhota ho sakta hai.

```
[1, 3, 3]       mid 3, high 3 barabar.  low++ kiya to 1 hi nikal gaya, jawab 3.   Sahi 1
```

[CODE](../07_BINARY_SEARCH/19_find_min_rotated_II.cpp)

---

# AKELE (14 se 16)

## 14. FIND PEAK ELEMENT ([LC-162](https://leetcode.com/problems/find-peak-element/))

Peak = jo apne dono padosi se bada ho. Kisi bhi EK peak ka INDEX do. Do padosi kabhi barabar nahi, aur array ke bahar dono taraf minus infinity maano.

```
index :   0  1  2  3
nums  :   1  2  3  1          ->   2          3 apne dono padosi (2 aur 1) se bada
```

**Dikkat:** array sorted nahi hai, phir bhi O(log n) maanga hai. To mid ko kisse compare karein?

<ins>**TRICK: mid ko apne RIGHT padosi `nums[mid + 1]` se compare karo. Right wala bada hai to peak RIGHT me hi hoga.**</ins>

```
mid 1 :  2 < 3      right wala bada, chadhaai hai        RIGHT jao,  low = 2
mid 2 :  3 > 1      right wala chhota, dhalaan hai       mid khud peak ho sakta,  high = 2

low == high         jawab 2
```

**Right wala bada, to peak right me PAKKA kyun?**

```
2  3  ...      chadhte jao. Kahin gira to girne se pehle wala peak.
               Kahin nahi gira to aakhri number hi peak, uske baad minus infinity hai
```

**TEMPLATE**

```
while (low < high)
    if (nums[mid] < nums[mid + 1])
        low = mid + 1
    else
        high = mid                    mid khud peak ho sakta hai, isliye mid - 1 nahi

return low                            loop rukta hi tab hai jab low == high, to low ya high ek hi baat
```

[CODE](../07_BINARY_SEARCH/09_find_peak_element.cpp)

---

## 15. FIND K CLOSEST ELEMENTS ([LC-658](https://leetcode.com/problems/find-k-closest-elements/))

Sorted array, k aur x diya hai. x ke sabse paas wale k number do. Distance barabar ho to CHHOTA number jeetega.

```
[1, 2, 3, 4, 5],  k = 4,  x = 3   ->   [1, 2, 3, 4]          1 aur 5 dono 2 door, chhota jeeta
```

Array sorted hai, isliye jawab hamesha **saath-saath baithe k number** hain, yaani k size ki ek window. Bas ye pata karna hai ki window kahan se SHURU ho:

```
start 0 :   [1  2  3  4]  5
start 1 :    1 [2  3  4  5]            start 0 se n - k = 5 - 4 = 1 tak hi ho sakta
```

<ins>**TRICK: BS window ke START pe. Takkar sirf do ki: window ka PEHLA `arr[mid]`, aur window ke theek BAHAR wala `arr[mid + k]`.**</ins>

Yahi do kyun? Window ek kadam right khisko to pehla nikalta hai aur bahar wala andar aata hai. Beech wale wahi rehte hain.

```
mid = 0 :    [1  2  3  4]  5
              ^            ^
           arr[mid]     arr[mid + k]

x = 3 :   1 kitna door  3 - 1 = 2        5 kitna door  5 - 3 = 2      barabar, chhota jeeta, wahin raho     1 2 3 4
x = 5 :   1 kitna door  5 - 1 = 4        5 kitna door  5 - 5 = 0      1 zyada door, RIGHT khisko             2 3 4 5
```

Pehla zyada door hai to uske left wale aur bhi door honge, isliye poora left chhodo.

**TEMPLATE**

```
low = 0,  high = n - k

while (low < high)
    if (x - arr[mid] > arr[mid + k] - x)
        low = mid + 1                         pehla zyada door, use chhodo
    else
        high = mid                            mid khud start ho sakta hai

low se k number uthao                         arr[low] se arr[low + k - 1]
```

[CODE](../07_BINARY_SEARCH/16_find_k_closest_elements.cpp)

---

## 16. SINGLE ELEMENT IN A SORTED ARRAY ([LC-540](https://leetcode.com/problems/single-element-in-a-sorted-array/))

Sorted array hai, har number theek DO baar, sirf ek AKELA. Wo akela number do.

```
[1, 1, 2, 3, 3, 4, 4, 8, 8]   ->   2
```

XOR se nikal jaata hai, par wo O(n) hai. O(log n) chahiye to BS, aur mid pe index ka even / odd dekho:

```
index :   0  1    2    3  4    5  6    7  8
nums  :   1  1    2    3  3    4  4    8  8
          E  O         O  E    O  E    O  E            E = even, O = odd

akele se PEHLE :  jodi (even, odd) pe
akele ke BAAD  :  jodi (odd, even) pe, akele ne sabko ek khiska diya
```

```
mid 4 (even) :  3, peeche bhi 3.    jodi (odd, even), khisak gayi                akela PEECHE,  high = 3
mid 1 (odd)  :  1, peeche bhi 1.    jodi (even, odd), theek hai                  akela AAGE,    low = 2
mid 2 (even) :  2, peeche 1 alag.   khisakne ka saboot nahi                      AAGE,          low = 3
mid 3 (odd)  :  3, peeche 2 alag.   odd ka jodidaar peeche hona tha, nahi hai    akela PEECHE,  high = 2

low 3, high 2, khatam.   nums[high] = 2
```

**TEMPLATE**

```
if (ek hi number)   return nums[0]

BINARY SEARCH
    if (mid == 0)   return nums[mid]                 [1, 2, 2] : mid 0 pe aa gaya, peeche dekhne ko kuch nahi

    if (mid even)
        nums[mid] == nums[mid - 1]   ?   high = mid - 1   :   low = mid + 1
    else
        nums[mid] != nums[mid - 1]   ?   high = mid - 1   :   low = mid + 1

return nums[high]
```

[CODE](../07_BINARY_SEARCH/10_single_element.cpp)

---

# PARIVAAR 4: JAWAB PE (17 se 22)

## JAWAB PE BINARY SEARCH: high hilaun ya low?

Agle 6 sawaal me dhoondhna array me nahi, JAWAB me hai. Rattna kuch nahi, sawaal khud bolta hai:

```
sabse KAM maanga        ek mil gaya, to aur KAM dhoondho          high = mid - 1
sabse ZYADA maanga      ek mil gaya, to aur ZYADA dhoondho        low = mid + 1
```

`if` wala pata lag gaya to `else` apne aap uska ulta. Alag se sochna nahi.

```
Koko        sabse KAM speed                               high = mid - 1
Bus trips   sabse KAM time                                high = mid - 1
Ship        sabse KAM capacity                            high = mid - 1
Split       sabse bade hisse ko KAM karo                  high = mid - 1
Bouquets    sabse KAM din                                 high = mid - 1
Cows        sabse kam distance ko ZYADA karo              low = mid + 1
```

---

## 17. KOKO EATING BANANAS ([LC-875](https://leetcode.com/problems/koko-eating-bananas/))

Kelon ke dher hain aur `h` ghante. Ek ghante me EK hi dher se `k` kele khaati hai, kam bache to bas wahi, doosre dher pe nahi jaati. Sab h ghante me khatam ho jaaye, aisi sabse KAM speed kitni?

```
piles = [3, 6, 7, 11],  h = 8   ->   4
```

```
speed 6 :   1 + 1 + 2 + 2 =  6 ghante      ho gaya        ans = 6,  aur kam try karo
speed 3 :   1 + 2 + 3 + 4 = 10 ghante      nahi hua       speed badhao
speed 4 :   1 + 2 + 2 + 3 =  8 ghante      ho gaya        ans = 4,  aur kam: kuch bacha nahi
```

**TEMPLATE**

```
low = 1,  high = sabse bada dher

BINARY SEARCH
    if (solve(piles, h, mid))
        ans = mid
        high = mid - 1
    else
        low = mid + 1
return ans

solve
    long hours = 0                                   long: bade dher + speed 1 pe int se bahar chala jaata
    for har dher
        hours += ceil((double)piles[i] / mid)        7 kele, speed 3 = 2.33, yaani 3 ghante
    return hours <= h                                (double) na lagaya to 7 / 3 pehle hi 2 ban jaata
```

**Saare bhai ek nazar me** (shell wahi, sirf ye badalta hai)

| | mid kya hai | low | high | check (HAAN kab) | HAAN pe |
|---|---|---|---|---|---|
| Koko | speed | 1 | sabse bada dher | ghante <= h | `high = mid - 1` |
| Bus trips | ghadi ka time | 1 | 1e14 | trips >= totalTrips | `high = mid - 1` |
| Ship | capacity | sabse bhaari packet | saare packet ka jod | din <= D | `high = mid - 1` |
| Split Array | ek hisse ki had | sabse bada number | saare number ka jod | hisse <= k | `high = mid - 1` |
| Bouquets | din | sabse chhota din | sabse bada din | guldaste >= m | `high = mid - 1` |
| Cows | do gaay ki distance | 1 | sabse badi jagah | k gaay baith gayi | `low = mid + 1` |
| Soldiers | sorted copy ka index | 0 | n - 1 | `dummy[mid] <= limit` | `low = mid + 1` |

[CODE](../07_BINARY_SEARCH/06_koko_bananas.cpp)

---

## 18. MINIMUM TIME TO COMPLETE TRIPS ([LC-2187](https://leetcode.com/problems/minimum-time-to-complete-trips/))

Har bus ka apna ek chakkar ka time hai, saari bus ek saath ghoom rahi hain. Sab mila ke `totalTrips` chakkar sabse KAM kitne time me?

**Ghadi dekho, time aage badhao:** `time = [1, 2, 3]`, 5 chakkar chahiye

```
ghadi        bus 1     bus 2     bus 3      kul
  1            1         0         0         1
  2            2         1         0         3
  3            3         1         1         5      <- ho gaya, jawab 3
```

**KOKO hi hai, bas ye badla:**

```
              KOKO                    BUS
mid           speed                   ghadi ka time
low           1                       1                       same
high          sabse bada dher         1e14                    10^7 ki bus x 10^7 chakkar.  low, high, mid long long
HAAN kab      hours <= h              trips >= totalTrips
HAAN pe       high = mid - 1          high = mid - 1          same
```

**TEMPLATE** (alag `solve` nahi, ginti `while` ke ANDAR)

```
ans = 0,  low = 1,  high = 1e14          sab long long

while (low <= high)
    mid = low + (high - low) / 2

    currentTrips = 0                     har mid pe 0 se
    for (it : time)
        currentTrips += mid / it         seedha divide, ceil nahi

    if (currentTrips >= totalTrips)
        ans = mid
        high = mid - 1                   ho gaya, isse kam time me bhi hoga?
    else
        low = mid + 1
return ans
```

**ceil kyun hata?** 7 minute me 3 minute wali bus 2 chakkar **poore** karti hai. Teesra abhi raaste me hai, wo ginti me nahi.

[CODE](../07_BINARY_SEARCH/22_minimum_time_to_complete_trips.cpp)

---

## 19. CAPACITY TO SHIP PACKAGES WITHIN D DAYS ([LC-1011](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/))

Packet isi ORDER me, sab D din me bhejne hain. Ship ki sabse KAM capacity?

```
[3, 2, 2, 4, 1, 4],  D = 3   ->   6          [3, 2]  [2, 4]  [1, 4]
```

**KOKO hi hai, bas ye badla:**

```
              KOKO                    SHIP
mid           speed                   capacity
low           1                       sabse bhaari packet     capacity 3 pe 4 wala packet jaayega hi nahi
high          sabse bada dher         sab packet ka jod       ek hi din me sab chale gaye
HAAN kab      hours <= h              days <= D
HAAN pe       high = mid - 1          high = mid - 1          same
```

**solve**

```
days = 1,  sum = 0           pehla din to chal hi raha hai
for har packet w
    if (sum + w > mid)       chadhane se PEHLE dekho, jagah hai ya nahi
        days++,  sum = 0
    sum += w                 wahi packet naye din pe chadha
return days <= D
```

[CODE](../07_BINARY_SEARCH/08_ship_within_days.cpp)

---

## 20. SPLIT ARRAY LARGEST SUM ([LC-410](https://leetcode.com/problems/split-array-largest-sum/))

Array ko k tukdon me kaato, order wahi rahe. Har tarah ke cut me BADA tukda dekho. Un sab me sabse CHHOTA kaunsa?

```
[2, 3, 4],  k = 2   ->   5

2 | 3 4        2 aur 7       bada 7
2 3 | 4        5 aur 4       bada 5       <- sabse chhota yahi
```

Ship hi hai: packet = number, ship ki capacity = ek tukde ki HAD (koi tukda isse bhaari na ho).

**low = sabse bada number kyun?**

```
had 1 :   2 kahan rakhoge?  3 kahan?  4 kahan?       namumkin
had 2 :   3 kahan rakhoge?  4 kahan?                 namumkin
had 3 :   4 kahan rakhoge?                           namumkin
had 4 :   [2] [3] [4]  sab baith gaye                yahin se shuru
```

**high = sabka jod:** ek bhi cut na maaro to poora array ek hi tukda, 9.

```
had 6 :   [2 3] [4]         2 tukde      ho gaya        ans = 6,  aur kam try karo
had 4 :   [2] [3] [4]       3 tukde      nahi hua       had badhao
had 5 :   [2 3] [4]         2 tukde      ho gaya        ans = 5
```

**KOKO hi hai, bas ye badla:**

```
              KOKO                    SPLIT
mid           speed                   ek tukde ki had
low           1                       sabse bada number
high          sabse bada dher         sabka jod
HAAN kab      hours <= h              tukde <= k
HAAN pe       high = mid - 1          high = mid - 1          same
```

**solve**

```
count = 1,  sum = 0
for har number
    sum += nums[i]
    if (sum > mid)
        count++                    had toot gayi, naya tukda
        sum = nums[i]              ye number naye tukde ka PEHLA hai
return count <= k
```

[CODE](../07_BINARY_SEARCH/11_split_array_largest_sum.cpp)

---

## 21. MINIMUM NUMBER OF DAYS TO MAKE m BOUQUETS ([LC-1482](https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/))

`bloomDay` = kaunsa phool kis din khilega. Ek guldaste me `k` phool, PAAS-PAAS wale. `m` guldaste banane hain. Kam se kam kitne din rukna padega?

```
bloomDay = [2, 5, 2],  m = 1,  k = 2   ->   5

din 2 :   khila   band    khila       do khile, par beech wala band       nahi bana
din 5 :   khila   khila   khila       pehle do paas-paas                  ban gaya
```

**KOKO hi hai, bas ye badla:**

```
              KOKO                    BOUQUETS
mid           speed                   din
low           1                       sabse chhota din        isse pehle ek bhi phool nahi khila
high          sabse bada dher         sabse bada din          is din tak har phool khil chuka
HAAN kab      hours <= h              guldaste >= m
HAAN pe       high = mid - 1          high = mid - 1          same
```

**solve**

```
bouquetsCount = 0,  consecutiveCount = 0
for har phool
    if (bloomDay[i] <= mid)
        consecutiveCount++           khil gaya
    else
        consecutiveCount = 0         beech me ek band, jod toot gaya

    if (consecutiveCount == k)
        bouquetsCount++
        consecutiveCount = 0         ye phool lag chuke, agle guldaste me nahi aayenge
return bouquetsCount
```

Itne phool hi na hon to koi din kaam nahi karega, `ans = -1` hi lautega.

[CODE](../07_BINARY_SEARCH/17_min_days_to_make_bouquets.cpp)

---

## 22. AGGRESSIVE COWS ([GFG](https://www.geeksforgeeks.org/problems/aggressive-cows/1) / SPOJ AGGRCOW)

Kuch jagah di hain, `k` gaay baandhni hain. Paas baithi to ladti hain. Aise baandho ki jo do gaay SABSE PAAS hain, unki distance jitni ho sake BADI ho.

```
jagah = [1, 2, 5, 9],  k = 3   ->   4

1, 2, 9 pe :     distance 1 aur 7       1 aur 2 wali chipki hain, ladengi
1, 5, 9 pe :     distance 4 aur 4       koi do gaay 4 se paas nahi
```

**Sort kyun:** jagah ulti-pulti di hoti hain. Gaay ek taraf se bithate jaana hai, to pehle line me lagao.

```
distance 5 :   1, 9            2 hi baithi        nahi hua       distance kam karo
distance 2 :   1, 5, 9         teeno baith gayi   ans = 2,  aur BADI try karo
distance 3 :   1, 5, 9         teeno baith gayi   ans = 3,  aur badi
distance 4 :   1, 5, 9         teeno baith gayi   ans = 4,  aur badi: kuch bacha nahi
```

**KOKO hi hai, bas ye badla:**

```
              KOKO                    COWS
pehle         kuch nahi               sort
mid           speed                   do gaay ki distance
low           1                       1                       same
high          sabse bada dher         sabse bada number
HAAN kab      hours <= h              k gaay baith gayi
HAAN pe       high = mid - 1          low = mid + 1           sabse ZYADA maanga hai
```

**solve**

```
lastPos = nums[0],  count = 1                pehli gaay pehli jagah pe
for i = 1 se
    if (nums[i] - lastPos >= mid)            pichhli gaay se itni door hai, bitha do
        count++
        if (count == k)  return true
        lastPos = nums[i]                    ab agli gaay isse door honi chahiye
return false
```

[CODE](../07_BINARY_SEARCH/14_aggressive_cows.cpp)

---

# AKELA: Median (23)

## 23. MEDIAN OF TWO SORTED ARRAYS ([LC-4](https://leetcode.com/problems/median-of-two-sorted-arrays/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** do SORTED array A aur B · **SHART:** O(log) · **LAUTANA:** dono milake jo sorted array bane uska median (kul odd: beech wala, even: beech ke do ka average)

```
Input:  A = [2,4,9], B = [8,10,12]
Output: 8.5        (mila ke 2 4 8 | 9 10 12,  (8 + 9) / 2.0)
```

**Pehchaan:** mila ke likhna m + n ka kaam hai, O(log) maanga. Milana nahi hai, sirf ek LINE dhoondhni hai jo
dono taraf barabar baant de. Left me kul kitne, wo tay hai. To bas ye dhoondho: A se kitne left me (Px). Baaki B se (Py).

**MATHS:**

```
left me kul      =  (m + n + 1) / 2          + 1 : kul odd ho to left ko ek zyada mile, beech wala left me rahe
Py               =  (m + n + 1) / 2  -  Px
Px, Py GINTI hain, index nahi.               A ke left ka aakhri = A[Px - 1],  right ka pehla = A[Px]
even ka average  =  ... / 2.0                (8 + 9) / 2 = 8,  (8 + 9) / 2.0 = 8.5
```

**TEMPLATE**

```
int m = A.size(), n = B.size();
if (m > n) return findMedianSortedArrays(B, A);      chhote pe BS. Bade pe kiya to Py minus ya n se bada

int low = 0, high = m;                       m - 1 nahi: Px ginti hai, A ke saare m bhi left me ja sakte

while (low <= high)
    int Px = low + (high - low) / 2;
    int Py = ((m + n + 1) / 2) - Px;

    int x1 = (Px == 0) ? INT_MIN : A[Px - 1];        x1 = A ke left ka aakhri        A:   ...  x1 | x3  ...
    int x2 = (Py == 0) ? INT_MIN : B[Py - 1];        x2 = B ke left ka aakhri        B:   ...  x2 | x4  ...
    int x3 = (Px == m) ? INT_MAX : A[Px];            x3 = A ke right ka pehla
    int x4 = (Py == n) ? INT_MAX : B[Py];            x4 = B ke right ka pehla
                                             us taraf kuch nahi to INT_MIN / INT_MAX: tulna apne aap pass

    if (x1 <= x4 && x2 <= x3)                TEDHA milao. Seedha (x1 <= x3, x2 <= x4) pehle se sach, sorted hain
        if ((m + n) % 2 == 0)
            return (max(x1, x2) + min(x3, x4)) / 2.0;        left ka sabse BADA + right ka sabse CHHOTA
        else
            return max(x1, x2);              odd: left me ek zyada hai, uska sabse bada hi beech wala

    if (x1 > x4) high = Px - 1;              A se ZYADA le liya, kam lo
    else         low = Px + 1;               A se kam liya

return 0.0;
```

**Line kaise khiskti hai**

```
A = 2 4 9,  B = 8 10 12          left me kul (3 + 3 + 1) / 2 = 3

Px = 1, Py = 2        A:  2        |  4   9
                      B:  8   10   |  12            2 <= 12 haan,  10 <= 4 NAHI.     A se kam liya, low = 2

Px = 2, Py = 1        A:  2   4    |  9
                      B:  8        |  10  12        4 <= 10 haan,  8 <= 9 haan.      sahi line
                                                    (max(4, 8) + min(9, 10)) / 2.0 = 8.5
```

**INT_MIN / INT_MAX kab lagta hai**

```
A = 1 2,  B = 3 4                jawab 2.5

Px = 1, Py = 1        A:  1   |  2
                      B:  3   |  4                  1 <= 4 haan,  3 <= 2 NAHI.       low = 2

Px = 2, Py = 0        A:  1   2     |  (khaali)     x1 = 2,        x3 = INT_MAX
                      B:  (khaali)  |  3   4        x2 = INT_MIN,  x4 = 3
                                                    2 <= 3 haan,  INT_MIN <= INT_MAX haan
                                                    (max(2, INT_MIN) + min(INT_MAX, 3)) / 2.0 = 2.5
```

[CODE](../07_BINARY_SEARCH/12_median_two_sorted.cpp)
