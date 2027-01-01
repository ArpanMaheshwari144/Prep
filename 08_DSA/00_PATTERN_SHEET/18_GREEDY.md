# PATTERN 18: GREEDY

Greedy = har kadam pe abhi ka best chuno aur peeche mud ke mat dekho. Koi ek dhaancha nahi, har sawaal ki apni chaal.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| do list ki jodi banao, zyada se zyada jodi | DONO sort (chhote se bade), do pointer | Assign Cookies |
| har index se kitna kood sakte, pahunchoge ya nahi | sort nahi. `i + nums[i]` = kahan tak, sabse door yaad rakho | Jump Game |
| wahi, par kam se kam kitni chhalaang | ek chhalaang = ek range `[l, r]` | Jump Game II |
| string ke tukde, har akshar ek hi tukde me | har akshar ki AAKHRI jagah, end wahan tak khinchta | Partition Labels |
| kam se kam kitne interval HATAO | START pe sort, takraav pe jiska END pehle khatam wo rakho | Non-overlapping Intervals |
| kam se kam kitne teer / point sab interval ko chhoo lein | START pe sort, takraav pe COMMON jagah rakho (end ka `min`) | Burst Balloons |
| gol chakkar, kahan se shuru karein | sort nahi. Tank minus hua to agle pump se naya start | Gas Station |
| same kaam ke beech n ka gap, kul time | ginti pe sort, sabse zyada wale ke beech gadde bharo | Task Scheduler |
| patton ke lagaatar group | `map` (apne aap sorted), har group sabse chhote patte se | Hand of Straights |
| cost + budget + MAX fayda, aur fayda `2^i` | sort nahi. Peeche se loop, budget me aaye to lo | Upgrades |
| n akshar, daam ka jod theek k, dictionary me sabse pehle | peeche se, har jagah sabse mehenga jo baaki ke liye bacha de | Smallest String |
| har aadmi ke do daam, aadhe idhar aadhe udhar | FARAK (A - B) pe sort, pehle aadhe A | Two City |

Kab greedy NAHI: jab abhi ka best aage ja ke galat nikal sakta ho (Coin Change me bada sikka pehle). Tab DP (17).

---

## 1. ASSIGN COOKIES ([LC-455](https://leetcode.com/problems/assign-cookies/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** `g[]` har bachche ki bhookh + `s[]` har cookie ka size · **SHART:** cookie bhookh se kam na ho, ek bachche ko ek cookie · **LAUTANA:** sabse zyada kitne bachche khush

```
Input:  g = [1,2,3], s = [1,1]
Output: 1
```

**Pehchaan:** do list, jodi banani hai, zyada se zyada jodi = dono sort karke sabse chhoti bhookh ko sabse chhoti cookie.

**TEMPLATE** (i = bachcha, j = cookie)

```
if (s.size() == 0) return 0;
sort(begin(g), end(g));                      DONO sort: sabse kam bhookh ko sabse chhoti cookie.
sort(begin(s), end(s));                      Badi cookie badi bhookh ke liye bachi rehti

while (i < n && j < m)
    if (s[j] >= g[i])                        >= : barabar size bhi khush karta
        i++;  j++;  count++;
    else
        j++;                                 cookie chhoti: sirf cookie aage. Bachcha wahin, badi ka wait

return count;
```

**Sort kyun**

```
g = [10, 9, 8, 7],  s = [5, 6, 7, 8]

bina sort  :  bhookh 10 pe chaaron cookie chhoti nikli, j khatam.          0
sort ke baad  g = [7, 8, 9, 10]:   5, 6 chhoti.  7 -> 7,  8 -> 8.          2
```

[CODE](../18_GREEDY/01_assign_cookies.cpp)

---

## 2. JUMP GAME ([LC-55](https://leetcode.com/problems/jump-game/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** `nums[i]` = index i se zyada se zyada kitne kadam aage · **SHART:** index 0 se shuru · **LAUTANA:** aakhri index tak pahunch sakte? haan / na

```
Input:  nums = [3,2,1,0,4]
Output: false        (sab raaste index 3 pe atakte, wahan 0 kadam)
```

**Pehchaan:** "pahunch sakte? haan / na" + har index se kood = bas ye yaad rakho ki ab tak sabse door kahan tak pahunch sakte.
Sabse door tak pahunch sakte ho to beech ke har index pe bhi (kam kadam bhi kood sakte), isliye ek hi number kaafi.

