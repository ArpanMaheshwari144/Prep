## PATTERN 18 — GREEDY

> [!CAUTION]
> ## Arpan bhai, ye GREEDY hai. Har sawaal ki apni trick.
>
> **Aasaan shabdon me:** abhi ka best chuno, aksar pehle SORT, phir ek baar me. Par greedy ka koi ek dhaancha nahi, isliye har sawaal ki trick alag yaad.
>
> **Yaad hai?** 3-Dec tune kaha tha: "18 pattern myth hai, greedy me task scheduler aur partition labels kahin se jude nahi."

**Is file ke upar:** naksha (har sawaal ki ek-line trick) · KAB · greedy kab chalta (warna DP)

<br>

---

<br>

**NAKSHA: har sawaal, uski ek trick** (box se hi uthayi, poora neeche)

| Sawaal | Trick |
|---|---|
| Assign Cookies (LC-455) | dono sort, do pointer, chhoti cookie chhote bachche ko |
| Jump Game (LC-55) / Jump Game II (LC-45) | `i + nums[i]` = kahan tak pahunch sakte |
| Non-overlapping Intervals (LC-435) | takraav pe jiska END chhota, wahi rakho |
| Gas Station (LC-134) | tank minus hua to agle station se shuru |
| Task Scheduler (LC-621) | maxFreq - 1 gadde, khaali slot doosre kaam se bharo |
| Partition Labels (LC-763) | har char ka LAST index, tukda wahan tak khinchta |
| Hand of Straights (LC-846) | map me ginti, har group SABSE CHHOTE patte se shuru |

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** har step pe abhi ka best chuno aur wo aage bhi best rahe · aksar pehle SORT, phir ek pass

<br>

---

<br>

> [!IMPORTANT]
> **BROAD IDEA:** har step pe ABHI-KA-BEST choice pakdo (local best), aage ki poori planning nahi.
> Kaam karta SIRF jab abhi-ka-best = aage-bhi-best (greedy-choice property); warna DP (jo sab explore kare).
>
> **SIGNATURE:** aksar pehle SORT (kisi key pe: size / finish-time) -> phir ek LINEAR pass me pick / skip.

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): sort + do pointer (chhoti cookie chhote bachhe ko) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: dono sort, do pointer. Chhoti cookie chhote bachche ko.**
> Khaas lines:
> ```
> Assign Cookies (LC-455)
> sort(begin(g), end(g));
> sort(begin(s), end(s));
> while (i < n && j < m) {                           (n = g.size(), m = s.size())
>     if (s[j] >= g[i]) {                            (cookie chal gayi)
>         i++;
>         j++;
>         count++;
>     }
>     else
>         j++;                                       (cookie chhoti, agli cookie)
> }
> return count;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ cookie chhoti padi to `i++` bhi kar diya (bachche ne wait hi nahi kiya).
>
> **Raasta:** bhookh `[7, 8, 9, 10]`, cookie `[5, 6, 7, 8]` (sorted), sahi 2.
>
> Bachcha 7, cookie 5 chhoti. Aage cookie 7 aane wali hai.
>
> - 7 wala bachcha line me khada rahe ya jaaye?
> - Dono badhaye to kitne khush hue?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Khada rahe, sirf `j++`.
> - Koi nahi, 0 aaya:
>
> ```
> bhookh 7       cookie 5       chhoti
> bhookh 8       cookie 6       chhoti
> bhookh 9       cookie 7       chhoti
> bhookh 10      cookie 8       chhoti
> ```
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `s[j] > g[i]` likha tha, `>=` nahi.
>
> **Raasta:** bhookh `[1, 2, 3]`, cookie `[1, 1]`, sahi 1. Bhookh 1 aur cookie 1 pe ungli rakh.
>
> - Pet bharega?
> - `1 > 1` sach hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Bharega.
> - Nahi, isliye 0 aaya. Barabar bhi chalta hai: `>=`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: bhookh [7, 8, 9, 10], cookie [5, 6, 7, 8]</b> (i kab khada, kab chala)</summary>
>
> ```
> KADAM 1    i = 0, j = 0
>            s[j] >= g[i]      5 >= 7 ? nahi, cookie chhoti
>
>               pehle                             ab
>            bhookh    7     8     9     10    bhookh    7     8     9     10
>                      ^                                 ^
>                      i                                 i
>            cookie    5     6     7     8     cookie    5     6     7     8
>                      ^                                       ^
>                      j                                       j
>            i 0 pe hi KHADA, sirf j 0 se 1 pe
>
> KADAM 2    i = 0, j = 1
>            s[j] >= g[i]      6 >= 7 ? nahi, cookie chhoti
>
>               pehle                             ab
>            bhookh    7     8     9     10    bhookh    7     8     9     10
>                      ^                                 ^
>                      i                                 i
>            cookie    5     6     7     8     cookie    5     6     7     8
>                            ^                                       ^
>                            j                                       j
>            i 0 pe hi KHADA, sirf j 1 se 2 pe
>
> KADAM 3    i = 0, j = 2
>            s[j] >= g[i]      7 >= 7 ? haan, khush
>
>               pehle                             ab
>            bhookh    7     8     9     10    bhookh    7     8     9     10
>                      ^                                       ^
>                      i                                       i
>            cookie    5     6     7     8     cookie    5     6     7     8
>                                  ^                                       ^
>                                  j                                       j
>            i aur j DONO aage,  count = 1
>
> KADAM 4    i = 1, j = 3
>            s[j] >= g[i]      8 >= 8 ? haan, khush
>
>               pehle                             ab
>            bhookh    7     8     9     10    bhookh    7     8     9     10
>                            ^                                       ^
>                            i                                       i
>            cookie    5     6     7     8     cookie    5     6     7     8
>                                        ^
>                                        j
>            i aur j DONO aage,  count = 2
>            j = 4, cookie khatam. return count = 2
> ```
>
> </details>

### ▸ ASSIGN COOKIES (LC-455)

**SAWAAL**

g[] me har bachche ki bhookh (greed) aur s[] me har cookie ka size diya hai.
Bachcha khush tab hota hai jab cookie ka size uski bhookh se kam na ho,
aur ek bachche ko zyada se zyada ek cookie milti hai.
Zyada se zyada kitne bachche khush kar sakte ho, wo lautao.

**Example 1**
```
Input:  g = [1,2,3], s = [1,1]
Output: 1
Kyun:   dono cookie size 1 ki hain.
        bhookh 1 wala ek cookie se khush. bhookh 2 aur 3 ko 1 size kam padta.
        doosri cookie kisi kaam ki nahi, isliye sirf 1.
```

**Example 2**
```
Input:  g = [1,2], s = [1,2,3]
Output: 2
Kyun:   bhookh 1 ko cookie 1, bhookh 2 ko cookie 2. dono khush.
        bachche hi 2 hain, isse zyada ho hi nahi sakta.
```

**Example 3**
```
Input:  g = [10,9,8,7], s = [5,6,7,8]
Output: 2
Kyun:   bhookh 7 ko cookie 7, bhookh 8 ko cookie 8.
        bhookh 9 aur 10 ke liye koi cookie itni badi nahi (sabse badi 8).
```

<details><summary>TASVEER (cookie wala e.g.) (dry run ke baad khol)</summary>

```
bachche (bhookh):  1    2    3
cookie (size)   :  1    1
cookie 1 -> bhookh 1 khush · doosri cookie 1 < 2 aur 1 < 3 -> kisi kaam ki nahi -> 1
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> g (bhookh) :  1   2   3
> s (cookie) :  1   1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1   ->  dono cookie size 1, sirf bhookh 1 wala khush
> ```
>
> **▸ CODE KI TARAH CHAL** (i = bachcha, j = cookie)
>
> ```
> bachcha 1, cookie 1    1 >= 1? haan -> khush, count 1, dono aage
> bachcha 2, cookie 1    1 >= 2? nahi -> cookie chhoti, ab ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Cookie chhoti padi: kaun aage badhe, bachcha ya cookie? Ye cookie aage kisi bachche ke kaam aayegi?
> 2. Pehli cookie bhookh 1 ke barabar thi: shart me barabar aayega ya nahi? Aur array chhote se bade na mile to pehle kya?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **dono sort**, phir do pointer ek pass (Arpan, 17-Aug: "dono ko sort and then linear pass").
> - **`s[j] >= g[i]`** -> khush, dono aage, count++.
> - warna **sirf `j++`**: cookie chhoti, bachcha badi cookie ka wait kare.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> cookie chhoti pade to `i++` bhi (bachcha wait nahi kiya) · `s[j] > g[i]` (barabar size chhooti)
>
> </details>

