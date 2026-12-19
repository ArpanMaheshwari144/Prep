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
> **KAB:** `sort()` mana ho, ya sort karte-karte kuch GINNA ho (Count Inversions = merge sort + ek ginti line, chhutti me). Time O(n log n).
>
> **Do kaam, do function (dono void, array `&` se, wahi array sort hota):** `mergeSort` = todo, `merge` = jodo.

<br>

---

<br>

#### ── AKELA SAWAAL: merge sort ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai. Todo jab tak ek na bache, phir do sorted hisse jodo.**
> Khaas lines:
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
>     teen while: (1) dono me bache  (2) sirf L me bache  (3) sirf R me bache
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
> - **n1 = mid - l + 1:** index 0 se 1 tak gino = 2. Par mid - l = 1 - 0 = 1, ek kam, kyunki 0 aur 1 DONO kinare gine. Isliye +1. Formula bhoole to bas ungli rakh ke gin, formula wapas.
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
    int n1 = mid - l + 1; // 1 - 0 + 1 = 2 -> index 0, 1 = [2, 3] (dono kinare gine, +1)
    int n2 = r - mid;     // 3 - 1 = 2 -> index 2, 3 = [1, 5] (mid ke agle se)

    vector<int> L(n1), R(n2);

    int k = l; // bina copy: nums[0] = 1 likha -> [1, 3, 1, 5], 2 gayab
    for (int i = 0; i < n1; i++)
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
    while (i < n1 && j < n2) // 2 vs 1 -> 1 | 2 vs 5 -> 2 | 3 vs 5 -> 3 => [1, 2, 3, _]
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

Milte-julte (mann ho to): LC-88 Merge Sorted Array (jodne wala hissa wahi) · Count Inversions (merge sort + ek ginti line, chhutti me)
