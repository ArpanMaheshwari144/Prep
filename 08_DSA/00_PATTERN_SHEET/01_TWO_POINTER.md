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
> **COPY PE DRY RUN** · nums = [0,1,0,3,12] (sheet band, copy khol, pen utha)
> 1. slow aur fast kahan se shuru, khud likh.
> 2. Har kadam ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> fast | nums[fast] | != 0? | swap(slow, fast) ke baad array | slow
> -----+------------+-------+--------------------------------+-----
>      |            |       |                                |
>      |            |       |                                |
>      |            |       |                                |
> ```
>
> 3. fast = 1 wali line pe ruk: agar `slow++` swap se PEHLE hota to 1 kis khaane me jaata, aur khaana 0 pe kya bachta?
> 4. 0 wali line pe fast kisne badhaya? `fast++` if ke andar hota to?
> 5. Loop khatam pe array kya bana? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `fast++` `if` ke andar (0 pe atak) · `slow++` swap se pehle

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
> **COPY PE DRY RUN** · nums = [1,1,2] (sheet band, copy khol, pen utha)
> 1. slow aur fast kahan se shuru, khud likh (pehla number khud unique hai).
> 2. Har kadam ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> fast | nums[fast] | nums[slow] | naya? | slow | array
> -----+------------+------------+-------+------+------
>      |            |            |       |      |
>      |            |            |       |      |
>      |            |            |       |      |
> ```
>
> 3. fast = 2 (naya 2) wali line pe: agar pehle `nums[slow] = nums[fast]` likhte, phir `slow++`, to khaana 0 ka 1 kahan jaata?
> 4. Loop khatam pe slow kya bacha, aur unique kitne? Lautana kya hai? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* pehle `nums[slow] = nums[fast]`, phir `slow++` (move zeroes wala kram) · `return slow` (index hai, ginti nahi)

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
> **COPY PE DRY RUN** · nums = [3,2,2,3], val = 3 (sheet band, copy khol, pen utha)
> 1. slow aur fast kahan se shuru, khud likh. val wale khaanon pe gola.
> 2. Har kadam ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> fast | nums[fast] | == val? | nums[slow] = ? | slow | array
> -----+------------+---------+----------------+------+------
>      |            |         |                |      |
>      |            |         |                |      |
>      |            |         |                |      |
> ```
>
> 3. fast = 1 (pehla 2) wali line pe: agar pehle `slow++` phir likhte, to khaana 0 pe kya bachta? wo val hai ya nahi?
> 4. Loop khatam pe slow kya bacha, aur bache kitne? `slow + 1` lautate to? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* pehle `slow++`, phir `nums[slow] = nums[fast]` · `return slow + 1` (remove dup jaisa)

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
> **COPY PE DRY RUN** · s = "abca" (sheet band, copy khol, pen utha)
> 1. left aur right kahan se shuru, khud nikaal (right ka index size se).
> 2. Har kadam ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> left | right | s[left] | s[right] | same? | ab kya?
> -----+-------+---------+----------+-------+--------
>      |       |         |          |       |
>      |       |         |          |       |
>      |       |         |          |       |
> ```
>
> 3. Pehli line pe: right = `s.size()` rakhte to s[right] kaunsa akshar padhta?
> 4. Loop khatam / return pe kya aaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `right = s.size()` (string ke bahar)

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
> **COPY PE DRY RUN** · s = "race a car" (sheet band, copy khol, pen utha)
> 1. har char ek khaane me likh, index nikaal. left aur right kahan se, khud likh.
> 2. Har kadam ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> left | right | s[left] | s[right] | tolower same? | alnum nahi kaun? | kaun hila / return
> -----+-------+---------+----------+---------------+------------------+-------------------
>      |       |         |          |               |                  |
>      |       |         |          |               |                  |
>      |       |         |          |               |                  |
> ```
>
> 3. left = 3 ('e'), right = 6 (' ') wali line pe: dono alag hain, phir bhi false abhi kyun nahi lauta? kaunsi ungli hili, kyun?
> 4. 'R' aur 'r' hote to seedha `==` se same nikalte?
> 5. Loop khatam / return pe kya aaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* mismatch pe turant `return false` (space / comma skip nahi) · seedha `s[left] == s[right]` (tolower nahi)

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
> **COPY PE DRY RUN** · s = "abcca" (sheet band, copy khol, pen utha)
> 1. left aur right kahan se, khud likh.
> 2. Har kadam ki ek line bhar, pehle mismatch tak:
>
> ```
> left | right | s[left] | s[right] | same? | left+1..right palindrome? | left..right-1 palindrome?
> -----+-------+---------+----------+-------+---------------------------+--------------------------
>      |       |         |          |       |                           |
>      |       |         |          |       |                           |
>      |       |         |          |       |                           |
> ```
>
> 3. Mismatch wali line pe: agar sirf `right - 1` wala raasta (right delete) dekhte to "abcca" pe jawab kya aata?
> 4. Return pe kya aaya? Ab neeche code se mila.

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
> **COPY PE DRY RUN** · s = "IceCreAm" (sheet band, copy khol, pen utha)
> 1. har char ek khaane me, index nikaal, vowel pe gola (bade bhi). left aur right kahan se, khud likh.
> 2. Har kadam ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> left | right | s[left] | s[right] | dono vowel? | kya kiya | string
> -----+-------+---------+----------+-------------+----------+-------
>      |       |         |          |             |          |
>      |       |         |          |             |          |
>      |       |         |          |             |          |
> ```
>
> 3. Agar `isVowel` me sirf chhote a e i o u hote to 'I' aur 'A' ka kya hota, jawab kya aata?
> 4. Loop khatam pe string kya bani? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `while (left <= right)` (beech ka akela khud se swap) · `isVowel` me sirf a e i o u (bade bhi)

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
> **COPY PE DRY RUN** · height = [1,8,6,2,5,4,8,3,7] (sheet band, copy khol, pen utha)
> 1. low, high aur max_area shuru me kya, khud likh.
> 2. Har round ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> low | high | width | chhoti height | area | max_area | ab kaun hile?
> ----+------+-------+---------------+------+----------+--------------
>     |      |       |               |      |          |
>     |      |       |               |      |          |
>     |      |       |               |      |          |
> ```
>
> 3. Pehli line pe (low = 1, high = 7): agar BADI (7) wala andar hilate, to jab tak low 0 pe khada hai, area kabhi 1 x width se upar ja sakta?
> 4. Loop khatam pe max_area kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* badi height wala pointer andar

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
> **COPY PE DRY RUN** · nums = [2,7,11,15], target = 9 (sheet band, copy khol, pen utha)
> 1. upar 0-based index, neeche 1-based likh. left aur right kahan se, khud likh.
> 2. Har round ki ek line bhar, jab tak jodi na mile:
>
> ```
> left | right | nums[left] + nums[right] | target se? | ab kaun hile?
> -----+-------+--------------------------+------------+--------------
>      |       |                          |            |
>      |       |                          |            |
>      |       |                          |            |
> ```
>
> 3. Jodi mili tab left, right kitne the? Sawaal kaunsa index maangta, upar wala ya neeche wala?
> 4. Return pe kya aaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `return {left, right}` (1-based chahiye) · `left <= right` (ek index do baar)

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
> **COPY PE DRY RUN** · c = 11 (sheet band, copy khol, pen utha)
> 1. low aur high kahan se, khud nikaal (high tak kitna ja sakta?).
> 2. Har round ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> low | high | low*low + high*high | c se? | ab kaun hile?
> ----+------+---------------------+-------+--------------
>     |      |                     |       |
>     |      |                     |       |
>     |      |                     |       |
> ```
>
> 3. Ab c = 2 pe bhi do line bhar: low aur high ek hi number pe aaye, `low < high` hota to jawab kya aata?
> 4. Loop khatam pe c = 11 ka jawab kya aaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `low < high` (a == b chhoot jaata) · `low * low + high * high` int me (cast guna se pehle)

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
> **COPY PE DRY RUN** · nums = [-1,0,1,2,-1,-4] (sheet band, copy khol, pen utha)
> 1. pehle sort karke likh. i, low, high, sum kahan se, khud likh.
> 2. Har round ki ek line bhar, jab tak bahar wala loop khatam na ho:
>
> ```
> i | nums[i] | skip? | low | high | nums[low] + nums[high] | sum se? | ab kya?
> --+---------+-------+-----+------+------------------------+---------+--------
>   |         |       |     |      |                        |         |
>   |         |       |     |      |                        |         |
>   |         |       |     |      |                        |         |
>   |         |       |     |      |                        |         |
> ```
>
> 3. Jahan jodi mili: skip ke baad `low++`, `high--` na karte to agla round kis jodi pe hota?
> 4. Sorted me dono -1 bagal me hain. i = 2 pe `continue` na hota to ans me kya dobara aata?
> 5. Loop khatam pe ans me kitne triplet bache? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* match pe sirf skip loop, uske baad `low++` / `high--` nahi · `nums[low] == nums[low + 1] && low < high` (range pehle) · `nums[i] == nums[i - 1]` bina `i > 0`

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



