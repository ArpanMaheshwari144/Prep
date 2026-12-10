## PATTERN 3 — HASHING


> [!IMPORTANT]
> **BROAD IDEA:** hashmap/hashset = O(1) lookup. "pehle dekha?" / "complement hai?" / count -> O(n).
>
> **KAB:** "pehle dekha?" · "jodi / complement hai?" · "kitni baar aaya?" · grouping (anagram)

**★ MILTE-JULTE** (longest consecutive vs LIS): 00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE B dekh.

### COMMON SKELETON (seen / complement / count family -- ek pass):

```
    map/set banao                      // kabhi PRELOAD: two-sum khaali · subarray-sum-k -> mp{0:1}
    for x in arr:
        CHECK pehle                    // map me complement/seen/count hai? -> ans use/count
        UPDATE baad                    // map me x daalo / count++ (warna x KHUD se match kar leta)
    // har hashing Q one-pass nahi: group-anagrams = pehle poora map bharo phir output ·
    // longest-consec = set-membership. ye skeleton sirf "seen/complement/count" family ke liye.
```

#### ── FAMILY: 2-MAP BIJECTION (mp1 + mp2 dono taraf; koi ek clash -> false, ek map kaafi nahi) ──



████████████████████████████████

### ▸ ISOMORPHIC STRINGS (LC-205)

**SAWAAL** Do barabar lambai ki string s aur t di hain. Kya s ke har akshar ko kisi ek pakke akshar se badal ke t ban sakti hai? Ek akshar hamesha ek hi akshar banega, aur do alag akshar ek hi akshar nahi ban sakte (one-to-one). true ya false lautao.

