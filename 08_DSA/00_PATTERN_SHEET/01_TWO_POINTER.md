## PATTERN 1 — TWO POINTER


> [!IMPORTANT]
> **BROAD IDEA:** do pointer (dono taraf se, ya slow-fast) -> ek saath move karke O(n).
>
> **KAB:** array SORTED hai aur do number ki jodi chahiye · ya array me IN-PLACE kuch hatana / aage karna hai

**★ MILTE-JULTE** (container / trapping / histogram): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE A dekh.



████████████████████████████████

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: SLOW / FAST OVERWRITE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Move Zeroes -> Remove Dup (Sorted) -> Remove Element.**
> Saancha (tera hi code):
> ```
> move zeroes   if (nums[fast] != 0)   swap(nums[slow], nums[fast]);   slow++;
>
> remove dup    if (nums[slow] != nums[fast])   slow++;   nums[slow] = nums[fast];
>               return slow + 1;
>
> remove elem   if (nums[fast] != val)   nums[slow] = nums[fast];   slow++;   return slow;
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ MOVE ZEROES (LC-283)

**SAWAAL** Ek array diya hai. Saare 0 ko array ke end me bhejna hai, aur baaki numbers jis kram me the usi kram me rehne chahiye. Naya array nahi banana, isi array me badlaav karna hai (in-place).

- **e.g.** `[0,1,0,3,12] -> [1,3,12,0,0]`
- **kyun:** non-zero 1,3,12 usi kram me aage aa gaye, dono 0 peeche
- **aur e.g.** `[0] -> [0]` · `[4,0,5,0,0,6] -> [4,5,6,0,0,0]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2  3
> nums :  0  1  0  3
> ```
>
> **Sawaal:** saare 0 array ke peeche bhejne hain, baaki number aage, aur unka aapas ka kram WAHI rahe. Naya array nahi, isi array me.
> Jawab `[1, 3, 0, 0]` hona chahiye: 1 aur 3 usi kram me aage, dono 0 peeche.
>
> **Chal, saath chalte hain.** Ek ungli se har index padhta ja, aur saath me dekh agla non-zero kis index pe baithna chahiye.
>
> **index 0:** 0 hai. Ye peeche jaayega, chhod. Pehla non-zero jab bhi mile, use index 0 pe baithna hai.
>
> **index 1:** 1 mila, non-zero. Ise index 0 pe baithna hai, par wahan abhi 0 pada hai. 1 wahan gaya to wo 0 kahan jaaye?
>
> **index 2:** 0 hai, chhod. Par padhne wali ungli to aage badhni hi hai.
>
> **index 3:** 3 mila. Ise kis index pe baithna chahiye? Wo index tujhe kaise yaad raha?
>
> **Dekha?** Har index pe ek hi sawaal: non-zero mila to wo kahan baithega.
> Ek ungli padh rahi hai, to "agla kahan baithega" kaun yaad rakhega?
> 1 ko baithane se PEHLE wo yaad wala index aage kar diya hota to 1 kahan jaata? Aur index 2 (0 wala) pe padhne wali ungli aage kaise badhi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `fast++` `if` ke andar (0 pe atak) · `slow++` swap se pehle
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
> **Arpan bhai, copy nikaal.** Ye array bana (sorted hai, isliye dohra number hamesha bagal me):
>
> ```
> index:  0  1  2
> nums :  1  1  2
> ```
>
> **Sawaal:** har number sirf EK baar rakhna hai, array ke shuru wale index me, isi array me. Kitne alag number bache (k), wo lautao. k ke baad wale index me kuch bhi pada rahe, farak nahi.
> Jawab k = 2 hona chahiye, aur shuru ke do index `[1, 2]`.
>
> **Chal, saath chalte hain.** Ek ungli se har index padhta ja, aur yaad rakh pichhla unique number kahan baitha hai.
>
> **index 0:** 1. Pehla number khud unique hai, aur apni jagah (index 0) pe hi theek baitha hai.
>
> **index 1:** phir 1. Pichhla unique bhi 1 tha, same. Dohra hai, chhod.
>
> **index 2:** 2. Pichhle unique (1, index 0 pe) se alag, naya mila. Ise kis index pe baithna hai: jahan pichhla unique baitha hai wahan, ya uske agle pe?
>
> **Dekha?** Har index pe ek hi sawaal: ye pichhle unique se alag hai?
> Ek ungli padh rahi hai, to "pichhla unique kahan baitha" kaun pakde rakhega?
> MOVE ZEROES wala kram (pehle likho, phir ungli aage) yahan chala ke dekh: 2 index 0 pe likha gaya to pehla 1 kahan gaya? Aur ant me wo ungli kis index pe khadi hai, aur unique kitne hain: wahi lauta diya to?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> pehle `nums[slow] = nums[fast]`, phir `slow++` (move zeroes wala kram) · `return slow` (index hai, ginti nahi)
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
> **Arpan bhai, copy nikaal.** Ye array bana, val = 3 (val wale index pe gola laga):
>
> ```
> index:  0  1  2  3
> nums :  3  2  2  3
> ```
>
> **Sawaal:** jitne number val ke barabar, sab hatao, isi array me. Bache hue number shuru ke index me aa jaayein (unka kram kuch bhi chalega). Kitne bache (k), wo lautao.
> Jawab k = 2 hona chahiye, aur shuru ke do index `[2, 2]`.
>
> **Chal, saath chalte hain.** Ek ungli se har index padhta ja, aur dekh jo number rakhna hai wo kis index pe baithega.
>
> **index 0:** 3 = val. Hatana hai, chhod. Abhi tak ek bhi number nahi rakha, to pehla rakhne wala index 0 pe baithega.
>
> **index 1:** 2, rakhna hai. Index 0 pe baitha: `[2, 2, 2, 3]`. Ab tak 1 number rakha.
>
> **index 2:** 2, rakhna hai. Ye kis index pe baithega?
>
> **index 3:** 3 = val, chhod.
>
> **Dekha?** Har index pe ek hi sawaal: rakhna hai ya nahi, aur rakhna hai to kahan.
> "Agla kahan baithega" kaun yaad rakhega?
> REMOVE DUP jaisa pehle ungli aage karke likha to index 1 ka 2 kahan baithta, aur index 0 pe kya bacha reh jaata: wo val hai ya nahi? Ant me us ungli ki value aur rakhe gaye number ki ginti same hai ya ek kam?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> pehle `slow++`, phir `nums[slow] = nums[fast]` · `return slow + 1` (remove dup jaisa)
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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: SLOW / FAST OVERWRITE  ────────────</b></p>

<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: LEFT / RIGHT COMPARE-CONVERGE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 4 sawaal EK HI PARIVAAR ke: Valid Palindrome (Simple) -> Valid Palindrome (Full) -> Valid Palindrome II -> Reverse Vowels.**
> Saancha (tera hi code):
> ```
> simple   while (left <= right)   if (s[left] != s[right])   return false;
>
> full     if (tolower(s[left]) == tolower(s[right]))   else if (!isalnum(s[left]))   left++;
>          else if (!isalnum(s[right]))   right--;
>
> pal II   if (s[left] != s[right])
>          return isPalindrome(s, left + 1, right) || isPalindrome(s, left, right - 1);
>
> vowels   while (left < right)   if (isVowel(s[left]) && isVowel(s[right]))
>          swap(s[left], s[right]);   else if (!isVowel(s[left]))   left++;
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ VALID PALINDROME (SIMPLE)

