## PATTERN 00 — SORTING (19-Dec, naya)

> [!CAUTION]
> ## Arpan bhai, ye SORTING hai. Sabse pehle sikhaya jaata, isliye sabse upar.
>
> **Aasaan shabdon me:** array ko aadha-aadha TODTE jao jab tak ek-ek number na bache (ek number apne aap sorted). Phir do sorted hisson ko JODTE jao (merge), chhota pehle.
>
> **Yaad hai?** 19-Dec, GFG se padha aur pehli baar me 10/10. Tune khud kaha: "merge sorted array (LC-88) se bahut similarity hai, isliye aasaan laga." Jodne wala hissa wahi hai.

**Is file ke upar:** kab · merge sort ki tasveer

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** `sort()` mana ho, ya sort karte-karte kuch GINNA ho (Count Inversions = merge sort + ek ginti line, isi file me). Time O(n log n).
>
> **Do kaam, do function (dono void, array `&` se, wahi array sort hota):** `mergeSort` = todo, `merge` = jodo.

<br>

---

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: MERGE SORT  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Merge Sort (GFG) / Sort an Array (LC-912) -> Count Inversions (GFG).** Todo jab tak ek na bache, phir do sorted hisse jodo; Count Inversions me jodte-jodte gino.
>
> Dhaancha (tera hi code):
> ```
> Merge Sort (GFG) / Sort an Array (LC-912)
>
> void mergeSort(nums, l, r)
>     if (l >= r)
>         return;
>     int mid = l + (r - l) / 2;
>     mergeSort(nums, l, mid);
>     mergeSort(nums, mid + 1, r);
>     merge(nums, l, mid, r);
>
> void merge(nums, l, mid, r)
>     int n1 = mid - l + 1;
>     int n2 = r - mid;
>     L aur R me copy
>     do for: sirf COPY (left hissa L me, right hissa R me), jodna nahi
>     teen while: (1) dono me bache  (2) sirf L me bache  (3) sirf R me bache
>
>
> Count Inversions (GFG)                             <- upar wala, bas
>     while (1) ke else me (R[j] chhota):   inv += n1 - i;
>     merge / mergeSort void ki jagah long long lautaye:
>     inv = left ki ginti + right ki ginti + merge ki ginti
> ```
> Copy pe likh: tera [3, 2, 1, 5]. Kahan tak toda, kaise joda?

### ▸ MERGE SORT (GFG) / SORT AN ARRAY (LC-912)

Code: [00_SORTING/01_merge_sort.cpp](../00_SORTING/01_merge_sort.cpp)

**SAWAAL**

Array `nums` diya hai. Use chhote se bade order me sort karke lautao.
`sort()` / koi built-in sort NAHI, khud MERGE SORT. Time O(n log n).

**Example 1**
```
Input:  nums = [3, 2, 1, 5]
Output: [1, 2, 3, 5]
Kyun:   chhote se bade: 1, 2, 3, 5.
```

**Example 2**
```
Input:  nums = [5, 1, 1, 2, 0, 0]
Output: [0, 0, 1, 1, 2, 5]
Kyun:   barabar wale (0, 0 aur 1, 1) saath-saath aate.
```

