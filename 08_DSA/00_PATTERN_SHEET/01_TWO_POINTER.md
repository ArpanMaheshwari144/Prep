## PATTERN 1 — TWO POINTER


> [!IMPORTANT]
> **BROAD IDEA:** do pointer (dono taraf se, ya slow-fast) -> ek saath move karke O(n).
>
> **KAB:** array SORTED hai aur do number ki jodi chahiye · ya array me IN-PLACE kuch hatana / aage karna hai

**★ MILTE-JULTE** (container / trapping / histogram): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE A dekh.



████████████████████████████████

#### ── FAMILY: slow/fast OVERWRITE (fast scan, rakhne wala slow pe; teeno same skeleton) ──

### ▸ MOVE ZEROES (LC-283)

**SAWAAL** Ek array diya hai. Saare 0 ko array ke end me bhejna hai, aur baaki numbers jis kram me the usi kram me rehne chahiye. Naya array nahi banana, isi array me badlaav karna hai (in-place).

- **e.g.** `[0,1,0,3,12] -> [1,3,12,0,0]`
- **kyun:** non-zero 1,3,12 usi kram me aage aa gaye, dono 0 peeche
- **aur e.g.** `[0] -> [0]` · `[4,0,5,0,0,6] -> [4,5,6,0,0,0]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [0,1,0,3] likh, neeche index
> 2. do ungli bana, slow aur fast. dono shuru me kis khaane pe? likh
> 3. fast ko ek-ek khaana chala, har khaane pe dekh: 0 hai ya nahi?
> 4. non-zero mila to nums[slow] aur nums[fast] ki adla-badli kar, naya array likh. slow kab hile, swap se pehle ya baad? dono kram chala
> 5. har kadam fast ka khaana likh: 0 wale khaane pe fast hila ya atka? fast++ kis line me aana chahiye? dekh
> 6. har swap ke baad dekh slow kis khaane pe khada hai, wahan kya hai? ant ka array likh: 0 kahan pahunche?
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `fast++` `if` ke andar
>   **Copy pe:** nums = [0,1]: fast 0 pe 0 mila, if chala hi nahi. ab fast ko aage kisne badhaya? copy pe ungli hilao, dekh kya hota.
> - Pehle likha tha: `slow++` swap se pehle
>   **Copy pe:** nums = [0,1]: fast 1 pe 1 mila. pehle slow badhao, phir swap(nums[slow], nums[fast]) karke array likho. 1 aage aaya? dekh kaunsa kram 1 ko khaana 0 pe bhejta.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `fast++` `if` ke andar  ->  **Sahi:** `fast++` `if` ke bahar, har baar  **Kyun:** 0 mila to `fast` aage hi nahi badhta, loop atak jaata.
> - `slow++` swap se pehle  ->  **Sahi:** pehle `swap`, phir `slow++`  **Kyun:** non-zero apni jagah lag gaya tabhi `slow` aage.
>
> </details>

**CODE**
```cpp
void moveZeroes(vector<int> &nums) {
    int slow = 0;                           // slow = agli jagah jahan non-zero rakhna hai
    int fast = 0;                           // fast = scan karta
    while (fast < nums.size()) {
        if (nums[fast] != 0) {
            swap(nums[slow], nums[fast]);   // ★ swap PEHLE
            slow++;                         // ★ slow++ BAAD: non-zero apni jagah lag gaya tabhi aage
        }
        fast++;                             // fast++ har baar (if ke BAHAR)
    }
}
```

**Milte-julte (mann ho to):** LC-2460 Apply Operations to an Array · LC-1089 Duplicate Zeros



████████████████████████████████

### ▸ REMOVE DUP (SORTED) (LC-26)

**SAWAAL** Ek SORTED array diya hai jisme kuch number dohraye gaye hain. Har number sirf ek baar rakhna hai, isi array me (in-place). Kitne unique number bache (k), wo lautao. Array ke pehle k khaane me wahi unique number hone chahiye.

- **e.g.** `[0,0,1,1,1,2,2,3,3,4] -> k=5, [0,1,2,3,4,...]`
- **kyun:** alag numbers sirf 0,1,2,3,4 = 5. sorted hai to dohra hamesha bagal me hota
- **aur e.g.** `[1,1,2] -> k=2, [1,2,...]` · `[1,2,3] -> k=3, [1,2,3]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MOVE ZEROES ka bhai.
- Move zeroes me fast ne 0 chhoda aur non-zero slow pe rakha. Yahan fast kise chhodega, aur "naya number" kis se milake pehchanoge?
- copy pe [1,1,2] chala: naya number mila tab slow kis khaane pe khada hai, wahan likhne se kya mitega?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [1,1,2,3] likh, neeche index
> 2. pehla number khud unique hai, wahi apni jagah. slow ki ungli usi pe rakh; fast kahan se? likh
> 3. fast chala: nums[fast] naya hai ya dohra, kis khaane ke number se milaoge? (slow abhi kis pe khada hai?) likh
> 4. naya mila (2): slow jis khaane pe khada hai wahin likha to kaunsa number mita? ab pehle slow ek aage karke likh. dono kram chala, kaunsa sahi?
> 5. fast ko ant tak chala, har kadam array likh
> 6. ant me unique kitne gin, slow kis index pe khada likh. dono me kya rishta, kya lautana? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: pehle `nums[slow] = nums[fast]`, phir `slow++` (move zeroes wala kram)
>   **Copy pe:** nums = [1,2]: fast 1 pe 2 naya. pehle nums[slow] = 2 likho, phir slow++. ab khaana 0 pe kya hai, 1 kahan gaya? dekh kaunsa kram 1 ko bachata.
> - Pehle likha tha: `return slow`
>   **Copy pe:** nums = [1,2]: ant me slow kitna, aur unique number kitne the? slow index hai ya ginti, dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - pehle `nums[slow] = nums[fast]`, phir `slow++` (move zeroes wala kram)  ->  **Sahi:** pehle `slow++`, phir `nums[slow] = nums[fast]`  **Kyun:** `slow` last unique pe khada hai, pehle likha to wahi unique mit jaata.
> - `return slow`  ->  **Sahi:** `return slow + 1`  **Kyun:** `slow` index hai, ginti nahi.
>
> </details>

**CODE**
```cpp
int removeDuplicates(vector<int> &nums) {
    int slow = 0;                           // slow = last UNIQUE ka index; 0 se: pehla khud unique
    int fast = 0;
    while (fast < nums.size()) {
        if (nums[slow] != nums[fast]) {     // naya unique mila (compare nums[slow] se)
            slow++;                         // ★ slow++ PEHLE: duplicate slot pe (move zeroes se ULTA)
                                            //   e.g. [1,1,2]  (sahi: nums = [1,2,..], jawab 2):
                                            //     shuru: slow=0 (nums[0] = 1)
                                            //     fast=1 (1): same -> kuch nahi
                                            //     fast=2 (2): naya -> slow++ -> slow=1, nums[1] = 2 -> [1,2,2]
                                            //     ulta (pehle likho, phir slow++): nums[0] = 2 -> [2,1,2], pehla 1 mit gaya (GALAT)
            nums[slow] = nums[fast];        // overwrite BAAD
        }
        fast++;                             // fast har baar
    }
    return slow + 1;                        // ★ unique count = slow + 1 (slow index hai)
}
```

