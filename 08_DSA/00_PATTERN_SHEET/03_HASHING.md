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
> **COPY PE DRY RUN** · s = "foo", t = "bar" (sheet band, copy khol, pen utha)
> 1. Kitne map chahiye, aur har map me kya -> kya? khud soch, utne column bana.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho (ya beech me return):
>
> ```
> i | s[i] | t[i] | mp1 (s->t) | mp2 (t->s) | clash? | ab kya?
> --+------+------+------------+------------+--------+--------
>   |      |      |            |            |        |
>   |      |      |            |            |        |
> ```
>
> 3. Ab s = "ab", t = "aa" pe sirf mp1 wala column chala: i = 1 pe clash pakda gaya? kaunsa column pakadta?
> 4. Loop khatam (ya return) pe kya lauta? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* sirf ek map `mp1` (s->t) (ulti taraf chhooti) · seedha `mp1[s[i]] != t[i]` (count() pehle nahi) · check se pehle save (clash chhup gaya)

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
> **COPY PE DRY RUN** · pattern = "abba", s = "dog cat cat fish" (sheet band, copy khol, pen utha)
> 1. s ko words me kis cheez se todoge? i aur j shuru me kitne, aur kaun kya ginta, khud soch.
> 2. Har word ki ek line bhar, jab tak loop khatam na ho (ya beech me return):
>
> ```
> word | i | pattern[i] | mp1 (akshar->word) | mp2 (word->akshar) | clash? | j
> -----+---+------------+--------------------+--------------------+--------+---
>      |   |            |                    |                    |        |
>      |   |            |                    |                    |        |
> ```
>
> 3. Ab pattern = "a", s = "dog cat" pe chala: cat pe i kitna, `pattern[i]` padh sakte? aur `j++` if ke andar hota to ant me j kitna, return kya hota?
> 4. Loop khatam (ya return) pe kya lauta? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* ant me seedha `return true` (words ginna bhoola) · `j++` `if` ke andar (extra word nahi gina) · bina guard `pattern[i]` padha (words zyada, bahar padha)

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
> **COPY PE DRY RUN** · nums = [3,2,4], target = 6 (sheet band, copy khol, pen utha)
> 1. Map me key kya, value kya rakhoge ki number se seedha index mile? khud soch.
> 2. Har i ki ek line bhar, jab tak jawab na mile:
>
> ```
> i | nums[i] | target - nums[i] | map me? | mp (is line ke baad)
> --+---------+------------------+---------+---------------------
>   |         |                  |         |
>   |         |                  |         |
> ```
>
> 3. Table me i = 0 dekh: agar `mp[3] = 0` dhoondhne se PEHLE daal deta, phir 6 - 3 = 3 dhoondhta, to kaun mil jaata?
> 4. Return pe kaunse do index aaye? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `mp[nums[i]] = i` check se pehle (khud se match)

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
> **MATHS (pattern nahi, pehle se pata):** C++ me minus ka `%` minus aata: `-1 % 3 = -1`. Fix: `(x % k + k) % k` -> `(-1 + 3) % 3 = 2`.
> Aur remainder 0 ka partner bhi 0 hi: `(k - rem) % k` -> `(3 - 0) % 3 = 0`.
>
> **COPY PE DRY RUN** · nums = [2,2,1,7,5,3], k = 4 (sheet band, copy khol, pen utha)
> 1. Map me kya ginoge? count ka type kya rakhoge (jode kitne tak ja sakte)? khud soch.
> 2. Har number ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> it | rem | partner | mp[partner] | count | mp (is line ke baad)
> ---+-----+---------+-------------+-------+---------------------
>    |     |         |             |       |
>    |     |         |             |       |
> ```
>
> 3. Table me pehla it = 2 dekh: agar `mp[rem]++` pehle aur `count += ...` baad me karta, to pehle hi number pe count kitna ho jaata? wo jodi kis-kis ki thi?
> 4. Loop khatam pe count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `rem = it % k` (minus pe minus key) · partner `k - rem` (rem 0 pe k) · `int count` (n²/2 jode, overflow)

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
> **COPY PE DRY RUN** · s = "rat", t = "car" (sheet band, copy khol, pen utha)
> 1. Sabse pehle kya jaanch ke turant lauta sakte ho? phir map me kya ginoge, khud soch.
> 2. Har akshar ki ek line bhar:
>
> ```
> akshar | s ke baad mp | t ke baad mp | != 0?
> -------+--------------+--------------+------
>        |              |              |
>        |              |              |
> ```
>
> 3. Ab s = "ab", t = "aa" pe bhi chala: ant me mp[a] kitna, mp[b] kitna? kaunsa plus me, kaunsa minus me? sirf `> 0` dekhta to kaunsa chhoot jaata?
> 4. Ant me kya lauta? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `if (it.second > 0)` (minus wala chhoota)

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
> **COPY PE DRY RUN** · strs = ["eat","tea","tan","ate"] (sheet band, copy khol, pen utha)
> 1. Har word ki aisi pehchaan (key) kya banegi jo eat, tea, ate teeno ki same aaye? map me key kya, value kya? khud soch.
> 2. Har word ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> it | key | mp[key] (is line ke baad)
> ---+-----+--------------------------
>    |     |
>    |     |
> ```
>
> 3. Table me "tea" wali line dekh: agar key ki copy na banata aur `it` ko hi sort kar deta, to group me "tea" jaata ya kuch aur?
> 4. Loop khatam pe map me kitni list bani, ans kya bana? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* asli word hi sort kiya, `key = it` copy nahi li (group me "aet" gaya)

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
> **COPY PE DRY RUN** · nums = [1,1,1], k = 2 (sheet band, copy khol, pen utha)
> 1. Map shuru me khaali rakhoge ya kuch daal ke? sum aur count shuru kitne? khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | nums[i] | sum | sum - k | mp[sum - k] | count | mp (is line ke baad)
> --+---------+-----+---------+-------------+-------+---------------------
>   |         |     |         |             |       |
>   |         |     |         |             |       |
> ```
>
> 3. Table me i = 1 dekh: shuru me `mp[0] = 1` na daalta to yahan count badhta? [1,1] gina jaata?
> 4. Loop khatam pe count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `mp[0] = 1` nahi daala (shuru wala tukda chhoota) · `mp[k - sum]` (two sum jaisa ulta)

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
> **COPY PE DRY RUN** · nums = [1,-1,5,-2,3], k = 3 (sheet band, copy khol, pen utha)
> 1. Ginti ki jagah lambai chahiye: map me sum ke saath ab kya rakhoge? shuru me `mp[0]` kitna? khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | nums[i] | sum | sum - k | map me? (index) | lambai | ans | mp me daala?
> --+---------+-----+---------+-----------------+--------+-----+-------------
>   |         |     |         |                 |        |     |
>   |         |     |         |                 |        |     |
> ```
>
> 3. Table me i = 1 dekh: sum phir 0 aaya. agar `mp[0]` ko 1 se overwrite kar deta, to i = 3 pe lambai kitni aati?
> 4. Loop khatam pe ans kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* har baar `mp[sum] = i` (baad wala index, tukda chhota) · lambai `i - mp[sum - k] + 1` (wo index tukde me nahi)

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
> **COPY PE DRY RUN** · nums = [1,0,1,2] (sheet band, copy khol, pen utha)
> 1. Kis cheez me daaloge ki "x hai?" turant pata chale? ghoomoge kis pe, nums pe ya us pe? khud soch.
> 2. Har num ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> num | num - 1 hai? | START? | chain (num, num+1, ...) | count | ans
> ----+--------------+--------+-------------------------+-------+----
>     |              |        |                         |       |
>     |              |        |                         |       |
> ```
>
> 3. `num - 1` wala check hata ke har num se chain gin: 0 se, 1 se, 2 se kitne-kitne kadam? aur nums pe ghoomta to 1 se chain kitni baar ginti?
> 4. Loop khatam pe ans kya bacha? khaali array pe kya lautega? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `for (int num : nums)` (duplicate START dobara) · har num se chain gini (O(n²))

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
> **COPY PE DRY RUN** · nums = [2,2,1,1,1,2,2] (sheet band, copy khol, pen utha)
> 1. candidate aur count shuru me kya? loop kahan se chalega? khud soch.
> 2. Har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | nums[i] | same? | count | count 0? | candidate
> --+---------+-------+-------+----------+----------
>   |         |       |       |          |
>   |         |       |       |          |
> ```
>
> 3. Table me jahan pehli baar count 0 hua, wahan reset na karta to agli line pe count kitna, candidate kaun reh jaata?
> 4. Loop khatam pe candidate kaun bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `count == 0` pe reset nahi (count minus me, candidate atka)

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
> **COPY PE DRY RUN** · nums = [1,1] (sheet band, copy khol, pen utha)
> 1. Har value ka ghar kaunsa index? nishaan kaise lagaoge bina extra jagah ke? khud soch.
> 2. Pehle loop ki har i ki ek line bhar, phir doosra loop:
>
> ```
> i | nums[i] | index | nums[index] > 0? | array (is line ke baad)
> --+---------+-------+------------------+------------------------
>   |         |       |                  |
>   |         |       |                  |
>
> doosra loop: kaunsa index abhi bhi +ve? -> ans = ____
> ```
>
> 3. Table me i = 1 dekh: ghar pe nishaan pehle se laga hai. `> 0` guard na hota aur phir ulta kar deta, to ant me kya missing dikhta?
> 4. Ant me ans kya bana? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `index = nums[i] - 1` (abs bina, value minus) · bina guard `nums[index] = -nums[index]` (duplicate pe wapas +ve)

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
> **COPY PE DRY RUN** · logs = ["a 500 error","a 500 error","a 200 success","a 500 error","a 500 error","a 500 error"] (sheet band, copy khol, pen utha)
> 1. Line ko kis cheez pe todoge, kitne tukde? har server ki ginti kahan rakhoge? khud soch.
> 2. Har line ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> line | server | msg | mp[server] | >= 3? | count
> -----+--------+-----+------------+-------+------
>      |        |     |            |       |
>      |        |     |            |       |
> ```
>
> 3. Aakhri line ke baad ek aur "a 500 error" aata: alert ke baad `mp[server] = 0` na kiya hota to kitne alert gine jaate?
> 4. Loop khatam pe count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* success pe `mp[server]--` (lagaataar toota, ghata nahi) · alert ke baad ginti chhodi, `mp[server] = 0` nahi (4th error bhi alert)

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
> **COPY PE DRY RUN** · lines = ["zoya,eng,20","amit,eng,30","zoya,sci,5"] (sheet band, copy khol, pen utha)
> 1. Line kis cheez pe todoge? naam kis kram me lautane hain, kaunsa map wo kram khud deta? khud soch.
> 2. Har line ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> line | name | sub | marks (int) | mp (is line ke baad)
> -----+------+-----+-------------+---------------------
>      |      |     |             |
>      |      |     |             |
> ```
>
> 3. Pehli line pe `ss >> name` se padhta to name me kya aata? `>>` kis pe rukta, is line me wo hai?
> 4. Loop khatam pe map kis kram me kya deta? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `ss >> name` (space pe todta, comma pe nahi)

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
> **MATHS (pattern nahi, pehle se pata):** "HH:MM" -> minute = HH * 60 + MM ("02:10" -> 130). Din me 24 * 60 = 1440 minute.
>
> **COPY PE DRY RUN** · start = "22:30", end = "01:15" (sheet band, copy khol, pen utha)
> 1. "HH:MM" ko kis cheez pe todoge? khud soch.
> 2. Dono ki line bhar, phir neeche wali kataar:
>
> ```
>       | HH | MM | minute
> ------+----+----+-------
> start |    |    |
> end   |    |    |
>
> mins2 - mins1 = ____   + 1440 = ____   % 1440 = ____
> ```
>
> 3. Ab "10:00", "10:00" pe wahi kataar chala: `% 1440` na lagata to kya aata? shift kitne minute ki thi?
> 4. Ant me kya lauta? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* seedha `mins2 - mins1` (raat 12 paar minus) · sirf `+1440` (seedhe case me extra din)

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