**Example 3**
```
Input:  nums = [-3, 0, -1, 2, -3]
Output: [-3, -3, -1, 0, 2]
Kyun:   minus wale bhi chhote se bade.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy pe tasveer bana.**
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1  2  3
> nums :  3  2  1  5        l = 0, r = 3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [1, 2, 3, 5]
> ```
>
> **▸ TOD AUR JOD KI TASVEER**
>
> ```
>                [3, 2, 1, 5]              mid = 0 + (3 - 0) / 2 = 1
>               /            \
>         [3, 2]              [1, 5]       left = index 0..1,  right = index 2..3
>         /    \              /    \
>       [3]    [2]          [1]    [5]     ek number = l >= r, return (apne aap sorted)
>         \    /              \    /
>         [2, 3]              [1, 5]       jodo: 3 vs 2 -> 2 pehle  |  1 vs 5 -> 1 pehle
>               \            /
>                [1, 2, 3, 5]              bada merge
> ```
>
> **▸ CODE KI TARAH CHAL** (bada merge: [2, 3] + [1, 5], l = 0, mid = 1, r = 3)
>
> ```
> left  = index 0, 1  ->  [2, 3]   ungli rakh ke gino = 2 number
> right = index 2, 3  ->  [1, 5]   ungli rakh ke gino = 2 number
>
> 2 vs 1 -> 1     |   2 vs 5 -> 2     |   3 vs 5 -> 3     ->  [1, 2, 3, _]
> L khatam, R me 5 bacha -> seedha daal                    ->  [1, 2, 3, 5]
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code. Nahi -> neeche CODE me har line ke saath isi tasveer ke number hain, wahan se jod.
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **n1 = mid - l + 1:** index 0 se 1 tak gino = 2. Par mid - l = 1 - 0 = 1, ek kam, kyunki 0 aur 1 DONO edge gine. Isliye +1. Formula bhoole to bas ungli rakh ke gin, formula wapas.
> - **n2 = r - mid:** index 2 se 3 tak = 2. r - mid = 3 - 1 = 2 seedha, kyunki right mid ke AGLE se shuru, mid khud nahi gina.
> - **Copy kyun:** copy ke bina `nums[0] = 1` likha -> [1, 3, 1, 5], 2 gayab, jo abhi padha hi nahi tha.
> - **`<=` kyun:** barabar ho to left wala pehle. Is sawaal me `<` se bhi test pass. Count Inversions me barabar wali jodi ulti nahi ginni, wahan `<=` hi.
> - **Aakhri do while kyun:** ek taraf khatam, doosri ke bache pehle se sorted, seedha daal do (yahan 5).
> - **`l >= r` kyun:** ek number apne aap sorted, todne ko kuch nahi.
>
> </details>

**CODE** (tera, 19-Dec, 10/10; comment me tasveer ke number, bada merge l = 0, mid = 1, r = 3)
```cpp
void merge(vector<int> &nums, int l, int mid, int r)
{
    int n1 = mid - l + 1; // 1 - 0 + 1 = 2 -> index 0, 1 = [2, 3] (dono edge gine, +1)
    int n2 = r - mid;     // 3 - 1 = 2 -> index 2, 3 = [1, 5] (mid ke agle se)

    vector<int> L(n1), R(n2);

    int k = l; // bina copy: nums[0] = 1 likha -> [1, 3, 1, 5], 2 gayab
    for (int i = 0; i < n1; i++) // dono for = sirf COPY: L = [2, 3], R = [1, 5]. Jodna NAHI, wo neeche while me
    {
        L[i] = nums[k];
        k++;
    }
    for (int i = 0; i < n2; i++)
    {
        R[i] = nums[k];
        k++;
    }

    int i = 0, j = 0;
    k = l;
    while (i < n1 && j < n2) // ab JODO, chhota pehle: 2 vs 1 -> 1 | 2 vs 5 -> 2 | 3 vs 5 -> 3 => [1, 2, 3, _]
    {
        if (L[i] <= R[j]) // barabar ho to left pehle
        {
            nums[k] = L[i];
            i++;
        }
        else
        {
            nums[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) // L khaali, kuch nahi
    {
        nums[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) // R me 5 bacha -> seedha daal => [1, 2, 3, 5]
    {
        nums[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(vector<int> &nums, int l, int r)
{
    if (l >= r) // ek number = apne aap sorted
    {
        return;
    }

    int mid = l + (r - l) / 2; // 0 + (3 - 0) / 2 = 1

    mergeSort(nums, l, mid);     // [3, 2] -> [2, 3]
    mergeSort(nums, mid + 1, r); // [1, 5] -> [1, 5]

    merge(nums, l, mid, r); // [2, 3] + [1, 5] -> [1, 2, 3, 5]
}

vector<int> sortArray(vector<int> &nums)
{
    mergeSort(nums, 0, nums.size() - 1);
    return nums;
}
```

Milte-julte (mann ho to): LC-88 Merge Sorted Array (jodne wala hissa wahi)

<br>

<p align="center">████████████████</p>

<br>

### ▸ COUNT INVERSIONS (GFG)

Code: [00_SORTING/02_count_inversions.cpp](../00_SORTING/02_count_inversions.cpp)

**SAWAAL**

Array `nums` diya hai. Kitni JODIYAN (i, j) hain jahan `i < j` aur `nums[i] > nums[j]`, yaani bada number pehle aaya, chhota baad me? Wahi ginti lautao. Time O(n log n).

**Example 1**
```
Input:  nums = [5, 3, 2, 4, 1]
Output: 8
Kyun:   (5,3) (5,2) (5,4) (5,1) (3,2) (3,1) (2,1) (4,1) = 8 ulti jodiyan.
```

**Example 2**
```
Input:  nums = [1, 4, 6, 2, 5]
Output: 3
Kyun:   (4,2) (6,2) (6,5) = 3.
```

**Example 3**
```
Input:  nums = [2, 2, 2]
Output: 0
Kyun:   barabar wali jodi ulti NAHI ginni.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, merge sort hi hai. Bas jodte waqt gino.**
>
> **▸ COPY PE LIKH** (bada merge: [1, 4, 6, 2, 5], l = 0, mid = 2, r = 4)
>
> ```
> L = [1, 4, 6]   (n1 = 3, index 0, 1, 2)
> R = [2, 5]      (n2 = 2)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> 1 vs 2 -> L chhota, 1 daalo, koi ginti nahi                 i = 0 -> 1
> 4 vs 2 -> R chhota, i = 1 pe khada -> 4, 6 DONO 2 se bade -> n1 - i = 3 - 1 = 2
> 4 vs 5 -> L chhota, 4 daalo                                  i = 1 -> 2
> 6 vs 5 -> R chhota, i = 2 pe khada -> sirf 6               -> n1 - i = 3 - 2 = 1
> R khatam, 6 bacha -> seedha daal                           merge ki ginti = 3
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code. Nahi -> neeche CODE me har line ke saath isi tasveer ke number.
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`n1 - i` kyun:** L sorted hai. `L[i] > R[j]` hua to `L[i]` ke AAGE wale sab bhi `R[j]` se bade. Unki ginti = `n1 - i` (i se n1 - 1 tak).
> - **Ginti sirf else me:** R wala chhota nikla tabhi ulti jodi bani. L chhota = sahi kram, ginti nahi.
> - **`<=` kyun:** barabar (2, 2) ulti jodi nahi, isliye barabar pe L pehle, ginti nahi.
> - **long long kyun:** 50,000 ulta = 50000 x 49999 / 2 = 1,249,975,000, int se bahar.
> - **Teen jodo:** left ke andar ki ginti + right ke andar ki ginti + dono ke beech (merge) ki ginti.
>
> </details>
>
> <details><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{Pehle\ kahan\ fisla\ tha}}}$ (dry run ke baad khol)</summary>
>
> (20-Dec, pehli baar, 15/15) **Galti:** mid se gina, `n1 - i + 1` likha, ek zyada aaya. **Sahi:** `n1 - i`. **Kyun:** L alag array hai, uska index 0 se shuru, `nums` ke mid se nahi. i = 1, n1 = 3 -> bache 2 (index 1, 2), `+1` se 3 ho jaata. Striver ki video ka code alag dhaancha (ek temp array, `left` / `right` pointer, `mid - left + 1`); tera L / R copy wala, isliye `n1 - i`.
>
> </details>

**CODE** (tera, 20-Dec, 15/15; comment me upar ki tasveer ke number, bada merge l = 0, mid = 2, r = 4)
```cpp
long long merge(vector<int> &nums, int l, int mid, int r)
{
    int n1 = mid - l + 1; // 2 - 0 + 1 = 3 -> L = [1, 4, 6]
    int n2 = r - mid;     // 4 - 2 = 2     -> R = [2, 5]

    vector<int> L(n1), R(n2);

    int k = l;
    long long invCount = 0;
    for (int i = 0; i < n1; i++) // dono for = sirf COPY, jodna nahi
    {
        L[i] = nums[k];
        k++;
    }
    for (int i = 0; i < n2; i++)
    {
        R[i] = nums[k];
        k++;
    }

    int i = 0, j = 0;
    k = l;
    while (i < n1 && j < n2) // ab JODO + GINO
    {
        if (L[i] <= R[j]) // 1 vs 2, 4 vs 5 -> L chhota, ginti nahi
        {
            nums[k] = L[i];
            i++;
        }
        else // right chota hai a[i] > a[j] that is my answer
        {
            invCount += n1 - i; // 4 vs 2: i = 1 -> 3 - 1 = 2 | 6 vs 5: i = 2 -> 3 - 2 = 1
            nums[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) // 6 bacha -> seedha daal
    {
        nums[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        nums[k] = R[j];
        j++;
        k++;
    }
    return invCount; // 2 + 1 = 3
}

long long mergeSort(vector<int> &nums, int l, int r)
{
    long long invCount = 0;
    if (l >= r)
    {
        return invCount;
    }

    int mid = l + (r - l) / 2; // 0 + (4 - 0) / 2 = 2

    invCount += mergeSort(nums, l, mid);     // [1, 4, 6] ke andar = 0
    invCount += mergeSort(nums, mid + 1, r); // [2, 5] ke andar = 0

    invCount += merge(nums, l, mid, r); // beech ki = 3

    return invCount; // 0 + 0 + 3 = 3
}

long long countInversions(vector<int> &nums)
{
    return mergeSort(nums, 0, nums.size() - 1);
}
```

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: MERGE SORT  ────────────</b></p>
