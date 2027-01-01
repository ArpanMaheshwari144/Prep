# PATTERN 15: INTERVALS

[start, end] diye hon to do hi raaste hain: ya to SORT karke har ek ko pichhle se milao,
ya har cheez ka "kab se, kab tak" time ki line pe + aur - likh ke gino ki EK WAQT PE KITNE hain.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| takraane wale jod do | sort, phir `ans.back()` se milao | Merge Intervals |
| koi do takraate hain? haan / na | wahi, takraav mila to `return false` | Meeting Rooms |
| sorted list me ek naya daalo | sort nahi. Pehle wale, takraane wale, baad wale | Insert Interval |
| ek SAATH kitne / kam se kam kitne kamre | ordered map: shuru pe `+1`, khatam pe `-1` | Meeting Rooms II |
| kam se kam kitne group, dono sire shaamil | wahi map, bas `-1` ab `end + 1` pe | Min Groups |
| kab se kab tak kitne log, capacity paar hui? | wahi map: `+= count`, `-= count` | Car Pooling |
| first se last tak har ek me itna jodo | map ki jagah array, minus `end + 1` pe | Flight Bookings |

Yahan NAHI: "kam se kam kitne HATAO ki koi na takraaye" = 18 GREEDY (chhota end rakho).
Capacity shabd dekh ke binary search mat socho: wo tab, jab cheezein KRAM me D hisson me baantni hon (Ship).

---

# PARIVAAR 1: takraav dekho (1 se 3)

## 1. MERGE INTERVALS ([LC-56](https://leetcode.com/problems/merge-intervals/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** [start, end] interval · **SHART:** jo aapas me takraate hain (ya bas chhoote hain) unhe jod ke ek karo · **LAUTANA:** jude hue interval ki LIST

```
Input:  [[1,3], [2,6], [8,10], [15,18]]
Output: [[1,6], [8,10], [15,18]]
```

**Pehchaan:** start ke order me laga do, to har naya interval sirf jawab ke AAKHRI wale se takra sakta hai.

**TEMPLATE** (yahi aage Meeting Rooms me copy hoga)

```
sort(begin(intervals), end(intervals));              start ke order me. Iske bina "aakhri se milao" nahi chalta
ans.push_back(intervals[0]);
for (int i = 1; i < intervals.size(); i++)
    if (ans.back()[1] >= intervals[i][0])            aakhri ka END >= naye ka START. Chhoone wale bhi jude
        ans.back()[1] = max(ans.back()[1], intervals[i][1]);
    else
        ans.push_back(intervals[i]);
return ans;
```

**`ans.back()` se kyun, aur `max` kyun**

```
[1,10]  [2,3]  [4,5]

ans = [1,10]
[2,3]  :  10 >= 2, jud gaya.   end = max(10, 3) = 10.     max na ho to end 3 ho jaata, [1,3]
[4,5]  :  10 >= 4, jud gaya.   end = max(10, 5) = 10.     ans = [1,10]

pichhle INDEX se milate (intervals[i - 1]) to [4,5] ko [2,3] se milate: 3 >= 4 nahi, [4,5] alag nikal jaata.
```

[CODE](../15_INTERVALS/01_merge_intervals.cpp)

---

## 2. MEETING ROOMS (LC-252 Premium hai, iska [GFG](https://www.geeksforgeeks.org/problems/attend-all-meetings/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** meeting ke [start, end] · **SHART:** koi do meeting na takraayein (chhoona chalega) · **LAUTANA:** EK insaan saari attend kar sakta? haan / na

```
Input:  [[0,30], [5,10], [15,20]]
Output: false        (5-10 tab shuru hui jab 0-30 chal rahi thi)
```

**Pehchaan:** Merge hi hai. Bas takraav milte hi jodna nahi, jawab de dena hai.

**Upar MERGE copy kar, bas:**

