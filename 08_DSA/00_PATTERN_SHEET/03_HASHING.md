## PATTERN 3 — HASHING

> [!CAUTION]
> ## Arpan bhai, ye HASHING hai. Ek chaal jo baar-baar aati hai, ise yaad rakh:
>
> **Pehle map me partner DEKHO, phir apna DAALO.**
> Ulta kiya to number khud se hi jodi bana lega. Two Sum me yahi fisla tha: `mp[nums[i]] = i` check se pehle likh diya.
>
> **Yaad hai?** Aaj (13-Dec) longest subarray sum ke redo me `[1,-1,5,-2,3]`, k = 3 pe tune khud pakda tha ki `mp[0] = -1` kyun:
> index 0 se 3 tak jod 3, tukda 4 lamba. `mp[0] = 0` rakha to 3 - 0 = 3 aata, sahi 4 hai.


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



████████████████████████████████

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: 2-MAP BIJECTION  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Isomorphic Strings -> Word Pattern.**
> Saancha (tera hi code):
> ```
> isomorphic   if ((mp1.count(s[i]) == 1 && mp1[s[i]] != t[i]) ||
>              (mp2.count(t[i]) == 1 && mp2[t[i]] != s[i]))   return false;
> pattern      if ((mp1.count(pattern[i]) == 1 && mp1[pattern[i]] != word) ||
>              (mp2.count(word) == 1 && mp2[word] != pattern[i]))   return false;
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ ISOMORPHIC STRINGS (LC-205)

**SAWAAL** Do barabar lambai ki string s aur t di hain. Kya s ke har akshar ko kisi ek pakke akshar se badal ke t ban sakti hai? Ek akshar hamesha ek hi akshar banega, aur do alag akshar ek hi akshar nahi ban sakte (one-to-one). true ya false lautao.

- **e.g.** `"paper", "title" -> true`
- **kyun:** p->t, a->i, e->l, r->e: har jagah wahi mapping, do char ek hi char pe nahi gaye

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
> **Arpan bhai, copy nikaal.** Ye do string bana, har akshar apne neeche wale ke saamne:
>
> ```
> index:  0  1  2
> s    :  a  a  b
> t    :  x  x  x
> ```
>
> **Sawaal:** s ka har akshar badal ke t banana hai. Ek akshar hamesha ek hi akshar banega, aur do alag akshar ek hi akshar nahi ban sakte. Yahi **ISOMORPHIC** hai: ek ka ek joda, dono taraf se. Kahin joda toota -> false.
> Jawab false hona chahiye: index 2 pe b bhi x banna chahta hai, par x to index 0 pe hi a ka ho chuka.
>
> **Chal, saath chalte hain.** Har index pe dekh, upar wala akshar aur neeche wala akshar pehle kisse jude the:
>
> **index 0:** a aur x dono pehli baar dikhe. Joda bana: a <-> x.
>
> **index 1:** a phir aaya. Iska joda x tha, aur neeche bhi x hai. Joda nahi toota.
>
> **index 2:** b pehli baar dikha. Upar se dekho to iska koi purana joda nahi, sab theek lagta. Par neeche x hai: x pehle kiske saath juda tha?
>
> **Dekha?** Har index pe do sawaal: s ka akshar pehle kisse juda tha, aur t ka akshar pehle kisse juda tha. Sirf s ki taraf dekhte to index 2 pe kuch nahi pakadta.
> Aisa kaunsa DS jo "akshar -> uska joda" yaad rakhe, aur dono taraf dekhne ke liye kitne chahiye?
> Aur joda pehle jaanchoge ya pehle likhoge? `"foo"`, `"bar"` ke index 2 (o, r) pe soch.
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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
> **Arpan bhai, copy nikaal.** Ye likh, s ke words ek-ek karke pattern ke akshar ke neeche:
>
> ```
> index  :  0    1    2
> pattern:  a    b
> words  :  dog  cat  cat
> ```
>
> **Sawaal:** pattern ka har akshar hamesha ek hi word se juda ho, aur har word hamesha ek hi akshar se. Isomorphic jaisa, bas akshar <-> WORD. Kahin joda toota, ya akshar aur words ki ginti hi alag -> false.
> Jawab false hona chahiye: pattern me 2 akshar, s me 3 words.
>
> **Chal, saath chalte hain.** s se ek-ek word nikaal, aur pattern ke akshar ke saath joda dekh:
>
> **index 0:** a aur dog dono naye. Joda bana: a <-> dog.
>
> **index 1:** b aur cat dono naye. Joda bana: b <-> cat.
>
> **index 2:** cat phir aaya. Par pattern me index 2 pe koi akshar hi nahi. `pattern[2]` padhne jaoge to? Aur koi joda toota nahi, to ant me true lautaoge?
>
> **Dekha?** Har word pe wahi ISOMORPHIC wala sawaal: akshar pehle kisse juda tha, word pehle kisse juda tha. Bas ek nayi baat: words aur akshar ki ginti.
> DS wahi upar wale. Par s se ek-ek word kaise nikaaloge (space pe todna hai)?
> Aur words ki ginti kahan karoge ki index 2 wala extra cat bhi gina jaaye, aur ant me kis-kis ko milaoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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

---




<br>

#### ── AKELA SAWAAL (koi parivaar nahi): TWO SUM, partner pehle dekha? check pehle, daalo baad ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: map me (target - number) pehle dhoondho, mila to dono index; phir apna number daalo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> two sum     if (mp.find(target - nums[i]) != mp.end()) return {mp[target - nums[i]], i};
>             mp[nums[i]] = i;
> ```


