## PATTERN 3 — HASHING

> [!CAUTION]
> ## Arpan bhai, ye HASHING hai. Ek chaal jo baar-baar aati hai, ise yaad rakh:
>
> **Pehle map me partner DEKHO, phir apna DAALO.**
> Ulta kiya to number khud se hi jodi bana lega. Two Sum me yahi fisla tha: `mp[nums[i]] = i` check se pehle likh diya.
>
> **Yaad hai?** Aaj (13-Dec) longest subarray sum ke redo me `[1,-1,5,-2,3]`, k = 3 pe tune khud pakda tha ki `mp[0] = -1` kyun:
> index 0 se 3 tak jod 3, tukda 4 lamba. `mp[0] = 0` rakha to 3 - 0 = 3 aata, sahi 4 hai.

**Is file ke upar:** KAB · ek dhaancha (pehle dekho, phir daalo) · milte-julte

<br>

---

<br>

> [!IMPORTANT]
> **BROAD IDEA:** hashmap/hashset = O(1) lookup. "pehle dekha?" / "complement hai?" / count -> O(n).
>
> **KAB:** "pehle dekha?" · "jodi / complement hai?" · "kitni baar aaya?" · grouping (anagram)
>
> **Aasaan shabdon me:** map / set me dekhna O(1), poora kaam O(n).

<br>

---

<br>

**★ MILTE-JULTE** (longest consecutive vs LIS): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE B dekh.

<br>

---

<br>

### COMMON SKELETON (seen / complement / count family -- ek pass):

```
    map/set banao                      // kabhi PRELOAD: two-sum khaali · subarray-sum-k -> mp{0:1}
    for x in arr:
        CHECK pehle                    // map me complement/seen/count hai? -> ans use/count
        UPDATE baad                    // map me x daalo / count++ (warna x KHUD se match kar leta)
```

Har hashing Q one-pass nahi: group-anagrams = pehle poora map bharo phir output · longest-consec = set-membership. Ye skeleton sirf "seen / complement / count" family ke liye.



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: 2-MAP BIJECTION  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Isomorphic Strings (LC-205) -> Word Pattern (LC-290).**
>
> Dhaancha (tera hi code): DO map, dono taraf ka rishta pakka
> ```
> Isomorphic Strings (LC-205)
>     unordered_map<char, char> mp1;                 (s -> t)
>     unordered_map<char, char> mp2;                 (t -> s)
>     for (int i = 0; i < s.size(); i++) {
>         if ((mp1.count(s[i]) == 1 && mp1[s[i]] != t[i]) ||      (s[i] pehle se kisi AUR se juda)
>             (mp2.count(t[i]) == 1 && mp2[t[i]] != s[i]))        (t[i] pehle se kisi AUR se juda)
>             return false;
>         else {                                     (check ke BAAD dono me likho)
>             mp1[s[i]] = t[i];
>             mp2[t[i]] = s[i];
>         }
>     }
>     return true;
>
>
> Word Pattern (LC-290)                              <- upar wala, bas t[i] ki jagah WORD
>     unordered_map<char, string> mp1;
>     unordered_map<string, char> mp2;
>     stringstream ss(s);
>     string word;
>     int i = 0;                                     (pattern ka index)
>     int j = 0;                                     (kitne word aaye)
>     while (ss >> word) {
>         if (i < pattern.size()) {                  (word zyada ho sakte, pattern ke bahar mat padho)
>             if ((mp1.count(pattern[i]) == 1 && mp1[pattern[i]] != word) ||
>                 (mp2.count(word) == 1 && mp2[word] != pattern[i]))
>                 return false;
>             else {
>                 mp1[pattern[i]] = word;
>                 mp2[word] = pattern[i];
>             }
>             i++;
>         }
>         j++;                                       (if ke BAHAR: har word gino)
>     }
>     return pattern.size() == j;                    (shabd aur character barabar?)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Isomorphic Strings, LC-205):** pehle map me likh diya, phir check kiya
>
> **Raasta:** s = "foo", t = "bar"   (sahi jawab: false).
>
> ```
> i = 0     f -> b     mp1[f] = b likha
> i = 1     o -> a     mp1[o] = a likha
> i = 2     o -> r     mp1[o] = r likha, purana a mit gaya
>                      ab check: mp1[o] = r,  t[2] = r
> ```
>
> - i = 2 ke check me takraav dikhega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi dikhega, r ko r se hi mila raha. true aata (galat).
> - Pehle check, takraav na ho tabhi dono map me likho.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Isomorphic Strings (LC-205) me sirf ek map mp1 (s -> t) rakha.** test case: s = "ab", t = "aa"   (sahi jawab: false)
> ```
> i = 0   a -> a     mp1 me a naya            takraav nahi      mp1 = {a: a}
> i = 1   b -> a     mp1 me b naya            takraav nahi      mp1 = {a: a, b: a}
> loop khatam  ->  true   (GALAT)
> ```
>
> Ab mp2 (t -> s) bhi rakh ke i = 1 chala:
>
> - t ka `a` pehle kis se juda tha?
> - Ab kaun maang raha?
>
> <details><summary>Chala liya? Ab milao (Arpan, 18-Dec sheet revise)</summary>
>
> - s ke `a` se.
> - Ab s ka `b` maang raha. t ka EK hi `a` do alag (a aur b) se jud gaya.
> - Ek map sirf s -> t dekhta: a -> a, b -> a, koi takraav nahi dikhta. Ye sirf t -> s wala map pakadta.
> - Ek map rakha to ek check kamzor, gir jaata.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal: Word Pattern (LC-290) me `j++` ko if ke ANDAR rakha.** test case: pattern = "abba", s = "dog cat cat dog fish"   (sahi jawab: false)
> ```
> dog cat cat dog   ->   i = 4, j = 4
> fish              ->   i < 4 nahi, if ke andar gaye hi nahi, j = 4
> 4 == 4  ->  true   (GALAT)
> ```
>
> - Kul word kitne the? Galat wale j ne kitne gine?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Word 5 the, gine 4. fish chhoot gaya.
> - `j++` if ke BAHAR, while ke andar: har word pe.
> - Tab j = 5, 4 == 5 nahi, false.
>
> </details>

### ▸ ISOMORPHIC STRINGS (LC-205)

**SAWAAL**

Do barabar length ki string s aur t di hain.
Kya s ke har character ko kisi ek pakke character se badal ke t ban sakti hai?
Ek character hamesha ek hi character banega, aur do alag character ek hi character nahi ban sakte (one-to-one).
true ya false lautao.

**Example 1**
```
Input:  s = "paper", t = "title"
Output: true
Kyun:   s :  p  a  p  e  r
        t :  t  i  t  l  e
        p->t, a->i, e->l, r->e. dono 'p' dono baar 't' bane, har jagah wahi mapping.
        do alag char ek hi char pe nahi gaye.
```

<details><summary>TRUE / FALSE wala chal ke (dry run ke baad khol)</summary>

- TRUE wala chal ke: "egg", "add"
- i=0: e aur a dono naye -> e ke a, a ke e (mp1[e]=a, mp2[a]=e)
- i=1: g aur d dono naye -> g ke d, d ke g
- i=2: g pehle se hai, mp1[g] = d, aur t me bhi d aaya -> theek. d ka bhi mp2[d] = g -> theek
- -> loop poora, koi clash nahi -> true
- FALSE wala chal ke: "foo", "bar"
- i=0: f ke b, b ke f -> theek
- i=1: o ke a, a ke o -> theek
- i=2: o pehle se hai, mp1[o] = a, par t me aaya r -> a != r, clash -> false

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> s :  f  o  o
> t :  b  a  r
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> false. o pehle a bana, ab r banna chahta.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> i = 0   f aur b dono naye        -> joda f <-> b      jode: f-b
> i = 1   o aur a dono naye        -> joda o <-> a      jode: f-b, o-a
> i = 2   o phir aaya, neeche r    -> o pehle kiska tha?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "character -> uska joda" kis DS me rakhoge? Sirf s ki taraf ka kaafi, ya t ki taraf ka bhi?
> 2. Joda pehle jaanchoge ya pehle likhoge? i = 2 pe pehle `o -> r` likh diya, phir milaya, to?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **do map:** s -> t aur t -> s. "ab", "aa" pe sirf s -> t dekha to b -> a pe kuch nahi pakadta.
> - **`count()` pehle:** seedha `mp1[x]` padha to khaali key ban jaati.
> - **check pehle, save baad:** pehle `mp1[o] = r` likha to r se hi milega, clash chhup jaata.
> - **(Arpan, 6-Nov)** "foo", "bar": f -> b, o -> a, phir o -> r = clash -> false.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> sirf ek map `mp1` (s->t) (ulti taraf chhooti) · seedha `mp1[s[i]] != t[i]` (count() pehle nahi) · check se pehle save (clash chhup gaya)
>
> </details>

**CODE**
```cpp
bool isIsomorphic(string s, string t) {
    unordered_map<char, char> mp1;          // s -> t
    unordered_map<char, char> mp2;          // ★ t -> s ("ab"->"aa" clash sirf ULTI taraf pakadta)
    for (int i = 0; i < s.size(); i++) {
        if ((mp1.count(s[i]) == 1 && mp1[s[i]] != t[i]) ||   // ★ count() pehle: seedha mp1[x] khaali key
            (mp2.count(t[i]) == 1 && mp2[t[i]] != s[i]))     //   bana ke galat clash deta
                                                              // (tera comment) "map khaali?" wala alag check faltu: key na ho to
                                                              //   count() 0 deta, clash nahi, neeche joda ban jaata
            return false;                   // || : kisi bhi EK taraf clash = 1-to-1 nahi
        else {
            mp1[s[i]] = t[i];               // check ke BAAD dono taraf mapping save
                                            // ★ pehle save kiya to "foo", "bar" me i = 2 pe mp1[o] = r ho jaata (purana a mit gaya),
                                            // ★ phir check r se hi milta = clash chhup jaata, true aata (sahi false)
            mp2[t[i]] = s[i];
        }
    }
    return true;                            // bina clash poora chala = isomorphic
}
```

**Milte-julte (mann ho to):** LC-890 Find and Replace Pattern



<br>

<p align="center">████████████████</p>

<br>

### ▸ WORD PATTERN (LC-290)

**SAWAAL**

Ek pattern (character) aur ek string s (space se alag words) di hai.
Kya pattern ka har character hamesha ek hi word se juda hai, aur har word hamesha ek hi character se?
Isomorphic jaisa hi, bas character ki jagah word. true ya false lautao.

**Example 1**
```
Input:  pattern = "abba", s = "dog cat cat dog"
Output: true
Kyun:   pattern :  a    b    b    a
        s       :  dog  cat  cat  dog
        a->dog, b->cat. mapping kahin nahi tooti.