████████████████████████████████

#### ── FAMILY: fill-from-END (result peeche se bharo, bada element end me) ──

### ▸ SQUARES OF SORTED ARR (LC-977)

**SAWAAL** Ek SORTED array diya hai jisme minus number bhi ho sakte hain. Har number ka square nikaalo, aur jawab wala array bhi sorted hona chahiye. Dobara sort() nahi lagana, ek hi baar me (O(n)) karna hai.

- **e.g.** `[-4,-1,0,3,10] -> [0,1,9,16,100]`
- **kyun:** -4 ka square 16 hai, isliye sabse bade square dono SIRE pe hote, beech me nahi
- **aur e.g.** `[-7,-3,2,3,11] -> [4,9,9,49,121]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · nums = [-4,-1,0,3,10] (sheet band, copy khol, pen utha)
> 1. ans ke 5 khaali dabbe bana. left, right, k kahan se, khud likh.
> 2. Har round ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> left | right | sq(left) | sq(right) | bada kaun? | ans[k] = | k | ans
> -----+-------+----------+-----------+------------+----------+---+----
>      |       |          |           |            |          |   |
>      |       |          |           |            |          |   |
>      |       |          |           |            |          |   |
> ```
>
> 3. Aakhri line pe left == right hai. `left < right` hota to ans[0] me kya bachta?
> 4. Loop khatam pe ans kya bana? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `left < right` (ans[0] khaali)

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
> **COPY PE DRY RUN** · nums1 = [1,2,3,0,0,0] (m = 3), nums2 = [2,5,6] (n = 3) (sheet band, copy khol, pen utha)
> 1. i, j, k kahan se, khud nikaal (k = nums1 ka aakhri khaana).
> 2. Har round ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | j | nums1[i] | nums2[j] | bada kaun? | nums1[k] = | k | nums1
> --+---+----------+----------+------------+------------+---+------
>   |   |          |          |            |            |   |
>   |   |          |          |            |            |   |
>   |   |          |          |            |            |   |
> ```
>
> 3. Main loop ruka tab i aur j kitne? Kaunsa while aage chala, kaunsa nahi?
> 4. Ab nums1 = [0] (m = 0), nums2 = [1] (n = 1) pe: main loop chala? 1 kis loop se aaya, wahan `nums1[j]` likhte to kya aata?
> 5. Loop khatam pe nums1 kya bana? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `k = m*n - 1` · `while (i >= 0 || j >= 0)` (-1 index) · aakhri loop me `nums1[k] = nums1[j]`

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



████████████████████████████████

#### ── FAMILY: PARTITION / swap-in-place (category me baanto, galat jagah pe swap) ──

### ▸ SORT COLORS (0,1,2) (LC-75)

**SAWAAL** Ek array me sirf 0, 1 aur 2 hain. Inhe isi array me sort karna hai (pehle saare 0, phir 1, phir 2). sort() nahi lagana, ek hi pass me karna hai.

- **e.g.** `[2,0,2,1,1,0] -> [0,0,1,1,2,2]`
- **aur e.g.** `[2,0,1] -> [0,1,2]` · `[1,0,2,1,0] -> [0,0,1,1,2]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · nums = [2,0,1] (sheet band, copy khol, pen utha)
> 1. low, mid, high kahan se, khud likh.
> 2. Har round ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> low | mid | high | nums[mid] | kya kiya | array
> ----+-----+------+-----------+----------+------
>     |     |      |           |          |
>     |     |      |           |          |
>     |     |      |           |          |
> ```
>
> 3. Jis line pe mid == high hai: `while (mid < high)` hota to ye line chalti? array kya reh jaata?
> 4. Loop khatam pe array kya bana? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `while (mid < high)` · 2 pe swap ke baad `mid++` (high se aaya bina dekhe)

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
> **COPY PE DRY RUN** · nums = [3,1,2,4] (sheet band, copy khol, pen utha)
> 1. even pe gola. left aur right kahan se, khud likh.
> 2. Har round ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> left | right | nums[left] | nums[right] | dono galat jagah? | kya kiya | array
> -----+-------+------------+-------------+-------------------+----------+------
>      |       |            |             |                   |          |
>      |       |            |             |                   |          |
>      |       |            |             |                   |          |
> ```
>
> 3. Ab [1,2] ko ulta soch: [2,1]. left even, right odd: swap karna chahiye? karte to kya banta?
> 4. Loop khatam pe array kya bana, even pehle? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* left even + right odd pe bhi swap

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
> **COPY PE DRY RUN** · s = "abc", t = "ahbgdc" (sheet band, copy khol, pen utha)
> 1. s upar, t neeche likh. i aur j kahan se, khud likh.
> 2. Har round ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | j | s[i] | t[j] | mila? | kaun hila?
> --+---+------+------+-------+-----------
>   |   |      |      |       |
>   |   |      |      |       |
>   |   |      |      |       |
> ```
>
> 3. j = 1 ('h') wali line pe mismatch: agar i bhi badhta to 'b' ko t me kabhi dhoondhte?
> 4. Loop khatam pe i kahan khada, s.size() se kya rishta? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* mismatch pe `i++` bhi · `while (i < s.size() || j < t.size())`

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
> **BRUTE PE CHALAO** (pehle ye, jawab mat dekh): [0,1,0,2,1,0,1,3,2,1,2,1] me index 5 (oonchai 0) pe khade ho: paani kitna rukega? kis-kis ko dekhna pada, kis taraf? pehle bar (index 0) pe kya? har bar pe yahi dobara karoge to kitna kaam? kya pehle se rakh loge?
>
> <details><summary>Nikal liya? Ab milao (Arpan ka nikala)</summary>
>
> - **BRUTE SE KAISE NIKLA** (Arpan, 5-Dec): har bar pe khade ho -> peeche sabse oonchi building, aage sabse oonchi building, dono ka min - apni oonchai = paani ([0,1,0,2,1,0,1,3,2,1,2,1] me index 5: peeche 2, aage 3, min 2, 2 - 0 = 2). Pehla bar: baayein deewar nahi, paani beh jaata. Har bar pe peeche / aage dobara dhoondhna bekaar -> do array (leftMax, rightMax), ya do variable leftMax / rightMax + do pointer: chhoti taraf chalo, ans += max - apni oonchai.
>
> </details>
>
> **COPY PE DRY RUN** · height = [4,1,4,1] (sheet band, copy khol, pen utha)
> 1. left, right, leftMax, rightMax, ans shuru me kya, khud soch (abhi koi deewar nahi dekhi).
> 2. Har round ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> left | right | h[left] <= h[right]? | kaunsi taraf | max > apni? | leftMax | rightMax | ans
> -----+-------+----------------------+--------------+-------------+---------+----------+----
>      |       |                      |              |             |         |          |
>      |       |                      |              |             |         |          |
>      |       |                      |              |             |         |          |
> ```
>
> 3. Ab faisla `leftMax <= rightMax` pe karke yahi table dobara bhar: khamba 1 ka paani aaya?
> 4. Loop khatam pe ans kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* faisla `leftMax <= rightMax` pe (`[4,1,4,1] -> 0`, sahi 3)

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
> **COPY PE DRY RUN** · s = "aaa" (sheet band, copy khol, pen utha)
> 1. count kahan se, khud likh. Har i pe do center: solve(i, i) aur solve(i, i+1).
> 2. Har phailav ki ek line bhar, jab tak bahar wala loop khatam na ho:
>
> ```
> center | i | j | range ok? | s[i] == s[j]? | count
> -------+---+---+-----------+---------------+------
>        |   |   |           |               |
>        |   |   |           |               |
>        |   |   |           |               |
>        |   |   |           |               |
> ```
>
> 3. Center (1,1) pe kitni baar phaila? `count++` loop ke baad ek hi baar hota to yahan kitne gine jaate?
> 4. solve(2,3) pe j = 3: shart me pehle `s[i] == s[j]` padhte to s[3] kya hai?
> 5. Loop khatam pe count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `int count` (bina `&`) · `count++` loop ke baad ek baar · `s[i] == s[j] && i >= 0 && j < s.size()` (range pehle)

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