**SAWAAL** Ek string di hai jisme sirf chhote akshar (lowercase) hain. Batao ki ye aage se aur peeche se ek jaisi padhi jaati hai ya nahi (palindrome). true ya false lautao.

- **e.g.** `"racecar" -> true   "abca" -> false`
- **kyun:** abca: pehla 'a' = aakhri 'a', par 'b' != 'c'
- **aur e.g.** `"a" -> true` · `"ab" -> false`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye string likh, har akshar ek index pe:
>
> ```
> index:  0  1  2  3
> s    :  a  b  c  a
> ```
>
> **Sawaal:** string aage se padho aur peeche se padho, dono same aaye to PALINDROME -> true, warna false.
> Jawab false hona chahiye: aage se a-b-c-a, peeche se a-c-b-a.
>
> **Chal, saath chalte hain.** Ek ungli pehle akshar pe, ek aakhri akshar pe.
>
> **Shuru:** aakhri akshar kis index pe hai? s ki size 4 hai: index 4 pe kya pada hai?
>
> **left 0, right 3:** a aur a, same. Ab dono ungli kidhar?
>
> **left 1, right 2:** b aur c, alag. Ab aage dekhna zaroori hai?
>
> **Dekha?** Har round ek hi sawaal: dono sire ke akshar same hain?
> Same pe dono ungli kidhar jaati hain, alag pe kya? Aur right ko pehli baar kis index pe rakha?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `right = s.size()` (string ke bahar)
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
> **Arpan bhai, copy nikaal.** Ye string likh, har char ek index pe (comma bhi):
>
> ```
> index:  0  1  2  3
> s    :  A  b  ,  a
> ```
>
> **Sawaal:** upar wala palindrome hi, par string me space, comma, bade akshar sab ho sakte hain. Sirf letter aur digit gino (baaki ko hawa samjho), aur 'A' aur 'a' ek hi akshar. Ab palindrome hai?
> Jawab true hona chahiye: kaam ke akshar sirf A, b, a, yaani a-b-a.
>
> **Chal, saath chalte hain.** Ek ungli shuru pe, ek aakhir pe, andar aate.
>
> **left 0, right 3:** 'A' aur 'a'. Dikhne me alag, par hain to dono 'a' hi. Seedha `==` se milaya to same nikle?
>
> **left 1, right 2:** 'b' aur ','. Alag dikh rahe. Par ',' to ginti me hi nahi. Yahan false bol diya to jawab kya aaya? To ',' wali ungli ka kya karoge?
>
> **left 1, right 1:** 'b' aur 'b', same. Aage kuch bacha nahi.
>
> **Dekha?** Har round ek hi sawaal: dono ungli kaam ke akshar pe hain? Hain to (bada-chhota ek maan ke) same hain?
> Jo ungli kaam ke akshar pe nahi, uska kya? Aur "alag dikhte hi false" kab sahi hai?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> mismatch pe turant `return false` (space / comma skip nahi) · seedha `s[left] == s[right]` (tolower nahi)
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
> **Arpan bhai, copy nikaal.** Ye string likh:
>
> ```
> index:  0  1  2  3  4
> s    :  a  b  c  c  a
> ```
>
> **Sawaal:** string palindrome hai, ya zyada se zyada EK akshar hata ke palindrome ban sakti hai? Ho sake to true.
> Jawab true hona chahiye: 'b' (index 1) hatao -> "acca".
>
> **Chal, saath chalte hain.** Ek ungli shuru pe, ek aakhir pe, andar aate. Abhi tak upar wala SIMPLE hi.
>
> **left 0, right 4:** a aur a, same. Dono andar.
>
> **left 1, right 3:** b aur c, alag. Ek akshar hata sakte ho.
> right wala 'c' (index 3) hataya to bacha hissa index 1 se 2: "bc". Palindrome?
> left wala 'b' (index 1) hataya to bacha hissa index 2 se 3: "cc". Palindrome?
> Pehle se kaise pata chalega ki kaunsa hatana hai?
>
> **Dekha?** Pehle mismatch tak sab SIMPLE jaisa. Mismatch pe kitne raaste khule?
> Bache hisse ko jaanchne ka kaam kaun karega? Upar wala SIMPLE dobara kaam aa sakta?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> Pehle 2-pass wala ulajha code likha, phir khud bola: "mera code do baar palindrome check kar raha, left ka skip aur right ka skip". Wahi saaf version bana.
>
> `"abcdba"` pe Claude ka test galat tha (false likha), tune trace karke pakda: `c` hatao -> `"abdba"` = true.
>
> </details>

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
> **Arpan bhai, copy nikaal.** Ye string likh, vowel pe gola (bade bhi):
>
> ```
> index:  0  1  2  3
> s    :  I  c  e  A
> ```
>
> **Sawaal:** sirf vowels (a e i o u, bade A E I O U bhi) ka kram ulta karo. Baaki har akshar apni jagah pe hi rahe.
> Jawab `"AceI"` hona chahiye: vowels I, e, A ulte A, e, I. 'c' apni jagah.
>
> **Chal, saath chalte hain.** Ek ungli shuru pe, ek aakhir pe, andar aate.
>
> **left 0, right 3:** 'I' aur 'A'. Dono vowel hain? Vowel ki list me sirf chhote a e i o u rakhe hote to?
> Dono vowel, jagah badli: `"AceI"`. Dono andar.
>
> **left 1, right 2:** 'c' vowel nahi. Is ungli ka kya? 'e' wali ka kya?
>
> **left 2, right 2:** dono ek hi akshar 'e' pe. Is akele 'e' ko kisi se ulta karna hai? Loop yahan chale ya ruke?
>
> **Dekha?** Har round ek hi sawaal: dono ungli vowel pe khadi hain?
> Jo vowel pe nahi, uski ungli ka kya? Aur dono mil gayi to loop ki shart kya ho?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `while (left <= right)` (beech ka akela khud se swap) · `isVowel` me sirf a e i o u (bade bhi)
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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: LEFT / RIGHT COMPARE-CONVERGE  ────────────</b></p>

