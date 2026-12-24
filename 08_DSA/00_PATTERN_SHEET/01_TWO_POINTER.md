## PATTERN 1 — TWO POINTER

> [!CAUTION]
> ## Arpan bhai, ye TWO POINTER hai.
>
> **BROAD IDEA:** do pointer (dono taraf se, ya slow-fast) -> ek saath move karke O(n).
>
> **Aasaan shabdon me:** do ungli, ek saath chalao: dono edge se andar, ya ek tez ek dheere. Ek hi chakkar me kaam, O(n).
>
> **Yaad hai?** 10-Dec grill me 3 Sum pe "dono -1 door-door baithe hain" dekh ke tune khud bola: pehle SORT. Wahi is file ki pehli chaabi hai.

**Is file ke upar:** KAB · milte-julte

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** array SORTED hai aur do number ki jodi chahiye · ya array me IN-PLACE kuch hatana / aage karna hai

<br>

---

<br>

**★ MILTE-JULTE** (container / trapping / histogram): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE A dekh.



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: SLOW / FAST OVERWRITE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Move Zeroes (LC-283) -> Remove Duplicates from Sorted Array (LC-26) -> Remove Element (LC-27).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MOVE ZEROES (LC-283)

**SAWAAL**

Ek array diya hai. Saare 0 ko array ke end me bhejna hai,
aur baaki numbers jis order me the usi order me rehne chahiye.
Naya array nahi banana, isi array me badlaav karna hai (in-place).

**Example 1**
```
Input:  nums = [0,1,0,3,12]
Output: [1,3,12,0,0]
Kyun:   non-zero 1, 3, 12 usi order me aage aa gaye (1 pehle, phir 3, phir 12).
        dono 0 end me chale gaye.
```

**Example 2**
```
Input:  nums = [0]
Output: [0]
Kyun:   ek hi number hai, wahi 0. Kuch hilane ko nahi.
```

**Example 3**
```
Input:  nums = [4,0,5,0,0,6]
Output: [4,5,6,0,0,0]
Kyun:   non-zero 4, 5, 6 usi order me aage, teeno 0 end me.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (slow = agla non-zero kahan baithega, fast = har index padhta)
>
> ```
> index :  0   1   2   3   4
> nums  :  0   1   0   3   12              jawab 1 3 12 0 0
>
> int slow = 0,  fast = 0;                 dono 0 se
>
> while (fast < nums.size())
>
>     if (nums[fast] != 0)                 jaanch FAST pe
>         swap(nums[slow], nums[fast]);    fast 1 (1) gaya index 0 pe:   1  0  0  3  12
>         slow++;                          fast 3 (3) gaya index 1 pe:   1  3  0  0  12
>                                          pehle swap, jagah bhar gayi tabhi slow aage
>     fast++;                              if ke BAHAR, har baar
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> nums :  0   1   0   3   12
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> non-zero 1, 3, 12 usi order me aage, dono 0 peeche  ->  [1, 3, 12, 0, 0]
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> index 0   0    -> chhod
> index 1   1    -> non-zero, index 0 pe baitha     [1, 0, 0, 3, 12]
> index 2   0    -> chhod
> index 3   3    -> non-zero, ye kis index pe baithega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Ek ungli har index padh rahi hai. "Agla non-zero kis index pe baithega", ye kaun yaad rakhega, aur wo kab aage badhega?
> 2. Index 2 ke 0 pe padhne wali ungli aage badhi ya ruki? Wo har index pe badhti hai ya sirf non-zero pe?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **slow = agla non-zero kahan baithega, fast = har index padhta.** Dono 0 se.
> - **non-zero pe swap PEHLE, phir `slow++`:** jagah bhar gayi tabhi slow aage.
> - **`fast++` har baar, `if` ke BAHAR.**
>
> </details>
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> Dhaancha = Move Zeroes (tera hi code):
> ```
> int slow = 0, fast = 0;
> while (fast < nums.size()) {
>     if (nums[fast] != 0) {                         <- (A) shart
>         swap(nums[slow], nums[fast]);              <- (B) andar ka kaam
>         slow++;
>     }
>     fast++;                                        (har baar, if ke bahar)
> }
>                                                    <- (C) return (Move Zeroes me kuch nahi)
> ```
>
> Ab baaki do me sirf (A) / (B) / (C) me kya badla:
> ```
> Remove Duplicates from Sorted Array (LC-26)
>     (A)  if (nums[slow] != nums[fast]) {           (0 se nahi, slow wale se milao)
>     (B)      slow++;                               (pehle aage)
>              nums[slow] = nums[fast];              (phir likho)
>          }
>     (C)  return slow + 1;                          (kitne unique)
>
>
> Remove Element (LC-27)
>     (A)  if (nums[fast] != val) {
>     (B)      nums[slow] = nums[fast];              (pehle likho)
>              slow++;                               (phir aage: upar wale se ULTA)
>          }
>     (C)  return slow;                              (kitne bache)
> ```
>
> **JAAL 1: Remove Duplicates (LC-26) me order ulta kiya to?** test case: nums = [1, 1, 2]   (sahi: [1, 2], k = 2)
> ```
> pehle likha, phir slow++:
> fast = 0   1 vs 1   same, chhoda
> fast = 1   1 vs 1   same, chhoda
> fast = 2   1 vs 2   naya  ->  index 0 pe likha   [2, 1, 2]   slow = 1
> pehle do = [2, 1]   (GALAT, 1 ke upar hi likh diya)
> ```
>
> - fast = 2 pe slow kis number pe khada tha?
> - Naya 2 kahan likhna tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pichhle unique 1 pe. Seedha likha to wahi 1 mit gaya.
> - Pichhle unique ke AGLE cell pe: pehle `slow++`, phir `nums[slow] = nums[fast]`.
>
> </details>
>
> **JAAL 2: Remove Element (LC-27) me order ulta kiya to?** test case: nums = [3, 2, 2, 3], val = 3   (sahi: [2, 2], k = 2)
> ```
> pehle slow++, phir likha:
> fast = 0   3 = val   chhoda
> fast = 1   2 rakhna  ->  slow = 1, wahan likha   [3, 2, 2, 3]
> fast = 2   2 rakhna  ->  slow = 2, wahan likha   [3, 2, 2, 3]
> fast = 3   3 = val   chhoda
> pehle do = [3, 2]   (GALAT, index 0 pe 3 reh gaya)
> ```
>
> Remove Duplicates me index 0 ka pehla 1 apne aap pakka tha.
>
> - Yahan index 0 ka 3 rakhna hai kya?
> - To slow = 0 pe pehle likhoge ya pehle aage badhoge?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 nahi rakhna, isliye pehla 2 index 0 pe hi jaayega.
> - Pehle likho `nums[slow] = nums[fast]`, phir `slow++`.
>
> </details>
>
> **RETURN: `slow` ya `slow + 1`?** Upar ke dono test case sahi order se chala. Ant me slow wale cell pe ungli rakh.
>
> - Wahan rakha hua number hai, ya agli khaali jagah?
> - Index 0 se gin: kitne rakhe?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> Remove Duplicates    [1, 2, 2]       slow = 1    aakhri unique 2 pe khada
> Remove Element       [2, 2, 2, 3]    slow = 2    agli khaali jagah pe khada
> ```
>
> - Dono me index 0 aur 1 pe rakhe hain, yaani 2 number.
> - Remove Duplicates: slow = 1, chahiye 2, isliye `return slow + 1`.
> - Remove Element: slow = 2, chahiye 2, isliye `return slow`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: Move Zeroes (LC-283), nums = [0, 1, 0, 3, 12]</b> (slow kab khada, kab hila)</summary>
>
> ```
> KADAM 1    nums[fast] = 0   ->   kuch nahi, sirf fast++
>            pehle                             ab
>            0     1     0     3     12        0     1     0     3     12
>            ^                                 ^     ^
>            slow                              slow  fast
>            fast
>            slow 0 pe hi KHADA,  fast 0 se 1
>
> KADAM 2    nums[fast] = 1, non-zero   ->   swap(nums[0], nums[1]), phir slow++, fast++
>            pehle                             ab
>            0     1     0     3     12        1     0     0     3     12
>            ^     ^                                 ^     ^
>            slow  fast                              slow  fast
>            slow 0 se 1,  fast 1 se 2
>
> KADAM 3    nums[fast] = 0   ->   kuch nahi, sirf fast++
>            pehle                             ab
>            1     0     0     3     12        1     0     0     3     12
>                  ^     ^                           ^           ^
>                  slow  fast                        slow        fast
>            slow 1 pe hi KHADA,  fast 2 se 3
>
> KADAM 4    nums[fast] = 3, non-zero   ->   swap(nums[1], nums[3]), phir slow++, fast++
>            pehle                             ab
>            1     0     0     3     12        1     3     0     0     12
>                  ^           ^                           ^           ^
>                  slow        fast                        slow        fast
>            slow 1 se 2,  fast 3 se 4
>
> KADAM 5    nums[fast] = 12, non-zero   ->   swap(nums[2], nums[4]), phir slow++, fast++
>            pehle                             ab
>            1     3     0     0     12        1     3     12    0     0
>                        ^           ^                           ^
>                        slow        fast                        slow
>                                              (fast = 5, bahar)
>            slow 2 se 3,  fast 4 se 5
>
> nums = [1, 3, 12, 0, 0]
> ```
>
> `fast` har kadam hila. `slow` sirf tab hila jab non-zero mila.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
void moveZeroes(vector<int> &nums) {
    int slow = 0;                           // slow = agli jagah jahan non-zero rakhna hai
    int fast = 0;                           // fast = scan karta. ★ 0 se, slow ke saath (1 se NAHI)
    while (fast < nums.size()) {
        if (nums[fast] != 0) {              // ★ check FAST pe, != 0. fast = 1 se + nums[slow] == 0 pe check kiya to
                                            // ★ [0,1,0,3,12] pe [1, 0, 3, 12, 0] aaya: 1 aur 3 ke beech 0 reh gaya
            swap(nums[slow], nums[fast]);   // ★ swap PEHLE
            slow++;                         // ★ slow++ BAAD: non-zero apni jagah lag gaya tabhi aage
        }
        fast++;                             // fast++ har baar (if ke BAHAR)
    }
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal REMOVE DUPLICATES (LC-26) me. Yahi code copy kar, bas:
> ```
> nums[fast] != 0         ki jagah     nums[slow] != nums[fast]
> swap, phir slow++       ki jagah     slow++ PEHLE, phir nums[slow] = nums[fast]
> ant me                               return slow + 1;
> ```

**Milte-julte (mann ho to):** LC-2460 Apply Operations to an Array · LC-1089 Duplicate Zeros



<br>

<p align="center">████████████████</p>

<br>

### ▸ REMOVE DUPLICATES FROM SORTED ARRAY (LC-26)

**SAWAAL**

Ek SORTED array diya hai jisme kuch number dohraye gaye hain.
Har number sirf ek baar rakhna hai, isi array me (in-place).
Kitne unique number bache (k), wo lautao.
Array ke pehle k index pe wahi unique number hone chahiye.

**Example 1**
```
Input:  nums = [0,0,1,1,1,2,2,3,3,4]
Output: k = 5, [0,1,2,3,4,...]
Kyun:   alag numbers sirf 0, 1, 2, 3, 4 = 5.
        sorted hai, to dohra number hamesha bagal me hi hota hai.
        pehle 5 index pe 0,1,2,3,4; peeche kya bacha, farak nahi padta.