- **e.g.** `"paper", "title" -> true`
- **kyun:** p->t, a->i, e->l, r->e: har jagah wahi mapping, do char ek hi char pe nahi gaye
- TRUE wala chal ke: "egg", "add"
- i=0: e aur a dono naye -> e ke a, a ke e (mp1[e]=a, mp2[a]=e)
- i=1: g aur d dono naye -> g ke d, d ke g
- i=2: g pehle se hai, mp1[g] = d, aur t me bhi d aaya -> theek. d ka bhi mp2[d] = g -> theek
- -> loop poora, koi clash nahi -> true
- FALSE wala chal ke: "foo", "bar"
- i=0: f ke b, b ke f -> theek
- i=1: o ke a, a ke o -> theek
- i=2: o pehle se hai, mp1[o] = a, par t me aaya r -> a != r, clash -> false

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "egg" upar, t = "add" neeche likh; kaunsa akshar kis se juda, kaise yaad rakhoge? "ab" / "aa" pe bhi soch: ek hi taraf ka joda yaad rakha to clash pakda jaata? kitne column chahiye, khud bana
> 2. i = 0: s[i] ka joda pehle likha hai? t[i] ka? apne column me dekh
> 3. likha hai aur alag hai to kya lautana?
> 4. dono theek to dono column me likh (check ke baad)
> 5. har i pe ant tak chala
> 6. "foo"/"bar" aur "ab"/"aa" bhi chala: kaunsa clash kis column ne pakda? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: sirf ek map `mp1` (s->t)
>   **Copy pe:** s = "ab", t = "aa": sirf s->t column banao: a->a, b->a. koi clash dikha? do alag akshar ek hi pe gaye: kaunsa column ye pakadta? dekh.
> - Pehle likha tha: seedha `mp1[s[i]] != t[i]`
>   **Copy pe:** s = "ab", t = "cd": i = 1 pe mp1[b] seedha padha (b abhi mapped nahi): kya mila, t[1] se alag? clash bola to jawab kya? dekh padhne se pehle kya poochhna tha.
> - Pehle likha tha: check se pehle save
>   **Copy pe:** s = "ab", t = "aa": i = 1 pe pehle save kiya (mp2[a] = b), phir check mp2[a] != b. clash pakda? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - sirf ek map `mp1` (s->t)  ->  **Sahi:** `mp2` (t->s) bhi  **Kyun:** `"ab" -> "aa"` ka clash sirf ulti taraf pakda jaata.
> - seedha `mp1[s[i]] != t[i]`  ->  **Sahi:** pehle `mp1.count(s[i]) == 1 &&`  **Kyun:** seedha `mp1[x]` khaali key bana ke galat clash deta.
> - check se pehle save  ->  **Sahi:** check ke BAAD save, dono map me  **Kyun:** pehle save kiya to clash kabhi pakda hi nahi jaata.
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
            return false;                   // || : kisi bhi EK taraf clash = 1-to-1 nahi
        else {
            mp1[s[i]] = t[i];               // check ke BAAD dono taraf mapping save
            mp2[t[i]] = s[i];
        }
    }
    return true;                            // bina clash poora chala = isomorphic
}
```

**Milte-julte (mann ho to):** LC-890 Find and Replace Pattern



████████████████████████████████

### ▸ WORD PATTERN (LC-290)

**SAWAAL** Ek pattern (akshar) aur ek string s (space se alag words) di hai. Kya pattern ka har akshar hamesha ek hi word se juda hai, aur har word hamesha ek hi akshar se? Isomorphic jaisa hi, bas akshar ki jagah word. true ya false lautao.

- **e.g.** `"abba", "dog cat cat dog" -> true`
- **kyun:** a->dog, b->cat; a b b a = dog cat cat dog, mapping kahin nahi tooti
- **aur e.g.** `"abba", "dog cat cat fish" -> false` · `"aaaa", "dog cat cat dog" -> false`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ISOMORPHIC ka bhai.
- Isomorphic me akshar <-> akshar ka joda tha. Yahan joda kis-kis ka, aur s ko tukdon me kaise todoge?
- copy pe "abba", "dog cat cat fish" chala: dono column bana, clash kahan dikha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. pattern = "abba" likh; s = "dog cat cat dog" ko words me tod (kis pe todoge?)
> 2. do column bana: akshar -> word, word -> akshar
> 3. har word pe: i pattern ke andar hai? to dono column check karo, phir likho
> 4. har word pe word ki ginti j badha
> 5. ant me words ki ginti aur akshar ki ginti milao
> 6. pattern = "a", s = "dog cat" pe bhi chala, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: ant me seedha `return true`
>   **Copy pe:** pattern = "a", s = "dog cat": dog -> a, cat ke liye akshar hi nahi. ant me seedha true? words aur akshar ki ginti milao, dekh.
> - Pehle likha tha: `j++` `if` ke andar
>   **Copy pe:** pattern = "a", s = "dog cat": j++ if ke andar rakha to cat pe j badha? ant me j kitna, words kitne? dekh.
> - Pehle likha tha: bina guard `pattern[i]` padha
>   **Copy pe:** pattern = "a", s = "dog cat": cat pe i = 1. pattern[1], wo khaana hai? dekh padhne se pehle kya jaancho.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - ant me seedha `return true`  ->  **Sahi:** `return pattern.size() == j`  **Kyun:** words ki ginti na milao to `"a", "dog cat"` galat true.
> - `j++` `if` ke andar  ->  **Sahi:** `j++` `if` ke bahar  **Kyun:** extra word bhi ginna hai.
> - bina guard `pattern[i]` padha  ->  **Sahi:** `if (i < pattern.size())` ke andar hi  **Kyun:** words zyada hon to `pattern[i]` bahar padhta.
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

---

── (STANDALONE — apni alag trick) ──



████████████████████████████████

### ▸ TWO SUM (LC-1)

**SAWAAL** Ek array aur ek target diya hai. Wo do index lautao jin pe rakhe numbers ka jod target ke barabar ho. Jawab hamesha ek hi hai, aur ek hi number do baar nahi le sakte.

- **e.g.** `[2,7,11,15], target=9 -> [0,1]`
- **kyun:** nums[0] + nums[1] = 2 + 7 = 9
- **aur e.g.** `[3,2,4], target=6 -> [1,2]` · `[3,3], target=6 -> [0,1]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [11,2,15,7], target = 9 likh. sorted hai? ungli wala faisla chalega?
> 2. ungli nahi chalti to pichhle number kaise yaad rakhoge? jawab me index chahiye, dhoondhna number se hai: kis cheez me rakhoge ki number se seedha index mile? likh
> 3. har number pe: target tak pahunchne ko kaunsa number chahiye, nikaal
> 4. wo map me hai? to dono index likh (kaunsa pehle aayega?)
> 5. nahi to ye number map me daal: dhoondhne se pehle ya baad? [3,2,4], target 6 pe dono kram chala
> 6. ant tak chala, jawab dekh. kuch na mile to kya lautana?
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `mp[nums[i]] = i` check se pehle
>   **Copy pe:** nums = [3,2,4], target = 6: i = 0 pe pehle 3 map me daala, phir 6 - 3 = 3 dhoondha. mila, kis se? ek hi number do baar le sakte? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `mp[nums[i]] = i` check se pehle  ->  **Sahi:** check ke BAAD daalo  **Kyun:** pehle daala to number khud se match kar leta.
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
                                            //   e.g. [3,2,4], target=6  (sahi jawab [1,2]):
                                            //     i=0 (3): 6-3 = 3 map me? nahi -> mp[3] = 0
                                            //     i=1 (2): 6-2 = 4? nahi -> mp[2] = 1
                                            //     i=2 (4): 6-4 = 2 mila (index 1) -> [1,2]
                                            //     pehle daala: i=0 pe mp[3] = 0 daal ke 3 dhoondha -> khud mila -> [0,0] (GALAT)
    }
    return {-1, -1};
}
```

**Milte-julte (mann ho to):** LC-1679 Max Number of K-Sum Pairs · LC-2006 Count Number of Pairs With Absolute Difference K



████████████████████████████████

### ▸ COUNT DIVISIBLE PAIRS

**SAWAAL** Ek array aur ek number k diya hai. Kitne jode (i \< j) hain jinka jod k se poora kat jaaye, matlab (nums[i] + nums[j]) % k == 0. Wo ginti lautao.

- **e.g.** `[1,2,3,4,5], k=3 -> 4`
- **kyun:** 1+2=3, 1+5=6, 2+4=6, 4+5=9 -> chaaron 3 se divide; baaki pair nahi
- **aur e.g.** `[2,2,1,7,5,3], k=4 -> 5` · `[5,5,5], k=5 -> 3`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar TWO SUM ka bhai.
- Two sum me har number pe uska partner (target - number) map me dhoondha. Yahan jod k se kat-na chahiye: partner kaise pehchanoge?
- copy pe [2,2,1,7,5,3], k = 4 chala: har number pe map me kya rakha aur kitne jode bane, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [3,6], k = 3 (jawab 1). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp {rem -> kitne},  count: int ya long long?     <- jode n²/2 tak ja sakte
> for it : nums
>     rem = it % k  ya  (it % k + k) % k             <- [-1,1]: -1 % 3 C++ me?
>     count += mp[k - rem]  ya  mp[(k - rem) % k]  <- rem 0 ka partner 3: kabhi aayega?
>     mp[rem]++  dhoondhne se pehle ya baad?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `rem = it % k`
>   **Copy pe:** nums = [-1,1], k = 3: C++ me -1 % 3 = -1, to map key -1 bani. 1 ka partner remainder 2: map me mila? -1 + 1 = 0 to 3 se kat-ta hai na? dekh.
> - Pehle likha tha: partner `k - rem`
>   **Copy pe:** nums = [3,6], k = 3: dono ka remainder 0. 6 pe partner k - rem = 3: map me kabhi 3 aayega? 3 + 6 kat-ta hai na? dekh.
> - Pehle likha tha: `int count`
>   **Copy pe:** 65537 zero, k = 1: har jodi kaam ki. jode n(n-1)/2 kitne? int ki had (2,147,483,647) se upar? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `rem = it % k`  ->  **Sahi:** `((it % k) + k) % k`  **Kyun:** C++ me negative ka `%` negative aata, key galat.
> - partner `k - rem`  ->  **Sahi:** `(k - rem) % k`  **Kyun:** `rem = 0` pe partner k ban jaata, 0 chahiye.
> - `int count`  ->  **Sahi:** `long long count`  **Kyun:** jode n²/2 tak, INT_MAX paar.
>
> </details>

> [!IMPORTANT]
> pairs (i<j): (A[i]+A[j])%k==0. brute O(n²) -> "partner pehle aaya?" ko hashmap me CACHE -> O(n)
> A[i] KYUN, prefix NAHI: pair = 2 ALAG element (contiguous range nahi) -> har element ka apna rem

**SAAR**

> [!IMPORTANT]
> **★ k-rem ka INTUITION (ek element se, concrete):**
> maan it=1, k=3.   pehle remainder: 1%3 = 1.
> chahiye: (1 + partner) % 3 == 0.   to partner ka remainder = 3 - 1 = 2.
> ab MAP me dekho: koi element pehle aaya jiska remainder 2 tha?
> mp[2] jitna -> utne pair bane (har aisa element 1 ke saath jodi banata).
> yehi hai partner = (k - rem) = 3 - 1 = 2.

### DRY-RUN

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

**CODE**
```cpp
long long countDivisiblePairs(vector<int> &nums, int k) {
    unordered_map<int, int> mp;             // {remainder -> kitne aaye}
    // ★ jode n²/2 tak ja sakte (65537 zero, k=1 -> 2.14 arab > INT_MAX) -> long long
    long long count = 0;
    for (auto &it : nums) {
        int rem = (((it % k) + k) % k);     // ★ +k phir %k: C++ me negative ka % negative aata, key galat
                                            //   e.g. nums=[-1,1], k=3  (sahi jawab 1: -1 + 1 = 0):
                                            //     it=-1: rem = (-1 % 3 + 3) % 3 = (-1 + 3) % 3 = 2 -> mp[2] = 1
                                            //     it=1: rem 1, partner (3-1) % 3 = 2 -> mp[2] = 1 -> count 1
                                            //     +k nahi: -1 % 3 = -1 -> mp[-1] me gaya, it=1 ko mp[2] = 0 -> jawab 0 (GALAT)
        count += mp[(k - rem) % k];         // ★ partner rem: it=1,k=3 -> 1+? = 3 -> 2. rem=0 -> 3%3 = 0
                                            //   isliye (k-rem)%k. mp[2] jitne = utne pair
        mp[rem]++;                          // lookup PEHLE, insert BAAD: khud-se-pair na gine
    }
    return count;                           // [1,2,3,4,5],k=3 -> 4 (it=5 pe mp[1]=2 -> ek saath 2 pair)
}
```

**Milte-julte (mann ho to):** LC-1010 Pairs of Songs With Total Durations Divisible by 60 · LC-1497 Check If Array Pairs Are Divisible by k



████████████████████████████████

### ▸ VALID ANAGRAM (LC-242)

**SAWAAL** Do string s aur t di hain. Kya t, s ka anagram hai, matlab dono me same akshar utni hi baar hain, bas kram alag ho sakta hai? true ya false lautao.

- **e.g.** `"anagram", "nagaram" -> true`
- **kyun:** dono me a=3, n=1, g=1, r=1, m=1
- **aur e.g.** `"rat", "car" -> false` · `"a", "ab" -> false`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. s = "abb", t = "bab" likh. lambai alag hoti to poora ginna zaroori tha?
> 2. "abb" aur "bab" me kya same hai jo anagram banata? s ke baare me kya likh ke rakhoge ki t se mila sako? likh
> 3. ab t ke akshaaron se ye ginti aise badlo ki anagram ho to ant me sab barabar ho jaaye. har akshar pe kya karoge?
> 4. ant me har key ki value dekh: anagram ke liye kya honi chahiye?
> 5. s = "ab", t = "aa" pe chala: kaunsi values gadbad batati hain? sirf ek taraf ki gadbad dekhoge to chalega? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `if (it.second > 0)`
>   **Copy pe:** s = "ab", t = "aa": column chalao: a kitna, b kitna? sirf > 0 dekha to a wala pakda? dekh kaunse value bhi gadbad bata rahe.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `if (it.second > 0)`  ->  **Sahi:** `if (it.second != 0)`  **Kyun:** t me zyada aaya char minus me jaata, wo bhi pakadna hai.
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
                                            //   (lambai pehle jaanchi hai, isliye > 0 bhi kaafi; != 0 bhi sahi)
            return false;
    }
    return true;                            // sab ZERO -> anagram
}
```

