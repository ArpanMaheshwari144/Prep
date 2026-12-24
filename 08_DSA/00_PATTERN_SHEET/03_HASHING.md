## PATTERN 3 — HASHING

> [!CAUTION]
> ## Arpan bhai, ye HASHING hai. Ek chaal jo baar-baar aati hai, ise yaad rakh:
>
> **Pehle map me partner DEKHO, phir apna DAALO.**
> Ulta kiya to number khud se hi jodi bana lega: Two Sum me `mp[nums[i]] = i` check ke BAAD.
>
> **Yaad hai?** 13-Dec, longest subarray sum ke redo me `[1,-1,5,-2,3]`, k = 3 pe tune khud pakda tha ki `mp[0] = -1` kyun:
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
> DO map, dono taraf ka rishta pakka. **Pehle sawaal padh,** template neeche hai.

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
> **▸ COPY + TEMPLATE** (Arpan, 6-Nov wala)
>
> ```
> s = "foo",  t = "bar"               jawab false     o ek baar a se juda, phir r se
>
> mp1 = s -> t,   mp2 = t -> s        dono chahiye: sirf mp1 "ab", "aa" ko nahi pakadta
>
> for (int i = 0; i < s.size(); i++)
>     if ((mp1.count(s[i]) && mp1[s[i]] != t[i]) ||
>         (mp2.count(t[i]) && mp2[t[i]] != s[i]))
>                                     count() pehle, warna khaali key ban jaati.  || kyun: EK taraf bhi clash = galat
>         return false;               index 2 pe: mp1[o] = a, par ab r
>     else
>         mp1[s[i]] = t[i];           check ke BAAD, warna purana a mit jaata
>         mp2[t[i]] = s[i];
>
> return true;
> ```

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> **JAAL: Isomorphic Strings (LC-205) me sirf ek map mp1 (s -> t) rakha to?** test case: s = "ab", t = "aa"   (sahi jawab: false)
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
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal WORD PATTERN (LC-290) me. Yahi code copy kar, bas:
> ```
> s[i]       ki jagah  pattern[i]        if (i < pattern.size()) ke andar, word zyada ho sakte
> t[i]       ki jagah  word              stringstream se ek ek
> ant me     pattern.size() == j         j = kitne word aaye, if ke BAHAR gino
> ```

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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar ISOMORPHIC ka bhai.
- Isomorphic me character <-> character ka joda tha. Yahan joda kis-kis ka, aur s ko tukdon me kaise todoge?
- copy pe "abba", "dog cat cat fish" chala: dono column bana, clash kahan dikha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala ISOMORPHIC hi copy kar, bas `t[i]` ki jagah word
>
> ```
> pattern = "abba",  s = "dog cat cat dog"        jawab true      a = dog,  b = cat
>
> stringstream ss(s);
> string word;
> int i = 0,  j = 0;                  i = pattern ka index,  j = kitne word aaye
>
> while (ss >> word)                  pattern me space nahi, uspe index i se chalo
>
>     if (i < pattern.size())
>
>         if ((mp1.count(pattern[i]) == 1 && mp1[pattern[i]] != word) ||
>             (mp2.count(word) == 1 && mp2[word] != pattern[i]))
>             return false;           pehle se kisi aur se juda hai, clash
>         else
>             mp1[pattern[i]] = word;         a -> dog,   b -> cat
>             mp2[word] = pattern[i];         dog -> a,   cat -> b
>
>         i++;
>
>     j++;                            if ke BAHAR, har word gino
>
> return pattern.size() == j;         seedha true nahi: "a" aur "dog cat" pe false chahiye
> ```
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ISOMORPHIC hi:** do map, char <-> word, wahi clash line.
> - **`stringstream ss(s); ss >> word`:** words space pe toote. Pattern pe index `i` se chalo.
> - **`j++` `if` ke bahar:** har word gino, extra bhi.
> - **ant me `pattern.size() == j`:** warna extra word wala galat true.
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-291 Word Pattern II (backtracking, dhaancha alag)

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: 2-MAP BIJECTION  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): TWO SUM, partner pehle dekha? check pehle, daalo baad ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: map me (target - number) pehle dhoondho, mila to dono index; phir apna number daalo.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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
> **▸ COPY + TEMPLATE** (map me value -> index)
>
> ```
> index :  0   1   2    3
> nums  :  2   7   11   15,   target = 9       jawab 0 1
>
> unordered_map<int, int> mp;
>
> for (int i = 0; i < nums.size(); i++)
>
>     if (mp.find(target - nums[i]) != mp.end())       i 1:  9 - 7 = 2, map me hai
>         return {mp[target - nums[i]], i};            {0, 1}
>
>     mp[nums[i]] = i;                         BAAD me daalo, warna 3 khud se hi jodi bana leta (target 6)
>
> return {-1, -1};
> ```

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-1679 Max Number of K-Sum Pairs · LC-2006 Count Number of Pairs With Absolute Difference K



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): VALID ANAGRAM, ek map me ++ aur -- ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: s pe ++, t pe --, sab 0 bache to anagram.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> (5-Jul) `if (it.second > 1)` likha tha, `!= 0` chahiye. "rat", "car" pe t ki ginti 1 aur c ki -1 bachi, `> 1` ne dono ko nahi pakda.
>
> **Tera nikala chhota raasta:** length barabar check ke baad doosre loop me hi `mp[it]--` aur `< 0` pe `return false`, teesra loop chahiye hi nahi.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> s = "rat",  t = "car"                        jawab false
>
> if (s.size() != t.size())
>     return false;
>
> unordered_map<char, int> mp;
>
> for (auto &it : s)   mp[it]++;               r 1   a 1   t 1
> for (auto &it : t)   mp[it]--;               r 0   a 0   t 1   c -1
>
> for (auto &it : mp)
>     if (it.second != 0)                      t pe 1 bacha, c pe -1
>         return false;
>
> return true;
> ```

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-383 Ransom Note · LC-1347 Minimum Number of Steps to Make Two Strings Anagram



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): GROUP ANAGRAMS, sorted string = chaabi ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har shabd ko sort karo, wahi map ki chaabi.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar VALID ANAGRAM se milta-julta, par iski apni trick.
- Valid anagram me do string milayi. Yahan bahut saari string hain: har jodi milaoge to kitne compare? kam kaise ho?
- copy pe ["ab","ba","b"] chala: kaun-kaun ek group me, aur unme kya same hai?

</details>

> [!IMPORTANT]
> **Brute se KEY ka CACHE:** brute = har jodi "anagram hai?" O(n² · k) -> har word ki KEY bana ke map me CACHE -> O(n · k log k)

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (sorted shabd = map ki chaabi)
>
> ```
> strs = "ab"  "ba"  "b"                       jawab [ab, ba]  [b]
>
> unordered_map<string, vector<string>> mp;
>
> for (auto &it : strs)
>     string key = it;                         copy lo, asli shabd sort nahi karna
>     sort(begin(key), end(key));              "ba" -> "ab"
>     mp[key].push_back(it);                   "ab" -> [ab, ba]      "b" -> [b]
>
> vector<vector<string>> ans;
> for (auto &it : mp)
>     ans.push_back(it.second);
>
> return ans;
> ```

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-249 Group Shifted Strings



<br>
<br>
<br>
<br>

> [!NOTE]
> **SUBARRAY SUM EQUALS K (LC-560) aur LONGEST SUBARRAY WITH SUM K ab 04 PREFIX SUM me hain.** Divisible by K aur XOR K ke saath, chaaron ek hi template.

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): COUNT PAIRS DIVISIBLE, partner ka rem map me ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: number ka rem nikaalo, partner ka rem `(k - rem) % k` map me dhoondho, phir apna daalo.** Two Sum jaisa hi: jodi = do ALAG number, tukda nahi.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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

**JOD ↑**

<details open><summary>Jod dekh</summary>

04 PREFIX SUM ke SUBARRAY SUM = K se milta-julta.
- Subarray sum K me har index pe map se partner ki ginti jodi (`count += mp[...]`), phir apna daala (`mp[...]++`). Yahan jod k se katna chahiye: map me kya rakhoge, partner kaise pehchanoge?
- copy pe [2,2,1,7,5,3], k = 4 chala: har number pe map me kya rakha aur kitne jode bane, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> nums :  1  2  3  4  5,   k = 3      jawab 4         1 + 2,  1 + 5,  2 + 4,  4 + 5
>
> -mp[0] = 1;   FISLA: [3] akela tha, phir bhi 1 jodi gin li. Ye line Subarray Sum K ki hai, yahan nahi
> mp khaali
> long long count = 0;                int nahi, jode bahut ban sakte
>
> for (auto &it : nums)
>     int rem = (it % k + k) % k;     + k kyun: minus number, -1 % 3 = -1
> -   count += mp[k - rem];   FISLA: [3, 6] me 3 to mp[0] me baitha tha, mp[3] dekh raha tha. 0 jodi aayi, sahi 1
>     count += mp[(k - rem) % k];
>                                     5 aaya: rem 2, saathi rem 1  ->  1 aur 4, do jodi
>     mp[rem]++;
>
> return count;
> ```
>
> **(Arpan, 31-Aug)** "1 % 3 = 1 ... 3 - 1 = 2, kya map me 2 hai".
>
> <details><summary>Baaki asli fisle (khol)</summary>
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

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> **JAAL: Count Pairs Divisible by K me bhi `mp[0] = 1` bhar diya to?** test case: nums = [1, 2, 3, 4, 5], k = 3   (sahi jawab: 4)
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
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-1010 Pairs of Songs With Total Durations Divisible by 60 · LC-1497 Check If Array Pairs Are Divisible by k



