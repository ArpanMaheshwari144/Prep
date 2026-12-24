## PATTERN 00 — SORTING (19-Dec, naya)

> [!CAUTION]
> ## Arpan bhai, ye SORTING hai. Sabse pehle sikhaya jaata, isliye sabse upar.
>
> **Aasaan shabdon me:** array ko aadha-aadha TODTE jao jab tak ek-ek number na bache (ek number apne aap sorted). Phir do sorted hisson ko JODTE jao (merge), chhota pehle.
>
> **Yaad hai?** 19-Dec, GFG se padha aur pehli baar me 10/10. Tune khud kaha: "merge sorted array (LC-88) se bahut similarity hai, isliye aasaan laga." Jodne wala hissa wahi hai.

**Is file ke upar:** kab (merge sort ki tasveer uske template me)

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** `sort()` mana ho, ya sort karte-karte kuch GINNA ho (Count Inversions = merge sort + ek ginti line, isi file me). Time O(n log n).
>
> **Do kaam, do function (dono void, array `&` se, wahi array sort hota):** `mergeSort` = todo, `merge` = jodo.
>
> **KAB CYCLIC SORT:** array me 1 se n tak ke number, swap se sort karna ho ya swap GINNE hon. Har number ki kursi = `number - 1`. Time O(n). (Shift phir Swap = isi pe, isi file me.)
>
> **KAB GHOOMTI GINTI:** wahi cheez `k` din baad hi dobara mil sakti ho. Poore chakkar = `/`, bacha hua = `%`. (Gym Plan, sabse neeche.)

<br>

---

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: MERGE SORT  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Merge Sort (GFG) / Sort an Array (LC-912) -> Count Inversions (GFG).** Todo jab tak ek na bache, phir do sorted hisse jodo; Count Inversions me jodte-jodte gino.
>
> **Pehle sawaal padh.** Template har sawaal ke neeche hai.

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
> **▸ COPY + TEMPLATE**
>
> ```diff
> nums = 3 2 1 5
>                 [3, 2, 1, 5]
>                /            \
>          [3, 2]              [1, 5]         TODO jab tak ek na bache
>          /    \              /    \
>        [3]    [2]          [1]    [5]
>          \    /              \    /
>          [2, 3]              [1, 5]         phir JODO, chhota pehle
>                \            /
>                 [1, 2, 3, 5]
>
> pehli call:  mergeSort(nums, 0, nums.size() - 1);
> code me merge UPAR likhna, mergeSort uske neeche
>
>
> mergeSort(nums, l, r):
>
> if (l >= r) return;                ek number apne aap sorted
> int mid = l + (r - l) / 2;
> -mergeSort(nums, l, mid - 1);   FISLA: BS ki aadat. Yahan mid ko bhi sort karna hai, index 1 ka 2 chhoot gaya
> mergeSort(nums, l, mid);
> mergeSort(nums, mid + 1, r);
> merge(nums, l, mid, r);
>
>
> merge(nums, l, mid, r):            aakhri merge: l = 0, mid = 1, r = 3
>
> int n1 = mid - l + 1;              1 - 0 + 1 = 2
> int n2 = r - mid;                  3 - 1 = 2
> vector<int> L(n1), R(n2);
>
> int k = l;                         pehle sirf COPY
> for (int i = 0; i < n1; i++) { L[i] = nums[k]; k++; }
> for (int i = 0; i < n2; i++) { R[i] = nums[k]; k++; }     L = [2, 3],  R = [1, 5]
>
> int i = 0,  j = 0
> k = l;                             dobara l se, 0 se nahi
>
> while (i < n1 && j < n2)           ab JODO
>     if (L[i] <= R[j]) { nums[k] = L[i]; i++; }
>     else              { nums[k] = R[j]; j++; }
>     k++;                           2 vs 1: 1.   2 vs 5: 2.   3 vs 5: 3
>
> while (i < n1) { nums[k] = L[i]; i++; k++; }
> while (j < n2) { nums[k] = R[j]; j++; k++; }     L khatam, R ka 5 bacha, seedha daal do
> ```
>
> <details><summary><b>BOARD PE DRY RUN: L = [2, 3], R = [1, 5]</b> (aakhri merge: i L pe, j R pe, k nums pe)</summary>
>
> ```
> KADAM 1    L[i] = 2, R[j] = 1   ->   R wala chhota, nums[0] = 1
>            pehle                          ab
>            L    :  2   3                  L    :  2   3
>                    ^                              ^
>                    i                              i
>
>            R    :  1   5                  R    :  1   5
>                    ^                                  ^
>                    j                                  j
>
>            nums :  _   _   _   _          nums :  1   _   _   _
>                    ^                                  ^
>                    k                                  k
>            i 0 pe hi KHADA,  j 0 se 1,  k 0 se 1
>
> KADAM 2    L[i] = 2, R[j] = 5   ->   L wala chhota, nums[1] = 2
>            pehle                          ab
>            L    :  2   3                  L    :  2   3
>                    ^                                  ^
>                    i                                  i
>
>            R    :  1   5                  R    :  1   5
>                        ^                              ^
>                        j                              j
>
>            nums :  1   _   _   _          nums :  1   2   _   _
>                        ^                                  ^
>                        k                                  k
>            i 0 se 1,  j 1 pe hi KHADA,  k 1 se 2
>
> KADAM 3    L[i] = 3, R[j] = 5   ->   L wala chhota, nums[2] = 3
>            pehle                          ab
>            L    :  2   3                  L    :  2   3
>                        ^                          (i = 2, bahar)
>                        i
>
>            R    :  1   5                  R    :  1   5
>                        ^                              ^
>                        j                              j
>
>            nums :  1   2   _   _          nums :  1   2   3   _
>                            ^                                  ^
>                            k                                  k
>            i 1 se 2,  j 1 pe hi KHADA,  k 2 se 3
>
> KADAM 4    L khatam, R me 5 bacha   ->   seedha nums[3] = 5
>            pehle                          ab
>            L    :  2   3                  L    :  2   3
>                    (i = 2, bahar)                 (i = 2, bahar)
>
>            R    :  1   5                  R    :  1   5
>                        ^                          (j = 2, bahar)
>                        j
>
>            nums :  1   2   3   _          nums :  1   2   3   5
>                                ^                  (k = 4, bahar)
>                                k
>            i 2 pe hi KHADA,  j 1 se 2,  k 3 se 4
>
> nums = [1, 2, 3, 5]
> ```
>
> Har kadam me `k` zaroor hila. `i` aur `j` me se sirf wahi hila jiska number likha.
>
> </details>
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