**Milte-julte (mann ho to):** LC-383 Ransom Note · LC-1347 Minimum Number of Steps to Make Two Strings Anagram



████████████████████████████████

### ▸ GROUP ANAGRAMS (LC-49)

**SAWAAL** Strings ka ek array diya hai. Jo strings aapas me anagram hain (same akshar, kram alag), unhe ek group me daalo. Saare group lautao.

- **e.g.** `["eat","tea","tan","ate","nat","bat"] -> [eat,tea,ate] [tan,nat] [bat]`
- **kyun:** sorted key: eat/tea/ate = "aet", tan/nat = "ant", bat = "abt" -> 3 key = 3 group
- **aur e.g.** `[""] -> [""]` · `["a"] -> ["a"]`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar VALID ANAGRAM ka bhai.
- Valid anagram me do string milayi. Yahan bahut saari string hain: har jodi milaoge to kitne compare? kam kaise ho?
- copy pe ["ab","ba","b"] chala: kaun-kaun ek group me, aur unme kya same hai?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. strs = ["eat","tea","tan","ate"] likh
> 2. eat, tea, ate me kya same hai? har word ke liye aisi pehchaan (key) bana jo teeno ke liye same aaye. kya karoge?
> 3. key banate waqt asli word hi badal diya to group me kya likha jaayega? to kis pe kaam karoge?
> 4. same key wale kaunse? map bana: key me kya, value me kya?
> 5. map ki har list ek group: likh
> 6. har jodi aapas me milaate (brute) to kitne compare lagte? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: asli word sort kiya
>   **Copy pe:** strs = ["tea","eat"]: "tea" ko hi sort kar diya, phir mp[key].push_back(it). group me kya gaya, "tea" ya "aet"? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - asli word sort kiya  ->  **Sahi:** `string key = it` copy pe sort  **Kyun:** group me "aet" chala jaata, "tea" nahi.
>
> </details>