```

**Example 2**
```
Input:  pattern = "abba", s = "dog cat cat fish"
Output: false
Kyun:   pehle 'a' -> dog bana. aakhri 'a' pe "fish" aaya.
        ek character do alag word se juda, mapping tooti.
```

**Example 3**
```
Input:  pattern = "aaaa", s = "dog cat cat dog"
Output: false
Kyun:   'a' pehle dog, phir cat se juda. ek character ek hi word se judna chahiye tha.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ISOMORPHIC ka bhai.
- Isomorphic me character <-> character ka joda tha. Yahan joda kis-kis ka, aur s ko tukdon me kaise todoge?
- copy pe "abba", "dog cat cat fish" chala: dono column bana, clash kahan dikha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> pattern :  a    b    b    a
> s       :  dog  cat  cat  dog
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true. a = dog, b = cat, kahin joda nahi toota.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> word dog   pattern[0] = a   dono naye   -> joda a <-> dog     jode: a-dog
> word cat   pattern[1] = b   dono naye   -> joda b <-> cat     jode: a-dog, b-cat
> word cat   pattern[2] = b   b pehle cat ka, word bhi cat  -> theek
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. s se ek-ek word kaise nikaaloge? Aur pattern "abba" pe kaise chaloge, jisme space hi nahi?
> 2. s me ek word aur hota ("dog cat cat dog fish"): wo kaise gina jaaye, aur ant me kis-kis ko milaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ISOMORPHIC hi:** do map, char <-> word, wahi clash line.
> - **`stringstream ss(s); ss >> word`:** words space pe toote. Pattern pe index `i` se chalo.
> - **`j++` `if` ke bahar:** har word gino, extra bhi.
> - **ant me `pattern.size() == j`:** warna extra word wala galat true.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> ant me seedha `return true` (words ginna bhoola) · `j++` `if` ke andar (extra word nahi gina) · bina guard `pattern[i]` padha (words zyada, bahar padha)
>
> `while (ss >> word && ss2 >> word2)` dono string pe: pattern `"abba"` me space hi nahi, `>>` se tootega nahi. Pattern pe index `i` se chalo.
>
> </details>

**CODE**
```cpp
bool wordPattern(string pattern, string s) {   // = ISOMORPHIC, bas char <-> WORD
    unordered_map<char, string> mp1;
    unordered_map<string, char> mp2;
    stringstream ss(s);                     // ★ delta 1: input = word-stream (<sstream>)
    string word;
    int i = 0;                              // i = pattern ka index
    int j = 0;                              // j = words ki ginti
    while (ss >> word) {
        if (i < pattern.size()) {           // i<size: words zyada hon to pattern[i] bahar na padhe
            if ((mp1.count(pattern[i]) == 1 && mp1[pattern[i]] != word) ||   // delta 2: key =
                (mp2.count(word) == 1 && mp2[word] != pattern[i]))           //   pattern[i] <-> word
                                                                             // (tera comment) "map khaali?" check faltu: count() 0 = clash nahi
                return false;               // ISOMORPHIC ki EXACT clash line
            else {
                mp1[pattern[i]] = word;     // check ke BAAD save
                mp2[word] = pattern[i];
            }
            i++;                            // agla pattern char
        }
        j++;                                // if ke BAHAR: har word gino, extra word bhi
    }
    return (pattern.size() == j) ? true : false;   // ★ delta 3: words ki ginti == pattern length
}                                           //   warna "a","dog cat" galat true
```

**Milte-julte (mann ho to):** LC-291 Word Pattern II (backtracking, dhaancha alag)

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: 2-MAP BIJECTION  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): TWO SUM, partner pehle dekha? check pehle, daalo baad ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: map me (target - number) pehle dhoondho, mila to dono index; phir apna number daalo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Two Sum (LC-1)
> unordered_map<int, int> mp;                        (value -> index)
> for (int i = 0; i < nums.size(); i++) {
>     if (mp.find(target - nums[i]) != mp.end())     (PEHLE partner dekho)
>         return {mp[target - nums[i]], i};
>     mp[nums[i]] = i;                               (PHIR apna daalo)
> }
> return {-1, -1};
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Two Sum, LC-1):** `mp[nums[i]] = i` check se PEHLE likha tha
>
> **Raasta:** nums = [3, 2, 4], target = 6   (sahi: [1, 2]). i = 0 pe 3 daal diya, phir 6 - 3 = 3 dhoondha.
>
> - Jo 3 mila uska index dekh: koi doosra hai, ya khud?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Khud hi mila, [0, 0] aata (galat).
> - Pehle partner dekho, phir apna daalo.
>
> </details>

### ▸ TWO SUM (LC-1)

**SAWAAL**

Ek array aur ek target diya hai.
Wo do index lautao jin pe rakhe numbers ka jod target ke barabar ho.
Jawab hamesha ek hi hai, aur ek hi number do baar nahi le sakte.

**Example 1**
```
Input:  nums = [2,7,11,15], target = 9
Output: [0,1]
Kyun:   index :  0  1  2   3
        nums  :  2  7  11  15
        nums[0] + nums[1] = 2 + 7 = 9.
```

**Example 2**
```
Input:  nums = [3,2,4], target = 6
Output: [1,2]
Kyun:   2 + 4 = 6 (index 1, 2).
        3 + 3 bhi 6 hota, par index 0 ka 3 do baar nahi le sakte.
```

**Example 3**
```
Input:  nums = [3,3], target = 6
Output: [0,1]
Kyun:   do alag index pe 3: 3 + 3 = 6. alag index hain, to chalega.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** target = 9
>
> ```
> nums :  2   7   11   15
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2 + 7 = 9 -> [0, 1].
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> i = 0   aaya 2   chahiye 9 - 2 = 7   peeche? koi nahi     -> 2 yaad rakh
> i = 1   aaya 7   chahiye 2           peeche? kis index pe?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "number" aur "uska index" dono rakhe, aur turant bata de: kaunsa DS?
> 2. Pehle map me dhoondhoge ya pehle apna number daaloge? Ulta kiya to kya bigad sakta?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {value -> index}:** jawab me index chahiye, number nahi.
> - **check pehle, daalo baad:** warna [3,3] pe i = 0 ka 3 khud se mil jaata -> `[0, 0]`.
> - **`target - nums[i]`** dhoondho.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `mp[nums[i]] = i` check se pehle (khud se match)
>
> </details>

**CODE**
```cpp
vector<int> twoSum(vector<int> &nums, int target) {
    unordered_map<int, int> mp;             // {value -> index}
    for (int i = 0; i < nums.size(); i++) {
        if (mp.find(target - nums[i]) != mp.end())   // ★ CHECK pehle: (target - num) pehle dekha?
            return {mp[target - nums[i]], i};        // mila -> dono index
        mp[nums[i]] = i;                    // ★ daalo BAAD: taaki num khud se match na kare
    }
    return {-1, -1};
}
```

**Milte-julte (mann ho to):** LC-1679 Max Number of K-Sum Pairs · LC-2006 Count Number of Pairs With Absolute Difference K



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): VALID ANAGRAM, ek map me ++ aur -- ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: s pe ++, t pe --, sab 0 bache to anagram.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Valid Anagram (LC-242)
> if (s.size() != t.size())                          (sabse pehle)
>     return 0;                                      (0 = false)
> unordered_map<char, int> mp;
> for (auto &it : s)
>     mp[it]++;
> for (auto &it : t)
>     mp[it]--;
> for (auto &it : mp) {
>     if (it.second != 0)
>         return false;
> }
> return true;                                       (sab 0)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Valid Anagram, LC-242):** `if (it.second > 1)` likha tha
>
> **Raasta:** s = "rat", t = "car"   (sahi jawab: false). Dono loop ke baad ginti:
>
> ```
> a    0
> r    0
> t    1
> c   -1
> ```
>
> - `> 1` ne inme se kaun pakda?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Koi nahi, true aata (galat).
> - t aur c dono bache hain, isliye `it.second != 0`.
>
> </details>

### ▸ VALID ANAGRAM (LC-242)

**SAWAAL**

Do string s aur t di hain.
Kya t, s ka anagram hai, matlab dono me same character utni hi baar hain, bas order alag ho sakta hai?
true ya false lautao.

**Example 1**
```
Input:  s = "anagram", t = "nagaram"
Output: true
Kyun:   dono me a=3, n=1, g=1, r=1, m=1. bas order alag.
```

**Example 2**
```
Input:  s = "rat", t = "car"
Output: false
Kyun:   s me 't' hai, t me nahi. t me 'c' hai, s me nahi.
```