```diff
  if (intervals.empty()) return true;              sort se pehle. Khaali list pe intervals[0] crash
  sort(intervals.begin(), intervals.end());
  ans.push_back(intervals[0]);
  for (int i = 1; i < intervals.size(); i++)
-     if (intervals[i][0] < ans.back()[1])
          return false;                            jodne ki jagah
      else
          ans.push_back(intervals[i]);
  return true;                                     poora ghoom liya, takraav nahi mila
```

**Ye laal kyun:** Merge me chhoone wale bhi takraav the (`>=`). Yahan chhoona takraav NAHI hai (`<`).
Copy karte waqt barabar wala chupke se saath aa jaata hai.

```
[1,5]  [5,10]        ek 5 pe khatam, doosri 5 pe shuru

Merge         :  5 >= 5  haan    jodna hai:  [1,10]
Meeting Rooms :  5 <  5  nahi    takraav nahi, insaan dono me baith sakta:  true
                 5 <= 5 likhte to false aata, galat
```

[CODE](../15_INTERVALS/02_meeting_rooms.cpp)

---

## 3. INSERT INTERVAL ([LC-57](https://leetcode.com/problems/insert-interval/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** pehle se SORTED interval, aapas me takraate nahi + ek newInterval · **SHART:** naya daalo, takraaye to jod do · **LAUTANA:** naye interval ki LIST

```
Input:  intervals = [[1,3], [6,9]],  newInterval = [2,5]
Output: [[1,5], [6,9]]
```

**Pehchaan:** list pehle se sorted hai, to sort nahi. Purane teen tarah ke hain:
naye se PEHLE khatam, naye se TAKRAAYE, naye ke BAAD shuru. (Unsorted milti to pehle sort, phir Merge.)

**TEMPLATE**

```diff
  int count = 0;                                       kitne purane nipat gaye
  for (int i = 0; i < intervals.size(); i++)
      if (intervals[i][1] < newInterval[0])            purane ka END < naye ka START: naye se pehle khatam
          ans.push_back(intervals[i]);                 purana jaayega. Naya abhi nahi: wo aur bada ho sakta
-     else if (intervals[i][0] > newInterval[1])
          break;                                       sorted hai, aage ke sab bhi baad me hi honge
      else                                             takraaya: naye ko bada karo
          newInterval[0] = min(newInterval[0], intervals[i][0]);
          newInterval[1] = max(newInterval[1], intervals[i][1]);
      count++;                                         break wala yahan tak nahi aata, wo gina nahi gaya
  ans.push_back(newInterval);                          loop ke BAAD, ek hi baar
  for (int i = count; i < intervals.size(); i++)       jo bache (break wala aur uske aage)
      ans.push_back(intervals[i]);
  return ans;
```

**Ye laal kyun:** "naye ke baad" ka matlab purane ka START naye ke end ke baad. Upar wali shart me `[1]` (END) dekha tha,
to haath yahan bhi `[1]` likh deta hai.

```
intervals = [[1,5]],  newInterval = [2,3]          sahi jawab [[1,5]]

[0] START dekha :  1 > 3 nahi.  Takraaya, naya = [min(2,1), max(3,5)] = [1,5].       [[1,5]]
[1] END dekha   :  5 > 3 haan, break.  [1,5] ko "baad wala" maan liya.               [[2,3], [1,5]]   galat
```

**Dono shart me barabar nahi (`<` aur `>`)**

```
[[1,2]] + [2,5] :   2 < 2 nahi, 1 > 5 nahi.  Takraaya, [1,5].     Chhoone wale yahan bhi judte hain
```

**Teeno ek nazar me**

| | Merge | Meeting Rooms | Insert |
|---|---|---|---|
| sort | haan | haan | nahi, pehle se sorted |
| kisse milao | `ans.back()` | `ans.back()` | `newInterval` |
| chhoone wale ([1,5] [5,10]) | jud jaate (`>=`) | takraav nahi (`<`) | jud jaate (`<` aur `>` dono me barabar nahi) |
| takraav pe | end = `max` | `return false` | naya = `min`, `max` |

[CODE](../15_INTERVALS/03_insert_interval.cpp)