> [!IMPORTANT]
> brute = har jodi "anagram hai?" O(n² · k) -> har word ki KEY bana ke map me CACHE -> O(n · k log k)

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



████████████████████████████████

### ▸ SUBARRAY SUM = K (LC-560)

**SAWAAL** Ek array aur ek number k diya hai. Kitne lagaatar subarray hain jinka jod theek k ke barabar ho, wo ginti lautao. Array me minus number bhi ho sakte hain.

- **e.g.** `[1,2,3], k=3 -> 2`
- **kyun:** [1,2] = 3 aur [3] = 3; baaki [1],[2],[2,3],[1,2,3] nahi
- **aur e.g.** `[1,1,1], k=2 -> 2` · `[1,-1,0], k=0 -> 3`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,2,3], k = 3 (jawab 2). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp, sum, count;  mp[0] = 1 shuru me?       <- [1,2] shuru se: uska peeche ka sum kya?
> for i
>     sum += nums[i]
>     count += mp[sum - k]  ya  mp[k - sum]  <- i = 2: sum 6, [3] ke peeche ka sum kitna tha?
>     mp[sum]++  dhoondhne se pehle ya baad?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `mp[0] = 1` nahi daala
>   **Copy pe:** nums = [3], k = 3: map khaali se shuru. i = 0 pe sum 3, dhoondha 0: map me tha? par [3] khud k hai. shuru se wale tukde ka "peeche ka sum" kya hai? dekh.
> - Pehle likha tha: `mp[k - sum]` (two sum jaisa)
>   **Copy pe:** nums = [1,2,3], k = 3: i = 2 pe sum 6. k - sum = -3 dhoondha: mila? [3] ka jod k hai na, uske peeche ka sum kitna tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `mp[0] = 1` nahi daala  ->  **Sahi:** shuru me `mp[0] = 1`  **Kyun:** sum khud == k wala (shuru se) tukda gina hi nahi jaata.
> - `mp[k - sum]` (two sum jaisa)  ->  **Sahi:** `mp[sum - k]`  **Kyun:** peeche ka sum = abhi ka sum - tukda k.
>
> </details>

### SUM - K KYUN CHALTA HAI

```
Hum dhadadhad aage chalte hain aur sum jodte jaate hain. sum = yahan tak ka poora jod.
sum - k nikaalte hain: agar wo peeche kahin sum ban ke map me pada hai,
to wahan ke BAAD se yahan tak ka jod theek k hai.

[1,2,3], k=3      shuru: mp = {0:1}
  i=0: sum = 1       1 - 3 = -2   map me nahi
  i=1: sum = 1+2 = 3 3 - 3 =  0   map me hai -> yahan tak ka sum 3 hai, aur sum me se 3 ghataya
                                    tabhi 0 aaya -> [1,2] ka jod 3              count = 1
  i=2: sum = 6       6 - 3 =  3   map me hai (i=1 pe sum 3 tha) -> uske baad se yahan tak = [3]
                                    ka jod 3                                     count = 2

Ye trick sirf un sawaalon me jahan "LAGAATAAR tukde ka jod = k" maanga ho.
Tukda = abhi ka sum - peeche ka sum. To peeche ka sum = sum - k. Wahi map me dhoondte hain.
```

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
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-930 Binary Subarrays With Sum · LC-437 Path Sum III



████████████████████████████████

### ▸ LONGEST SUBARRAY SUM

**SAWAAL** Ek array aur ek number k diya hai (minus number bhi ho sakte hain). Sabse lamba lagaatar subarray dhoondo jiska jod theek k ho, aur uski lambai lautao. Koi na mile to 0.