████████████████████████████████

### ▸ TWO SUM (LC-1)

**SAWAAL** Ek array aur ek target diya hai. Wo do index lautao jin pe rakhe numbers ka jod target ke barabar ho. Jawab hamesha ek hi hai, aur ek hi number do baar nahi le sakte.

- **e.g.** `[2,7,11,15], target=9 -> [0,1]`
- **kyun:** nums[0] + nums[1] = 2 + 7 = 9
- **aur e.g.** `[3,2,4], target=6 -> [1,2]` · `[3,3], target=6 -> [0,1]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, target = 6:
>
> ```
> index:  0  1  2
> nums :  3  2  4
> ```
>
> **Sawaal:** do alag index dhoondh jin pe rakhe number milke target banayein, aur dono ke INDEX lautao (number nahi). Ek hi index do baar nahi le sakte.
> Jawab `[1, 2]` hona chahiye: 2 + 4 = 6.
>
> **Chal, saath chalte hain.** Har index pe dekh, isko kitna aur chahiye aur wo peeche dikha ya nahi:
>
> **index 0:** 3. Ise bhi 3 chahiye. Peeche koi number nahi, aur khud ko nahi le sakte.
>
> **index 1:** 2. Ise 4 chahiye. Peeche sirf 3 dikha. Nahi mila.
>
> **index 2:** 4. Ise 2 chahiye. 2 peeche dikha tha? Kis index pe?
>
> **Dekha?** Har index pe ek hi sawaal: mujhe kitna chahiye, aur wo peeche kis index pe dikha.
> Aisa kaunsa DS jo "number" aur "uska index" dono rakhe aur turant bata de?
> Index 0 wale 3 ko khud bhi 3 hi chahiye tha: aaj wala number us DS me pehle daal diya, phir dhoondha, to kya milta?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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



████████████████████████████████

<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): VALID ANAGRAM, ek map me ++ aur -- ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: s pe ++, t pe --, sab 0 bache to anagram.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> valid anagram   s pe mp[it]++;   t pe mp[it]--;   if (it.second != 0) return false;
> ```


████████████████████████████████

### ▸ VALID ANAGRAM (LC-242)

**SAWAAL** Do string s aur t di hain. Kya t, s ka anagram hai, matlab dono me same akshar utni hi baar hain, bas kram alag ho sakta hai? true ya false lautao.

- **e.g.** `"anagram", "nagaram" -> true`
- **kyun:** dono me a=3, n=1, g=1, r=1, m=1
- **aur e.g.** `"rat", "car" -> false` · `"a", "ab" -> false`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye do string bana:
>
> ```
> index:  0  1  2
> s    :  a  b
> t    :  a  b  b
> ```
>
> **Sawaal:** kya t, s ka **ANAGRAM** hai: dono me wahi akshar, utni hi baar, bas kram alag ho sakta. true ya false.
> Jawab false hona chahiye: s me b ek baar, t me do baar.
>
> **Chal, saath chalte hain.** Pehle s ke akshar gin, phir t ka har akshar us ginti me se kaat:
>
> **s ke baad:** a 1, b 1.
>
> **t index 0:** a kata. a 0.
>
> **t index 1:** b kata. b 0.
>
> **t index 2:** b phir kata. b kitna hua, kis taraf gaya? Ant me sab 0 hona tha: sirf plus wale dhoondhte to ye pakda jaata?
>
> **Dekha?** Har akshar ka ek hi sawaal: s me kitni baar, t me kitni baar, barabar hua?
> Aisa kaunsa DS jo "akshar" aur "uski ginti" dono rakhe?
> Aur s me 2 akshar, t me 3: ginti shuru karne se pehle hi kya pata chal jaata?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `if (it.second > 0)` (minus wala chhoota)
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
                                            //   (lambai pehle jaanchi hai, isliye > 0 bhi kaafi; != 0 bhi sahi)
            return false;
    }
    return true;                            // sab ZERO -> anagram
}
```

**Milte-julte (mann ho to):** LC-383 Ransom Note · LC-1347 Minimum Number of Steps to Make Two Strings Anagram



████████████████████████████████

<br>


#### ── AKELA SAWAAL (koi parivaar nahi): GROUP ANAGRAMS, sorted string = chaabi ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har shabd ko sort karo, wahi map ki chaabi.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> group anagrams  string key = it;   sort(begin(key), end(key));   mp[key].push_back(it);
> ```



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
> **Arpan bhai, copy nikaal.** Ye words likh:
>
> ```
> index:  0    1    2    3
> words:  eat  tea  tan  ate
> ```
>
> **Sawaal:** jo words aapas me anagram hain (wahi akshar, utni hi baar, kram alag), unhe ek group me daal. Saare group lautao.
> Jawab hona chahiye: `[eat, tea, ate] [tan]`.
>
> **Chal, saath chalte hain.** Har word pe dekh, ye kis group ka hai:
>
> **index 0:** eat. Pehla word, apna group: [eat].
>
> **index 1:** tea. Akshar t, e, a: eat wale hi, bas kram alag. Same group: [eat, tea].
>
> **index 2:** tan. t, a, n: n naya. Naya group: [tan].
>
> **index 3:** ate. Ye eat wale group me jaayega. Par har group se ek-ek karke milaye bina ye turant kaise pata chale? eat, tea, ate teeno ko aisa kya bana sakte ho jo teeno ka EK jaisa dikhe, aur tan ka alag?
>
> **Dekha?** Har word pe ek hi sawaal: iski pehchaan kya, aur us pehchaan wala group pehle se hai?
> Aisa kaunsa DS jo "pehchaan" aur "us group ke words" dono rakhe?
> Pehchaan banate waqt word ko hi badal diya to group me kya jaayega, tea ya kuch aur?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> asli word hi sort kiya, `key = it` copy nahi li (group me "aet" gaya)
>
> </details>