**TEMPLATE** (yahi `i + nums[i]` aage Jump Game II me)

```
int maxReach = 0;                            0: index 0 pe to khade hi ho

for (int i = 0; i < nums.size(); i++)
    if (i > maxReach) return false;          PEHLE ye, badhana baad me (neeche dekh)
    maxReach = max(maxReach, i + nums[i]);   nums[i] KADAM hai, index nahi. i jodo tab index banta

return maxReach >= nums.size() - 1;
```

**Jaanch pehle, badhana baad me kyun**

```
index  :  0  1  2  3  4
nums   :  3  2  1  0  4
i+nums :  3  3  3  3  8             maxReach 3 pe atka hai

jaanch pehle   :  i = 4,  4 > 3,  return false                                   sahi
badhana pehle  :  i = 4 pe (jahan pahunche hi nahi) uske 4 kadam gin liye,
                  maxReach 8 ho gaya, 4 > 8 nahi, true                           galat
```

[CODE](../18_GREEDY/02_jump_game.cpp)

---

## 3. JUMP GAME II ([LC-45](https://leetcode.com/problems/jump-game-ii/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** `nums[i]` = index i se zyada se zyada kitne kadam aage · **SHART:** index 0 se aakhri index tak, pahunchna pakka hai · **LAUTANA:** sabse KAM kitni chhalaang

```
Input:  nums = [2,3,1,4,1,1,1,2]
Output: 3        (0 -> 1 -> 3 -> 7)
```

**Pehchaan:** sawaal ki aakhri line dekho. "Pahunch sakte?" = Jump Game. "Sabse KAM kitni?" = ye wala.
Ek chhalaang me jitne index pahunch me aaye, un sabki ginti same. Isliye ek chhalaang = ek RANGE.

**Upar JUMP GAME se sirf `i + nums[i]` wali line aati hai, baaki dhaancha apna:**

```diff
  int l = 0, r = 0, jumps = 0;               [l, r] = is chhalaang me jahan-jahan pahunch sakte

- while (r < nums.size() - 1)
      int farthest = 0;
      for (int i = l; i <= r; i++)
          farthest = max(farthest, i + nums[i]);     is range ke har index se poochho: kahan tak phenkega
      l = r + 1;                             agli range purani ke theek baad se
      r = farthest;                          aur sabse door tak
      jumps++;                               range ke BAHAR: har i pe ++ kiya to har index gin jaata

  return jumps;
```

**Ye laal kyun:** `r` index hai, aur aakhri index `size - 1` hai. `r` wahan pahunch gaya to kaam ho gaya, ek aur chakkar nahi.

```
range       sabse door     agli range     jumps
[0, 0]          2            [1, 2]         1
[1, 2]          4            [3, 4]         2
[3, 4]          7            [5, 7]         3        r = 7 = aakhri index, ruko.   jawab 3

r < nums.size() likha to 7 < 8 sach, ek chakkar aur:  jumps 4
```

| | Jump Game | Jump Game II |
|---|---|---|
| maanga | pahunch sakte? haan / na | kam se kam kitni chhalaang |
| yaad kya | `maxReach` | `l`, `r`, `farthest`, `jumps` |
| loop | har index | ek-ek range, uske andar har index |
| kab ruko | `i > maxReach` | `r` aakhri index tak pahuncha |

[CODE](../18_GREEDY/07_jump_game_ii.cpp)

---

## 4. PARTITION LABELS ([LC-763](https://leetcode.com/problems/partition-labels/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string (a-z) · **SHART:** har akshar sirf EK tukde me aaye, tukde jitne zyada ho sakein · **LAUTANA:** har tukde ki LENGTH ki LIST

```
Input:  s = "ababcc"
Output: [4, 2]        ("abab" | "cc")
```

**Pehchaan:** "har akshar ek hi tukde me" = tukda us akshar ki AAKHRI jagah tak to jaayega hi.
Jump Game II wali chaal: ek `end` rakho, chalte-chalte use aage kheencho. Wahan `i + nums[i]` kheenchta tha, yahan akshar ki aakhri jagah.

**TEMPLATE**