**Milte-julte (mann ho to):** LC-80 Remove Duplicates from Sorted Array II



████████████████████████████████

### ▸ REMOVE ELEMENT (LC-27)

**SAWAAL** Ek array aur ek number val diya hai. Array me se val ke saare number hatane hain, isi array me (in-place). Kitne number bache (k), wo lautao. Pehle k khaane me val nahi hona chahiye, unka kram kuch bhi chalega.

- **e.g.** `[0,1,2,2,3,0,4,2], val=2 -> k=5, {0,1,3,0,4}`
- **kyun:** teen 2 hate, baaki 5 bache
- **aur e.g.** `[3,2,2,3], val=3 -> k=2, {2,2}` · `[1], val=1 -> k=0`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MOVE ZEROES aur REMOVE DUP ka bhai.
- Move zeroes me 0 chhoda, yahan val chhodna hai. Remove dup me slow kis cheez pe khada rehta tha, yahan kis pe khada rahega?
- copy pe [3,2,2,3], val = 3 chala: ant me slow ki value aur bache number ki ginti, dono likh ke milao.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [3,2,2,3], val = 3 likh, neeche index, val wale khaanon pe gola
> 2. slow aur fast shuru me kahan? likh
> 3. fast chala: val nahi hai (2) to use slow wale khaane me likh. abhi slow wale khaane me kya pada tha, kuch kaam ka mita? dekh
> 4. ab slow hila. remove dup se milao: wahan likhne se pehle slow kyun hilaya tha, yahan kyun nahi? dekh slow kis cheez pe khada rehta hai
> 5. val mila to kaunsi ungli hili? har kadam array likh, ant tak chala
> 6. ant me shuru ke kitne khaanon me val nahi? slow ki value se milao, kya lautana? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: pehle `slow++`, phir `nums[slow] = nums[fast]`
>   **Copy pe:** nums = [2,3], val = 2: fast 1 pe 3 mila. pehle slow++ karo, phir nums[slow] = 3. ab khaana 0 pe kya bacha? pehle k khaane me val hona chahiye tha kya? dekh.
> - Pehle likha tha: `return slow + 1` (remove dup jaisa)
>   **Copy pe:** nums = [2,3], val = 2: ant me slow kitna, aur bache kitne (sirf 3)? slow + 1 lautaya to kitna aata? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - pehle `slow++`, phir `nums[slow] = nums[fast]`  ->  **Sahi:** pehle write, phir `slow++`  **Kyun:** `slow` = agli khaali keep-jagah, pehle wahan likho.
> - `return slow + 1` (remove dup jaisa)  ->  **Sahi:** `return slow`  **Kyun:** yahan `slow` khud hi ginti k hai.
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-203 Remove Linked List Elements



████████████████████████████████

#### ── FAMILY: left/right COMPARE-CONVERGE (dono chhor se andar, har step compare) ──

### ▸ VALID PALINDROME (SIMPLE)

**SAWAAL** Ek string di hai jisme sirf chhote akshar (lowercase) hain. Batao ki ye aage se aur peeche se ek jaisi padhi jaati hai ya nahi (palindrome). true ya false lautao.

- **e.g.** `"racecar" -> true   "abca" -> false`
- **kyun:** abca: pehla 'a' = aakhri 'a', par 'b' != 'c'
- **aur e.g.** `"a" -> true` · `"ab" -> false`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "abca" likh, neeche index, size gin ke likh
> 2. left kahan se shuru? right aakhri akshar pe: uska index size se nikaal
> 3. left aur right ke akshar milao; same to dono ek kadam andar, naye khaane likh
> 4. mismatch mila to kya lautana? likh
> 5. "aba" pe bhi chala: left aur right ek hi khaane pe aa gaye to? kab rukna? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `right = s.size()`
>   **Copy pe:** s = "ab": size kitna? neeche index 0 1 likho. right = size rakha to right ki ungli kis khaane pe? wahan koi akshar hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `right = s.size()`  ->  **Sahi:** `right = s.size() - 1`  **Kyun:** aakhri index `size - 1` hai, `size` pe string ke bahar padhta.
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-9 Palindrome Number · LC-2108 Find First Palindromic String in the Array



████████████████████████████████

### ▸ VALID PALINDROME (FULL, LC-125)

**SAWAAL** Ek string di hai jisme kuch bhi ho sakta hai: space, comma, bade akshar, digit. Sirf letter aur digit gino, aur bade-chhote akshar ko ek jaisa maano. Inhe gin ke string palindrome banti hai ya nahi, true ya false lautao.

- **e.g.** `"A man, a plan, a canal: Panama" -> true     "race a car" -> false`
- **kyun:** filter + lower = "amanaplanacanalpanama" (palindrome) · "raceacar" (nahi)
- **aur e.g.** `" " -> true` · `"0P" -> false`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar VALID PALINDROME (SIMPLE) ka bhai.
- Simple me har akshar gina aur mismatch pe seedha false. Yahan space, comma, bada akshar aaye to kya badlega?
- copy pe "Ab,a" chala: ',' pe ungli ka kya karoge, aur 'A' aur 'a' ko kaise milaoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "a, A" likh, har char ek khaane me, index nikaal. right kis index se shuru?
> 2. left aur right chhor pe rakh
> 3. 'a' aur 'A': sawaal kehta bada-chhota ek jaisa. dono ko kaise milaoge ki same nikle? same hain to dono andar
> 4. ',' aur ' ' milte nahi: inme kaun ginti me hi nahi aata? uski ungli hila. dono letter/digit hon aur phir bhi alag, tab?
> 5. jaanch ka kram: pehle "same?" poochha ya pehle "letter/digit?", farak padta? chala ke dekh
> 6. kab rukna: left aur right ek khaane pe hon to bhi chalaana? ant tak chala, jawab dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: mismatch pe turant `return false`
>   **Copy pe:** s = "a, A": 1/2 pe ',' aur ' ' alag. turant false bola to jawab kya aaya? par ye dono letter/digit hain bhi? inhe skip karke chalao, dekh kya hota.
> - Pehle likha tha: seedha `s[left] == s[right]`
>   **Copy pe:** s = "aA": 0/1 pe 'a' aur 'A'. seedha == pe true ya false? sawaal bada-chhota ek jaisa maanne ko kehta, dono ko kya karke milaoge? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - mismatch pe turant `return false`  ->  **Sahi:** false sirf aakhri `else` me (dono alnum aur alag)  **Kyun:** mismatch wala ek char space / comma ho sakta, use pehle skip karna hai.
> - seedha `s[left] == s[right]`  ->  **Sahi:** `tolower(s[left]) == tolower(s[right])`  **Kyun:** bade-chhote akshar ek jaise maanne hain.
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-917 Reverse Only Letters



