# PATTERN 00: SORTING

Sort khud likhna pade (Merge Sort), sort karte-karte kuch ginna pade (Inversions), number 1 se n ke hon aur swap se apni jagah bhejne hon (Cyclic Sort), ya "pehle kaun" ka niyam khud likhna pade (Largest Number).

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| sort() mana hai, O(n log n) chahiye | Merge Sort: todo, phir do sorted hisse jodo | Merge Sort |
| kitni jodi jahan bada pehle, chhota baad me | Merge Sort, jodte waqt ek line me gino | Count Inversions |
| 1 se n tak ke number, sirf swap, O(n) | Cyclic Sort: number ki kursi = number - 1 | Cyclic Sort |
| pehle shift, phir swap, kam se kam operation | har shift pe Cyclic Sort, sabse kam rakho | Shift phir Swap |
| wahi cheez k din baad hi dobara | sabse badi k + 1 ghoomti hain: `days / g`, `days % g` | Gym Plan |
| number chipka ke sabse bada banao | do number dono order me chipka ke dekho, jo bada wo pehle | Largest Number |
| do chuno, chhota hatao, koi pattern naam nahi dikhta | example me dekho kaun jawab me NAHI aaya, use total se hatao | Maximum Data |

**Kab NAHI:** sort() mana nahi aur sirf sorted order chahiye to seedha `sort()`. Sorted me "x se chhote / bade kitne" = bound (07 BINARY SEARCH).

---

## 1. MERGE SORT ([GFG](https://www.geeksforgeeks.org/problems/merge-sort/1)) / SORT AN ARRAY ([LC-912](https://leetcode.com/problems/sort-an-array/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ulta-pulta number · **SHART:** built-in sort nahi, khud Merge Sort, O(n log n) · **LAUTANA:** wahi array, chhote se bade order me

```
Input:  nums = [3,2,1,5]
Output: [1,2,3,5]
```

**Pehchaan:** sort() mana + O(n log n). Todo jab tak ek number na bache, phir do sorted hisse jodo, chhota pehle.

```
                [3, 2, 1, 5]
               /            \
         [3, 2]              [1, 5]         TODO jab tak ek na bache
         /    \              /    \
       [3]    [2]          [1]    [5]
         \    /              \    /
         [2, 3]              [1, 5]         phir JODO, chhota pehle
               \            /
                [1, 2, 3, 5]
```

**TEMPLATE** (yahi aage Count Inversions me copy hoga). Code me `merge` upar likhna, `mergeSort` uske neeche.

```diff
  void mergeSort(nums, l, r):                  pehli call: mergeSort(nums, 0, nums.size() - 1)
      if (l >= r) return;                      ek number apne aap sorted, todne ko kuch nahi
      int mid = l + (r - l) / 2;
-     mergeSort(nums, l, mid);                 mid TAK, mid - 1 nahi
      mergeSort(nums, mid + 1, r);
      merge(nums, l, mid, r);

  void merge(nums, l, mid, r):                 aakhri merge: l = 0, mid = 1, r = 3
      int n1 = mid - l + 1;                    1 - 0 + 1 = 2.  + 1: l aur mid DONO gine jaate hain
      int n2 = r - mid;                        3 - 1 = 2.  + 1 nahi: right mid ke AGLE se shuru hota hai
      vector<int> L(n1), R(n2);

      int k = l;                               pehle sirf COPY. Bina copy ke nums[0] = 1 likha to
      for (int i = 0; i < n1; i++) { L[i] = nums[k]; k++; }        1 3 1 5 banta, 2 gayab
      for (int i = 0; i < n2; i++) { R[i] = nums[k]; k++; }        L = 2 3,  R = 1 5

      int i = 0, j = 0;
      k = l;                                   dobara l se, 0 se nahi: ye hissa nums me l se shuru hota hai
      while (i < n1 && j < n2)                 ab JODO
          if (L[i] <= R[j]) { nums[k] = L[i]; i++; }               <= : barabar ho to left wala pehle
          else              { nums[k] = R[j]; j++; }
          k++;                                 2 vs 1: 1.   2 vs 5: 2.   3 vs 5: 3

      while (i < n1) { nums[k] = L[i]; i++; k++; }                 ek taraf khatam: doosri ke bache pehle se
      while (j < n2) { nums[k] = R[j]; j++; k++; }                 sorted hain, seedha daal do (yahan 5)
```