<details><summary>Brute se KEY ka CACHE (dry run ke baad khol)</summary>

> [!IMPORTANT]
> brute = har jodi "anagram hai?" O(n² · k) -> har word ki KEY bana ke map me CACHE -> O(n · k log k)

</details>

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

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: MAP ME PARTNER PEHLE DHOONDHO, PHIR APNA DAALO  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Subarray Sum = K -> Longest Subarray Sum -> Count Divisible Pairs.**
> Teeno ka for loop lagbhag same: pehle map me partner dekho, phir apna daalo. Bas kahin `sum - k`, kahin lambai, kahin mod.
> Saancha (tera hi code):
> ```
> subarray k   mp[0] = 1;    sum += nums[i];   count += mp[sum - k];   mp[sum]++;
>
> longest      mp[0] = -1;   if (mp.count(sum - k)) ans = max(ans, i - mp[sum - k]);
>              if (!mp.count(sum)) mp[sum] = i;   <- upar wala, ginti ki jagah PEHLA index
>
> divisible    int rem = (((it % k) + k) % k);   count += mp[(k - rem) % k];   mp[rem]++;
>              <- subarray k jaisa, bas sum ki jagah rem, partner = (k - rem) % k, mp[0] pehle se nahi
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".


████████████████████████████████

### ▸ SUBARRAY SUM = K (LC-560)

**SAWAAL** Ek array aur ek number k diya hai. Kitne lagaatar subarray hain jinka jod theek k ke barabar ho, wo ginti lautao. Array me minus number bhi ho sakte hain.

- **e.g.** `[1,2,3], k=3 -> 2`
- **kyun:** [1,2] = 3 aur [3] = 3; baaki [1],[2],[2,3],[1,2,3] nahi
- **aur e.g.** `[1,1,1], k=2 -> 2` · `[1,-1,0], k=0 -> 3`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, k = 3:
>
> ```
> index:  0  1  2
> nums :  1  2  3
> ```
>
> **Sawaal:** lagaataar indexon ka subarray jiska jod k ho. Aise kitne subarray? Minus number bhi aa sakte, isliye SW nahi.
> Jawab 2 hona chahiye: `[1, 2]` (index 0-1) aur `[3]` (index 2).
>
> **Chal, saath chalte hain. Shuru se jod likhta ja:**
>
> **index 0:** jod 1. Abhi koi subarray k nahi bana.
>
> **index 1:** jod 1 + 2 = 3. Arre, 3 = k! Subarray `[1, 2]` mil gaya.
> Ye shuru se poora ka poora hai, yaani peeche kuch nahi chhoda: peeche ka jod **0** tha, tabhi poora 3 bana.
>
> **index 2:** jod 6. Ab `[3]` ka jod bhi k hai.
> Poore 6 me se peeche kitna chhodna pada ki 3 bache? Wo jod pehle kabhi aaya tha? Kis index pe?
>
> **Dekha?** Har index pe ek hi sawaal: abhi ke jod me se peeche ka kaunsa jod chhodein ki k bache, aur wo peeche kitni baar aaya.
> Count nikaalna hai, to aisa kaunsa DS jo "jod" aur "wo kitni baar aaya" dono rakh le?
> Index 1 wala **0** bhi us DS me kaise aayega, ye bhi soch.
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `mp[0] = 1` nahi daala (shuru wala tukda chhoota) · `mp[k - sum]` (two sum jaisa ulta)
>
> </details>

<details><summary>SUM - K KYUN CHALTA HAI (dry run ke baad khol)</summary>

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

</details>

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
> **Arpan bhai, copy nikaal.** Ye array bana, k = 3:
>
> ```
> index:  0   1  2   3
> nums :  1  -1  5  -2
> ```
>
> **Sawaal:** lagaatar indexon ka subarray jiska jod theek k ho, aur jo sabse LAMBA ho. Uski lambai lautao, na mile to 0.
> Jawab 4 hona chahiye: `[1, -1, 5, -2]` (index 0-3). `[5, -2]` (index 2-3) bhi 3 hai, par lambai sirf 2.
>
> **Chal, saath chalte hain. Shuru se jod likhta ja:**
>
> **index 0:** jod 1.
>
> **index 1:** jod 1 + (-1) = 0. Jod phir 0 ho gaya, jaisa shuru se pehle tha.
>
> **index 2:** jod 5. Abhi koi subarray k nahi bana.
>
> **index 3:** jod 3 = k! Shuru se yahan tak `[1, -1, 5, -2]`, lambai 4. Par `[5, -2]` bhi 3 hai, lambai 2.
> Dono me peeche ka jod **0** chhoda: ek me shuru se pehle wala 0, doosre me index 1 wala 0. Sabse lamba chahiye to kaunsa 0 yaad rakhna tha? Aur "shuru se pehle" wala 0 kis index pe maanoge ki lambai theek 4 aaye?
>
> **Dekha?** Har index pe wahi SUBARRAY SUM wala sawaal: abhi ke jod me se peeche ka kaunsa jod chhodein ki k bache. Bas ab ginti nahi, LAMBAI chahiye.
> To DS me jod ke saath aisa kya rakhoge jisse lambai nikle?
> Ek jod do baar aaye (index 1 wala 0) to pehla rakhoge ya baad wala? Aur lambai nikaalte waqt wo peeche wala index tukde me aata hai ya nahi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> har baar `mp[sum] = i` (baad wala index, tukda chhota) · lambai `i - mp[sum - k] + 1` (wo index tukde me nahi)
>
> </details>

<details><summary>FARAK (subarray sum = k se) (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **FARAK (subarray sum = k se):**
> start: mp[0] = 1 ki jagah mp[0] = -1   (index -1: shuru se i tak ka tukda, lambai = i + 1)

</details>

<details><summary>SUM - K KYUN CHALTA HAI (upar SUBARRAY SUM = K wali hi trick) (dry run ke baad khol)</summary>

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

</details>

**CODE**
```cpp
int longestSubarraySumK(vector<int> &nums, int k) { // prefix-sum + hashmap {prefixSum -> pehla index}
    unordered_map<int, int> mp;
    mp[0] = -1;                             // ★ index -1: shuru se hi jod k ho to lambai i - (-1) = i + 1
                                            //   e.g. [1,2,3], k=3: i=1 pe sum 3, sum-k = 0 -> mp[0] = -1 se lambai 1-(-1) = 2 ([1,2]); bina iske sirf [3] = 1
                                            //   e.g. (Arpan, 13-Dec redo) [1,-1,5,-2,3], k=3: i=3 pe sum 3, sum-k = 0. Tukda index 0 se 3 = [1,-1,5,-2], lambai 4.
                                            //        mp[0] = 0 rakha to 3 - 0 = 3 (galat). mp[0] = -1 to 3 - (-1) = 4 (sahi)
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

### ▸ COUNT DIVISIBLE PAIRS

**SAWAAL** Ek array aur ek number k diya hai. Kitne jode (i \< j) hain jinka jod k se poora kat jaaye, matlab (nums[i] + nums[j]) % k == 0. Wo ginti lautao.

- **e.g.** `[1,2,3,4,5], k=3 -> 4`
- **kyun:** 1+2=3, 1+5=6, 2+4=6, 4+5=9 -> chaaron 3 se divide; baaki pair nahi
- **aur e.g.** `[2,2,1,7,5,3], k=4 -> 5` · `[5,5,5], k=5 -> 3`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SUBARRAY SUM = K ka bhai.
- Subarray sum K me har index pe map se partner ki ginti jodi (`count += mp[...]`), phir apna daala (`mp[...]++`). Yahan jod k se katna chahiye: map me kya rakhoge, partner kaise pehchanoge?
- copy pe [2,2,1,7,5,3], k = 4 chala: har number pe map me kya rakha aur kitne jode bane, likh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana, k = 3:
>
> ```
> index:  0  1  2  3  4
> nums :  1  2  3  4  5
> ```
>
> **Sawaal:** kitni jodi (i < j, pehla left wala) aisi hain jinka JOD k se poora kat jaaye (bachta 0). Jodi gino, number nahi.
> Jawab 4 hona chahiye: 1 + 2, 1 + 5, 2 + 4, 4 + 5 (index 0-1, 0-4, 1-3, 3-4).
>
> **MATHS (pattern nahi, pehle se pata):** C++ me minus ka `%` minus aata: `-1 % 3 = -1`. Fix: `(x % k + k) % k` -> `(-1 + 3) % 3 = 2`.
> Aur remainder 0 ka partner bhi 0 hi: `(k - rem) % k` -> `(3 - 0) % 3 = 0`.
>
> **Chal, saath chalte hain.** Har index pe dekh, peeche ke kaun-kaun is number ke saath milke k se kat-te hain:
>
> **index 0:** 1. Peeche koi nahi.
>
> **index 1:** 2. 1 + 2 = 3, kat gaya. Pehli jodi, count 1.
>
> **index 2:** 3. 3 + 1 = 4, 3 + 2 = 5, koi nahi kata. 3 ko aisa partner chahiye jo khud bhi 3 se poora kat-ta ho.
>
> **index 3:** 4. 4 + 2 = 6 kata; 4 + 1 aur 4 + 3 nahi. count 2.
>
> **index 4:** 5. 5 + 1 = 6 aur 5 + 4 = 9, dono kate. count 4.
> 1 aur 4 alag number hain, par dono 5 ke partner bane. Dono ko 3 se bhaag de: kya SAME bachta hai? Aur 5 ka bachta kitna tha?
>
> **Dekha?** Har index pe ek hi sawaal: peeche aise kitne number aaye jo isse milke k se kat jaayein. Partner ek number nahi, bahut saare, par sab me ek cheez same.
> Aisa kaunsa DS jo "wo same cheez" aur "wo kitni baar aayi" dono rakhe?
> Index 2 wale 3 (jo khud kat jaata) ka partner DS ki kis jagah dhoondhoge? Aur minus number (MATHS line) kis jagah jaayega?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `rem = it % k` (minus pe minus key) · partner `k - rem` (rem 0 pe k) · `int count` (n²/2 jode, overflow)
>
> `[3,6]` pe dono ka rem 0, par map me 0 ki entry bani hi nahi thi. Rem 0 ka partner bhi 0. Aur pairs me `mp[0]` pehle se mat bharo (wo subarray sum wala hai).
>
> </details>

<details><summary>Brute se hashmap CACHE, A[i] kyun (dry run ke baad khol)</summary>

> [!IMPORTANT]
> pairs (i<j): (A[i]+A[j])%k==0. brute O(n²) -> "partner pehle aaya?" ko hashmap me CACHE -> O(n)
> A[i] KYUN, prefix NAHI: pair = 2 ALAG element (contiguous range nahi) -> har element ka apna rem

</details>

<details><summary>SAAR (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **★ k-rem ka INTUITION (ek element se, concrete):**
> maan it=1, k=3.   pehle remainder: 1%3 = 1.
> chahiye: (1 + partner) % 3 == 0.   to partner ka remainder = 3 - 1 = 2.
> ab MAP me dekho: koi element pehle aaya jiska remainder 2 tha?
> mp[2] jitna -> utne pair bane (har aisa element 1 ke saath jodi banata).
> yehi hai partner = (k - rem) = 3 - 1 = 2.

</details>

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
        count += mp[(k - rem) % k];         // ★ partner rem: it=1,k=3 -> 1+? = 3 -> 2. rem=0 -> 3%3 = 0
                                            //   isliye (k-rem)%k. mp[2] jitne = utne pair
        mp[rem]++;                          // lookup PEHLE, insert BAAD: khud-se-pair na gine
    }
    return count;                           // [1,2,3,4,5],k=3 -> 4 (it=5 pe mp[1]=2 -> ek saath 2 pair)
}
```

**Milte-julte (mann ho to):** LC-1010 Pairs of Songs With Total Durations Divisible by 60 · LC-1497 Check If Array Pairs Are Divisible by k



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: MAP ME PARTNER PEHLE DHOONDHO, PHIR APNA DAALO  ────────────</b></p>

<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): LONGEST CONSECUTIVE, sirf chain ke SHURU se gino ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: set me daalo, sirf wahi number chain shuru kare jiska num - 1 set me nahi.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> consecutive   if (!st.count(num - 1)) { while (st.count(currNum + 1)) { currNum++;   count++; } }
> ```