<br>
<br>
<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): LONGEST CONSECUTIVE, sirf chain ke SHURU se gino ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: set me daalo, sirf wahi number chain shuru kare jiska num - 1 set me nahi.** Yaad aa gaya to badhiya; nahi to sawaal ke neeche template dekh le.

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
> **▸ COPY + TEMPLATE**
>
> ```
> nums :  100  4  200  1  3  2        jawab 4         1, 2, 3, 4
>
> int ans = INT_MIN;
> saare nums ek set st me
>
> for (int num : st)                  set pe, nums pe nahi: [1, 1, 1, 2, 3] me wahi chain 3 baar ginte, slow
>     if (!st.count(num - 1))         num - 1 hai to ye beech ka hai, chhodo
>         int currNum = num;
>         int count = 1;              har SHURU pe wapas 1
>         while (st.count(currNum + 1))
>             currNum++;
>             count++;                1 se shuru: 0 set me nahi.  2, 3, 4 mile, count 4
>         ans = max(ans, count);
>
> return ans == INT_MIN ? 0 : ans;    khaali array pe 0
> ```
>
> **(Arpan, 11-Jun)** "if (num-1) set mei nahi to ye start".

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

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-2501 Longest Square Streak in an Array



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MAJORITY, candidate aur count ki kaat ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: same mila to count++, alag mila to count--, 0 hua to naya candidate.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> (21-Jul) naye candidate ka count 0 hi chhod diya, 1 chahiye: wo khud ek baar aa chuka. `[3, 2, 3]` pe count -1 me gaya, 2 aaya, sahi 3.

