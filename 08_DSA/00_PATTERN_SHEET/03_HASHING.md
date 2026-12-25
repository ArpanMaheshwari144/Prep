# PATTERN 3: HASHING

Jo pehle dekha use map / set me rakh lo, taaki "ye pehle aaya tha?" ek hi baar me pata chale, peeche dobara na ghoomna pade.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| do number jinka jod target, unka index | map: number -> index | Two Sum |
| kitni jodi jinka jod k se kate | map: rem -> ginti | Pairs Divisible by K |
| dono me character ki ginti same? | map: character -> ginti, ++ aur -- | Valid Anagram |
| ek jaise ko ek group me | map: sorted shabd -> list | Group Anagrams |
| dono taraf pakka rishta (ek ka ek hi) | DO map: a -> b aur b -> a | Isomorphic, Word Pattern |
| lagaatar number ki chain, array me kahin bhi pade hon | set, chain sirf SHURU wale se | Longest Consecutive |
| aadhe se zyada baar aane wala | map nahi: candidate + count | Majority Element |
| 1 se n ke number, kaun gayab, extra jagah nahi | array hi map: index = number - 1 | Numbers Disappeared |
| list ko ek string, wapas wahi list | aage "length#" | Encode / Decode |
| har naam ka alag hisaab (log, CSV) | map: naam -> ginti / jod | Server Error, CSV Marks |

**Kab NAHI:** lagaatar TUKDE ka jod maanga ho to prefix sum + map (04). Left se right BADHTA order maanga ho (LIS) to 17 DP: set order nahi dekhta, bas "num + 1 hai ya nahi".

---

## 1. TWO SUM (LC-1)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (sorted nahi) + target · **SHART:** do number ka jod = target, ek hi index do baar nahi · **LAUTANA:** dono ke index (na mile to -1, -1)

```
Input:  nums = [2,7,11,15], target = 9
Output: [0,1]
```

**Pehchaan:** "jodi" + index chahiye. Har number pe ek hi sawaal: mera saathi `target - main` pehle aa chuka?
Sort + two pointer nahi: sort karte hi asli index kho jaate.

**TEMPLATE** (yahi chaal aage Pairs Divisible me: pehle dhoondho, phir apna daalo)

```
unordered_map<int, int> mp;                  number -> uska index

for (int i = 0; i < nums.size(); i++)
    if (mp.find(target - nums[i]) != mp.end())       i = 1:  9 - 7 = 2, map me hai
        return {mp[target - nums[i]], i};
    mp[nums[i]] = i;                         jaanch ke BAAD daalo.  Pehle daala to [3,2,4], target 6 me
                                             3 khud se hi jodi bana leta: [0,0] aata, sahi [1,2]
return {-1, -1};
```

[CODE](../03_HASHING/01_two_sum.cpp)

---

## 2. COUNT PAIRS DIVISIBLE BY K

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi) + k · **SHART:** koi bhi 2 number (i < j), jod k se poora kate · **LAUTANA:** kitni jodi

```
Input:  nums = [1,2,3,4,5], k = 3
Output: 4        (1+2, 1+5, 2+4, 4+5)
```

**Pehchaan:** "kitni jodi" + "k se kate" = Two Sum wali chaal, bas number ki jagah uska rem, aur index ki jagah ginti.
Prefix sum nahi: wo lagaatar TUKDE ke liye hai. Yahan jodi = koi bhi 2 alag number.

**TEMPLATE**

```diff
  unordered_map<int, int> mp;                  rem -> kitne aaye.   Khaali se shuru: Subarray Sum K wala
                                               mp[0] = 1 yahan NAHI, jodi me do ASLI number chahiye.
                                               Likh diya to [3], k = 3 pe 1 jodi aati, sahi 0
  long long count = 0;                         jode bahut ban sakte hain, int me nahi samaate

  for (auto &it : nums)
      int rem = (it % k + k) % k;              + k: C++ me minus ka % minus aata (-1 % 3 = -1)
-     count += mp[(k - rem) % k];
      mp[rem]++;                               dhoondhne ke BAAD, warna number khud se jodi bana leta
  return count;
```

