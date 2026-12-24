## PATTERN 11 — BIT MANIPULATION (XOR)

> [!CAUTION]
> ## Arpan bhai, ye BIT hai. Yahan sab TRICK hai.
>
> **Aasaan shabdon me:** XOR: `a ^ a = 0` (jodi kat gayi), `a ^ 0 = a` (akela bacha). Counting bits: i by 2 ke paas jao.
>
> **Yaad hai?** Aaj (14-Dec) Counting Bits MIK ki video se kiya, 10/10. Tune kaha: "ye trick based sawaal hai, wahan baith ke banaunga nahi."

**Is file ke upar:** XOR ka niyam · milte-julte

<br>

---

<br>

> [!IMPORTANT]
> **BROAD IDEA:** XOR: a^a=0 (pair cancel), a^0=a (single bacha). pairs khud gayab, extra memory nahi.

<br>

---

<br>

**★ MILTE-JULTE** (sorted / 1..n / dohra): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE D dekh, XOR lagane se PEHLE.

---

#### ── AKELA SAWAAL (koi parivaar nahi): XOR-cancel (pair khud kat, akela / missing bacha = ans; Missing-Number bhi; Single-Number-II ALAG: wahan baaki 3 baar aate, XOR se nahi katte -> har bit ki ginti % 3) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: XOR. Jodi khud kat jaati, akela bachta.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `XORR = nums[0]` aur loop `i = 0` se (nums[0] khud kat jaata)
>
> - 11-Sep grill: "har element do baar, ek akela" pe slow / fast (Floyd) bola. Wo Find Duplicate ka hai (values 1..n, ek dohraya). Yahan jodi kat jaati hai = XOR. 12-Oct ulta bhi hua: find-duplicate jaise sawaal pe XOR bola, [3,3,3,3,3] pe toota.