**CODE**
```cpp
int findContentChildren(vector<int> &g, vector<int> &s) {
    int n = g.size(), m = s.size(), count = 0, i = 0, j = 0;   // i = bachha, j = cookie
    if (s.size() == 0)
        return 0;                           // cookie hi nahi -> 0
    sort(begin(g), end(g));                 // ★ dono SORT: sabse kam bhookh ko sabse chhoti cookie, tabhi ek pass chalta
                                            // ★ bina sort [10,9,8,7], [5,6,7,8]: bhookh 10 pe chaaron cookie nikal gayi = 0, sahi 2
    sort(begin(s), end(s));
    while (i < n && j < m) {                // koi ek khatam -> ruk
        if (s[j] >= g[i]) {                 // >= : barabar size bhi khush karti
            i++;                            // khush -> dono aage
            j++;
            count++;
        }
        else
            j++;                            // ★ cookie chhoti -> badi dhoondho
    }
    return count;                           // [10,9,8,7], [5,6,7,8] -> 2 (7->7, 8->8)
}
```

**Milte-julte (mann ho to):** LC-881 Boats to Save People · LC-2410 Maximum Matching of Players With Trainers



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: JUMP GAME (i + nums[i] = kahan tak)  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Jump Game -> Jump Game II.**
> Dhyaan: naam same, chaal alag. Dono me `i + nums[i]` hai, par II me `l`, `r` ki range aur jumps ki ginti hai. Jump Game padh ke Jump Game II apne aap nahi banega, iska apna copy dry run chahiye.
>
> Dhaancha = Jump Game (LC-55), tera hi code.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

### ▸ JUMP GAME (LC-55)

**SAWAAL**

nums[i] batata hai ki index i se zyada se zyada kitne kadam aage kood sakte ho.
Index 0 se shuru karke kya aakhri index tak pahunch sakte ho?
true ya false lautao.

**Example 1**
```
Input:  nums = [2,3,1,1,4]
Output: true
Kyun:   index :  0  1  2  3  4
        nums  :  2  3  1  1  4
        index 0 se 1 kadam -> index 1. wahan se 3 kadam -> index 4 (aakhri).
```

**Example 2**
```
Input:  nums = [3,2,1,0,4]
Output: false
Kyun:   index :  0  1  2  3  4
        nums  :  3  2  1  0  4
        0, 1, 2 kahin se bhi kooddo, sab index 3 tak hi pahunchte.
        index 3 pe 0 kadam, aage nahi ja sakte. index 4 tak koi raasta nahi.
```

**Example 3**
```
Input:  nums = [0]
Output: true
Kyun:   ek hi index hai, wahi aakhri. shuru me hi pahunche hue ho, koodna hi nahi.
```

**Example 4**
```
Input:  nums = [1,0,1]
Output: false
Kyun:   index 0 se 1 kadam -> index 1. wahan 0 kadam, atak gaye.
        index 2 tak nahi pahunche.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `max(maxReach, nums[i])` (kadam ko index maana) · `i > maxReach` check update ke baad (na pahunche index ka jump gina)
>
> (17-Aug) `maxReach = INT_MIN` se shuru kiya (sahi 0: index 0 pe to khade hi ho), aur `if (i > maxReach) return false` debugging tak chhoota raha.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Jump Game, LC-55):** `max(maxReach, nums[i])` likha tha, `i +` nahi.
>
> **Raasta:** `[2, 3, 1, 1, 4]`. Index 1 pe khade ho, 3 kadam ungli se gin.
>
> - Kis index pe pahunche?
> - nums[1] akela kitna bolta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Index 4 pe.
> - Sirf 3. nums[i] = kadam, chahiye index: `i + nums[i]` = 1 + 3 = 4.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Jump Game, LC-55):** `i > maxReach` wala check update ke BAAD / chhoot gaya (17-Aug).
>
> **Raasta:** `[3, 2, 1, 0, 4]`, sahi false. Index 3 tak maxReach 3.
>
> - Index 4 ke 4 kadam gine to maxReach kitna?
> - Par index 4 tak pahunche the?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 4 + 4 = 8, galat true.
> - Pahunche hi nahi the, 4 > 3. Isliye pehle check, phir maxReach badhao.
>
> </details>

<details><summary>TASVEER (dono e.g. pe i+nums) (dry run ke baad khol)</summary>

```
[2,3,1,1,4]   index:  0  1  2  3  4
              nums :  2  3  1  1  4
              i+nums: 2  4  3  4      -> index 1 se 4 tak pahunch -> true
[3,2,1,0,4]   index:  0  1  2  3  4
              nums :  3  2  1  0  4
              i+nums: 3  3  3  3      -> sab 3 pe rukte, 4 tak koi nahi -> false
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (har number = us index se zyada se zyada kitne kadam; atka tabhi neeche CODE khol)
>
> ```
> index:  0  1  2  3  4
> nums :  3  2  1  0  4                   false   ->  sab raaste index 3 (value 0) pe atakte
>
> maxReach = 0                            ab tak sabse door kaunsa INDEX
>                                         0 kyun: index 0 pe to khade hi ho
>                                                                  <- YAHAN FISLA THA (INT_MIN)
>
>
> STEP 1: i = 0 se poore nums pe loop
>
>     i > maxReach     ->  return false;  yahan tak pahunch hi nahi sakte
>         index 0      0 > 0 nahi         yahin khade ho, aage dekho
>                                         PEHLE kyun: baad me dekha to 4 + 4 = 8, galat true
>                                                                  <- YAHAN FISLA THA
>
>     maxReach = max(maxReach, i + nums[i]);
>         index 0      0 + 3 = 3          maxReach 3.  index 1, 2, 3 bhi 3 se aage nahi le jaate
>         index 4 pe aaye to              4 > 3, false
>                                         i + kyun: nums[i] = kadam, chahiye index
>                                                                  <- YAHAN FISLA THA (i + nahi tha)
>
>
> STEP 2: return maxReach >= nums.size() - 1;
>         [3,2,1,0,4] yahan aata hi nahi, upar false. Example 1 wala [2,3,1,1,4] aata:
>         maxReach 2, 4, 4, 4, 8          8 >= 4, true
> ```
>
> <details><summary>Arpan ki samajh (dry run ke baad khol)</summary>
>
> **FARTHEST YAAD NA AAYE TO: BRUTE SE SEEDHI** (Arpan, 7-Dec raat)
> - sawaal haan / na maang raha: ya to pahunch sakte ho ya nahi.
> - 2 se main index 1 pe ya index 2 pe kood sakta hoon. choice hai mere paas, to ye recursion hai, ped ban raha.
> - index 0 se chalaunga. index nums.size() tak pahunch gaya to return true, warna recursion call karta jaaunga (kood = index + nums[index]).
> - nums[index] == 0: last pe khada to true, nahi to false, kyunki 0 se aage kabhi kood nahi sakta.
> - ped me same index baar-baar aaye to DP me store kar lunga.
> - for loop se bhi: har index se poochho "tu mujhe kahan tak phenk sakta hai", max = max(max, i + nums[i]). max aakhri index tak pahuncha to true, nahi to nahi.
> - [3,2,1,0,4]: max ghoom-phir ke 3 pe hi. i = 4 pe for loop pahuncha hai, max nahi. i max se aage nikal gaya to return false.
> - pattern pehle se dimaag me tha tabhi nikla. DP se seedha for loop invent karna mere liye impossible.
>
> </details>

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **ek hi number (`maxReach`) kyun:** sawaal haan / na hai. Kis raaste se aaye farak nahi, bas sabse door kahan tak pahunche.
> - **greedy kyun chalta:** sabse door tak pahunch gaye to beech ke har index pe bhi pahunch sakte (kam kadam bhi kood sakte ho).

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
bool canJump(vector<int> &nums) {  // nums[i] = us index se max kitna kood sakte. last tak pahunche?
    int maxReach = 0;                       // ab tak sabse DOOR kahan tak pahunch sakte (0 se)
                                            // ★ 0, INT_MIN nahi: index 0 pe to khade hi ho; INT_MIN hota to i = 0 pe hi 0 > maxReach = false
    for (int i = 0; i < nums.size(); i++) {
        if (i > maxReach)                   // ★ check update se PEHLE: [3,2,1,0,4] me ulta order = index 4 (pahunche hi nahi) ke 4 kadam gin ke maxReach 8 = true, sahi false
            return false;                   // ★ index i KHUD maxReach se aage = yahan pahunch hi nahi
        maxReach = max(maxReach, i + nums[i]);   // ★ i + nums[i]: nums[i] = kitne STEP (relative), i jodo
                                                 //   ->
    }                                       //   ABSOLUTE index ([2,3,1,1,4]: index 1 -> 1+3 = 4)
    return maxReach >= nums.size() - 1;     // O(n), koi DP nahi. [2,3,1,1,4] -> true
}
// cookies se FARAK: wahan sort + 2-pointer; yahan sort nahi, ek scan me farthest-reach (greedy ke 2
//   rang)
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale JUMP GAME II (LC-45) me, par sirf `i + nums[i]` wali line. Naam same, chaal alag.
> ```
>                JUMP GAME                    JUMP GAME II
> sawaal         pahunch sakte? haan / na     sabse KAM kitni chhalaang? ginti
> wahi line      i + nums[i]                  i + nums[i]
> yaad kya       maxReach                     l, r, farthest, jumps
> loop           har index                    ek-ek RANGE [l, r], uske andar har index
> kab rukna      i > maxReach                 r aakhri index tak pahuncha
> ```