**Ye laal kyun:** saathi ka rem `k - rem` hai (rem 1 ko rem 2 chahiye, 1 + 2 = 3). Par rem 0 pe `k - 0 = k`, aur k naam ki key kabhi banti hi nahi. Bahar wala `% k` use 0 bana deta hai: rem 0 ka saathi rem 0.

```
nums = 3 6,  k = 3            dono ka rem 0

6 aaya, rem 0       mp[k - rem]        =  mp[3]  =  0       3 to mp[0] me baitha tha.   0 jodi, galat
                    mp[(k - rem) % k]  =  mp[0]  =  1       1 jodi, sahi

upar wale example me 5 aaya:  rem 2, saathi rem 1.  rem 1 wale do hain (1 aur 4), ek saath 2 jodi.
```

[CODE](../03_HASHING/09_count_divisible_pairs.cpp)

---

## 3. VALID ANAGRAM (LC-242)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** do string s, t · **SHART:** t, s ka anagram: dono me wahi character utni hi baar, bas order alag · **LAUTANA:** haan / na

```
Input:  s = "rat", t = "car"
Output: false
```

**Pehchaan:** "ginti same hai?" = ek map, s pe ++, t pe --. Sab 0 bache to anagram.

**TEMPLATE**

```
if (s.size() != t.size()) return false;

unordered_map<char, int> mp;
for (auto &it : s) mp[it]++;                 r 1,  a 1,  t 1
for (auto &it : t) mp[it]--;                 r 0,  a 0,  t 1,  c -1

for (auto &it : mp)
    if (it.second != 0) return false;        != 0: zyada wala plus me bachta (t 1), kam wala minus me (c -1).
                                             "> 1" likha to dono nikal jaate: true aata, sahi false
return true;
```

[CODE](../03_HASHING/02_valid_anagram.cpp)

---

## 4. GROUP ANAGRAMS (LC-49)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** strings ka array · **SHART:** jo aapas me anagram hain wo ek group me · **LAUTANA:** saare group ki LIST

```
Input:  strs = ["eat","tea","tan","ate","nat","bat"]
Output: [eat,tea,ate] [tan,nat] [bat]
```

**Pehchaan:** "ek jaise ko ek group me". Har jodi ko Valid Anagram se milaya to bahut compare.
Anagram ko sort karo to sab EK hi shabd ban jaate hain (eat, tea, ate -> "aet"). Wahi map ki key.

**TEMPLATE**

```
unordered_map<string, vector<string>> mp;    sorted shabd -> us group ke asli shabd

for (auto &it : strs)
    string key = it;                         copy lo.  Asli ko sort kiya to group me "aet" jaata, "tea" nahi
    sort(begin(key), end(key));
    mp[key].push_back(it);

vector<vector<string>> ans;
for (auto &it : mp)
    ans.push_back(it.second);
return ans;
```

[CODE](../03_HASHING/03_group_anagrams.cpp)

---

## 5. ISOMORPHIC STRINGS (LC-205)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** barabar length ki s, t · **SHART:** s ke character badal ke t bane, ek character hamesha wahi bane, do alag character ek hi na banein · **LAUTANA:** haan / na

```
Input:  s = "paper", t = "title"
Output: true        (p -> t, a -> i, e -> l, r -> e)
```

**Pehchaan:** "ek ka ek hi, dono taraf" = DO map. `mp1` = s -> t, `mp2` = t -> s.

**TEMPLATE** (yahi aage Word Pattern me copy hoga)

```
unordered_map<char, char> mp1;               s -> t
unordered_map<char, char> mp2;               t -> s

for (int i = 0; i < s.size(); i++)
    if ((mp1.count(s[i]) == 1 && mp1[s[i]] != t[i]) ||
        (mp2.count(t[i]) == 1 && mp2[t[i]] != s[i]))
        return false;                        count() pehle: seedha mp1[x] padha to khaali key ban jaati.
                                             || : EK taraf bhi clash = galat
    else
        mp1[s[i]] = t[i];                    jaanch ke BAAD likho (neeche dekh)
        mp2[t[i]] = s[i];

return true;
```