- **e.g.** `[3,-1,4,-2,2,1], k=4 -> 5`
- **kyun:** [-1,4,-2,2,1] ka jod 4 hai aur lambai 5; [4] bhi 4 hai par lambai sirf 1
- **aur e.g.** `[1,-1,5,-2,3], k=3 -> 4` · `[-2,-1,2,1], k=1 -> 2`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBARRAY SUM = K ka bhai.
- Upar jod k wale tukde gine. Yahan sabse lamba chahiye: map me ginti ki jagah kya rakhna kaam aayega?
- copy pe [2,-2,3], k = 3 chala: har i pe sum, sum - k aur tukde ki lambai likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [0,0,0], k = 0 (jawab 3). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Arpan bhai, upar SUBARRAY SUM = K hi.** Ginti ki jagah lambai, to map me ab INDEX:
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> mp[0] = 1  ya  -1                          <- shuru se wale tukde ke peeche ka index?
> ans = max(ans, i - mp[sum-k]  ya  +1)      <- [3], k = 3: lambai 1 aayi?
> mp[sum] = i  har baar  ya  sirf pehli baar? <- sabse lamba kitna aaya?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: har baar `mp[sum] = i`
>   **Copy pe:** nums = [0,0,0], k = 0: har baar mp[sum] = i likho. i = 2 pe mp[0] kitna, lambai kitni aayi? sabse lamba tukda kitna tha? dekh.
> - Pehle likha tha: lambai `i - mp[sum - k] + 1`
>   **Copy pe:** nums = [3], k = 3: index -1 pe 0, index 0 pe 3. tukda [3] ki lambai kitni? i - mp[sum - k] + 1 se kitna aaya? wo -1 wala index tukde me hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - har baar `mp[sum] = i`  ->  **Sahi:** `if (!mp.count(sum)) mp[sum] = i`  **Kyun:** baad wala index likh diya to tukda chhota.
> - lambai `i - mp[sum - k] + 1`  ->  **Sahi:** `i - mp[sum - k]`  **Kyun:** wo index tukde me nahi.
>
> </details>

> [!IMPORTANT]
> **FARAK (subarray sum = k se):**
> start: mp[0] = 1 ki jagah mp[0] = -1   (index -1: shuru se i tak ka tukda, lambai = i + 1)

### SUM - K KYUN CHALTA HAI (upar SUBARRAY SUM = K wali hi trick)

```
Wahi trick: dhadadhad chalo, sum jodo, sum - k map me dhoondo. Mila to wahan ke baad se yahan tak jod = k.
Bas yahan map me PEHLA index rakha, to lambai = i - mp[sum - k].

[3,-1,4,-2,2,1], k=4      shuru: mp = {0:-1}

i  num  sum  sum-k  map me?          lambai        ans   map me daala
0   3    3    -1    nahi             -             0     3:0
1  -1    2    -2    nahi             -             0     2:1
2   4    6     2    haan, index 1    2-1 = 1       1     6:2
3  -2    4     0    haan, index -1   3-(-1) = 4    4     4:3
4   2    6     2    haan, index 1    4-1 = 3       4     (6 pehle se, skip)
5   1    7     3    haan, index 0    5-0 = 5       5     7:5

i=3: sum 4, 4 - 4 = 0 -> shuru se yahan tak jod 4 -> [3,-1,4,-2], lambai 4
i=5: sum 7, 7 - 4 = 3 -> 3 index 0 pe pada -> index 0 ke baad se yahan tak jod 4
     -> [-1,4,-2,2,1], lambai 5 - 0 = 5
```

**CODE**
```cpp
int longestSubarraySumK(vector<int> &nums, int k) { // prefix-sum + hashmap {prefixSum -> pehla index}
    unordered_map<int, int> mp;
    mp[0] = -1;                             // ★ index -1: shuru se hi jod k ho to lambai i - (-1) = i + 1
                                            //   e.g. [1,2,3], k=3: i=1 pe sum 3, sum-k = 0 -> mp[0] = -1 se lambai 1-(-1) = 2 ([1,2]); bina iske sirf [3] = 1
    int sum = 0;
    int ans = 0;
    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];                     // running sum
        if (mp.count(sum - k)) {            // sum - k pehle dikha? to wahan ke baad se i tak jod = k
            ans = max(ans, i - mp[sum - k]);// ★ lambai = i - us index (+1 nahi, wo index tukde me nahi)
        }
        if (!mp.count(sum))                 // ★ override se bachao: PEHLA index hi rakho,
            mp[sum] = i;                    //   baad wala likh diya to tukda chhota ho jaayega
                                            //   e.g. [0,0,0], k=0 (sahi 3): sum har baar 0. Guard NAHI to mp[0] = 0, phir 1, phir 2 likhta;
                                            //        i=2 pe lambai 2 - 1 = 1 (galat). Guard HAI to mp[0] = -1 hi rehta; i=2 pe 2 - (-1) = 3
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-525 Contiguous Array



████████████████████████████████

### ▸ LONGEST CONSECUTIVE SEQ (LC-128)

**SAWAAL** Ek bina sort kiya hua array diya hai. Usme lagaatar numbers ki sabse lambi chain kitni lambi hai (jaise 1, 2, 3, 4), wo lautao. Sort nahi karna, O(n) me karna hai.

- **e.g.** `[100,4,200,1,3,2] -> 4`
- **kyun:** 1,2,3,4 sab maujood = chain 4; 100 aur 200 akele
- **aur e.g.** `[0,3,7,2,5,8,4,6,0,1] -> 9` · `[] -> 0` · `[1,0,1,2] -> 3`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [1,1,2] (jawab 2). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Code ka dhaancha** (jahan do raaste, dono likhe hain; isi example pe copy pe chala ke chuno):
> ```
> st = set(nums)
> for num in  nums  ya  st                   <- 1 se chain kitni baar gini?
>     num-1 set me NAHI -> START             <- har num se gina to [1,2,3,4] pe kitne kadam?
>         count = 1, aage jab tak num+1 set me
>         ans = max
> khaali array -> ?
> ```
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `for (int num : nums)`
>   **Copy pe:** nums = [1,1,2]: nums pe ghoomo: 1 se chain, phir dobara 1 se chain. kitni baar gini? set pe ghoomte to? dekh.
> - Pehle likha tha: har num se chain gini
>   **Copy pe:** nums = [1,2,3,4]: har number se chain gino: 1 se kitne kadam, 2 se, 3 se...? kul kadam? n bada ho to? dekh kaunse number se ginna kaafi.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `for (int num : nums)`  ->  **Sahi:** `for (int num : st)` (set pe)  **Kyun:** duplicate START baar-baar gina jaata.
> - har num se chain gini  ->  **Sahi:** `num - 1` set me hai to skip, sirf START se gino  **Kyun:** warna O(n²).
>
> </details>

### DRY-RUN

```
DRY-RUN [100,4,200,1,3,2]  set={1,2,3,4,100,200}:
  100 -> 99 nahi -> START -> 101? nahi        -> count=1
  4   -> 3 HAI   -> beech ka -> skip
  200 -> 199 nahi-> START -> 201? nahi         -> count=1
  1   -> 0 nahi  -> START -> 2,3,4 hai         -> count=4   <= ans=4
  3,2 -> (num-1) HAI -> skip
  => ans = 4