████████████████████████████████

### ▸ VALID PALINDROME II (LC-680)

**SAWAAL** Ek string di hai. Batao ki ye palindrome hai, ya zyada se zyada EK akshar hata ke palindrome ban sakti hai. true ya false lautao.

- **e.g.** `"abca" -> true    "abc" -> false`
- **kyun:** abca se 'c' hatao -> "aba". abc se koi bhi ek hatao, palindrome nahi banta
- **aur e.g.** `"aba" -> true` · `"abcca" -> true` · `"abcda" -> false`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar VALID PALINDROME (SIMPLE) ka bhai.
- Simple me pehle mismatch pe seedha false. Yahan ek akshar hata sakte ho, to pehle mismatch pe kitne raaste khulte hain?
- copy pe "abcca" chala: pehla mismatch kis index pe, aur har raaste ka bacha hissa kya bana?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "abca" likh, neeche index
> 2. left/right chhor pe; same hain to dono andar, jab tak same
> 3. pehla mismatch: left kitna, right kitna likh
> 4. ek akshar hata sakte: kaunse do raaste banenge? har raaste ka bacha hissa (naya left, naya right) likh
> 5. dono hisson pe simple palindrome wala check chala
> 6. koi ek bhi bana to jawab kya? "abc" pe bhi chala, dekh

**CODE**
```cpp
bool isPalindrome(string s, int left, int right) {   // helper: l..r palindrome hai?
    while (left <= right) {
        if (s[left] != s[right])   // ★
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
                                            //   e.g. "aab"  (sahi jawab true):
                                            //     left=0 (a), right=2 (b): alag
                                            //     left delete -> left+1..right = "ab": palindrome nahi
                                            //     right delete -> left..right-1 = "aa": palindrome -> true
                                            //     sirf left delete dekha -> false (GALAT). "baa" me ulta: wahan sirf left delete bachata
        left++;
        right--;
    }
    return true;                            // koi mismatch nahi = pehle se palindrome
}
```

**Milte-julte (mann ho to):** LC-1216 Valid Palindrome III



████████████████████████████████

### ▸ REVERSE VOWELS (LC-345)

**SAWAAL** Ek string di hai. Usme sirf vowels (a e i o u, bade bhi) ka kram ulta karna hai. Baaki saare akshar apni jagah pe hi rehne chahiye. Nayi string lautao.

- **e.g.** `"hello" -> "holle"`
- **kyun:** vowels e, o -> ulte o, e. h l l jahan the wahin
- **aur e.g.** `"leetcode" -> "leotcede"` · `"IceCreAm" -> "AceCreIm"`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar VALID PALINDROME (FULL) ka bhai.
- FULL me jo akshar ginti me nahi tha, uski ungli aage badhi. Yahan kaun ginti me nahi, aur dono ungli kaam ke akshar pe hon to milane ki jagah kya karna hai?
- copy pe "leetcode" chala: har kadam left aur right kis akshar pe ruke, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "hEllo" likh, neeche index
> 2. sawaal padh: kaun-kaun vowel hain? 'E' bada hai, us pe gola lagega? gola laga
> 3. left aur right chhor pe rakh
> 4. dono gola wale: swap kar, nayi string likh. ab kaun-kaun hile?
> 5. left pe gola nahi to kaun hile? right pe nahi to kaun?
> 6. loop kab tak: left aur right ek hi khaane pe aa gaye to kuch karne ko bacha? ant ki string likh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `while (left <= right)`
>   **Copy pe:** s = "aea": pehle swap ke baad left = right = 1. ek hi akshar ko kis se swap karoge? dekh is chakkar ki zaroorat hai kya.
> - Pehle likha tha: `isVowel` me sirf a e i o u
>   **Copy pe:** s = "Aba": 'A' pe gola lagaya? sirf chhote vowel gine to jawab kya aaya, aur sawaal kya maangta? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `while (left <= right)`  ->  **Sahi:** `while (left < right)`  **Kyun:** milte hi ruko, beech ka akela char khud se swap nahi.
> - `isVowel` me sirf a e i o u  ->  **Sahi:** bade A E I O U bhi  **Kyun:** string me bade vowel bhi ulte hone chahiye.
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-344 Reverse String · LC-541 Reverse String II



████████████████████████████████

#### ── FAMILY: left/right by-VALUE decision (sum / area ki value dekh ke kaunsa pointer chale) ──

### ▸ CONTAINER MOST WATER (LC-11)

**SAWAAL** height[] me khadi lines ki unchai di hai. Koi bhi do line chuno. Unke beech jitna paani rukega wo = chhoti line ki unchai x dono ke beech ki doori. Sabse zyada kitna paani rok sakte ho, wo lautao.

- **e.g.** `[1,8,6,2,5,4,8,3,7] -> 49`
- **kyun:** index 1 (8) aur index 8 (7): min 7 x doori 7 = 49
- **aur e.g.** `[1,1] -> 1` · `[4,3,2,1,4] -> 16`


```
unchai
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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
>
> Copy pe likh: height = [1,5,4,5] (jawab 10). Pehle khud bol: sawaal ki shart kya, uske liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> do line chunni, paani chhoti line tak hi rukta -> dono kinaaron se shuru, jo deewar chhoti use andar khiskao (wahi rok rahi). (Arpan, 5-Dec: pattern seedha dikhta, brute ki zaroorat nahi)
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; [1,5,4,5] pe copy pe chala ke chuno):
> ```
> low, high, max_area          <- kahan se? max_area shuru me kya?
> while (low < high  ya  <=)   <- [1,5,4,5] pe low == high pe area kitna? copy pe dekh
>     width, area              <- area = chhoti unchai x width
>     max_area ...             <- sabse bada rakho
>     if (chhota ya bada?) low++   <- [1,5,4,5] pe 1 aur 5: kise hilaya to area badha? copy pe
>     else (barabar?)  high--      <- index 1, 3 pe dono 5: kaun hile, farak padta? copy pe
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: badi height wala pointer andar
>   **Copy pe:** height = [1,3,3]: bada dandaa (high) chhoda to agli jodi 0/1 ka area kitna? paani phir bhi kis dande tak ruka? dekh chhota dandaa rehte area badh sakta kya.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - badi height wala pointer andar  ->  **Sahi:** chhoti height wala andar  **Kyun:** paani chhoti line tak hi rukta, wahi bottleneck; badi hatane se area badh hi nahi sakta.
>
> </details>