<details><summary><b>CODE</b> (poora)</summary>

(tera, 19-Dec, 10/10; comment me tasveer ke number, bada merge l = 0, mid = 1, r = 3)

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal COUNT INVERSIONS me. Yahi code copy kar, bas:
> ```
> merge ke else me     invCount += n1 - i;                  L me jitne bache, sab R[j] se bade
> return               void ki jagah long long              left + right + merge ka jod
> ```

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
> **▸ COPY + TEMPLATE** = upar wala MERGE SORT poora copy kar, bas `merge` ke else me ek line jod
>
> ```diff
> nums = 1 4 6 2 5                   jawab 3        (4,2) (6,2) (6,5)
>
> else
> -   invCount += mid - l + 1;   FISLA: ye L ka POORA size hai, jo nikal chuke wo ghatane the
> -   invCount += mid - i;   FISLA: mid nums ka index hai, i L ka. Dono ka lena-dena nahi
>     invCount += n1 - i;            L me abhi kitne bache.     L = [1, 4, 6],  R = [2, 5]
>     nums[k] = R[j];  j++;          4 > 2, to 4 ke aage wala 6 bhi 2 se bada. i = 1:  3 - 1 = 2 jodi
>                                    6 > 5, i = 2:  3 - 2 = 1 jodi
>
> upar wala if (L[i] <= R[j]) waisa hi. Barabar number ulti jodi nahi, [2,2,2] ka jawab 0
>
> dono function long long invCount lautate, mergeSort me teeno ka jod: left + right + merge
> ```
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`n1 - i` kyun:** L sorted hai. `L[i] > R[j]` hua to `L[i]` ke AAGE wale sab bhi `R[j]` se bade. Unki ginti = `n1 - i` (i se n1 - 1 tak).
> - **Ginti sirf else me:** R wala chhota nikla tabhi ulti jodi bani. L chhota = sahi kram, ginti nahi.
> - **`<=` kyun:** barabar (2, 2) ulti jodi nahi, isliye barabar pe L pehle, ginti nahi.
> - **long long kyun:** 1,00,000 ulta = 100000 x 99999 / 2 = 4,999,950,000, int (2,147,483,647) se bahar.
> - **Teen jodo:** left ke andar ki ginti + right ke andar ki ginti + dono ke beech (merge) ki ginti.
>
> </details>
>
> <details><summary>Striver ki video se farak (khol)</summary>
>
> Striver ki video ka code alag dhaancha (ek temp array, `left` / `right` pointer, `mid - left + 1`); tera L / R copy wala, isliye `n1 - i`.
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

