# PATTERN 07: BINARY SEARCH

mid nikaalo, EK tulna se tay karo kaunsa aadha phenkna hai. Range array ke index ki ho sakti hai (1 se 13), ya JAWAB ki: speed, capacity, din (14 se 19).

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| sorted + target ka index | mid ko target se milao | Binary Search |
| sorted + na mile to kahan baithega | wahi, ant me `return low` | Search Insert |
| sorted + number dohraye, pehla / aakhri | mila to ruko mat: ans me likho, aage dekho | First and Last |
| sorted + "x se chhote / bade kitne" | lower_bound / upper_bound, bade = n - index | Bound, Max Team Size |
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

## 1. BINARY SEARCH (LC-704)

SORTED array aur ek target. Target ka index lautao, na mile to -1. O(log n) me.

```
Input:  nums = [-1,0,3,5,9,12], target = 9
Output: 4
```

**Pehchaan:** sorted + ek number dhoondhna. Beech wala dekho: chhota hai to left aadha bekaar, bada hai to right aadha.

**TEMPLATE**

```
int low = 0, high = nums.size() - 1;

while (low <= high)                          <= : low == high wala aakhri index bhi dekhna hai.
                                             [5], target 5 pe < se loop chalta hi nahi, -1 aata
    int mid = low + (high - low) / 2;        (low + high) / 2 nahi: bade low + high int me nahi samaate

    if (nums[mid] == target)
        return mid;
    else if (nums[mid] < target)
        low = mid + 1;                       mid + 1 / mid - 1: mid check ho chuka, wo jawab nahi,
    else                                     use bhi phenko
        high = mid - 1;

return -1;                                   range khaali ho gayi: target hai hi nahi
```

**Yahi template yahan bhi** (naam pe click)