**Example 3**
```
Input:  s = "a", t = "ab"
Output: false
Kyun:   length hi alag (1 aur 2). t me 'b' extra hai.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> s :  a n a g r a m
> t :  n a g a r a m
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true. Dono me a 3, n 1, g 1, r 1, m 1.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> s padha          -> a: 3   n: 1   g: 1   r: 1   m: 1
> t ka n   kaata   -> n: 0
> t ka a   kaata   -> a: 2   ... aise hi saare kaat
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Saara kaatne ke baad map me kya dekhoge? Sab 0 hone chahiye, ya sirf plus wale?
> 2. Ginti shuru karne se pehle dono string me kya dekh lo to seedha false bol sakte ho?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {character -> ginti}:** s pe ++, t pe --.
> - **length alag -> turant false.**
> - **teesra loop: koi bhi ginti `!= 0` -> false**, sab 0 -> true.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `if (it.second > 1)` likha tha, sahi `!= 0` ("rat", "car" pe t ki ginti 1 bachi (r ki 0 ho gayi, c ki -1), `> 1` ne nahi pakdi)
>
> Tera nikala chhota raasta: length barabar check ke baad doosre loop me hi `mp[it]--` aur `< 0` pe `return false`, teesra loop chahiye hi nahi.
>
> </details>

**CODE**
```cpp
bool isAnagram(string s, string t) {        // har char ka count barabar? (count[26] ya map)
    if (s.size() != t.size())
        return 0;                           // length alag -> turant false
    unordered_map<char, int> mp;
    for (auto &it : s)
        mp[it]++;                           // s se ++
    for (auto &it : t)
        mp[it]--;                           // t se --
    for (auto &it : mp) {
        if (it.second != 0)                 // ★ != 0 (sirf > 0 nahi, -ve bhi aata)
                                            //   (length pehle jaanchi hai, isliye > 0 bhi kaafi; != 0 bhi sahi)
                                            // ★ > 1 NAHI (ye likha tha): "rat", "car" pe t ki ginti 1 bachi (c ki -1),
                                            // ★ > 1 ne nahi pakdi = true aaya, sahi false
            return false;
    }
    return true;                            // sab ZERO -> anagram
}
```

**Milte-julte (mann ho to):** LC-383 Ransom Note · LC-1347 Minimum Number of Steps to Make Two Strings Anagram



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): GROUP ANAGRAMS, sorted string = chaabi ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har shabd ko sort karo, wahi map ki chaabi.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Group Anagrams (LC-49)
> unordered_map<string, vector<string>> mp;          (sorted shabd -> us group ke shabdon ki list)
> for (auto &it : strs) {
>     string key = it;
>     sort(begin(key), end(key));                    ("eat", "tea" dono -> "aet")
>     mp[key].push_back(it);
> }
> vector<vector<string>> ans;
> for (auto &it : mp)
>     ans.push_back(it.second);                      (map ki har list = ek group)
> return ans;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Group Anagrams, LC-49):** asli shabd ko hi sort kar diya, `key = it` copy nahi li
>
> **Raasta:** "eat" ko hi sort kiya to `it` khud "aet" ban gaya.
>
> - Ab group me kya push hoga?
> - Jawab me kaunsa shabd chahiye?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - "aet" chala jaata (galat).
> - Chahiye "eat".
> - Isliye pehle `string key = it;`, sort sirf `key` pe, push `it`.
>
> </details>

### ▸ GROUP ANAGRAMS (LC-49)

**SAWAAL**

Strings ka ek array diya hai.
Jo strings aapas me anagram hain (same character, order alag), unhe ek group me daalo.
Saare group lautao.

**Example 1**
```
Input:  strs = ["eat","tea","tan","ate","nat","bat"]
Output: [eat,tea,ate] [tan,nat] [bat]
Kyun:   eat / tea / ate: teeno me a, e, t (sorted "aet").
        tan / nat: dono me a, n, t (sorted "ant").
        bat: a, b, t (sorted "abt"), iska koi saathi nahi, akela.
        3 alag character-set = 3 group.
```

**Example 2**
```
Input:  strs = [""]
Output: [""]
Kyun:   ek hi string (khaali), apna group khud.
```

**Example 3**
```
Input:  strs = ["a"]
Output: ["a"]
Kyun:   ek hi string, apna group khud.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar VALID ANAGRAM ka bhai.
- Valid anagram me do string milayi. Yahan bahut saari string hain: har jodi milaoge to kitne compare? kam kaise ho?
- copy pe ["ab","ba","b"] chala: kaun-kaun ek group me, aur unme kya same hai?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> words :  eat   tea   tan   ate   nat   bat
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [eat, tea, ate]  [tan, nat]  [bat]
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> eat   sort kiya: a e t   -> naya group "aet":  [eat]
> tea   sort kiya: a e t   -> wahi group:        [eat, tea]
> tan   sort kiya: ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "pehchaan" aur "us group ke words" dono kis DS me?
> 2. Pehchaan banate waqt word ko hi sort kar diya, to group me kya jaayega: tea ya aet?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {sorted word -> words ki list}:** same key = same group.
> - **`string key = it;` phir `sort(key)`:** copy pe sort karo, asli word group me jaaye.
> - ant me map ki har list = ek group.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> asli word hi sort kiya, `key = it` copy nahi li (group me "aet" gaya)
>
> </details>

<br>

> [!IMPORTANT]
> **Brute se KEY ka CACHE:** brute = har jodi "anagram hai?" O(n² · k) -> har word ki KEY bana ke map me CACHE -> O(n · k log k)

**CODE**
```cpp
vector<vector<string>> groupAnagrams(vector<string> &strs) {
    unordered_map<string, vector<string>> mp;   // KEY = sorted(word) -> us group ke words
    for (auto &it : strs) {
        string key = it;                    // ★ copy lo: asli word sort hua to group me galat word jaata
        sort(begin(key), end(key));         // ★ "tea" -> "aet"
        mp[key].push_back(it);              // same key = same group
    }
    vector<vector<string>> ans;
    for (auto &it : mp)
        ans.push_back(it.second);           // map ki har list = ek group
    return ans;
}
// KEY ka doosra roop (sirf a-z): 26 ki ginti "1#0#0#...#" -> sort nahi, O(n · k)
//   (separator "#" zaroori: bina uske a=1,b=11 aur a=11,b=1 dono "111")
// "" (khaali string) bhi chalta: sorted("") = "" -> ek hi group
```

**Milte-julte (mann ho to):** LC-249 Group Shifted Strings



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: MAP ME PARTNER PEHLE DHOONDHO, PHIR APNA DAALO  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Subarray Sum Equals K (LC-560) -> Longest Subarray with Sum K -> Count Pairs Divisible by K.**
>
> Dhaancha = Subarray Sum Equals K (tera hi code): PEHLE map me partner dekho, PHIR apna daalo
> ```
> Subarray Sum Equals K (LC-560)                     mp = {jod  ->  kitni baar}
>     int sum = 0, count = 0;
>     mp[0] = 1;                                     (shuru se hi jod k, ek baar gino)
>     for (int i = 0; i < nums.size(); i++) {
>         sum += nums[i];
>         count += mp[sum - k];                      (partner = sum - k, kitni BAAR)
>         mp[sum]++;                                 (apna daalo)
>     }
>     return count;
> ```
>
> Ab baaki do me sirf "kya badla":
> ```
> Longest Subarray with Sum K                        <- upar wala, bas ginti ki jagah LENGTH.  mp = {jod  ->  index}
>     mp[0] = -1;                                    (shuru se tukda: i - (-1) = i + 1)
>     int sum = 0;
>     int ans = 0;
>     for (int i = 0; i < nums.size(); i++) {
>         sum += nums[i];
>         if (mp.count(sum - k))
>             ans = max(ans, i - mp[sum - k]);
>         if (!mp.count(sum))                        (PEHLA index hi rakho)
>             mp[sum] = i;
>     }
>     return ans;
>
>
> Count Pairs Divisible by K                         <- upar wala, bas sum ki jagah REM.  mp = {rem  ->  kitni baar}
>     unordered_map<int, int> mp;                    (khaali, mp[0] pehle se NAHI bharna)
>     long long count = 0;                           (jodi bahut ban sakti, int se bahar)
>     for (auto &it : nums) {
>         int rem = ((it % k) + k) % k;              (minus number bhi 0..k-1 me)
>         count += mp[(k - rem) % k];                (partner rem)
>         mp[rem]++;
>     }
>     return count;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Subarray Sum Equals K, LC-560):** `mp[0] = 1` nahi daala tha
>
> **Raasta:** nums = [1, 1, 1], k = 2   (sahi jawab: 2). i = 1 pe sum 2, partner 2 - 2 = 0. Tukda [1, 1] index 0 se shuru hai.
>
> - Map me 0 kahin likha hai kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Likha nahi tha, isliye [1, 1] chhoot gaya, jawab 1 aata (galat).
> - Loop se pehle `mp[0] = 1`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Subarray Sum Equals K, LC-560):** partner `mp[k - sum]` likha tha (Two Sum jaisa ulta)
>
> **Raasta:** nums = [1, 2, 3], k = 3   (sahi jawab: 2). i = 2 pe sum 6 (index 0 se 2 tak).
>
> - Shuru ki taraf se kitna jod kaat dein ki 3 bache?
> - Galat wala `k - sum` kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 kaatna hai = 6 - 3 = `sum - k`.
> - 3 - 6 = -3. Wo jod kabhi bana hi nahi.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal 1: Longest Subarray with Sum K me `mp[sum] = i` har baar likha.** test case: nums = [1, -1, 5, -2, 3], k = 3   (sahi jawab: 4)
> ```
> shuru                                             mp[0] = -1
> i = 0   sum 1   partner -2   nahi mila            mp[1] = 0
> i = 1   sum 0   partner -3   nahi mila            mp[0] = 1      (-1 mit gaya)
> i = 2   sum 5   partner 2    nahi mila            mp[5] = 2
> i = 3   sum 3   partner 0    length 3 - 1 = 2     mp[3] = 3
> i = 4   sum 6   partner 3    length 4 - 3 = 1     mp[6] = 4
> jawab 2   (GALAT)
> ```
>
> - Lamba chahiye to 0 ka kaunsa index rakhna tha, pehla (-1) ya naya (1)?
> - i = 3 pe tab length kitni?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pehla.
> - 3 - (-1) = 4.
> - Isliye naya jod ho tabhi likho: `if (!mp.count(sum)) mp[sum] = i;`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Longest Subarray with Sum K):** length `i - mp[sum - k] + 1` likhi thi
>
> **Raasta:** wahi test case, i = 3, 0 ka pehla index -1. Tukda index 0 se 3 tak hai.
>
> - Ungli se gin: kitne number?
> - Galat wala 3 - (-1) + 1 kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 4 number.
> - 5 aaya (galat).
> - Map wala index tukde me hai hi nahi, isliye seedha `i - mp[sum - k]`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal 2: Count Pairs Divisible by K me bhi `mp[0] = 1` bhar diya.** test case: nums = [1, 2, 3, 4, 5], k = 3   (sahi jawab: 4)
> ```
> it = 1   rem 1   partner 2   nahi mila              count = 0
> it = 2   rem 2   partner 1   ek mila                count = 1
> it = 3   rem 0   partner 0   mp[0] = 1 "mila"       count = 2   (3 ka saathi koi aaya hi nahi)
> it = 4   rem 1   partner 2   ek mila                count = 3
> it = 5   rem 2   partner 1   do mile                count = 5   (GALAT)
> ```
>
> LC-560 me 0 ka matlab tha "shuru se pehle ka khaali jod". Yahan jodi me do ASLI number chahiye.
>
> - it = 3 ne kis asli number se jodi banayi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kisi se nahi, 1 jhootha gina.
> - mp shuru me khaali. `mp[0]` pehle se nahi bharna.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Count Pairs Divisible by K):** partner sirf `k - rem` likha tha
>
> **Raasta:** nums = [3, 6], k = 3   (sahi jawab: 1). Dono ka rem 0. Partner 3 - 0 = 3.
>
> - Map me rem 3 naam ki key kabhi ban sakti hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, rem sirf 0, 1, 2 hote.
> - Isliye `(k - rem) % k`: 3 % 3 = 0, rem 0 ka partner rem 0.
>
> </details>

### ▸ SUBARRAY SUM EQUALS K (LC-560)

**SAWAAL**

Ek array aur ek number k diya hai.
Kitne lagaatar subarray hain jinka jod theek k ke barabar ho, wo ginti lautao.
Array me minus number bhi ho sakte hain.

**Example 1**
```
Input:  nums = [1,2,3], k = 3
Output: 2
Kyun:   [1,2] = 3 aur [3] = 3.
        baaki [1]=1, [2]=2, [2,3]=5, [1,2,3]=6, koi 3 nahi.