**Ye laal kyun:** Binary Search me `mid - 1` likhne ki aadat hai, wahan mid check ho chuka hota tha. Yahan mid ko kisi ne dekha hi nahi, use bhi sort hona hai.

```
[3, 2, 1, 5],  l = 0, r = 3, mid = 1

mergeSort(l, mid)      :  [3, 2] sort hua, [2, 3].            jawab 1 2 3 5
mergeSort(l, mid - 1)  :  sirf [3] gaya, 2 kisi sort me aaya hi nahi.     jawab 1 3 2 5
```

[CODE](../00_SORTING/01_merge_sort.cpp)

---

## 2. COUNT INVERSIONS ([GFG](https://www.geeksforgeeks.org/problems/inversion-of-array-1587115620/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ulta-pulta number · **SHART:** i < j aur nums[i] > nums[j] (bada pehle, chhota baad me), O(n log n) · **LAUTANA:** kitni jodi

```
Input:  nums = [1,4,6,2,5]
Output: 3        ((4,2) (6,2) (6,5))
```

**Pehchaan:** har jodi dekhna O(n * n). Merge Sort jodte waqt yahi to dekhta hai: left ka number bada nikla ya right ka.
Right wala chhota nikla = ulti jodi. To sort karte-karte gin lo.

**Upar MERGE SORT poora copy kar, bas:**

```diff
  long long merge(...)                         void ki jagah long long. 1,00,000 ulte number = 4,999,950,000
  long long invCount = 0;                      jodi, int me nahi samaati

  if (L[i] <= R[j]) { nums[k] = L[i]; i++; }   waisa hi. Yahan <= ZAROORI: barabar wali jodi ulti nahi hoti
  else
-     invCount += n1 - i;                      L me abhi jitne BACHE hain, sab R[j] se bade
      nums[k] = R[j];  j++;

  return invCount;                             merge ke ant me

  long long mergeSort(...)
      long long invCount = 0;
      if (l >= r) return invCount;             Merge Sort me khaali return tha
      invCount += mergeSort(nums, l, mid);     left ke andar ki jodiyan
      invCount += mergeSort(nums, mid + 1, r); right ke andar ki
      invCount += merge(nums, l, mid, r);      ek left me, ek right me. Teeno ka jod
      return invCount;
```

**Ye laal kyun:** L sorted hai. `L[i] > R[j]` hua to L[i] ke AAGE wale sab bhi R[j] se bade hain. Ek number nahi, i se aakhir tak sab ginne hain.

```
L = 1 4 6,   R = 2 5,   n1 = 3

1 vs 2 :  1 chhota, ginti nahi.   i = 1
4 vs 2 :  2 chhota.  L me 4 aur 6 bache, dono 2 se bade.     n1 - i = 3 - 1 = 2       (4,2) (6,2)
4 vs 5 :  4 chhota, ginti nahi.   i = 2
6 vs 5 :  5 chhota.  L me 6 bacha.                           n1 - i = 3 - 2 = 1       (6,5)
kul 3

mid - l + 1 likha to :  har baar L ka POORA size (3) judta, jo nikal chuke wo bhi.   jawab 6
mid - i likha to     :  mid nums ka index hai, i L ka. Dono ka lena-dena nahi.       jawab 1
<= ki jagah <        :  [2,2,2] pe barabar wale bhi gin jaate.   jawab 3,  sahi 0
```

[CODE](../00_SORTING/02_count_inversions.cpp)

---

## 3. CYCLIC SORT ([GFG](https://www.geeksforgeeks.org/problems/minimum-swaps/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** 1 se n tak ke number, har ek ek baar, ulta-pulta · **SHART:** sirf SWAP se sort, O(n) · **LAUTANA:** kitne swap lage

```
Input:  arr = [5,3,1,2,4]
Output: 4        (sorted 1 2 3 4 5)
```

**Pehchaan:** number 1 se n ke hain, to har number ki kursi pehle se pata hai: `number - 1` (1 ki kursi index 0, 5 ki index 4).
Jo galat kursi pe baitha hai use seedha uski asli kursi se swap karo.

**TEMPLATE** (yahi aage Shift phir Swap me copy hoga)