**Do map kyun, aur likhna jaanch ke baad kyun**

```
s = "ab", t = "aa"      sirf mp1:   a -> a,  b -> a       koi clash nahi dikha, true aata
                        mp2:        a -> a,  phir a -> b ?    clash, false.    Sahi false

s = "foo", t = "bar"    i = 2:  mp1[o] = a hai, par ab r aaya     clash, false.    Sahi false
                        pehle likh dete to mp1[o] = r ho jaata, purana a mit gaya, clash chhup gaya, true aata
```

[CODE](../03_HASHING/06_isomorphic_strings.cpp)

---

## 6. WORD PATTERN (LC-290)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** pattern (character) + s (space se alag word) · **SHART:** har character hamesha ek hi word se juda, har word ek hi character se · **LAUTANA:** haan / na

```
Input:  pattern = "abba", s = "dog cat cat dog"
Output: true        (a = dog, b = cat)
```

**Pehchaan:** Isomorphic hi hai, bas character <-> character ki jagah character <-> WORD.

**Upar ISOMORPHIC copy kar, bas `t[i]` ki jagah word:**

```diff
  unordered_map<char, string> mp1;             pattern ka character -> word
  unordered_map<string, char> mp2;             word -> character
  stringstream ss(s);
  string word;
  int i = 0, j = 0;                            i = pattern ka index,  j = kitne word aaye

  while (ss >> word)                           >> space pe todta hai
      if (i < pattern.size())                  word zyada hon to pattern[i] array ke bahar na padhe
          Isomorphic wali jaanch:  s[i] ki jagah pattern[i],  t[i] ki jagah word
          i++;
      j++;                                     if ke BAHAR: zyada wale word bhi gino

- return pattern.size() == j;
```

**Ye laal kyun:** Isomorphic me dono ki length barabar di thi, isliye ant me seedha `return true` tha. Yahan character aur word ki ginti alag ho sakti hai, loop bina clash ke nikal jaata hai.

```
pattern = "a",     s = "dog cat"       a -> dog bana, cat ke liye character bacha hi nahi.  Clash koi nahi
                                       return true likha to true.   j = 2, pattern.size() = 1:  false, sahi

pattern = "abba",  s = "dog cat"       j = 2, pattern.size() = 4:  false, sahi
```

[CODE](../03_HASHING/07_word_pattern.cpp)

---

## 7. LONGEST CONSECUTIVE SEQUENCE (LC-128)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number, sorted nahi · **SHART:** lagaatar number (1, 2, 3, 4), array me kahin bhi pade hon, sort nahi karna, O(n) · **LAUTANA:** sabse lambi chain ki length, khaali pe 0

```
Input:  nums = [100,4,200,1,3,2]
Output: 4        (1, 2, 3, 4)
```

**Pehchaan:** "lagaatar number", array me jagah se matlab nahi = set. Har number se chain ginoge to wahi chain baar-baar.
Chain sirf uske SHURU wale se gino: jiska `num - 1` set me nahi.

**TEMPLATE**

```
int ans = INT_MIN;
unordered_set<int> st;                       saare nums isme
for (auto &it : nums) st.insert(it);

for (int num : st)                           set pe, nums pe nahi: [1,1,1,2,3] me wahi chain 3 baar ginte
    if (!st.count(num - 1))                  num - 1 hai to ye beech ka hai, chhodo
        int currNum = num;
        int count = 1;                       if ke ANDAR: har naye shuru pe wapas 1
        while (st.count(currNum + 1))
            currNum++;
            count++;
        ans = max(ans, count);

return ans == INT_MIN ? 0 : ans;             khaali array pe 0
```