<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: LEFT / RIGHT BY-VALUE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 4 sawaal EK HI PARIVAAR ke: Container Most Water -> Two Sum II -> Sum of Square Numbers -> 3Sum.**
> Saancha (tera hi code):
> ```
> container     if (height[low] < height[high])   low++;   else   high--;
>
> two sum II    else if (nums[left] + nums[right] < target)   left++;   else   right--;
>
> sum squares   long long ans = (long long)low * low + (long long)high * high;   else if (ans < c)
>               low++;   else   high--;
>
> 3sum          int low = i + 1, high = nums.size() - 1, sum = -nums[i];
>               else if (nums[low] + nums[high] < sum)   low++;   else   high--;
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ CONTAINER MOST WATER (LC-11)

**SAWAAL** height[] me khadi lines ki unchai di hai. Koi bhi do line chuno. Unke beech jitna paani rukega wo = chhoti line ki unchai x dono ke beech ki doori. Sabse zyada kitna paani rok sakte ho, wo lautao.

- **e.g.** `[1,8,6,2,5,4,8,3,7] -> 49`
- **kyun:** index 1 (8) aur index 8 (7): min 7 x doori 7 = 49
- **aur e.g.** `[1,1] -> 1` · `[4,3,2,1,4] -> 16`


<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana (har number = ek khadi line ki oonchai):
>
> ```
> index :  0  1  2  3
> height:  1  8  6  7
> ```
>
> **Sawaal:** koi do line chuno. Unke beech paani = CHHOTI line ki oonchai x dono ke beech ki doori (usse upar paani bah jaata). Sabse zyada paani kitna?
> Jawab 14 hona chahiye: index 1 (8) aur index 3 (7): chhoti 7 x doori 2 = 14.
>
> **Chal, saath chalte hain.** Ek ungli index 0 pe, ek aakhri index 3 pe: sabse chaudi doori se shuru.
>
> **low 0, high 3:** chhoti 1 x doori 3 = 3. Ab ek ungli andar karni hai.
> Jab tak low 0 pe khada hai, chhoti line 1 hi rahegi aur doori ghategi: area 3 se upar ja sakta? To kaunsi ungli hile?
>
> **low 1, high 3:** chhoti 7 x doori 2 = 14. Ab tak sabse bada 14. Is baar chhoti kaun hai?
>
> **low 1, high 2:** chhoti 6 x doori 1 = 6. Dono bagal me aa gaye, aage doori bachi nahi.
>
> **Dekha?** Har round ek hi sawaal: chhoti line kaun hai, kyunki paani usi tak rukta.
> Jo line area ko rok rahi hai, use pakde rakh ke aage koi fayda? Dono barabar hon to kaunsi hilao, farak padta?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> badi height wala pointer andar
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
> **Arpan bhai, copy nikaal.** Ye array bana, target = 7:
>
> ```
> index:  0  1  2  3
> nums :  1  3  4  5
> ```
>
> **Sawaal:** sorted array me do number dhoondho jinka jod = target. Unke index lautao, par 1 se gin ke (pehla number = 1).
> Jawab `[2, 3]` hona chahiye: 3 + 4 = 7, wo doosra aur teesra number.
>
> **Chal, saath chalte hain.** Ek ungli shuru pe, ek aakhir pe.
>
> **left 0, right 3:** 1 + 5 = 6, target 7 se chhota. Array sorted hai: kaunsi ungli hilane se jod BADHEGA?
>
> **left 1, right 3:** 3 + 5 = 8, bada. Ab kaunsi?
>
> **left 1, right 2:** 3 + 4 = 7, mil gaya! Ungli index 1 aur 2 pe. Sawaal yahi maangta, ya kuch aur?
>
> **Dekha?** Har round ek hi sawaal: jod target se chhota hai ya bada, aur sorted array me kaunsi ungli use sahi disha me le jaati.
> `[3, 5]`, target 6 pe dono ungli ek hi index 0 pe aa gayi to jod kitna aaya? Wo sach me jodi hai? Loop ki shart kya ho?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `return {left, right}` (1-based chahiye) · `left <= right` (ek index do baar)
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
> **Arpan bhai, copy nikaal.** Ye number likh: c = 2. Neeche number line:
>
> ```
> number:  0  1
> square:  0  1
> ```
>
> **Sawaal:** koi do poore number a aur b (0 bhi chalega) aise hain jinka a*a + b*b = c? Hain to true, warna false.
> Jawab true hona chahiye: 1*1 + 1*1 = 2.
>
> **Chal, saath chalte hain.** Ek ungli sabse chhote number 0 pe. Doosri sabse bade pe: kitne se shuru karega? (Kaunsa sabse bada number jiska square 2 se zyada na ho?)
>
> **low 0, high 1:** 0 + 1 = 1, c (2) se chhota. Kaunsi ungli hilegi?
>
> **low 1, high 1:** dono ek hi number 1 pe. 1 + 1 = 2, mil gaya. Sawaal me a aur b alag hone ki shart thi? Loop yahan chalega?
>
> **Dekha?** Har round ek hi sawaal: jod c se chhota hai ya bada, kaunsi ungli hile. TWO SUM II jaisa hi.
> Par wahan ek index do baar nahi le sakte the, yahan ek number do baar le sakte: loop ki shart kya ho?
> Aur c bahut bada ho (2147483647, high 46340): low*low + high*high int me kiya to kya hoga? Bachaav guna se pehle ya baad?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `low < high` (a == b chhoot jaata) · `low * low + high * high` int me (cast guna se pehle)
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
> **Arpan bhai, copy nikaal.** Ye array bana (sorted le liya hai):
>
> ```
> index:  0  1  2  3  4
> nums : -2  0  0  2  2
> ```
>
> **Sawaal:** teen number ka aisa GROUP jinka jod 0. Saare aise group lautao, par ek group do baar nahi (array me number dohraye hon tab bhi).
> Jawab sirf `[-2, 0, 2]` hona chahiye, ek hi baar, jabki 0 aur 2 do-do baar hain.
>
> **Chal, saath chalte hain.** Ek number pakka kar, baaki do ka kaam TWO SUM II ko de. (Asli array sorted na ho to TWO SUM II chalane se pehle kya karoge?)
>
> **i 0 (-2):** baaki do ka jod 2 chahiye. low 1 (0), high 4 (2): 0 + 2 = 2, mil gaya: `[-2, 0, 2]`.
> Ab bas low ek aage, high ek peeche kiya: low 2 (0), high 3 (2). Jod phir 2. Ye group pehle aa chuka?
> Bagal wale same number ka kya karoge? Aur unhe chhodte-chhodte ungli purane number ki aakhri copy pe ruki ya naye pe?
>
> **i 1 (0):** baaki do ka jod 0 chahiye. low 2 (0), high 4 (2): 2, bada. high 3: phir 2, bada. Ungli mil gayi, koi nahi mila.
>
> **i 2 (0):** i 1 pe bhi 0 tha. Ab jo group milenge wo naye hain? Aur yahi "pichhle se same?" jaanch i 0 pe lagaoge to pichhla kaun?
>
> **Dekha?** Har i pe wahi TWO SUM II, bas ek hi group dobara na aaye. Dohra teen jagah se aa sakta: i, low, high.
> Bagal wala `nums[low + 1]` padhne se pehle kya pakka karna?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> match pe sirf skip loop, uske baad `low++` / `high--` nahi · `nums[low] == nums[low + 1] && low < high` (range pehle) · `nums[i] == nums[i - 1]` bina `i > 0` · jodi milne pe `low++` / `high--` ki jagah `continue` (REDO_4, copy pe pakda)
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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: LEFT / RIGHT BY-VALUE  ────────────</b></p>

<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: FILL FROM END  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Squares of Sorted Arr -> Merge Sorted Array.**
> Saancha (tera hi code):
> ```
> squares   if (nums[left] * nums[left] <= nums[right] * nums[right])
>           ans[k] = nums[right] * nums[right];   right--;   k--;
> merge     if (nums1[i] < nums2[j])   nums1[k] = nums2[j];   j--;   k--;
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ SQUARES OF SORTED ARR (LC-977)