**CODE**
```cpp
int maxArea(vector<int> &height) {
    int low = 0;
    int high = height.size() - 1;
    int max_area = INT_MIN;
    while (low < high) {                    // < : same index pe width 0
        int width = high - low;
        int area = width * min(height[low], height[high]);   // area = chhoti height x width
        max_area = max(max_area, area);
        if (height[low] < height[high])     // ★ CHHOTI height wala andar (wahi bottleneck)
                                            //   e.g. [1,8,6,8]  (sahi jawab 16):
                                            //     low=0 (1), high=3 (8): area = width 3 * chhoti 1 = 3 -> 1 chhoti, low++
                                            //     low=1 (8), high=3 (8): area = 2 * 8 = 16  <- jawab
                                            //     low=1 (8), high=2 (6): area = 1 * 6 = 6
                                            //     ulta (badi hatao): high 3 -> 2 -> 1, area 3, 2, 1 -> jawab 3 (GALAT)
            low++;
        else                                // barabar height -> high-- (else)
            high--;
    }
    return max_area;
}
```



████████████████████████████████

### ▸ TWO SUM II (SORTED) (LC-167)

**SAWAAL** Ek SORTED array aur ek target diya hai. Wo do number dhoondho jinka jod target ke barabar ho, aur unke index lautao. Index 1 se gine jaate hain (1-based), 0 se nahi.

- **e.g.** `[2,7,11,15], target=9 -> [1,2]`
- **kyun:** 2 + 7 = 9, wo 1st aur 2nd number hain
- **aur e.g.** `[2,3,4], target=6 -> [1,3]` · `[-1,0], target=-1 -> [1,2]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar CONTAINER ka bhai.
- Container me area dekh ke tay kiya ki kaunsi ungli hile. Yahan kya dekh ke tay karoge?
- copy pe [2,3,4], target = 6 chala: jod chhota aaya to kaunsi ungli hilane se jod badhta hai, badi wali ya chhoti wali?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [1,3,4,6], target = 9 likh, upar 0-based index, neeche 1-based
> 2. left aur right kahan se? likh
> 3. dono ka jod nikaal, target se milao
> 4. jod chhota to kaunsi ungli hilane se jod badhega? bada to kaunsi? hila ke naya jod nikaal
> 5. mila to kaunsa index likhoge? sawaal kaunsa maangta, upar wala ya neeche wala?
> 6. target = 12 se chala: left aur right ek hi khaane (6) pe aa gaye, jod 12 bana. ye jodi hai? kab rukna, kuch na mile to kya lautana? dekh
> 7. array [4,1,6,3] hota to chauthe kadam ka faisla sahi rehta? tab kya chahiye? dekh
> 8. nums = [1,1,3], target = 4: pehli jodi milte hi function kya karta, aage chalta bhi? 3SUM jaisa duplicate skip yahan chahiye? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `return {left, right}`
>   **Copy pe:** nums = [1,3,4], target = 7: jodi mili left = 1, right = 2 pe. sawaal 1 se ginta: 3 aur 4 kaunse number hain? {left, right} se match hua? dekh.
> - Pehle likha tha: `left <= right`
>   **Copy pe:** nums = [1,3,4], target = 8: chalao jab tak left <= right. left = right = 2 pe jod kitna? 4 ek hi baar hai, phir bhi 8 mila? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `return {left, right}`  ->  **Sahi:** `return {left + 1, right + 1}`  **Kyun:** index 1 se gine jaate hain.
> - `left <= right`  ->  **Sahi:** `left < right`  **Kyun:** `<=` pe ek hi index do baar jud jaata.
> - Kadam 8: skip NAHI chahiye. Pehli jodi milte hi return, aage chalta hi nahi (3SUM me saare triplet chahiye, isliye wahan skip).
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-1 Two Sum · LC-653 Two Sum IV - Input is a BST



████████████████████████████████

### ▸ SUM OF SQUARE NUMBERS (LC-633)

**SAWAAL** Ek number c diya hai. Batao ki kya aise do poore number a aur b hain jinke liye a\*a + b\*b = c ho. true ya false lautao.

- **e.g.** `5 -> true    3 -> false`
- **kyun:** 5 = 1\*1 + 2\*2. 3 kisi bhi do square ka jod nahi
- **aur e.g.** `4 -> true` · `11 -> false`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar TWO SUM II ka bhai.
- Two sum II me ungliyan array ke dono sire pe thi. Yahan array diya hi nahi: dono ungli kis number line pe, kahan se kahan tak?
- copy pe c = 10 chala: har kadam low, high aur unke square ka jod likh, kahan mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. c = 5: high kahan tak ja sakta? c ka sqrt nikaal, line pe 0 se wahan tak number likh
> 2. low aur high kahan? likh
> 3. low*low + high*high nikaal, c se milao
> 4. chhota to kaun hile, bada to kaun? hila ke dobara nikaal
> 5. c = 2 pe bhi chala: low aur high ek hi number pe aa gaye, tab bhi check karna? dekh
> 6. high bada ho to high*high int me fit hoga? kab cast karna? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `low < high`
>   **Copy pe:** c = 2: low 0, high 1 -> 1 chhota -> low = 1. ab low = high = 1, < se ruk gaye, jawab false. par 1*1 + 1*1 kitna? dekh.
> - Pehle likha tha: `low * low + high * high` int me
>   **Copy pe:** high bada ho (jaise 46341) to high * high kitna? int ki had (2,147,483,647) se upar gaya? hisaab karke dekh, aur cast guna ke baad laga to bachega? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `low < high`  ->  **Sahi:** `low <= high`  **Kyun:** a aur b same ho sakte, c=0 me 0+0 jaisa ek hi point bhi check ho.
> - `low * low + high * high` int me  ->  **Sahi:** guna se PEHLE `(long long)` cast  **Kyun:** int me guna overflow ho jaata.
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-367 Valid Perfect Square



████████████████████████████████

### ▸ 3SUM (LC-15)

**SAWAAL** Ek array diya hai. Aise saare teen numbers ke group [a, b, c] lautao jinka jod 0 ho. Ek hi group do baar nahi aana chahiye, chahe array me number dohraye gaye hon.

- **e.g.** `[-1,0,1,2,-1,-4] -> [-1,-1,2], [-1,0,1]`
- **kyun:** -1 do baar hai, par [-1,0,1] sirf ek baar likhna hai
- **aur e.g.** `[0,1,1] -> []` · `[0,0,0] -> [0,0,0]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar TWO SUM II ka bhai.
- Two sum II me do number ka jod dhoondha. Yahan teen number: kitne pakke karke baaki ka kaam two sum II ko de sakte ho?
- copy pe [-1,0,1,2,-1,-4] chala: ek hi group do baar kahan se aa sakta hai? two sum II me ye dikkat thi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [-2,-2,0,2,2]. Pehle khud bol: sawaal ki shart kya, uske liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> teen ka jod 0 + ek group do baar nahi -> sort, ek number pakka, baaki do = two sum II (do ungli); dohraaya number chhodo
>
> </details>
>
> **Code ka dhaancha** (`(...)` tu bhar, values nahi):
> ```
> sort
> for i                          <- ek number pakka
>     if (...) continue          <- pakka wala pichhle jaisa?
>     low, high, sum             <- kahan se? sum kitna?
>     while (...)
>         if (jod == sum)        <- mila: ans me daalo
>             while (...) low++  <- dohraav chhodo
>             while (...) high-- <- dohraav chhodo
>             low ..., high ...  <- phir kya?
>         else if (...)  low ...
>         else           high ...
> ```
>
> **★ Sirf jaal copy pe** (isi [-2,-2,0,2,2] pe):
> - i = 0 pe jodi mili, skip ke baad low / high kis index pe? wahin se chala to kya hoga?
> - skip ke while me do shartein: kaunsi pehle, aur kyun? (low aakhri index pe ho to?)
> - i = 1 bhi -2: use bhi pakka kiya to kya hua?
> - nums = [-1,0,1,2,-1,-4] BINA sort: dono -1 index 0 aur 4 pe, door-door. "pichhle jaisa hai to continue" inhe kaise pakdega? sort ke baad ye kahan aaye? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: match pe sirf skip loop, uske baad `low++` / `high--` nahi
>   **Copy pe:** nums = [-2,0,0,2,2], i = 0: low 1 / high 4 pe 0 + 2 = 2 mila. skip loop chalao: low aur high kahan rukte? un khaanon pe kya number hai? bina aage badhe wahi jodi phir milegi? dekh.
> - Pehle likha tha: `nums[low] == nums[low + 1] && low < high`
>   **Copy pe:** nums = [-2,1,1]: i = 0, low 1 high 2 pe 1 + 1 = 2 mila. skip me low 2 pe aaya. ab galat kram se pehle nums[low + 1] = nums[3] padha: array me khaana 3 hai? dekh kaunsi shart pehle.
> - Pehle likha tha: `nums[i] == nums[i - 1]` bina `i > 0`
>   **Copy pe:** nums = [-1,0,1]: i = 0 pe nums[i - 1] kaunsa khaana? array me hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - match pe sirf skip loop, uske baad `low++` / `high--` nahi  ->  **Sahi:** skip ke baad bhi `low++`, `high--`  **Kyun:** skip loop aakhri copy pe rukta, naye number pe nahi; warna wahi triplet dobara.
> - `nums[low] == nums[low + 1] && low < high`  ->  **Sahi:** `low < high && nums[low] == nums[low + 1]`  **Kyun:** pehle range dekho, warna `low + 1` bahar padhta.
> - `nums[i] == nums[i - 1]` bina `i > 0`  ->  **Sahi:** `i > 0 && nums[i] == nums[i - 1]`  **Kyun:** i = 0 pe `nums[-1]` padhta.
> - ★ teesra (i = 1 bhi -2): bina skip [-2,0,2] do baar (i = 0 aur i = 1 dono pe). Isliye 3SUM me skip HAAN, two sum II me nahi.
>
> </details>