**Milte-julte (mann ho to):** LC-1306 Jump Game III · LC-1871 Jump Game VII



<br>

<p align="center">████████████████</p>

<br>

### ▸ JUMP GAME II (LC-45)

**SAWAAL**

nums[i] batata hai ki index i se zyada se zyada kitne kadam aage kood sakte ho.
Index 0 se aakhri index tak KAM SE KAM kitni chhalaang lagti hai?
(pahunchna pakka hai.)

**Example 1**
```
Input:  nums = [2,3,1,1,4]
Output: 2
Kyun:   index :  0  1  2  3  4
        nums  :  2  3  1  1  4
        0 se 1 pe, 1 se seedha 4 (aakhri) pe = 2 chhalaang.
        1 chhalaang me nahi hota: index 0 se sirf 2 tak pahunch.
```

**Example 2** (copy wala)
```
Input:  nums = [2,3,1,4,1,1,1,2]
Output: 3
Kyun:   index :  0  1  2  3  4  5  6  7
        nums  :  2  3  1  4  1  1  1  2
        0 -> 1 -> 3 -> 7 = 3 chhalaang.
        2 me nahi hota: 2 chhalaang me sabse door index 4 tak hi pahunchte.
```

**Example 3**
```
Input:  nums = [2,3,0,1,4]
Output: 2
Kyun:   0 se 1 pe, 1 se 3 kadam seedha 4 (aakhri) pe = 2 chhalaang.
        index 2 pe 0 hai, par us pe jaana hi nahi.
```

**Example 4**
```
Input:  nums = [0]
Output: 0
Kyun:   ek hi index hai, wahi aakhri. shuru me hi pahunche, chhalaang 0.
```

**Example 5**
```
Input:  nums = [1,2,3]
Output: 2
Kyun:   index 0 se sirf 1 kadam -> index 1. wahan se 1 kadam (2 tak kood sakte) -> index 2 (aakhri).
        index 0 se seedha 2 nahi pahunch sakte, isliye 2 chhalaang.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - 18-Dec grill (bus stop kahani): aakhri line "sabse KAM kitni bus" chhooti, Jump Game I (haan / na) bol diya, i > maxReach se shuru kiya. Dobara padha to ginti = l, r, farthest, jumps++. [2,3,1,1,4] -> 2.
> - (20-Dec REDO_1, 12/12) **Galti:** `while (r < nums.size())`. **Sahi:** `r < nums.size() - 1`. **Kyun:** r index hai; size 5 = index 0..4, r ko 4 (aakhri index) tak hi jaana hai.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Jump Game II, LC-45):** `while (r < nums.size())` likha tha (20-Dec).
>
> **Raasta:** `[2, 3, 1, 1, 4]`, sahi 2. 2 jump ke baad r = 4.
>
> - Aakhri index kya hai, pahunch gaye?
> - `4 < 5` ne kya kiya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Aakhri index 4, pahunch gaye.
> - Ek faltu jump aur gina, 3 aaya. r INDEX hai, isliye `r < nums.size() - 1`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Jump Game II, LC-45):** bus stop kahani pe Jump Game I bol diya (18-Dec).
>
> **Raasta:** sawaal ki AAKHRI line pe ungli. Kya poocha hai?
>
> - "Pahunch sakte ho?"
> - Ya "sabse KAM kitni?"
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan / na = Jump Game I (maxReach).
> - "Sabse kam kitni" = ginti = Jump Game II (l, r, farthest, jumps).
>
> </details>
>
> **Copy pe likh:** `[2, 3, 1, 1, 4]`, Jump Game II.
>
> - Har round l, r kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> shuru        l = 0, r = 0       jumps = 0
> round 1      l = 1, r = 2       jumps = 1
> round 2      l = 3, r = 4       jumps = 2      r = aakhri index, ruko
> ```
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [2, 3, 1, 1, 4]</b> (Jump Game II: l, r khade, i chala)</summary>
>
> ```
> KADAM 1    range [0, 0], i = 0
>            index    0     1     2     3     4
>            nums     2     3     1     1     4
>                     ^
>                     l
>                     r
>                     i
>            farthest = max(farthest, i + nums[i]) = max(0, 0 + 2) = 2
>
> KADAM 2    range khatam, ek chhalaang poori: jumps = 1
>            l = r + 1 = 0 + 1 = 1
>            r = farthest = 2
>
>               pehle                                 ab
>            index    0     1     2     3     4    index    0     1     2     3     4
>            nums     2     3     1     1     4    nums     2     3     1     1     4
>                     ^                                           ^     ^
>                     l                                           l     r
>                     r
>
> KADAM 3    range [1, 2], i = 1
>            index    0     1     2     3     4
>            nums     2     3     1     1     4
>                           ^     ^
>                           l     r
>                           i
>            farthest = max(farthest, i + nums[i]) = max(0, 1 + 3) = 4
>            l aur r KHADE, sirf i 1 se 2 pe
>
> KADAM 4    range [1, 2], i = 2
>            index    0     1     2     3     4
>            nums     2     3     1     1     4
>                           ^     ^
>                           l     r
>                                 i
>            farthest = max(farthest, i + nums[i]) = max(4, 2 + 1) = 4
>
> KADAM 5    range khatam, ek chhalaang poori: jumps = 2
>            l = r + 1 = 2 + 1 = 3
>            r = farthest = 4
>
>               pehle                                 ab
>            index    0     1     2     3     4    index    0     1     2     3     4
>            nums     2     3     1     1     4    nums     2     3     1     1     4
>                           ^     ^                                           ^     ^
>                           l     r                                           l     r
>            r = 4 = aakhri index, while khatam. return jumps = 2
> ```
>
> </details>

**Jump game I se farak:** wahan har index pe sirf `maxReach` badhaya. Yahan har `i` pe `jumps++` kiya to har cell gin jaayega (`[2,3,1,1,4]` pe 4-5, jawab 2). Ek chhalaang = ek RANGE: jitne index ek jump me pahunch sakte, wo sab ek saath.

<details><summary>DRY RUN (copy wala, tere variable naam) (dry run ke baad khol)</summary>