**SAWAAL** Ek SORTED array diya hai jisme minus number bhi ho sakte hain. Har number ka square nikaalo, aur jawab wala array bhi sorted hona chahiye. Dobara sort() nahi lagana, ek hi baar me (O(n)) karna hai.

- **e.g.** `[-4,-1,0,3,10] -> [0,1,9,16,100]`
- **kyun:** -4 ka square 16 hai, isliye sabse bade square dono SIRE pe hote, beech me nahi
- **aur e.g.** `[-7,-3,2,3,11] -> [4,9,9,49,121]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, aur neeche ans ke 3 khaali dabbe:
>
> ```
> index:  0  1  2
> nums : -3 -1  2
> ans  :  _  _  _
> ```
>
> **Sawaal:** har number ka square, aur jawab bhi sorted (chhote se bada). Dobara sort() nahi, ek hi baar me.
> Jawab `[1, 4, 9]` hona chahiye: squares 9, 1, 4 sorted.
>
> **Chal, saath chalte hain.** Pehle dekh sabse bada square kahan ho sakta: -3 ka 9, -1 ka 1, 2 ka 4.
>
> **left 0 (-3), right 2 (2):** squares 9 aur 4. 9 bada. Ye ans ke kis index pe jaayega: shuru me ya aakhir me? Aur kis ungli ko andar karoge?
>
> **left 1 (-1), right 2 (2):** squares 1 aur 4. 4 bada, ans[1] me: `[_, 4, 9]`. right andar.
>
> **left 1, right 1:** dono ek hi number -1 pe. Bacha ek dabba ans[0]. Loop yahan chale ya ruke? Ruk gaya to ans[0] me kya bachega?
>
> **Dekha?** Har round ek hi sawaal: dono sire me bada square kaun, aur wo ans ke kis khaali dabbe me.
> Ans ka kaunsa dabba agla bharna hai, wo kaun yaad rakhega, aur shuru kahan se?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `left < right` (ans[0] khaali)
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

<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

```
nums1:  1  2  3  _  _  _      _ = khaali jagah (abhi 0 likha, m=3 ke baad n=3)
nums2:  2  5  6
peeche se rakhte gaye: 6, 5, 3, 2, 2, 1
nums1:  1  2  2  3  5  6      naya array nahi bana, nums1 hi bhar gaya
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SQUARES OF SORTED ARR ka bhai.
- Squares me ans ko kis sire se bhara tha, aur kyun? Yahan nums1 me khaali jagah kahan hai?
- copy pe nums1 = [4,5,_,_] (m = 2), nums2 = [1,2] chala: har kadam kaunsa number kis khaane me gaya, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye do array bana:
>
> ```
> index :  0  1  2  3
> nums1 :  4  5  6  _      (m = 3 asli, index 3 khaali, abhi 0 likha)
> nums2 :  1               (n = 1)
> ```
>
> **Sawaal:** nums2 ke saare number nums1 ki khaali jagah me milao, taaki poora nums1 sorted ho jaaye. Naya array nahi, nums1 me hi.
> Jawab nums1 = `[1, 4, 5, 6]` hona chahiye.
>
> **Chal, saath chalte hain.** Khaali jagah peeche hai. Dekh us khaali jagah me kaun baithega.
>
> **Pehla khaali index:** nums1 ka aakhri khaali index kitna? m aur n se kaise nikaala? m * n - 1 kiya to kitna aata, nums1 me wo index hai?
>
> **index 3:** nums1 ka aakhri asli 6, nums2 ka aakhri 1. Bada 6, index 3 pe: `[4, 5, 6, 6]`.
>
> **index 2:** 5 aur 1. 5 bada: `[4, 5, 5, 6]`. **index 1:** 4 aur 1. 4 bada: `[4, 4, 5, 6]`. nums1 ke asli number khatam.
>
> **index 0:** nums2 me 1 abhi bacha hai. Ye apni jagah pe hai? Kis array se padh ke likhoge? Galti se nums1 se padh liya to index 0 pe kya aata?
>
> **Dekha?** Har kadam ek hi sawaal: dono ke aakhri bache number me bada kaun, wo aakhri khaali index pe.
> Ek list khatam hone ke baad bhi compare chalaya to kis index ka number padha? Aur ulta: nums2 khatam, nums1 bacha ho to kuch karna padta?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `k = m*n - 1` · `while (i >= 0 || j >= 0)` (-1 index) · aakhri loop me `nums1[k] = nums1[j]`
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