```

**Example 2**
```
Input:  nums = [1,1,1], k = 2
Output: 2
Kyun:   [1,1] (index 0-1) aur [1,1] (index 1-2). alag jagah = alag gine. = 2.
```

**Example 3**
```
Input:  nums = [1,-1,0], k = 0
Output: 3
Kyun:   [1,-1] = 0,  [0] = 0,  [1,-1,0] = 0.  = 3.
        (minus number ki wajah se lamba subarray bhi 0 pe wapas aa jaata hai.)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** k = 3
>
> ```
> index :  0   1   2
> nums  :  1   2   3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2 subarray: [1, 2] aur [3].
> ```
>
> **▸ CODE KI TARAH CHAL** (shuru se jod likhta ja)
>
> ```
> |<---------- poora jod (shuru se i tak) ---------->|
> |   peeche ka jod    |   beech ka tukda (k chahiye) |
>
> poora jod - peeche ka jod = beech ka tukda
>
> i = 0   poora jod 1     tukda 3 chahiye -> peeche ka jod 1 - 3 = -2     pehle aaya? nahi
> i = 1   poora jod 3     tukda 3 chahiye -> peeche ka jod 3 - 3 = 0      pehle aaya? shuru se pehle (kuch nahi chhoda) -> [1, 2] mila
> i = 2   poora jod 6     tukda 3 chahiye -> peeche ka jod 6 - 3 = ?      pehle aaya? kab? kaunsa tukda mila?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye sawaal copy pe likh:
> 1. "peeche ka jod" aur "wo kitni baar aaya" kis DS me? i = 1 wala 0 usme kaise aayega?
> 2. Dhoondhoge `sum - k` ya `k - sum`? i = 2 pe dono nikaal ke dekh.
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {jod -> kitni baar}**, `count += mp[sum - k]`, phir `mp[sum]++`.
> - **`mp[0] = 1`:** shuru se hi jod k ho (i = 1) to peeche ka 0 chahiye.
> - **`sum - k`:** 6 - 3 = 3 = i = 1 ka jod. `k - sum` = -3, kabhi nahi milta.
> - minus number aa sakte, isliye SW nahi.
> - **(Arpan, 9-Jun)** "3 - (3 - k) = k, bas yahi dhoondhna hai".
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `mp[0] = 1` nahi daala (shuru wala tukda chhoota) · `mp[k - sum]` (two sum jaisa ulta)
>
> </details>

**SUM - K KYUN CHALTA HAI**

Hum dhadadhad aage chalte hain aur sum jodte jaate hain. sum = yahan tak ka poora jod. sum - k nikaalte hain: agar wo peeche kahin sum ban ke map me pada hai, to wahan ke BAAD se yahan tak ka jod theek k hai.

```
[1,2,3], k=3      shuru: mp = {0:1}
  i=0: sum = 1       1 - 3 = -2   map me nahi
  i=1: sum = 1+2 = 3 3 - 3 =  0   map me hai -> yahan tak ka sum 3 hai, aur sum me se 3 ghataya
                                    tabhi 0 aaya -> [1,2] ka jod 3              count = 1
  i=2: sum = 6       6 - 3 =  3   map me hai (i=1 pe sum 3 tha) -> uske baad se yahan tak = [3]
                                    ka jod 3                                     count = 2
```

Ye trick sirf un sawaalon me jahan "LAGAATAAR tukde ka jod = k" maanga ho. Tukda = abhi ka sum - peeche ka sum. To peeche ka sum = sum - k. Wahi map me dhoondte hain.

**CODE**
```cpp
int subarraySum(vector<int> &nums, int k) { // prefix-sum + hashmap {prefixSum -> count}
    unordered_map<int, int> mp;
    int sum = 0, count = 0;
    mp[0] = 1;                              // ★ START zaroori: jab sum khud == k, tab prefix-0 chahiye
                                            //   e.g. [1,1,1], k=2: i=1 pe sum 2, sum-k = 0 -> mp[0] na ho to [1,1] (din 0-1) chhoot jaata, jawab 1 aata (sahi 2)
    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];                     // running sum
        count += mp[sum - k];               // ★ sum - k (k - sum NAHI): abhi 15 km - aakhri tukda 5 =
                                            //   10 pe tukda shuru -> "10 kitni baar dikha?" BADA pehle
                                            //   (two sum ka "target - x" ulta yahan mat lagao)
        mp[sum]++;                          // check ke BAAD daalo
                                            // ★ pehle daala to [1], k = 0 pe sum - k = 1 khud hi map me mil jaata = 1, sahi 0
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-930 Binary Subarrays With Sum · LC-437 Path Sum III



<br>

<p align="center">████████████████</p>

<br>

### ▸ LONGEST SUBARRAY WITH SUM K

**SAWAAL**

Ek array aur ek number k diya hai (minus number bhi ho sakte hain).
Sabse lamba lagaatar subarray dhoondo jiska jod theek k ho, aur uski length lautao.
Koi na mile to 0.

**Example 1**
```
Input:  nums = [3,-1,4,-2,2,1], k = 4
Output: 5
Kyun:   [-1,4,-2,2,1] ka jod 4, length 5.
        [4] bhi 4 hai par length sirf 1. poora array 7 hai, 4 nahi.
```

**Example 2**
```
Input:  nums = [1,-1,5,-2,3], k = 3
Output: 4
Kyun:   [1,-1,5,-2] ka jod 3, length 4.
        [5,-2] bhi 3 par length 2. poora array 6 hai, 3 nahi.
```

**Example 3**
```
Input:  nums = [-2,-1,2,1], k = 1
Output: 2
Kyun:   [-1,2] ka jod 1, length 2. [1] bhi 1 par length 1.
        3 ya 4 lambi koi bhi window ka jod 1 nahi banta.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBARRAY SUM = K ka bhai.
- Upar jod k wale tukde gine. Yahan sabse lamba chahiye: map me ginti ki jagah kya rakhna kaam aayega?
- copy pe [2,-2,3], k = 3 chala: har i pe sum, sum - k aur tukde ki length likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** k = 3 (tera 13-Dec wala)
>
> ```
> index :  0    1   2    3   4
> nums  :  1   -1   5   -2   3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 4. [1, -1, 5, -2]. ([5, -2] bhi 3 hai, par length 2.)
> ```
>
> **▸ CODE KI TARAH CHAL** (shuru se jod likhta ja)
>
> ```
> |<---------- poora jod (shuru se i tak) ---------->|
> |   peeche ka jod    |   beech ka tukda (k chahiye) |
>
> poora jod - peeche ka jod = beech ka tukda
>
> i = 0   poora jod 1     peeche ka jod chahiye 1 - 3 = -2     pehle aaya? nahi
> i = 1   poora jod 0     peeche ka jod chahiye 0 - 3 = -3     pehle aaya? nahi      (jod 0 khud: shuru se pehle bhi tha, ab dobara)
> i = 2   poora jod 5     peeche ka jod chahiye 5 - 3 = 2      pehle aaya? nahi
> i = 3   poora jod 3     peeche ka jod chahiye 3 - 3 = 0      pehle aaya? haan, DO jagah:
>             shuru se pehle wala 0   -> tukda index 0 se 3 = [1, -1, 5, -2]    length 4
>             i = 1 wala 0            -> tukda index 2 se 3 = [5, -2]           length 2
>             kaunsa 0 rakhoge ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Map me jod ke saath kya rakhoge ki length nikle? Ek jod do baar aaye to pehla rakhoge ya baad wala?
> 2. "Shuru se pehle" wala 0 kis index pe maanoge ki i = 3 pe length theek 4 aaye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {jod -> PEHLA index}:** `if (!mp.count(sum)) mp[sum] = i;` baad wala likha to tukda chhota.
> - **`mp[0] = -1`:** 3 - (-1) = 4. (Arpan, 13-Dec: `mp[0] = 0` rakha to 3 - 0 = 3, galat.)
> - **length `i - mp[sum - k]`:** +1 nahi, wo index tukde me nahi.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> har baar `mp[sum] = i` (baad wala index, tukda chhota) · length `i - mp[sum - k] + 1` (wo index tukde me nahi)
>
> </details>

<br>

> [!IMPORTANT]
> **FARAK (subarray sum = k se):**
> start: mp[0] = 1 ki jagah mp[0] = -1   (index -1: shuru se i tak ka tukda, length = i + 1)

<details><summary>SUM - K KYUN CHALTA HAI (upar SUBARRAY SUM = K wali hi trick) (dry run ke baad khol)</summary>

```
Wahi trick: dhadadhad chalo, sum jodo, sum - k map me dhoondo. Mila to wahan ke baad se yahan tak jod = k.
Bas yahan map me PEHLA index rakha, to length = i - mp[sum - k].

[3,-1,4,-2,2,1], k=4      shuru: mp = {0:-1}

i  num  sum  sum-k  map me?          length        ans   map me daala
0   3    3    -1    nahi             -             0     3:0
1  -1    2    -2    nahi             -             0     2:1
2   4    6     2    haan, index 1    2-1 = 1       1     6:2
3  -2    4     0    haan, index -1   3-(-1) = 4    4     4:3
4   2    6     2    haan, index 1    4-1 = 3       4     (6 pehle se, skip)
5   1    7     3    haan, index 0    5-0 = 5       5     7:5

i=3: sum 4, 4 - 4 = 0 -> shuru se yahan tak jod 4 -> [3,-1,4,-2], length 4
i=5: sum 7, 7 - 4 = 3 -> 3 index 0 pe pada -> index 0 ke baad se yahan tak jod 4
     -> [-1,4,-2,2,1], length 5 - 0 = 5
```

</details>