| Sawaal | Bas ye badla |
|---|---|
| [Search Insert](#2-search-insert-position-lc-35) | ant me `return low;` |
| [First and Last](#3-find-first-and-last-position-lc-34) | **BS DO baar chalao.** Mila to `return` nahi:<br>BS 1, pehla: `ans[0] = mid; high = mid - 1;`<br>beech me RESET: `low = 0, high = nums.size() - 1;`<br>BS 2, aakhri: `ans[1] = mid; low = mid + 1;` |
| [2D Matrix](#7-search-a-2d-matrix-lc-74) | `nums[mid]` ki jagah `matrix[mid / col][mid % col]`, `high = row * col - 1` |

[CODE](../07_BINARY_SEARCH/01_binary_search.cpp)

---

## 2. SEARCH INSERT POSITION (LC-35)

SORTED array (sab alag) aur target. Mile to index. Na mile to wo index jahan daalne se array sorted rahe.

```
Input:  nums = [1,3,5,6], target = 2
Output: 1
```

**Pehchaan:** Binary Search hi hai, bas "na mila" pe -1 nahi, baithne ki jagah chahiye.

**Upar [BINARY SEARCH](#1-binary-search-lc-704) copy kar, bas:**

```
return low;                                  return -1 ki jagah
```

**`low` hi kyun, `high` kyun nahi**

```
index :  0  1  2  3
nums  :  1  3  5  6

target 2 :  mid 1 (3) bada, high = 0.   mid 0 (1) chhota, low = 1.   low 1, high 0.   jagah 1
target 7 :  teeno baar chhota mila.                                  low 4, high 3.   jagah 4
target 0 :  dono baar bada mila.                                     low 0, high -1.  jagah 0
```

Loop ke baad low us pehle number pe khada hai jo target se bada hai, wahi baithne ki jagah. High usse ek peeche.

[CODE](../07_BINARY_SEARCH/02_search_insert_position.cpp)

---

## 3. FIND FIRST AND LAST POSITION (LC-34)

SORTED array, number dohraye ho sakte hain. Target PEHLI baar aur AAKHRI baar kis index pe? Na mile to {-1, -1}.

```
Input:  nums = [5,7,7,8,8,10], target = 8
Output: {3, 4}
```

**Pehchaan:** sorted + dohraye number + pehla / aakhri. Mila aur ruk gaye to pata nahi kaunsa 8 mila.

**Upar [BINARY SEARCH](#1-binary-search-lc-704) DO baar copy kar, bas mila to ruko mat:**

```
vector<int> ans(2, -1);                      na mila to -1 pehle se rakha hai. push_back nahi, jagah badlo

PEHLA loop, mila to:
    ans[0] = mid;                            return ki jagah: likh lo
    high = mid - 1;                          pehla chahiye, to LEFT me aur dekho. Sirf high hilao

low = 0, high = nums.size() - 1;             RESET. Pehle loop ke baad low 3, high 2 pe khade hain,
                                             doosra loop chalta hi nahi
DOOSRA loop, mila to:
    ans[1] = mid;
    low = mid + 1;                           aakhri chahiye, to RIGHT me aur dekho

return ans;
```

**Doosra BS (AAKHRI wala) yahan bhi** (naam pe click). Dono "had tak ka SABSE BADA" maangte hain, isliye `==` ki jagah `<=`.

| Sawaal | Kya chahiye | mid had ke andar (`<=`) | mid had se bada |
|---|---|---|---|
| [Time Map](#5-time-based-key-value-store-lc-981) | waqt 1 2 3 5 7, had 6: **5** wali value | `ans = uski value; low = mid + 1;` | `high = mid - 1;` |
| [Soldiers](#19-strength-of-soldiers-telstra-imocha-oa) | sorted 2 7 9 18, had 3 x 7 = 21: **18** | `j = mid; low = mid + 1;` | `high = mid - 1;` |

**Mila to bhi aage kyun**

```
index :  0  1  2  3  4  5
nums  :  5  7  7  8  8  10

PEHLA  :  mid 2 (7), low = 3.   mid 4 (8) mila, ans[0] = 4, high = 3.   mid 3 (8) mila, ans[0] = 3
DOOSRA :  mid 2 (7), low = 3.   mid 4 (8) mila, ans[1] = 4, low = 5.    mid 5 (10) bada, high = 4
```

Pehle loop me pehli baar index 4 wala 8 mila tha. Wahin ruk jaate to {4, 4} aata.
"ans me likho, phir aage dekho" yahi chaal neeche Time Map, Koko, Cows me hai.

[CODE](../07_BINARY_SEARCH/03_first_last_position.cpp)

---

## 4. LOWER / UPPER BOUND (C++ STL)

Sirf SORTED list pe. Andar BS hi chalta hai. x list me na bhi ho to bata deta hai x kahan baithta.

```
Input:  v = [2,4,4,7,9], x = 4
Output: lower_bound = 1, upper_bound = 3
```

**Pehchaan:** "x se chhote kitne / bade kitne / barabar bhi gino". Ginti chahiye, isliye index kaam ka hai.

**TEMPLATE**

```
int lb = lower_bound(v.begin(), v.end(), x) - v.begin();       pehla >= x ka index
int ub = upper_bound(v.begin(), v.end(), x) - v.begin();       pehla >  x ka index

                          2 | 4  4  7  9        lb = 1
                          2  4  4 | 7  9        ub = 3

x se CHHOTE                lb          1     (2)
x se CHHOTE YA BARABAR     ub          3     (2, 4, 4)
x se BADE                  n - ub      2     (7, 9)
x se BADE YA BARABAR       n - lb      4     (4, 4, 7, 9)
```

- **Bound INDEX deta hai, ginti nahi.** Left wale = index hi. Right wale = n - index.
- **Koi na mile to n, -1 kabhi nahi:** lower_bound(10) = 5.
- **First and Last se jod:** [5,7,7,8,8,10] me lower_bound(8) = 3 (pehla 8), upper_bound(8) = 5 (aakhri 8 ke theek baad).

**"Barabar aaye to hamesha lower_bound" kyun nahi**

```
[1, 3, 5, 5, 5, 8, 10]      5 se CHHOTE YA BARABAR kitne?      asli jawab 5

upper_bound(5) = 5          sahi:  barabar wale left me gine gaye
lower_bound(5) = 2          galat: teeno 5 chhoot gaye
```

Barabar wale kis TARAF ginne hain (chhote ke saath ya bade ke saath), wahi bound chunta hai.

Code file nahi, ye STL hai. Chalta hua neeche MAX TEAM SIZE me.

---

## 5. TIME BASED KEY-VALUE STORE (LC-981)

`set(key, value, timestamp)`. `get(key, timestamp)` = us key ki wo value jiska waqt <= timestamp, kai ho to SABSE BADE waqt wali.
Na mile to "". set me waqt hamesha badhta aata hai.

```
Input:  set(foo, bar, 1),  set(foo, bar2, 4),  get(foo, 3),  get(foo, 5),  get(foo, 0)
Output: "bar", "bar2", ""
```

**Pehchaan:** ek key ke waqt sorted list me hain, aur "<= timestamp me AAKHRI" chahiye = First and Last ka doosra loop.

**Upar [FIRST AND LAST](#3-find-first-and-last-position-lc-34) ka AAKHRI wala loop copy kar, bas:**

```
unordered_map<string, vector<pair<int, string>>> mp;       key -> us key ki {timestamp, value} list

set:
    mp[key].push_back({timestamp, value});   sort nahi: waqt badhta hi aata hai, list apne aap sorted

get:
    if (mp.find(key) == mp.end()) return "";
    auto &temp = mp[key];
    string ans = "";                         -1 ki jagah: koi waqt na mila to yahi lautega
    int low = 0, high = temp.size() - 1;

    if (temp[mid].first <= timestamp)        == ki jagah <=. Barabar zaroori nahi, chhota bhi chalega
        ans = temp[mid].second;              index nahi, value
        low = mid + 1;
    else                                     First and Last me teen shaakh thi, yahan do:
        high = mid - 1;                      "chhota" wali shaakh upar wale <= me hi aa gayi
    return ans;
```

**`<=` mil gaya, phir bhi `low = mid + 1` kyun**

```
temp = {1,a} {2,b} {3,c} {5,d} {7,e},  get(key, 6)

mid 2 :  waqt 3 <= 6,  ans = c,  low = 3          yahin ruk jaate to c aata, galat
mid 3 :  waqt 5 <= 6,  ans = d,  low = 4          aage dekha to behtar mila
mid 4 :  waqt 7 >  6,  high = 3                   loop khatam, jawab d
```

[CODE](../07_BINARY_SEARCH/13_time_based_key_value_store.cpp)

---

## 6. MAXIMUM TEAM SIZE (HackerRank)

n employee, i-th `startTime[i]` se `endTime[i]` tak kaam karta hai. Do log tabhi baat kar sakte jab ghante OVERLAP karein.
Team tabhi jab team ka KAM SE KAM EK banda baaki SAB se baat kar sake. Sabse badi team ka size.

```
Input:  start = [1,6,4,3,1], end = [2,7,5,8,2]
Output: 3        ([3,8] wale ke ghanton me [4,5] aur [6,7] aate hain)
```

**Pehchaan:** har bande ko beech me rakho, aur wo hatao jo uske saath kaam kar hi nahi sakte:
jo uske aane se PEHLE khatam, aur jo uske jaane ke BAAD shuru. Ye ginti = sort + upar wala bound.
Line sweep nahi: wo batata hai ek TIME pe kitne saath (yahan 2). Sawaal ek BANDE se kitne mil sakte (3).

**TEMPLATE**

```
vector<int> s = startTime, e = endTime;      copy sort karo. Asli array i ke order me chahiye
sort(s.begin(), s.end());                    s = 1 1 3 4 6
sort(e.begin(), e.end());                    e = 2 2 5 7 8
int ans = INT_MIN;

for (int i = 0; i < n; i++)
    int lb = lower_bound(begin(e), end(e), startTime[i]) - e.begin();
                                             "pehle KHATAM" = e me dhoondho. Jinka end mere start se CHHOTA.
                                             lower: end == mera start wala mujhse mil leta, use mat hatao
    int up = n - (upper_bound(begin(s), end(s), endTime[i]) - s.begin());
                                             "baad me SHURU" = s me dhoondho. Jinka start mere end se BADA.
                                             Bade right me hain, isliye n - index
    ans = max(ans, n - up - lb);

return ans;
```

**[3,8] pe khade hoke**

```
time          1   2   3   4   5   6   7   8
[1,2]         |===|
[6,7]                             |===|
[4,5]                     |===|
[3,8]                 |===================|        is pe khade hain
[1,2]         |===|

e = 2 2 5 7 8     lower_bound(3) = index 2          left me 2 (dono [1,2]),   lb = 2
s = 1 1 3 4 6     upper_bound(8) = index 5          right me 5 - 5 = 0,       up = 0

5 - 0 - 2 = 3
```

`n -` bhool gaye to up = 5 aata (index ko hi ginti maan liya), team 5 - 5 - 2 = -2.

[CODE](../07_BINARY_SEARCH/18_maximum_team_size.cpp)

---

## 7. SEARCH A 2D MATRIX (LC-74)

Har row sorted, aur har row ka pehla number pichhli row ke aakhri se bada. Target hai ya nahi?

```
Input:   1   3   5   7
        10  11  16  20        target = 3
        23  30  34  60
Output: true
```

**Pehchaan:** row ke peeche row jodo to poori matrix EK lambi sorted line hai. Us line pe seedha Binary Search.

**Upar [BINARY SEARCH](#1-binary-search-lc-704) copy kar, bas:**

```
int row = matrix.size(), col = matrix[0].size();
int low = 0, high = row * col - 1;           line ke index 0 se 11

matrix[mid / col][mid % col]                 nums[mid] ki jagah. DONO jagah col, row nahi:
                                             ek row me col jitne khaane hain
return true;                                 return mid ki jagah
return false;                                return -1 ki jagah
```

```
3 x 4,  mid = 5 :   5 / 4 = 1,  5 % 4 = 1      matrix[1][1] = 11      sahi (line ka 5th index 11 hi hai)
row se kiya to  :   5 / 3 = 1,  5 % 3 = 2      matrix[1][2] = 16      galat
```

[CODE](../07_BINARY_SEARCH/07_search_2d_matrix.cpp)

---

## 8. SEARCH IN ROTATED SORTED ARRAY (LC-33)

Sorted array (sab alag) kisi jagah se ghuma diya. Target ka index, na mile to -1. O(log n) me.

```
Input:  nums = [4,5,6,7,0,1,2], target = 0
Output: 4
```

**Pehchaan:** poora sorted nahi, par mid ke left ya right me se EK aadha hamesha sorted hota hai.
Sorted aadhe ke dono sire dekh ke pakka pata chalta hai target uske andar hai ya nahi.

**TEMPLATE**

```
int low = 0, high = nums.size() - 1;

while (low <= high)
    int mid = low + (high - low) / 2;
    if (nums[mid] == target) return mid;

    if (nums[low] <= nums[mid])              LEFT aadha sorted.  <= : do number bache to low hi mid hota hai,
                                             akela number bhi sorted hai
        if (target >= nums[low] && target <= nums[mid])
            high = mid - 1;                  >= : target low pe khud bhi baitha ho sakta hai
        else
            low = mid + 1;                   sorted aadhe me nahi, to doosre aadhe me
    else                                     warna RIGHT aadha sorted
        if (target >= nums[mid] && target <= nums[high])
            low = mid + 1;
        else
            high = mid - 1;

return -1;
```

**Dono `=` kyun**

```
[4,5,6,7,0,1,2], target 0
mid 3 (7) :  4 <= 7, left sorted.  0 to 4 se 7 ke beech nahi.     low = 4
mid 5 (1) :  0 <= 1, left sorted.  0 to 0 se 1 ke beech hai.      high = 4
mid 4 (0) :  mil gaya, return 4

[3,1], target 1          mid 0 (3).   nums[low] < nums[mid] likha hota:  3 < 3 nahi, "right sorted" maana,
                         1 to 3 se 1 ke beech nahi, high = -1, jawab -1.     Sahi 1

[4,5,6,7,0,1,2], target 4     target > nums[low] likha hota:  4 > 4 nahi, low = 4, jawab -1.     Sahi 0
```

[CODE](../07_BINARY_SEARCH/04_search_rotated.cpp)

---

## 9. FIND MINIMUM IN ROTATED SORTED ARRAY (LC-153)

Sorted array (sab alag) kisi jagah se ghuma diya. Sabse chhota number lautao. O(log n) me.

```
Input:  nums = [3,4,5,1,2]
Output: 1
```

**Pehchaan:** ghuma hua + target hai hi nahi, sabse chhota chahiye. Jahan array girta hai wahi sabse chhota.

**TEMPLATE**

```diff
  int low = 0, high = nums.size() - 1;

  while (low < high)                           < : neeche high = mid hai. <= hota to kabhi rukta nahi
      int mid = low + (high - low) / 2;

-     if (nums[mid] > nums[high])              HIGH se milao, low se nahi
          low = mid + 1;                       mid bada hai: sabse chhota uske right me, mid khud nahi
      else
          high = mid;                          mid - 1 nahi: mid khud sabse chhota ho sakta hai

  return nums[low];                            index nahi, number. Loop low == high pe rukta hai
```

**Yahi template yahan bhi** (naam pe click)

| Sawaal | Bas ye badla |
|---|---|
| [Find Min II](#10-find-minimum-in-rotated-sorted-array-ii-lc-154), dohre number | `else` ki jagah `else if (nums[mid] < nums[high]) high = mid;` aur barabar pe `else high--;` |
| [Find Peak](#11-find-peak-element-lc-162) | `if (nums[mid] < nums[mid + 1]) low = mid + 1;` warna `high = mid`. Ant me `return low;` |

**Ye laal kyun:** Search in Rotated me mid ko `nums[low]` se milaya tha. Yahan wahi kiya to bina ghume array me dhokha hota hai.

```
                 LOW se milaya           HIGH se milaya          sabse chhota
3 4 5 1 2        5 > 3,  mid bada        5 > 2,  mid BADA        right me     low = mid + 1
1 2 3 4 5        3 > 1,  mid bada        3 < 5,  mid CHHOTA      left me      high = mid
                 dono me ek hi baat      dono me alag, sahi

LOW se milane pe [11,13,15,17] ka jawab 15 aata.  Sahi 11
```

**`high = mid` kyun, aur uske saath `<` kyun**

```
[3,1,2]     mid 1 (1), high 2 (2):  1 chhota, high = 1.     mid 0 (3), high 1 (1):  3 bada, low = 1.     jawab 1
            high = mid - 1 kiya hota to pehle hi round me 1 haath se gaya, jawab 3 aata

[5]         while (low <= high) hota:  low 0, high 0, mid 0.  5 > 5 nahi, high = mid = 0.
            Kuch nahi badla, wahi round phir, kabhi nahi rukta
```

**`high = mid` ya `mid - 1`, ek nazar me**

| mid ka kya hua | high | loop | kahan |
|---|---|---|---|
| check ho chuka, jawab nahi | `mid - 1` | `low <= high` | Binary Search, Rotated |
| ans me likh liya | `mid - 1` | `low <= high` | First and Last, Time Map, Koko wale sab |
| khud jawab ho sakta, likha nahi | `mid` | `low < high` | Find Min, Find Peak, K Closest |

[CODE](../07_BINARY_SEARCH/05_find_min_rotated.cpp)

---

## 10. FIND MINIMUM IN ROTATED SORTED ARRAY II (LC-154)

Wahi Find Min, bas ab number DOHRA sakte hain.

```
Input:  nums = [3,1,3,3,3]
Output: 1
```

**Pehchaan:** Find Min hi hai. Naya sirf ek case: mid aur high BARABAR nikle to pata nahi sabse chhota kidhar hai.

**Upar [FIND MIN](#9-find-minimum-in-rotated-sorted-array-lc-153) copy kar, bas:**

```
else if (nums[mid] < nums[high])             pehle yahan sirf else tha
    high = mid;
else
    high--;                                  barabar: high wala number mid pe bhi rakha hai, kuch khota nahi
```

**Barabar pe `high--` hi kyun, `low++` kyun nahi**

```
3 1 3 3 3        mid 2 (3), high 4 (3) barabar.   sabse chhota LEFT me hai
2 2 2 0 2        mid 2 (2), high 4 (2) barabar.   sabse chhota RIGHT me hai
                 dono me mid aur high same dikhte hain, isliye aadha nahi phenk sakte. Ek hi hatao

high--  :  3 1 3 3 3 pe high 4 -> 3.  mid 1 (1) chhota, high = 1.  mid 0 (3) bada, low = 1.   jawab 1
low++   :  low 0 -> 1, phir mid 2 (3), high 4 (3) barabar, low 1 -> 2.  Index 1 wala 1 gaya.  jawab 3
```

High ki copy mid pe pakki hai (abhi dekha). Low ki copy kahin hai ya nahi, pata nahi.

[CODE](../07_BINARY_SEARCH/19_find_min_rotated_II.cpp)

---

## 11. FIND PEAK ELEMENT (LC-162)

Peak = jo apne dono padosi se bada ho. Array ke bahar minus infinity maano. Kisi bhi ek peak ka INDEX lautao. O(log n) me.
Do padosi kabhi barabar nahi hote.

```
Input:  nums = [1,2,3,1]
Output: 2
```

**Pehchaan:** sorted nahi hai, phir bhi O(log n) maanga = BS. Sort mat karo, index badal jaate hain.
mid ko apne RIGHT padosi se milao: chadhaai hai ya dhalaan.

**Upar [FIND MIN](#9-find-minimum-in-rotated-sorted-array-lc-153) copy kar, bas:**

```
if (nums[mid] < nums[mid + 1])               nums[high] ki jagah apna right padosi. Aur nishaan ULTA:
    low = mid + 1;                           Find Min me > pe low hilta tha, yahan < pe.
                                             Chadhaai: right wala bada hai, to mid choti nahi
else if (nums[mid] > nums[mid + 1])          Find Min me sirf else tha. Padosi barabar hote hi nahi,
    high = mid;                              isliye teesra case nahi. Dhalaan: mid khud choti ho sakta

return low;                                  index. Find Min me nums[low] (number) tha
```

`while (low < high)` yahan do kaam karta hai: `high = mid` pe atakta nahi, aur `mid + 1` hamesha array ke andar rehta hai.

**Chadhaai pe choti right me pakki kyun**

```
index :  0  1  2  3
nums  :  1  2  3  1

mid 1 (2), right 3 :  chadhaai, low = 2
mid 2 (3), right 1 :  dhalaan,  high = 2          low == high, return 2
```

Right me chadhte jaao: ya to kahin girega (girne se theek pehle wala choti), ya aakhri number tak chadhta gaya
(uske bahar minus infinity, to aakhri hi choti). Dono haal me right me ek choti hai.

[CODE](../07_BINARY_SEARCH/09_find_peak_element.cpp)

---

## 12. FIND K CLOSEST ELEMENTS (LC-658)

Sorted `arr`, aur `k`, `x`. x ke sabse paas wale k number lautao, chhote se bade. Distance barabar ho to CHHOTA number jeeta.

```
Input:  arr = [1,2,3,4,5], k = 4, x = 3
Output: [1,2,3,4]
```

**Pehchaan:** array sorted hai, to k sabse paas wale hamesha ek saath baithe hain = k size ki ek window.
Window ka START mil gaya to baaki k - 1 apne aap. Isliye BS number pe nahi, START pe. Heap nahi chahiye.

**TEMPLATE** (Find Min wala `low < high` + `high = mid`)

```
vector<int> ans;
int low = 0, high = arr.size() - k;          START n - k se aage nahi: uske baad k number bachte nahi

while (low < high)                           < : high = mid hai. Aur low == high == n - k pe arr[mid + k] bahar
    int mid = low + (high - low) / 2;

    if (x - arr[mid] > arr[mid + k] - x)     takkar arr[mid] aur arr[mid + k] ki: window ka PEHLA, aur window
                                             ke theek BAHAR wala. Window right khiski to yahi do badalte hain
        low = mid + 1;                       pehla zyada door hai, use chhodo
    else
        high = mid;                          > hi, >= nahi: barabar pe chhota jeeta, window wahin rahe

for (int i = low; i < low + k; i++)
    ans.push_back(arr[i]);                   arr[low + i] nahi: i khud low se chal raha hai

return ans;
```

**Takkar kiski, aur barabar pe kya**

```
arr = 1 2 3 4 5,  k = 4          mid = 0:   [ 1  2  3  4 ]  5
                                              ^             ^
                                           arr[mid]     arr[mid + k]       4 window ke ANDAR hai, takkar 5 se

x = 5 :  5 - 1 = 4  >  5 - 5 = 0      haan, low = 1          jawab 2 3 4 5
x = 3 :  3 - 1 = 2  >  5 - 3 = 2      nahi, high = 0         jawab 1 2 3 4
         >= likha hota to low = 1 ho jaata, jawab 2 3 4 5 aata.  Galat: barabar pe 1 jeetna tha
```

[CODE](../07_BINARY_SEARCH/16_find_k_closest_elements.cpp)

---

## 13. SINGLE ELEMENT IN A SORTED ARRAY (LC-540)

SORTED array, har number theek do baar, sirf ek akela. Wo akela number lautao. O(log n) me.

```
Input:  nums = [1,1,2,3,3,4,4,8,8]
Output: 2
```

**Pehchaan:** XOR se jawab aata hai par O(n). O(log n) maanga = BS. Tulna ke liye index ka even / odd dekho:

```
index :  0  1 | 2 | 3  4 | 5  6 | 7  8
nums  :  1  1 | 2 | 3  3 | 4  4 | 8  8
akele se PEHLE jodi (even, odd) index pe.   Akele ke BAAD jodi (odd, even) pe, ek khisak gayi
```

**TEMPLATE**

```
if (nums.size() == 1) return nums[0];

int low = 0, high = nums.size() - 1;

while (low <= high)
    int mid = low + (high - low) / 2;

    if (mid == 0) return nums[mid];          warna neeche mid - 1 = -1

    if (mid % 2 == 0)                        mid EVEN
        if (nums[mid] == nums[mid - 1])      even ka jodidaar peeche mila = jodi khisak chuki,
            high = mid - 1;                  akela PEECHE
        else
            low = mid + 1;
    else                                     mid ODD
        if (nums[mid] != nums[mid - 1])      odd ka jodidaar peeche hona tha, nahi mila = khisak chuki,
            high = mid - 1;                  akela PEECHE
        else
            low = mid + 1;

return nums[high];                           low nahi
```

**`nums[high]` kyun, `nums[low]` kyun nahi**

```
mid 4 (even) :  3 aur peeche 3 same,     high = 3
mid 1 (odd)  :  1 aur peeche 1 same,     low = 2
mid 2 (even) :  2 aur peeche 1 alag,     low = 3          mid 2 khud akela tha, par low use paar kar gaya
mid 3 (odd)  :  3 aur peeche 2 alag,     high = 2
low 3, high 2, loop khatam.     nums[high] = 2 sahi,   nums[low] = 3 galat
```

`low = mid + 1` wali shaakh "akela mid pe ya aage" dono me chalti hai, isliye low akele ke ek aage nikal jaata hai. High akele pe rukta hai.

[CODE](../07_BINARY_SEARCH/10_single_element.cpp)

---

## 14. KOKO EATING BANANAS (LC-875)

piles[] me kelon ke dher, h ghante. Koko har ghante EK dher se k kele khaati hai (dher me kam bache to bas wahi).
Saare kele h ghante me khatam hon, aisi sabse KAM speed k.

```
Input:  piles = [3,6,7,11], h = 8
Output: 4
```

**Pehchaan:** "kam se kam X jisse kaam ho jaaye", aur X badhane se kaam aasaan hi hota hai. To jawab ki line aisi dikhti hai:

```
speed :   1     2     3   |   4     5     6   ...   11
         nahi  nahi  nahi |  HAAN  HAAN  HAAN  ...  HAAN          pehla HAAN chahiye
```

Array pe nahi, SPEED pe BS: mid pe ek baar check karo, aadhi line phenko.

**MATHS:** ek dher ke ghante = kele / speed, UPAR ki taraf round (ceil). 7 kele, speed 3 = 3 ghante: aakhri 1 kele ka bhi poora ghanta.

**TEMPLATE**

```diff
  int low = 1;                                 0 nahi: speed 0 pe kele kabhi khatam nahi, aur 0 se bhaag
  int high = *max_element(begin(piles), end(piles));     isse tez ka fayda nahi: har dher 1 ghante me
  int ans = -1;

  while (low <= high)
      int mid = low + (high - low) / 2;        mid = SPEED

      if (solve(piles, h, mid))
          ans = mid;                           HAAN: ye jawab ho sakta hai, likh lo
          high = mid - 1;                      isse chhoti speed bhi HAAN ho sakti hai, LEFT dekho
      else
          low = mid + 1;                       NAHI: mid aur usse chhoti sab nahi

  return ans;

  bool solve(piles, h, mid):                   is speed se h ghante me ho gaya?
      long long hours = 0;                     bade dher pe jod int me nahi samaata
      for (int i = 0; i < piles.size(); i++)
-         hours += ceil((double)piles[i] / mid);
      return hours <= h;
```

**Yahi template yahan bhi** (naam pe click. Loop wahi, sirf ye badla)

| Sawaal | mid kya hai | low | high | HAAN kab | HAAN pe |
|---|---|---|---|---|---|
| Koko | speed | 1 | sabse bada dher | ghante <= h | `high = mid - 1` |
| [Ship](#15-capacity-to-ship-packages-within-d-days-lc-1011) | capacity | sabse bhaari packet | saare packet ka jod | din <= D | `high = mid - 1` |
| [Split Array](#16-split-array-largest-sum-lc-410) | ek hisse ki had | sabse bada number | saare number ka jod | hisse <= k | `high = mid - 1` |
| [Bouquets](#17-minimum-number-of-days-to-make-m-bouquets-lc-1482) | din | 0 | sabse der wala din | guldaste >= m | `high = mid - 1` |
| [Cows](#18-aggressive-cows-gfg--spoj-aggrcow) | do gaay ki distance | 1 | sabse badi jagah | k gaay baith gayi | `low = mid + 1` |
| [Soldiers](#19-strength-of-soldiers-telstra-imocha-oa) | sorted copy ka index | 0 | n - 1 | `dummy[mid] <= limit` | `low = mid + 1` |

**Ye laal kyun:** `(double)` na ho to int / int pehle hi neeche kat jaata hai, uske baad ceil ke paas kaatne ko kuch bachta nahi.

```
7 kele, speed 3 :   ceil(7 / 3)          =  ceil(2)     =  2        galat
                    ceil((double)7 / 3)  =  ceil(2.33)  =  3        sahi

bina (double) ke [3,6,7,11], h = 8 pe speed 3 bhi "ho gaya" bolta (1 + 2 + 2 + 3 = 8), jawab 3 aata.  Sahi 4
bina double wala tareeka:  (piles[i] + mid - 1) / mid,   jaise (7 + 3 - 1) / 3 = 3
```

**ans kahan likhte, aur `mid - 1` / `mid + 1` kyun**

```
speed (mid)     ghante                    8 me hona hai

    6           1 + 1 + 2 + 2 = 6         HAAN        ans = 6,  high = 5
    3           1 + 2 + 3 + 4 = 10        NAHI        low = 4
    4           1 + 2 + 2 + 3 = 8         HAAN        ans = 4,  high = 3

low 4 > high 3, ruko.   jawab 4
```

- **ans hamesha HAAN wali shaakh me.** Jo aakhri baar likha gaya wahi jawab.
- **`mid - 1` / `mid + 1`, `mid` nahi:** HAAN pe mid ans me likha ja chuka, NAHI pe mid kaam ka nahi. Dono me mid ko range se nikaalo.
- **"kam se kam" = pehla HAAN:** HAAN pe LEFT jao, `high = mid - 1`.
- **"zyada se zyada" = aakhri HAAN:** HAAN pe RIGHT jao, `low = mid + 1` (Cows, Soldiers).

[CODE](../07_BINARY_SEARCH/06_koko_bananas.cpp)

---

## 15. CAPACITY TO SHIP PACKAGES WITHIN D DAYS (LC-1011)

weights[] me packet ka wazan. Inhe ISI KRAM me D din me bhejna hai. Ek din ka kul wazan capacity se zyada nahi.
Sabse KAM capacity.

```
Input:  weights = [3,2,2,4,1,4], D = 3
Output: 6        ([3,2] [2,4] [1,4])
```

**Pehchaan:** cheezein KRAM me, D hisson me baantni, aur sabse bhaari hissa jitna ho sake halka. "Kam se kam capacity" = Koko wali line.

**Upar [KOKO](#14-koko-eating-bananas-lc-875) copy kar, bas low, high aur solve:**

```
int low = *max_element(begin(weights), end(weights));       Koko me 1 tha. Yahan 1 se galat jawab aata hai
int high = accumulate(begin(weights), end(weights), 0);     ek hi din me sab

bool solve(weights, D, mid):                 is capacity pe D din me ho gaya?
    int days = 1;                            0 nahi: pehla din bina kisi "naya din" ke hi chal raha hai
    int sum = 0;
    for (auto &w : weights)
        if (sum + w > mid)                   chadhane se PEHLE dekho: ye packet aaj aayega ya nahi
            days++;
            sum = 0;
        sum += w;                            if ke BAHAR: wahi packet naye din pe chadha
    return days <= D;                        kam din me ho gaya to bhi chalega
```

**`low` sabse bhaari packet hi kyun**

```
solve capacity nahi dekhta ki akela packet hi capacity se bada hai. Naya din karke use chadha deta hai.

[1,2,3,1,1], D = 4,  capacity 2 :   [1]  [2]  [3]  [1,1]  =  4 din,  "ho gaya"        3 wala 2 me aaya kaise?
low = 1 rakha to jawab 2 aata.  Sahi 3.       low = sabse bhaari, to aisi capacity try hi nahi hoti
```

[CODE](../07_BINARY_SEARCH/08_ship_within_days.cpp)

---

## 16. SPLIT ARRAY LARGEST SUM (LC-410)

Array ko k LAGAATAR hisson me todo. Sabse bade hisse ka jod jitna ho sake chhota ho. Wo jod lautao.

```
Input:  nums = [7,2,5,10,8], k = 2
Output: 18        ([7,2,5] | [10,8]  ->  14, 18)
```

**Pehchaan:** Ship hi hai, shabd badle: din = hisse, capacity = ek hisse ki had. Kitaabein / episode baantne wali kahani bhi yahi.
"Lagaatar hisse" sun ke Kadane, sliding window ya subset DP nahi: hisse k tay hain aur sabse bada hissa chhota karna hai.

**Upar [SHIP](#15-capacity-to-ship-packages-within-d-days-lc-1011) copy kar (low, high wahi), bas solve aise likha hai:**

```
bool solve(nums, k, mid):                    is had pe k hisson me ho gaya?
    int sum = 0, count = 1;                  Ship ka days = 1
    for (int i = 0; i < nums.size(); i++)
        sum += nums[i];                      Ship se ULTA kram: yahan PEHLE jodo, phir dekho
        if (sum > mid)
            count++;
            sum = nums[i];                   0 nahi: jis number ne had todi wo jud chuka tha,
                                             wahi naye hisse ka pehla hai
    return count <= k;
```

Ship me "pehle dekho, phir jodo, sum = 0". Yahan "pehle jodo, phir dekho, sum = nums[i]". Dono sahi, par aadha-aadha mat milao.

```
had 15 :   7 + 2 + 5 = 14.   14 + 10 = 24 > 15, naya hissa, sum = 10.   10 + 8 = 18 > 15, naya.   3 hisse
           sum = 0 likha hota to 10 kisi hisse me gina hi nahi jaata, jawab 14 aata.  Sahi 18

low sabse CHHOTA number rakha to :  [1,4,4], k = 3 pe jawab 1 aata.  Sahi 4  (wajah wahi jo Ship me)
```

[CODE](../07_BINARY_SEARCH/11_split_array_largest_sum.cpp)

---

## 17. MINIMUM NUMBER OF DAYS TO MAKE m BOUQUETS (LC-1482)

`bloomDay[i]` = i-th paudha kis DIN khilega. Ek guldasta = k phool jo PAAS-PAAS (lagaatar) paudhon pe khile hon.
m guldaste banane ko kam se kam kitne din rukna padega? Na ban sakein to -1.

```
Input:  bloomDay = [7,7,7,7,12,7,7], m = 2, k = 3
Output: 12
```

**Pehchaan:** "kam se kam din". d din me ban gaye to d + 1 me bhi banenge = Koko wali line, DIN pe BS.

**Upar [KOKO](#14-koko-eating-bananas-lc-875) copy kar, bas:**

```
int low = 0;                                 Koko me 1 tha (0 se bhaag). Yahan bhaag nahi, 0 chalega
int high = *max_element(begin(bloomDay), end(bloomDay));       is din tak HAR phool khil chuka
if (solve(bloomDay, mid, k) >= m)            solve ab GINTI deta hai, bool nahi. Zyada bane to bhi chalega.
                                             mid BEECH me hai: Koko me solve(piles, h, mid) tha
int solve(bloomDay, mid, k):                 us din tak kitne guldaste bane
    int bouquetsCount = 0;
    int consecutiveCount = 0;
    for (int i = 0; i < bloomDay.size(); i++)
        if (bloomDay[i] <= mid)
            consecutiveCount++;              LAGAATAR kitne khile
        else
            consecutiveCount = 0;            beech me ek nahi khila, jod toot gaya

        if (consecutiveCount == k)
            bouquetsCount++;
            consecutiveCount = 0;            ek phool ek hi guldaste me
    return bouquetsCount;
```

Phool hi kam hon (m x k > paudhe) to koi din HAAN nahi hota, ans -1 hi reh jaata hai. Sort nahi: jagah badli to "paas-paas" gaya.

**Khile phool gin ke k se bhaag kyun nahi**

```
din 9 pe :    index  :  0  1  2  3  4  5  6
              khila? :  x  x  x  x  _  x  x          12 wala abhi nahi khila
              ginti  :  1  2  3  1  0  1  2          index 2 pe 3 hui, ek guldasta, ginti phir 0 se

guldaste 1.     6 khile / 3 = 2 galat:  index 3, 5, 6 khile hain par 3 aur 5 ke beech 4 nahi khila

din 6 : 0       din 9 : 1       din 11 : 1       din 12 : 2, ans = 12, high = 11.     jawab 12
```

[CODE](../07_BINARY_SEARCH/17_min_days_to_make_bouquets.cpp)

---

## 18. AGGRESSIVE COWS (GFG / SPOJ AGGRCOW)

n stall ek line pe, stalls[i] = jagah (sorted nahi diye). k gaay, har gaay alag stall me.
Kisi bhi do gaay ke beech ki SABSE KAM distance jitni ho sake utni BADI ho. Wo distance.

```
Input:  stalls = [1,2,4,8,9], k = 3
Output: 3        (1, 4, 8 pe)
```

**Pehchaan:** "sabse kam ko zyada se zyada karo". Distance 3 pe baith gayi to 2 pe bhi baithengi; 4 pe nahi baithi to 5 pe bhi nahi.

```
distance :   1     2     3   |   4     5   ...
            HAAN  HAAN  HAAN |  nahi  nahi          Koko se ULTI line: AAKHRI HAAN chahiye
```

**Upar [KOKO](#14-koko-eating-bananas-lc-875) copy kar, bas:**

```diff
  sort(begin(stalls), end(stalls));            sabse pehle. Gaay line pe kram se baithti hain
  int low = 1;
  int high = *max_element(begin(stalls), end(stalls));
                                               mid = DISTANCE, stall ka index nahi
  if (solve(stalls, k, mid))
      ans = mid;
-     low = mid + 1;                           Koko me yahan high = mid - 1 tha
  else
      high = mid - 1;                          Koko me yahan low = mid + 1 tha

  bool solve(nums, k, mid):                    do gaay ke beech kam se kam mid distance rakh ke k baith gayi?
      int lastPos = nums[0], count = 1;        pehli gaay hamesha pehle stall pe
      for (int i = 1; i < nums.size(); i++)
          if (nums[i] - lastPos >= mid)        >= : theek utni distance bhi chalegi
              count++;
              if (count == k) return true;
              lastPos = nums[i];
      return false;
```

**Ye laal kyun:** Koko copy karte waqt yahi line chupke se waisi hi reh jaati hai. Yahan sabse BADI chahiye, to HAAN pe aur badi try karni hai.

```
stalls = 1 2 4 8 9,  k = 3

mid 5 :  1, 8             2 hi baithi     nahi      high = 4
mid 2 :  1, 4, 8          3 baith gayi    HAAN      ans = 2,  low = 3
mid 3 :  1, 4, 8          3 baith gayi    HAAN      ans = 3,  low = 4          HAAN pe ruke nahi, badi dhoondhi
mid 4 :  1, 8             2 hi baithi     nahi      high = 3
low 4 > high 3.   jawab 3

HAAN pe Koko wala high = mid - 1 rehta to mid 2 ke baad LEFT jaate (mid 1), jawab 1 aata
```

**Sort kyun**

```
[4,2,1,3,6], k = 2        bina sort: pehli gaay 4 pe, agla 2 - 4 = minus.   jawab 2 aata
                          sort ke baad 1 2 3 4 6:  gaay 1 aur 6 pe.         jawab 5
```

[CODE](../07_BINARY_SEARCH/14_aggressive_cows.cpp)

---

## 19. STRENGTH OF SOLDIERS (Telstra iMocha OA)

N soldier, har ek ki strength. Har soldier ka ek REPLACEMENT chuno: baaki soldiers me se, jiski strength
us soldier ki strength ke 3 guna tak ho, aur jiska farak SABSE BADA ho. Farak barabar to BADI strength wala. Koi na mile to 0.
Jawab original order me. n <= 10^5.

```
Input:  18 7 9 2
Output: 2 18 18 0
```

**Pehchaan:** "har element ke liye, had ke andar, SABSE DOOR saathi" + n = 10^5 = sorted COPY + har element pe BS.
Sorted me sabse door hamesha KINARE pe hota hai: `dummy[0]`, ya 3 guna tak ka aakhri. Aakhri wala BS se.

**TEMPLATE** (andar ka loop = Time Map wala "had tak ka AAKHRI", HAAN pe `low = mid + 1`)

```
vector<int> ans;
vector<int> dummy = nums;                    COPY sort karo. nums hi sort kiya to original order gaya
sort(begin(dummy), end(dummy));              18 7 9 2  ->  2 7 9 18

for (int i = 0; i < nums.size(); i++)        soldier nums se lo. dummy[i] se liya to jawab sorted kram me
                                             aata: 0 18 18 2
    int limit = 3 * nums[i];
    int low = 0, high = dummy.size() - 1, j = -1;

    while (low <= high)                      <= : neeche dekh
        int mid = low + (high - low) / 2;
        if (dummy[mid] <= limit)
            j = mid;                         had ke andar hai, likh lo
            low = mid + 1;                   AAKHRI chahiye, RIGHT dekho
        else
            high = mid - 1;

    if (j == 0)                              had tak sirf index 0 = sabse chhota = soldier khud.
        ans.push_back(0);                    Saathi koi nahi
    else
        int diff  = abs(nums[i] - dummy[j]);       right kinare tak
        int diff2 = abs(nums[i] - dummy[0]);       left kinare tak
        if (diff >= diff2)                   >= : barabar pe BADI strength = dummy[j]
            ans.push_back(dummy[j]);
        else
            ans.push_back(dummy[0]);

return ans;
```

**Teen case, aur `<=` kyun**

```
dummy = 2 7 9 18

soldier 7  :  limit 21, j = 3.    18 tak 11,  2 tak 5        diff bada       18
soldier 18 :  limit 54, j = 3.    18 tak 0,   2 tak 16       diff2 bada      2
soldier 2  :  limit 6.   mid 1 (7) > 6, high = 0.   low 0, high 0:  mid 0 (2) <= 6, j = 0        0
              while (low < high) hota to yahin ruk jaata, index 0 dekha hi nahi, j = -1, dummy[-1] bahar

1 2 3 4 5, soldier 3 :  5 tak 2,  1 tak 2,  barabar          bada wala       5
```

[CODE](../07_BINARY_SEARCH/15_strength_of_soldiers.cpp)

---

## 20. MEDIAN OF TWO SORTED ARRAYS (LC-4)

Do SORTED array A aur B. Dono milake jo sorted array banega uska median. Kul number odd to beech wala,
even to beech ke do ka average. O(log) me.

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