```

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



████████████████████████████████

### ▸ MAJORITY ELEMENT (LC-169, >n/2)

**SAWAAL** Ek array me ek number aadhe se zyada baar (n/2 se zyada) aata hai, aur aisa number hamesha hota hai. Wo number lautao.

- **e.g.** `[2,2,1,1,1,2,2] -> 2`
- **kyun:** n = 7, 2 aaya 4 baar > 7/2 = 3
- **aur e.g.** `[3,2,3] -> 3` · `[1] -> 1`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. nums = [2,1,1,2,2] likh; candidate aur count ka column. shuru kya?
> 2. agla number candidate jaisa hai to count?
> 3. alag hai to count?
> 4. count 0 hua to: agla candidate kaun, count kitna?
> 5. ant tak chala; kaun bacha? map se ginti karke milao, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `count == 0` pe reset nahi
>   **Copy pe:** nums = [1,2,2]: 2 pe count 0. reset nahi kiya to agla 2 pe count kitna, candidate kaun? jawab sahi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `count == 0` pe reset nahi  ->  **Sahi:** `candidate = nums[i]`, `count = 1`  **Kyun:** count -1 me jaata, candidate kabhi nahi badalta.
>
> </details>

> [!IMPORTANT]
> map se: mp[x]++, count > n/2 wala return -> O(n) time, O(n) space (seedha)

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
                                            //   e.g. [2,2,1,1,1]  (sahi jawab 1):
                                            //     shuru: candidate 2, count 1
                                            //     i=1 (2): same -> count 2  ·  i=2 (1): alag -> count 1
                                            //     i=3 (1): alag -> count 0 -> RESET: candidate = 1, count = 1
                                            //     i=4 (1): same -> count 2  ->  jawab 1
                                            //     reset na ho: i=3 pe count 0, i=4 pe -1, candidate 2 hi reh gaya -> jawab 2 (GALAT)
                candidate = nums[i];
                count = 1;
            }
        }
    }
    return candidate;                       // end: candidate = ans
}
```

**Milte-julte (mann ho to):** LC-229 Majority Element II



████████████████████████████████

### ▸ FIND DISAPPEARED NUMBERS (LC-448)

**SAWAAL** n size ka array hai, har value 1 se n ke beech hai aur kuch number dohraye gaye hain. 1 se n tak ke jo number array me nahi hain, wo sab lautao. Extra jagah O(1) honi chahiye.

- **e.g.** `[4,3,2,7,8,2,3,1] -> [5,6]`
- **kyun:** n = 8, maujood 1,2,3,4,7,8; 5 aur 6 kahin nahi
- **aur e.g.** `[1,1] -> [2]` · `[1,2,3] -> []`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> Copy pe likh: nums = [2,2] (jawab [1]). Pehle khud bol: sawaal me kaunsi shart, aur us shart ke liye kya chahiye?
>
> **Jaal 1:** index = `nums[i] - 1` ya `abs(nums[i]) - 1`? [3,1,3] pe i = 2 tak value pehle hi -3 ho chuki: index kya bana?
>
> **Jaal 2:** ulta hamesha karo ya sirf jab `> 0`? [2,2] pe do baar ulta kiya to nishaan bacha? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `index = nums[i] - 1`
>   **Copy pe:** nums = [3,1,3]: i = 2 pe value pehle hi -3 ho chuki. nums[i] - 1 = -4, ye index hai? dekh.
> - Pehle likha tha: bina guard `nums[index] = -nums[index]`
>   **Copy pe:** nums = [2,2]: dono 2 ka ghar index 1. har baar ulta kiya to do baar ke baad nishaan bacha? ant me kya missing dikha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `index = nums[i] - 1`  ->  **Sahi:** `index = abs(nums[i]) - 1`  **Kyun:** value pehle hi -ve ho chuki ho sakti.
> - bina guard `nums[index] = -nums[index]`  ->  **Sahi:** `if (nums[index] > 0)` ke andar  **Kyun:** duplicate pe `-(-x)` wapas +ve: `[2,2]` pe `[1,2]`, sahi `[1]`.
>
> </details>

**DRY RUN: [4,3,2,7,8,2,3,1] -> [5,6]**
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

