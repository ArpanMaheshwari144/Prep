# PATTERN 11: BIT MANIPULATION

Yahan pattern nahi, trick hain. Do hi sawaal hain, dono ki ek-ek trick.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| har number 2 baar, ek akela | sabka XOR | Single Number |
| 0 se n tak har number me kitne 1 bit | `i / 2` ka jawab uthao, odd ho to + 1 | Counting Bits |

XOR NAHI: values 1 se n, ek number DOHRAYA hai = slow / fast (08 LINKED LIST ka Find Duplicate).
Number do se zyada baar bhi aa sakta hai, wahan XOR galat: [3, 3, 3, 3, 3] ka XOR 3, use 1 ^ 2 ^ 3 ^ 4 = 4 se milao to 7. Sahi 3.

---

## 1. SINGLE NUMBER ([LC-136](https://leetcode.com/problems/single-number/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number, har ek DO baar, sirf ek number EK baar · **SHART:** extra jagah nahi · **LAUTANA:** wo akela number

```
Input:  nums = [2, 2, 1]
Output: 1
```

**Pehchaan:** "sab do baar, ek akela" = XOR. Do niyam: `a ^ a = 0` (jodi kat gayi), `a ^ 0 = a` (akela bacha).
Map se bhi hota, par extra jagah mana hai.

**TEMPLATE**

```
int XORR = nums[0];
for (int i = 1; i < nums.size(); i++)        1 se: nums[0] pehle se XORR me rakha hai
    XORR ^= nums[i];
return XORR;
```

**Loop 1 se kyun, 0 se kyun nahi**

```
XORR = 2
i = 1 :  2 ^ 2 = 0          jodi kat gayi
i = 2 :  0 ^ 1 = 1          akela bacha.  return 1

loop 0 se chalate :  2 teen baar aata.  2 ^ 2 ^ 2 ^ 1 = 3,  galat
```

[CODE](../11_BIT_MANIPULATION/01_single_number.cpp)

---

## 2. COUNTING BITS ([LC-338](https://leetcode.com/problems/counting-bits/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ek number n · **LAUTANA:** naya array, length n + 1: 0 se n tak har number ke binary me KITNE 1

```
Input:  n = 5
Output: [0, 1, 1, 2, 1, 2]        (0, 1, 10, 11, 100, 101)
```

**Pehchaan:** har number ke bit alag se ginna zaroori nahi. `i / 2` = i ka aakhri bit kaat do.
`i / 2` chhota number hai, uska jawab pehle se bana rakha hai.

**TEMPLATE**

```
vector<int> ans(n + 1);                      0 se n tak = n + 1 number
ans[0] = 0;
for (int i = 0; i <= n; i++)
    if (i % 2 != 0)
        ans[i] = ans[i / 2] + 1;             odd: jo aakhri bit kata wo 1 tha, use wapas jodo
    else
        ans[i] = ans[i / 2];                 even: jo kata wo 0 tha, ginti wahi
return ans;
```

**`i / 2` hi kyun**

```
6 = 110       6 / 2 = 3 = 11        kata hua bit 0        3 me 2 the, 6 me bhi 2
7 = 111       7 / 2 = 3 = 11        kata hua bit 1        3 me 2 the, 7 me 2 + 1 = 3
10 = 1010     10 / 2 = 5 = 101      kata hua bit 0        5 me 2 the, 10 me bhi 2
```

[CODE](../11_BIT_MANIPULATION/02_counting_bits.cpp)