(tera, 20-Dec, 15/15; comment me upar ki tasveer ke number, bada merge l = 0, mid = 2, r = 4)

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

</details>

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: MERGE SORT  ────────────</b></p>

<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: CYCLIC SORT  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Cyclic Sort -> Shift phir Swap (PayPal OA).** Array me 1 se n tak ke number. Har number ki apni kursi = `number - 1` (index 0 se). Jab tak kursi pe sahi number na aaye, use uski kursi se swap karo.
>
> **Pehle sawaal padh.** Template har sawaal ke neeche hai.

### ▸ CYCLIC SORT

Code: [00_SORTING/03_cyclic_sort.cpp](../00_SORTING/03_cyclic_sort.cpp)

**SAWAAL**

Array me 1 se n tak ke number hain, har number ek baar, ulta-pulta. Ise sort karo, `sort()` NAHI, sirf SWAP se, O(n). Saath me batao kitne swap lage.

**Example 1**
```
Input:  arr = [5, 3, 1, 2, 4]
Output: sorted [1, 2, 3, 4, 5], swap = 4
Kyun:   neeche copy wali tasveer, 4 swap me sab kursi pe.
```

**Example 2**
```
Input:  arr = [3, 2, 1, 4, 5]
Output: sorted [1, 2, 3, 4, 5], swap = 1
Kyun:   sirf 3 aur 1 ulte, ek swap.
```

**Example 3**
```
Input:  arr = [1, 2, 3]
Output: sorted [1, 2, 3], swap = 0
Kyun:   sab pehle se apni kursi pe.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, kursi wali tasveer bana.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> arr = 5 3 1 2 4                    1 se n tak ke number, jawab 4 swap
> har number ki kursi = number - 1
>
> int swaps = 0,  i = 0
>
> while (i < arr.size())             for nahi: swap ke baad i pe NAYA banda aaya, use dekhe bina aage nahi badhna
>     if (i + 1 != arr[i])           kursi pe galat banda
>         int index = arr[i] - 1;    i = 0:  5 gaya index 4 pe    4 3 1 2 5
>         swap(arr[i], arr[index]);  i = 0:  4 gaya index 3 pe    2 3 1 4 5
>         swaps++;                   i = 0:  2 gaya index 1 pe    3 2 1 4 5
>                                    i = 0:  3 gaya index 2 pe    1 2 3 4 5
>     else
>         i++;                       sirf jab sahi banda baith jaaye
>
> return swaps;
> ```
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`arr[i] - 1` kyun:** ginti 0 se, isliye number 1 ki kursi index 0, 5 ki kursi index 4.
> - **swap ke baad `i` kyun nahi badha:** swap se `i` pe NAYA banda aaya (5 gaya, 4 aaya). Wo bhi galat ho sakta, isliye wahin khade raho. `i++` sirf jab sahi banda baith jaaye.
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

(tera, 20-Dec, 10/10; comment me upar ki tasveer ke number)

