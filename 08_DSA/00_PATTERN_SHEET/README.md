# SAWAAL SAAMNE HAI

**1. Theek se padho, 3-4 baar.** Aakhri line: lautana kya hai?

**2. n kitna?**

| n | Kitna chalega |
|---|---|
| 20 | saare raaste |
| 1000 | n * n |
| 1 lakh | n log n ya n |

**EK VALUE kitni badi?** `dist`, `sum`, `dp` banane se PEHLE dekho.

```
sabse bada jod = value * n               int sirf 2 * 10^9 tak

value 1000,   n 1000   ->   10^6         int,         dist me 1e9
value 10^9,   n 200    ->   2 * 10^11    long long,   dist me LLONG_MAX   (wt aur pq bhi long long)
```

**3. Pattern dikha?** Lagao.

> [!IMPORTANT]
> $\color{orange}{\Large\textbf{4. PATTERN NAHI DIKHA? ARRAY LIKHO}}$
>
> ```
> example ka jawab uthao
> kaun aaya, kaun NAHI aaya?          10 30 40 aaye,  20 50 nahi
> sort karke dekho kahan baithe       10 [20] 30 40 [50]
> doosre example pe milao             ek me ittefaq bhi ho sakta hai
> ```

> [!CAUTION]
> $\color{red}{\Large\textbf{5. CODE PHATA? SABSE BADA INDEX DEKHO}}$
>
> ```
> size 5   ->   index 0 1 2 3 4          index 5 chhua = phata
> size = sabse bada index + 1
>
> arr[i + 1]                             loop n - 1 se pehle ruke
> arr[i - 1]                             i = 0 pe phatega
> node 1 se n                            size n + 1
> row aur col ek hi array me             size = maxRow + maxCol + 2
> st.top(), q.front()                    pehle empty dekho
> ```
>
> Shak ho to size thoda bada le lo (`n + 5`), khaali dabba nuksaan nahi karta. Bas ginti wala loop asli n tak hi.

**6. Test fail?** Sabse chhota input dekho: n = 1, 2, 3.

> [!TIP]
> $\color{lightgreen}{\Large\textbf{7. ROZ KI 5 TRICKS}}$
>
> ```
> BOUND           [2, 4, 4, 7, 9]
>                 lower_bound(4) = 1     2 | 4 4 7 9     pehla >= 4
>                 upper_bound(4) = 3     2 4 4 | 7 9     pehla >  4
>                 4 se chhote = lower ka index = 1       4 se bade = n - upper ka index = 5 - 3 = 2
>
> BS KA LOOP      high = mid             while (low < high)
>                 high = mid - 1         while (low <= high)
>
> BRUTE KA j      jodi  (do alag log)    j = i + 1
>                 tukda (subarray)       j = i            akela number bhi tukda hai
>
> GOL GHOOMNA     a se z                 (x + 26) % 26    C++ me -2 % 26 = -2, isliye pehle + 26
>                 ghadi (minute)         (x + 1440) % 1440
>
> SUBARRAY SUM    sab positive           sliding window
>                 negative bhi           prefix + map
> ```

---

**SHEET:** [00 Sorting](00_SORTING.md) · [01 Two Pointer](01_TWO_POINTER.md) · [02 Sliding Window](02_SLIDING_WINDOW.md) · [03 Hashing](03_HASHING.md) · [04 Prefix Sum](04_PREFIX_SUM.md) · [05 Matrix](05_MATRIX.md) · [06 Stack](06_STACK.md) · [07 Binary Search](07_BINARY_SEARCH.md) · [08 Linked List](08_LINKED_LIST.md) · [09 Design](09_DESIGN.md) · [10 Kadane](10_KADANE.md) · [11 Bit](11_BIT_MANIPULATION.md) · [12 Trees](12_TREES.md) · [13 Graphs](13_GRAPHS.md) · [14 Heap](14_HEAP.md) · [15 Intervals](15_INTERVALS.md) · [16 Backtracking](16_BACKTRACKING.md) · [17 DP](17_DP.md) · [18 Greedy](18_GREEDY.md)

Aur chahiye: [BRUTE](00_SHURUAAT/02_BRUTE.md) · [TRICKS](00_SHURUAAT/03_TRICKS.md) · [OA SYNTAX](00_SHURUAAT/04_JAVA_SYNTAX_OA.md) · [Lambi wali](00_SHURUAAT/01_SHURU.md)