**Milte-julte (mann ho to):** LC-21 Merge Two Sorted Lists



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: FILL FROM END  ────────────</b></p>

<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: PARTITION / SWAP IN PLACE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Sort Colors -> Sort Array by Parity.**
> Saancha (tera hi code):
> ```
> colors   if (nums[mid] == 0)   swap(nums[low], nums[mid]);   low++;   mid++;
>          else if (nums[mid] == 2)   swap(nums[mid], nums[high]);   high--;
> parity   if (nums[left] % 2 != 0 && nums[right] % 2 == 0)   swap(nums[left], nums[right]);
>          left++;   right--;
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ SORT COLORS (0,1,2) (LC-75)

**SAWAAL** Ek array me sirf 0, 1 aur 2 hain. Inhe isi array me sort karna hai (pehle saare 0, phir 1, phir 2). sort() nahi lagana, ek hi pass me karna hai.

- **e.g.** `[2,0,2,1,1,0] -> [0,0,1,1,2,2]`
- **aur e.g.** `[2,0,1] -> [0,1,2]` · `[1,0,2,1,0] -> [0,0,1,1,2]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2
> nums :  1  2  0
> ```
>
> **Sawaal:** array me sirf 0, 1, 2. Pehle saare 0, phir 1, phir 2. sort() nahi, ek hi pass, isi array me.
> Jawab `[0, 1, 2]` hona chahiye.
>
> **Chal, saath chalte hain.** Ek ungli se padhta ja. 0 mile to wo sabse aage jaana hai, 2 mile to sabse peeche, 1 beech me.
>
> **index 0:** 1 hai. Beech wala, chhod, aage padh.
>
> **index 1:** 2 hai. Ise peeche jaana, aakhri index 2 pe. Wahan 0 pada tha, jagah badli: `[1, 0, 2]`.
> Ab index 1 pe jo 0 aaya, wo tune dekha? Padhne wali ungli abhi aage badhaye ya nahi?
>
> **index 1 phir:** ab peeche ke liye agla khaali index bhi 1 hai, aur padh bhi index 1 hi raha hai. Yahan padhna band kar deta to `[1, 0, 2]` reh jaata. Padhna kab tak chale?
> 0 hai. Ise aage jaana, index 0 pe. Jagah badli: `[0, 1, 2]`.
>
> **Dekha?** Har index pe ek hi sawaal: 0, 1 ya 2? 0 aage, 2 peeche, 1 beech me.
> "Agla 0 kahan baithega" aur "agla 2 kahan baithega", ye do jagah kaun yaad rakhega?
> Peeche se badli karke jo aaya, wo bina dekhe chhod diya to? Aur aage se badli karke jo aaya, wo pehle dekha hua hai ya nahi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `while (mid < high)` · 2 pe swap ke baad `mid++` (high se aaya bina dekhe)
>
> Apne 5 test pass the, par `[1,2,0]` pe `1 0 2` aaya: 2 aane pe bhi `mid++` kar diya tha. Copy pe dry run kiya tab pakda: 2 ke swap ke baad `mid++` NAHI (aaya hua number abhi dekha nahi).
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
> **Arpan bhai, copy nikaal.** Ye array bana (even pe gola laga):
>
> ```
> index:  0  1  2  3
> nums :  2  3  4  1
> ```
>
> **Sawaal:** saare even number pehle, saare odd baad. Even aapas me ya odd aapas me kis kram me, farak nahi.
> Jawab jaise `[2, 4, 3, 1]`: even 2, 4 pehle, odd 3, 1 baad.
>
> **Chal, saath chalte hain.** Ek ungli shuru pe, ek aakhir pe. Dekh har ungli apni sahi jagah pe hai ya nahi.
>
> **left 0 (2), right 3 (1):** 2 even, aage hi hona chahiye. 1 odd, peeche hi. Dono sahi jagah. Yahan jagah badal di to kya bana, even pehle raha?
>
> **left 1 (3), right 3 (1):** 3 odd, galat jagah pe. 1 odd, sahi jagah pe. Kaunsi ungli hile?
>
> **left 1 (3), right 2 (4):** 3 galat jagah, 4 bhi galat jagah (even peeche). Ab? Jagah badli: `[2, 4, 3, 1]`.
>
> **Dekha?** Har round ek hi sawaal: kaunsi ungli sahi jagah pe, kaunsi galat?
> Badli kab karni hai, sirf kab? SORT COLORS me teen hisse the; yahan do, to kitni ungli kaafi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> left even + right odd pe bhi swap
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


<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: PARTITION / SWAP IN PLACE  ────────────</b></p>

<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): IS SUBSEQUENCE, match hua to dono aage, warna sirf j ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: s[i] == t[j] pe dono aage, warna sirf j aage; ant me i ne poori s paar ki to true.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> is subseq     if (s[i] == t[j]) { i++; j++; } else j++;        return i >= s.size();
> ```