```
index :  0  1  2  3  4  5  6  7
nums  :  2  3  1  4  1  1  1  2

jump 1:  l=0 r=0   range [2]      farthest = 0+2 = 2             -> l = r+1 = 1, r = 2
jump 2:  l=1 r=2   range [3,1]    farthest = max(1+3, 2+1) = 4   -> l = 3, r = 4
jump 3:  l=3 r=4   range [4,1]    farthest = max(3+4, 4+1) = 7   -> l = 5, r = 7
r = 7 = n-1  ->  ruko, jumps = 3

index:   0 | 1  2 | 3  4 | 5  6  7
         [ ]  [    ] [    ] [       ]
       shuru  jump 1  jump 2  jump 3
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar JUMP GAME ka bhai.
- Jump game me sirf haan / na tha. Yahan ginti chahiye: har index pe jumps++ kiya to kya ginega?
- copy pe [2,3,1,1,4] chala: pehli chhalaang me kaun-kaun se index pahunch me aaye? doosri chhalaang kahan se kahan tak?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (ek chhalaang = ek RANGE; copy pe likh, phir har STEP ke neeche wali range chala; atka tabhi neeche CODE khol)
>
> ```
> index :  0  1  2  3  4  5  6  7
> nums  :  2  3  1  4  1  1  1  2         3 chhalaang
>
> l = 0,  r = 0                           [l, r] = abhi ki range. Shuru me sirf index 0
> jumps = 0
>
>
> STEP 1: jab tak r < nums.size() - 1     r aakhri tak pahuncha to ruko
>                                         - 1 kyun: r INDEX hai, size nahi     <- YAHAN FISLA THA
>
>     farthest = 0                        har range me naya
>
>     i = l se r tak loop     ->  farthest = max(farthest, i + nums[i]);
>         range [0, 0]     0 + 2 = 2                 farthest 2
>         range [1, 2]     1 + 3 = 4,  2 + 1 = 3     farthest 4
>         range [3, 4]     3 + 4 = 7,  4 + 1 = 5     farthest 7
>
>     l = r + 1;                          agli range purani ke theek baad se
>     r = farthest;                       aur sabse door tak
>     jumps++;                            ek range = ek chhalaang (har index pe ++ nahi)
>         [0, 0] ke baad     l = 1, r = 2     jumps = 1
>         [1, 2] ke baad     l = 3, r = 4     jumps = 2
>         [3, 4] ke baad     l = 5, r = 7     jumps = 3     r = 7 = aakhri index, ruko
>
>
> STEP 2: return jumps;                   3
> ```
>
> Arpan (3-Dec): "L aage jaayega r+1 se, aur R jaayega farthest tak, wo range ho gayi."

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **range kyun:** ek jump me jitne index pahunch me aaye, un sabki chhalaang ginti same. Isliye sab ek saath.
> - **farthest kyun:** range me jo bhi index sabse door phenke wahi lo, tabhi chhalaang sabse kam.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int jump(vector<int> &nums) {           // kam se kam kitni chhalaang me last index
    int l = 0, r = 0, jumps = 0;            // [l, r] = abhi ki range (ek jump me jahan tak pahunche)
    while (r < nums.size() - 1) {           // ★ r last tak pahuncha to ruko ([0] pe loop chalta hi nahi -> 0)
        int farthest = 0;
        for (int i = l; i <= r; i++) {
            farthest = max(farthest, i + nums[i]);   // is range se sabse door kahan tak (jump game I wala i + nums[i])
        }
        l = r + 1;                          // agli range purani ke theek baad se
        r = farthest;                       //   aur farthest tak
        jumps++;                            // ek range = ek chhalaang
    }
    return jumps;                           // [2,3,1,4,1,1,1,2] -> 3. O(n): har index ek hi range me
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar JUMP GAME me (`i + nums[i]`). Neeche wale PARTITION LABELS (LC-763) me bhi "end aage kheencho" wali chaal.
> ```
> PARTITION LABELS (LC-763)
> sawaal       string ke jitne zyada tukde ho sakein, har character sirf ek tukde me
> kyun wahi    range me chalte-chalte uska end aage khisakta, end pe pahunche to range khatam
> badla 1      end kheenchta:   i + nums[i]     ki jagah  character ki AAKHRI jagah
> badla 2      end pe:          jumps++         ki jagah  tukde ki length ans me
> ```

**Milte-julte (mann ho to):** LC-1326 Minimum Number of Taps to Open to Water a Garden · LC-1024 Video Stitching



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: JUMP GAME (i + nums[i] = kahan tak)  ────────────</b></p>

<br>
<br>
<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): NON-OVERLAPPING INTERVALS, takraav pe chhota end rakho ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: overlap nahi to start = end; overlap hua to count++ aur jiska end chhota wahi rakho.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Non-overlapping Intervals (LC-435)
> sort(begin(intervals), end(intervals));            (start se)
> int start = 0, end = 1, count = 0;                 (start = rakha hua, end = agla)
> while (end < intervals.size()) {
>     if (intervals[start][1] <= intervals[end][0])  (nahi takraaye)
>         start = end;
>     else {
>         count++;                                   (ek hatana padega)
>         if (intervals[start][1] > intervals[end][1])
>             start = end;                           (jiska END chhota, wahi rakho)
>     }
>     end++;
> }
> return count;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ dimaag har baar Insert Interval (kabhi line sweep) pe chala jaata.
>
> **Raasta:** sawaal me kaam wale shabd pe ungli. Kaunsa likha hai?
>
> - "Ek naya JODO"?
> - "Ek SAATH kitne"?
> - "Kitne HATAO"?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - JODO = Insert Interval.
> - Ek SAATH kitne = Meeting Rooms II.
> - Kitne HATAO = ye wala, takraav pe chhota END rakho.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ takraav pe aankh band karke `start` wala hi rakha, END dekha nahi.
>
> **Raasta:** copy pe likh: `[[1,100],[2,3],[3,4]]`, sahi 1.
>
> - [1,100] hi rakha to kitne hate?
> - Chhota end rakha to kitne?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 hate: [2,3] aur [3,4].
> - Sirf 1 hata: [1,100]. [2,3] rakha, to [3,4] bhi bach gaya.
> - Jaldi khatam = aage zyada jagah.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: [1,100] [2,3] [3,4]</b> (start kab end pe aaya)</summary>
>
> ```
> KADAM 1    start = 0, end = 1
>            start ka END <= end ka START      100 <= 2 ? nahi, takraaye
>            count = 1                         ek hatana padega
>            dono ke END milao                 100 > 3 ? haan, chhota wala rakho
>            start = end = 1
>            end++                             1 se 2
>
>               pehle                                   ab
>               [1,100]   [2,3]   [3,4]   (bahar)       [1,100]   [2,3]   [3,4]   (bahar)
>                  ^        ^                                       ^       ^
>                start     end                                    start    end
>
> KADAM 2    start = 1, end = 2
>            start ka END <= end ka START      3 <= 3 ? haan, nahi takraaye
>            start = end = 2
>            end++                             2 se 3
>
>               pehle                                   ab
>               [1,100]   [2,3]   [3,4]   (bahar)       [1,100]   [2,3]   [3,4]   (bahar)
>                           ^       ^                                       ^        ^
>                         start    end                                    start     end
>
> KADAM 3    end = 3, array ke bahar, while khatam
>            return count = 1
> ```
>
> </details>

### ▸ NON-OVERLAPPING INTERVALS (LC-435)

**SAWAAL**

intervals[] diye hain.
Kam se kam kitne interval hatane padenge taaki bache hue koi bhi do interval overlap na karein, wo lautao.
Sirf chhoona (ek ka end = doosre ka start) overlap nahi maana jaata.

**Example 1**
```
Input:  intervals = [[1,2],[2,3],[3,4],[1,3]]
Output: 1
Kyun:   [1,3] hatao -> [1,2], [2,3], [3,4] bache. ye sirf ek-doosre ko chhoote, overlap nahi.
        0 se kaam nahi chalta: [1,3] to [1,2] aur [2,3] dono se takraata.
```

**Example 2**
```
Input:  intervals = [[1,2],[1,2],[1,2]]
Output: 2
Kyun:   teeno bilkul ek jaise, har jodi takraati.
        sirf ek bacha sakte, baaki 2 hatane padenge.
```

**Example 3**
```
Input:  intervals = [[1,2],[2,3]]
Output: 0
Kyun:   dono sirf 2 pe chhoote hain, overlap nahi. kuch hatana nahi.
```

<details><summary>TASVEER (intervals time line pe) (dry run ke baad khol)</summary>

```
time:    1   2   3   4
[1,2]    |---|
[2,3]        |---|
[3,4]            |---|
[1,3]    |-------|        <- [1,2] aur [2,3] dono se takraata, ise hatao -> 1
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