████████████████████████████████

### ▸ LONGEST CONSECUTIVE SEQ (LC-128)

**SAWAAL** Ek bina sort kiya hua array diya hai. Usme lagaatar numbers ki sabse lambi chain kitni lambi hai (jaise 1, 2, 3, 4), wo lautao. Sort nahi karna, O(n) me karna hai.

- **e.g.** `[100,4,200,1,3,2] -> 4`
- **kyun:** 1,2,3,4 sab maujood = chain 4; 100 aur 200 akele
- **aur e.g.** `[0,3,7,2,5,8,4,6,0,1] -> 9` · `[] -> 0` · `[1,0,1,2] -> 3`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana:
>
> ```
> index:  0  1  2  3
> nums :  1  0  1  2
> ```
>
> **Sawaal:** **CHAIN** = lagaatar numbers (x, x+1, x+2, ...), array me kahin bhi pade hon, kram se fark nahi. Sabse lambi chain kitni lambi? Sort nahi karna.
> Jawab 3 hona chahiye: 0, 1, 2.
>
> **Chal, saath chalte hain.** Har index ke number se chain gin: aage wala number hai? uske aage?
>
> **index 0:** 1. 2 hai, 3 nahi. Chain 1, 2 = 2. Par 0 bhi to hai, asli chain 1 se shuru nahi hoti.
>
> **index 1:** 0. 1 hai, 2 hai, 3 nahi. Chain 0, 1, 2 = 3.
>
> **index 2:** 1 phir aaya. Phir se 1, 2 gina. Ye kaam to pehle ho chuka.
>
> **index 3:** 2. 3 nahi. Chain 1.
> 1 aur 2 se ginna bekaar tha, sirf 0 se kaam ka. 0 me aisa kya alag hai jo 1 aur 2 me nahi?
>
> **Dekha?** Har number pe ek hi sawaal: ye chain ka SHURU hai ya beech ka, aur "x hai?" turant kaise pata chale.
> Aisa kaunsa DS jo "hai ya nahi" turant bataye, aur 1 jaisa dohraaya number ek hi baar rakhe?
> Phir ghoomoge kis pe: nums pe ya us DS pe? Index 2 wala 1 yaad kar.
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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