<br>

> [!IMPORTANT]
> **Map wala seedha tareeka:** mp[x]++, count > n/2 wala return -> O(n) time, O(n) space (seedha)

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (do alag number ek doosre ko kaat dete, majority bach jaata)
>
> ```
> nums :  3   2   3                            jawab 3
>
> int count = 1;
> int candidate = nums[0];                     3, ginti 1
>
> for (int i = 1; i < nums.size(); i++)
>
>     if (candidate == nums[i])
>         count++;
>
>     else if (candidate != nums[i])
>         count--;                             i 1 (2):  0
>         if (count == 0)
>             candidate = nums[i];             ab 2
>             count = 1;                       0 nahi, wo khud ek baar aa chuka.   i 2 (3): 0, phir 3
>
> return candidate;
> ```

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-229 Majority Element II



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): DISAPPEARED, value ke ghar pe minus ka nishaan ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har value ke index (value - 1) pe minus laga do, jo index plus bacha wahi gayab number.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (har value ka ghar = index value - 1, ghar pe MINUS laga do)
>
> ```
> index :  0   1
> nums  :  1   1                               jawab 2
>
> for (int i = 0; i < nums.size(); i++)
>     int index = abs(nums[i]) - 1;            abs kyun: number pehle hi minus ho chuka ho sakta
>     if (nums[index] > 0)                     i 0:  ghar 0 plus tha, ab -1
>         nums[index] = -nums[index];          i 1:  ghar 0 pehle se minus, chhod, warna wapas plus
>
> for (int i = 0; i < nums.size(); i++)
>     if (nums[i] > 0)
>         ans.push_back(i + 1);                index 1 ab bhi plus:  2 kabhi aaya hi nahi
>
> return ans;
> ```

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-442 Find All Duplicates in an Array · LC-41 First Missing Positive



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): ENCODE / DECODE, har string ke aage "length#" ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: aage length likh do, phir decode me seedha utne character utha lo.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai, aur `i` ka koodna board pe.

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
> **▸ COPY + TEMPLATE**
>
> ```
> "Hello"  "World"     ->     "5#Hello5#World"     ->     "Hello"  "World"
>
> encode:
>     for (auto &it : strs)
>         encoded += to_string(it.size());     5
>         encoded += '#';                      length khatam ka nishaan
>         encoded += it;                       Hello
>
> decode:
>     int i = 0;
>     while (i < s.size())
>
>         int len = 0;
>         while (s[i] != '#')
>             len = len * 10 + (s[i] - '0');   "12" ho to 1, phir 1 * 10 + 2 = 12
>             i++;
>
>         i++;                                 # ko paar karo
>
>         ans.push_back(s.substr(i, len));     seedha 5 character, andar # ho to bhi farak nahi
>         i += len;                            agli length pe koodo
> ```

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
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
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-443 String Compression



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): SERVER ERROR STREAK, har server ki apni lagaataar ginti ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: key = server, error pe ginti++, 3 hui to alert aur 0; success pe seedha 0 (lagaataar toota).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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