**CODE**
```cpp
vector<vector<int>> threeSum(vector<int> &nums) {   // saare UNIQUE triplet jinka sum 0
    vector<vector<int>> ans;
    sort(begin(nums), end(nums));           // sort PEHLE: 2 pointer + duplicate skip sorted pe hi
    for (int i = 0; i < nums.size(); i++) { // har number ek baar FIX
        if (i > 0 && nums[i] == nums[i - 1])
            continue;                       // ★ skip 1/3: duplicate FIXED (i>0 pehle, warna nums[-1])
                                            //   e.g. [-1,-1,0,1] (sorted)  (sahi jawab [[-1,0,1]]):
                                            //     i=0 (-1) fix: low/high me 0 + 1 = 1 mila -> [-1,0,1]
                                            //     i=1 (-1): nums[1] == nums[0] -> continue (skip)
                                            //     skip nahi: i=1 pe bhi 0 + 1 mila -> [-1,0,1] DO baar (GALAT)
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

**Milte-julte (mann ho to):** LC-16 3Sum Closest · LC-18 4Sum



████████████████████████████████

#### ── FAMILY: fill-from-END (result peeche se bharo, bada element end me) ──

### ▸ SQUARES OF SORTED ARR (LC-977)

**SAWAAL** Ek SORTED array diya hai jisme minus number bhi ho sakte hain. Har number ka square nikaalo, aur jawab wala array bhi sorted hona chahiye. Dobara sort() nahi lagana, ek hi baar me (O(n)) karna hai.

- **e.g.** `[-4,-1,0,3,10] -> [0,1,9,16,100]`
- **kyun:** -4 ka square 16 hai, isliye sabse bade square dono SIRE pe hote, beech me nahi
- **aur e.g.** `[-7,-3,2,3,11] -> [4,9,9,49,121]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [-4,-1,0,3] likh, neeche har ka square nikaal
> 2. sabse bada square kahan hai, chhor pe ya beech me? dekh
> 3. ans ke 4 khaali dabbe bana. sabse bada kis dabbe me jaayega? k kahan se shuru, likh
> 4. left/right chhor pe: dono ke square milao. ans[k] me kaunsa jaayega? rakhne ke baad kaun-kaun hile, k kidhar, kaunsi ungli? chala ke dekh
> 5. har kadam ans dobara likh
> 6. left == right pe bhi ek number bacha? chalaana hai? ans[0] me kya aaya, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `left < right`
>   **Copy pe:** nums = [-1,2]: ans ke do khaane. 4 rakhne ke baad left = right = 0. < se ruk gaye: ans[0] me kya hai? -1 ka square gaya kahan? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `left < right`  ->  **Sahi:** `left <= right`  **Kyun:** left==right wala aakhri element bhi `ans[0]` me jaana, `<` se `ans[0]` khaali (`[-1,2] -> [-1,4]`, sahi `[1,4]`).
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-360 Sort Transformed Array



████████████████████████████████

### ▸ MERGE SORTED ARRAY (LC-88)

**SAWAAL** Do sorted array hain. nums1 me pehle m asli number hain aur peeche n khaali jagah (0). nums2 me n number hain. nums2 ko nums1 me hi milana hai (in-place), taaki poora nums1 sorted ho jaaye.

- **e.g.** `nums1=[1,2,3,0,0,0] m=3, nums2=[2,5,6] -> nums1=[1,2,2,3,5,6]`
- **kyun:** peeche se bharo (khaali jagah peeche hai), sabse bada pehle rakh do
- **aur e.g.** `nums1=[1] m=1, nums2=[] n=0 -> [1]` · `nums1=[0] m=0, nums2=[1] n=1 -> [1]`