> [!IMPORTANT]
> **KAB:** har number 2 baar, ek akela · extra memory nahi

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Single Number aur Find Duplicate dono taraf mix hue.**
>
> 1. Har number jodi me hai aur ek akela? Ya values 1..n hain aur ek dohraya hai?
> 2. Jodi kaatne wala operator kaunsa hai, aur slow / fast kab lagta hai?
>
> Jawab upar "TU YAHAN FISLA THA" wale dabbe me.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (`a ^ a = 0`, jodi kat jaati. `a ^ 0 = a`, akela bachta)
>
> ```
> nums = 2 2 1                       jawab 1
>
> int XORR = nums[0];                2
>
> for (int i = 1; i < nums.size(); i++)      1 se: nums[0] pehle se XORR me hai
>     XORR ^= nums[i];               2 ^ 2 = 0,   0 ^ 1 = 1
>
> return XORR;                       1
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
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
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> Khaas lines:
> ```
> Single Number (LC-136)
> int XORR = nums[0];
> for (int i = 1; i < nums.size(); i++)              (nums[0] pehle se XORR me hai)
>     XORR ^= nums[i];                               (a ^ a = 0,   a ^ 0 = a)
> return XORR;
> ```
> **Copy pe likh:** `[4, 1, 2, 1, 2]`. Ek-ek karke XOR kar.
>
> - Beech me 1 aur 2 kahan gaye?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> 4 ^ 1 = 5
> 5 ^ 2 = 7
> 7 ^ 1 = 6        doosra 1 aaya, 1 ki jodi kat gayi
> 6 ^ 2 = 4        doosra 2 aaya, 2 ki jodi kat gayi
> ```
>
> - Jodi me kat gaye, 4 bacha.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Single Number, LC-136), LOOP KA JAAL:** `XORR = nums[0]` rakha aur loop bhi `i = 0` se chalaya tha
>
> test case: nums = [2, 2, 1]   (sahi 1)
> ```
> XORR = 2
> i = 0    2 ^ 2 = 0
> i = 1    0 ^ 2 = 2
> i = 2    2 ^ 1 = 3   (GALAT)
> ```
>
> - 2 array me do hi baar tha. XOR me kitni baar aaya?
> - Loop `i = 1` se chalta to kya aata?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Teen baar. `nums[0]` pehle se XORR me tha, loop ne use phir liya.
> - 2 ^ 2 = 0, phir 0 ^ 1 = 1. Sahi.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Single Number, LC-136), PATTERN:** "har number do baar, ek akela" pe slow / fast bola tha
>
> **Raasta:** array pe ungli rakh ke dekh, dono me se kaunsa hai?
>
> - Sab jodi me hain aur ek AKELA?
> - Ya values 1..n hain aur ek DOHRAYA?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Ek AKELA = XOR (ye sawaal).
> - 1..n me ek DOHRAYA = slow / fast (Find the Duplicate, LC-287).
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int singleNumber(vector<int> &nums) {       // sab 2 baar, ek 1 baar -> sab XOR = wahi ek
    int XORR = nums[0];                     // nums[0] se shuru, isliye loop 1 se
                                            // ★ loop 0 se chalaya to [2, 2, 1] me 2 teen baar: 2 ^ 2 ^ 2 ^ 1 = 3, sahi 1
    for (int i = 1; i < nums.size(); i++)
        XORR ^= nums[i];                    // ★ a^a = 0 pair kat jaata, a^0 = a
    return XORR;                            // O(n), O(1), koi map nahi
}
```

</details>

**Milte-julte (mann ho to):** LC-268 Missing Number · LC-389 Find the Difference



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): COUNTING BITS, i ke 1 = i / 2 ke 1 (+1 agar odd) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: i / 2 ke PAAS jao. Uske jitne 1 the, even me wahi; odd me +1.** Yaad aa gaya to badhiya; nahi to neeche COPY + TEMPLATE dekh le.

### ▸ COUNTING BITS (LC-338)

**SAWAAL**

Ek number n diya hai.
0 se n tak har number i ke liye ginno ki i ke binary roop me kitne 1 hain.
n + 1 length ka array lautao.

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Ye TRICK wala sawaal hai.**
>
> Interview me ise khud banane nahi baithna, ye trick yaad honi chahiye:
> **i by 2 ke paas jao: even to same, odd to plus one.**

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
> **▸ COPY PE LIKH** (MIK ka board: 1 se 10 tak binary, aur har ek me kitne 1)
>
> ```
>  1 - 1     -> 1          6 - 110    -> 2
>  2 - 10    -> 1          7 - 111    -> 3
>  3 - 11    -> 2          8 - 1000   -> 1
>  4 - 100   -> 1          9 - 1001   -> 2
>  5 - 101   -> 2         10 - 1010   -> 2
> ```
>
> **▸ AANKH SE DEKH** (video jaisa)
>
> ```
>  4 ko pakdo:   4 me ek bit 1.    4 ka half 2,  2 ke paas jao  ->  2 me bhi ek.    same
>  6 ko pakdo:   6 me do bit 1.    6 by 2 = 3,   3 ke paas jao  ->  3 me bhi do.    same
> ```
>
> Half kyun? MIK ne wajah nahi batayi. Bola ye seedha observation hai (mathematical nature), aur board ke har number pe chala ke dikhaya: koi bhi number lo, sahi baithta hai.
>
> Tasveer: 2 se bhaag = binary ka AAKHRI bit kat gaya
>
> ```
> 6 = 1 1 0      6 / 2 = 3 = 1 1      kata hua bit 0   ->   3 me 2 the, 6 me bhi 2
> 7 = 1 1 1      7 / 2 = 3 = 1 1      kata hua bit 1   ->   3 me 2 the, 7 me 2 + 1 = 3
> ```
>
> **▸ COPY + TEMPLATE** (number upar wale board ke)
>
> ```
> vector<int> ans(n + 1);                  0 se n tak = n + 1 number
> ans[0] = 0;                              0 me koi 1 nahi
>
> for (int i = 0; i <= n; i++)
>
>     if (i % 2 != 0)                      7  ->  7 by 2 = 3,   3 ke paas gaye  ->  2.    plus one        ->  3
>         ans[i] = ans[i / 2] + 1;         9  ->  9 by 2 = 4,   4 ke paas gaye  ->  1.    usme ek jod do  ->  2
>
>     else
>         ans[i] = ans[i / 2];            10  -> 10 by 2 = 5,   5 ke paas gaye  ->  2.    10 ke bhi 2
>
> return ans;
> ```

<details><summary><b>CODE</b> (poora)</summary>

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
            ans[i] = ans[i / 2] + 1;    // odd: i / 2 ke paas jao, ek zyada
        }
        else
        {
            ans[i] = ans[i / 2];        // even: i / 2 ke paas jao, utne hi
        }
    }
    return ans;
}
```

</details>

**Milte-julte (mann ho to):** LC-191 Number of 1 Bits · LC-461 Hamming Distance