```
int swaps = 0, i = 0;

while (i < arr.size())                       for nahi, while: i har baar aage nahi badhta
    if (i + 1 != arr[i])                     is kursi pe galat banda hai (index i pe i + 1 hona chahiye)
        int index = arr[i] - 1;              uski asli kursi
        swap(arr[i], arr[index]);
        swaps++;                             i++ NAHI: swap se i pe NAYA banda aaya, wo bhi galat ho sakta
    else
        i++;                                 sirf tab jab sahi banda baith jaaye

return swaps;
```

**Swap ke baad `i` wahin kyun**

```
5 3 1 2 4        i = 0 pe 5.   5 ki kursi index 4.     swap      4 3 1 2 5
                 i = 0 pe 4.   4 ki kursi index 3.     swap      2 3 1 4 5
                 i = 0 pe 2.   2 ki kursi index 1.     swap      3 2 1 4 5
                 i = 0 pe 3.   3 ki kursi index 2.     swap      1 2 3 4 5
                 i = 0 pe 1, sahi.  Ab i aage, baaki sab pehle se sahi.            4 swap

for loop (har baar i++) hota to 4 2 3 1 5 reh jaata, sorted hi nahi
```

[CODE](../00_SORTING/03_cyclic_sort.cpp)

---

## 4. SHIFT PHIR SWAP SE SORT (PayPal OA)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** 1 se n ke number · **SHART:** pehle saare shift, phir swap, swap ke baad shift nahi · **LAUTANA:** sorted banane me sabse kam operation (shift + swap)

SHIFT = poora array ek jagah left ghumao (pehla sabse peeche). SWAP = koi bhi do number badlo.

```
Input:  arr = [3,4,5,1,2]
Output: 3        (3 shift se 1 2 3 4 5, swap 0)
```

**Pehchaan:** pehle se nahi pata kitne shift sabse achhe. Shift 0 se n - 1 tak hi alag hain (n shift pe array wapas wahi), to SAB try karo.
Har shift ke baad swap kitne lagenge = upar wala Cyclic Sort.

**Upar CYCLIC SORT copy kar, bas:**

```
int cyclicSort(vector<int> arr)              & hata do: copy pe gino. & raha to asli array hi sort ho jaata,
                                             aage ke saare shift bekaar
int mini = INT_MAX, shift = 0;
for (int i = 0; i < arr.size(); i++)
    mini = min(mini, shift + cyclicSort(arr));       shift + swap: shift bhi ek operation hai.
                                                     Pehle GINO, phir shift: 0 shift wala jawab bhi chahiye
    arr.push_back(arr[0]);                   left shift = pehla peeche bhejo. Hamesha arr[0], arr[i] nahi
    arr.erase(arr.begin());
    shift++;
return mini;
```

```
shift   array            swap   kul
  0     3 4 5 1 2          4      4
  1     4 5 1 2 3          4      5
  2     5 1 2 3 4          4      6
  3     1 2 3 4 5          0      3        sabse kam
  4     2 3 4 5 1          4      8
```

[CODE](../00_SORTING/04_shift_phir_swap.cpp)

---

## 5. GYM PLAN

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** har machine ka fayda `gain[i]` + `days` + `k` · **SHART:** har din EK machine, aaj wali agle `k` din band · **LAUTANA:** sabse zyada kul fayda, saare din na bhar paayein to 0

```
Input:  gain = [5,1,4,2,3], days = 7, k = 2
Output: 29        (5 4 3 | 5 4 3 | 5)
```

**Pehchaan:** "wahi cheez k din baad hi dobara". Ek machine li, agle k din band, to beech me k aur machine chahiye:
g = k + 1 machine ka ek chakkar. Wo g din baad phir khul jaati hain, to sabse badi g hi ghoomti rahengi. Isliye sort, bada aage.

**TEMPLATE**

```diff
  int n = gain.size();
  int g = k + 1;                               2 + 1 = 3 machine ghoomti hain
- if (n < g && days > n) return 0;
  g = min(g, n);                               [2,7,5], k = 5: g = 6 par machine 3 hi. Array ke bahar mat padho
  sort(gain.rbegin(), gain.rend());            5 4 3 2 1, bada aage

  long long poora = accumulate(gain.begin(), gain.begin() + g, 0LL);             ek chakkar: 5 + 4 + 3 = 12
  long long bacha = accumulate(gain.begin(), gain.begin() + days % g, 0LL);      7 % 3 = 1 din bacha: 5
                                               0LL: 0 likha to jod int me hota. Fayda x din int se bahar jaata
  return poora * (days / g) + bacha;           7 / 3 = 2 chakkar.   12 * 2 + 5 = 29
```

