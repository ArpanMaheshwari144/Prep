## PATTERN 11 — BIT MANIPULATION (XOR)


> [!IMPORTANT]
> **BROAD IDEA:** XOR: a^a=0 (pair cancel), a^0=a (single bacha). pairs khud gayab, extra memory nahi.

**★ MILTE-JULTE** (sorted / 1..n / dohra): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE D dekh, XOR lagane se PEHLE.

---

#### ── AKELA SAWAAL (koi parivaar nahi): XOR-cancel (pair khud kat, akela / missing bacha = ans; Missing-Number bhi; Single-Number-II ALAG: wahan baaki 3 baar aate, XOR se nahi katte -> har bit ki ginti % 3) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: XOR. Jodi khud kat jaati, akela bachta.**
> Khaas lines, Single Number (LC-136):
> ```
> int XORR = nums[0];
> XORR ^= nums[i];                                   (a ^ a = 0,   a ^ 0 = a)
> ```
> Copy pe likh: `[4, 1, 2, 1, 2]`. Ek-ek karke XOR kar, beech me 1 aur 2 kahan gaye?

> [!IMPORTANT]
> **KAB:** har number 2 baar, ek akela · extra memory nahi

### ▸ SINGLE NUMBER (LC-136)

**SAWAAL**

Array me har number do baar aata hai, sirf ek number ek baar.
Wo number lautao.
O(n) time aur O(1) extra jagah me.

**Example 1**
```
Input:  nums = [4,1,2,1,2]
Output: 4
Kyun:   1 do baar, 2 do baar, 4 sirf ek baar. Isliye 4.
```

**Example 2**
```
Input:  nums = [2,2,1]
Output: 1
Kyun:   2 do baar aaya, 1 akela. Isliye 1.
```

**Example 3**
```
Input:  nums = [1]
Output: 1
Kyun:   ek hi number hai, wahi akela.
```

**Example 4**
```
Input:  nums = [7,3,5,3,7]
Output: 5
Kyun:   7 do baar (index 0 aur 4), 3 do baar (index 1 aur 3), 5 sirf ek baar. Isliye 5.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1  2
> nums :  2  2  1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1. 2 do baar, 1 akela.
> ```
>
> **MATHS (pattern nahi, pehle se pata):** `a ^ a = 0` aur `a ^ 0 = a`.
> 5 ^ 5 -> 101 ^ 101 = 000 = 0 · 5 ^ 0 -> 101 ^ 000 = 101 = 5.
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> XORR = nums[0] = 2
> i 1    2 ^ 2 = 0        jodi kat gayi
> i 2    0 ^ 1 = ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. i 2 pe 0 ^ 1 kitna? Aakhir me jo bacha wo kaun hai, aur map kyun nahi laga?
> 2. XORR nums[0] (2) se shuru kiya aur loop bhi index 0 se chalaya, to 2 kitni baar mila, aakhir me kya bacha? Loop kahan se chalna chahiye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ek variable me sab ka XOR:** jodi khud kat jaati (2 ^ 2 = 0), akela bachta (0 ^ 1 = 1). O(n), O(1).
> - **`XORR = nums[0]` to loop `i = 1` se.** Loop 0 se chalaya to 2 teen baar mila: 2 ^ 2 ^ 2 ^ 1 = 3, galat.
>
> </details>
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `XORR = nums[0]` aur loop `i = 0` se (nums[0] khud kat jaata)
>
> </details>

**CODE**
```cpp
int singleNumber(vector<int> &nums) {       // sab 2 baar, ek 1 baar -> sab XOR = wahi ek
    int XORR = nums[0];                     // nums[0] se shuru, isliye loop 1 se
    for (int i = 1; i < nums.size(); i++)
        XORR ^= nums[i];                    // ★ a^a = 0 pair kat jaata, a^0 = a
    return XORR;                            // O(n), O(1), koi map nahi
}
```

**Milte-julte (mann ho to):** LC-268 Missing Number · LC-389 Find the Difference



<br>

<p align="center">████████████████</p>

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): COUNTING BITS, i ke 1 = i / 2 ke 1 (+1 agar odd) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: i ko 2 se bhaag do (binary me aakhri bit hata do). Bache hisse ke 1 pehle se pata hain. Odd ho to hata hua bit 1 tha, +1.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines, Counting Bits (LC-338):
> ```
> if (i % 2 != 0)
>     ans[i] = ans[i / 2] + 1;                       (odd: aakhri bit 1 tha)
> else
>     ans[i] = ans[i / 2];                           (even: aakhri bit 0 tha)
> ```

### ▸ COUNTING BITS (LC-338)

**SAWAAL**

Ek number n diya hai.
0 se n tak har number i ke liye ginno ki i ke binary roop me kitne 1 hain.
n + 1 lambai ka array lautao.

> [!TIP]
> **Arpan bhai, RUK. Ye TRICK wala sawaal hai.**
>
> Interview me ise khud banane nahi baithna, ye trick yaad honi chahiye:
> **`ans[i] = ans[i / 2]`, aur i odd ho to `+ 1`.**
> Kyun: i / 2 = i ke binary ka aakhri bit hata do (110 -> 11). Baaki bits wahi, unke 1 pehle hi gin chuke.

**Example 1**
```
Input:  n = 2
Output: [0,1,1]
Kyun:   0 = 0 (koi 1 nahi), 1 = 1 (ek), 2 = 10 (ek).
```

**Example 2**
```
Input:  n = 5
Output: [0,1,1,2,1,2]
Kyun:   0 = 0, 1 = 1, 2 = 10, 3 = 11, 4 = 100, 5 = 101.
        1 gino: 0, 1, 1, 2, 1, 2.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (video wala board: har number ka binary, aur kitne 1)
>
> ```
> 1 - 1        6 - 110    -> 2
> 2 - 10       7 - 111    -> 3
> 3 - 11       8 - 1000   -> 1
> 4 - 100      9 - 1001   -> 2
> 5 - 101     10 - 1010
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 6 = 110 aur 3 = 11    ->  6 ka binary = 3 ka binary + ek 0 peeche
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> 6  even   6 / 2 = 3    ans[3] = 2    ->  ans[6] = 2      (peeche 0 juda, 1 nahi badhe)
> 9  odd    9 / 2 = 4    ans[4] = 1    ->  ans[9] = ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 9 = 1001 aur 4 = 100. 9 ka binary 4 ke binary se kaise bana? Peeche kya juda?
> 2. 10 = 1010. Kiska binary + kya peeche? ans[10] kitna?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **i / 2 = binary ka aakhri bit hata do.** Even: hata bit 0 tha, to `ans[i] = ans[i / 2]`. Odd: hata bit 1 tha, to `ans[i] = ans[i / 2] + 1`.
> - 9 = 4 (100) + peeche 1 -> ans[9] = 1 + 1 = 2. 10 = 5 (101) + peeche 0 -> ans[10] = ans[5] = 2.
> - **ans[0] = 0** se shuru; har i ke liye i / 2 chhota hai, uska jawab pehle ban chuka.
>
> </details>

**CODE**
```cpp
vector<int> countBits(int n)
{
    vector<int> ans(n + 1);

    if (n == 0)
    {
        return {0};
    }

    ans[0] = 0;
    for (int i = 0; i <= n; i++)
    {
        if (i % 2 != 0)
        {
            ans[i] = ans[i / 2] + 1;    // odd: aakhri bit 1 tha
        }
        else
        {
            ans[i] = ans[i / 2];        // even: aakhri bit 0 tha (i / 2 = aakhri bit hata do)
        }
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-191 Number of 1 Bits · LC-461 Hamming Distance