**CODE**
```cpp
vector<int> findDisappearedNumbers(vector<int> &nums) {
    vector<int> ans;
    for (int i = 0; i < nums.size(); i++) {
        int index = abs(nums[i]) - 1;       // ★ abs(): value pehle hi -ve ho chuki ho sakti
                                            //   e.g. [2,1]  (sahi jawab []: 1 aur 2 dono hain):
                                            //     i=0: nums[0] = 2 -> index 1 -> nums[1] = -1 -> [2,-1]
                                            //     i=1: nums[1] = -1 (pehle hi minus) -> abs -> index 1-1 = 0 -> [-2,-1]
                                            //     abs nahi: index = -1-1 = -2 -> nums[-2] crash (GALAT)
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



████████████████████████████████

#### ── FAMILY: PER-KEY STREAK (log line todo -> har KEY ki apni chalti ginti; Wise OA 27-Oct) ──

### ▸ SERVER ERROR STREAK  (03/11)

**SAWAAL** Logs ki lines di hain, har line "\<server> \<code> \<msg>". Kisi server ke lagaatar 3 "error" aayein to ek alert gino aur us server ki ginti 0 kar do. Beech me "success" aaya to us server ki ginti 0. Kul kitne alert hue, wo lautao.

- **e.g.** `["s1 500 error","s2 200 success","s1 500 error","s3 500 error","s1 500 error"] -> 1`
- **kyun:** s1 ke 3 error (s2, s3 beech me aaye par s1 ki ginti nahi todte) -> 1 alert; s3 ka sirf 1 error
- **aur e.g.** `["a 500 error","a 500 error","a 200 success","a 500 error","a 500 error","a 500 error"] -> 1` · `["x 500 error"] (6 baar) -> 2`

```
line               s1   s2   s3        (har server ki apni ginti)
s1 500 error        1    .    .
s2 200 success      1    0    .
s1 500 error        2    0    .
s3 500 error        2    0    1
s1 500 error        3 -> alert, s1 = 0
kul alert = 1
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. logs = ["s1 500 error","s2 200 success","s1 500 error","s3 500 error","s1 500 error"]: pehli line ko tod, kis pe? kitne tukde, kaunse dabbe me?
> 2. har server ka apna column bana (s1, s2, s3)
> 3. error to us server ki ginti +1; success to us server ki ginti ka kya?
> 4. 3 pahuncha to alert gin. phir us ginti ka kya?
> 5. beech me doosre server ki line aayi to s1 ki ginti tooti? dekh
> 6. har line ke baad teeno column likh, sheet ki tasveer se milao. kul alert?
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: success pe `mp[server]--`
>   **Copy pe:** s1: error, error, success, error, error: success pe -- karke column likho. lagaataar 3 error hue kabhi? alert aaya? dekh.
> - Pehle likha tha: alert ke baad ginti chhodi
>   **Copy pe:** s1 ke lagaataar 4 error: alert ke baad ginti waise hi chhodi to 4th pe kitna, alert phir aaya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - success pe `mp[server]--`  ->  **Sahi:** `mp[server] = 0`  **Kyun:** lagaataar toota, ghata nahi.
> - alert ke baad ginti chhodi  ->  **Sahi:** alert ke baad `mp[server] = 0`  **Kyun:** warna 4th, 5th error bhi alert ginta.
>
> </details>

