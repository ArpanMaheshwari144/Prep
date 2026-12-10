## PATTERN 11 — BIT MANIPULATION (XOR)


> [!IMPORTANT]
> **BROAD IDEA:** XOR: a^a=0 (pair cancel), a^0=a (single bacha). pairs khud gayab, extra memory nahi.

**★ MILTE-JULTE** (sorted / 1..n / dohra): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE D dekh, XOR lagane se PEHLE.

---

#### ── FAMILY: XOR-cancel (pair khud kat, akela / missing bacha = ans; Missing-Number bhi; Single-Number-II ALAG: wahan baaki 3 baar aate, XOR se nahi katte -> har bit ki ginti % 3) ──

> [!IMPORTANT]
> **KAB:** har number 2 baar, ek akela · extra memory nahi



████████████████████████████████

### ▸ SINGLE NUMBER (LC-136)

**SAWAAL** Array me har number do baar aata hai, sirf ek number ek baar. Wo number lautao. O(n) time aur O(1) extra jagah me.

- **e.g.** `[4,1,2,1,2] -> 4`
- **kyun:** 4^1^2^1^2: 1^1 = 0, 2^2 = 0, bacha 4
- **aur e.g.** `[2,2,1] -> 1` · `[1] -> 1` · `[7,3,5,3,7] -> 5`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana: `[4, 1, 2, 1, 2]`
>
> **1. Pehle sawaal dekh, kya maang raha hai:** har number do baar aata, sirf ek number akela (ek baar). Wo akela dhoondho, bina map / extra jagah ke.
> e.g. `[2, 2, 1]`: 2 do baar, 1 ek baar -> jawab 1.
>
> **MATHS (pattern nahi, pehle se pata):** `a ^ a = 0` aur `a ^ 0 = a`.
> 5 ^ 5 -> 101 ^ 101 = 000 = 0 · 5 ^ 0 -> 101 ^ 000 = 101 = 5.
>
> **2. Ek XORR variable, saare number usme XOR karte jao (jodi apne aap kat jaayegi). Kahan se shuru, wo step 3.** Ab loop chala, array pe aage badh. Har i pe:
> - XORR aur nums[i] binary me likh
> - XORR = XORR ^ nums[i]
>
> Har i ki ek line bhar:
>
> ```
> i (nums[i]) | XORR (binary) | XORR
> ------------+---------------+-----
>             |               |
>             |               |
> ```
>
> **3.** XORR = nums[0] (4) se shuru kiya aur loop bhi i = 0 se: 4 kitni baar XOR hua? Aakhir me kya bacha? nums[0] se shuru karna hai to loop kahan se?
>
> **4.** XORR likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `XORR = nums[0]` aur loop `i = 0` se (nums[0] khud kat jaata)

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