```
nums1:  1  2  3  _  _  _      _ = khaali jagah (abhi 0 likha, m=3 ke baad n=3)
nums2:  2  5  6
peeche se rakhte gaye: 6, 5, 3, 2, 2, 1
nums1:  1  2  2  3  5  6      naya array nahi bana, nums1 hi bhar gaya
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SQUARES OF SORTED ARR ka bhai.
- Squares me ans ko kis sire se bhara tha, aur kyun? Yahan nums1 me khaali jagah kahan hai?
- copy pe nums1 = [4,5,_,_] (m = 2), nums2 = [1,2] chala: har kadam kaunsa number kis khaane me gaya, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums1 = [2,3,_] (m = 2), nums2 = [1] (n = 1), jawab [1,2,3]. Pehle khud bol: sawaal ki shart kya, uske liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> khaali jagah peeche hai -> peeche se bharo, bada wala pehle rakho
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> i, j, k                              <- i = m-1, j = n-1, k = m*n-1 ya m+n-1? [2,3,_] me aakhri khaali khaana?
> while (i >= 0  &&  ya  ||  j >= 0)   <- 3, 2 rakhne ke baad i = -1: || se nums1[-1] padhega?
>     bada wala nums1[k] me, uski ungli--, k--
> while (i >= 0) ...                   <- zaroori hai? nums1 ke bache kahan pade hain?
> while (j >= 0)  nums1[k] = nums1[j] ya nums2[j]   <- 1 kis array me bacha tha?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `k = m*n - 1`
>   **Copy pe:** nums1 = [2,3,_], m = 2, n = 1: m*n - 1 kitna? us khaane me abhi kya hai? wahan likha to 3 ka kya hoga? aakhri khaali khaana ka index m aur n se kaise banega? dekh.
> - Pehle likha tha: `while (i >= 0 || j >= 0)`
>   **Copy pe:** nums1 = [2,3,_], nums2 = [1]: 3 aur 2 rakhne ke baad i = -1, j = 0. || se loop phir chalta: nums1[i] = nums1[-1], wo khaana hai bhi? dekh kab rukna chahiye.
> - Pehle likha tha: aakhri loop me `nums1[k] = nums1[j]`
>   **Copy pe:** wahi example: loop ke baad nums2 ka 1 bacha, khaana 0 bharna hai. nums1[0] = nums1[j] likha to kya aaya? 1 kis array se aana chahiye tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `k = m*n - 1`  ->  **Sahi:** `k = m + n - 1`  **Kyun:** nums1 ka aakhri index `m + n - 1` hai.
> - `while (i >= 0 || j >= 0)`  ->  **Sahi:** `while (i >= 0 && j >= 0)`  **Kyun:** `||` se koi ek -1 pe pahunch ke bhi padha jaata, -1 index crash.
> - aakhri loop me `nums1[k] = nums1[j]`  ->  **Sahi:** `nums1[k] = nums2[j]`  **Kyun:** nums2 ke bache abhi copy nahi hue.
>
> </details>

**CODE**
```cpp
void merge(vector<int> &nums1, int m, vector<int> &nums2, int n) {   // nums1 ke end me n khaali
    int i = m - 1;
    int j = n - 1;
    int k = m + n - 1;                      // ★ k = m+n-1 (m*n-1 NAHI) : nums1 ka aakhri index
    while (i >= 0 && j >= 0) {              // && (|| nahi -> -1 index crash)
        if (nums1[i] < nums2[j]) {          // jo bada wahi peeche (aage se bharo to zinda element mitta)
            nums1[k] = nums2[j];
            j--;
            k--;
        }
        else {                              // nums1[i] bada ya barabar -> wahi aakhri khaali slot pe
            nums1[k] = nums1[i];
            i--;
            k--;
        }
    }
    while (i >= 0) {                        // optional: nums1 ke bache pehle se apni jagah pe hain
                                            //   e.g. nums1=[1,2,3,0,0,0], nums2=[4,5,6]  (sahi jawab [1,2,3,4,5,6]):
                                            //     main loop: 6, 5, 4 peeche likhe -> j = -1 pe ruka, i = 2 baaki
                                            //     ye loop: 3, 2, 1 apni hi jagah pe dobara likhe -> kuch nahi badla
                                            //     ye loop hatao: tab bhi [1,2,3,4,5,6] (galat nahi, isliye optional)
        nums1[k] = nums1[i];
        i--;
        k--;
    }
    while (j >= 0) {                        // ★ zaroori: nums2[j] (nums1[j] NAHI), ye abhi copy nahi hue
                                            //   e.g. nums1=[4,5,6,0,0,0], nums2=[1,2,3]  (sahi jawab [1,2,3,4,5,6]):
                                            //     main loop: 6, 5, 4 peeche gaye -> i = -1 pe ruka
                                            //     j = 2 abhi baaki: 1, 2, 3 copy hi nahi hue
                                            //     ye loop: 3, 2, 1 aage ke khaali slot me -> [1,2,3,4,5,6]
                                            //     ye loop nahi: [4,5,6,4,5,6] (GALAT)
        nums1[k] = nums2[j];
        j--;
        k--;
    }
}                                           // in-place: naya array nahi -> O(1) extra, O(m+n)
```

**Milte-julte (mann ho to):** LC-21 Merge Two Sorted Lists



████████████████████████████████

#### ── FAMILY: PARTITION / swap-in-place (category me baanto, galat jagah pe swap) ──

### ▸ SORT COLORS (0,1,2) (LC-75)

**SAWAAL** Ek array me sirf 0, 1 aur 2 hain. Inhe isi array me sort karna hai (pehle saare 0, phir 1, phir 2). sort() nahi lagana, ek hi pass me karna hai.

- **e.g.** `[2,0,2,1,1,0] -> [0,0,1,1,2,2]`
- **aur e.g.** `[2,0,1] -> [0,1,2]` · `[1,0,2,1,0] -> [0,0,1,1,2]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,0] (jawab [0,1,2]). Pehle khud bol: sawaal ki shart kya, uske liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> teen hisse banane: 0 aage bhejo, 2 peeche bhejo, 1 beech me rehne do -> teen ungli
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> low, mid, high                       <- kahan se?
> while (mid < high  ya  <=)           <- [1,2,0]: mid = high = 1 pe 0 pada hai, wo dekha gaya?
>     if (0)        swap(low, mid), low++, mid++
>     else if (1)   mid++
>     else (2)      swap(mid, high), high--, mid++ karein ya nahi?
>                                      <- high se jo aaya, use kisne dekha?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `while (mid < high)`
>   **Copy pe:** nums = [2,0,1]: mid < high se chalao. ant me array kya bana? mid aur high ek hi khaane pe the, tab wo khaana dekha gaya? dekh.
> - Pehle likha tha: 2 pe swap ke baad `mid++`
>   **Copy pe:** nums = [1,2,0]: mid 1 pe 2 -> swap(mid, high) -> [1,0,2], high = 1. ab mid++ kiya to mid = 2: khaana 1 pe jo 0 aaya, use kisne dekha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `while (mid < high)`  ->  **Sahi:** `while (mid <= high)`  **Kyun:** high wala cell abhi unknown, use bhi check; `<` se `[2,0,1]` pe `[1,0,2]` reh jaata.
> - 2 pe swap ke baad `mid++`  ->  **Sahi:** sirf `high--`, `mid` wahin  **Kyun:** high se aaya element unknown, dobara check.
>
> </details>