<br>


#### ── AKELA SAWAAL (koi parivaar nahi): MAJORITY, candidate aur count ki kaat ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: same mila to count++, alag mila to count--, 0 hua to naya candidate.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> majority      if (candidate == nums[i]) count++;
>               else { count--;   if (count == 0) { candidate = nums[i];   count = 1; } }
> ```



████████████████████████████████

### ▸ MAJORITY ELEMENT (LC-169, >n/2)

**SAWAAL** Ek array me ek number aadhe se zyada baar (n/2 se zyada) aata hai, aur aisa number hamesha hota hai. Wo number lautao.

- **e.g.** `[2,2,1,1,1,2,2] -> 2`
- **kyun:** n = 7, 2 aaya 4 baar > 7/2 = 3
- **aur e.g.** `[3,2,3] -> 3` · `[1] -> 1`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana (n = 5):
>
> ```
> index:  0  1  2  3  4
> nums :  1  1  2  2  2
> ```
>
> **Sawaal:** **MAJORITY** = wo number jo aadhe se ZYADA baar aaye (n/2 se zyada). Hamesha ek hota hai, wahi lautao. Map se ho jaata, par yahan O(1) jagah me karna hai.
> Jawab 2 hona chahiye: 2 teen baar aaya, 3 > 5/2.
>
> **Chal, saath chalte hain.** Ek candidate pakad aur uske vote gin: same number aaya to vote +1, alag aaya to ek vote kata:
>
> **index 0:** 1. Candidate 1, vote 1.
>
> **index 1:** 1. Same, vote 2.
>
> **index 2:** 2. Alag, ek vote kata. Vote 1.
>
> **index 3:** 2. Alag, phir kata. Vote 0. Candidate 1 ke paas ab koi vote nahi.
>
> **index 4:** 2. Aise hi kaat-te raho to vote -1, aur candidate ab bhi 1. Par majority to 2 hai! Vote 0 hua tha, tab kya karna tha?
>
> **Dekha?** Har index pe ek hi sawaal: ye candidate ke saath hai ya khilaaf, aur candidate ke vote bache ya khatam.
> Map nahi, to kitne variable kaafi hain?
> Vote 0 pe purane candidate ka kya karoge, aur agla candidate kaun?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `count == 0` pe reset nahi (count minus me, candidate atka)
>
> </details>

<details><summary>Map wala seedha tareeka (dry run ke baad khol)</summary>

> [!IMPORTANT]
> map se: mp[x]++, count > n/2 wala return -> O(n) time, O(n) space (seedha)

</details>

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

<br>


#### ── AKELA SAWAAL (koi parivaar nahi): DISAPPEARED, value ke ghar pe minus ka nishaan ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har value ke index (value - 1) pe minus laga do, jo index plus bacha wahi gayab number.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Saancha (tera hi code):
> ```
> disappeared   int index = abs(nums[i]) - 1;   if (nums[index] > 0) nums[index] = -nums[index];
>               if (nums[i] > 0) ans.push_back(i + 1);
> ```



████████████████████████████████

### ▸ FIND DISAPPEARED NUMBERS (LC-448)

**SAWAAL** n size ka array hai, har value 1 se n ke beech hai aur kuch number dohraye gaye hain. 1 se n tak ke jo number array me nahi hain, wo sab lautao. Extra jagah O(1) honi chahiye.

- **e.g.** `[4,3,2,7,8,2,3,1] -> [5,6]`
- **kyun:** n = 8, maujood 1,2,3,4,7,8; 5 aur 6 kahin nahi
- **aur e.g.** `[1,1] -> [2]` · `[1,2,3] -> []`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye array bana (n = 3, har value 1 se 3 ke beech):
>
> ```
> index:  0  1  2
> nums :  2  1  2
> ```
>
> **Sawaal:** 1 se n tak ke jo number array me KAHIN nahi aaye, wo sab lautao. Extra map nahi le sakte (O(1) jagah).
> Jawab `[3]` hona chahiye: 1 aur 2 hain, 3 kahin nahi.
>
> **Chal, saath chalte hain.** Map nahi hai, par dekh: index 0, 1, 2 hain aur value 1, 2, 3. Har value ke liye array me apna ek index hai (value 1 -> index 0, value 2 -> index 1, value 3 -> index 2).
>
> **index 0:** value 2. Iska apna index 1. Wahan likhna hai "2 aaya tha". Par index 1 pe to 1 baitha hai, wo bhi abhi padhna hai. Number mitaye bina wahan nishaan kaise lagaoge?
>
> **index 1:** yahan wahi number hai jis pe abhi nishaan laga. Seedha padha to value sahi aayegi? Asli value kaise nikaaloge?
>
> **index 2:** value 2 phir aaya. Index 1 pe nishaan pehle se laga hai. Dobara lagaya to nishaan bacha rahega?
>
> **Ant me:** jis index pe nishaan nahi laga (index 2), uski value (index + 1 = 3) kabhi aayi hi nahi.
>
> **Dekha?** Har index pe ek hi sawaal: is value ka apna index kaunsa, aur wahan "aaya tha" ka nishaan kaise lagaun ki number na mite.
> Alag DS nahi, array khud hi DS hai. Nishaan aisa kaunsa ho ki index 1 pe padhte waqt asli value bhi mil jaaye, aur index 2 pe dobara aane se nishaan na bigde?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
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



████████████████████████████████

<br>


#### ── AKELA SAWAAL (koi parivaar nahi): ENCODE / DECODE, har string ke aage "lambai#" ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: aage lambai likh do, phir decode me seedha utne akshar utha lo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe Hello World chala le, pata lag jaayega.
> Saancha (tera hi code):
> ```
> encode/decode encoded += to_string(it.size());   encoded += '#';   encoded += it;
>               while (s[i] != '#') { len = len * 10 + (s[i] - '0');   i++; }   i++;   s.substr(i, len);   i += len;
> ```



████████████████████████████████

### ▸ ENCODE AND DECODE STRINGS (LC-271)

**SAWAAL** Strings ki ek list di hai. Do function likhne hain: `encode` sabko jod ke EK string banaye (taar pe bhejne ke liye), aur `decode` us ek string se wahi list wapas banaye, bilkul waisi. Strings me koi bhi akshar ho sakta hai: `#`, `,`, number, space, khaali string bhi.

