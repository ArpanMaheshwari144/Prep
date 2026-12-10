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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [4,1,2,1,2] likh. a ^ a aur a ^ 0 kya dete, likh.
> 2. XORR ka dabba: kis se shuru, aur phir loop kis index se, ki har number theek ek baar XOR ho?
> 3. ek-ek karke XOR chala, har kadam ka XORR likh (jodi wale pe kaata laga).
> 4. aakhir me kya bacha? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `XORR = nums[0]` aur loop `i = 0` se
>   **Copy pe:** [1,2,2] pe XORR = nums[0] rakho aur loop i = 0 se chalao: 1 kitni baar XOR hua, aakhir me kya bacha? a ^ a kya deta? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `XORR = nums[0]` aur loop `i = 0` se  ->  **Sahi:** loop `i = 1` se  **Kyun:** `nums[0]` do baar XOR ho ke khud kat jaata.
>
> </details>

**CODE**
```cpp
int singleNumber(vector<int> &nums) {       // sab 2 baar, ek 1 baar -> sab XOR = wahi ek
    int XORR = nums[0];                     // nums[0] se shuru, isliye loop 1 se
    for (int i = 1; i < nums.size(); i++)
        XORR ^= nums[i];                    // ★ a^a = 0 pair kat jaata, a^0 = a
                                            //   e.g. [4,1,2,1,2]  (sahi jawab 4):
                                            //     shuru: XORR = nums[0] = 4
                                            //     i=1: 4 ^ 1 = 5 · i=2: 5 ^ 2 = 7 · i=3: 7 ^ 1 = 6 · i=4: 6 ^ 2 = 4
                                            //     1 ^ 1 = 0, 2 ^ 2 = 0 kat gaye -> 4 bacha
                                            //     XORR = nums[0] aur loop 0 se: 4 ^ 4 = 0 -> jawab 0 (GALAT)
    return XORR;                            // O(n), O(1), koi map nahi
}
```

**Milte-julte (mann ho to):** LC-268 Missing Number · LC-389 Find the Difference