████████████████████████████████

### ▸ IS SUBSEQUENCE (LC-392)

**SAWAAL** Do string s aur t di hain. Batao ki kya t me se kuch akshar hata ke (baaki ka kram badle bina) s ban sakti hai. true ya false lautao.

- **e.g.** `s="abc", t="ahbgdc" -> true     s="axc" -> false`
- **kyun:** a..b..c t me usi kram me mil gaye. 'x' t me hai hi nahi
- **aur e.g.** `s="", t="ahbgdc" -> true` · `s="acb", t="abc" -> false`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye do string likh, s upar, t neeche:
>
> ```
> index:  0  1  2
> s    :  a  b
> t    :  x  a  b
> ```
>
> **Sawaal:** t me se kuch akshar hata ke (bache ka kram badle bina) s ban sakti hai? Matlab s ke saare akshar t me USI kram me milte hain? To true.
> Jawab true hona chahiye: t me se x hatao to "ab".
>
> **Chal, saath chalte hain.** Ek ungli s pe, ek t pe, dono index 0 se.
>
> **s 0 ('a'), t 0 ('x'):** nahi mila. 'a' ab bhi dhoondhna hai na? To kaunsi ungli aage, kaunsi wahin? Dono aage kar di to 'a' kabhi dhoondha jaata?
>
> **s 0 ('a'), t 1 ('a'):** mila. Dono aage.
>
> **s 1 ('b'), t 2 ('b'):** mila. Dono aage: s ki ungli 2 pe, t ki 3 pe.
>
> **Ab:** s khatam (s ki size 2). Loop aage chalaya to s[2] kya padhega? Jawab kis cheez se pata chalega?
>
> **Dekha?** Har round ek hi sawaal: s ka ye akshar t ke is akshar se mila?
> Na mile to kaunsi ungli aage? Kab rukna: dono me se koi EK khatam, ya dono? Ant me s ki ungli kahan khadi ho to true?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> mismatch pe `i++` bhi · `while (i < s.size() || j < t.size())`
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