```

**Example 2**
```
Input:  nums = [1,1,2]
Output: k = 2, [1,2,...]
Kyun:   1 do baar tha, ek rakha. alag numbers 1, 2 = 2.
```

**Example 3**
```
Input:  nums = [1,2,3]
Output: k = 3, [1,2,3]
Kyun:   koi dohra hai hi nahi, teeno rehte hain.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MOVE ZEROES ka bhai.
- Move zeroes me fast ne 0 chhoda aur non-zero slow pe rakha. Yahan fast kise chhodega, aur "naya number" kis se milake pehchanoge?
- copy pe [1,1,2] chala: naya number mila tab slow kis cell pe khada hai, wahan likhne se kya mitega?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala MOVE ZEROES copy kar, slow ab PICHHLE UNIQUE pe khada
>
> ```
> index :  0   1   2
> nums  :  1   1   2                       jawab k = 2,  shuru me 1 2
>
> int slow = 0,  fast = 0;                 pehla number khud unique, slow usi pe
>
> while (fast < nums.size())
>
>     if (nums[slow] != nums[fast])        fast 1 (1): same, chhod.   fast 2 (2): naya
>         slow++;                          PEHLE aage, warna index 0 ka 1 mit jaata
>         nums[slow] = nums[fast];         2 gaya index 1 pe:   1  2  2
>
>     fast++;
>
> return slow + 1;                         slow index hai (1), ginti 2
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (tera pehla test)
>
> ```
> index :  0   1   2
> nums  :  1   1   2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> unique: 1, 2   ->  k = 2,  shuru ke do index [1, 2]
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> i = 0   aaya 1   pehla, apni jagah theek          rakhe: 1
> i = 1   aaya 1   pichhle unique jaisa ? haan      -> chhod
> i = 2   aaya 2   pichhle se alag ? haan           -> kis index pe baithega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Ek ungli padh rahi hai. "Pichhla unique kahan baitha" kaun pakde rakhega?
> 2. 2 ko index 0 pe likha to pehla 1 kahan gaya? Pehle likhoge ya pehle aage badhoge? Aur ant me ginti kya lautaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **do ungli:** `slow` = pichhle unique ka index, `fast` = padhne wali.
> - **naya mila to pehle `slow++`, phir likho:** Move Zeroes se ULTA. Pehle likhta to 1 mit jaata.
> - **`return slow + 1`:** slow index hai, ginti nahi.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int removeDuplicates(vector<int> &nums) {
    int slow = 0;                           // slow = last UNIQUE ka index; 0 se: pehla khud unique
    int fast = 0;
    while (fast < nums.size()) {
        if (nums[slow] != nums[fast]) {     // naya unique mila (compare nums[slow] se)
            slow++;                         // ★ slow++ PEHLE: duplicate slot pe (move zeroes se ULTA)
            nums[slow] = nums[fast];        // overwrite BAAD
        }
        fast++;                             // fast har baar
    }
    return slow + 1;                        // ★ unique count = slow + 1 (slow index hai)
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal REMOVE ELEMENT (LC-27) me ye nahi, MOVE ZEROES ka code copy kar, bas:
> ```
> nums[fast] != 0     ki jagah     nums[fast] != val
> swap                ki jagah     nums[slow] = nums[fast]
> ant me                           return slow;          (+ 1 nahi)
> ```

**Milte-julte (mann ho to):** LC-80 Remove Duplicates from Sorted Array II



<br>

<p align="center">████████████████</p>

<br>

### ▸ REMOVE ELEMENT (LC-27)

**SAWAAL**

Ek array aur ek number val diya hai.
Array me se val ke saare number hatane hain, isi array me (in-place).
Kitne number bache (k), wo lautao.
Pehle k index pe val nahi hona chahiye, unka order kuch bhi chalega.

**Example 1**
```
Input:  nums = [0,1,2,2,3,0,4,2], val = 2
Output: k = 5, {0,1,3,0,4}
Kyun:   8 number me teen 2 the, wo hate. baaki 0,1,3,0,4 = 5 bache.
        order kuch bhi ho, bas pehle 5 me koi 2 na ho.
```

**Example 2**
```
Input:  nums = [3,2,2,3], val = 3
Output: k = 2, {2,2}
Kyun:   dono 3 hate, do 2 bache.
```

**Example 3**
```
Input:  nums = [1], val = 1
Output: k = 0
Kyun:   ek hi number tha aur wahi val, hat gaya. kuch nahi bacha.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MOVE ZEROES aur REMOVE DUP ka bhai.
- Move zeroes me 0 chhoda, yahan val chhodna hai. Remove dup me slow kis cheez pe khada rehta tha, yahan kis pe khada rahega?
- copy pe [3,2,2,3], val = 3 chala: ant me slow ki value aur bache number ki ginti, dono likh ke milao.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = MOVE ZEROES copy kar, 0 ki jagah val
>
> ```
> index :  0   1   2   3
> nums  :  3   2   2   3,   val = 3        jawab k = 2,  shuru me 2 2
>
> int slow = 0,  fast = 0;
>
> while (fast < nums.size())
>
>     if (nums[fast] != val)
>         nums[slow] = nums[fast];         fast 1 (2) gaya index 0 pe:   2  2  2  3
>         slow++;                          pehle likho, phir aage (REMOVE DUP se ulta)
>
>     fast++;
>
> return slow;                             slow khud hi ginti hai: 2
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (val = 3, val wale index pe gola laga)
>
> ```
> index:  0  1  2  3
> nums :  3  2  2  3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3 hate, bache 2, 2   ->  k = 2,  shuru ke do index [2, 2]
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> index 0   3 = val   -> chhod
> index 1   2         -> rakhna hai, index 0 pe baitha     [2, 2, 2, 3]
> index 2   2         -> rakhna hai, ye kis index pe baithega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "Agla kahan baithega" kaun yaad rakhega?
> 2. REMOVE DUP jaisa pehle ungli aage karke likha to index 1 ka 2 kahan baithta, aur index 0 pe kya bacha reh jaata: wo val hai ya nahi? Ant me us ungli ki value aur rakhe gaye number ki ginti same hai ya ek kam?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **slow = agla rakhne wala kahan baithega, fast = har index padhta.** Dono 0 se.
> - **val nahi hai to pehle likho, phir `slow++`:** Move Zeroes jaisa, Remove Dup se ULTA.
> - **`return slow`:** slow khud hi ginti hai (k), `+ 1` nahi.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int removeElement(vector<int> &nums, int val) {
    int slow = 0, fast = 0;                 // slow = agli keep-jagah, fast scan
    while (fast < nums.size()) {
        if (nums[fast] != val) {
            nums[slow] = nums[fast];        // ★ write PEHLE
            slow++;                         // slow++ BAAD (move zeroes jaisa)
        }                                   // nums[fast] == val -> skip, sirf fast++
        fast++;
    }
    return slow;                            // slow = k, bache hue shuru ke k me
}
```

</details>

**Milte-julte (mann ho to):** LC-203 Remove Linked List Elements



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: SLOW / FAST OVERWRITE  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: LEFT / RIGHT COMPARE-CONVERGE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 4 sawaal EK HI PARIVAAR ke: Valid Palindrome (Simple) -> Valid Palindrome (LC-125) -> Valid Palindrome II (LC-680) -> Reverse Vowels of a String (LC-345).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ VALID PALINDROME (SIMPLE)

**SAWAAL**

Ek string di hai jisme sirf chhote character (lowercase) hain.
Batao ki ye aage se aur peeche se ek jaisi padhi jaati hai ya nahi (palindrome).
true ya false lautao.

**Example 1**
```
Input:  s = "racecar"
Output: true
Kyun:   aage se: r a c e c a r
        peeche se: r a c e c a r
        dono ek jaisi.
```

**Example 2**
```
Input:  s = "abca"
Output: false
Kyun:   pehla 'a' = aakhri 'a', par 'b' != 'c'.
        peeche se "acba" padhi jaati hai, "abca" nahi.
```

**Example 3**
```
Input:  s = "a"
Output: true
Kyun:   ek hi character, aage-peeche dono se "a".
```

**Example 4**
```
Input:  s = "ab"
Output: false
Kyun:   peeche se "ba" banta hai, "ab" nahi.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> index :  0   1   2   3   4   5   6
> s     :  r   a   c   e   c   a   r       jawab true
>
> int left = 0,  right = s.size() - 1;     aakhri index 6, size 7 nahi
>
> while (left <= right)
>
>     if (s[left] != s[right])             0 (r) 6 (r),  1 (a) 5 (a),  2 (c) 4 (c):  sab same
>         return false;                    ek bhi alag, wahin khatam
>
>     left++;
>     right--;
>
> return true;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> s :  r   a   c   e   c   a   r
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> aage se "racecar", peeche se bhi "racecar"  ->  true
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> left 0 (r)   right 6 (r)   same -> dono andar
> left 1 (a)   right 5 (a)   same -> dono andar
> left 2 (c)   right 4 (c)   same -> ab?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. right ko pehli baar index 6 pe rakha. s ki size 7 hai: size se kaise nikaala? Index 7 pe kya pada hai?
> 2. Beech ka 'e' akela bacha: loop kab ruke? Aur kahin character alag milta to aage dekhna zaroori tha?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **left = 0, right = `s.size() - 1`** (size nahi, aakhri index).
> - **alag mile -> turant `return false`.** Same -> `left++`, `right--`.
> - **koi mismatch nahi -> true.** Beech ka akela character khud se same, farak nahi.
>
> </details>
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> Dhaancha (chaaron me same, tera hi code): dono edges se andar aao, milao
> ```
> int left = 0, right = s.size() - 1;
> while (left <= right) {
>     if (s[left] != s[right])
>         return false;
>     left++;
>     right--;
> }
> return true;
> ```
>
> Ab har sawaal me sirf "kya badla":
> ```
> Valid Palindrome (Simple)
>     yahi dhaancha, kuch nahi badla
>
>
> Valid Palindrome (LC-125)                          <- upar wala, bas character / digit ke alawa sab chhodo
>     if (tolower(s[left]) == tolower(s[right])) {
>         left++;
>         right--;
>     }
>     else if (!isalnum(s[left]))
>         left++;
>     else if (!isalnum(s[right]))
>         right--;
>     else
>         return false;
>
>
> Valid Palindrome II (LC-680)                       <- upar wala, bas ek character hata sakte
>     if (s[left] != s[right])
>         return isPalindrome(s, left + 1, right)    (left wala hatao)
>             || isPalindrome(s, left, right - 1);   (right wala hatao)
>     left++, right-- aur ant me return true  waise hi
>     isPalindrome(s, left, right) = upar ka dhaancha hi, bas left / right bahar se aaye
>
>
> Reverse Vowels of a String (LC-345)                <- milao nahi, ADLA-BADLI
>     isVowel: a e i o u, aur bade A E I O U bhi
>     while (left < right) {
>         if (isVowel(s[left]) && isVowel(s[right])) {
>             swap(s[left], s[right]);
>             left++;
>             right--;
>         }
>         else if (!isVowel(s[left]))
>             left++;
>         else
>             right--;
>     }
>     return s;
> ```
>
> **Valid Palindrome II (LC-680) me DO raaste kyun, ek kyun nahi?** test case: s = "abcca"   (sahi jawab: true)
> ```
> sirf right wala hataane ka raasta rakha:
> left 0 (a)   right 4 (a)   same, dono andar
> left 1 (b)   right 3 (c)   alag  ->  right wala c hataya
> bacha "bc"   palindrome nahi  ->  false   (GALAT)
> ```
>
> - Ab left wala b hata ke dekh: kya bacha?
> - Pehle se pata tha kaunsa hatana hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - "cc" bacha, palindrome, true.
> - Pehle se pata nahi chalta. Isliye dono raaste `||` se.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: Valid Palindrome II (LC-680), s = "abcca"</b> (alag mile to left / right kahan se)</summary>
>
> ```
> KADAM 1    'a' vs 'a'   ->   same, dono andar
>            pehle                                  ab
>            a      b      c      c      a          a      b      c      c      a
>            ^                           ^                 ^             ^
>            left                        right             left          right
>            left 0 se 1,  right 4 se 3
>
> KADAM 2    'b' vs 'c'   ->   alag, ab ek hatao
>            a      b      c      c      a
>                   ^             ^
>                   left          right
>            pehle left wala hatao:  isPalindrome(s, left + 1, right) = isPalindrome(s, 2, 3)
>
> KADAM 3    helper ke andar, shuru left = 2, right = 3:  'c' vs 'c'   ->   same
>            pehle                                  ab
>            a      b      c      c      a          a      b      c      c      a
>                          ^      ^                               ^      ^
>                          left   right                           right  left
>            left 2 se 3,  right 3 se 2
>
> KADAM 4    left 3 > right 2, loop khatam   ->   helper ne true diya
>            || ka pehla hissa true, isliye right wala hata ke dekhna hi nahi pada
>
> jawab true
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool isPalindrome(string s) {               // sirf lowercase letters wala aasan version
    int left = 0;
    int right = s.size() - 1;               // ★ size() - 1 : aakhri index, size nahi
    while (left <= right) {
        if (s[left] != s[right])
            return false;                   // mismatch pe turant false
        left++;
        right--;
    }
    return true;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal VALID PALINDROME (FULL, LC-125) me. Yahi code copy kar, bas:
> ```
> milana            tolower(s[left]) == tolower(s[right])  ho to dono andar
> alag mile to      left letter / digit nahi: left++,   right nahi: right--,   dono hain phir bhi alag: false
> ```

**Milte-julte (mann ho to):** LC-9 Palindrome Number · LC-2108 Find First Palindromic String in the Array



<br>

<p align="center">████████████████</p>

<br>

### ▸ VALID PALINDROME (FULL, LC-125)

**SAWAAL**

Ek string di hai jisme kuch bhi ho sakta hai: space, comma, bade character, digit.
Sirf letter aur digit gino, aur bade-chhote character ko ek jaisa maano.
Inhe gin ke string palindrome banti hai ya nahi, true ya false lautao.

**Example 1**
```
Input:  s = "A man, a plan, a canal: Panama"
Output: true
Kyun:   space, comma, ':' hatao, sab chhota karo = "amanaplanacanalpanama".
        ye aage-peeche dono se same, palindrome.
```

**Example 2**
```
Input:  s = "race a car"
Output: false
Kyun:   space hatao = "raceacar". peeche se "racaecar".
        beech me 'e' aur 'a' ulte, palindrome nahi.
```

**Example 3**
```
Input:  s = " "
Output: true
Kyun:   space hatane ke baad kuch nahi bacha (khaali string).
        khaali string palindrome maani jaati hai.
```

**Example 4**
```
Input:  s = "0P"
Output: false
Kyun:   '0' digit hai, 'P' letter: dono gine jaate hain.
        chhota karke "0p", peeche se "p0". '0' != 'p', palindrome nahi.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar VALID PALINDROME (SIMPLE) ka bhai.
- Simple me har character gina aur mismatch pe seedha false. Yahan space, comma, bada character aaye to kya badlega?
- copy pe "Ab,a" chala: ',' pe ungli ka kya karoge, aur 'A' aur 'a' ko kaise milaoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SIMPLE copy kar, alag mile to pehle dekho letter hai bhi ya nahi
>
> ```
> s :  "A man, a plan, a canal: Panama"            jawab true
>
> while (left <= right)
>
>     if (tolower(s[left]) == tolower(s[right]))
>         left++;                                  left 0 (A), right 29 (a): chhota karke same
>         right--;
>
>     else if (!isalnum(s[left]))
>         left++;                                  left 1 (space), right 28 (m): sirf left hila
>
>     else if (!isalnum(s[right]))
>         right--;
>
>     else
>         return false;                            dono letter / digit hain, phir bhi alag
>
> return true;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> s :  "A man, a plan, a canal: Panama"
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> space, comma, ':' hata do, sab chhota karo  ->  "amanaplanacanalpanama"
> aage-peeche same  ->  true
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> left 0 ('A')   right 29 ('a')   'A' aur 'a' same maano -> dono andar
> left 1 (' ')   right 28 ('m')   ' ' letter hi nahi -> ?
> left 2 ('m')   right 28 ('m')   same -> dono andar
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Left 1 pe space hai. Yahan "alag hai, false" bol diya to jawab kya aata? Us ungli ka kya karoge?
> 2. 'A' aur 'a' ko seedha `==` se milaya to same nikle? Dono ko ek jaisa kaise karoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`tolower` dono pe, phir milao:** same -> dono andar.
> - **letter / digit nahi (`!isalnum`) -> sirf wahi ungli hile:** left ho to `left++`, right ho to `right--`.
> - **dono letter / digit, phir bhi alag -> tabhi false.**
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool isPalindrome(string s) {               // mixed char: sirf alnum ginna, case ignore (<cctype>)
    int left = 0;
    int right = s.size() - 1;               // aakhri index, size nahi
    while (left <= right) {
        if (tolower(s[left]) == tolower(s[right])) {   // ★ 1. match -> dono andar
            left++;
            right--;
        }
        else if (!isalnum(s[left]))         // ★ 2. left alnum nahi -> skip
            left++;
        else if (!isalnum(s[right]))        // 3. right alnum nahi -> skip
            right--;
        else
            return false;                   // 4. dono alnum PAR alag -> false
    }
    return true;                            // koi alnum na ho / khaali -> true
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal VALID PALINDROME II (LC-680) me ye nahi, VALID PALINDROME (SIMPLE) ka code copy kar, bas:
> ```
> return false     ki jagah     return isPalindrome(s, left + 1, right) || isPalindrome(s, left, right - 1);
>                               ek hatane ka mauka hai: left wala hatao ya right wala
> isPalindrome alag function: left aur right bahar se aate hain
> ```

**Milte-julte (mann ho to):** LC-917 Reverse Only Letters



<br>

<p align="center">████████████████</p>

<br>

### ▸ VALID PALINDROME II (LC-680)

**SAWAAL**

Ek string di hai.
Batao ki ye palindrome hai, ya zyada se zyada EK character hata ke palindrome ban sakti hai.
true ya false lautao.

**Example 1**
```
Input:  s = "abca"
Output: true
Kyun:   abca khud palindrome nahi ('b' != 'c').
        'c' hatao -> "aba", palindrome ban gayi. ek hi hataya, chalega.
```

**Example 2**
```
Input:  s = "abc"
Output: false
Kyun:   koi bhi ek hatao: "bc", "ac", "ab". teeno palindrome nahi.
```

**Example 3**
```
Input:  s = "aba"
Output: true
Kyun:   pehle se palindrome hai, kuch hatana hi nahi pada.
```

**Example 4**
```
Input:  s = "abcca"
Output: true
Kyun:   bahar ke 'a' = 'a'. andar 'b' != 'c'.
        'b' hatao -> "acca", palindrome. ek hi hataya, chalega.
```

**Example 5**
```
Input:  s = "abcda"
Output: false
Kyun:   bahar ke 'a' = 'a'. andar 'b' != 'd'.
        'b' hatao -> beech me "cd" bacha, palindrome nahi.
        'd' hatao -> beech me "bc" bacha, ye bhi nahi. ek se zyada hatana padega.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar VALID PALINDROME (SIMPLE) ka bhai.
- Simple me pehle mismatch pe seedha false. Yahan ek character hata sakte ho, to pehle mismatch pe kitne raaste khulte hain?
- copy pe "abcca" chala: pehla mismatch kis index pe, aur har raaste ka bacha hissa kya bana?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = SIMPLE hi copy kar, pehle mismatch pe false ki jagah DO RAASTE
>
> ```
> index :  0   1   2   3
> s     :  a   b   c   a                   jawab true   ("aba" ya "aca")
>
> while (left <= right)
>
>     if (s[left] != s[right])             1 (b), 2 (c) alag:  b hatao "c",  ya c hatao "b"
>         return isPalindrome(s, left + 1, right) || isPalindrome(s, left, right - 1);
>
>     left++;
>     right--;
>
> return true;                             mismatch aaya hi nahi
>
> isPalindrome(s, left, right) = SIMPLE wala, bas 0 aur size - 1 ki jagah left, right bahar se aate
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> s :  a   b   c   a
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 'c' hatao -> "aba"  (ya 'b' hatao -> "aca")  ->  true
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> left 0 (a)   right 3 (a)   same -> dono andar
> left 1 (b)   right 2 (c)   alag -> ek hata sakte ho. kaunsa?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 'b' (index 1) hataya to bacha hissa kis index se kis index tak? 'c' (index 2) hataya to? Dono likh.
> 2. Pehle se pata hai kaunsa hatana? Nahi to dono bache hisse palindrome hain ya nahi, ye kaun jaanchega? Upar wala SIMPLE kaam aa sakta?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **pehle mismatch tak sab SIMPLE jaisa.**
> - **mismatch pe do raaste:** `(left + 1, right)` ya `(left, right - 1)`; koi EK palindrome -> true (`||`).
> - **helper `isPalindrome(s, left, right)`** = SIMPLE wala, bas range ke saath.
> - mismatch aaya hi nahi -> pehle se palindrome -> true.
>
> </details>
>
> </details>
>
> <details><summary>Tera nikala, 14-Jul (khol)</summary>
>
> Pehle 2-pass wala ulajha code likha, phir khud bola: "mera code do baar palindrome check kar raha, left ka skip aur right ka skip". Wahi saaf version bana.
>
> `"abcdba"` pe Claude ka test galat tha (false likha), tune trace karke pakda: `c` hatao -> `"abdba"` = true.
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool isPalindrome(string s, int left, int right) {   // helper: l..r palindrome hai?
    while (left <= right) {
        if (s[left] != s[right])   // ★ SIMPLE wala hi check, bas range left..right pe: ek bhi alag = ye bacha hissa palindrome nahi
            return false;
        left++;
        right--;
    }
    return true;
}

bool validPalindrome(string s) {            // palindrome YA ek char delete karke ban jaaye
    int left = 0;
    int right = s.size() - 1;
    while (left <= right) {
        if (s[left] != s[right])            // mismatch: left delete YA right delete, koi ek bane -> true
            return isPalindrome(s, left + 1, right) || isPalindrome(s, left, right - 1);
        left++;
        right--;
    }
    return true;                            // koi mismatch nahi = pehle se palindrome
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal REVERSE VOWELS (LC-345) me ye nahi, VALID PALINDROME (FULL) ka code copy kar, bas:
> ```
> !isalnum           ki jagah     !isVowel
> same ho to andar   ki jagah     dono vowel ho to swap, phir dono andar
> left <= right      ki jagah     left < right
> return false                    hata do, yahan galat kuch hota hi nahi
> return true        ki jagah     return s
> ```

**Milte-julte (mann ho to):** LC-1216 Valid Palindrome III



<br>

<p align="center">████████████████</p>

<br>

### ▸ REVERSE VOWELS OF A STRING (LC-345)

**SAWAAL**

Ek string di hai.
Usme sirf vowels (a e i o u, bade bhi) ka order ulta karna hai.
Baaki saare character apni jagah pe hi rehne chahiye. Nayi string lautao.

**Example 1**
```
Input:  s = "hello"
Output: "holle"
Kyun:   vowels order se: e, o. ulta: o, e.
        h l l jahan the wahin; vowel ki jagah pe ulte vowel baith gaye.
```

**Example 2**
```
Input:  s = "leetcode"
Output: "leotcede"
Kyun:   index : 0 1 2 3 4 5 6 7
        s     : l e e t c o d e
        vowels (1,2,5,7): e, e, o, e. ulta: e, o, e, e.
        unhi index pe wapas: l e o t c e d e.
```

**Example 3**
```
Input:  s = "IceCreAm"
Output: "AceCreIm"
Kyun:   vowels order se: I, e, e, A (bade bhi gine). ulta: A, e, e, I.
        c C r m apni jagah, bane "AceCreIm".
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar VALID PALINDROME (FULL) ka bhai.
- FULL me jo character ginti me nahi tha, uski ungli aage badhi. Yahan kaun ginti me nahi, aur dono ungli kaam ke character pe hon to milane ki jagah kya karna hai?
- copy pe "leetcode" chala: har kadam left aur right kis character pe ruke, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala VALID PALINDROME (FULL) copy kar, `!isalnum` ki jagah `!isVowel`, milane ki jagah SWAP
>
> ```
> index :  0   1   2   3   4
> s     :  h   e   l   l   o              jawab "holle"
>
> int left = 0,  right = s.size() - 1;
>
> while (left < right)                     mil gaye to ruko, akela character khud se swap nahi
>
>     if (isVowel(s[left]) && isVowel(s[right]))
>         swap(s[left], s[right]);         left 1 (e), right 4 (o):  "holle"
>         left++;
>         right--;
>     else if (!isVowel(s[left]))
>         left++;                          left 0 (h): sirf wahi ungli hili, right wahin
>     else
>         right--;                         left vowel pe khada hai, right nahi
>
> return s;
>
> isVowel me bade A E I O U bhi           "IceCreAm" me I aur A bhi vowel
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> s :  h   e   l   l   o
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> vowels e, o ulte -> o, e.  h l l apni jagah  ->  "holle"
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> left 0 (h)   right 4 (o)   h vowel nahi -> left aage
> left 1 (e)   right 4 (o)   dono vowel -> jagah badlo "holle", dono andar
> left 2 (l)   right 3 (l)   ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Jo ungli vowel pe nahi (jaise 'h'), sirf wahi hili ya dono? Left 2, right 3 pe dono 'l': kaunsi hile?
> 2. Dono ungli ek hi index pe aa gayi to us character ko kisi se badalna hai? Loop chale ya ruke?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **dono vowel -> swap, dono andar.**
> - **left vowel nahi -> `left++`, warna `right--`.**
> - **`left < right`:** mil gaye to ruko, akele character ko khud se swap nahi.
> - **`isVowel` me bade A E I O U bhi.**
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool isVowel(char ch) {                     // a e i o u, lower + upper dono
    if ((ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') ||
        (ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U'))
        return true;
    return false;
}

string reverseVowels(string s) {            // sirf vowels aapas me ulte, baaki char apni jagah
    int left = 0;
    int right = s.size() - 1;
    while (left < right) {                  // < : milte hi ruko, beech ka akela char swap nahi
        if (isVowel(s[left]) && isVowel(s[right])) {   // ★ dono vowel -> swap + dono andar
            swap(s[left], s[right]);
            left++;
            right--;
        }
        else if (!isVowel(s[left]))         // left vowel nahi -> left aage
            left++;
        else                                // warna right peeche
            right--;
    }
    return s;
}
```

</details>

**Milte-julte (mann ho to):** LC-344 Reverse String · LC-541 Reverse String II



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: LEFT / RIGHT COMPARE-CONVERGE  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: LEFT / RIGHT BY-VALUE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 4 sawaal EK HI PARIVAAR ke: Container With Most Water (LC-11) -> Two Sum II - Input Array Is Sorted (LC-167) -> Sum of Square Numbers (LC-633) -> 3Sum (LC-15).**
>
> Dono edges se do ungli, VALUE dekh ke ek ko andar.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ CONTAINER WITH MOST WATER (LC-11)

**SAWAAL**

height[] me khadi lines ki height di hai. Koi bhi do line chuno.
Unke beech jitna paani rukega wo = chhoti line ki height x dono ke beech ka distance.
Sabse zyada kitna paani rok sakte ho, wo lautao.

**Example 1**
```
Input:  height = [1,8,6,2,5,4,8,3,7]
Output: 49
Kyun:   index :  0  1  2  3  4  5  6  7  8
        height:  1  8  6  2  5  4  8  3  7
        index 1 (8) aur index 8 (7): chhoti 7 x distance 7 = 49.
        index 1 (8) aur index 6 (8): 8 x distance 5 = 40, kam hai.
```

**Example 2**
```
Input:  height = [1,1]
Output: 1
Kyun:   do hi line: chhoti 1 x distance 1 = 1.
```

**Example 3**
```
Input:  height = [4,3,2,1,4]
Output: 16
Kyun:   dono sire wale 4 (index 0 aur 4): chhoti 4 x distance 4 = 16.
        beech ki koi bhi jodi chhoti hai ya paas hai, isse kam.
```


<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

```
height
  8 |     #              #
  7 |     #  ~  ~  ~  ~  #  ~  #        # = line   ~ = ruka paani
  6 |     #  #  ~  ~  ~  #  ~  #
  5 |     #  #  ~  #  ~  #  ~  #
  4 |     #  #  ~  #  #  #  ~  #
  3 |     #  #  ~  #  #  #  #  #
  2 |     #  #  #  #  #  #  #  #
  1 |  #  #  #  #  #  #  #  #  #
     +---------------------------
index  0  1  2  3  4  5  6  7  8
sirf do line (1 aur 8) chuni, beech wali lines paani nahi rokti (wo bas khadi hain).
paani chhoti line (7) tak hi rukta, upar se bah jaata -> 7 x 7 = 49
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> index  :  0  1  2  3  4  5  6  7  8
> height :  1  8  6  2  5  4  8  3  7        jawab 49 = index 1 (8) aur index 8 (7): 7 x 7
>
> int low = 0,  high = height.size() - 1,  max_area = INT_MIN;
>
> while (low < high)
>     int width = high - low;
>     int area = width * min(height[low], height[high]);      paani chhoti line tak hi
>     max_area = max(max_area, area);        seedha = area nahi: 49 ko agla 18 mita deta
>
>     if (height[low] < height[high])        paani CHHOTI deewar pe ruka hai, wahi hilao
>         low++;                             1 aur 7: 1 CHHOTI, wahi andar
>     else
>         high--;
>
> return max_area;
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **dono edge se kyun:** distance sabse bada wahin. Andar aate gaye to distance sirf ghatega.
> - **chhoti ungli hi kyun:** paani wahi rok rahi hai. Use hataye bina area badh hi nahi sakta.

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int maxArea(vector<int> &height) {
    int low = 0;
    int high = height.size() - 1;
    int max_area = INT_MIN;
    while (low < high) {                    // < : same index pe width 0
        int width = high - low;
        int area = width * min(height[low], height[high]);   // area = chhoti height x width
        max_area = max(max_area, area);     // ★ max, seedha = area NAHI: 49 aaya tha, agle round ke 18 ne mita diya
        if (height[low] < height[high])     // ★ CHHOTI height wala andar (wahi bottleneck)
            low++;
        else                                // barabar height -> high-- (else)
            high--;
    }
    return max_area;
}
```

</details>




<br>

<p align="center">████████████████</p>

<br>

### ▸ TWO SUM II - INPUT ARRAY IS SORTED (LC-167)

**SAWAAL**

Ek SORTED array aur ek target diya hai.
Wo do number dhoondho jinka jod target ke barabar ho, aur unke index lautao.
Index 1 se gine jaate hain (1-based), 0 se nahi.

**Example 1**
```
Input:  numbers = [2,7,11,15], target = 9
Output: [1,2]
Kyun:   index (1 se):  1  2  3   4
        numbers     :  2  7  11  15
        2 + 7 = 9. wo 1st aur 2nd number hain.
```

**Example 2**
```
Input:  numbers = [2,3,4], target = 6
Output: [1,3]
Kyun:   2 + 4 = 6. 2 pehla, 4 teesra number.
        (3 + 3 nahi chalega, 3 ek hi baar hai.)
```

**Example 3**
```
Input:  numbers = [-1,0], target = -1
Output: [1,2]
Kyun:   -1 + 0 = -1. dono hi number, 1st aur 2nd.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar CONTAINER ka bhai.
- Container me area dekh ke tay kiya ki kaunsi ungli hile. Yahan kya dekh ke tay karoge?
- copy pe [2,3,4], target = 6 chala: jod chhota aaya to kaunsi ungli hilane se jod badhta hai, badi wali ya chhoti wali?

</details>

> [!CAUTION]
> **Return:** sawaal 1 se ginta. `[2, 7, 11, 15]`, target 9, ungli index 0 aur 1 pe, jawab `[1, 2]`. Isliye `{left + 1, right + 1}`.
>
> **`<` kyun, `<=` nahi:** ek hi index do baar gin jaata.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> index :  0   1   2    3
> nums  :  2   7   11   15,   target = 9       jawab 1 2
>
> int left = 0,  right = nums.size() - 1;
>
> while (left < right)
>
>     if (nums[left] + nums[right] == target)
>         return {left + 1, right + 1};        2 + 7 = 9, index 0 aur 1, sawaal 1 se ginta
>
>     else if (nums[left] + nums[right] < target)
>         left++;                              jod chhota, bada number chahiye
>
>     else
>         right--;                             2 + 15 = 17 bada,  2 + 11 = 13 bada
>
> return {-1, -1};
> ```

<details><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> twoSum(vector<int> &nums, int target) {   // UNSORTED two sum = hashmap; SORTED = 2 pointer
    int left = 0, right = nums.size() - 1;
    while (left < right) {                  // < : ek hi index do baar nahi
        if (nums[left] + nums[right] == target)
            return {left + 1, right + 1};   // ★ 1-based lautao
        else if (nums[left] + nums[right] < target)
            left++;                         // chhota -> bada chahiye
        else
            right--;                        // bada -> chhota chahiye
    }
    return {-1, -1};                        // na mile; O(1) space
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal SUM OF SQUARE NUMBERS (LC-633) me. Yahi code copy kar, bas:
> ```
> array ke do sire            ki jagah     low = 0,  high = sqrt(c)
> nums[left] + nums[right]    ki jagah     (long long)low * low + (long long)high * high
> left < right                ki jagah     low <= high          ek hi number do baar chalta hai (1 + 1 = 2)
> index lautane               ki jagah     true,  na mile to false
> ```

**Milte-julte (mann ho to):** LC-1 Two Sum · LC-653 Two Sum IV - Input is a BST



<br>

<p align="center">████████████████</p>

<br>

### ▸ SUM OF SQUARE NUMBERS (LC-633)

**SAWAAL**

Ek number c diya hai.
Batao ki kya aise do poore number a aur b hain jinke liye a\*a + b\*b = c ho.
true ya false lautao.

**Example 1**
```
Input:  c = 5
Output: true
Kyun:   5 = 1*1 + 2*2 = 1 + 4.
```

**Example 2**
```
Input:  c = 3
Output: false
Kyun:   3 se chhote square: 0, 1. kisi bhi do ka jod 3 nahi banta
        (0+0=0, 0+1=1, 1+1=2).
```

**Example 3**
```
Input:  c = 4
Output: true
Kyun:   4 = 0*0 + 2*2. a = 0 bhi chalta hai.
```

**Example 4**
```
Input:  c = 11
Output: false
Kyun:   11 se chhote square: 0, 1, 4, 9.
        11-9 = 2, 11-4 = 7, 11-1 = 10, 11-0 = 11: inme koi square nahi.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar TWO SUM II ka bhai.
- Two sum II me ungliyan array ke dono sire pe thi. Yahan array diya hi nahi: dono ungli kis number line pe, kahan se kahan tak?
- copy pe c = 10 chala: har kadam low, high aur unke square ka jod likh, kahan mila?

</details>

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> (18-Jul) `low * low + high * high` int me kiya tha, overflow. `(long long)` guna se PEHLE. Aur low 1 se socha tha, 0 se chahiye (0 + 4 bhi jawab hai).
>
> **`<=` kyun, `<` nahi:** c = 2 pe low 1, high 1, dono ek hi number pe, 1 + 1 = 2 sahi jawab.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala TWO SUM II copy kar, array ki jagah 0 se sqrt(c) tak ke number
>
> ```
> c = 10                                       jawab true   (1 + 9)
>
> int low = 0,  high = sqrt(c);                0  1  2  3
>
> while (low <= high)
>
>     long long ans = (long long)low * low + (long long)high * high;
>
>     if (ans == c)
>         return true;                         1 * 1 + 3 * 3 = 10
>     else if (ans < c)
>         low++;                               0 * 0 + 3 * 3 = 9, chhota
>     else
>         high--;
>
> return false;
> ```

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool judgeSquareSum(long long c) {          // a² + b² == c ? (LC 633) 2 number ki jodi -> two pointer
    int low = 0, high = sqrt(c);
    while (low <= high) {                   // ★ <= : c=0 me 0+0 jaisa ek hi point bhi check ho
        long long ans = (long long)low * low + (long long)high * high;   // ★ guna se PEHLE cast: overflow
        if (ans == c)
            return true;
        else if (ans < c)
            low++;
        else
            high--;
    }
    return false;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal 3SUM (LC-15) me ye nahi, upar wale TWO SUM II ka code copy kar, bas:
> ```
> pehle sort
> ek number i pakka karo, baaki do ka jod = -nums[i]
> dohre number teen jagah chhodo
> ```

**Milte-julte (mann ho to):** LC-367 Valid Perfect Square



<br>

<p align="center">████████████████</p>

<br>

### ▸ 3SUM (LC-15)

**SAWAAL**

Ek array diya hai.
Aise saare teen numbers ke group [a, b, c] lautao jinka jod 0 ho.
Ek hi group do baar nahi aana chahiye, chahe array me number dohraye gaye hon.

**Example 1**
```
Input:  nums = [-1,0,1,2,-1,-4]
Output: [-1,-1,2], [-1,0,1]
Kyun:   -1 + -1 + 2 = 0  aur  -1 + 0 + 1 = 0.
        -1 do baar hai, to [-1,0,1] do tarah se ban sakta hai,
        par group same hai, sirf ek baar likhna hai.
```

**Example 2**
```
Input:  nums = [0,1,1]
Output: []
Kyun:   teen hi number, ek hi group: 0 + 1 + 1 = 2, 0 nahi. kuch nahi mila.
```

**Example 3**
```
Input:  nums = [0,0,0]
Output: [0,0,0]
Kyun:   0 + 0 + 0 = 0. ek hi group.
```

> [!CAUTION]
> **JAAL: 3Sum (LC-15) me dohraaye chhode, par uske baad ka `low++`, `high--` nahi kiya to?** test case: nums = [-2, 0, 0, 2, 2], i = 0, sum = 2
> ```
> low = 1, high = 4     0 + 2 = 2     mila
>                       low  doosre 0 tak gaya      ->  low = 2
>                       high pehle 2 tak aaya       ->  high = 3
>
> low = 2, high = 3     0 + 2 = 2     PHIR mila
>                       bagal me same koi nahi      ->  low = 2, high = 3, koi nahi hila
>
> low = 2, high = 3     wahi round, wahi group baar-baar, loop kabhi nahi rukta
> ```
>
> - Dohraaye chhodne ke baad ungli kis pe khadi hai: naye number pe ya aakhri dohre pe?
> - To ab kya karna baaki?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Aakhri dohre pe khadi hai.
> - Ek kadam aur, dono: `low++;` aur `high--;`
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: 3Sum (LC-15), nums = [-2, 0, 0, 2, 2]</b> (dohra chhodne ke baad low / high kahan khade)</summary>
>
> ```
> KADAM 1    i = 0, sum = 2:   0 + 2 = 2   ->   mila, ans me [0, 2, -2]
>            -2    0     0     2     2
>            ^     ^                 ^
>            i     low               high
>
> KADAM 2    low ke bagal me bhi 0   ->   dohra chhodo, low++
>            pehle                             ab
>            -2    0     0     2     2         -2    0     0     2     2
>            ^     ^                 ^         ^           ^           ^
>            i     low               high      i           low         high
>            low 1 se 2,  high 4 pe hi KHADA
>
> KADAM 3    high ke bagal me bhi 2   ->   dohra chhodo, high--
>            pehle                             ab
>            -2    0     0     2     2         -2    0     0     2     2
>            ^           ^           ^         ^           ^     ^
>            i           low         high      i           low   high
>            low 2 pe hi KHADA,  high 4 se 3
>
> KADAM 4    abhi bhi AAKHRI dohre pe khade (0 aur 2)   ->   ek kadam aur, low++ aur high--
>            pehle                             ab
>            -2    0     0     2     2         -2    0     0     2     2
>            ^           ^     ^               ^           ^     ^
>            i           low   high            i           high  low
>            low 2 se 3,  high 3 se 2
>            low 3 > high 2, i = 0 ka kaam khatam
>
> aage ke i se kuch naya nahi mila, ans = [[0, 2, -2]]
> ```
>
> Kadam 4 na hota to low 2 aur high 3 pe hi khade rehte, wahi group phir milta.
>
> </details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar TWO SUM II ka bhai.
- Two sum II me do number ka jod dhoondha. Yahan teen number: kitne pakke karke baaki ka kaam two sum II ko de sakte ho?
- copy pe [-1,0,1,2,-1,-4] chala: ek hi group do baar kahan se aa sakta hai? two sum II me ye dikkat thi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala TWO SUM II hi, bas sort karke ek number pakka
>
> ```diff
> nums :  -1 0 1 2 -1 -4                     jawab [-1, -1, 2]  aur  [-1, 0, 1]
>
> vector<vector<int>> ans;
> sort(begin(nums), end(nums));              -4 -1 -1 0 1 2
>
> for (int i = 0; i < nums.size(); i++)
>     if (i > 0 && nums[i] == nums[i - 1])   i > 0 pehle, warna nums[-1]
>         continue;                          doosra -1 chhodo
>
>     int low = i + 1,  high = nums.size() - 1,  sum = -nums[i];
>
>     while (low < high)
>         if (nums[low] + nums[high] == sum)
>             ans.push_back({nums[low], nums[high], nums[i]});
>             while (low < high && nums[low] == nums[low + 1])    low++;
>             while (low < high && nums[high] == nums[high - 1])  high--;
>                                            low < high PEHLE, phir bagal wala dekho
> -           continue;   FISLA: ungli aakhri dohre pe hi khadi thi, loop rukta hi nahi (17-Oct, 11-Dec REDO_4)
>             low++;
>             high--;
>         else if (nums[low] + nums[high] < sum)  low++;
>         else  high--;
>
> return ans;
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **ek number pakka kyun:** teen ungli ek saath nahi sambhalti. Ek pakka kiya to bacha Two Sum II.
> - **sort kyun:** jod chhota ho to low aage, bada ho to high peeche, ye sorted pe hi chalta.
> - **dohra teen jagah kyun:** i, low, high, teeno se wahi group dobara aa sakta.

<details><summary><b>CODE</b> (poora)</summary>

```cpp
vector<vector<int>> threeSum(vector<int> &nums) {   // saare UNIQUE triplet jinka sum 0
    vector<vector<int>> ans;
    sort(begin(nums), end(nums));           // sort PEHLE: 2 pointer + duplicate skip sorted pe hi
    for (int i = 0; i < nums.size(); i++) { // har number ek baar FIX
        if (i > 0 && nums[i] == nums[i - 1])
            continue;                       // ★ skip 1/3: duplicate FIXED (i>0 pehle, warna nums[-1])
        int low = i + 1, high = nums.size() - 1, sum = -nums[i];   // low=i+1 : fixed ke baad wale hi
        while (low < high) {                // < : low==high ek element; sum=-fixed = 2SUM-II
            if (nums[low] + nums[high] == sum) {
                ans.push_back({nums[low], nums[high], nums[i]});
                // ★ && (|| nahi): pehle low<high dekho, jhooth ho to nums[low+1] padho hi mat
                while (low < high && nums[low] == nums[low + 1])
                    low++;                  // ★ skip 2/3: duplicate LOW (low<high pehle: low+1 bahar)
                while (low < high && nums[high] == nums[high - 1])
                    high--;                 // skip 3/3: duplicate HIGH (low<high pehle)
                // ★ skip loop AAKHRI copy pe rukta, naye number pe nahi -> bina ++ ke wahi triplet dobara
                //   ([-2,0,0,2,2] me L idx2 = 0, H idx3 = 2 pe rukte)
                low++;                      // skip ke baad bhi 1 kadam: abhi purane number pe khade
                high--;
            }
            else if (nums[low] + nums[high] < sum)
                low++;                      // chhota -> low aage
            else
                high--;                     // bada -> high peeche
        }
    }
    return ans;
}
```

</details>

**Milte-julte (mann ho to):** LC-16 3Sum Closest · LC-18 4Sum



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: LEFT / RIGHT BY-VALUE  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: FILL FROM END  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Squares of a Sorted Array (LC-977) -> Merge Sorted Array (LC-88).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ SQUARES OF A SORTED ARRAY (LC-977)

**SAWAAL**

Ek SORTED array diya hai jisme minus number bhi ho sakte hain.
Har number ka square nikaalo, aur jawab wala array bhi sorted hona chahiye.
Dobara sort() nahi lagana, ek hi baar me (O(n)) karna hai.

**Example 1**
```
Input:  nums = [-4,-1,0,3,10]
Output: [0,1,9,16,100]
Kyun:   nums    : -4  -1  0  3  10
        square  : 16   1  0  9  100
        -4 ka square 16, 3 ke 9 se bada. isliye sabse bade square
        dono SIRE pe hote hain, beech me nahi. sorted karke [0,1,9,16,100].
```

**Example 2**
```
Input:  nums = [-7,-3,2,3,11]
Output: [4,9,9,49,121]
Kyun:   square: 49, 9, 4, 9, 121.
        sorted karke [4,9,9,49,121]. (-3 aur 3 dono ka 9, isliye 9 do baar.)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (bada square hamesha kisi SIRE pe, isliye ans peeche se bharo)
>
> ```
> index :   0    1   2   3   4
> nums  :  -4   -1   0   3   10                jawab 0 1 9 16 100
>
> vector<int> ans(nums.size(), -1);
> int left = 0,  right = nums.size() - 1,  k = nums.size() - 1;
>
> while (left <= right)                        aakhri akela number bhi ans[0] me jaana hai
>
>     if (nums[left] * nums[left] <= nums[right] * nums[right])
>         ans[k] = nums[right] * nums[right];  16 vs 100:  100 gaya index 4 pe
>         right--;
>         k--;
>     else
>         ans[k] = nums[left] * nums[left];    16 vs 9:    16 gaya index 3 pe
>         left++;
>         k--;
>
> return ans;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> nums :  -4   -1   0   3   10
> ans  :   _    _   _   _    _
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> squares 16, 1, 0, 9, 100  ->  sorted [0, 1, 9, 16, 100]
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> left 0 (-4 -> 16)   right 4 (10 -> 100)   bada 100 -> ans ke kis index pe?
> left 0 (-4 -> 16)   right 3 (3 -> 9)      bada 16  -> ab kis index pe?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Sabse bada square kahan mila: beech me ya kisi sire pe? To ans ko kis sire se bharoge, aur agla khaali index kaun yaad rakhega?
> 2. Ant me left aur right ek hi number pe aa jaayenge. Loop chale ya ruke? Ruka to ans ka pehla index khaali rahega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **bada square dono SIRE pe** (-4 ka 16). Isliye ans **peeche se**: `k = n - 1`.
> - **dono sire me bada square -> `ans[k]`, us ungli ko andar, `k--`.**
> - **`left <= right`:** aakhri akela number bhi ans[0] me jaana.
>
> </details>
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> Dhaancha (dono me same): SABSE BADA PEECHE se bharo. `k` = aakhri cell, har baar `k--`.
>
> ```
> Squares of a Sorted Array (LC-977)                 <- bada square EDGE pe (minus bhi bada ho sakta)
>     vector<int> ans(nums.size());                  (naya array, size n; ant me return ans)
>     int left = 0, right = nums.size() - 1, k = nums.size() - 1;
>     while (left <= right) {
>         if (nums[left] * nums[left] <= nums[right] * nums[right]) {
>             ans[k] = nums[right] * nums[right];
>             right--;
>             k--;
>         }
>         else {
>             ans[k] = nums[left] * nums[left];
>             left++;
>             k--;
>         }
>     }
>
>
> Merge Sorted Array (LC-88)                         <- upar wala, bas do array ke PEECHE se
>     int i = m - 1, j = n - 1, k = m + n - 1;
>     while (i >= 0 && j >= 0) {
>         if (nums1[i] < nums2[j]) {
>             nums1[k] = nums2[j];
>             j--;
>             k--;
>         }
>         else {
>             nums1[k] = nums1[i];
>             i--;
>             k--;
>         }
>     }
>     while (j >= 0) {                               (nums2 ke bache hue)
>         nums1[k] = nums2[j];
>         j--;
>         k--;
>     }
> ```
>
> **JAAL: Merge Sorted Array (LC-88) me `<` aur `>` alag-alag likhe to?** nums1 = [1, 2, 3, _, _, _], nums2 = [2, 5, 6].
>
> ```
> 3 vs 6     bada 6  ->  index 5     [1, 2, 3, _, _, 6]
> 3 vs 5     bada 5  ->  index 4     [1, 2, 3, _, 5, 6]
> 3 vs 2     bada 3  ->  index 3     [1, 2, 3, 3, 5, 6]
> 2 vs 2     na < sach, na > sach
> ```
>
> - 2 vs 2 pe i aur j me se kaun hila?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Koi nahi hila, loop kabhi nahi rukta.
> - Isliye `if (nums1[i] < nums2[j])` aur baaki sab seedha `else`.
>
> </details>
>
> **Merge Sorted Array (LC-88): loop khatam, par kisi ek ke number abhi BACHE ho sakte.** test case: nums1 = [4, 5, _, _] (m = 2), nums2 = [1, 2]
> ```
> 5 vs 2   bada 5  ->  index 3     [4, 5, _, 5]
> 4 vs 2   bada 4  ->  index 2     [4, 5, 4, 5]
> i = -1, loop khatam. nums2 ke 1, 2 abhi bache   (sahi: [1, 2, 4, 5])
> ```
>
> - nums2 bacha to kya karoge?
> - nums1 bacha to kuch karna zaroori? (nums1 = [1, 2, 3, _, _, _], nums2 = [2, 5, 6] pe dekh)
>
> <details><summary>Atak gaya? Khol</summary>
>
> - nums2 bacha: `while (j >= 0)` me `nums1[k] = nums2[j]`, phir `j--`, `k--`.
> - nums1 bacha: zaroori nahi, wo pehle se nums1 me apni jagah pe hain.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: Merge Sorted Array (LC-88), nums1 = [1, 2, 3, _, _, _], nums2 = [2, 5, 6]</b> (k peeche se bharta)</summary>
>
> ```
> KADAM 1    3 vs 6   ->   nums2 wala bada, nums1[5] = 6
>            pehle                                ab
>            nums1 :  1   2   3   _   _   _       nums1 :  1   2   3   _   _   6
>                             ^           ^                        ^       ^
>                             i           k                        i       k
>
>            nums2 :  2   5   6                   nums2 :  2   5   6
>                             ^                                ^
>                             j                                j
>            i 2 pe hi KHADA,  j 2 se 1,  k 5 se 4
>
> KADAM 2    3 vs 5   ->   nums2 wala bada, nums1[4] = 5
>            pehle                                ab
>            nums1 :  1   2   3   _   _   6       nums1 :  1   2   3   _   5   6
>                             ^       ^                            ^   ^
>                             i       k                            i   k
>
>            nums2 :  2   5   6                   nums2 :  2   5   6
>                         ^                                ^
>                         j                                j
>            i 2 pe hi KHADA,  j 1 se 0,  k 4 se 3
>
> KADAM 3    3 vs 2   ->   nums1 wala bada, nums1[3] = 3
>            pehle                                ab
>            nums1 :  1   2   3   _   5   6       nums1 :  1   2   3   3   5   6
>                             ^   ^                            ^   ^
>                             i   k                            i   k
>
>            nums2 :  2   5   6                   nums2 :  2   5   6
>                     ^                                    ^
>                     j                                    j
>            i 2 se 1,  j 0 pe hi KHADA,  k 3 se 2
>
> KADAM 4    2 vs 2   ->   barabar, else me gaye, nums1[2] = 2
>            pehle                                ab
>            nums1 :  1   2   3   3   5   6       nums1 :  1   2   2   3   5   6
>                         ^   ^                            ^   ^
>                         i   k                            i   k
>
>            nums2 :  2   5   6                   nums2 :  2   5   6
>                     ^                                    ^
>                     j                                    j
>            i 1 se 0,  j 0 pe hi KHADA,  k 2 se 1
>
> KADAM 5    1 vs 2   ->   nums2 wala bada, nums1[1] = 2
>            pehle                                ab
>            nums1 :  1   2   2   3   5   6       nums1 :  1   2   2   3   5   6
>                     ^   ^                                ^
>                     i   k                                i
>                                                          k
>
>            nums2 :  2   5   6                   nums2 :  2   5   6
>                     ^                                    (j = -1, bahar)
>                     j
>            i 0 pe hi KHADA,  j 0 se -1,  k 1 se 0
>
> j = -1, nums2 khatam. nums1 ka bacha hua 1 pehle se apni jagah pe hai.
> nums1 = [1, 2, 2, 3, 5, 6]
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> sortedSquares(vector<int> &nums) {   // sabse BADA square dono chhor pe (negative)
    vector<int> ans(nums.size(), -1);       // size n pehle se: k-- se index pe likho; O(n), sort nahi
    int left = 0, right = nums.size() - 1, k = nums.size() - 1;   // ★ k = n-1 : sabse bada aakhri slot me
    // ★ <= (< nahi): left==right wala aakhri element bhi ans[0] me jaana. < se ans[0] khaali ([-1,2] -> [-1,4], sahi [1,4])
    while (left <= right) {
        if (nums[left] * nums[left] <= nums[right] * nums[right]) {
            ans[k] = nums[right] * nums[right];   // bada square aakhri khaali slot pe
            right--;
            k--;                            // likho, phir peeche
        }
        else {
            ans[k] = nums[left] * nums[left];     // left bada (negative tha), uska square peeche
            left++;
            k--;
        }
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal MERGE SORTED ARRAY (LC-88) me. Wahi "bada number peeche se bharo", bas:
> ```
> left, right      ki jagah     i = m - 1  (nums1),   j = n - 1  (nums2),   k = m + n - 1
> loop             ki jagah     while (i >= 0 && j >= 0)
> milao                         nums1[i] < nums2[j]   jo bada wo peeche, uska pointer aur k ek kam
> ans[k]           ki jagah     nums1[k]              naya array nahi
> ant me                        nums2 me kuch bacha to wo bhi nums1 me daalo
> ```

**Milte-julte (mann ho to):** LC-360 Sort Transformed Array



<br>

<p align="center">████████████████</p>

<br>

### ▸ MERGE SORTED ARRAY (LC-88)

**SAWAAL**

Do sorted array hain. nums1 me pehle m asli number hain aur peeche n khaali jagah (0).
nums2 me n number hain.
nums2 ko nums1 me hi milana hai (in-place), taaki poora nums1 sorted ho jaaye.

**Example 1**
```
Input:  nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3
Output: nums1 = [1,2,2,3,5,6]
Kyun:   asli number: nums1 se 1,2,3 aur nums2 se 2,5,6 (peeche ke teen 0 sirf khaali jagah).
        sab milake sorted: 1,2,2,3,5,6. ye nums1 me hi bharna hai.
        khaali jagah peeche hai, isliye peeche se bharo, sabse bada pehle.
```

**Example 2**
```
Input:  nums1 = [1], m = 1, nums2 = [], n = 0
Output: [1]
Kyun:   nums2 khaali, milane ko kuch nahi. nums1 waisa hi.
```

**Example 3**
```
Input:  nums1 = [0], m = 0, nums2 = [1], n = 1
Output: [1]
Kyun:   m = 0: nums1 me koi asli number nahi, wo 0 sirf khaali jagah hai.
        nums2 ka 1 usme baith gaya.
```

<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

```
nums1:  1  2  3  _  _  _      _ = khaali jagah (abhi 0 likha, m=3 ke baad n=3)
nums2:  2  5  6
peeche se rakhte gaye: 6, 5, 3, 2, 2, 1
nums1:  1  2  2  3  5  6      naya array nahi bana, nums1 hi bhar gaya
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SQUARES OF SORTED ARR ka bhai.
- Squares me ans ko kis sire se bhara tha, aur kyun? Yahan nums1 me khaali jagah kahan hai?
- copy pe nums1 = [4,5,_,_] (m = 2), nums2 = [1,2] chala: har kadam kaunsa number kis cell me gaya, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wale SQUARES ki tarah bada number PEECHE se bharo
>
> ```
> index :  0   1   2   3   4   5
> nums1 :  1   2   3   _   _   _   (m = 3)     jawab 1 2 2 3 5 6
> nums2 :  2   5   6               (n = 3)
>
> int i = m - 1,  j = n - 1,  k = m + n - 1;   2,  2,  5
>
> while (i >= 0 && j >= 0)
>
>     if (nums1[i] < nums2[j])
>         nums1[k] = nums2[j];                 3 vs 6:  6 gaya index 5 pe.   3 vs 5:  5 gaya index 4 pe
>         j--;
>         k--;
>     else                                     barabar bhi yahin, warna dono ruk jaate
>         nums1[k] = nums1[i];                 3 vs 2:  3 gaya index 3 pe
>         i--;
>         k--;
>
> while (i >= 0)                               nums1 ka bacha pehle se apni jagah, na likho to bhi chalta
>     nums1[k] = nums1[i];  i--;  k--;
>
> while (j >= 0)                               ye ZAROORI: nums2 ka bacha abhi copy nahi hua
>     nums1[k] = nums2[j];  j--;  k--;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> nums1 :  1   2   3   _   _   _      (m = 3, peeche 3 khaali)
> nums2 :  2   5   6                  (n = 3)
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> nums1 = [1, 2, 2, 3, 5, 6]
> ```
>
> **▸ CODE KI TARAH CHAL** (peeche se)
>
> ```
> index 5   3 vs 6   bada 6 -> index 5    [1, 2, 3, _, _, 6]
> index 4   3 vs 5   bada 5 -> index 4    [1, 2, 3, _, 5, 6]
> index 3   3 vs 2   bada 3 -> kis array ke kis index se padha?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Aage se bharte to nums1 ka 1, 2, 3 mit jaata? Aakhri khaali index 5, ye m aur n se kaise nikaala?
> 2. Ant me koi ek array khatam hoga. nums2 bacha to kya karna padega? nums1 bacha to kuch karna padega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **naya array nahi, peeche se bharo:** `i = m - 1`, `j = n - 1`, `k = m + n - 1`.
> - **bada `nums1[k]` pe.** Barabar -> `else` me (nums1[i]), warna kuch nahi chalta.
> - **loop `i >= 0 && j >= 0`.** Bacha nums2 -> `nums1[k] = nums2[j]` zaroori; bacha nums1 pehle se apni jagah.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
void merge(vector<int> &nums1, int m, vector<int> &nums2, int n) {   // nums1 ke end me n khaali
    int i = m - 1;
    int j = n - 1;
    int k = m + n - 1;                      // ★ k = m+n-1 (m*n-1 NAHI) : nums1 ka aakhri index
                                            // ★ m-n+1 bhi NAHI: m = 3, n = 3 pe 3 - 3 + 1 = 1, sahi aakhri index 5
    while (i >= 0 && j >= 0) {              // && (|| nahi -> -1 index crash)
        if (nums1[i] < nums2[j]) {          // jo bada wahi peeche (aage se bharo to zinda element mitta)
            nums1[k] = nums2[j];
            j--;
            k--;
        }
        else {                              // nums1[i] bada ya barabar -> wahi aakhri khaali slot pe
                                            // ★ seedha else (else if > NAHI): < aur > alag likhe to barabar (2 vs 2) pe
                                            // ★ na i chalta na j = infinite loop
            nums1[k] = nums1[i];
            i--;
            k--;
        }
    }
    while (i >= 0) {                        // optional: nums1 ke bache pehle se apni jagah pe hain
        nums1[k] = nums1[i];
        i--;
        k--;
    }
    while (j >= 0) {                        // ★ zaroori: nums2[j] (nums1[j] NAHI), ye abhi copy nahi hue
        nums1[k] = nums2[j];
        j--;
        k--;
    }
}                                           // in-place: naya array nahi -> O(1) extra, O(m+n)
```

</details>

**Milte-julte (mann ho to):** LC-21 Merge Two Sorted Lists



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: FILL FROM END  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): SORT COLORS, teen ungli (low, mid, high) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: teen ungli, padhta sirf mid hai; 0 mila to low se swap (dono aage), 2 mila to high se swap (high peeche, mid wahin).** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ SORT COLORS (LC-75)

**SAWAAL**

Ek array me sirf 0, 1 aur 2 hain.
Inhe isi array me sort karna hai (pehle saare 0, phir 1, phir 2).
sort() nahi lagana, ek hi pass me karna hai.

**Example 1**
```
Input:  nums = [2,0,2,1,1,0]
Output: [0,0,1,1,2,2]
Kyun:   array me do 0, do 1, do 2 hain. pehle saare 0, phir 1, phir 2.
```

**Example 2**
```
Input:  nums = [2,0,1]
Output: [0,1,2]
Kyun:   ek-ek 0, 1, 2. order se 0, 1, 2.
```

**Example 3**
```
Input:  nums = [1,0,2,1,0]
Output: [0,0,1,1,2]
Kyun:   do 0, do 1, ek 2. pehle 0 0, phir 1 1, phir 2.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (low = agla 0 kahan, mid = padhne wali, high = agla 2 kahan)
>
> ```
> index :  0   1   2
> nums  :  1   2   0                           jawab 0 1 2
>
> int low = 0,  mid = 0,  high = nums.size() - 1;
>
> while (mid <= high)                          high wala number abhi dekha nahi, isliye <=
>
>     if (nums[mid] == 0)
>         swap(nums[low], nums[mid]);          mid 1 pe 0 aaya:   0  1  2
>         low++;
>         mid++;                               low se jo aaya wo dekha hua hai
>
>     else if (nums[mid] == 1)
>         mid++;                               mid 0 pe 1: chhod, aage
>
>     else if (nums[mid] == 2)
>         swap(nums[mid], nums[high]);         mid 1 pe 2:   1  0  2
>         high--;                              mid++ NAHI, high se jo 0 aaya wo abhi dekha nahi
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1  2
> nums :  1  2  0
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 0 aage, 1 beech, 2 peeche  ->  [0, 1, 2]
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> index 0   1   -> beech wala, chhod, aage padh
> index 1   2   -> peeche jaana, index 2 ke 0 se badlo    [1, 0, 2]
> index 1   0   -> index 1 pe naya 0 aaya, tune dekha? padhne wali ungli abhi aage badhaye ya nahi?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "Agla 0 kahan baithega" aur "agla 2 kahan baithega", ye do jagah kaun yaad rakhega?
> 2. Peeche se badli karke jo aaya, wo bina dekhe chhod diya to? Aur aage se badli karke jo aaya, wo pehle dekha hua hai ya nahi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **teen ungli:** `low` = agla 0 kahan, `mid` = padhne wali, `high` = agla 2 kahan.
> - **0 -> `swap(low, mid)`, `low++`, `mid++`** (low se aaya number pehle hi dekha hua). **1 -> sirf `mid++`.**
> - **2 -> `swap(mid, high)`, sirf `high--`, `mid++` NAHI:** high se aaya number abhi dekha nahi.
> - **`while (mid <= high)`:** index 1 pe padhna band karte to `[1, 0, 2]` reh jaata.
>
> </details>
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> Khaas lines:
> ```
> Sort Colors (LC-75)
> int low = 0;                                       (agla 0 yahan)
> int mid = 0;                                       (padhne wali)
> int high = nums.size() - 1;                        (agla 2 yahan)
> while (mid <= high) {
>     if (nums[mid] == 0) {
>         swap(nums[low], nums[mid]);
>         low++;
>         mid++;
>     }
>     else if (nums[mid] == 1)
>         mid++;
>     else if (nums[mid] == 2) {
>         swap(nums[mid], nums[high]);
>         high--;                                    (mid wahin)
>     }
> }
> ```
>
> **JAAL: 2 ke swap ke baad bhi `mid++` kar diya to?** test case: nums = [1, 2, 0]   (sahi: [0, 1, 2])
> ```
> mid = 0   1 mila                         mid = 1
> mid = 1   2 mila, high se swap           [1, 0, 2]   high = 1, mid = 2
> mid high se aage, khatam  ->  [1, 0, 2]   (GALAT)
> ```
>
> - Swap se index 1 pe 0 aaya. Use mid ne dekha tha?
> - To 2 ke swap ke baad mid hilega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi dekha.
> - Nahi hilega. 2 pe sirf swap aur `high--`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [1, 2, 0]</b> (2 mila to mid kahan khada)</summary>
>
> ```
> KADAM 1    nums[mid] = 1   ->   sirf mid++
>            pehle                     ab
>            1     2     0             1     2     0
>            ^           ^             ^     ^     ^
>            low         high          low   mid   high
>            mid
>            low 0 pe hi KHADA,  mid 0 se 1,  high 2 pe hi KHADA
>
> KADAM 2    nums[mid] = 2   ->   high se swap, sirf high--
>            pehle                     ab
>            1     2     0             1     0     2
>            ^     ^     ^             ^     ^
>            low   mid   high          low   mid
>                                            high
>            low 0 pe hi KHADA,  mid 1 pe hi KHADA,  high 2 se 1
>
> KADAM 3    nums[mid] = 0   ->   low se swap, low++ aur mid++
>            pehle                     ab
>            1     0     2             0     1     2
>            ^     ^                         ^     ^
>            low   mid                       low   mid
>                  high                      high
>            low 0 se 1,  mid 1 se 2,  high 1 pe hi KHADA
>
> KADAM 4    mid 2 > high 1   ->   loop khatam
>
> nums = [0, 1, 2]
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
void sortColors(vector<int> &nums) {        // Dutch flag, 3 pointer
    int low = 0;
    int mid = 0;
    int high = nums.size() - 1;
    // ★ <= (< nahi): high wala cell abhi UNKNOWN, use bhi check. [2,0,1] pe < se [1,0,2] reh jaata
    while (mid <= high) {
        if (nums[mid] == 0) {
            swap(nums[low], nums[mid]);
            low++;
            mid++;                          // mid++ bhi: low se aaya element pehle hi check ho chuka
        }
        else if (nums[mid] == 1)
            mid++;                          // sirf mid++
        else if (nums[mid] == 2) {
            swap(nums[mid], nums[high]);
            high--;                         // ★ mid++ NAHI: high se aaya element unknown, dobara check
        }
    }
}
```

</details>

**Milte-julte (mann ho to):** LC-2161 Partition Array According to Given Pivot



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): SORT BY PARITY, do ungli aamne-saamne ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: left pe odd aur right pe even ho tabhi swap, phir dono andar.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ SORT ARRAY BY PARITY (LC-905)

**SAWAAL**

Ek array diya hai.
Saare even number pehle aur saare odd number baad me rakhne hain.
Even aapas me ya odd aapas me kis order me hain, isse farak nahi padta.

**Example 1**
```
Input:  nums = [3,1,2,4]
Output: [2,4,3,1]   (ya [4,2,1,3], koi bhi jisme even pehle)
Kyun:   even: 2, 4.  odd: 3, 1.
        pehle dono even, phir dono odd. even / odd ka aapas ka order kuch bhi chalega.
```

**Example 2**
```
Input:  nums = [0]
Output: [0]
Kyun:   0 even hai, akela hai. waisa hi.
```

**Example 3**
```
Input:  nums = [1,2]
Output: [2,1]
Kyun:   2 even, aage. 1 odd, peeche.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SORT COLORS se milta-julta, par iski apni trick.
- Sort colors me teen hisse the, teen ungli. Yahan kitne hisse, to kitni ungli kaafi?
- copy pe [1,3,2,4] chala: kis jodi pe adla-badli ki, aur kis pe sirf ek ungli hili?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> index :  0   1   2   3
> nums  :  3   1   2   4                       jawab 4 2 1 3   (even pehle, order koi bhi)
>
> int left = 0,  right = nums.size() - 1;
>
> while (left < right)
>
>     if (nums[left] % 2 != 0 && nums[right] % 2 == 0)
>         swap(nums[left], nums[right]);       3 aur 4:   4  1  2  3.    1 aur 2:   4  2  1  3
>         left++;
>         right--;
>
>     else if (nums[left] % 2 == 0)
>         left++;                              left pe even pehle se sahi
>
>     else
>         right--;                             right pe odd pehle se sahi
>
> return nums;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> nums :  3   1   2   4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> even 2, 4 pehle, odd 3, 1 baad  ->  jaise [4, 2, 1, 3]  (koi bhi order, bas even pehle)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> left 0 (3 odd)   right 3 (4 even)   dono galat jagah -> badlo   [4, 1, 2, 3]
> left 1 (1 odd)   right 2 (2 even)   ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Badli kab ki? Sirf tab jab left pe odd aur right pe even. Left pe even hota to kya karte? Right pe odd hota to?
> 2. Left pe even aur right pe odd: dono pehle se sahi jagah. Tab bhi badal diya to kya bigda?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **left odd + right even -> swap, dono andar.**
> - **left even -> `left++`, warna `right--`.**
> - **TRAP:** left even + right odd = dono sahi, swap MAT.
>
> </details>
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> Khaas lines:
> ```
> Sort Array By Parity (LC-905)
> int left = 0;
> int right = nums.size() - 1;
> while (left < right) {
>     if (nums[left] % 2 != 0 && nums[right] % 2 == 0) {     (left pe odd AUR right pe even, dono galat jagah tabhi swap)
>         swap(nums[left], nums[right]);
>         left++;
>         right--;
>     }
>     else if (nums[left] % 2 == 0)                          (left pe pehle se even)
>         left++;
>     else                                                   (right pe pehle se odd)
>         right--;
> }
> return nums;
> ```
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> sortArrayByParity(vector<int> nums) {   // even pehle, odd baad (aapas ka order koi bhi)
    int left = 0;
    int right = nums.size() - 1;
    while (left < right) {
        if (nums[left] % 2 != 0 && nums[right] % 2 == 0) {   // dono galat jagah -> swap + dono andar
            swap(nums[left], nums[right]);
            left++;
            right--;
        }
        else if (nums[left] % 2 == 0)       // left even = sahi -> left aage
            left++;
        else                                // warna right peeche
            right--;
    }                                       // ★ TRAP: left even + right odd = dono sahi, swap MAT
    return nums;
}
```

</details>

**Milte-julte (mann ho to):** LC-922 Sort Array By Parity II


<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): IS SUBSEQUENCE, match hua to dono aage, warna sirf j ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: s[i] == t[j] pe dono aage, warna sirf j aage; ant me i ne poori s paar ki to true.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ IS SUBSEQUENCE (LC-392)

**SAWAAL**

Do string s aur t di hain.
Batao ki kya t me se kuch character hata ke (baaki ka order badle bina) s ban sakti hai.
true ya false lautao.

**Example 1**
```
Input:  s = "abc", t = "ahbgdc"
Output: true
Kyun:   t :  a  h  b  g  d  c
             a     b        c
        h, g, d hatao -> "abc". a..b..c t me usi order me mil gaye.
```

**Example 2**
```
Input:  s = "axc", t = "ahbgdc"
Output: false
Kyun:   'x' t me hai hi nahi. kuch bhi hatao, "axc" nahi banegi.
```

**Example 3**
```
Input:  s = "", t = "ahbgdc"
Output: true
Kyun:   t ke saare character hata do, khaali string ban gayi.
```

**Example 4**
```
Input:  s = "acb", t = "abc"
Output: false
Kyun:   a, c, b teeno t me hain, par t me 'b' pehle aata hai, 'c' baad me.
        hatane se order nahi badalta, to "acb" nahi ban sakti.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (i s pe, j t pe)
>
> ```
> s :  a   b   c
> t :  a   h   b   g   d   c                   jawab true
>
> int i = 0,  j = 0;
>
> while (i < s.size() && j < t.size())         koi ek khatam, ruko
>
>     if (s[i] == t[j])
>         i++;                                 a a mila, dono aage
>         j++;
>     else
>         j++;                                 b vs h: sirf t aage, b abhi bhi dhoondhna hai
>
> if (i >= s.size())
>     return true;                             a, b, c teeno mil gaye, i = 3
> return false;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> s :  a   b   c
> t :  a   h   b   g   d   c
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> t me a..b..c usi order me mil gaye (h, g, d hatao)  ->  true
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> s 'a'   t 'a'   mila -> dono aage
> s 'b'   t 'h'   nahi mila -> kaunsi ungli aage?
> s 'b'   t 'b'   mila -> dono aage
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 'b' aur 'h' nahi mile. 'b' ab bhi dhoondhna hai: s ki ungli aage gayi ya wahin ruki?
> 2. s ka 'c' t ke aakhri 'c' se mila, ab s khatam. Loop kab ruke, aur ant me kis cheez se pata chala ki true?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **mila -> `i++`, `j++`. Nahi mila -> sirf `j++`.**
> - **`while (i < s.size() && j < t.size())`:** koi EK khatam, ruko.
> - **ant me `i == s.size()` -> true** (s ke saare character mil gaye).
>
> </details>
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> Khaas lines:
> ```
> Is Subsequence (LC-392)
> int i = 0, j = 0;                                  (i s pe, j t pe)
> while (i < s.size() && j < t.size()) {
>     if (s[i] == t[j]) {
>         i++;
>         j++;
>     }
>     else
>         j++;
> }
> if (i >= s.size())                                 (s poori paar = mili)
>     return true;
> return false;
> ```
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool isSubsequence(string s, string t) {    // s, t me order se hai? beech ke char skip chalega
    int i = 0, j = 0;                       // i -> s, j -> t
    while (i < s.size() && j < t.size()) {  // koi ek khatam -> ruko
        if (s[i] == t[j]) {                 // char mila -> dono aage
            i++;
            j++;
        }
        else                                // ★ nahi mila -> sirf t aage
            j++;
    }
    if (i >= s.size())                      // s ke saare char order me mil gaye
        return true;
    return false;
}
```

</details>

**Milte-julte (mann ho to):** LC-792 Number of Matching Subsequences · LC-2486 Append Characters to String to Make Subsequence



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): TRAPPING RAIN WATER, chhoti DEEWAR pe faisla ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: jo deewar chhoti (height[left] <= height[right]) usi taraf faisla; leftMax bada to paani jodo, warna leftMax badlo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ TRAPPING RAIN WATER (LC-42)

**SAWAAL**

height[] me buildings ki height di hai, har building ki width 1 hai.
Baarish ke baad buildings ke beech ke gaddhon me kul kitna paani rukega, wo lautao.

**Example 1**
```
Input:  height = [4,2,0,3,2,5]
Output: 9
Kyun:   index  :  0  1  2  3  4  5
        height :  4  2  0  3  2  5
        paani  :  0  2  4  1  2  0
        har building ke upar paani = min(left ka sabse uncha, right ka sabse uncha) - apni height.
        yahan left me 4, right me 5: chhota 4 tak paani bharega. 2+4+1+2 = 9.
```

**Example 2**
```
Input:  height = [0,1,0,2,1,0,1,3,2,1,2,1]
Output: 6
Kyun:   index  :  0  1  2  3  4  5  6  7  8  9  10  11
        height :  0  1  0  2  1  0  1  3  2  1  2   1
        paani  :  0  0  1  0  1  2  1  0  0  1  0   0
        1+1+2+1+1 = 6.
```

**Example 3**
```
Input:  height = [2,0,2]
Output: 2
Kyun:   beech ka 0, dono taraf 2 ki deewar. 2 - 0 = 2 paani.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - 23-Sep grill: pattern me stack / histogram bol diya ("maine mix kar diya stack ka, bol diya histogram"). Trapping = har gaddhe ka paani JODO, two pointer + leftMax / rightMax. Histogram = sabse bada EK block, stack. 1-Dec ko ulta bhi hua (histogram sun ke trapping pe gaya).
>
> **PEHCHAAN KAISE:** sahi jawab 9. Har index ke upar paani likh:
>
> ```
> height :  4   2   0   3   2   5
> paani  :  0   2   4   1   2   0
> ```
>
> - Sawaal in sabka JOD maang raha hai, ya sabse bada EK block?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - JOD = Trapping, two pointer + leftMax / rightMax.
> - Sabse bada EK block hota to Histogram, stack.
>
> </details>
>
> **JAAL: faisla DEEWAR pe kyun, max pe kyun nahi?** test case: height = [4, 1, 4, 1]   (sahi jawab: 3)
> ```
> leftMax <= rightMax pe faisla kiya:
> left 0, right 3   max 0 aur 0   left ka 4 niptaya     leftMax = 4     left = 1
> left 1, right 3   max 4 aur 0   right ka 1 niptaya    rightMax = 1    right = 2
> left 1, right 2   max 4 aur 1   right ka 4 niptaya    rightMax = 4    right = 1
> left 1, right 1   ruk gaya  ->  ans = 0   (GALAT)
> ```
>
> Dono ungli index 1 pe mili. Wahi 3 paani tha, kabhi gina hi nahi. Ab deewar dekh ke chala:
>
> - Dono ungli kahan milti hain?
> - Wahan paani ho sakta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Index 2 pe milti hain, height 4 (neeche ka board dekh).
> - Nahi, wo sabse unchi deewar hai, uske upar paani nahi.
> - Isliye faisla `height[left] <= height[right]` pe.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: height = [4, 1, 4, 1]</b> (chhoti deewar wali ungli hilti)</summary>
>
> ```
> KADAM 1    deewar 4 <= 1 nahi   ->   right wali taraf ka faisla
>            rightMax 0 > 1 nahi   ->   nayi deewar, rightMax = 1,   ans = 0
>            pehle                             ab
>            4      1      4      1            4      1      4      1
>            ^                    ^            ^             ^
>            left                 right        left          right
>            left 0 pe hi KHADA,  right 3 se 2
>
> KADAM 2    deewar 4 <= 4   ->   left wali taraf ka faisla
>            leftMax 0 > 4 nahi   ->   nayi deewar, leftMax = 4,   ans = 0
>            pehle                             ab
>            4      1      4      1            4      1      4      1
>            ^             ^                          ^      ^
>            left          right                      left   right
>            left 0 se 1,  right 2 pe hi KHADA
>
> KADAM 3    deewar 1 <= 4   ->   left wali taraf ka faisla
>            leftMax 4 > 1   ->   paani = 4 - 1 = 3,   ans = 3
>            pehle                             ab
>            4      1      4      1            4      1      4      1
>                   ^      ^                                 ^
>                   left   right                             left
>                                                            right
>            left 1 se 2,  right 2 pe hi KHADA
>
> KADAM 4    left aur right dono index 2 pe, loop khatam
>
> ans = 3
> ```
>
> </details>



**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> index :  0  1  2  3          (har number = building ki height, har building 1 chaudi)
> height:  4  1  4  1          jawab 3
>
> 4 |  #     #                 index 1: left 4, right 4, zameen 1  ->  paani 3
> 3 |  #     #                 index 3: right me deewar nahi, beh jaata
> 2 |  #     #
> 1 |  #  #  #  #
>   +------------
>      0  1  2  3
>
> n = height.size()
> left = 0,  right = n - 1,  leftMax = 0,  rightMax = 0,  ans = 0
>
> while (left < right)
>     if (height[left] <= height[right])     faisla DEEWAR pe, leftMax / rightMax pe nahi
>         if (leftMax > height[left])
>             ans += leftMax - height[left]; index 1:  4 - 1 = 3
>         else
>             leftMax = height[left];
>         left++;
>     else                                   wahi sab right pe
>         if (rightMax > height[right])
>             ans += rightMax - height[right];
>         else
>             rightMax = height[right];
>         right--;
>
> return ans;
> ```
>
> <details><summary>BRUTE se kaise nikla (dry run ke baad khol)</summary>
>
> - **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [0,1,0,2,1,0,1,3,2,1,2,1] me index 5 (height 0) pe khade ho: paani kitna rukega? kis-kis ko dekhna pada, kis taraf? pehle bar (index 0) pe kya? har bar pe yahi dobara karoge to kitna kaam? kya pehle se rakh loge?
> - **BRUTE SE KAISE NIKLA** (Arpan, 5-Dec): har bar pe khade ho -> peeche sabse oonchi building, aage sabse oonchi building, dono ka min - apni height = paani ([0,1,0,2,1,0,1,3,2,1,2,1] me index 5: peeche 2, aage 3, min 2, 2 - 0 = 2). Pehla bar: left deewar nahi, paani beh jaata. Har bar pe peeche / aage dobara dhoondhna bekaar -> do array (leftMax, rightMax), ya do variable leftMax / rightMax + do pointer: chhoti taraf chalo, ans += max - apni height.
>
> </details>

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **leftMax / rightMax kyun:** ek bar pe paani uski left aur right ki sabse oonchi deewar se tay hota.
> - **ek hi round me ek bar kyun:** chhoti taraf ki had pakki ho chuki, doosri taraf badi deewar khadi hai.
> - **jodna kyun, max nahi:** har gaddhe ka paani chahiye, sabse bada ek nahi.

> [!IMPORTANT]
> **Sawaal:** do pointer me har kadam pe sirf EK taraf ka paani gin ke aage badh jaate hain, doosri taraf poori
> dekhi bhi nahi. Ye SAFE kyun hai, galat jawab kyun nahi aata?
>
> **Jawab:** jis taraf ki DEEWAR chhoti, wahi taraf niptao -- doosri taraf ek badi deewar pakki khadi hai,
> to had isi chhoti taraf ke max se tay hoti.
>
> e.g. leftMax = 2, rightMax = 3: left wale bar pe paani = 2 - height. Right me beech me kuch bhi ho, kam se kam
> 3 ki deewar to hai hi, to had 2 hi rahegi.
>
> **★ MILNE KI JAGAH:** dono pointer jahan milte, wo cell kabhi process nahi hota. Deewar dekh ke chalne se
> badi deewar apni jagah rukti -> dono SABSE UNCHI deewar pe milte, jahan paani hota hi nahi.

<details><summary>purana galat code (24-Sep theek kiya) (dry run ke baad khol)</summary>

```
★ 24-Sep THEEK KIYA (Arpan ka apna code):
★ PURANA (GALAT) jo yahan likha tha: faisla `leftMax <= rightMax` pe, leftMax=height[0] se shuru
(REFRESH pehle, ADD baad).
max abhi current deewar ko shaamil kiye bina -> milne ki jagah galat -> ek khamba chhoot jaata.
[4,1,4,1] pe 0 (sahi 3) · [4,5,3,1,4,4] pe 3 (sahi 4). 12 test pass the, random input pe ~1/5 galat.
```

</details>

**Bar ke upar paani ka formula**

> [!IMPORTANT]
> bar i ke upar paani = min(leftMax[i], rightMax[i]) - height[i]   (min: chhoti side se bah jaata)
> O(n) space wala: leftMax[] aage se, rightMax[] peeche se, ans += min(..) - height[i]

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int trap(vector<int> &height) {             // O(1) space, two pointer
    int n = height.size();
    int left = 0, right = n - 1;
    int leftMax = 0, rightMax = 0, ans = 0; // max 0 se: abhi koi deewar dekhi nahi; empty -> 0
    while (left < right) {                  // < : milne wali cell sabse unchi deewar, uspe paani nahi
        if (height[left] <= height[right]) {    // ★ DEEWAR pe faisla, max pe NAHI ([4,1,4,1] -> 3)
            if (leftMax > height[left])     // ★ chhoti deewar wali taraf niptao: doosri taraf badi pakki
                ans += leftMax - height[left];  // chhota -> paani
            else
                leftMax = height[left];     // bada -> nayi deewar
            left++;
        }
        else {
            if (rightMax > height[right])
                ans += rightMax - height[right];   // chhota -> paani (rightMax tak)
            else
                rightMax = height[right];   // bada -> nayi deewar
            right--;
        }
    }
    return ans;
}
```

</details>

> [!NOTE]
> Ungli hilane wali chaal (chhoti deewar wali ungli andar) upar CONTAINER (LC-11) me bhi hai.

<details><summary>TASVEER + DRY RUN: [4,2,0,3,2,5] -> 9 (dry run ke baad khol)</summary>

```
height 5 |                 #
height 4 |  #  ~  ~  ~  ~  #        # = deewar (building)
height 3 |  #  ~  ~  #  ~  #        ~ = ruka paani
height 2 |  #  #  ~  #  #  #
height 1 |  #  #  ~  #  #  #
         +-------------------
   index    0  1  2  3  4  5
   height   4  2  0  3  2  5
   paani    0  2  4  1  2  0   = 9   (har khambe pe: kitne ~ uske upar)

tere code se (left=0, right=5, leftMax=0, rightMax=0, ans=0):

kadam  left right  h[left] <= h[right]?   andar kya hua                      leftMax  ans
  1     0    5      4 <= 5  haan          leftMax 0 > 4 ? nahi -> nayi deewar    4      0
  2     1    5      2 <= 5  haan          4 > 2 ? haan -> paani 4 - 2 = 2        4      2
  3     2    5      0 <= 5  haan          4 > 0 ? haan -> paani 4 - 0 = 4        4      6
  4     3    5      3 <= 5  haan          4 > 3 ? haan -> paani 4 - 3 = 1        4      7
  5     4    5      2 <= 5  haan          4 > 2 ? haan -> paani 4 - 2 = 2        4      9
        5    5      left < right nahi -> ruko (5 wali sabse unchi deewar pe mile, uspe paani nahi)

paani leftMax se kyun kata: right pe 5 wali badi deewar pakki khadi hai, to paani us taraf nahi bahega;
  had chhoti taraf (left ki sabse unchi = 4) se tay hoti -> paani = 4 - apni height.
rightMax 0 hi raha: right wali deewar 5 hamesha badi thi, else wala hissa ek baar bhi nahi chala.
```

</details>

**Milte-julte (mann ho to):** LC-11 Container With Most Water · LC-407 Trapping Rain Water II (2D, dhaancha alag)



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): PALINDROMIC SUBSTRINGS, har index se beech se bahar phailo ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har i pe do baar solve (odd ek mid, even do mid), aur jab tak dono taraf same tab tak bahar phailo, har baar count++.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ PALINDROMIC SUBSTRINGS (LC-647)

**SAWAAL**

Ek string di hai. Usme kitni substrings (lagaatar character) palindrome hain, wo gino.
Akela character bhi palindrome gina jaata hai,
aur alag jagah wali same substring alag gini jaati hai.

**Example 1**
```
Input:  s = "aaa"
Output: 6
Kyun:   length 1: a, a, a        -> 3
        length 2: aa, aa         -> 2   (index 0-1 aur 1-2, alag jagah = alag gine)
        length 3: aaa            -> 1
        3 + 2 + 1 = 6.
```

**Example 2**
```
Input:  s = "abc"
Output: 3
Kyun:   sirf akele character a, b, c palindrome. ab, bc, abc nahi. = 3.
```

**Example 3**
```
Input:  s = "abba"
Output: 6
Kyun:   akele: a, b, b, a -> 4.  "bb" -> 1.  "abba" -> 1.
        ab, ba, abb, bba nahi. 4 + 1 + 1 = 6.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> Substring lagaatar hai, skip nahi, to choice (recursion) nahi. Tera nikala: odd length ka ek mid, even ke do mid (`"abba"` me `bb` centre).
>
> - 18-Sep grill (LC-5 Longest Palindromic Substring, "babad" -> "bab"): "SW + anagram" bola. Palindrome window badhne pe kabhi banta kabhi tootta, chhota kab karna koi niyam nahi = SW nahi. Beech se dono taraf phailo (isi sawaal ka engine).

**SAAR: misaal "abcba"**

```
★★ EXAMPLE (yahi yaad -> poora recall):   "abcba"
    a  b  c  b  a
          ^            "c"        <- center se shuru
       ^  ^  ^         "bcb"      <- ek kadam phaila (b==b)
    ^  ^  ^  ^  ^      "abcba"    <- aur phaila (a==a)
    => ek hi center se 3 palindrome mile -> har phailav pe count++
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (har index ko beech maan ke dono taraf phailo)
>
> ```
> index :  0   1   2
> s     :  a   a   a                           jawab 6
>
> solve(i, j, s, count):                       count me &, warna bahar badhta hi nahi
>
>     while (i >= 0 && j < s.size() && s[i] == s[j])      range PEHLE, phir milao
>         i--;
>         j++;
>         count++;                             har phailav ek naya palindrome
>
>
> int count = 0;
> for (int i = 0; i < s.size(); i++)
>     solve(i, i, s, count);                   beech me EK:   i = 1 pe  "a"  phir  "aaa"
>     solve(i, i + 1, s, count);               beech me DO:   i = 0 pe  "aa"
>
> return count;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1  2
> s    :  a  a  a
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> a, a, a (3)  +  "aa", "aa" (2)  +  "aaa" (1)  =  6
> ```
>
> **▸ VIDEO WALI TASVEER** (MIK, "aaaa", index 0-3)
>
> ```
> odd  (beech me EK):   a  a [a] a       i = beech     -> solve(i, i)
> even (beech me DO):   a [a  a] a       i, j = beech  -> solve(i, i + 1)
>
> dono me:   <- i      j ->     (jab tak dono same, bahar phailo)
> ```
>
> **▸ CODE KI TARAH CHAL** (har index ko beech maan ke dono taraf phail)
>
> ```
> beech 0     'a'    -> palindrome, left me kuch nahi, ruko
> beech 0-1   "aa"   -> palindrome
> beech 1     'a'    -> palindrome, phaila 0..2 "aaa" -> palindrome. ginti kab-kab badhi?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Index 1 (akela) se kitni baar phaila aur kitne palindrome mile? Ginti har phailav pe badhegi, ya phailna rukne ke baad ek baar?
> 2. Index 2-3 ke beech: index 3 hai hi nahi. Pehle `s[2] == s[3]` padha aur range baad me dekhi, to?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har index pe do beech:** ek character wala `solve(i, i)`, do character wala `solve(i, i + 1)`.
> - **`while (i >= 0 && j < s.size() && s[i] == s[j])`:** range PEHLE, phir milao. Har match pe `count++` (ant me ek baar nahi).
> - **`int &count`:** phailne ka kaam alag function me, bina `&` bahar wali ginti badhti hi nahi.
>
> </details>
>
> </details>

> [!IMPORTANT]
> **★ ARPAN-LINE (jisse ye derive hua):** "beech wala khada ho ke dono taraf poochta --
> 'tum dono same ho? aa jao mere paas'. same hue -> palindrome bana -> phir agli jodi se poochta."

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> Khaas lines:
> ```
> Palindromic Substrings (LC-647)
> void solve(int i, int j, const string &s, int &count) {     (& zaroori, warna bahar wali ginti badhti hi nahi)
>     while (i >= 0 && j < s.size() && s[i] == s[j]) {
>         i--;
>         j++;
>         count++;                                   (har phailav pe ek naya palindrome)
>     }
> }
>
> int count = 0;
> for (int i = 0; i < s.size(); i++) {
>     solve(i, i, s, count);                         (odd: ek beech, "aba")
>     solve(i, i + 1, s, count);                     (even: do beech, "abba")
> }
> return count;
> ```
>
> **JAAL: while me sirf `s[i] == s[j]` rakha to?** test case: s = "aaa", solve(0, 0)
> ```
> i = 0, j = 0    a == a    count = 1    phailo  ->  i = -1, j = 1
> i = -1          s[-1] padhne chale, string ke bahar
> ```
>
> - `s[i] == s[j]` se PEHLE left edge pe kya dekhoge?
> - Right edge pe kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Left: `i >= 0`.
> - Right: `j < s.size()`.
> - Dono edge pehle, character baad me: `while (i >= 0 && j < s.size() && s[i] == s[j])`.
>
> </details>
>
> **JAAL: `count++` loop ke andar kyun?** "abcba", beech wale c se phailo: "c", "bcb", "abcba".
>
> - Ek hi beech se kitne palindrome mile?
> - Loop ke baad ek `count++` ne kitne gine?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 mile.
> - Gina sirf 1. Isliye `count++` while ke ANDAR, har phailav pe.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: s = "aaa"</b> (i left jaata, j right jaata, har phailav pe count++)</summary>
>
> ```
> KADAM 1    solve(0, 0):   "a" palindrome   ->   count = 1
>            pehle                     ab
>            a   a   a                 a   a   a
>            ^                             ^
>            i                             j
>            j                         (i = -1, bahar)
>            i 0 se -1,  j 0 se 1
>            bahar nikle, ye call khatam
>
> KADAM 2    solve(0, 1):   "aa" palindrome   ->   count = 2
>            pehle                     ab
>            a   a   a                 a   a   a
>            ^   ^                             ^
>            i   j                             j
>                                      (i = -1, bahar)
>            i 0 se -1,  j 1 se 2
>            bahar nikle, ye call khatam
>
> KADAM 3    solve(1, 1):   "a" palindrome   ->   count = 3
>            pehle                     ab
>            a   a   a                 a   a   a
>                ^                     ^       ^
>                i                     i       j
>                j
>            i 1 se 0,  j 1 se 2
>
> KADAM 4    wahi call, aur phailo:   "aaa" palindrome   ->   count = 4
>            pehle                     ab
>            a   a   a                 a   a   a
>            ^       ^                 (i = -1, bahar)
>            i       j                 (j = 3, bahar)
>            i 0 se -1,  j 2 se 3
>            bahar nikle, ye call khatam
>
> KADAM 5    solve(1, 2):   "aa" palindrome   ->   count = 5
>            pehle                     ab
>            a   a   a                 a   a   a
>                ^   ^                 ^
>                i   j                 i
>                                      (j = 3, bahar)
>            i 1 se 0,  j 2 se 3
>            bahar nikle, ye call khatam
>
> KADAM 6    solve(2, 2):   "a" palindrome   ->   count = 6
>            pehle                     ab
>            a   a   a                 a   a   a
>                    ^                     ^
>                    i                     i
>                    j                 (j = 3, bahar)
>            i 2 se 1,  j 2 se 3
>            bahar nikle, ye call khatam
>
> KADAM 7    solve(2, 3):   j = 3 pehle se bahar   ->   count wahi 6
>
> count = 6
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
void solve(int i, int j, const string &s, int &count) {   // ★ &count : warna bahar count badhta hi nahi
    while (i >= 0 && j < s.size() && s[i] == s[j]) {   // range check PEHLE, phir s[i]==s[j]
        i--;                                // dono taraf phailo
        j++;
        count++;                            // ★ HAR match = ek naya palindrome (ant me ek baar nahi)
    }
}

int countSubstrings(string s) {
    int count = 0;
    for (int i = 0; i < s.size(); i++) {    // n odd center + (n-1) even center
        solve(i, i, s, count);              // odd: center ek char (khud bhi palindrome)
        solve(i, i + 1, s, count);          // even: i+1 == n bhi theek, while me j < n pehle check
    }
    return count;                           // O(n²), O(1); DP nahi: substring contiguous, choice nahi
}
```

</details>

**Milte-julte (mann ho to):** LC-5 Longest Palindromic Substring

