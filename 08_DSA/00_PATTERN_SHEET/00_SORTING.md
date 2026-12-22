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
>
> **KAB CYCLIC SORT:** array me 1 se n tak ke number, swap se sort karna ho ya swap GINNE hon. Har number ki kursi = `number - 1`. Time O(n). (Shift phir Swap = isi pe, isi file me.)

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
>     int n1 = mid - l + 1;                          (L ka size)
>     int n2 = r - mid;                              (R ka size)
>     vector<int> L(n1), R(n2);
>
>     int k = l;                                     (dono for = sirf COPY, jodna nahi)
>     for (int i = 0; i < n1; i++) {
>         L[i] = nums[k];
>         k++;
>     }
>     for (int i = 0; i < n2; i++) {
>         R[i] = nums[k];
>         k++;
>     }
>
>     int i = 0, j = 0;
>     k = l;                                         (dobara l se, 0 se nahi)
>     while (i < n1 && j < n2) {                     (1: dono me bache, ab JODO)
>         if (L[i] <= R[j]) {                        (barabar ho to left pehle)
>             nums[k] = L[i];
>             i++;
>         }
>         else {
>             nums[k] = R[j];
>             j++;
>         }
>         k++;
>     }
>     while (i < n1) {                               (2: sirf L me bache)
>         nums[k] = L[i];
>         i++;
>         k++;
>     }
>     while (j < n2) {                               (3: sirf R me bache)
>         nums[k] = R[j];
>         j++;
>         k++;
>     }
>
>
> Count Inversions (GFG)                             <- upar wala, bas
>
> long long merge(nums, l, mid, r)                   (void ki jagah long long)
>     long long invCount = 0;
>     pehle while ka else:
>         invCount += n1 - i;                        (R[j] chhota nikla, gino)
>         nums[k] = R[j];
>         j++;
>     ant me:
>         return invCount;
>
> long long mergeSort(nums, l, r)
>     long long invCount = 0;
>     if (l >= r)
>         return invCount;
>     int mid = l + (r - l) / 2;
>     invCount += mergeSort(nums, l, mid);           (left ki ginti)
>     invCount += mergeSort(nums, mid + 1, r);       (right ki ginti)
>     invCount += merge(nums, l, mid, r);            (merge ki ginti)
>     return invCount;
> ```
>
> **Copy pe likh:** tera [3, 2, 1, 5].
>
> - Kahan tak toda?
> - Kaise joda?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Ek-ek number tak toda.
> - Aise joda:
>
> ```
> [3] + [2]          ->  [2, 3]
> [1] + [5]          ->  [1, 5]
> [2, 3] + [1, 5]    ->  [1, 2, 3, 5]
> ```
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Merge Sort, GFG / LC-912):** left hissa `mergeSort(nums, l, mid - 1)` likha tha
>
> **Raasta:** [3, 2, 1, 5], l = 0, mid = 1, r = 3. `mid - 1` se ye hisse bane:
>
> ```
> left     index 0..0     [3]
> right    index 2..3     [1, 5]
> ```
>
> - Ungli rakh: index 1 wala 2 kis hisse me gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kisi me nahi gaya. Wo sort hua hi nahi, isliye [1, 3, 2, 5] aaya (galat).
> - Sahi: `mergeSort(nums, l, mid)`. mid left hisse ka hi hai.
>
> </details>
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
> **════ AB NEECHE SIRF COUNT INVERSIONS KE LIYE (Merge Sort yahin khatam) ════**
>
> Ulti jodi = bada number PEHLE, chhota BAAD me. Merge karte waqt hi gin lete hain.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Count Inversions, GFG):** `n1 - i` ki jagah pehle `mid - l + 1`, phir `mid - i + 1` socha tha
>
> **COUNT INVERSIONS: `n1 - i` kahan se aaya?** test case: nums = [1, 4, 6, 2, 5], bada merge
> ```
> L = [1, 4, 6]        n1 = 3  (L me kitne)
> R = [2, 5]
> i = 1                4 pe khade
> j = 0                2 pe khade
>
> 4 > 2                ulti jodi (4, 2)
> 6 > 2                ulti jodi (6, 2)     L sorted hai, 4 ke AAGE wala 6 bhi 2 se bada
>
> ek jhatke me 2 jodi mili
> i se L ke end tak kitne bache  =  n1 - i  =  3 - 1  =  2
> ```
>
> - `mid - l + 1` kyun galat: ye 3 hai, yaani poora L. Usme 1 bhi gin liya, jo pehle hi nikal chuka.
> - `mid - i + 1` kyun galat: `mid` nums ka index hai, `i` L ka index. Dono ko aapas me mat ghatao.
>
> **COUNT INVERSIONS ka jaal: barabar number.** test case: nums = [2, 2, 2]   (sahi jawab: 0)
> ```
> barabar aane pe R wala pehle daala (else me gaya):
> [2]    + [2]   ->  1 gina
> [2, 2] + [2]   ->  2 gine
> kul 3   (GALAT)
> ```
>
> - Barabar aaye to pehle kaun jaayega, L wala ya R wala?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - L wala: `if (L[i] <= R[j])`.
> - Barabar pe else me gaye hi nahi, to ginti bhi nahi hui.
>
> </details>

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
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> (22-Dec, REDO_1, 10/10)
> - **Galti:** `mergeSort(nums, l, mid - 1)`. -> **Sahi:** `mergeSort(nums, l, mid)`. **Kyun:** left hissa `l` se `mid` tak hai, mid USI me hai (isliye `n1 = mid - l + 1`). `mid - 1` binary search ki aadat hai: wahan mid dekh liya, to use chhod dete. Yahan mid ko abhi sort karna baaki hai.
> ```
> test case: nums = [3, 2, 1, 5],  mid = 1
> left bheja 0..0  ->  sirf [3]. index 1 wala 2 kisi hisse me gaya hi nahi
> merge ne [3, 2] ko sorted maan liya  ->  [1, 3, 2, 5]   galat
> ```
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
> i = 1, j = 0
> L[1] = 4 > R[0] = 2   ->   ginti = n1 - i = 3 - 1 = 2   (4 aur 6)
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code. Nahi -> neeche CODE me har line ke saath isi tasveer ke number.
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
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> (20-Dec, pehli baar, 15/15) teen kadam me pahuncha:
> 1. **`mid - l + 1`:** ye to L ka POORA size hai (= `n1`). Isme se jo nikal chuke, wo ghatana tha; poora size jawab nahi.
> 2. **`mid - i + 1`, phir `mid - i`:** `mid` to `nums` ka index hai, har merge me badalta (kabhi idhar, kabhi udhar); `i` L ka index hai, 0 se shuru. Dono ka lena-dena nahi.
> 3. **`n1 - i` (sahi):** L ka size `n1`, i tak nikal chuke, bache = `n1 - i` (i = 1, n1 = 3 -> 2). Ye aate hi apne aap baith gaya. Striver ki video ka code alag dhaancha (ek temp array, `left` / `right` pointer, `mid - left + 1`); tera L / R copy wala, isliye `n1 - i`.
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

<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: CYCLIC SORT  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Cyclic Sort -> Shift phir Swap (PayPal OA).** Array me 1 se n tak ke number. Har number ki apni kursi = `number - 1` (index 0 se). Jab tak kursi pe sahi number na aaye, use uski kursi se swap karo.
>
> Dhaancha (tera hi code):
> ```
> Cyclic Sort
>
> int cyclicSort(vector<int> &arr)
>     int swaps = 0;
>     int i = 0;
>     while (i < arr.size()) {
>         if (i + 1 != arr[i]) {                     (kursi pe galat banda)
>             int index = arr[i] - 1;                (uski apni kursi)
>             swap(arr[i], arr[index]);              (wahan bhej)
>             swaps++;
>         }
>         else
>             i++;                                   (sahi banda baitha, tabhi aage)
>     }
>     return swaps;
>
>
> Shift phir Swap (PayPal OA)                        <- upar wala, bas
>
> int cyclicSort(vector<int> arr)                    (& nahi: copy pe gino)
>     ... upar wala hi ...
>
> int countMinimumOperations(vector<int> arr)
>     int mini = INT_MAX;
>     int shift = 0;
>     for (int i = 0; i < arr.size(); i++) {         (shift 0 se n - 1 tak)
>         mini = min(mini, shift + cyclicSort(arr)); (pehle gino)
>         arr.push_back(arr[0]);                     (phir shift)
>         arr.erase(arr.begin());
>         shift++;
>     }
>     return mini;
> ```
>
> **Copy pe likh:** tera [5, 3, 1, 2, 4]. Kitne swap?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> shuru                                         [5, 3, 1, 2, 4]
> i = 0    5 galat  ->  index 4 pe bheja        [4, 3, 1, 2, 5]
> i = 0    4 galat  ->  index 3 pe bheja        [2, 3, 1, 4, 5]
> i = 0    2 galat  ->  index 1 pe bheja        [3, 2, 1, 4, 5]
> i = 0    3 galat  ->  index 2 pe bheja        [1, 2, 3, 4, 5]
> i = 0    1 sahi   ->  ab i++, aage sab sahi
> ```
>
> Kul 4 swap.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Cyclic Sort ka jaal: har baar `i++` kar diya, swap hua tab bhi.** test case: arr = [5, 3, 1, 2, 4]
> ```
> i = 0   5 galat  ->  kursi 4 pe bheja     [4, 3, 1, 2, 5]
> i = 1   3 galat  ->  kursi 2 pe bheja     [4, 1, 3, 2, 5]
> i = 2   3 sahi
> i = 3   2 galat  ->  kursi 1 pe bheja     [4, 2, 3, 1, 5]
> i = 4   5 sahi
> khatam  ->  [4, 2, 3, 1, 5]   (GALAT)
> ```
>
> - i = 0 pe 5 gaya to 4 aaya. Us 4 ko kisi ne dekha?
> - i = 0 se kab hatna tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi dekha, `i` aage nikal gaya. Swap ke baad `i` wahin khada raho.
> - Jab index 0 pe 1 aa jaaye. `i++` sirf else me, jab `arr[i] == i + 1`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Shift phir Swap, PayPal OA):** loop me pehle shift kiya, phir gina
>
> **Raasta:** arr = [1, 2, 3, 4, 5]   (sahi jawab: 0).
>
> ```
> shift 1    [2, 3, 4, 5, 1]    swap 4    kul 1 + 4 = 5
> shift 2    [3, 4, 5, 1, 2]    swap 4    kul 2 + 4 = 6
> shift 3    [4, 5, 1, 2, 3]    swap 4    kul 3 + 4 = 7
> shift 4    [5, 1, 2, 3, 4]    swap 4    kul 4 + 4 = 8
> shift 5    [1, 2, 3, 4, 5]    swap 0    kul 5 + 0 = 5
> jawab 5   (GALAT)
> ```
>
> - Shift 0 wala array gina kab?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kabhi nahi gina, pehla hi kaam shift tha.
> - Pehle gino, phir shift. Tabhi shift 0 wala jawab (0) bhi gina jaata.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Shift phir Swap, PayPal OA):** `cyclicSort(vector<int> &arr)` ko asli array de diya
>
> **Raasta:** arr = [3, 4, 5, 1, 2]   (sahi jawab: 3). Shift 0 pe swap gin liye, ab arr khol ke dekh.
>
> - arr abhi bhi [3, 4, 5, 1, 2] hai, ya sort ho gaya?
> - Agla shift kis array pe hoga?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sort ho gaya, arr [1, 2, 3, 4, 5] ban gaya.
> - Usi sorted array pe. Asli array kho gaya, jawab 4 aaya (galat).
> - `&` hatao, copy do: `cyclicSort(vector<int> arr)`.
>
> </details>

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
> **▸ COPY PE LIKH**
>
> ```
> index :  0  1  2  3  4
> arr   :  5  3  1  2  4        kursi = number - 1
> ```
>
> **▸ CODE KI TARAH CHAL** (i = 0 pe hi khade raho jab tak 1 na aaye)
>
> ```
> i = 0:  5 != 1  ->  5 ki kursi = 4  ->  [4, 3, 1, 2, 5]   swap 1
> i = 0:  4 != 1  ->  4 ki kursi = 3  ->  [2, 3, 1, 4, 5]   swap 2
> i = 0:  2 != 1  ->  2 ki kursi = 1  ->  [3, 2, 1, 4, 5]   swap 3
> i = 0:  3 != 1  ->  3 ki kursi = 2  ->  [1, 2, 3, 4, 5]   swap 4
> i = 0:  1 == 1  ->  i++ ... baaki sab sahi
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code. Nahi -> ye do sawaal copy pe: (1) 0 pe kaun hona chahiye? (2) jo baitha hai uski kursi kaunsi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`arr[i] - 1` kyun:** ginti 0 se, isliye number 1 ki kursi index 0, 5 ki kursi index 4.
> - **swap ke baad `i` kyun nahi badha:** swap se `i` pe NAYA banda aaya (5 gaya, 4 aaya). Wo bhi galat ho sakta, isliye wahin khade raho. `i++` sirf jab sahi banda baith jaaye.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> (20-Dec, pehli baar, video bina, copy se, 10/10)
> - **Galti:** "for loop chalao, compare, swap, `i` badhta jaayega." -> **Sahi:** swap ke baad `i` WAHIN, `while` + `else i++`. **Kyun:** [5, 3, 1, 2, 4] me pehle swap ke baad 0 pe 4 aaya, `i` badh jaata to 4 kabhi apni kursi nahi pahunchta.
>
> </details>

**CODE** (tera, 20-Dec, 10/10; comment me upar ki tasveer ke number)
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
> **▸ COPY PE LIKH** (tera [3, 4, 5, 1, 2])
>
> ```
> shift   array              cyclic sort swap   kul = shift + swap
>   0     [3, 4, 5, 1, 2]           4                 4
>   1     [4, 5, 1, 2, 3]           4                 5
>   2     [5, 1, 2, 3, 4]           4                 6
>   3     [1, 2, 3, 4, 5]           0                 3   <- sabse kam
>   4     [2, 3, 4, 5, 1]           4                 8
>   5     [3, 4, 5, 1, 2]   = wapas shuru wala, isliye 0 se n - 1 tak bas
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code. Nahi -> ye do sawaal copy pe: (1) jawab kin do cheezon ka jod? (2) 5 shift ke baad array kya bana?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Jawab:** `shift + cyclic sort ke swap`, har shift pe, sabse chhota.
> - **Shift kaise:** har baar `arr[0]` peeche, aage se hatao (`push_back` + `erase`). `arr[i]` NAHI.
> - **0 se n - 1 kyun:** n shift ke baad array wapas wahi.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> (20-Dec, pehli baar, 12/12; 17-Dec PayPal OA me nahi bana tha)
> - **Galti:** shift me `arr.push_back(arr[i])`. -> **Sahi:** hamesha `arr[0]`. **Kyun:** [4, 5, 1, 2, 3] pe i = 1 se 5 peeche jaata, ye left shift nahi.
> - **Galti:** `mini` me sirf swap. -> **Sahi:** `shift + swap`. **Kyun:** [4, 1, 2, 3] pe 1 shift + 0 swap = 1, shift bhi ek operation.
> - **Galti:** loop me pehle shift, phir gino. -> **Sahi:** pehle gino, phir shift. **Kyun (Arpan):** array pehle se sorted ho to swap 0, shift ki zaroorat hi nahi, minimum 0. Pehle hi shift kar diya to array bigaad diya, aur sorted wala jawab (0) kabhi gina hi nahi gaya. Uske baad kitna bhi shift karo, wo 0 wapas nahi aata.
> - **Galti:** `cyclicSort(vector<int> &arr)`, asli array diya. -> **Sahi:** copy do (`&` hatao). **Kyun:** pehle round me hi arr khud sort ho gaya, aage ke shift sorted array ko ghuma rahe the.
>
> </details>

**CODE** (tera, 20-Dec, 12/12; comment me upar ki tasveer ke number)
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

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: CYCLIC SORT  ────────────</b></p>