```
set = {100, 4, 200, 1, 3, 2}

100    99 nahi     shuru     101 nahi          count 1
4      3 hai       beech ka, chhodo
200    199 nahi    shuru     201 nahi          count 1
1      0 nahi      shuru     2, 3, 4 mile      count 4
3, 2   beech ke, chhodo
```

[CODE](../03_HASHING/05_longest_consecutive.cpp)

---

## 8. MAJORITY ELEMENT (LC-169)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n number · **SHART:** jo aadhe se zyada baar aaye (n / 2 se zyada), aisa number hamesha hai · **LAUTANA:** wo number

```
Input:  nums = [2,2,1,1,1,2,2]
Output: 2
```

**Pehchaan:** "aadhe se zyada". Map se ginti ho jaati, par map bhi nahi chahiye:
do ALAG number ek doosre ko kaat do. Majority aadhe se zyada hai, baaki sab milke bhi use poora nahi kaat sakte.

**TEMPLATE**

```diff
  int count = 1;
  int candidate = nums[0];

  for (int i = 1; i < nums.size(); i++)
      if (candidate == nums[i])
          count++;
      else if (candidate != nums[i])
          count--;                             alag mila, ek-ek kat gaye
          if (count == 0)                      candidate poora kat gaya, ab ye naya candidate
              candidate = nums[i];
-             count = 1;

  return candidate;
```

**Ye laal kyun:** 0 nahi, 1. Naya candidate khud ek baar aa chuka hai.

```
nums = 3 2 3

i = 1 (2)    alag, count 0      candidate = 2,  count = 1
i = 2 (3)    alag, count 0      candidate = 3,  count = 1         jawab 3, sahi

count = 0 chhoda hota:   i = 2 pe count -1 ho jaata, == 0 kabhi nahi, candidate 2 hi rehta.   2 aata, galat
```

[CODE](../03_HASHING/08_majority_element.cpp)

---

## 9. FIND ALL NUMBERS DISAPPEARED IN AN ARRAY (LC-448)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n size ka array, har value 1 se n ke beech, kuch dohraye · **SHART:** extra jagah O(1) · **LAUTANA:** 1 se n me jo gayab hain, un saare ki LIST

```
Input:  nums = [4,3,2,7,8,2,3,1]
Output: [5,6]
```

**Pehchaan:** "value 1 se n" + "extra jagah nahi" = array ko hi map bana lo.
Har value ka apna ghar = index `value - 1`. Jo value dikhe, uske ghar wale number pe MINUS laga do. Jo ghar plus bacha, uski value kabhi aayi hi nahi.

**TEMPLATE**

```
for (int i = 0; i < nums.size(); i++)
    int index = abs(nums[i]) - 1;            abs: ye number pehle hi kisi ne minus kar diya ho sakta
    if (nums[index] > 0)                     plus ho tabhi.  Dohraya number dobara aaye to minus ka minus
        nums[index] = -nums[index];          wapas plus ho jaata: [2,2] pe [1,2] aata, sahi [1]

for (int i = 0; i < nums.size(); i++)
    if (nums[i] > 0)                         ye ghar plus bacha
        ans.push_back(i + 1);                ghar index i  =  value i + 1

return ans;
```

```
index :   0   1   2   3   4   5   6   7
pehle :   4   3   2   7   8   2   3   1
baad  :  -4  -3  -2  -7   8   2  -3  -1
                          ^   ^
                 index 4 aur 5 plus bache     ->     5 aur 6 kabhi aaye hi nahi
```

[CODE](../03_HASHING/10_find_disappeared_numbers.cpp)

---

## 10. ENCODE AND DECODE STRINGS (LC-271)

> $\color{orange}{\textbf{MAANGTA}}$ · **BANANA:** encode (strings ki list se EK string), decode (us ek string se wahi list) · **SHART:** string me kuch bhi: `#`, `,`, number, space, khaali string bhi

```
Input:  ["Hello","World"]
Output: ["Hello","World"]        (beech me "5#Hello5#World")
```