```diff
  vector<int> mp(26, -1);                            har akshar ki AAKHRI jagah
  for (int i = 0; i < n; i++) mp[s[i] - 'a'] = i;    aage wala purane ko mita deta:  a -> 2, b -> 3, c -> 5

  int i = 0;                                         i = tukde ka pehla akshar
  while (i < n)
      int end = mp[s[i] - 'a'];
      int j = i;
-     while (j < end)
          end = max(end, mp[s[j] - 'a']);            beech ka har akshar apni aakhri jagah laata: b se 3
          j++;
      ans.push_back(j - i + 1);                      dono sire gine: 3 - 0 + 1 = 4
      i = j + 1;                                     agla tukda theek baad se

  return ans;
```

**Ye laal kyun:** loop se nikalte waqt `j` theek `end` pe khada hona chahiye, tabhi length `j - i + 1` sahi aati hai.

```
"ababcc"     pehla tukda:  i = 0,  end 3 tak khincha

j < end    :  j = 3 pe ruka       length 3 - 0 + 1 = 4       [4, 2]
j <= end   :  j = 4 pe nikla      length 4 - 0 + 1 = 5       [5, 2]     c pehle tukde me gin gaya
```

End pe pahunchte hi kaat do: andar ke saare akshar yahin khatam, aur jitni jaldi kaato utne zyada tukde.

[CODE](../18_GREEDY/06_partition_labels.cpp)

---

## 5. NON-OVERLAPPING INTERVALS ([LC-435](https://leetcode.com/problems/non-overlapping-intervals/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** [start, end] interval · **SHART:** bache hue koi do overlap na karein, sirf chhoona (ek ka end = doosre ka start) overlap nahi · **LAUTANA:** sabse kam kitne HATANE padenge

```
Input:  intervals = [[1,100],[2,3],[3,4]]
Output: 1        ([1,100] hatao)
```

**Pehchaan:** sawaal ka shabd dekho. Ek naya JODO = Insert Interval. Ek SAATH kitne = Meeting Rooms II. Kitne HATAO = ye wala.
Merge Intervals (15) jaisa hi sort + takraav dekhna, par yahan jodna nahi, ek ko hatana hai.

**TEMPLATE**

```diff
  sort(begin(intervals), end(intervals));            START pe sort: takraane wale paas-paas aa jaate
  int start = 0, end = 1, count = 0;                 start = jo rakha hua hai,  end = agla jo aaya

  while (end < intervals.size())
      if (intervals[start][1] <= intervals[end][0])  <= : chhoona takraav nahi. < se [1,2] [2,3] pe 1 aata
          start = end;                               nahi takraaye: dono bache, ab ye naya rakha hua
      else
          count++;                                   takraaye: ek to hatana hi hai
-         if (intervals[start][1] > intervals[end][1])
              start = end;
      end++;

  return count;
```

**Ye laal kyun:** takraav me kise rakhna hai ye END se tay hota hai. Jiska end PEHLE khatam wo rakho: aage walon ke liye zyada jagah bachti.

```
[1,100]  [2,3]  [3,4]

[1,100] aur [2,3] takraaye, count 1.   100 > 3, to [2,3] rakho.   [2,3] aur [3,4] sirf chhoote.     jawab 1

ye if na ho (hamesha purana hi rakho)  :  [1,100] baitha raha, [3,4] se bhi takraaya.               jawab 2
```

[CODE](../18_GREEDY/03_non_overlapping_intervals.cpp)

---

## 6. MINIMUM ARROWS TO BURST BALLOONS ([LC-452](https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/))

Gubbaara `[start, end]` tak faila hai. x pe ek teer chalao, jo bhi x ko dhakta hai sab phoot gaye. Kam se kam kitne teer?

```
x          1  2  3  4  5  6  7  8  9  10 11 12 13 14
[1,6]      |==============|
[2,8]         |=================|
[7,12]                       |==============|
[10,14]                               |===========|
                          ^                 ^
                        teer 1            teer 2              Output: 2
```

**TEMPLATE**

```diff
  sort(begin(points), end(points));             START pe
  count = 1                                     pehle gubbaare ko ek teer to lagega hi
  prev = points[0]                              prev = wo jagah jahan ye teer lag sakta hai

  for i = 1 se:
      if (currStart > prevEnd)                  >= nahi: [1,2] [2,3] me x = 2 pe ek hi teer kaafi
          count++
          prev = points[i]                      naya teer, nayi jagah
      else
          prev[0] = max(prevStart, currStart)   dono start me bada
-         prev[1] = min(prevEnd, currEnd)       dono end me chhota
  return count
```

**`prev` ko badla kyun:**