**CODE**
```cpp
int longestSubarraySumK(vector<int> &nums, int k) { // prefix-sum + hashmap {prefixSum -> pehla index}
    unordered_map<int, int> mp;
    mp[0] = -1;                             // ★ index -1: shuru se hi jod k ho to length i - (-1) = i + 1
                                            //   e.g. [1,2,3], k=3: i=1 pe sum 3, sum-k = 0 -> mp[0] = -1 se length 1-(-1) = 2 ([1,2]); bina iske sirf [3] = 1
                                            //   e.g. (Arpan, 13-Dec redo) [1,-1,5,-2,3], k=3: i=3 pe sum 3, sum-k = 0. Tukda index 0 se 3 = [1,-1,5,-2], lambai 4.
                                            //        mp[0] = 0 rakha to 3 - 0 = 3 (galat). mp[0] = -1 to 3 - (-1) = 4 (sahi)
    int sum = 0;
    int ans = 0;
    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];                     // running sum
        if (mp.count(sum - k)) {            // sum - k pehle dikha? to wahan ke baad se i tak jod = k
            ans = max(ans, i - mp[sum - k]);// ★ length = i - us index (+1 nahi, wo index tukde me nahi)
        }
        if (!mp.count(sum))                 // ★ override se bachao: PEHLA index hi rakho,
            mp[sum] = i;                    //   baad wala likh diya to tukda chhota ho jaayega
                                            //   e.g. [0,0,0], k=0 (sahi 3): sum har baar 0. Guard NAHI to mp[0] = 0, phir 1, phir 2 likhta;
                                            //        i=2 pe length 2 - 1 = 1 (galat). Guard HAI to mp[0] = -1 hi rehta; i=2 pe 2 - (-1) = 3
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-525 Contiguous Array



<br>

<p align="center">████████████████</p>

<br>

### ▸ COUNT PAIRS DIVISIBLE BY K

**SAWAAL**

Ek array aur ek number k diya hai.
Kitne jode (i \< j) hain jinka jod k se poora kat jaaye, matlab (nums[i] + nums[j]) % k == 0.
Wo ginti lautao.

**Example 1**
```
Input:  nums = [1,2,3,4,5], k = 3
Output: 4
Kyun:   1+2=3, 1+5=6, 2+4=6, 4+5=9 -> chaaron 3 se kat jaate.
        baaki jode (1+3=4, 2+3=5, 3+4=7, ...) nahi katte.
```

**Example 2**
```
Input:  nums = [2,2,1,7,5,3], k = 4
Output: 5
Kyun:   2+2=4, 1+7=8, 1+3=4, 7+5=12, 5+3=8 -> paanchon 4 se kat jaate.
```

**Example 3**
```
Input:  nums = [5,5,5], k = 5
Output: 3
Kyun:   teen 5 me se koi bhi do: (pehla, doosra), (pehla, teesra), (doosra, teesra).
        har jod 10, 5 se kat jaata. = 3.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBARRAY SUM = K ka bhai.
- Subarray sum K me har index pe map se partner ki ginti jodi (`count += mp[...]`), phir apna daala (`mp[...]++`). Yahan jod k se katna chahiye: map me kya rakhoge, partner kaise pehchanoge?
- copy pe [2,2,1,7,5,3], k = 4 chala: har number pe map me kya rakha aur kitne jode bane, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** k = 3
>
> ```
> nums :  1   2   3   4   5
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 4 jodi: 1 + 2, 1 + 5, 2 + 4, 4 + 5.
> ```
>
> **MATHS (pattern nahi, pehle se pata):** C++ me `-1 % 3 = -1`. Fix: `(x % k + k) % k`.
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> i = 0   aaya 1   bacha 1   partner ka bacha 2 chahiye   peeche? koi nahi
> i = 1   aaya 2   bacha 2   partner ka bacha 1 -> peeche 1 tha -> count 1
> i = 2   aaya 3   bacha 0   partner ka bacha?  3 - 0 = 3, par bacha 3 hota hi nahi
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "bacha" aur "wo kitni baar aaya" kis DS me? i = 4 pe 5 ke do partner (1 aur 4) ek saath kaise gine?
> 2. Bacha 0 ka partner kahan? Ek hi formula se 1 ka partner 2 aur 3 ka 0 kaise niklega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {bacha -> kitne aaye}:** `count += mp[(k - rem) % k]`, phir `mp[rem]++`.
> - **`(k - rem) % k`:** rem 0 ka partner bhi 0.
> - **`long long count`**, aur `mp[0]` pehle se mat bharo (wo subarray sum wala hai).
> - **(Arpan, 31-Aug)** "1 % 3 = 1 ... 3 - 1 = 2, kya map me 2 hai".
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `rem = it % k` (minus pe minus key) · partner `k - rem` (rem 0 pe k) · `int count` (n²/2 jode, overflow)
>
> `[3,6]` pe dono ka rem 0, par map me 0 ki entry bani hi nahi thi. Rem 0 ka partner bhi 0. Aur pairs me `mp[0]` pehle se mat bharo (wo subarray sum wala hai).
>
> - 13-Sep grill (K-diff pairs, [3,1,4,1,5], k = 2): "prefix + hashing" bola. Prefix sirf SUBARRAY ke liye; yahan JODI = 2 alag element, bas hashset me har num ke liye num + k dhoondho.
>
> </details>

<br>

> [!IMPORTANT]
> **Brute se hashmap CACHE:** pairs (i<j): (A[i]+A[j])%k==0. brute O(n²) -> "partner pehle aaya?" ko hashmap me CACHE -> O(n)
> A[i] KYUN, prefix NAHI: pair = 2 ALAG element (contiguous range nahi) -> har element ka apna rem

> [!IMPORTANT]
> **★ k-rem ka INTUITION (ek element se, concrete):**
> maan it=1, k=3.   pehle remainder: 1%3 = 1.
> chahiye: (1 + partner) % 3 == 0.   to partner ka remainder = 3 - 1 = 2.
> ab MAP me dekho: koi element pehle aaya jiska remainder 2 tha?
> mp[2] jitna -> utne pair bane (har aisa element 1 ke saath jodi banata).
> yehi hai partner = (k - rem) = 3 - 1 = 2.

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

```
nums=[1,2,3,4,5], k=3  ->  4 pairs

 it  rem  partner=(k-rem)%k   mp[partner]   count    mp-after
  1   1        2                  0           0       {1:1}
  2   2        1                  1          +1=1     {1:1, 2:1}      <- pair (1,2)
  3   0        0                  0           1       {1:1, 2:1, 0:1}
  4   1        2                  1          +1=2     {1:2, 2:1, 0:1} <- pair (2,4)
  5   2        1                  2          +2=4     {1:2, 2:2, 0:1} <- pairs (1,5),(4,5)
 ->  count = 4
```

</details>

**CODE**
```cpp
long long countDivisiblePairs(vector<int> &nums, int k) {
    unordered_map<int, int> mp;             // {remainder -> kitne aaye}
    // ★ jode n²/2 tak ja sakte (65537 zero, k=1 -> 2.14 arab > INT_MAX) -> long long
    long long count = 0;
    for (auto &it : nums) {
        int rem = (((it % k) + k) % k);     // ★ +k phir %k: C++ me negative ka % negative aata, key galat
        count += mp[(k - rem) % k];         // ★ partner ka rem = k - rem: it = 1, k = 3 -> rem 1, jodi ko rem 2 chahiye (1 + 2 = 3).
                                            //   mp[2] jitne = utne pair
                                            // ★ bahar wala % k kyun: rem = 0 pe k - 0 = 3, aisi key banti hi nahi; 3 % 3 = 0,
                                            //   yaani rem 0 ka partner bhi rem 0 ([3,6], k = 3 -> 1 pair)
        mp[rem]++;                          // lookup PEHLE, insert BAAD: khud-se-pair na gine
    }
    return count;                           // [1,2,3,4,5],k=3 -> 4 (it=5 pe mp[1]=2 -> ek saath 2 pair)
}
```

**Milte-julte (mann ho to):** LC-1010 Pairs of Songs With Total Durations Divisible by 60 · LC-1497 Check If Array Pairs Are Divisible by k



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: MAP ME PARTNER PEHLE DHOONDHO, PHIR APNA DAALO  ────────────</b></p>

<br>
<br>
<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): LONGEST CONSECUTIVE, sirf chain ke SHURU se gino ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: set me daalo, sirf wahi number chain shuru kare jiska num - 1 set me nahi.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Longest Consecutive Sequence (LC-128)
> int ans = INT_MIN;
> unordered_set<int> st;
> for (auto &it : nums)
>     st.insert(it);
> for (int num : st) {                               (SET pe ghoomo, nums pe nahi)
>     if (!st.count(num - 1)) {                      (sirf chain ka SHURU)
>         int currNum = num;
>         int count = 1;                             (SHURU wala khud chain me; har SHURU pe naye sire se)
>         while (st.count(currNum + 1)) {
>             currNum++;
>             count++;
>         }
>         ans = max(ans, count);                     (while ke BAAD)
>     }
> }
> return ans == INT_MIN ? 0 : ans;                   (khaali array pe 0)
> ```
>
> `count = 1` kyun: 100 akela hai, while ek baar bhi nahi chala, phir bhi uski chain 1 lambi hai.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Longest Consecutive Sequence, LC-128):** har number se chain gini thi, O(n^2)
>
> **Raasta:** nums = [100, 4, 200, 1, 3, 2].
>
> ```
> 1 se gina     1, 2, 3, 4
> 2 se gina     2, 3, 4        wahi dobara
> ```
>
> - 2 pe khade ho ke set me kya dekho ki pata chale ye chain ke beech ka hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `num - 1`, yaani 1. Wo set me hai, to 2 beech ka hai, chhodo.
> - `num - 1` na ho tabhi chain shuru.
>
> </details>

### ▸ LONGEST CONSECUTIVE SEQUENCE (LC-128)

**SAWAAL**

Ek bina sort kiya hua array diya hai.
Usme lagaatar numbers ki sabse lambi chain kitni lambi hai (jaise 1, 2, 3, 4), wo lautao.
Sort nahi karna, O(n) me karna hai.

**Example 1**
```
Input:  nums = [100,4,200,1,3,2]
Output: 4
Kyun:   1, 2, 3, 4 sab maujood = chain 4 (array me kahin bhi hon, jagah se farak nahi).
        100 aur 200 akele: 99, 101, 199, 201 nahi hain.
```

**Example 2**
```
Input:  nums = [0,3,7,2,5,8,4,6,0,1]
Output: 9
Kyun:   0 se 8 tak sab maujood: 0,1,2,3,4,5,6,7,8 = 9.
        0 do baar hai, par chain me ek hi baar gina.