```cpp
int cyclicSort(vector<int> &arr)
{
    int swaps = 0;
    int i = 0;
    while (i < arr.size())
    {
        if (i + 1 != arr[i]) // i = 0 pe 5 baitha, 1 chahiye
        {
            int index = arr[i] - 1;   // 5 ki kursi = 4
            swap(arr[i], arr[index]); // [4, 3, 1, 2, 5], i wahin
            swaps++;
        }
        else // 0 pe 1 aa gaya -> aage
        {
            i++;
        }
    }
    return swaps; // 4
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal SHIFT PHIR SWAP (PayPal OA) me. Yahi function copy kar, bas:
> ```
> function me     vector<int> arr, & nahi                        copy pe sort, asli array bacha rahe
> bahar loop      mini = min(mini, shift + cyclicSort(arr))      har shift pe, phir ek shift aage
> ```

Milte-julte (mann ho to): LC-41 First Missing Positive (isi kursi wali trick pe)

<br>

<p align="center">████████████████</p>

<br>

### ▸ SHIFT PHIR SWAP SE SORT (PayPal OA, 17-Dec)

Code: [00_SORTING/04_shift_phir_swap.cpp](../00_SORTING/04_shift_phir_swap.cpp)

**SAWAAL**

Array me 1 se n tak ke number, ulta-pulta. Ise sorted [1, 2, ..., n] banana hai, KAM SE KAM operations me. Do operation:
1. **SHIFT:** poora array ek jagah LEFT ghumao (pehla sabse peeche). [5, 3, 2, 1, 4] -> [3, 2, 1, 4, 5]
2. **SWAP:** koi bhi 2 number aapas me badlo.

**Shart:** pehle saare shift, phir swap. Swap ke baad shift nahi.

**Example 1**
```
Input:  arr = [5, 3, 2, 1, 4]
Output: 2
Kyun:   1 shift -> [3, 2, 1, 4, 5], phir 3 aur 1 swap. Bina shift ke 3 swap lagte.
```

**Example 2**
```
Input:  arr = [3, 4, 5, 1, 2]
Output: 3
Kyun:   3 shift -> [1, 2, 3, 4, 5], swap 0. Kul 3.
```

**Example 3**
```
Input:  arr = [1, 2, 3, 4, 5]
Output: 0
Kyun:   pehle se sorted, na shift na swap.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, pehle se nahi pata kitne shift best. To sab try karo.**
>
> **▸ COPY + TEMPLATE** = har shift pe upar wala CYCLIC SORT chala, sabse kam rakh
>
> ```diff
> arr = 3 4 5 1 2                    jawab 3
>
> shift   array              cyclic sort swap   kul = shift + swap
>   0     [3, 4, 5, 1, 2]           4                 4
>   1     [4, 5, 1, 2, 3]           4                 5
>   2     [5, 1, 2, 3, 4]           4                 6
>   3     [1, 2, 3, 4, 5]           0                 3   <- sabse kam
>   4     [2, 3, 4, 5, 1]           4                 8
>   5     [3, 4, 5, 1, 2]   = wapas shuru wala, isliye 0 se n - 1 tak bas
>
>
> cyclicSort(vector<int> arr)        copy do. & lagaya to asli array hi sort ho jaata, aage ke shift bekaar
>
> int mini = INT_MAX,  shift = 0
>
> for (int i = 0; i < arr.size(); i++)
>     mini = min(mini, shift + cyclicSort(arr));     pehle GINO, phir shift: sorted array ka jawab 0 yahin milta
>
>     arr.push_back(arr[0]);
>     arr.erase(arr.begin());
>     shift++;
>
> return mini;
> ```
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Jawab:** `shift + cyclic sort ke swap`, har shift pe, sabse chhota.
> - **Shift kaise:** har baar `arr[0]` peeche, aage se hatao (`push_back` + `erase`). `arr[i]` NAHI.
> - **0 se n - 1 kyun:** n shift ke baad array wapas wahi.
>
> </details>
>
> <details><summary>Baaki asli fisle (khol)</summary>
>
> - (20-Dec) shift me `arr.push_back(arr[i])` socha, hamesha `arr[0]`: [4, 5, 1, 2, 3] pe i = 1 se 5 peeche jaata, ye left shift nahi.
> - (20-Dec) `mini` me sirf swap gina, `shift + swap` chahiye: [4, 1, 2, 3] pe 1 shift + 0 swap = 1, shift bhi ek operation.
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

(tera, 20-Dec, 12/12; comment me upar ki tasveer ke number)

```cpp
int cyclicSort(vector<int> arr) // & NAHI: copy pe gino, asli arr sirf shift ho
{
    int swaps = 0;
    int i = 0;
    while (i < arr.size())
    {
        if (i + 1 != arr[i])
        {
            int index = arr[i] - 1;
            swap(arr[i], arr[index]);
            swaps++;
        }
        else
        {
            i++;
        }
    }
    return swaps;
}

int countMinimumOperations(vector<int> arr)
{
    int mini = INT_MAX;
    int shift = 0;
    for (int i = 0; i < arr.size(); i++) // shift 0 se n - 1 tak
    {
        mini = min(mini, shift + cyclicSort(arr));
        arr.push_back(arr[0]);
        arr.erase(arr.begin());
        shift++;
    }
    return mini; // 3
}
```