```
x        1  2  3  4  5  6  7  8
prev     |==============|                 [1,6]
curr        |=================|           [2,8]
            |<--------->|
            2           6                 2 se 6 ke beech teer maaro, dono ek saath phoot gaye

prev = [1,6] kaat ke [2,6]                aage wala gubbaara bhi 2 se 6 me aaye, to isi teer se phoot jaayega

2 kahan se aaya    start 1 aur 2, bada  = 2        prev[0] = max
6 kahan se aaya    end 6 aur 8, chhota  = 6        prev[1] = min

agla [7,12]        7 > 6, 2 se 6 me nahi aaya      naya teer, prev = [7,12]
```

**Ye laal kyun:** MERGE INTERVALS (15) me yahan `max` hota hai, haath wahi likh deta hai.

```
min    [1,6] [2,8] -> [2,6].    7 > 6, naya teer                              jawab 2
max    [1,6] [2,8] -> [2,8].    7 > 8 nahi, sab ek hi me chipakte gaye        jawab 1, galat
```

[CODE](../18_GREEDY/12_min_arrows_burst_balloons.cpp)

---

## 7. GAS STATION ([LC-134](https://leetcode.com/problems/gas-station/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** N pump GOL me, `gas[i]` = pump i pe milne wala petrol, `cost[i]` = agle pump tak ka kharcha · **SHART:** poora chakkar lage · **LAUTANA:** shuru wale pump ka index, na lage to -1

```
Input:  gas = [1,2,3,4,5], cost = [3,4,5,1,2]
Output: 3
```

**Pehchaan:** gol chakkar + "kahan se shuru" = har pump se try nahi. Ek hi pass, do jod:
tank batata "start kahan", poora jod batata "ho bhi sakta hai ya nahi".

**TEMPLATE**

```
int index = 0, meriGaddiKaTank = 0, kyeNegativeHua = 0;

for (int i = 0; i < n; i++)
    meriGaddiKaTank += gas[i] - cost[i];     abhi wale start se tank
    kyeNegativeHua  += gas[i] - cost[i];     poore chakkar ka jod. Ye kabhi reset nahi hota

    if (meriGaddiKaTank < 0)                 is start se pump i paar nahi hua
        meriGaddiKaTank = 0;
        index = i + 1;                       i nahi, i + 1 (neeche dekh)

return kyeNegativeHua < 0 ? -1 : index;      kul petrol hi kam = kahin se nahi hoga
```

**Seedha `i + 1` kyun**

```
gas - cost :  -2  -2  -2  +3  +3

pump 0, 1, 2     teeno pe tank minus       har baar start aage: index 1, 2, 3
pump 3, 4        tank 3, phir 6            kabhi minus nahi
poora jod        0, minus nahi             jawab 3

index = i likha hota to index 2 pe rukta:  2 se chalo to 3 - 5 = -2, pehle hi pump pe doob gaye
```

Purane start se i tak beech ke kisi pump se shuru karte to bhi i pe doobte: wahan tak tank kabhi minus nahi tha,
yaani pichhle pump kuch de hi rahe the. Unke bina tank aur kam hota. Isliye beech wale sab chhodo, seedha i + 1.
Dobara ghoom ke jaanchna nahi padta: poora jod 0 ya zyada hai to petrol kaafi hai, jo start bacha wahi jawab.

[CODE](../18_GREEDY/04_gas_station.cpp)

---

## 8. TASK SCHEDULER ([LC-621](https://leetcode.com/problems/task-scheduler/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** tasks (har akshar ek kaam, 1 unit time) + n · **SHART:** same kaam ke beech kam se kam n unit ka gap · **LAUTANA:** sabse kam KUL kitne slot (khaali bhi gino), order nahi

```
Input:  tasks = [A,A,A,B,B,B], n = 2
Output: 8        (A B _ A B _ A B)
```

**Pehchaan:** kaam to utne hi lagne hain (`tasks.size()`). Upar se sirf KHAALI baithna judta. To bas khaali slot gino.
Sabse zyada baar wala kaam sabse zyada gap maangta: uske beech gadde banao, baaki kaam unhi gaddon me baithte.

**TEMPLATE**