<br>


#### ── AKELA SAWAAL (koi parivaar nahi): TRAPPING RAIN WATER, chhoti DEEWAR pe faisla ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: jo deewar chhoti (height[left] <= height[right]) usi taraf faisla; leftMax bada to paani jodo, warna leftMax badlo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> trapping      if (height[left] <= height[right]) {              (DEEWAR pe faisla)
>                   if (leftMax > height[left]) ans += leftMax - height[left];
>                   else leftMax = height[left];   left++; }
> ```



████████████████████████████████

### ▸ TRAPPING RAIN WATER (LC-42)

**SAWAAL** height[] me buildings ki unchai di hai, har building ki chaudai 1 hai. Baarish ke baad buildings ke beech ke gaddhon me kul kitna paani rukega, wo lautao.

- **e.g.** `[4,2,0,3,2,5] -> 9`
- **kyun:** beech wale bars ke upar paani = min(left ka max, right ka max) - apni height. 2+4+1+2 = 9
- **aur e.g.** `[0,1,0,2,1,0,1,3,2,1,2,1] -> 6` · `[2,0,2] -> 2`



**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [0,1,0,2,1,0,1,3,2,1,2,1] me index 5 (oonchai 0) pe khade ho: paani kitna rukega? kis-kis ko dekhna pada, kis taraf? pehle bar (index 0) pe kya? har bar pe yahi dobara karoge to kitna kaam? kya pehle se rakh loge?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (Arpan, 5-Dec): har bar pe khade ho -> peeche sabse oonchi building, aage sabse oonchi building, dono ka min - apni oonchai = paani ([0,1,0,2,1,0,1,3,2,1,2,1] me index 5: peeche 2, aage 3, min 2, 2 - 0 = 2). Pehla bar: left deewar nahi, paani beh jaata. Har bar pe peeche / aage dobara dhoondhna bekaar -> do array (leftMax, rightMax), ya do variable leftMax / rightMax + do pointer: chhoti taraf chalo, ans += max - apni oonchai.
>
> </details>
>
> **Arpan bhai, copy nikaal.** Ye bars bana (har number = building ki oonchai, har building 1 chaudi):
>
> ```
> index :  0  1  2  3
> height:  4  1  4  1
> ```
>
> ```
> 4 |  #     #
> 3 |  #     #
> 2 |  #     #
> 1 |  #  #  #  #
>   +------------
>      0  1  2  3
> ```
>
> **Sawaal:** baarish ke baad buildings ke beech ke gaddhon me kul kitna paani rukega? Ek bar ke upar paani tabhi rukta jab uske LEFT me bhi aur RIGHT me bhi usse oonchi deewar ho; paani dono me se chhoti deewar tak bharta.
> Jawab 3 hona chahiye: index 1 pe (left 4, right 4, zameen 1) paani 3. Index 3 ke right me deewar nahi, beh jaata.
>
> **Chal, saath chalte hain.** Ek ungli left se, ek right se. Har round EK taraf ka bar niptao, aur har taraf ab tak ki sabse oonchi deewar yaad rakh.
>
> **left 0 (4), right 3 (1):** kis taraf ka bar niptana safe hai? Jis taraf niptaoge, doosri taraf koi badi deewar pakki khadi honi chahiye.
> Right niptaya: index 3 ke right me kuch nahi, paani 0. Right ki sabse oonchi deewar ab 1.
>
> **left 0 (4), right 2 (4):** barabar. Left niptaya: index 0 khud deewar, paani 0. Left ki sabse oonchi ab 4.
>
> **left 1 (1), right 2 (4):** left ki sabse oonchi 4, right me 4 ki deewar khadi. Index 1 pe paani kitna?
>
> **left 2, right 2:** dono ek hi bar pe mile. Is bar pe paani ho sakta tha?
>
> **Dekha?** Har round ek hi sawaal: kis taraf ka bar niptana safe hai.
> Wo faisla deewar (height) dekh ke kiya, ya ab tak ke max dekh ke? Max dekh ke (left ka max <= right ka max) chala ke dekh: shuru me dono max 0, ans kitna aaya?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> faisla `leftMax <= rightMax` pe (`[4,1,4,1] -> 0`, sahi 3)
>
> </details>

<details><summary>kyun SAFE + MILNE KI JAGAH (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **kyun SAFE:** jis taraf ki DEEWAR chhoti, wahi taraf niptao -- doosri taraf ek badi deewar pakki khadi hai,
> to had isi chhoti taraf ke max se tay hoti.
>
> **★ MILNE KI JAGAH:** dono pointer jahan milte, wo cell kabhi process nahi hota. Deewar dekh ke chalne se
> badi deewar apni jagah rukti -> dono SABSE UNCHI deewar pe milte, jahan paani hota hi nahi.

</details>

<details><summary>purana galat code (24-Sep theek kiya) (dry run ke baad khol)</summary>

```
★ 24-Sep THEEK KIYA (Arpan ka apna code):
★ PURANA (GALAT) jo yahan likha tha: faisla `leftMax <= rightMax` pe, leftMax=height[0] se shuru
(REFRESH pehle, ADD baad).
max abhi current deewar ko shaamil kiye bina -> milne ki jagah galat -> ek khamba chhoot jaata.
[4,1,4,1] pe 0 (sahi 3) · [4,5,3,1,4,4] pe 3 (sahi 4). 12 test pass the, random input pe ~1/5 galat.
```

</details>

<details><summary>bar ke upar paani ka formula (dry run ke baad khol)</summary>

> [!IMPORTANT]
> bar i ke upar paani = min(leftMax[i], rightMax[i]) - height[i]   (min: chhoti side se bah jaata)
> O(n) space wala: leftMax[] aage se, rightMax[] peeche se, ans += min(..) - height[i]

</details>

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

<details><summary>TASVEER + DRY RUN: [4,2,0,3,2,5] -> 9 (dry run ke baad khol)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-11 Container With Most Water · LC-407 Trapping Rain Water II (2D, dhaancha alag)



████████████████████████████████

<br>


#### ── AKELA SAWAAL (koi parivaar nahi): PALINDROMIC SUBSTRINGS, har index se beech se bahar phailo ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har i pe do baar solve (odd ek mid, even do mid), aur jab tak dono taraf same tab tak bahar phailo, har baar count++.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> palindromic   solve(i, i, s, count);   solve(i, i + 1, s, count);   (odd ek mid, even do mid)
>               while (i >= 0 && j < s.size() && s[i] == s[j]) { i--; j++; count++; }
> ```