**CODE**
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
                                            //   e.g. [1,2,0]  (sahi jawab [0,1,2]):
                                            //     mid=0 (1): sirf mid++
                                            //     mid=1 (2): high=2 (0) se swap -> [1,0,2], high=1, mid wahi 1
                                            //     mid=1 (0): low=0 se swap -> [0,1,2]
                                            //     mid++ kiya: mid=2 > high=1, loop band, 0 dekha hi nahi -> [1,0,2] (GALAT)
        }
    }
}
```

**Milte-julte (mann ho to):** LC-2161 Partition Array According to Given Pivot



████████████████████████████████

### ▸ SORT ARRAY BY PARITY (LC-905)

**SAWAAL** Ek array diya hai. Saare even number pehle aur saare odd number baad me rakhne hain. Even aapas me ya odd aapas me kis kram me hain, isse farak nahi padta.

- **e.g.** `[3,1,2,4] -> [2,4,3,1] (ya [4,2,1,3], koi bhi jisme even pehle)`
- **aur e.g.** `[0] -> [0]` · `[1,2] -> [2,1]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SORT COLORS ka bhai.
- Sort colors me teen hisse the, teen ungli. Yahan kitne hisse, to kitni ungli kaafi?
- copy pe [1,3,2,4] chala: kis jodi pe adla-badli ki, aur kis pe sirf ek ungli hili?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [3,1,2,4] likh, even pe gola
> 2. left aur right chhor pe
> 3. har jodi pe dekh: left wala apni sahi taraf hai ya galat? right wala? kab adla-badli karoge, aur uske baad kaun-kaun hile? chala ke dekh
> 4. left even hai to kaun hile? warna kaun?
> 5. left even aur right odd ho to swap karke dekh: kya hua?
> 6. sort colors (3 category, 3 ungli) se milao: yahan kitni category, kitni ungli kaafi? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: left even + right odd pe bhi swap
>   **Copy pe:** nums = [2,1]: left 2 even, right 1 odd. swap kiya to array kya bana? pehle sahi tha ya ab? dekh swap kab chahiye.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - left even + right odd pe bhi swap  ->  **Sahi:** swap sirf jab left odd aur right even  **Kyun:** left even + right odd dono sahi jagah hain, swap se ulta ho jaata.
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-922 Sort Array By Parity II


── (STANDALONE — apni alag trick) ──



████████████████████████████████

### ▸ IS SUBSEQUENCE (LC-392)

**SAWAAL** Do string s aur t di hain. Batao ki kya t me se kuch akshar hata ke (baaki ka kram badle bina) s ban sakti hai. true ya false lautao.

- **e.g.** `s="abc", t="ahbgdc" -> true     s="axc" -> false`
- **kyun:** a..b..c t me usi kram me mil gaye. 'x' t me hai hi nahi
- **aur e.g.** `s="", t="ahbgdc" -> true` · `s="acb", t="abc" -> false`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "ace" upar, t = "abcde" neeche likh, i aur j shuru pe
> 2. s[i] aur t[j] milao
> 3. mila to kaun-kaun hile?
> 4. nahi mila to: s ka akshar abhi mila nahi, to i hile ya sirf j?
> 5. kab rukna: koi ek string khatam ho to?
> 6. ant me i kahan khada, usse kaise pata s poora mila? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: mismatch pe `i++` bhi
>   **Copy pe:** s = "ab", t = "ba": mismatch pe i bhi badhao aur chalao. ant me true aaya ya false? t me a ke baad b hai kya? dekh.
> - Pehle likha tha: `while (i < s.size() || j < t.size())`
>   **Copy pe:** s = "a", t = "ab": a mil gaya, i = 1 = s ka ant. || se loop chalta raha: s[1] padha, wahan kuch hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - mismatch pe `i++` bhi  ->  **Sahi:** sirf `j++`, `i` wahin  **Kyun:** s ka char abhi mila nahi, t me aage dhoondhna hai.
> - `while (i < s.size() || j < t.size())`  ->  **Sahi:** `&&`  **Kyun:** koi ek khatam to ruko, warna khatam wali string ke bahar padhta.
>
> </details>

**CODE**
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

**Milte-julte (mann ho to):** LC-792 Number of Matching Subsequences · LC-2486 Append Characters to String to Make Subsequence



████████████████████████████████

### ▸ TRAPPING RAIN WATER (LC-42)

**SAWAAL** height[] me buildings ki unchai di hai, har building ki chaudai 1 hai. Baarish ke baad buildings ke beech ke gaddhon me kul kitna paani rukega, wo lautao.

- **e.g.** `[4,2,0,3,2,5] -> 9`
- **kyun:** beech wale bars ke upar paani = min(left ka max, right ka max) - apni height. 2+4+1+2 = 9
- **aur e.g.** `[0,1,0,2,1,0,1,3,2,1,2,1] -> 6` · `[2,0,2] -> 2`


**SAAR**

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
>
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [0,1,0,2,1,0,1,3,2,1,2,1] me index 5 (oonchai 0) pe khade ho: paani kitna rukega? kis-kis ko dekhna pada, kis taraf? pehle bar (index 0) pe kya? har bar pe yahi dobara karoge to kitna kaam? kya pehle se rakh loge?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (Arpan, 5-Dec): har bar pe khade ho -> peeche sabse oonchi building, aage sabse oonchi building, dono ka min - apni oonchai = paani ([0,1,0,2,1,0,1,3,2,1,2,1] me index 5: peeche 2, aage 3, min 2, 2 - 0 = 2). Pehla bar: baayein deewar nahi, paani beh jaata. Har bar pe peeche / aage dobara dhoondhna bekaar -> do array (leftMax, rightMax), ya do variable leftMax / rightMax + do pointer: chhoti taraf chalo, ans += max - apni oonchai.
>
> </details>
>
> Ab copy pe likh: height = [4,1,4,1] (jawab 3).
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> har khambe pe paani = min(baayein ki sabse oonchi deewar, daayein ki sabse oonchi) - apni unchai -> jis taraf deewar chhoti, us taraf ka paani abhi tay -> do ungli
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> left, right, leftMax, rightMax, ans  <- max shuru me kya? (abhi koi deewar nahi dekhi)
> while (left < right  ya  <=)         <- [4,1,4,1] me ungli kahan milti, wahan paani ho sakta?
>     if (height[left] <= height[right]  ya  leftMax <= rightMax)
>                                      <- faisla deewar pe ya max pe? dono se chala, khamba 1 ka paani?
>         if (leftMax > height[left])  <- peeche ki sabse oonchi deewar mujhse oonchi? tabhi paani;
>                                         barabar ya neechi ho to paani beh jaata
>             ans += leftMax - height[left]   <- paani leftMax tak rukta, apni unchai minus
>                                                ([4,1,4,1] khamba 1: kitna?)
>         else  leftMax = height[left] <- main hi oonchi: mere upar paani nahi, ab main nayi deewar
>         left++
>     else  (wahi right taraf, rightMax se)  right--
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: faisla `leftMax <= rightMax` pe
>   **Copy pe:** height = [4,1,4,1]: sahi paani kitna (khamba 1 pe)? ab har kadam faisla leftMax <= rightMax pe karke chalao: khamba 1 kabhi left se niptta? dekh faisla kis cheez pe hona chahiye tha.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - faisla `leftMax <= rightMax` pe  ->  **Sahi:** faisla `height[left] <= height[right]` (DEEWAR) pe  **Kyun:** max pe liya to ek khamba chhoot jaata, `[4,1,4,1] -> 0` (sahi 3).
>
> </details>