15 INTERVALS ke MERGE INTERVALS se milta-julta (sort + takraav dekhna), par yahan jodna nahi, hatana hai.
- Merge me takraav pe dono ko jod diya tha. Yahan sort ke baad [1,2] aur [1,3] takraaye: kise rakhoge, kise hataoge?
- Rakhne ka faisla kis cheez ko dekh ke karoge?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (number line pe kheench)
>
> ```
> intervals :  [1,2]   [2,3]   [3,4]   [1,3]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1   ->  [1,3] hatao, baaki sirf chhoote hain
> ```
>
> **▸ CODE KI TARAH CHAL** (start se sort, ek rakha hua + ek agla)
>
> ```
> sort:  [1,2]  [1,3]  [2,3]  [3,4]
> rakha [1,2]   agla [1,3]   2 <= 1? nahi -> takraav, count 1. ab rakha kaun?
> rakha ?       agla [2,3]   ...
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. [1,2] aur [1,3] takraaye: kise rakhoge, aur kya dekh ke (shuru ya end)?
> 2. [1,2] aur [2,3] 2 pe sirf chhoote: takraav ginoge? Shart me barabar aayega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **sort (start pe)**, do pointer: `start` = rakha hua, `end` = agla.
> - **`intervals[start][1] <= intervals[end][0]`** -> takraav nahi (chhoona chalta), `start = end`.
> - warna **count++**, aur **jiska END chhota wahi rakho** (jaldi khatam = aage zyada jagah).
> - Arpan (18-Aug): "1,3 hata dunga, 1,2 rakhunga, 1,3 hi overlap kar raha" · "jo jaldi khatam hoga wo 1,2 wala, rakhenge".
> - tera hi pakda edge: `[[1,100],[2,3],[3,4]]` pe bina END dekhe pehla rakha to 2, sahi 1.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> LINE SWEEP (MEETING ROOMS II) ka "ek saath MAX" = jawab (sawaal "kitne HATAO") · no-overlap check `<` (chhoona takraav gina) · overlap pe blindly `start` wala rakha (END compare nahi)
>
> **Dono ulte bhai, kabhi ek jaise lagte (Arpan, grill 11-Dec):** NON-OVERLAPPING (greedy, start se sort, takraav pe chhota END rakho) = kitne HATAO ki koi na takraye. MEETING ROOMS II (line sweep, `+1` / `-1`) = ek time pe kitne EK SAATH chal rahe, unka max. Sawaal me "kitne kamre / theatre chahiye" = line sweep; "kitne hatao / kitne bina takraye" = greedy.
>
> (18-Aug) khud se nikal nahi raha tha, dimaag INSERT INTERVAL wale pattern pe chala gaya. Ye insert nahi: yahan "kitne HATAO", takraav pe chhota END rakho.
> Tere shabd (13-Dec): "non-overlapping me har baar dimaag wahin insert interval pe jaata, ye to hamesha ki baat hai." Isliye yahan rukna: insert = ek naya JODO, ye = kitne HATAO.
>
> </details>

**CODE**
```cpp
int eraseOverlapIntervals(vector<vector<int>> intervals) {   // MIN kitne HATAO ki overlap na bache
    sort(begin(intervals), end(intervals)); // default sort (start pe)
    int start = 0, end = 1, count = 0;      // start = rakha hua, end = candidate
    while (end < intervals.size()) {
        // ★ <= (< nahi): sirf CHHOONA overlap nahi. [[1,2],[2,3]] pe < se 1 removal (sahi 0)
        if (intervals[start][1] <= intervals[end][0]) {   // NO overlap
            start = end;                    // candidate safe, rakho
            end++;
        }
        else {                              // OVERLAP
            count++;                        // ek to hatana hi
            if (intervals[start][1] > intervals[end][1])
                start = end;                // ★ chhota-END wala rakho: aage zyada jagah -> zyada fit
            end++;                          // agla candidate
        }
    }
    return count;                           // removals. O(n log n)
}
// EDGE: overlap pe BLINDLY start rakhna GALAT -> [[1,100],[2,3],[3,4]] pe 2 aata (sahi 1). end-compare
//   zaroori.
//   (alt: END pe sort -> pehla wala hamesha chhota-end -> ye if gayab)
```

**Milte-julte (mann ho to):** LC-452 Minimum Number of Arrows to Burst Balloons · LC-646 Maximum Length of Pair Chain



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): GAS STATION, tank minus hua to agle se shuru ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: tank minus hua to tank = 0 aur index = i + 1; poora jod minus to -1, warna index.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ GAS STATION (LC-134)

**SAWAAL**

N petrol pump circle me hain.
gas[i] = pump i pe milne wala petrol, cost[i] = pump i se agle pump tak ka kharcha.
Kis pump se shuru karke poora chakkar laga sakte ho, wo index lautao. Na laga sako to -1.

**Example 1**
```
Input:  gas = [1,2,3,4,5], cost = [3,4,5,1,2]
Output: 3
Kyun:   index :  0  1  2  3  4
        gas   :  1  2  3  4  5
        cost  :  3  4  5  1  2
        index 3 se: tank 4-1 = 3, phir +5-2 = 6, +1-3 = 4, +2-4 = 2, +3-5 = 0.
        tank kabhi minus nahi hua, chakkar poora.
```

**Example 2**
```
Input:  gas = [2,3,4], cost = [3,4,3]
Output: -1
Kyun:   kul petrol 2+3+4 = 9, kul kharcha 3+4+3 = 10.
        petrol hi kam hai, kahin se bhi shuru karo chakkar poora nahi hoga.
```

**Example 3**
```
Input:  gas = [5,1,2,3,4], cost = [4,4,1,5,1]
Output: 4
Kyun:   index 4 se: tank 4-1 = 3, phir +5-4 = 4, +1-4 = 1, +2-1 = 2, +3-5 = 0.
        tank kabhi minus nahi hua, chakkar poora.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> reset pe `index = i` (fail wala hi start) · `total` bhi reset (possible? ka hisaab gaya)
>
> - 18-Aug: sirf tank aur minus pe start reset likha; kul gas vs kul cost ka check hi nahi. Jahan jawab -1 chahiye tha wahan index aa gaya. gas = [1,2,3,4,5], cost = [3,4,5,1,2] -> 3.
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ tank minus hua to `index = i` rakha (fail wala hi start).
>
> **Raasta:** gas `[1,2,3,4,5]`, cost `[3,4,5,1,2]`, sahi 3. Index 2 pe tank minus hua.
>
> - Wahin (index 2) se dobara shuru karo: 3 - 5 = ?
> - Chal paaye?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 - 5 = -2, phir minus.
> - Nahi, wahin phir khatam. Agle se shuru: `index = i + 1` = 3, yahi jawab.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ kul gas aur kul cost milaya hi nahi, index laut gaya (18-Aug).
>
> **Raasta:** gas `[2,3,4]`, cost `[3,4,3]`, sahi -1.
>
> - Kul petrol kitna, kul kharcha kitna?
> - Koi bhi start poora chakkar laga payega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Petrol 9, kharcha 10.
> - Kabhi nahi, jawab -1. Isliye doosra jod `kyeNegativeHua`, jo kabhi reset nahi hota.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: gas [1, 2, 3, 4, 5], cost [3, 4, 5, 1, 2]</b> (index kab khiska, kab khada)</summary>
>
> ```
> KADAM 1    i = 0
>            tank = 0 + 1 - 3 = -2        minus
>            tank = 0,  index = i + 1 = 1
>
>               pehle                                 ab index = i + 1
>            gas      1     2     3     4     5    gas      1     2     3     4     5
>            cost     3     4     5     1     2    cost     3     4     5     1     2
>                     ^                                     ^     ^
>                     i                                     i   index
>                   index
>
> KADAM 2    i = 1
>            tank = 0 + 2 - 4 = -2        minus
>            tank = 0,  index = i + 1 = 2
>
>               pehle                                 ab index = i + 1
>            gas      1     2     3     4     5    gas      1     2     3     4     5
>            cost     3     4     5     1     2    cost     3     4     5     1     2
>                           ^                                     ^     ^
>                           i                                     i   index
>                         index
>
> KADAM 3    i = 2
>            tank = 0 + 3 - 5 = -2        minus
>            tank = 0,  index = i + 1 = 3
>
>               pehle                                 ab index = i + 1
>            gas      1     2     3     4     5    gas      1     2     3     4     5
>            cost     3     4     5     1     2    cost     3     4     5     1     2
>                                 ^                                     ^     ^
>                                 i                                     i   index
>                               index
>
> KADAM 4    i = 3
>            tank = 0 + 4 - 1 = 3        theek
>            gas      1     2     3     4     5
>            cost     3     4     5     1     2
>                                       ^
>                                       i
>                                     index
>            index 3 pe hi KHADA
>
> KADAM 5    i = 4
>            tank = 3 + 5 - 2 = 6        theek
>            gas      1     2     3     4     5
>            cost     3     4     5     1     2
>                                       ^     ^
>                                     index   i
>            index 3 pe hi KHADA
>
>            kyeNegativeHua (poora jod) = 0, minus nahi. return index = 3
> ```
>
> </details>

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

