## PATTERN 11 — BIT MANIPULATION (XOR)


> [!IMPORTANT]
> **BROAD IDEA:** XOR: a^a=0 (pair cancel), a^0=a (single bacha). pairs khud gayab, extra memory nahi.

**★ MILTE-JULTE** (sorted / 1..n / dohra): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE D dekh, XOR lagane se PEHLE.

---

#### ── AKELA SAWAAL (koi parivaar nahi): XOR-cancel (pair khud kat, akela / missing bacha = ans; Missing-Number bhi; Single-Number-II ALAG: wahan baaki 3 baar aate, XOR se nahi katte -> har bit ki ginti % 3) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: XOR.**
> Saancha (tera hi code):
> ```
> single   int XORR = nums[0];   XORR ^= nums[i];   (a ^ a = 0, a ^ 0 = a)
> ```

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
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2  3  4
> nums :  4  1  2  1  2
> ```
>
> **Sawaal:** har number do baar aata, sirf ek number akela (ek baar). Wo akela dhoondho, bina map / extra jagah ke.
> Jawab 4 hona chahiye: 1 aur 2 do-do baar, 4 akela.
>
> **MATHS (pattern nahi, pehle se pata):** `a ^ a = 0` aur `a ^ 0 = a`.
> 5 ^ 5 -> 101 ^ 101 = 000 = 0 · 5 ^ 0 -> 101 ^ 000 = 101 = 5.
>
> **Chal, saath chalte hain.** Har index pe dekh, ye number pehle aaya tha ya nahi.
>
> **index 0, 1, 2:** 4, 1, 2. Teeno pehli baar dikhe.
>
> **index 3:** 1 phir aaya. 1 ^ 1 kitna?
>
> **index 4:** 2 phir aaya. 2 ^ 2 kitna? Jodiyan kat gayi, to akela kaun bacha?
>
> **Dekha?** Har index pe ek hi sawaal: ye number pehle aaya tha? Par map me likhna mana hai (extra jagah nahi).
> To ek hi variable me sab ko kaise milaoge ki jodi khud kat jaaye?
> Agar wo variable nums[0] (4) se shuru kiya aur loop bhi index 0 se chalaya, to 4 kitni baar mila, aakhir me kya bacha? nums[0] se shuru karna hai to loop kahan se?
>
> **Ab code likh, neeche wale code se mila.**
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