---

# PARIVAAR 2: LINE SWEEP, shuru pe + aur khatam pe - (4 se 7)

## 4. MEETING ROOMS II (LC-253 Premium hai, iska [GFG](https://www.geeksforgeeks.org/problems/attend-all-meetings-ii/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** meeting ke start[] aur end[] · **SHART:** ek ka end = doosri ka start to wahi room chal jaata · **LAUTANA:** sabse kam kitne room, taaki ek WAQT pe chal rahi sab meeting baith jaayein

```
Input:  start = [2, 9, 6],  end = [4, 12, 10]        (meetings [2,4]  [9,12]  [6,10])
Output: 2        (9 pe [6,10] aur [9,12] dono chal rahi)
```

**Pehchaan:** "kitne kamre" = ek SAATH zyada se zyada kitni chal rahi. Har meeting ka "kab se, kab tak" diya hai,
to time ki line pe shuru pe +1, khatam pe -1 likho. Chalta jod = us pal kitni chal rahi.
Sort + count++ wala greedy yahan nahi: wo "kitne HATAO" ke liye hai (LC-435).

**TEMPLATE** (yahi aage Car Pooling aur Flight Bookings me copy hoga)

```
map<int, int> mp;                            time -> us pal ka + / -.  ORDERED map: time khud chhote se bade
for (int i = 0; i < n; i++)                  milta hai. unordered_map me order hi nahi, chalta jod bekaar
    mp[start[i]]++;                          shuru: ek room bhara
    mp[end[i]]--;                            khatam: ek room khaali. End PE hi, end + 1 pe nahi

int overlap = 0, maxOverlap = 0;
for (auto &it : mp)
    overlap += it.second;                    is pal kitni chal rahi
    if (overlap > maxOverlap)
        maxOverlap = overlap;                sabse zyada ek saath = utne room
return maxOverlap;
```

**Chalta jod**

```
time        2    4    6    9   10   12
mp[time]   +1   -1   +1   +1   -1   -1
overlap     1    0    1    2    1    0          maxOverlap = 2

[1,5] [5,10] :  mp[5] me -1 aur +1 dono, jod 0.  Pehle khaali hua, phir bhara: ek hi room.   jawab 1
```

[CODE](../15_INTERVALS/04_meeting_rooms_2.cpp)

---

## 5. DIVIDE INTERVALS INTO MINIMUM NUMBER OF GROUPS ([LC-2406](https://leetcode.com/problems/divide-intervals-into-minimum-number-of-groups/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** intervals, dono sire shaamil · **SHART:** ek group me koi do takraayein nahi, ek number bhi common = takraav · **LAUTANA:** kam se kam kitne group

```
Input:  [[5,10],[6,8],[1,5],[2,3],[1,10]]
Output: 3
```

**Upar MEETING ROOMS II copy kar, bas pehla loop:**

```
for (auto &it : intervals)                   start[] end[] alag nahi diye, har it = [start, end]
    start = it[0],  end = it[1]
    mp[start]++;
    mp[end + 1]--;                           [1,5] me 5 tak andar hi baitha hai, gaya 6 pe.
                                             Isliye [1,5] aur [5,8] alag group

overlap wala hissa jaisa ka taisa            maxOverlap = kitne group
```

Aage FLIGHT BOOKINGS me bhi yahi `end + 1`: 5 tak booking = flight 5 bhi bhari.

[CODE](../15_INTERVALS/07_min_groups_intervals.cpp)

---

## 6. CAR POOLING ([LC-1094](https://leetcode.com/problems/car-pooling/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** trips [log, from, to] + capacity · **SHART:** gaadi sirf aage, log `from` km pe chadhte, `to` km pe utarte, kabhi capacity se zyada nahi · **LAUTANA:** sab trip ho jaayengi? haan / na

```
Input:  trips = [[2,1,5], [3,3,7]],  capacity = 4
Output: false        (3 se 5 km ke beech 2 + 3 = 5 log)
```