```
gas=[1,2,3,4,5]  cost=[3,4,5,1,2]
   meriGaddiKaTank = tank (abhi wale start se) · kyeNegativeHua = total (poore chakkar ka)
   idx:   p0  p1  p2  p3  p4
   net:   -2  -2  -2  +3  +3
   p0: meriGaddiKaTank -2 < 0 -> meriGaddiKaTank = 0, index = 1 -> kyeNegativeHua -2
   p1: meriGaddiKaTank -2 < 0 -> meriGaddiKaTank = 0, index = 2 -> kyeNegativeHua -4
   p2: meriGaddiKaTank -2 < 0 -> meriGaddiKaTank = 0, index = 3 -> kyeNegativeHua -6
   p3: meriGaddiKaTank +3 -> kyeNegativeHua -3
   p4: meriGaddiKaTank +6 -> kyeNegativeHua 0
   kyeNegativeHua 0 >= 0 -> return index = 3
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (circle, 5 pump; gaadi ke tank me gas - cost jodta ja; atka tabhi neeche CODE khol)
>
> ```
> index :  0  1  2  3  4
> gas   :  1  2  3  4  5
> cost  :  3  4  5  1  2                  3   ->  index 3 se tank 3, 6, 4, 2, 0: kabhi minus nahi
>
> index = 0                               pehle pump ko start maano
> meriGaddiKaTank = 0                     tank, abhi wale start se. Minus pe 0 ho jaata
> kyeNegativeHua = 0                      poore chakkar ka jod, KABHI reset nahi   <- YAHAN FISLA THA
>
>
> STEP 1: i = 0 se n - 1 loop
>
>     meriGaddiKaTank += gas[i] - cost[i];
>     kyeNegativeHua  += gas[i] - cost[i];
>
>     meriGaddiKaTank < 0     ->  meriGaddiKaTank = 0;
>                                 index = i + 1;
>                                         i + 1 kyun: i pe hi petrol khatam, wahi start phir
>                                         minus. Agle se shuru     <- YAHAN FISLA THA (index = i)
>
>         i     gas - cost     tank                     index     kyeNegativeHua
>         0     1 - 3 = -2     -2, minus, tank 0        1         -2
>         1     2 - 4 = -2     -2, minus, tank 0        2         -4
>         2     3 - 5 = -2     -2, minus, tank 0        3         -6
>         3     4 - 1 =  3      3, theek                3         -3
>         4     5 - 2 =  3      6, theek                3          0
>
>
> STEP 2: return kyeNegativeHua < 0 ? -1 : index;
>         0, minus nahi                   3 lautao
>         Example 2: petrol 9, kharcha 10
>         jod -1, minus                   -1 lautao (kahin se bhi chakkar poora nahi)
>                                                                  <- YAHAN FISLA THA (check hi nahi)
> ```
>
> - Arpan (18-Aug): "gaadi me kitna gas, positive sahi, negative ho gaya to i+1 se start" · "gas[i] - cost[i], question khud bol raha".

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **seedha `i + 1` kyun:** i se pehle tank kabhi minus nahi tha. Beech ke kisi pump se shuru karte to tank kam ya utna hi hota, i pe phir doobte.
> - **do jod kyun:** tank batata "start kahan", poora jod batata "possible hai ya nahi".
> - **dobara ghoomna kyun nahi:** poora jod 0 ya zyada = petrol kaafi hai, to bacha hua start hi jawab.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int canCompleteCircuit(vector<int> &gas, vector<int> &cost) {
    int n = gas.size();
    int index = 0, meriGaddiKaTank = 0, kyeNegativeHua = 0;  // 0: pehle pump ko start maano, tank khaali
    for (int i = 0; i < n; i++) {
        meriGaddiKaTank += gas[i] - cost[i];   // abhi wale start se tank -> doobe to reset ("start
                                               //   kahan")
        kyeNegativeHua += gas[i] - cost[i];  // poore circle ka total, KABHI reset nahi ("possible hai?")
        if (meriGaddiKaTank < 0) {          // is start se pump i+1 tak nahi pahunche
            meriGaddiKaTank = 0;            // naya start, khaali tank
            index = i + 1;                  // ★ AGLE pump pe khiska do: s..i ke beech se shuru karke bhi
        }  //   i paar nahi hota (beech ka tank >= 0 tha, uske bina aur kam)
           // ★ matlab: purane start se i tak koi bhi pump start banao, i pe phir doobega; isliye seedha i + 1
           // ★ index = i NAHI (fail wala hi start): yahan p0, p1, p2 pe reset, index 2 bachta; 2 se 3 - 5 = -2, sahi 3
    }
    return kyeNegativeHua < 0 ? -1 : index;  // ★ total kam -> -1; warna LAST reset index
}
// gas=[1,2,3,4,5] cost=[3,4,5,1,2]: net -2 -2 -2 +3 +3 -> p0,p1,p2 pe reset, total 0 -> index 3
// cookies / jump / interval se FARAK: sort NAHI. circular + 2 accumulator (possible? + start kahan)
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-53 Maximum Subarray (wahi minus pe reset)



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): TASK SCHEDULER, maxFreq - 1 gadde, khaali slot bharo ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: gadde = maxFreq - 1, idle = n * gadde, baaki task har ek min(mp[i], gadde) bharein; idle bacha to jodo.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ TASK SCHEDULER (LC-621)

**SAWAAL**

tasks me kaam diye hain (har character ek kaam, har kaam 1 unit time).
Ek hi kaam dobara karne se pehle beech me kam se kam n unit ka gap chahiye (khaali baith sakte ho).
Saare kaam khatam karne me kam se kam kitna kul time lagega (khaali time bhi milake), wo lautao.

**Example 1**
```
Input:  tasks = [A,A,A,B,B,B], n = 2
Output: 8
Kyun:   A B idle A B idle A B = 8 unit.
        do A ke beech 2 ka gap chahiye; B se ek bhara, ek khaali hi rehta.
```

**Example 2**
```
Input:  tasks = [A,C,A,B,D,B], n = 1
Output: 6
Kyun:   A B A B C D = 6 unit.
        dono A ke beech 1 kaam, dono B ke beech 1 kaam. koi khaali time nahi.
```

**Example 3**
```
Input:  tasks = [A,A,A,B,B,B], n = 3
Output: 10
Kyun:   A B idle idle A B idle idle A B = 10 unit.
        ab do A ke beech 3 ka gap chahiye; B se ek bhara, do khaali.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `gadde = maxFreq` (`n * maxFreq`, aakhri A ke baad gadda) · idle negative pe bhi `size + idle` (length jeetti)
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `gadde = maxFreq` likha tha.
>
> **Raasta:** `[A,A,A,B,B,B]`, n = 2, sahi 8. Teen A likho: `A _ _ A _ _ A`.
>
> - Do A ke BEECH kitne gadde?
> - Aakhri A ke baad gadda chahiye?
> - `gadde = maxFreq` se kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 gadde = maxFreq - 1.
> - Nahi, uske baad koi A hai hi nahi.
> - 9, galat.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ idle minus me gaya, phir bhi `size + idle` lautaya.
>
> **Raasta:** `[A,A,B,B,C,C,D]`, n = 1, sahi 7. Shuru me idle = 1.
>
> - B, C, D ek-ek ghata: idle kitna bacha?
> - `size + idle` kitna aaya? 7 kaam itne me ho sakte?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> shuru       idle = 1
> B gaya      idle = 0
> C gaya      idle = -1
> D gaya      idle = -2
> ```
>
> - 7 + (-2) = 5. 7 kaam 5 unit me kabhi nahi.
> - Isliye idle 0 ya minus: seedha `tasks.size()` = 7.
>
> </details>

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

```
tasks=[A,A,A,B,B,B], n=2
   freq: A=3, B=3 -> maxFreq=3 (A frame banega)
   gadde = 3-1 = 2                 // A _ _ A _ _ A  -> 2 gaps
   idleSlotes = n*gadde = 2*2 = 4   // 4 khali slots (_ _ _ _)
   B se bharo: min(3,2) = 2 -> idleSlotes = 4-2 = 2
   B har gap me 1 -> 2 slot bhare; 3rd B last column me A ke saath
   idleSlotes = 2 > 0 -> tasks.size() + idleSlotes = 6 + 2 = 8
   picture:  A B idle A B idle A B    // 2 idle bache = wahi idleSlotes
```

</details>

**TERMS: slot vs gadda (SAHI / GALAT tasveer):**

```
   TERMS (mix mat kar — yahi confuse hua tha):
      _     = ek SLOT (ek unit time)
      _ _   = ek GADDA (do A ke BEECH ka poora gap) = n slots  (n=2 -> gadda me 2 slot)
      gadde = KITNE gadde/gap = maxFreq-1   (A _ _ A _ _ A  -> 2 gadde)
      total idle slots = gadde x n = 2 x 2 = 4     (gadda alag, slot alag!)
   SAHI :  A _ _ A _ _ A         (3 A -> gadde sirf BEECH me -> 2 = maxFreq-1)
   GALAT:  A _ _ A _ _ A _ _     (aakhri A ke baad gadda NAHI)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (tasks copy pe likh, gadde kheench, phir har STEP ke neeche wala chala; atka tabhi neeche CODE khol)