> [!IMPORTANT]
> **kyun SAFE:** jis taraf ki DEEWAR chhoti, wahi taraf niptao -- doosri taraf ek badi deewar pakka khadi,
> to had isi chhoti taraf ke max se tay hoti.
>
> **★ MILNE KI JAGAH:** dono pointer jahan milte, wo cell kabhi process nahi hota. Deewar dekh ke chalne se
> badi deewar apni jagah rukti -> dono SABSE UNCHI deewar pe milte, jahan paani hota hi nahi.

### purana galat code (24-Sep theek kiya)

```
★ 24-Sep THEEK KIYA (Arpan ka apna code):
★ PURANA (GALAT) jo yahan likha tha: faisla `leftMax <= rightMax` pe, leftMax=height[0] se shuru
(REFRESH pehle, ADD baad).
max abhi current deewar ko shaamil kiye bina -> milne ki jagah galat -> ek khamba chhoot jaata.
[4,1,4,1] pe 0 (sahi 3) · [4,5,3,1,4,4] pe 3 (sahi 4). 12 test pass the, random input pe ~1/5 galat.
```

> [!IMPORTANT]
> bar i ke upar paani = min(leftMax[i], rightMax[i]) - height[i]   (min: chhoti side se bah jaata)
> O(n) space wala: leftMax[] aage se, rightMax[] peeche se, ans += min(..) - height[i]

**CODE**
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

**TASVEER + DRY RUN: [4,2,0,3,2,5] -> 9**
```
unchai 5 |                 #
unchai 4 |  #  ~  ~  ~  ~  #        # = deewar (building)
unchai 3 |  #  ~  ~  #  ~  #        ~ = ruka paani
unchai 2 |  #  #  ~  #  #  #
unchai 1 |  #  #  ~  #  #  #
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
  had chhoti taraf (left ki sabse unchi = 4) se tay hoti -> paani = 4 - apni unchai.
rightMax 0 hi raha: right wali deewar 5 hamesha badi thi, else wala hissa ek baar bhi nahi chala.
```

**Milte-julte (mann ho to):** LC-11 Container With Most Water · LC-407 Trapping Rain Water II (2D, dhaancha alag)



████████████████████████████████

### ▸ PALINDROMIC SUBSTRINGS (LC-647)

**SAWAAL** Ek string di hai. Usme kitni substrings (lagaatar akshar) palindrome hain, wo gino. Akela akshar bhi palindrome gina jaata hai, aur alag jagah wali same substring alag gini jaati hai.

- **e.g.** `"aaa" -> 6`
- **kyun:** a, a, a (3) + aa, aa (2) + aaa (1) = 6
- **aur e.g.** `"abc" -> 3` · `"abba" -> 6`

**SAAR**

### misaal "abcba"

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: s = "aaa" (jawab 6). Pehle khud bol: sawaal ki shart kya, uske liye kya chahiye?
>
> <details><summary>Kya dikha (pehle khud bol, phir khol)</summary>
>
> har akshar ko beech maano, dono taraf phailo -> jab tak dono akshar same, har phailav ek palindrome
>
> </details>
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> for i                                <- har akshar beech
>     solve(i, i)                      <- odd beech
>     solve(i, i+1)                    <- "aaa" me "aa" kis beech se milta?
> solve(i, j, count  ya  &count)       <- solve me badhaya to bahar wala count badla?
>     while (range ok && s[i]==s[j]  ya  ulta kram)   <- "aaa", solve(2,3): s[3] padhna theek?
>         i--, j++, count++  har match pe ya loop ke baad?   <- solve(1,1): kitne mile, kitne gine?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `int count` (bina `&`)
>   **Copy pe:** copy pe count ke do dabbe banao: ek countSubstrings ka, ek solve ki copy. solve me badhaya to bahar wala dabba badla? dekh.
> - Pehle likha tha: `count++` loop ke baad ek baar
>   **Copy pe:** s = "aaa", center 1 (solve(1,1)): phailte hue kitne palindrome mile? loop ke baad ek baar gina to kitne gine? dekh.
> - Pehle likha tha: `s[i] == s[j] && i >= 0 && j < s.size()`
>   **Copy pe:** s = "ab", solve(1,2): j = 2. pehle s[i] == s[j] padha to s[2], wo khaana hai? dekh shart ka kram.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `int count` (bina `&`)  ->  **Sahi:** `int &count`  **Kyun:** copy badhti hai, bahar count badhta hi nahi.
> - `count++` loop ke baad ek baar  ->  **Sahi:** `count++` har match pe, loop ke andar  **Kyun:** har phailav ek naya palindrome hai.
> - `s[i] == s[j] && i >= 0 && j < s.size()`  ->  **Sahi:** range check PEHLE, phir `s[i] == s[j]`  **Kyun:** warna `s[-1]` / `s[n]` padhta.
>
> </details>

> [!IMPORTANT]
> **★ ARPAN-LINE (jisse ye derive hua):** "beech wala khada ho ke dono taraf poochta --
> 'tum dono same ho? aa jao mere paas'. same hue -> palindrome bana -> phir agli jodi se poochta."

**CODE**
```cpp
void solve(int i, int j, const string &s, int &count) {   // ★ &count : warna bahar count badhta hi nahi
    while (i >= 0 && j < s.size() && s[i] == s[j]) {   // range check PEHLE, phir s[i]==s[j]
        i--;                                // dono taraf phailo
        j++;
        count++;                            // ★ HAR match = ek naya palindrome (ant me ek baar nahi)
                                            //   e.g. "aaa"  (sahi jawab 6):
                                            //     i=0: odd "a" -> count 1  ·  even "aa" -> count 2
                                            //     i=1: odd "a" -> 3, phail ke "aaa" -> 4  ·  even "aa" -> 5
                                            //     i=2: odd "a" -> 6
                                            //     har center pe ant me ek hi count++: "aaa" chhoot gaya -> 5 (GALAT)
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

**Milte-julte (mann ho to):** LC-5 Longest Palindromic Substring