</details>

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: CYCLIC SORT  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): GYM PLAN, ghoomti ginti (days / g aur days % g) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: sabse badi k + 1 machine ghoomti rehti hain. `days / g` = kitne poore chakkar, `days % g` = kitne din bache.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ GYM PLAN (Claude ka banaya, asli OA nahi)

Code: [00_SORTING/05_gym_plan.cpp](../00_SORTING/05_gym_plan.cpp)

**SAWAAL**

Gym me kai machine hain, har machine ka fayda `gain[i]`. `days` din hain, har din EK machine pe workout.
Jis machine pe aaj kiya, AGLE `k` din wahi machine nahi le sakte (baaki sab khuli; k = 0 matlab koi rok nahi).
Kul fayda MAX kitna? Saare din bharna sambhav hi nahi, to 0.

**Example 1**
```
Input:  gain = [5, 1, 4, 2, 3], days = 7, k = 2
Output: 29
Kyun:   5 4 3 | 5 4 3 | 5. Do poore chakkar 12 + 12, bacha ek din 5.
```

**Example 2**
```
Input:  gain = [2, 7, 5], days = 3, k = 5
Output: 14
Kyun:   3 din, 3 machine, har ek ek baar: 7 + 5 + 2.
```

**Example 3**
```
Input:  gain = [6, 6], days = 3, k = 2
Output: 0
Kyun:   2 din me dono machine ho gayi, teesre din dono band.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy pe din likh, har din ke neeche machine.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> gain = 5 1 4 2 3,  days = 7,  k = 2          jawab 29
>
> din      1  2  3 | 4  5  6 | 7
> machine  5  4  3 | 5  4  3 | 5               5 li, 2 din band, chauthe din phir khuli
>
>
> int n = gain.size();                         5
> int g = k + 1;                               2 + 1 = 3 machine ghoomti hain
>
> -if (days > n) return 0;   FISLA: [1,2,3,1], days = 5, k = 1 pe 0 aa gaya, chahiye 13. Machine ghoom ke wapas aati hai
> if (n < g && days > n) return 0;             [6,6], days = 3, k = 2:  2 machine, 3 chahiye, teesra din khaali
> g = min(g, n);                               [2,7,5], k = 5:  g = 6 par machine 3 hi, array ke bahar mat padh
>
> sort(gain.rbegin(), gain.rend());            5 4 3 2 1, bada aage
>
> poora = pehle g ka jod                       5 + 4 + 3 = 12
> bacha = pehle days % g ka jod                7 % 3 = 1, sirf 5
>
> return poora * (days / g) + bacha;           12 * 2 + 5 = 29
> ```
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **g = k + 1 kyun:** 5 li, agle 2 din band, to beech me 2 aur machine chahiye. 1 + 2 = 3. `days` se iska lena-dena nahi.
> - **Sabse badi g hi kyun:** wo har `g` din baad phir khul jaati hain, to chhoti machine (2, 1) ki baari hi nahi aati.
> - **Bacha din aage walon ko kyun:** array bada aage hai, aur naya chakkar sabse badi se hi shuru hota.
> - **long long kyun:** 1,00,000 fayda x 10,00,000 din = int se bahar. `accumulate` me bhi `0LL`, `0` likha to jod int me hoga.
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

(tera, 9-Dec, 15/15; comment me upar ki tasveer ke number)

```cpp
long long maxGain(vector<int> &gain, int days, int k)
{

    int n = gain.size();
    int g = k + 1; // 2 + 1 = 3

    if( n < g && days > n) return 0; // machine kam, din zyada -> koi din khaali reh jaata
    g = min(g, n); // machines g se kam hon to array ke bahar na padhe

    sort(gain.rbegin(), gain.rend());                // bada aage: 5 4 3 2 1
    vector<int> top(gain.begin(), gain.begin() + g); // pehle g alag vector me

    long long poora = accumulate(gain.begin(), gain.begin() + g, 0LL);        // 5 + 4 + 3 = 12
    long long bacha = accumulate(gain.begin(), gain.begin() + days % g, 0LL); // 7 % 3 = 1 -> 5
    return poora * (days / g) + bacha; // 12 * 2 + 5 = 29
}
```

</details>

Milte-julte (mann ho to): LC-621 Task Scheduler (wahan bhi same kaam ke beech k ka gap)