> [!IMPORTANT]
> **Pench, KISKA lagaataar:** beech me DOOSRE server ki lines aati -> ek window nahi, "KISKA lagaataar" = key = server   (00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE E)

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (key = server, har ek ki apni lagaataar ginti)
>
> ```
> s1 500 error,   s2 200 success,   s1 500 error,   s3 500 error,   s1 500 error       jawab 1
>
> unordered_map<string, int> mp;
> int count = 0;
>
> for (auto &s : logs)
>
>     stringstream ss(s);
>     string server, code, msg;
>     ss >> server >> code >> msg;             space se teen tukde
>
>     if (msg == "error")
>         mp[server]++;                        s1:  1, 2, 3
>         if (mp[server] >= 3)
>             count++;                         alert
>             mp[server] = 0;                  dobara 0 se
>
>     else if (msg == "success")
>         mp[server] = 0;                      -- nahi, lagaataar toot gaya
>
> return count;
> ```

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-1604 Alert Using Same Key-Card Three or More Times in a One Hour Period



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): CSV MARKS TOTAL, comma pe todo, naam ka jod ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: `getline` se comma pe todo, `stoi` se number, `map` (unordered nahi) khud alphabetical order deta.** `>>` sirf space pe rukta, comma pe nahi.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SERVER ERROR STREAK se milta-julta (line todo, har naam ka map me hisaab), par alag sawaal.
- Server error me line ko space pe toda aur har server ki apni ginti rakhi. Yahan line kis pe tootegi, aur har naam ke saath kya rakhoge?
- copy pe ["zoya,eng,20","amit,eng,30","zoya,sci,5"] chala: har line ke baad map likh, aur ant me naam kis order me aaye?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```
> "zoya,eng,20"   "amit,eng,30"   "zoya,sci,5"             jawab amit 30, zoya 25
>
> map<string, int> mp;                         unordered nahi: naam khud alphabetical order me
>
> for (auto &it : lines)
>
>     stringstream ss(it);
>     string name, sub, marks;
>     getline(ss, name, ',');                  comma tak:  zoya
>     getline(ss, sub, ',');                   eng
>     getline(ss, marks, ',');                 "20", abhi string hai
>
>     mp[name] += stoi(marks);                 zoya  20, phir 25
>
> return mp;
> ```

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-1086 High Five

> SHIFT MINUTES (03/14, "HH:MM") ab yahan nahi: wo map nahi, ghadi ka hisaab hai -> [00_SHURUAAT/03_TRICKS](00_SHURUAAT/03_TRICKS.md) TRICK 3 (14-Dec).