- **e.g.** `["Hello","World"] -> encode -> ek string -> decode -> ["Hello","World"]`
- **kyun:** jodte waqt aisa nishaan chahiye jisse wapas todte waqt pata chale kahan ek string khatam, kahan agli shuru
- **aur e.g.** `["a#b","#","##"]` · `["",""]` · `[]` · `["12#ab","3"]` (sab wapas waise hi)

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja, copy pe likh.** Ye list:
>
> ```
> ["Hello", "World"]
> ```
>
> **Aankh se dekh:** "HelloWorld" jod diya to todega kaise? "Hel" + "loWorld" bhi to ho sakta.
> Beech me koi nishaan (jaise `#`) daal diya, par string ke andar hi `#` ho (`"a#b"`) to?
>
> **Code ki tarah chal:**
> - Har string ke aage kuch aisa likh jo string ke andar dekhe bina bata de ki kitne akshar uthane hain.
> - `"Hello"` ke aage kya likhega? `"World"` ke aage? Poori encoded string copy pe likh, index ke saath.
> - Ab decode: index 0 se padhna shuru kar. Kab tak padhega, kitne akshar uthayega, phir kahan koodega?
>
> **Pattern aaya?** Haan -> seedha code. Nahi -> ye do sawaal copy pe:
> - Lambai 55 ho to encoded me "55" do akshar hain. Ek-ek digit padh ke number kaise banega?
> - `"a#b"` ke andar wala `#` tujhe kabhi rokta kyun nahi?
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
> andar '#': "a#b" -> "3#a#b"; '#' sirf lambai ke baad dhoondha, phir seedha 3 akshar utha liye
> ```
>
> </details>

**CODE**
```cpp
string encode(vector<string> &strs) {
    string encoded;
    for (auto &it : strs) {
        encoded += to_string(it.size());    // lambai pehle: "5"
        encoded += '#';                     // lambai khatam ka nishaan
        encoded += it;                      // phir asli string: "Hello"  =>  "5#Hello"
    }
    return encoded;
}