```

**Example 3**
```
Input:  nums = []
Output: 0
Kyun:   khaali array, koi chain nahi.
```

**Example 4**
```
Input:  nums = [1,0,1,2]
Output: 3
Kyun:   0, 1, 2 = chain 3. dohra 1 chain lambi nahi karta.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> nums :  100   4   200   1   3   2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 4. Chain 1, 2, 3, 4. (100, 200 akele.)
> ```
>
> **▸ CODE KI TARAH CHAL** (har number se aage gin)
>
> ```
> 100   101 hai? nahi            -> chain 1
> 4     5 hai? nahi              -> chain 1   (4 to 1, 2, 3, 4 ka aakhri tha)
> 200   201 hai? nahi            -> chain 1
> 1     2 hai, 3 hai, 4 hai      -> chain 4
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Kaise pata chale ki number chain ka SHURU hai, beech ka nahi? (1 aur 4 me kya alag?)
> 2. "Hai ya nahi" kis DS se turant dekhoge? Aur ghoomoge nums pe ya us DS pe?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **set:** O(1) "hai?", duplicate apne aap hat jaate.
> - **START tabhi jab `num - 1` set me NAHI.** (Arpan, 11-Jun: "if (num-1) set mei nahi to ye start")
> - **set pe ghoomo, nums pe nahi:** warna dohraaya 1 dobara START.
> - har START pe `count = 1` naye sire se (11-Jun bug: count reset nahi kiya tha). Khaali array -> 0.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `for (int num : nums)` (duplicate START dobara) · har num se chain gini (O(n²))
>
> </details>

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

```
DRY-RUN [100,4,200,1,3,2]  set={1,2,3,4,100,200}:
  100 -> 99 nahi -> START -> 101? nahi        -> count=1
  4   -> 3 HAI   -> beech ka -> skip
  200 -> 199 nahi-> START -> 201? nahi         -> count=1
  1   -> 0 nahi  -> START -> 2,3,4 hai         -> count=4   <= ans=4
  3,2 -> (num-1) HAI -> skip
  => ans = 4
```

</details>

**CODE**
```cpp
int longestConsecutive(vector<int> &nums) {
    int ans = INT_MIN;
    unordered_set<int> st;                  // set: O(1) lookup + duplicate apne aap hat jaate
    for (auto &it : nums)
        st.insert(it);
    for (int num : st) {                    // ★ SET pe ghoomo (nums pe nahi): duplicate START baar-baar na gine
        if (!st.count(num - 1)) {           // ★ START tabhi jab num-1 set me NAHI, warna beech ka: skip
            int currNum = num;
            int count = 1;                  // count=1: START khud chain me
                                            // ★ if ke ANDAR: har START pe naye sire se 1 (11-Jun bug: count reset nahi kiya tha)
            while (st.count(currNum + 1)) { // agla set me hai tab tak chain lambi
                currNum++;
                count++;
            }
            ans = max(ans, count);          // while ke BAAD: poori chain gin ke record
        }
    }
    return ans == INT_MIN ? 0 : ans;        // khaali array -> 0
}                                           // 100 START(1) · 4 skip · 200 START(1) · 1 -> 1,2,3,4 = 4
```

**Milte-julte (mann ho to):** LC-2501 Longest Square Streak in an Array



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MAJORITY, candidate aur count ki kaat ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: same mila to count++, alag mila to count--, 0 hua to naya candidate.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Majority Element (LC-169)
> int count = 1;
> int candidate = nums[0];
> for (int i = 1; i < nums.size(); i++) {
>     if (candidate == nums[i])                      (same mila)
>         count++;
>     else if (candidate != nums[i]) {               (alag mila)
>         count--;
>         if (count == 0) {
>             candidate = nums[i];
>             count = 1;                             (naya candidate khud ek baar aa chuka)
>         }
>     }
> }
> return candidate;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal: naye candidate ka count 0 hi chhod diya.** test case: nums = [3, 2, 3]   (sahi jawab: 3)
> ```
> shuru   candidate 3, count 1
> i = 1   2 alag   count 0   ->  candidate 2, count 0
> i = 2   3 alag   count -1  ->  0 nahi hua, candidate 2 hi raha
> jawab 2   (GALAT)
> ```
>
> - Naya candidate 2 khud kitni baar aa chuka?
> - `count = 1` rakha to i = 2 pe kya hoga?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Ek baar, isliye `count = 1`.
> - count 1 se 0 hua, candidate 3 bana, jawab 3 (sahi).
>
> </details>

### ▸ MAJORITY ELEMENT (LC-169, >n/2)

**SAWAAL**

Ek array me ek number aadhe se zyada baar (n/2 se zyada) aata hai,
aur aisa number hamesha hota hai. Wo number lautao.

**Example 1**
```
Input:  nums = [2,2,1,1,1,2,2]
Output: 2
Kyun:   n = 7. 2 aaya 4 baar, 1 aaya 3 baar.
        4 > 7/2 = 3, to 2 hi aadhe se zyada.
```

**Example 2**
```
Input:  nums = [3,2,3]
Output: 3
Kyun:   n = 3. 3 aaya 2 baar > 3/2 = 1.
```

**Example 3**
```
Input:  nums = [1]
Output: 1
Kyun:   ek hi number, 1 baar > 1/2 = 0.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (tera 21-Jul wala)
>
> ```
> nums :  3   2   3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3 (do baar, n = 3 me aadhe se zyada).
> ```
>
> **▸ CODE KI TARAH CHAL** (candidate pakad, vote gin)
>
> ```
> i = 0   aaya 3   candidate 3, count 1          (shuru nums[0] se)
> i = 1   aaya 2   alag -> count-- -> 0.  isi kadam pe ab kya?
> i = 2   aaya 3   candidate kaun, count kitna?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Vote 0 hua tab kya karoge? Naya candidate vote 0 se shuru kare ya 1 se?
> 2. Map nahi lena (O(1) jagah). Kitne variable kaafi hain?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **do variable:** `candidate`, `count`. Same -> ++, alag -> --.
> - **0 pe naya candidate, `count = 1`:** wo khud ek baar aa chuka.
> - **kyun chalta:** majority > n/2, do-do alag kaat-te jao, wahi bachega.
> - **(Arpan, 21-Jul)** `[3,2,3]` pe 2 aaya tha: naye candidate ka count 0 chhoda, phir -1 me gaya.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `count == 0` pe reset nahi (count minus me, candidate atka)
>
> </details>

<br>

> [!IMPORTANT]
> **Map wala seedha tareeka:** mp[x]++, count > n/2 wala return -> O(n) time, O(n) space (seedha)

**CODE**
```cpp
int majorityElement(vector<int> &nums) {    // BOYER-MOORE VOTING, O(1) space
    int count = 1;                          // majority > n/2 -> baaki sab milke bhi kam ->
    int candidate = nums[0];                //   do ALAG element CANCEL karo, majority bachega
    for (int i = 1; i < nums.size(); i++) {
        if (candidate == nums[i])
            count++;                        // == candidate -> count++
        else if (candidate != nums[i]) {
            count--;                        // != candidate -> count--
            if (count == 0) {               // ★ 0 pe RESET (chhoda to -1 me jaata, reset kabhi nahi = BUG)
                candidate = nums[i];
                count = 1;                  // ★ 1 (0 NAHI): naya candidate khud ek baar aa chuka
                                            // ★ 0 chhoda tha: [3,2,3] pe candidate 2 bana, agle 3 pe count -1 me gaya = 2 aaya (sahi 3)
            }
        }
    }
    return candidate;                       // end: candidate = ans
}
```

**Milte-julte (mann ho to):** LC-229 Majority Element II



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): DISAPPEARED, value ke ghar pe minus ka nishaan ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har value ke index (value - 1) pe minus laga do, jo index plus bacha wahi gayab number.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Find All Numbers Disappeared in an Array (LC-448)
> for (int i = 0; i < nums.size(); i++) {
>     int index = abs(nums[i]) - 1;                  (abs: pehle se minus ho sakta)
>     if (nums[index] > 0)                           (ghar abhi plus hai tabhi)
>         nums[index] = -nums[index];                (value ke ghar pe nishaan)
> }
> for (int i = 0; i < nums.size(); i++) {
>     if (nums[i] > 0)
>         ans.push_back(i + 1);                      (jis ghar pe nishaan nahi = gayab)
> }
> return ans;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **Jaal: ghar dekhe bina har baar minus laga diya.** test case: nums = [1, 1]   (sahi jawab: [2])
> ```
> i = 0   value 1   ghar index 0   1 -> -1        [-1, 1]
> i = 1   value 1   ghar index 0   -1 -> 1        [1, 1]     (nishaan mit gaya)
> dono ghar plus  ->  [1, 2]   (GALAT)
> ```
>
> - Minus lagane se PEHLE ghar pe kya dekhoge?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Ghar abhi plus hai ya nahi: `if (nums[index] > 0)` tabhi minus lagao.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Find All Numbers Disappeared, LC-448):** `index = nums[i] - 1` likha tha, `abs` bina
>
> **Raasta:** nums = [4, 3, 2, 7, 8, 2, 3, 1].
>
> ```
> i = 0     value 4     index 3 pe minus     [4, 3, 2, -7, 8, 2, 3, 1]
> i = 1     value 3     index 2 pe minus     [4, 3, -2, -7, 8, 2, 3, 1]
> i = 2     value -2 padi hai
> ```
>
> - Bina `abs` ke -2 - 1 = kaunsa index?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - -3, array ke bahar.
> - Asli value 2 thi, minus to sirf nishaan hai: `abs(nums[i]) - 1`.
>
> </details>

### ▸ FIND ALL NUMBERS DISAPPEARED IN AN ARRAY (LC-448)

**SAWAAL**

n size ka array hai, har value 1 se n ke beech hai aur kuch number dohraye gaye hain.
1 se n tak ke jo number array me nahi hain, wo sab lautao.
Extra jagah O(1) honi chahiye.

**Example 1**
```
Input:  nums = [4,3,2,7,8,2,3,1]
Output: [5,6]
Kyun:   n = 8, to 1 se 8 tak dekhna hai.
        maujood: 1,2,3,4,7,8 (2 aur 3 do-do baar).
        5 aur 6 kahin nahi.
```

**Example 2**
```
Input:  nums = [1,1]
Output: [2]
Kyun:   n = 2, 1 se 2 tak. 1 do baar hai, 2 gayab.
```