**Pehchaan:** har trip ka "kab se, kab tak" diya hai, aur poocha hai EK WAQT PE KITNE log = map me + aur -.
Capacity shabd binary search ki taraf kheenchta hai. Wo yahan nahi: yahan kuch baantna nahi, bas ginna hai.

**Upar MEETING ROOMS II copy kar, bas:**

```
int count = trips[i][0];                     trip me count PEHLE hai: [log, from, to]
int start = trips[i][1];
int end = trips[i][2];
mp[start] += count;                          ++ ki jagah: ek nahi, count log chadhe
mp[end] -= count;                            -- ki jagah. `to` pe hi utre

overlap += it.second;
if (overlap > capacity)                      maxOverlap ki jagah: paar hote hi jawab
    return false;
return true;                                 loop ke BAAD
```

**Pehle utro, phir chadho**

```
km          1    3    5    7
mp[km]     +2   +3   -2   -3
overlap     2    5    3    0            5 > 4, false

[[2,1,5], [3,5,7]], capacity 3 :   mp[5] = -2 + 3 = +1.   overlap  2, 3, 0.   Kabhi 3 se zyada nahi, true
5 km pe 2 utre aur 3 chadhe. Dono ek hi khaane me jude, to utarne wale pehle hi ghat gaye.
```

[CODE](../15_INTERVALS/05_car_pooling.cpp)

---

## 7. CORPORATE FLIGHT BOOKINGS ([LC-1109](https://leetcode.com/problems/corporate-flight-bookings/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n flight (1 se n) + booking [first, last, seats] · **SHART:** first se last tak HAR flight me itni seat · **LAUTANA:** naya array, har flight ki kul seat

```
Input:  n = 5,  bookings = [[1,2,10], [2,3,20], [2,5,25]]
Output: [10, 55, 45, 25, 25]
```

**Pehchaan:** "is range ke har ek me itna jodo" = range ke shuru pe +, range ke baad -. Phir chalta jod hi har flight ka jawab.
Flight number chhote hain (1 se n), isliye map nahi, seedha array.

**Upar CAR POOLING copy kar, bas:**

```diff
  vector<int> diff(n + 2);                     map ki jagah array. n + 2: end + 1 sabse bada n + 1 ho sakta
  int cummSum = 0;
  for (auto &it : bookings)
      int start = it[0];
      int end = it[1];
      int count = it[2];                       Car Pooling me count PEHLE tha. Yahan AAKHIR me
      diff[start] += count;
-     diff[end + 1] -= count;
  for (int i = 1; i <= n; i++)                 flight 1 se n. diff[n + 1] sirf minus rakhne ko hai
      cummSum += diff[i];
      ans.push_back(cummSum);                  max ya false nahi: har flight ka chalta jod hi jawab
  return ans;
```

**Ye laal kyun:** Meeting Rooms II aur Car Pooling me minus `end` pe tha. Yahan `end + 1` pe, MIN GROUPS (5) jaisa.

```
Meeting / Car :  5 pe khatam = 5 pe jagah KHAALI.           minus end pe
Flight        :  5 tak booking = flight 5 bhi BHARI.        minus end + 1 pe

index       1     2     3     4     5     6
diff      +10   +45   -10   -20     0   -25
cummSum    10    55    45    25    25               sahi

diff[end] pe ghatate :   10   45   25   25    0     har booking ki aakhri flight chhoot gayi
```

**Teeno ek nazar me**

| | Meeting Rooms II | Car Pooling | Flight Bookings |
|---|---|---|---|
| kisme likha | `map` | `map` | array `diff(n + 2)` |
| shuru pe | `++` | `+= count` | `+= count` |
| minus kahan | `end` | `end` | `end + 1` |
| count kahan | - | `trips[i][0]` (pehle) | `it[2]` (aakhir me) |
| jawab | sabse bada chalta jod | capacity paar hui to false | har flight ka chalta jod |

[CODE](../15_INTERVALS/06_corporate_flight_bookings.cpp)
