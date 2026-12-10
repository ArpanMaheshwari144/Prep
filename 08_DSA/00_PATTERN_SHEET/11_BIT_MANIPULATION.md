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
> **MATHS (pattern nahi, pehle se pata):** `a ^ a = 0` aur `a ^ 0 = a`.
> 5 ^ 5 -> 101 ^ 101 = 000 = 0 · 5 ^ 0 -> 101 ^ 000 = 101 = 5.
>
> **COPY PE DRY RUN** · nums = [4,1,2,1,2] (sheet band, copy khol, pen utha)
> 1. XORR kis se shuru, aur loop kis index se, khud soch.
> 2. Har kadam ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | nums[i] | XORR (binary) | XORR
> --+---------+---------------+-----
>   |         |               |
>   |         |               |
>   |         |               |
> ```
>
> 3. XORR = nums[0] rakh ke loop `i = 0` se chalate to 4 kitni baar XOR hota, aakhir me kya bachta?
> 4. Loop khatam pe XORR kya bacha? Ab neeche code se mila.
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