**Example 3**
```
Input:  nums = [1,2,3]
Output: []
Kyun:   n = 3, 1, 2, 3 teeno maujood. kuch gayab nahi.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** n = 8, har value 1 se 8
>
> ```
> index :  0  1  2  3  4  5  6  7
> nums  :  4  3  2  7  8  2  3  1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [5, 6]. 5 aur 6 kahin nahi.
> ```
>
> **▸ CODE KI TARAH CHAL** (value ka ghar = index value - 1)
>
> ```
> i = 0   value 4    ghar index 3 -> nishaan: minus     nums: 4  3  2 -7  8  2  3  1
> i = 1   value 3    ghar index 2 -> nishaan: minus     nums: 4  3 -2 -7  8  2  3  1
> i = 2   padha -2   asli value kya? ghar kaunsa?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Index 2 pe -2 padha. Usse ghar kaise nikaaloge?
> 2. i = 5 pe 2 phir aayega, ghar pe phir minus lagaya to nishaan bacha?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **array khud DS:** minus = "ye value aayi thi" ka nishaan, number mitta nahi.
> - **`index = abs(nums[i]) - 1`:** value pehle hi minus ho chuki ho sakti.
> - **`if (nums[index] > 0)`:** dohraaya number nishaan wapas plus na kare.
> - ant me jo index plus bacha -> `i + 1` gayab (index 4, 5 -> 5, 6).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `index = nums[i] - 1` (abs bina, value minus) · bina guard `nums[index] = -nums[index]` (duplicate pe wapas +ve)
>
> </details>

<details><summary>DRY RUN: [4,3,2,7,8,2,3,1] -> [5,6] (dry run ke baad khol)</summary>

```
TRICK: har value ka apna ghar = index (value - 1)      4 ka ghar index 3, 1 ka ghar index 0
       array me jo value dikhe, uske ghar wale number ko MINUS kar do
       ant me jo ghar MINUS nahi hua -> us ghar ki value (index + 1) array me kabhi aayi hi nahi

pehla loop: value ka ghar = index (abs(value) - 1), ghar +ve hai to -ve kar do

  i   nums[i]   abs - 1 = index   nums[index] > 0 ?   array
  0     4           3               7   haan -> -7    [ 4,  3,  2, -7,  8,  2,  3,  1]
  1     3           2               2   haan -> -2    [ 4,  3, -2, -7,  8,  2,  3,  1]
  2    -2           1               3   haan -> -3    [ 4, -3, -2, -7,  8,  2,  3,  1]
  3    -7           6               3   haan -> -3    [ 4, -3, -2, -7,  8,  2, -3,  1]
  4     8           7               1   haan -> -1    [ 4, -3, -2, -7,  8,  2, -3, -1]
  5     2           1              -3   nahi          (2 dobara aaya, ghar pehle se -ve)
  6    -3           2              -2   nahi          (3 dobara aaya)
  7    -1           0               4   haan -> -4    [-4, -3, -2, -7,  8,  2, -3, -1]

doosra loop: jo index abhi bhi +ve, uska number kabhi aaya hi nahi

  index:   0   1   2   3   4   5   6   7
  array:  -4  -3  -2  -7   8   2  -3  -1
                           ^   ^
                          +ve +ve  ->  4 + 1 = 5,  5 + 1 = 6   ->  [5,6]
```

</details>

**CODE**
```cpp
vector<int> findDisappearedNumbers(vector<int> &nums) {
    vector<int> ans;
    for (int i = 0; i < nums.size(); i++) {
        int index = abs(nums[i]) - 1;       // ★ abs(): value pehle hi -ve ho chuki ho sakti
        // ★ >0 guard: duplicate dobara aaye to -(-x) = +ve wapas -> wo index 'missing' dikhega.
        //   [2,2] pe guard ke bina [1,2] (sahi [1])
        if (nums[index] > 0)
            nums[index] = -nums[index];
    }
    for (int i = 0; i < nums.size(); i++) {
        if (nums[i] > 0)                    // abhi bhi +ve = index+1 kabhi mark nahi hua = MISSING
            ans.push_back(i + 1);           // i+1: index i ka ghar value i+1 ka (1-based)
    }
    return ans;
}
// SAME trick: find-duplicate (287, sirf jab array badal sakte; asli 287 = Floyd) · first-missing-
//   positive (41) · single-in-pairs. "values 1..n + O(1) space" = index-marking ka signal
//   (array modify NA kar sakte -> Floyd cycle)
```

**Milte-julte (mann ho to):** LC-442 Find All Duplicates in an Array · LC-41 First Missing Positive



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): ENCODE / DECODE, har string ke aage "length#" ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: aage length likh do, phir decode me seedha utne character utha lo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe Hello World chala le, pata lag jaayega.
> Khaas lines:
> ```
> Encode and Decode Strings (LC-271)
> encode:
> string encoded;
> for (auto &it : strs) {                            ("Hello" -> "5#Hello")
>     encoded += to_string(it.size());
>     encoded += '#';
>     encoded += it;
> }
> return encoded;
>
> decode:
> vector<string> ans;
> int i = 0;
> while (i < s.size()) {
>     int len = 0;
>     while (s[i] != '#') {                          ('#' tak digit padho)
>         len = len * 10 + (s[i] - '0');             (length do digit ki bhi)
>         i++;
>     }
>     i++;                                           ('#' kooda)
>     string temp = s.substr(i, len);
>     ans.push_back(temp);
>     i += len;
> }
> return ans;
> ```
>
> <details><summary><b>BOARD PE DRY RUN: decode "5#Hello5#World"</b> (i kahan se kahan koodta)</summary>
>
> ```
> KADAM 1    i = 0, '5' digit   ->   len = 5,   i 0 se 1
>            5   #   H   e   l   l   o   5   #   W   o   r   l   d
>            ^
>            i
>
> KADAM 2    i = 1, '#' mila   ->   kooda, i 1 se 2
>            5   #   H   e   l   l   o   5   #   W   o   r   l   d
>                ^
>                i
>
> KADAM 3    substr(i, len) = substr(2, 5) = "Hello"   ->   i += len = 2 + 5 = 7
>            5   #   H   e   l   l   o   5   #   W   o   r   l   d
>                    ^
>                    i
>
> KADAM 4    i = 7, '5' digit   ->   len = 5,   i 7 se 8
>            5   #   H   e   l   l   o   5   #   W   o   r   l   d
>                                        ^
>                                        i
>
> KADAM 5    i = 8, '#' mila   ->   kooda, i 8 se 9
>            5   #   H   e   l   l   o   5   #   W   o   r   l   d
>                                            ^
>                                            i
>
> KADAM 6    substr(i, len) = substr(9, 5) = "World"   ->   i += len = 9 + 5 = 14
>            5   #   H   e   l   l   o   5   #   W   o   r   l   d
>                                                ^
>                                                i
>
> i = 14 = size, khatam
> ```
>
> </details>

### ▸ ENCODE AND DECODE STRINGS (LC-271)

**SAWAAL**

Strings ki ek list di hai. Do function likhne hain:
`encode` sabko jod ke EK string banaye (taar pe bhejne ke liye),
aur `decode` us ek string se wahi list wapas banaye, bilkul waisi.
Strings me koi bhi character ho sakta hai: `#`, `,`, number, space, khaali string bhi.

**Example 1**
```
Input:  ["Hello","World"]
Output: ["Hello","World"]   (encode -> ek string -> decode)
Kyun:   jodte waqt aisa nishaan chahiye jisse wapas todte waqt pata chale
        kahan ek string khatam, kahan agli shuru.
        seedha jodo to "HelloWorld": ab pata nahi "Hello" + "World" tha ya "Hell" + "oWorld".
```

**Example 2**
```
Input:  ["a#b","#","##"]
Output: ["a#b","#","##"]
Kyun:   strings ke andar khud '#' hai. nishaan aisa ho ki andar wala '#' usse gadbad na kare.
```

**Example 3**
```
Input:  ["",""]
Output: ["",""]
Kyun:   do khaali string. wapas bhi do khaali aani chahiye, na ek, na zero.
```

**Example 4**
```
Input:  ["12#ab","3"]
Output: ["12#ab","3"]
Kyun:   string ke andar number aur '#' dono. wapas bilkul waisi hi aani chahiye.
```

**Example 5**
```
Input:  []
Output: []
Kyun:   list hi khaali. wapas bhi khaali list, ek khaali string nahi.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** Ye list:
>
> ```
> ["Hello", "World"]
> ```
>
> **▸ AANKH SE DEKH** (length kya ban rahi)
>
> ```
> "Hello" ki 5, "World" ki bhi 5.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> Har string ke aage uski length likh, phir #, phir string. "Hello" ke aage kya likha? "World" ke aage?
> Poori encoded string copy pe likh, index ke saath.
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code. Nahi -> copy pe `5#Hello5#World` likh ke dekh:
> 1. `i` index 0 pe khada hai, `5` padha. `#` tak pahuncha, phir `i` kahan khada hoga?
> 2. Wahan se kitne character uthayega, aur uske baad `i` kahan koodega?
>
> <details><summary>Dry run (Arpan, 13-Dec; copy ke baad khol)</summary>
>
> ```
> encode: "Hello" -> "5#Hello",  "World" -> "5#World"  =>  "5#Hello5#World"
>
> index:  0 1 2 3 4 5 6 7 8 9 10 11 12 13
> char :  5 # H e l l o 5 # W o  r  l  d
>
> i=0: '5' -> len = 0*10 + 5 = 5;  i=1 pe '#' -> ruko, i++ -> i=2
>      substr(2, 5) = "Hello";  i = 2 + 5 = 7
> i=7: '5' -> len = 5;  i=8 pe '#' -> i=9
>      substr(9, 5) = "World";  i = 9 + 5 = 14 = size -> khatam
>
> do digit: "55#..."  '5' -> len 5,  '5' -> 5*10 + 5 = 55,  '#' -> ruko
> andar '#': "a#b" -> "3#a#b"; '#' sirf length ke baad dhoondha, phir seedha 3 character utha liye
> ```
>
> </details>