**Pehchaan:** beech me koi nishaan (`,` ya `#`) daala to wahi nishaan string ke andar bhi ho sakta hai.
Isliye nishaan dhoondho mat: aage LENGTH likh do, aur decode me seedha utne character utha lo.

**TEMPLATE**

```
encode:
    for (auto &it : strs)
        encoded += to_string(it.size());     5
        encoded += '#';                      length kahan khatam: "12#ab" me length 12 hai ya 1, isi se pata
        encoded += it;                       Hello

decode:
    int i = 0;
    while (i < s.size())
        int len = 0;
        while (s[i] != '#')
            len = len * 10 + (s[i] - '0');   length do digit ki ho sakti:  "12"  ->  1,  phir 1 * 10 + 2 = 12
            i++;
        i++;                                 # ko paar karo
        ans.push_back(s.substr(i, len));     seedha len character.  Andar # ho to bhi dekha hi nahi jaata
        i += len;                            agli length pe koodo
```

```
"5#Hello5#World"

i = 0    '5'           len 5,   i = 1
i = 1    '#'           paar,    i = 2
         substr(2, 5) = "Hello",    i = 2 + 5 = 7
i = 7    '5', '#'      len 5,   i = 9
         substr(9, 5) = "World",    i = 14 = size, khatam
```

[CODE](../03_HASHING/04_encode_decode_strings.cpp)

---

## 11. SERVER ERROR STREAK

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** log lines `<server> <code> <msg>` · **SHART:** ek server ke lagaatar 3 "error" = 1 alert, phir uski ginti 0, uska "success" aaye to bhi 0 · **LAUTANA:** kul kitne alert

```
Input:  ["s1 500 error","s2 200 success","s1 500 error","s3 500 error","s1 500 error"]
Output: 1        (s1 ke 3 error)
```

**Pehchaan:** "lagaatar 3" dekh ke window mat pakdo: beech me DOOSRE server ki lines aati hain.
"KISKA lagaatar?" = wahi map ki key. Har server ki apni ginti.

**TEMPLATE** (yahi aage CSV Marks me: line todo, naam ke saamne hisaab)

```
unordered_map<string, int> mp;               server -> abhi tak lagaatar kitne error
int count = 0;

for (auto &s : logs)
    stringstream ss(s);                      ek LINE do, poora vector nahi
    string server, code, msg;
    ss >> server >> code >> msg;             >> space pe todta hai: teen tukde

    if (msg == "error")                      faisla msg se, code kuch bhi ho sakta
        mp[server]++;
        if (mp[server] >= 3)
            count++;
            mp[server] = 0;                  0 karo, warna 4th aur 5th error pe bhi alert ginta
    else if (msg == "success")
        mp[server] = 0;                      = 0, -- nahi: lagaatar TOOT gaya, ek kam nahi hua

return count;
```

[CODE](../03_HASHING/11_server_error_streak.cpp)

---

## 12. CSV MARKS TOTAL

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** lines, har line `naam,subject,marks` · **SHART:** naam alphabetical order me · **LAUTANA:** har student ke kul marks

```
Input:  ["ravi,maths,40","priya,maths,55","ravi,sci,35","priya,sci,30"]
Output: priya 85, ravi 75
```

**Pehchaan:** Server Error jaisa hi: line todo, naam ke saamne hisaab rakho.

**Upar SERVER ERROR copy kar, bas:**

```
map<string, int> mp;                         unordered nahi: map naam ko khud alphabetical order me rakhta.
                                             ravi pehle aaya, par jawab me priya pehle chahiye
string name, sub, marks;
getline(ss, name, ',');                      >> ki jagah getline: >> sirf space pe rukta, comma pe nahi
getline(ss, sub, ',');
getline(ss, marks, ',');                     "40" abhi string hai
mp[name] += stoi(marks);                     stoi se number.   ravi: 40, phir 75
return mp;
```

[CODE](../03_HASHING/13_csv_marks_total.cpp)