**Ye laal kyun:** 0 tabhi jab machine chakkar se KAM hon (n < g) aur din machine se zyada. Sirf `days > n` dekhna galat: machine ghoom ke wapas aa jaati hain.

```
[6,6],     days = 3, k = 2 :  g = 3, machine 2.  Do din me dono ho gayi, teesre din dono band.     0, sahi
[1,2,3,1], days = 5, k = 1 :  g = 2, machine 4.  3 2 | 3 2 | 3 = 13.
                              sirf "days > n" likha hota to 5 > 4 dekh ke 0 lauta deta.            Sahi 13
```

Bache din sabse badi machine ko hi milte hain: naya chakkar hamesha sabse badi se shuru hota hai.

[CODE](../00_SORTING/05_gym_plan.cpp)

---

## 6. LARGEST NUMBER ([LC-179](https://leetcode.com/problems/largest-number/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** kuch number (0 ya usse bade) · **SHART:** kisi bhi order me chipkao, har number poora chipkega · **LAUTANA:** sabse bada number, string me

```
Input:  nums = [3,30,34,5,9]
Output: "9534330"
```

**Pehchaan:** LeetCode pe greedy likha hai, par sorting hi hai. Bas ye tay karna hai ki do number me se pehle kaun.

```
10 aur 2, dono order me chipka ke dekho:

    10 pehle :  "10" + "2"  = 102
     2 pehle :  "2" + "10"  = 210        bada, to 2 pehle
```

<ins>**Dono ko dono order me chipka ke dekho, jo bada bana wo pehle.**</ins>

**TEMPLATE**

```diff
  static bool cmp(int a, int b)
      string s1 = to_string(a);
      string s2 = to_string(b);
-     return s1 + s2 > s2 + s1;                a pehle rakhne se bada banta hai? to a pehle

  sort(begin(nums), end(nums), cmp);
  if (nums[0] == 0) return "0";                sabse aage hi 0 to sab 0. [0,0] ka "0" chahiye, "00" nahi

  string ans = "";
  for (auto &it : nums) ans += to_string(it);
  return ans;
```

**Seedha bade se chhota sort kyun nahi:** `[10, 2]` me 10 bada hai, to 10 pehle aata aur "102" banta. Sahi "210".

[CODE](../00_SORTING/06_largest_number.cpp)

---

## 7. MAXIMUM DATA

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** alag-alag number · **SHART:** har baari koi do chuno, chhota hat jaata hai; is baari me jo chuna wo theek agli baari me nahi · **LAUTANA:** hataye hue number ka sabse bada jod

```
Input:  nums = [7,1,8,4,5]
Output: 13        (7,8) -> 7,   (4,1) -> 1,   (5,8) -> 5.   Bache 4 aur 8, par 8 abhi chuna tha, khatam
```

**Pehchaan:** koi pattern naam nahi dikhta. Example ka jawab uthao, dekho kaun aaya aur kaun nahi aaya.

```
sort karke:   1   4   5   7   8
aaya:         1       5   7            = 13
nahi aaya:        4           8        index 1 wala aur sabse bada
```

<ins>**Kaun aaya ye mat dhoondho, kaun NAHI aaya wo dekho, aur total se hata do.**</ins> Phir ek doosre example pe milao, ek me ittefaq bhi ho sakta hai.

**TEMPLATE**

```diff
  int n = nums.size();
  if (n < 2) return 0;
  sort(begin(nums), end(nums));
- if (n == 2) return nums[0];                  [3,6]: 3 gaya
- if (n == 3) return nums[1];                  [2,5,9]: (5,9) -> 5 gaya. Ab 2 aur 9, par 9 abhi chuna tha

  long long sum = 0;
  for (auto &it : nums) sum += it;
  return sum - nums[n - 1] - nums[1];          25 - 8 - 4 = 13
```

**4 kyun bacha:** 8 se bada koi nahi, wo kabhi hatega nahi. Aur 1 ko hatane ke liye bhi ek saathi chahiye, sabse sasta saathi 4.

[CODE](../00_SORTING/07_maximum_data.cpp)