>
> ```
> tasks :  A  A  A  B  B  B        n = 2                  8   ->  A B _ A B _ A B
>
>
> STEP 1: ginti
>
>     tasks pe loop     ->  mp[tasks[i] - 'A']++;         mp = 26 size, saare 0
>         A 3, B 3
>
>     sort(begin(mp), end(mp));                           sabse badi ginti aakhir me (index 25)
>     maxFreq = mp[25];
>         maxFreq = 3 (A)
>
>
> STEP 2: gadde
>
>     gadde = maxFreq - 1;                                <- YAHAN FISLA THA (maxFreq)
>         A _ _ A _ _ A         gadde 2                   - 1 kyun: gadda sirf do A ke BEECH,
>                                                         aakhri A ke baad koi A nahi
>
>     idleSlotes = n * gadde;
>         2 * 2 = 4             khaali slot 4             har gadde me n slot
>
>
> STEP 3: baaki kaam gaddon me baithao
>
>     i = 24 se 0 loop     ->  idleSlotes -= min(mp[i], gadde);
>                                                         24 kyun: 25 = maxFreq wala khud (A)
>         B: min(3, 2) = 2      idle 4 - 2 = 2            min kyun: ek gadde me B ki sirf EK copy
>         A B _ A B _ A         teesra B aakhri A ke baad:  A B _ A B _ A B
>
>
> STEP 4: jawab
>
>     idleSlotes > 0     ->  return tasks.size() + idleSlotes;
>         2 > 0                 6 + 2 = 8                 kaam + khaali slot
>
>     warna              ->  return tasks.size();         <- YAHAN FISLA THA (size + idle hi lautaya)
>         upar wala [A,A,B,B,C,C,D], n = 1: idle -2       gadde bhar gaye, sirf kaam = 7
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **sabse zyada wala pehle kyun:** gap sabse zyada wahi maangta. Uske gadde bana lo, baaki unhi me baith jaate.
> - **khaali slot hi kyun gine:** kaam to utne hi lagne hain (`tasks.size()`), upar se sirf khaali baithna judta.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
int leastInterval(vector<char> &tasks, int n) {
    vector<int> mp(26);
    for (int i = 0; i < tasks.size(); i++)
        mp[tasks[i] - 'A']++;               // freq count (26-size)
    sort(begin(mp), end(mp));               // ascending: sabse badi freq aakhri index 25 pe
    int maxFreq = mp[25];
    int gadde = maxFreq - 1;  // ★ gaps sirf BEECH me: A _ _ A _ _ A (3 A -> 2). aakhri A ke baad
                                            // koi agla A nahi -> cooldown kisi ko nahi rokta (maxFreq
                                            //   NAHI)
    int idleSlotes = n * gadde;             // har gadde me n slot. gadda (gap) alag, slot (1 unit) alag
                                            //   e.g. [A,A,A,B,B,B] n=2:  A [_ _] A [_ _] A   -> gadde = 2, idle = 2 * 2 = 4
    for (int i = 24; i >= 0; i--)           // 24 se: 25 = maxFreq khud, use chhodo
        idleSlotes -= min(mp[i], gadde);  // ★ ek task har gadde me SIRF EK copy (2 = apna cooldown toota)
                                            //   -> max gadde slots bhar sakta; kam copies -> utne hi
                                            //   e.g. B (3 copy) aaya:  A [B _] A [B _] A   -> gadde sirf 2, B bhare min(3,2) = 2, idle 4 - 2 = 2
                                            //        teesra B gadde me nahi ghusa, aakhri A ke baad:  A B _ A B _ A B  = 6 + 2 = 8
    // ★ JAWAB = har kaam ek slot leta (tasks.size()) + jo gadde KHAALI reh gaye (idle, CPU kuch nahi karta)
    //   [A,A,A,B,B,B] n=2:  A B _ A B _ A B  ->  kaam 6 + khaali 2 = 8
    if (idleSlotes > 0)
        return tasks.size() + idleSlotes;   // kuch gap sach me KHAALI -> kaam + khaali
    return tasks.size();                    // ★ <= 0: koi gadda khaali nahi bacha (doosre kaam se bhar gaye,
                                            //   extra kaam bhi beech me ghus gaye) -> khaali 0, sirf kaam
                                            //   e.g. [A,A,B,B,C,C,D] n=1: A _ A, gadda B / C / D se bhara -> 7
}
// [A,A,A,B,B,B] n=2: gadde 2, idle 4, B bhare min(3,2)=2 -> idle 2 -> 6+2 = 8  (A B idle A B idle A B)
// length-wins: [A3,B3,C3,D2,E2] n=3 -> idle -2 -> 13
// alt: max-heap by freq + cooldown-queue (jab "actual schedule" poochein)
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-767 Reorganize String · LC-358 Rearrange String k Distance Apart



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): PARTITION LABELS, har char ka last index ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: pehle har char ka last index map me, phir end = max(end, last) badhao; tukda poora to j - i + 1 daalo, i = j + 1.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ PARTITION LABELS (LC-763)

**SAWAAL**

String s (a-z). Jitne zyada tukde ho sakein utne kaato,
shart: har character sirf EK tukde me aaye.
Har tukde ki length lautao, order me.

**Example 1**
```
Input:  s = "ababcbacadefegdehijhklij"
Output: [9,7,8]
Kyun:   "ababcbaca" | "defegde" | "hijhklij"
        a, b, c sirf pehle tukde me; d, e, f, g sirf doosre me; h, i, j, k, l sirf teesre me.
        aur chhota kaato to koi character do tukdon me bat jaata.
```

**Example 2**
```
Input:  s = "eccbbbbdec"
Output: [10]
Kyun:   e index 0 pe bhi, 8 pe bhi. c index 1 pe bhi, 9 (aakhri) pe bhi.
        to shuru se aakhir tak sab ek hi tukde me, poori string = 10.
```

**Example 3**
```
Input:  s = "abac"
Output: [3,1]
Kyun:   a index 0 aur 2 pe, to "aba" saath rehna hi chahiye. c sirf index 3 pe.
        "aba" | "c" = [3,1].
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar JUMP GAME II ka bhai (Arpan 10-Dec ne khud pakda: "is range me kitna door ja sakte, wahi chaal").
- Jump Game II me ek pahunch (end) rakhi aur chalte-chalte use aage kheencha. Yahan end kis cheez se khinchega?
- wahan end pe pahunche to ek chhalaang gini. Yahan end pe pahunche to kya gina / kaata? copy pe "ababcc" chala.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (har character ki AAKHRI jagah, tukda kam se kam wahan tak; atka tabhi neeche CODE khol)
>
> ```
> index :  0  1  2  3  4  5
> s     :  a  b  a  b  c  c                                        [4, 2]   ->  "abab" | "cc"
>
>
> STEP 1: mp(26) banao
>         poori string pe loop      ->  mp[s[i] - 'a'] = i;        (har character ki AAKHRI jagah)
>             a -> 2,  b -> 3,  c -> 5                             aage wala index purane ko dabata
>
>
> STEP 2: i = 0 se, jab tak i < n                                  (i = tukde ka shuru)
>         end = i wale ki aakhri jagah,   j = i
>             i = 0  a      end = 2
>
>         j < end tak chalo         ->  end = max(end, j wale ki aakhri jagah);
>             j = 0  a      end = max(2, 2) = 2                    phir j++
>             j = 1  b      end = max(2, 3) = 3                    b beech me aaya, end aage khiska
>             j = 2  a      end = max(3, 2) = 3                    max kyun: end peeche nahi jaata
>             j = 3         3 < 3 nahi, ruko                       < kyun: j theek end pe ruke
>
>         tukda kata                ->  ans me  j - i + 1
>                                       i = j + 1
>             3 - 0 + 1 = 4 ("abab"),   i = 4
>
>         i = 4 se phir wahi
>             i = 4  c      end = 5
>             j = 4  c      end = max(5, 5) = 5
>             j = 5         5 < 5 nahi, ruko
>             5 - 4 + 1 = 2 ("cc"),     i = 6, string khatam
>
>
> STEP 3: return ans;                                              [4, 2]
> ```
>
> - Arpan (27-Nov, "ababcc" pe): "maine waise hi seekha sab chhote wale pe".
>
> test case: s = "ababcc", pehla tukda "abab" = 4. `j <= end` likha to:
>
> - j kahan ruka?
> - `j - i + 1` kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 4 pe, yaani end + 1 pe.
> - 4 - 0 + 1 = 5, galat.
> - `j < end` pe j theek end pe rukta: 3 - 0 + 1 = 4, sahi.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: s = "ababcc"</b> (i khada, j chala, end khisaka)</summary>
>
> ```
> KADAM 1    naya tukda: i = 0, j bhi i pe
>               a     b     a     b     c     c
>               ^           ^
>               i          end
>               j
>            end = 'a' ka aakhri index = 2
>
> KADAM 2    j = 0 pe 'a'
>            end = max(2, 'a' ka aakhri 2) = 2
>
>               pehle                                 ab j++
>               a     b     a     b     c     c       a     b     a     b     c     c
>               ^           ^                         ^     ^     ^
>               i          end                        i     j    end
>               j
>            i 0 pe hi KHADA, j 0 se 1 pe
>
> KADAM 3    j = 1 pe 'b'
>            end = max(2, 'b' ka aakhri 3) = 3        end aage khisaka
>
>               pehle                                 ab j++
>               a     b     a     b     c     c       a     b     a     b     c     c
>               ^     ^     ^                         ^           ^     ^
>               i     j    end                        i           j    end
>            i 0 pe hi KHADA, j 1 se 2 pe
>
> KADAM 4    j = 2 pe 'a'
>            end = max(3, 'a' ka aakhri 2) = 3
>
>               pehle                                 ab j++
>               a     b     a     b     c     c       a     b     a     b     c     c
>               ^           ^     ^                   ^                 ^
>               i           j    end                  i                 j
>                                                                      end
>            i 0 pe hi KHADA, j 2 se 3 pe
>
>            j = end = 3, ruko.  length = j - i + 1 = 3 - 0 + 1 = 4
>            i = j + 1 = 4
>
> KADAM 5    naya tukda: i = 4, j bhi i pe
>               a     b     a     b     c     c
>                                       ^     ^
>                                       i    end
>                                       j
>            end = 'c' ka aakhri index = 5
>
> KADAM 6    j = 4 pe 'c'
>            end = max(5, 'c' ka aakhri 5) = 5
>
>               pehle                                  ab j++
>               a     b     a     b     c     c        a     b     a     b     c     c
>                                       ^     ^                                ^     ^
>                                       i    end                               i     j
>                                       j                                           end
>            i 4 pe hi KHADA, j 4 se 5 pe
>
>            j = end = 5, ruko.  length = j - i + 1 = 5 - 4 + 1 = 2
>            i = j + 1 = 6
>            i = 6, string khatam.  ans = [4, 2]
> ```
>
> </details>

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **mp pehle kyun:** tukda kahan khatam hoga, ye character ki aakhri jagah batati. Har baar aage dhoondhna na pade.
> - **max kyun:** beech ka har character apni aakhri jagah laata. Sabse door wali tak tukda jaana hi padega.
> - **end pe pahunchte hi kyun kaato:** andar ke saare character yahin khatam, aur jitni jaldi kaato utne zyada tukde.