```
vector<int> mp(26);
har task:  mp[tasks[i] - 'A']++;
sort(begin(mp), end(mp));                    GINTI pe sort: sabse badi ginti aakhri index 25 pe
int maxFreq = mp[25];                        A = 3

int gadde = maxFreq - 1;                     A _ _ A _ _ A :  3 A ke BEECH 2 gadde. Aakhri A ke baad nahi
int idleSlotes = n * gadde;                  har gadde me n slot:  2 * 2 = 4 khaali jagah

for (int i = 24; i >= 0; i--)                24 se: 25 wala A khud hai
    idleSlotes -= min(mp[i], gadde);         ek gadde me B sirf EK baar (do baithe to B ka apna gap toota):
                                             min(3, 2) = 2.   4 - 2 = 2 khaali bache

if (idleSlotes > 0) return tasks.size() + idleSlotes;        6 kaam + 2 khaali = 8
return tasks.size();                         0 ya minus: saare gadde bhar gaye, khaali baithna hi nahi pada
```

```
gadda = do A ke BEECH ka poora gap (n slot).   slot = ek unit time.

A [_ _] A [_ _] A          gadde 2,  khaali slot 4
A [B _] A [B _] A  B       B ne 2 slot bhare, teesra B aakhri A ke baad.   khaali 2.   6 + 2 = 8
```

[CODE](../18_GREEDY/05_task_scheduler.cpp)

---

## 9. HAND OF STRAIGHTS ([LC-846](https://leetcode.com/problems/hand-of-straights/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** patton ke number + groupSize · **SHART:** har group me theek groupSize patte, number LAGAATAAR (2, 3, 4), koi patta na bache · **LAUTANA:** saare bant sakte? haan / na

```
Input:  hand = [1,2,3,6,2,3,4,7,8], groupSize = 3
Output: true        ([1,2,3] [2,3,4] [6,7,8])
```

**Pehchaan:** lagaatar group + har patta ek hi baar = sabse chhote bache patte se shuru karo.
Usse chhota koi hai hi nahi, to wo kisi group ke beech me nahi aa sakta, use group ka PEHLA patta banna hi padega.

**TEMPLATE**

```
if (n % groupSize != 0) return false;        5 patte 4-4 me bant hi nahi sakte

map<int, int> mp;                            unordered nahi: map sorted rehta, begin() = sabse chhota patta
har patta:  mp[it]++;

while (!mp.empty())
    int curr = mp.begin()->first;            begin() iterator deta, isliye ->.  first = patta, second = ginti
                                             int rakho, auto & nahi: erase hote hi & wala curr bhi gaya
    for (int i = 0; i < groupSize; i++)
        if (mp[curr + i] == 0) return false;         agla lagaatar patta hai hi nahi
        mp[curr + i]--;
        if (mp[curr + i] <= 0) mp.erase(curr + i);   0 pe hatao, warna begin() wahi khaali patta dobara deta

return true;
```

```
[1, 1, 2, 3], groupSize 2        sabse chhota 1  ->  [1, 2].   Bache 1, 3.
                                 sabse chhota 1  ->  2 chahiye, wo khatam.   false
```

[CODE](../18_GREEDY/08_hand_of_straights.cpp)

---

## 10. UPGRADES: budget me sabse zyada fayda (OA)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** `upgradeCosts[i]` + `budget`, i-th upgrade ka fayda `2^i` · **SHART:** har upgrade ek hi baar, total cost <= budget · **LAUTANA:** sabse zyada fayda, EK number, `% 1000000007`

```
i         0    1    2    3    4
cost     10   20   14   40   50        budget 70
2^i       1    2    4    8   16

Output: 20        (50 wala + 14 wala:  16 + 4)
```

**Pehchaan:** "subset chuno" padh ke haath Combination Sum pe jaata hai. LAUTANA dekho, phir fayda dekho:

```
saare subset DIKHAO              LIST          Backtracking (16)
MAX fayda, fayda kuch bhi        ek number     0/1 Knapsack (17)
MAX fayda, fayda 1 2 4 8 16      ek number     ye wala: 16 akela, neeche ke saare milake 15
```

**TEMPLATE**

```
vector<long long> p(n, 1);                   2^i ki list, loop se PEHLE.  p[0] = 1
for (int i = 1; i < n; i++)
    p[i] = p[i - 1] * 2 % MOD;               1, 2, 4, 8 ...   C++ me 2 ^ i power nahi, XOR hai:  2 ^ 4 = 6

long long ans = 0;
for (int i = n - 1; i >= 0; i--)             peeche se: sabse bada fayda wahin baitha hai
    if (upgradeCosts[i] <= budget)
        budget -= upgradeCosts[i];
        ans = (ans + p[i]) % MOD;
return ans;
```

**Peeche se kyun**