> [!IMPORTANT]
> pench: beech me DOOSRE server ki lines aati -> ek window nahi, "KISKA lagaataar" = key = server   (00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE E)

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
                                            //   e.g. s1 ke 4 error lagaataar  (sahi jawab 1 alert):
                                            //     error 1, 2, 3 -> mp[s1] = 3 -> alert (count 1), mp[s1] = 0
                                            //     error 4 -> mp[s1] = 1 -> koi alert nahi
                                            //     0 nahi kiya: error 4 pe mp[s1] = 4 >= 3 -> doosra alert -> 2 (GALAT)
                count++;
                mp[server] = 0;
            }
        }
        else if (msg == "success")
            mp[server] = 0;                 // ★ = 0, -- NAHI (lagaataar TOOTA, ghata nahi)
                                            //   e.g. error, error, success, error, error  (sahi jawab 0 alert):
                                            //     error, error -> mp[s1] = 1, 2
                                            //     success -> mp[s1] = 0 (lagaataar toota)
                                            //     error, error -> 1, 2 -> 3 tak pahunche hi nahi -> 0
                                            //     -- kiya: 1, 2, phir 1, phir 2, 3 -> alert -> 1 (GALAT)
    }
    return count;
}
// SAME shakal: "user ke lagaataar 3 galat password -> lock", "card ke lagaataar fail" -> key = user / card
```

**Milte-julte (mann ho to):** LC-1604 Alert Using Same Key-Card Three or More Times in a One Hour Period



████████████████████████████████

### ▸ CSV MARKS TOTAL  (03/13)

**SAWAAL** Lines di hain, har line "naam,subject,marks". Har student ke kul marks nikaalo, aur naam ke alphabet kram me lautao.

- **e.g.** `["ravi,maths,40","priya,maths,55","ravi,sci,35","priya,sci,30"] -> priya 85, ravi 75`
- **kyun:** ravi 40 + 35 = 75, priya 55 + 30 = 85
- **aur e.g.** `["amit,maths,10"] -> amit 10` · `["zoya,eng,20","amit,eng,30","zoya,sci,5"] -> amit 30, zoya 25`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SERVER ERROR STREAK ka bhai.
- Server error me line ko space pe toda aur har server ki apni ginti rakhi. Yahan line kis pe tootegi, aur har naam ke saath kya rakhoge?
- copy pe ["zoya,eng,20","amit,eng,30","zoya,sci,5"] chala: har line ke baad map likh, aur ant me naam kis kram me aaye?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. lines = ["ravi,maths,40","priya,maths,55","ravi,sci,35"]: pehli line likh, kis cheez pe todoge? tukde teen dabbon me
> 2. marks string hai: jodne se pehle kya karna?
> 3. map me naam pe marks jod
> 4. har line pe ye kar
> 5. ant me naam kram: kaunsa map apne aap alphabet kram deta? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `ss >> name`
>   **Copy pe:** line "ravi,maths,40" pe ss >> name: >> kis pe rukta? is line me space hai? name me kya aaya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `ss >> name`  ->  **Sahi:** `getline(ss, name, ',')`  **Kyun:** `>>` space pe todta, yahan tukde comma se hain.
>
> </details>

**CODE**
```cpp
map<string, int> totalMarks(vector<string> &lines) {
    map<string, int> mp;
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



████████████████████████████████

### ▸ SHIFT MINUTES  (03/14, HH:MM)

**SAWAAL** Guard ki shift ka start aur end "HH:MM" (24 ghante ki ghadi) me diya hai. Shift raat 12 ke paar bhi ja sakti hai. Shift kitne minute ki hai, wo lautao.

- **e.g.** `"22:30", "01:15" -> 165`
- **kyun:** 22:30 se 24:00 = 90 minute, 00:00 se 01:15 = 75 minute, 90 + 75 = 165
- **aur e.g.** `"10:00", "10:00" -> 0` · `"23:59", "00:01" -> 2`

**SAAR**
```
dono time ko MINUTE me badlo, phir ghatao. ghante aur minute alag ghatao to MM ka udhaar lena padta, ulajh jaata.
```

### KYUN 1440

```
KYUN 1440: din me 24 * 60 = 1440 minute.
  minus aaya:   75 - 1350 = -1275 -> +1440 = 165                  (raat 12 paar)
  minus nahi:   1050 - 540 = 510 -> +1440 = 1950 -> %1440 = 510   (% se extra din wapas hata)
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar CSV MARKS ka bhai.
- CSV me line ko comma pe toda. Yahan "HH:MM" kis pe todoge, aur tukdon ka kya karoge ki ghatana aasaan ho?
- copy pe "22:00", "02:00" chala: ghadi pe gin ke kitne minute, aur seedha ghatane pe kya aata?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. "22:30" aur "01:15" likh; HH aur MM me tod (kis pe?)
> 2. dono ko minute me badal
> 3. end - start nikaal: minus aaya?
> 4. minus aaya to asli shift kitne minute ki? ghadi pe 22:30 se 01:15 tak gin ke dekh, minus wale number se kya rishta?
> 5. "09:00", "17:30" pe wahi kar: extra kitna juda? kaise hatao?
> 6. ek hi formula dono pe chale? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: seedha `mins2 - mins1`
>   **Copy pe:** "22:30", "01:15": seedha mins2 - mins1 kitna? shift minus ki? dekh kya jodna padega.
> - Pehle likha tha: sirf `+1440`
>   **Copy pe:** "09:00", "17:30": sirf +1440 jodo: kitna aaya? shift 8.5 ghante ki thi: extra kya juda, kaise hatao? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - seedha `mins2 - mins1`  ->  **Sahi:** `mins2 - mins1 + 1440`  **Kyun:** raat 12 paar end chhota, minus aata.
> - sirf `+1440`  ->  **Sahi:** `(mins2 - mins1 + 1440) % 1440`  **Kyun:** seedhe case me ek extra din jud jaata (1950).
>
> </details>

**CODE**
```cpp
int shiftMinutes(string start, string end) {
    stringstream ss1(start);
    stringstream ss2(end);
    string HH1, MM1, HH2, MM2;
    getline(ss1, HH1, ':');
    getline(ss1, MM1, ':');
    getline(ss2, HH2, ':');
    getline(ss2, MM2, ':');
    int mins1 = stoi(HH1) * 60 + stoi(MM1);
    int mins2 = stoi(HH2) * 60 + stoi(MM2);
    return (mins2 - mins1 + 1440) % 1440;   // ★ +1440 phir %1440 (Caesar ka +26 %26). start == end -> 0
                                            //   e.g. start "22:00", end "02:00"  (sahi jawab 240 = 4 ghante):
                                            //     mins1 = 22*60 = 1320, mins2 = 2*60 = 120
                                            //     120 - 1320 = -1200, +1440 = 240, %1440 = 240
                                            //     +1440 nahi: -1200 % 1440 = -1200 (GALAT, minus minute)
}
```

### ULTA: minute -> wapas "HH:MM" (grill 10-Nov, library me naya)

> [!IMPORTANT]
> **Twist:** time ko `m` minute aage / peeche karo (`m` minus bhi). Upar wali `+1440 %1440` hi, bas end me minute ko wapas ghadi banao: ghante = `total / 60`, minute = `total % 60`.

```cpp
total = (total + m + 1440) % 1440;     // minus aur 24 ghante ke paar, dono theek
int H = total / 60, M = total % 60;    // minute -> wapas ghadi
string ans = (H < 10 ? "0" : "") + to_string(H) + ":" + (M < 10 ? "0" : "") + to_string(M);   // 0 aage: "00:15"

// "00:10", m = -20 :  (10 - 20 + 1440) % 1440 = 1430 -> 1430/60 = 23, 1430%60 = 50 -> "23:50"
// "23:45", m = +30 :  (1425 + 30 + 1440) % 1440 = 15 -> 15/60 = 0, 15%60 = 15     -> "00:15"
```

**Milte-julte (mann ho to):** LC-539 Minimum Time Difference · LC-2224 Minimum Number of Operations to Convert Time