<details open><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> partitionLabels(string s) {
    int n = s.size();
    // sabki last occurrence store karlo, bas; har char ka last dekh ke end update karo, size nikal lo
    vector<int> mp(26, -1);
    for (int i = 0; i < n; i++) {
        int index = s[i] - 'a';
        mp[index] = i;
    }
    vector<int> ans;
    int i = 0;
    while (i < n) {
        int end = mp[s[i] - 'a'];
        int j = i;
        while (j < end) {                     // ★ < : loop se bahar j theek end pe khada, tabhi length j - i + 1
                                              // ★ <= hota to j end + 1 pe nikalta: "ababcc" me pehla tukda 5, sahi 4
            end = max(end, mp[s[j] - 'a']);   // beech ka har character apna last laata, end aage khisakta
            j++;
        }
        ans.push_back(j - i + 1);
        i = j + 1;
    }
    return ans;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar JUMP GAME II (LC-45) me, "end aage kheencho" wali chaal. Neeche koi bhai nahi.

<details><summary>DRY RUN: "ababcc" (dry run ke baad khol)</summary>

```
index:   0 1 2 3 4 5
s:       a b a b c c

mp banana (har character ka AAKHRI index, aage wala purane ko overwrite karta):
  a: i=0 -> mp[a]=0 · i=2 -> mp[a]=2 -> a=2
  b: i=1 -> mp[b]=1 · i=3 -> mp[b]=3 -> b=3
  c: i=4 -> mp[c]=4 · i=5 -> mp[c]=5 -> c=5
  ant me:  a=2  b=3  c=5

tukda 1: i=0, end = mp[a] = 2
  j=0 (a):  0 < 2 -> end = max(2, mp[a]=2) = 2
  j=1 (b):  1 < 2 -> end = max(2, mp[b]=3) = 3     <- b beech me aaya, uska aakhri 3 pe, end khiska
  j=2 (a):  2 < 3 -> end = max(3, mp[a]=2) = 3
  j=3:      3 < 3 nahi -> ruko
  length = j - i + 1 = 3 - 0 + 1 = 4   ("abab"),  i = 4

tukda 2: i=4, end = mp[c] = 5
  j=4 (c):  4 < 5 -> end = max(5, 5) = 5
  j=5:      5 < 5 nahi -> ruko
  length = 5 - 4 + 1 = 2   ("cc"),  i = 6 -> khatam

ans = [4, 2]
```

</details>

**Milte-julte (mann ho to):** LC-56 Merge Intervals

<br>

<p align="center">████████████████</p>

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): HAND OF STRAIGHTS, har group sabse chhote patte se ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: map me ginti. Har group SABSE CHHOTE bache patte se shuru, kyunki usse chhota koi hai hi nahi jo use apne group me le.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ HAND OF STRAIGHTS (LC-846)

**SAWAAL**

hand[] me patton (cards) ke number diye hain. groupSize diya hai.
Saare patton ko group me baantna hai: har group me theek groupSize patte, aur number LAGAATAAR (jaise 2, 3, 4).
Koi patta bachna nahi chahiye. Ho sakta hai to true, nahi to false.

**Example 1**
```
Input:  hand = [1,2,3,6,2,3,4,7,8], groupSize = 3
Output: true
Kyun:   [1,2,3]  [2,3,4]  [6,7,8]
```

**Example 2**
```
Input:  hand = [1,2,3,4,5], groupSize = 4
Output: false
Kyun:   5 patte 4-4 me nahi bant sakte.
```

**Example 3**
```
Input:  hand = [1,1,2,3], groupSize = 2
Output: false
Kyun:   sabse chhota 1 -> [1,2]. Bache 1, 3: 1 ko 2 chahiye, wo khatam.
```

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `auto &curr = mp.begin()->first;` likha tha, `&` ke saath (22-Dec). 12/12 pass bhi ho gaya, par kismat se.
>
> **Raasta:** `[1, 2, 3]`, groupSize 3.
>
> ```
> curr = map ke andar wala 1
> i = 0     1 ki ginti 0 hui    ->  mp.erase(1)
> i = 1     mp[curr + 1]
> ```
>
> - `&` lagaya to curr apna number hai, ya map ke andar baithe 1 ka doosra naam?
> - 1 mit gaya, ab curr kisko dekh raha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Doosra naam (address).
> - Jo mit chuka usko. Kuch bhi aa sakta hai.
> - Isliye `int curr`, apni copy. Map badle, curr nahi hilta.
>
> </details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (sabse chhota patta uthao; hand copy pe likh, phir har STEP ke neeche wala group chala; atka tabhi neeche CODE khol)
>
> ```
> hand = [1,2,3,6,2,3,4,7,8],  groupSize = 3               true   ->  [1,2,3]  [2,3,4]  [6,7,8]
>
>
> STEP 1: n = hand.size()
>         n % groupSize != 0        ->  return false;      barabar bant hi nahi sakte
>             9 % 3 = 0, theek, aage chalo                 (Example 2: 5 % 4 = 1, false)
>
>
> STEP 2: map<int, int> mp                                 map kyun: sabse chhota patta pehle chahiye
>                                                          (unordered_map me order nahi hota)
>         poore hand pe loop        ->  mp[it]++;          patta -> kitni baar
>             patta :  1   2   3   4   6   7   8
>             ginti :  1   2   2   1   1   1   1
>
>
> STEP 3: jab tak mp khaali nahi
>
>         int curr = mp.begin()->first;                    sabse chhota patta = group ka shuru
>                                                          (C++ ka SYNTAX)
>                                                          int, auto & NAHI: erase pe & wala mit jaata
>                                                                  <- YAHAN FISLA THA
>
>         i = 0 se, groupSize baar loop                    group: curr, curr + 1, curr + 2 ...
>
>             mp[curr + i] == 0     ->  return false;      lagaataar wala patta nahi mila
>             mp[curr + i]--;
>             ginti 0 hui           ->  mp.erase(curr + i);
>                                                          warna begin() wahi khaali patta deta
>
>         curr = 1     group 1 2 3                         1 ki ginti 0, mita
>         bacha        patta :  2   3   4   6   7   8
>                      ginti :  1   1   1   1   1   1
>
>         curr = 2     group 2 3 4                         teeno mite
>         bacha        patta :  6   7   8
>                      ginti :  1   1   1
>
>         curr = 6     group 6 7 8                         teeno mite, mp khaali
>
>         false kab: Example 3 [1,1,2,3], groupSize 2. Pehla group 1 2, bache 1 aur 3
>         curr = 1     mp[2] == 0                          2 khatam, false
>
>
> STEP 4: return true;
> ```
>
> **`mp.begin()->first`:** `begin()` iterator deta hai, isliye `.` nahi `->`. `first` = patta, `second` = ginti.

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **sabse chhota = group ka shuru:** usse chhota koi nahi, to wo beech me aa hi nahi sakta. Yahi greedy hai.
> - **map:** key sorted rehti, `mp.begin()` = sabse chhota.

<details open><summary><b>CODE</b> (poora, teri ★ lines ke saath)</summary>

```cpp
bool isNStraightHand(vector<int> &hand, int groupSize)
{
    int n = hand.size();

    if (n % groupSize != 0)
    {
        return false;
    }

    map<int, int> mp;
    for (auto &it : hand)
    {
        mp[it]++;
    }

    while (!mp.empty())
    {
        int curr = mp.begin()->first;       // ye iterator return karta hai isliye ->
                                            // ★ int, auto & NAHI: neeche erase hote hi & wala curr mite hue ko dekhta
        for (int i = 0; i < groupSize; i++)
        {
            if (mp[curr + i] == 0)
            {
                return false;
            }

            mp[curr + i]--;
            if (mp[curr + i] <= 0)
            {
                mp.erase(curr + i);         // ★ 0 pe hatao: warna begin() wahi khaali patta dobara deta
            }
        }
    }
    return true;
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-1296 Divide Array in Sets of K Consecutive Numbers (hu-ba-hu yahi)