```
aage se     10, 20, 14 liye, 26 bacha.   40, 50 nahi aaye       1 + 2 + 4 = 7
peeche se   50 liya, 20 bacha.   40 nahi aaya.   14 liya        16 + 4    = 20
```

**Fayda `1 2 3 4 5` ho to ye loop galat:** cost `1 1 1 1 5`, budget 5. Peeche se 5 mila, chhote chaar milake 10 dete. Tab Knapsack.

[CODE](../18_GREEDY/09_upgrades_max_enhancement.cpp)

---

## 11. SMALLEST STRING WITH A GIVEN NUMERIC VALUE ([LC-1663](https://leetcode.com/problems/smallest-string-with-a-given-numeric-value/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** `n` = kitne akshar, `k` = kul daam (a = 1, b = 2 ... z = 26) · **SHART:** theek n akshar, daam ka jod theek k · **LAUTANA:** EK string, jo dictionary me sabse PEHLE aaye

```
Input:  n = 4, k = 32
Output: "aadz"            1 + 1 + 4 + 26 = 32
```

**Pehchaan:** dictionary me pehle = aage `a` hi `a`. To mehenga akshar PEECHE dhakelo. Upgrades ka bhai: wahi peeche se loop.

**TEMPLATE**

```
string ans(n, '#');

for (int i = n - 1; i >= 0; i--)                 peeche se: bada akshar sabse peeche
    for (int daam = 26; daam >= 1; daam--)       sabse mehenga pehle
        if (k - daam > i - 1)                    baaki i jagah ko kam se kam 1-1 chahiye.  k - daam >= i bhi wahi
            ans[i] = 'a' + daam - 1;             daam 1 = 'a', isliye - 1
            k -= daam;
            break;                               mil gaya, agli jagah pe jao
return ans;
```

**`i` hi kyun:** jagah `i` bhar rahe, to uske aage `0` se `i - 1` tak theek `i` jagah khaali hain. Sab `a` bhi hon to `i` rupaye lagenge.

```
n = 4, k = 32

i    k     aage khaali    sabse mehenga jo chale      bacha
3    32    3              26 (z)                      6
2    6     2              4  (d)    5 lete to 1 bachta, 2 chahiye      2
1    2     1              1  (a)                      1
0    1     0              1  (a)                      0          "aadz"
```

[CODE](../18_GREEDY/10_smallest_string_numeric_value.cpp)

---

## 12. TWO CITY SCHEDULING ([LC-1029](https://leetcode.com/problems/two-city-scheduling/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** `costs[i] = [aCost, bCost]`, i-th aadmi ka sheher A aur B ka kiraya · **SHART:** theek aadhe A, theek aadhe B · **LAUTANA:** kul kiraya kam se kam

```
Input:  [10,20] [30,200] [400,50] [30,20]
Output: 110
```

**Pehchaan:** har aadmi ke do daam, aur dono taraf barabar log bhejne hain. Akela daam mat dekho, **dono ka FARAK dekho**.

```
costs = [10,20]  [30,200]  [400,50]  [30,20]

STEP 1   har aadmi ka A - B
            -10      -170       350       10

STEP 2   farak pe sort, chhota pehle

         [30,200]   [10,20]  |  [30,20]   [400,50]
           -170       -10    |     10        350
         <--- A me fayda     |     B me fayda --->

STEP 3   beech se kaato, n / 2 pe

         pehle aadhe A       |  baaki aadhe B
           30  +  10         |    20  +  50
              40             |       70              kul 110
```

Left wale A jaayenge, right wale B. Jitna kinare pe, utna pakka: `-170` ko B bhejna sabse mehenga padta, `350` ko A.

**TEMPLATE**

```
sort(begin(costs), end(costs), [](vector<int> &a, vector<int> &b)
     { return a[0] - a[1] < b[0] - b[1]; });         farak pe sort: jise A me sabse zyada fayda, wo pehle

int sum = 0;
i = 0 se n / 2 - 1       sum += costs[i][0];          pehle aadhe A
i = n / 2 se n - 1       sum += costs[i][1];          baaki aadhe B
return sum;
```

**Sirf A ke daam pe sort kyun nahi:** `[10,20] [10,100]`, dono ka A 10 hai. Pehla A gaya, doosra B: 10 + 100 = 110. Farak dekha to doosra A, pehla B: 10 + 20 = 30.

[CODE](../18_GREEDY/11_two_city_scheduling.cpp)