vector<string> decode(string s) {
    vector<string> ans;
    int i = 0;
    while (i < s.size()) {
        int len = 0;
        while (s[i] != '#') {               // '#' tak saare digit = lambai
            len = len * 10 + (s[i] - '0');  // ★ "55": 5, phir 5*10 + 5 = 55 (ek-ek digit jod ke)
            i++;
        }
        i++;                                // '#' ko chhodo, ab asli string shuru
        string temp = s.substr(i, len);     // ★ seedha len akshar utha lo; andar '#' ho to bhi koi farak nahi
        ans.push_back(temp);                //   e.g. "3#a#b": len 3 -> "a#b", andar wala '#' kabhi dekha hi nahi
        i += len;                           // agli string ki lambai pe koodo
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-443 String Compression



████████████████████████████████

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: PER-KEY STREAK  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Server Error Streak -> CSV Marks Total -> Shift Minutes.**
> Saancha (tera hi code):
> ```
> streak   ss >> server >> code >> msg;   mp[server]++;   mp[server] = 0;
>
> csv      getline(ss, name, ',');   int t = stoi(marks);   mp[name] += t;
>
> shift    getline(ss1, HH1, ':');   int mins1 = stoi(HH1) * 60 + stoi(MM1);
>          return (mins2 - mins1 + 1440) % 1440;
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ SERVER ERROR STREAK  (03/11)

**SAWAAL** Logs ki lines di hain, har line "\<server> \<code> \<msg>". Kisi server ke lagaatar 3 "error" aayein to ek alert gino aur us server ki ginti 0 kar do. Beech me "success" aaya to us server ki ginti 0. Kul kitne alert hue, wo lautao.

- **e.g.** `["s1 500 error","s2 200 success","s1 500 error","s3 500 error","s1 500 error"] -> 1`
- **kyun:** s1 ke 3 error (s2, s3 beech me aaye par s1 ki ginti nahi todte) -> 1 alert; s3 ka sirf 1 error
- **aur e.g.** `["a 500 error","a 500 error","a 200 success","a 500 error","a 500 error","a 500 error"] -> 1` · `["x 500 error"] (6 baar) -> 2`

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
> **Arpan bhai, copy nikaal.** Ye lines ek ke neeche ek likh:
>
> ```
> line 0:  a 500 error
> line 1:  b 500 error
> line 2:  a 500 error
> line 3:  a 500 error
> ```
>
> **Sawaal:** kisi server ke **LAGAATAAR** 3 error = ek alert (phir us server ki ginti nayi). Beech me us server ka success aaya to silsila toota. Doosre server ki lines beech me aayein to is server ka silsila nahi tootta. Kul alert gino.
> Jawab 1 hona chahiye: line 0, 2, 3 = a ke 3 lagaatar error.
>
> **Chal, saath chalte hain.** Har line ko space pe 3 tukde me tod (server, code, msg), aur gin kis server ke kitne lagaatar error:
>
> **line 0:** a ka error. a: 1.
>
> **line 1:** b ka error. b: 1. b ki line a ko nahi todti, a ab bhi 1.
>
> **line 2:** a ka error. a: 2.
>
> **line 3:** a ka error. a: 3 -> alert! Kul 1.
> Ab a ka ek aur error aaye to kya wo bhi alert? a ki ginti ab kitni honi chahiye?
>
> **Dekha?** Har line pe ek hi sawaal: KIS server ke lagaatar kitne error chal rahe. Ek hi ginti nahi chalegi, b beech me aa gaya.
> Aisa kaunsa DS jo "server" aur "uski lagaatar ginti" dono rakhe?
> Aur beech me a ka success aata (ginti 2 pe) to ginti ek kam karoge ya kuch aur? Line 3 ke alert ke baad ginti ka kya?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> success pe `mp[server]--` (lagaataar toota, ghata nahi) · alert ke baad ginti chhodi, `mp[server] = 0` nahi (4th error bhi alert)
>
> </details>

<details><summary>Pench: KISKA lagaataar (dry run ke baad khol)</summary>

> [!IMPORTANT]
> pench: beech me DOOSRE server ki lines aati -> ek window nahi, "KISKA lagaataar" = key = server   (00_SHURUAAT/01_SHURU me NAAM-SE-CONFUSE E)

</details>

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
> **Arpan bhai, copy nikaal.** Ye lines likh (naam, subject, marks, comma se alag):
>
> ```
> line 0:  zoya,eng,20
> line 1:  amit,eng,30
> line 2:  zoya,sci,5
> ```
>
> **Sawaal:** har student ke saare subject ke marks jod ke kul nikaal, aur naam ALPHABET kram me lautao.
> Jawab hona chahiye: amit 30, zoya 25.
>
> **Chal, saath chalte hain.** Har line ko comma pe 3 tukde me tod, aur naam ka kul jodta ja:
>
> **line 0:** zoya, eng, "20". "20" abhi string hai, number banana padega. zoya 20.
>
> **line 1:** amit, eng, 30. amit 30.
>
> **line 2:** zoya phir aaya: 20 + 5 = 25.
> Ant me alphabet kram chahiye: amit pehle, zoya baad. Par aaye the zoya pehle. Ye kram khud kaun lagayega?
>
> **Dekha?** Har line pe ek hi sawaal: ye kiske marks, aur uska ab tak ka kul.
> Aisa kaunsa DS jo "naam" aur "kul" dono rakhe, aur naam khud alphabet kram me rakhe?
> Aur line todte waqt `ss >> name` kis cheez pe rukta, is line me wo hai bhi?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `ss >> name` (space pe todta, comma pe nahi)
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

<details><summary>SAAR (dry run ke baad khol)</summary>

```
dono time ko MINUTE me badlo, phir ghatao. ghante aur minute alag ghatao to MM ka udhaar lena padta, ulajh jaata.
```

</details>

<details><summary>KYUN 1440 (dry run ke baad khol)</summary>

```
KYUN 1440: din me 24 * 60 = 1440 minute.
  minus aaya:   75 - 1350 = -1275 -> +1440 = 165                  (raat 12 paar)
  minus nahi:   1050 - 540 = 510 -> +1440 = 1950 -> %1440 = 510   (% se extra din wapas hata)
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar CSV MARKS ka bhai.
- CSV me line ko comma pe toda. Yahan "HH:MM" kis pe todoge, aur tukdon ka kya karoge ki ghatana aasaan ho?
- copy pe "22:00", "02:00" chala: ghadi pe gin ke kitne minute, aur seedha ghatane pe kya aata?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye do time likh (24 ghante ki ghadi):
>
> ```
> start:  22:30
> end  :  01:15
> ```
>
> **Sawaal:** shift start se end tak kitne minute ki? Shift raat 12 ke paar bhi ja sakti hai.
> Jawab 165 hona chahiye: 22:30 se 24:00 = 90, 00:00 se 01:15 = 75.
>
> **MATHS (pattern nahi, pehle se pata):** "HH:MM" -> minute = HH * 60 + MM ("02:10" -> 130). Din me 24 * 60 = 1440 minute.
>
> **Chal, saath chalte hain.** Dono time ko ':' pe tod, minute bana, phir ghata:
>
> **start:** 22 aur 30 -> 22 * 60 + 30 = 1350.
>
> **end:** 01 aur 15 -> 75.
>
> **end - start:** 75 - 1350 = -1275. Minus! Ghadi pe gin ke 165 aata. -1275 aur 165 me farak kitna, wo number kahan dekha?
>
> **Dekha?** Har shift pe ek hi sawaal: dono ka minute farak, aur raat 12 paar hui to ek din ka hisaab.
> Jo minus ko theek kare, wahi `"10:00"`, `"10:00"` pe jod ke dekh: 0 aana chahiye, kya aaya? Ek hi line me dono case (raat paar aur seedha din) kaise sambhaloge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> seedha `mins2 - mins1` (raat 12 paar minus) · sirf `+1440` (seedhe case me extra din)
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
}
```

<details><summary>ULTA: minute -> wapas "HH:MM" (grill 10-Nov, library me naya) (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **Twist:** time ko `m` minute aage / peeche karo (`m` minus bhi). Upar wali `+1440 %1440` hi, bas end me minute ko wapas ghadi banao: ghante = `total / 60`, minute = `total % 60`.

```cpp
total = (total + m + 1440) % 1440;     // minus aur 24 ghante ke paar, dono theek
int H = total / 60, M = total % 60;    // minute -> wapas ghadi
string ans = (H < 10 ? "0" : "") + to_string(H) + ":" + (M < 10 ? "0" : "") + to_string(M);   // 0 aage: "00:15"

// "00:10", m = -20 :  (10 - 20 + 1440) % 1440 = 1430 -> 1430/60 = 23, 1430%60 = 50 -> "23:50"
// "23:45", m = +30 :  (1425 + 30 + 1440) % 1440 = 15 -> 15/60 = 0, 15%60 = 15     -> "00:15"
```

</details>

**Milte-julte (mann ho to):** LC-539 Minimum Time Difference · LC-2224 Minimum Number of Operations to Convert Time



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: PER-KEY STREAK  ────────────</b></p>