████████████████████████████████

### ▸ PALINDROMIC SUBSTRINGS (LC-647)

**SAWAAL** Ek string di hai. Usme kitni substrings (lagaatar akshar) palindrome hain, wo gino. Akela akshar bhi palindrome gina jaata hai, aur alag jagah wali same substring alag gini jaati hai.

- **e.g.** `"aaa" -> 6`
- **kyun:** a, a, a (3) + aa, aa (2) + aaa (1) = 6
- **aur e.g.** `"abc" -> 3` · `"abba" -> 6`

<details><summary>SAAR (dry run ke baad khol)</summary>

### misaal "abcba"

```
★★ EXAMPLE (yahi yaad -> poora recall):   "abcba"
    a  b  c  b  a
          ^            "c"        <- center se shuru
       ^  ^  ^         "bcb"      <- ek kadam phaila (b==b)
    ^  ^  ^  ^  ^      "abcba"    <- aur phaila (a==a)
    => ek hi center se 3 palindrome mile -> har phailav pe count++
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye string likh:
>
> ```
> index:  0  1  2
> s    :  a  a  a
> ```
>
> **Sawaal:** string ke saare SUBSTRING (lagaatar akshar ka tukda) me se kitne palindrome? Akela akshar bhi palindrome. Alag jagah ka same tukda alag gina jaata.
> Jawab 6 hona chahiye: a, a, a (3) + "aa", "aa" (2) + "aaa" (1).
>
> **Chal, saath chalte hain.** Har index ko beech maan ke dono taraf phail.
>
> **index 0:** 'a' khud palindrome. Left me kuch nahi, phailna khatam. Aur index 0-1 ke beech se: "aa", palindrome.
>
> **index 1:** 'a' khud palindrome. Phaila: index 0 aur 2, dono 'a', to "aaa" bhi. Aur phaila to bahar. Aur index 1-2 ke beech se: "aa".
> Index 1 (akela) se kitni baar phaila aur kitne palindrome mile? Ginti har phailav pe badhegi, ya phailna rukne ke baad ek baar?
>
> **index 2:** 'a' khud palindrome. Index 2-3 ke beech: index 3 hai hi nahi. Pehle `s[2] == s[3]` padha aur range baad me dekhi, to?
>
> **Dekha?** Har index pe ek hi sawaal: yahan se dono taraf kitna phail sakta? Beech do tarah ke: ek akshar wala aur do akshar wala.
> Phailne ka kaam alag function me rakha aur ginti usme badhayi: bahar wali ginti me badlaav kaise dikhega?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `int count` (bina `&`) · `count++` loop ke baad ek baar · `s[i] == s[j] && i >= 0 && j < s.size()` (range pehle)
>
> Pehle recursion ki khushboo aayi; substring lagaatar hai, skip nahi, to choice nahi. Phir tera nikala: odd length ka ek mid, even ke do mid (`"abba"` me `bb` centre).
>
> </details>

<details><summary>ARPAN-LINE (jisse ye derive hua) (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **★ ARPAN-LINE (jisse ye derive hua):** "beech wala khada ho ke dono taraf poochta --
> 'tum dono same ho? aa jao mere paas'. same hue -> palindrome bana -> phir agli jodi se poochta."

</details>

**CODE**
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

**Milte-julte (mann ho to):** LC-5 Longest Palindromic Substring