**CODE**
```cpp
string encode(vector<string> &strs) {
    string encoded;
    for (auto &it : strs) {
        encoded += to_string(it.size());    // length pehle: "5"
        encoded += '#';                     // length khatam ka nishaan
        encoded += it;                      // phir asli string: "Hello"  =>  "5#Hello"
    }
    return encoded;
}

vector<string> decode(string s) {
    vector<string> ans;
    int i = 0;
    while (i < s.size()) {
        int len = 0;
        while (s[i] != '#') {               // '#' tak saare digit = length
            len = len * 10 + (s[i] - '0');  // ★ "55": 5, phir 5*10 + 5 = 55 (ek-ek digit jod ke)
            i++;
        }
        i++;                                // '#' ko chhodo, ab asli string shuru
        string temp = s.substr(i, len);     // ★ seedha len character utha lo; andar '#' ho to bhi koi farak nahi
        ans.push_back(temp);                //   e.g. "3#a#b": len 3 -> "a#b", andar wala '#' kabhi dekha hi nahi
        i += len;                           // agli string ki length pe koodo
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-443 String Compression



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): SERVER ERROR STREAK, har server ki apni lagaataar ginti ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: key = server, error pe ginti++, 3 hui to alert aur 0; success pe seedha 0 (lagaataar toota).** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Server Error Streak
> unordered_map<string, int> mp;                     (server -> abhi tak lagaataar error)
> int count = 0;
> for (auto &s : logs) {
>     stringstream ss(s);
>     string server, code, msg;
>     ss >> server >> code >> msg;                   (space pe todo)
>     if (msg == "error") {
>         mp[server]++;
>         if (mp[server] >= 3) {
>             count++;
>             mp[server] = 0;
>         }
>     }
>     else if (msg == "success")
>         mp[server] = 0;                            (-- nahi, lagaataar TOOTA)
> }
> return count;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Server Error Streak):** success pe `mp[server]--` likha tha
>
> **Raasta:** server a, `--` wali ginti:
>
> ```
> error       1
> error       2
> success     1     (-- kiya, 0 nahi)
> error       2
> error       3     alert baj gaya
> error
> ```
>
> - Alert baja tab, success ke baad lagaataar error kitne aaye the?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sirf 2. Alert ek error pehle baj gaya.
> - success pe seedha `mp[server] = 0`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Server Error Streak):** alert ke baad ginti chhod di, 0 nahi ki
>
> **Raasta:** "x 500 error" 6 baar   (sahi jawab: 2). Ginti 1, 2, 3 pe alert. 0 nahi ki to agla error 4 banega.
>
> - 4 >= 3 pe phir alert?
> - Kul kitne alert?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan. 5 aur 6 pe bhi.
> - 3, 4, 5, 6 pe, kul 4 (galat).
> - Alert ke turant baad `mp[server] = 0`.
>
> </details>

### ▸ SERVER ERROR STREAK  (03/11)

**SAWAAL**

Logs ki lines di hain, har line "\<server> \<code> \<msg>".
Kisi server ke lagaatar 3 "error" aayein to ek alert gino aur us server ki ginti 0 kar do.
Beech me "success" aaya to us server ki ginti 0.
Kul kitne alert hue, wo lautao.

**Example 1**
```
Input:  ["s1 500 error","s2 200 success","s1 500 error","s3 500 error","s1 500 error"]
Output: 1
Kyun:   s1 ke 3 error (line 1, 3, 5) -> 1 alert.
        s2, s3 beech me aaye par wo doosre server hain, s1 ki ginti nahi todte.
        s3 ka sirf 1 error, alert nahi.
```

**Example 2**
```
Input:  ["a 500 error","a 500 error","a 200 success","a 500 error","a 500 error","a 500 error"]
Output: 1
Kyun:   pehle 2 error, phir success: ginti 0.
        uske baad 3 error lagaatar -> 1 alert.
```

**Example 3**
```
Input:  ["x 500 error"] (6 baar)
Output: 2
Kyun:   error 1, 2, 3 -> alert, ginti 0.
        error 4, 5, 6 -> phir alert. kul 2.
```

<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

```
line               s1   s2   s3        (har server ki apni ginti)
s1 500 error        1    .    .
s2 200 success      1    0    .
s1 500 error        2    0    .
s3 500 error        2    0    1
s1 500 error        3 -> alert, s1 = 0
kul alert = 1
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> line 0:  s1 500 error
> line 1:  s2 200 success
> line 2:  s1 500 error
> line 3:  s3 500 error
> line 4:  s1 500 error
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1 alert (s1 ke line 0, 2, 4; s2, s3 ne s1 ko nahi toda).
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> line 0   s1 error     s1: 1
> line 1   s2 success   s2: 0        s1 ab bhi 1
> line 2   s1 error     s1: 2
> line 3   s3 error     s3: 1        s1 ab bhi 2
> line 4   s1 error     s1: 3 -> alert, kul 1
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "server" aur "uski lagaatar ginti" kis DS me?
> 2. Alert ke baad s1 ki ginti kya? Aur s1 ka success aaye (ginti 2 pe) to ek ghataoge ya kuch aur?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **map {server -> lagaatar error}:** beech me doosre server aate, ek ginti nahi chalegi.
> - **`ss >> server >> code >> msg`:** space pe 3 tukde.
> - **alert ke baad `= 0`:** warna 6 error pe 2 ki jagah 4 alert.
> - **success pe `= 0`, `--` nahi:** lagaatar toota, ghata nahi.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> success pe `mp[server]--` (lagaataar toota, ghata nahi) · alert ke baad ginti chhodi, `mp[server] = 0` nahi (4th error bhi alert)
>
> </details>

<br>

> [!IMPORTANT]
> **Pench, KISKA lagaataar:** beech me DOOSRE server ki lines aati -> ek window nahi, "KISKA lagaataar" = key = server   (00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE E)

**CODE**
```cpp
int countAlerts(vector<string> &logs) {
    unordered_map<string, int> mp;          // server -> abhi tak lagaataar error
    int count = 0;
    for (auto &s : logs) {
        stringstream ss(s);                 // ek LINE do (poora vector nahi -> compile error)
        string server, code, msg;
        ss >> server >> code >> msg;        // ★ space se 3 tukde
        if (msg == "error") {               // faisla msg se (code kuch bhi ho sakta)
            mp[server]++;
            if (mp[server] >= 3) {          // ★ 3 pura -> alert, aur ginti 0 (warna 4th, 5th bhi ginta)
                count++;
                mp[server] = 0;
            }
        }
        else if (msg == "success")
            mp[server] = 0;                 // ★ = 0, -- NAHI (lagaataar TOOTA, ghata nahi)
    }
    return count;
}
// SAME shakal: "user ke lagaataar 3 galat password -> lock", "card ke lagaataar fail" -> key = user / card
```

**Milte-julte (mann ho to):** LC-1604 Alert Using Same Key-Card Three or More Times in a One Hour Period



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): CSV MARKS TOTAL, comma pe todo, naam ka jod ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: `getline` se comma pe todo, `stoi` se number, `map` (unordered nahi) khud alphabetical order deta.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> CSV Marks Total
> map<string, int> mp;                               (sorted naam, unordered nahi)
> for (auto &it : lines) {
>     stringstream ss(it);
>     string name, sub, marks;
>     getline(ss, name, ',');                        (>> sirf space pe rukta, comma pe nahi)
>     getline(ss, sub, ',');
>     getline(ss, marks, ',');
>     int t = stoi(marks);
>     mp[name] += t;
> }
> return mp;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(CSV Marks Total):** naam nikaalne ko `ss >> name` likha tha
>
> **Raasta:** line "ravi,maths,40". `>>` space pe rukta hai.
>
> - Is line me space kahan hai?
> - To `name` me kya-kya aa gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Space hai hi nahi.
> - `name` me poori line "ravi,maths,40" aa gayi.
> - Comma pe todne ko `getline(ss, name, ',')`.
>
> </details>

### ▸ CSV MARKS TOTAL  (03/13)

**SAWAAL**

Lines di hain, har line "naam,subject,marks".
Har student ke kul marks nikaalo, aur naam ke alphabetical order me lautao.

**Example 1**
```
Input:  ["ravi,maths,40","priya,maths,55","ravi,sci,35","priya,sci,30"]
Output: priya 85, ravi 75
Kyun:   ravi 40 + 35 = 75, priya 55 + 30 = 85.
        alphabetical order me 'p' pehle, 'r' baad: priya, phir ravi.
```

**Example 2**
```
Input:  ["amit,maths,10"]
Output: amit 10
Kyun:   ek hi line, amit ke 10.
```

**Example 3**
```
Input:  ["zoya,eng,20","amit,eng,30","zoya,sci,5"]
Output: amit 30, zoya 25
Kyun:   zoya 20 + 5 = 25, amit 30.
        input me zoya pehle aayi, par alphabet me amit pehle.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SERVER ERROR STREAK se milta-julta (line todo, har naam ka map me hisaab), par alag sawaal.
- Server error me line ko space pe toda aur har server ki apni ginti rakhi. Yahan line kis pe tootegi, aur har naam ke saath kya rakhoge?
- copy pe ["zoya,eng,20","amit,eng,30","zoya,sci,5"] chala: har line ke baad map likh, aur ant me naam kis order me aaye?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> line 0:  ravi,maths,40
> line 1:  priya,maths,55
> line 2:  ravi,sci,35
> line 3:  priya,sci,30
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> priya 85, ravi 75 (naam alphabetical order me).
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> line 0   tukde: ravi | maths | "40"     ravi: 40
> line 1   tukde: priya | maths | "55"    priya: 55
> line 2   tukde: ravi | sci | "35"       ravi: ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Line comma pe kaise todoge? `ss >> name` kis pe rukta, aur "40" string ka kya karoge?
> 2. ravi pehle aaya, par jawab me priya pehle chahiye. Ye order kaun lagayega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`getline(ss, name, ',')`:** comma tak padho. `>>` sirf space pe rukta.
> - **`stoi(marks)`:** string -> number.
> - **`map` (unordered nahi):** naam khud alphabetical order me. `mp[name] += t`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `ss >> name` (space pe todta, comma pe nahi)
>
> </details>

**CODE**
```cpp
map<string, int> totalMarks(vector<string> &lines) {
    map<string, int> mp;                    // ★ map (unordered NAHI): naam khud alphabetical order me
                                            // ★ (ravi pehle aaya, jawab me priya pehle; unordered me order ka bharosa nahi)
    for (auto &it : lines) {
        stringstream ss(it);
        string name, sub, marks;
        getline(ss, name, ',');             // ★ comma tak -> "ravi"
        getline(ss, sub, ',');
        getline(ss, marks, ',');            // aakhri tukda, comma na ho tab bhi
        int t = stoi(marks);
        mp[name] += t;
    }
    return mp;
}
```

**Milte-julte (mann ho to):** LC-1086 High Five

> SHIFT MINUTES (03/14, "HH:MM") ab yahan nahi: wo map nahi, ghadi ka hisaab hai -> [00_SHURUAAT/03_TRICKS](00_SHURUAAT/03_TRICKS.md) TRICK 3 (14-Dec).
