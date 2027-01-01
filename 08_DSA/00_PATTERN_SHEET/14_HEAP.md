# PATTERN 14: HEAP

Baar-baar sabse chhota ya sabse bada chahiye, aur data beech me badalta rehta hai = heap.
Har sawaal me ek hi faisla: **MIN-heap ya MAX-heap, aur kyun.**

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| k-va sabse BADA / k sabse bade | MIN-heap, size k se bada hua to pop | Kth Largest |
| k sabse PAAS / k sabse chhote | MAX-heap, size k se bada hua to pop | K Closest |
| k sabse zyada baar aane wale | pehle map me ginti, phir MIN-heap {ginti, number} | Top K Frequent |
| har number sahi jagah se zyada se zyada k door | MIN-heap, size k + 1, jo nikla wo jawab me | Sort Nearly Sorted |
| baar-baar do sabse bhaari uthao, bacha wapas daalo | MAX-heap | Last Stone |
| same character paas-paas na aayein | MAX-heap {ginti, character}, har round DO nikaalo | Reorganize String |
| k sorted list jodo | MIN-heap me har list ka sirf aage wala node | Merge K Lists |
| numbers aate ja rahe, beech wala batao | DO heap: chhoti team MAX-heap, badi team MIN-heap | Median |
| sabse chhota uthao, uske padosi hatao | MIN-heap {value, index} + `vis` | Throttling |

Heap NAHI: do SORTED array ka median = 07 BINARY SEARCH. BST ka k-va chhota = 12 TREES (inorder khud sorted hai).

---

## 1. KTH LARGEST ELEMENT IN AN ARRAY ([LC-215](https://leetcode.com/problems/kth-largest-element-in-an-array/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + k · **LAUTANA:** k-va sabse bada number (sirf EK)

```
Input:  nums = [3, 2, 1, 5, 6, 4], k = 2
Output: 5        (bade se gino: 6, 5)
```

**Pehchaan:** "k-va sabse bada" = k sabse bade bacha ke rakho. Jo bahar phenkna hai wo top pe chahiye,
aur bahar CHHOTA jaata hai. Isliye MIN-heap. Ulta lagta hai, yahi yaad rakhna hai.

**TEMPLATE** (yahi soch aage K Closest, Top K Frequent, Sort Nearly Sorted me: daalo, size bada to top bahar)

```diff
- priority_queue<int, vector<int>, greater<int>> pq;       MIN-heap. Sirf priority_queue<int> = MAX-heap
  for (auto &it : nums)
      pq.push(it);                             pehle daalo, phir size dekho
      if (pq.size() > k)                       k se bada hote hi top bahar
          pq.pop();
  return pq.top();                             k bade me se sabse chhota = k-va sabse bada
```

**Ye laal kyun:** "sabse BADA" padh ke haath MAX-heap likhta hai. Par pop top ko phenkta hai, aur phenkna chhota hai.

```
aaya     heap (top pehle)      bahar
 3       3
 2       2 3
 1       1 2 3                  1
 5       2 3 5                  2
 6       3 5 6                  3
 4       4 5 6                  4
ant me   5 6                    top = 5
```

Size k hi kyun: 10 lakh number me top 10 chahiye to heap me 10 hi rehte, 10 lakh nahi.

[CODE](../14_HEAP/02_kth_largest.cpp)

---

## 2. K CLOSEST POINTS TO ORIGIN ([LC-973](https://leetcode.com/problems/k-closest-points-to-origin/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** [x, y] point + k · **SHART:** origin (0, 0) ke sabse paas wale · **LAUTANA:** k point ki LIST, order kuch bhi

```
Input:  points = [[3,3], [5,-1], [-2,4]], k = 2
Output: [[3,3], [-2,4]]        (doori: 18, 26, 20.  26 wala bahar)
```

**Pehchaan:** "k sabse paas" = k sabse CHHOTI doori bachani hain, to bahar BADI doori jaaye = MAX-heap.
Point (x, y) dekh ke grid / BFS mat socho, yahan koi grid nahi hai.

**TEMPLATE** (soch KTH LARGEST ki, heap ulta)

```
priority_queue<pair<int, vector<int>>> maxHeap;          Kth Largest me MIN tha. Yahan MAX: door wala top pe

for i = 0 se points.size() - 1
    x = points[i][0],  y = points[i][1]
    maxHeap.push({x * x + y * y, points[i]});            {doori, point}. Doori PEHLE: pair pehle hisse pe tulna karta
                                                         sqrt nahi chahiye, order wahi rehta
    if (maxHeap.size() > k)
        maxHeap.pop();                                   sabse door wala bahar

while (maxHeap.size() > 0)                               sirf top nahi, heap ke saare point
    ans.push_back(maxHeap.top().second);                 second = point
    maxHeap.pop();
return ans;
```

sqrt karke int me rakhte to [3,3] ka 18 aur [-2,4] ka 20, dono 4 ban jaate. Kaun paas hai, pata hi nahi chalta.

[CODE](../14_HEAP/08_k_closest_points.cpp)

---

## 3. TOP K FREQUENT ELEMENTS ([LC-347](https://leetcode.com/problems/top-k-frequent-elements/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + k · **SHART:** jo sabse zyada BAAR aate hain · **LAUTANA:** k number ki LIST (ginti nahi), order kuch bhi

```
Input:  nums = [1, 1, 1, 2, 2, 3], k = 2
Output: [1, 2]        (1 teen baar, 2 do baar, 3 ek baar)
```

**Pehchaan:** "k sabse zyada" = Kth Largest hi, bas tulna number pe nahi, uski GINTI pe. Ginti pehle map se.

**TEMPLATE** (soch KTH LARGEST ki, tulna ginti pe)

```
for (int i = 0; i < nums.size(); i++)
    mp[nums[i]]++;                           pehle ginti

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
for (auto &it : mp)                          loop ab nums pe nahi, map pe
    minHeap.push({it.second, it.first});     {ginti, number}. Map me number pehle tha, heap me ginti PEHLE
    if (minHeap.size() > k)                  k = kitne number lautane hain. Ginti ki had nahi
        minHeap.pop();
while (!minHeap.empty())
    int tp = minHeap.top().second;           second = number
    minHeap.pop();
    ans.push_back(tp);
return ans;
```

```
map:  1 -> 3,  2 -> 2,  3 -> 1
heap me {3, 1}  {2, 2}  {1, 3} gaye.  Size 3 > 2, sabse kam ginti wala {1, 3} bahar.  Bache 1 aur 2
```

[CODE](../14_HEAP/06_top_k_frequent.cpp)

---

## 4. SORT NEARLY-SORTED (k-sorted) ARRAY ([GFG](https://www.geeksforgeeks.org/problems/nearly-sorted-1587115620/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + k, har number apni sahi (sorted) jagah se zyada se zyada k index door · **LAUTANA:** poora sorted array

```
Input:  arr = [6, 5, 3, 2, 8, 10, 9], k = 3
Output: [2, 3, 5, 6, 8, 9, 10]
```

**Pehchaan:** index 0 ka sahi number zyada se zyada index k pe baitha hoga, yaani pehle k + 1 number me hi hai.
To k + 1 ka MIN-heap rakho: uska top hamesha agla sahi number.

**TEMPLATE** (heap wahi KTH LARGEST wala MIN-heap)

```
pq = MIN-heap

for (int i = 0; i < arr.size(); i++)
    pq.push(arr[i]);
    if (pq.size() > k + 1)                   k ki jagah k + 1
        int tp = pq.top();
        pq.pop();
        ans.push_back(tp);                   Kth Largest me nikla hua phenk dete the. Yahan wahi jawab hai
while (!pq.empty())                          loop ke baad jo heap me bacha, wo bhi chhote se bade nikaalo
    int tp = pq.top();
    pq.pop();
    ans.push_back(tp);
return ans;
```

```
k = 3      6 5 3 2 gaye, size 4.     8 aaya, size 5 > 4:  top 2 nikla.     ans  2
           10 aaya:  3 nikla.        9 aaya:  5 nikla.                     ans  2 3 5
           bacha 6 8 9 10                                                  ans  2 3 5 6 8 9 10

">= k" pe nikaalte to 6 5 3 aate hi 3 nikal jaata, jabki 2 abhi aaya hi nahi tha.
```

**Chaaron ek nazar me**

| | Kth Largest | K Closest | Top K Frequent | Sort Nearly Sorted |
|---|---|---|---|---|
| heap | MIN | MAX | MIN | MIN |
| andar kya | number | {doori, point} | {ginti, number} | number |
| kab pop | size > k | size > k | size > k | size > k + 1 |
| nikla hua | phenko | phenko | phenko | jawab me daalo |
| jawab | top | heap ke saare | heap ke saare | nikle hue + bache hue |

[CODE](../14_HEAP/04_sort_nearly_sorted.cpp)

---

## 5. LAST STONE WEIGHT ([LC-1046](https://leetcode.com/problems/last-stone-weight/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** patthar ke wazan · **SHART:** har baari do sabse BHAARI takraate, barabar to dono khatam, warna farak jitna bachta · **LAUTANA:** aakhir me bache patthar ka wazan, koi na bache to 0

```
Input:  stones = [3, 7, 2]
Output: 2        (7, 3 -> 4.   4, 2 -> 2)
```

**Pehchaan:** "do sabse bhaari" baar-baar, aur beech me naya patthar (farak) wapas aata hai.
Sort ek baar ka kaam hai, yahan har baari set badalta hai. Isliye MAX-heap.

**TEMPLATE**

```
priority_queue<int> pq;                      MAX-heap
for (int i = 0; i < stones.size(); i++)
    pq.push(stones[i]);
while (pq.size() > 1)                        takraane ko do chahiye
    int x = pq.top();  pq.pop();
    int y = pq.top();  pq.pop();
    int diff = abs(y - x);
    if (diff > 0)                            barabar the to 0: dono khatam, kuch wapas nahi
        pq.push(diff);
return pq.empty() ? 0 : pq.top();            empty PEHLE poochho: [2, 2] me sab khatam, khaali ka top() crash
```

[CODE](../14_HEAP/01_last_stone_weight.cpp)

---

## 6. REORGANIZE STRING ([LC-767](https://leetcode.com/problems/reorganize-string/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string · **SHART:** character ka order badlo, koi do paas-paas wale same na hon · **LAUTANA:** aisa koi bhi EK order (nayi string), na ban sake to ""

```
Input:  s = "aab"          Output: "aba"
Input:  s = "aaab"         Output: ""        (teen a ke beech do diwaar chahiye, b ek hi hai)
```

**Pehchaan:** jo character sabse zyada hai use sabse zyada diwaar chahiye, to wahi pehle lagao = MAX-heap {ginti, character}.
Chaal LAST STONE jaisi: do nikaalo, kaam karo, jo bacha wo wapas.

**TEMPLATE**

```
for (auto &it : s) mp[it]++;
priority_queue<pair<int, char>> maxHeap;             {ginti, character}. Ginti PEHLE
for (auto &it : mp) maxHeap.push({it.second, it.first});

while (maxHeap.size() > 1)                           har round DO alag character ek saath
    auto it1 = maxHeap.top();  maxHeap.pop();
    auto it2 = maxHeap.top();  maxHeap.pop();
    ans += it1.second;
    ans += it2.second;
    it1.first -= 1;
    it2.first -= 1;
    if (it1.first >= 1) maxHeap.push(it1);           0 bacha to wapas mat daalo
    if (it2.first >= 1) maxHeap.push(it2);

if (!maxHeap.empty())                                ek akela bacha ho sakta hai
    if (maxHeap.top().first > 1) return "";          akele ki ginti 2 ya zyada: wo aapas me chipkenge hi
    else ans += maxHeap.top().second;
return ans;
```

**Har round DO kyun, ek kyun nahi**

```
"abb"   heap {2, b} {1, a}
ek nikaal ke turant wapas :  b laga, {1, b} wapas.  Agla top phir {1, b} nikla ({1, a} se bada):  "bb"
do saath                  :  b aur a saath nikle, "ba".  Phir akela {1, b}: "bab"

"aab"   :  a, b nikle "ab",  {1, a} wapas.  Akela {1, a}, ginti 1:        "aba"
"aaab"  :  a, b nikle "ab",  {2, a} wapas.  Akela {2, a}, ginti 2 > 1:    ""
```

[CODE](../14_HEAP/07_reorganize_string.cpp)

---

## 7. MERGE K SORTED LISTS ([LC-23](https://leetcode.com/problems/merge-k-sorted-lists/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** k sorted linked list · **SHART:** sabko jod ke EK sorted list · **LAUTANA:** naya head

```
Input:  1 -> 4 -> 5
        1 -> 3 -> 4
        2 -> 6
Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6
```

**Pehchaan:** "linked list" sun ke Linked List pattern pe mat jao. List yahan sirf data hai.
Asli kaam: k cheezon me se baar-baar sabse CHHOTA uthana = MIN-heap.

**TEMPLATE** (dummy + tail wahi hai jo 08 LINKED LIST ke Merge Two me tha)

```diff
  struct Compare
      bool operator()(ListNode *a, ListNode *b)
-         return a->val > b->val;

  priority_queue<ListNode *, vector<ListNode *>, Compare> minHeap;
  for (auto &l : lists)
      if (l) minHeap.push(l);                      har list ka sirf PEHLA node. Khaali list ka head NULL hai:
                                                   use daala to Compare me NULL ka val, crash
  ListNode *dummy = new ListNode(0);
  ListNode *tail = dummy;
  while (!minHeap.empty())
      ListNode *curr = minHeap.top();
      minHeap.pop();
      tail->next = curr;
      tail = curr;
      if (curr->next)                              list khatam ho gayi ho to NULL mat daalo
          minHeap.push(curr->next);                USI list ka agla node
  return dummy->next;
```

**Ye laal kyun:** sort me `a < b` likhne se chhota pehle aata hai. Heap me wahi `<` likho to MAX-heap ban jaata hai.
Heap ka comparator ulta chalta hai: **b ko dekho, b jaisa hai wahi top pe.**

```
return a->val > b->val;        b chhota wala        MIN-heap        (yahan yahi chahiye)
return a->val < b->val;        b bada wala          MAX-heap        1 1 2 ki jagah pehle 2 nikalta

Compare na do to heap pointer ka ADDRESS milata hai, val nahi.
```

**Do shart ho (marks bade pehle, barabar pe naam ABC): sort aur heap me ulta likho**

```
sort  :  if (a.second != b.second) return a.second > b.second;      jo pehle chahiye wahi likho
         return a.first < b.first;

heap  :  if (a.second != b.second) return a.second < b.second;      DONO shart ulti (b ko dekho)
         return a.first > b.first;

ravi 5, amit 9, zoya 9, bala 5   ->   amit zoya bala ravi           dono se yahi
sort wala hi heap me daal diya   ->   ravi bala zoya amit           poora ulta
```

**Har list ka ek hi node kyun**

```
heap {1, 1, 2}     1 nikla (list 1 ka), uska agla 4 andar          heap {1, 2, 4}
                   1 nikla (list 2 ka), uska agla 3 andar          heap {2, 3, 4}
                   2 nikla (list 3 ka), uska agla 6 andar          heap {3, 4, 6}
```

Har list sorted hai, to uska aage wala hi us list ka sabse chhota hai. Heap me kabhi k se zyada node nahi.

[CODE](../14_HEAP/03_merge_k_lists.cpp)

---

## 8. FIND MEDIAN FROM DATA STREAM ([LC-295](https://leetcode.com/problems/find-median-from-data-stream/))

> $\color{orange}{\textbf{MAANGTA}}$ · **BANANA:** addNum, findMedian · **SHART:** number ek-ek karke aate hain · **LAUTANA:** findMedian pe ab tak aaye saare number ka median (odd ginti: beech wala, even: beech ke do ka average)

```
Input:  addNum 5, 15, 1, 3  ->  findMedian()
Output: 4.0        (sorted 1 3 5 15, beech ke do 3 aur 5)
```

**Pehchaan:** beech wala chahiye aur number aate ja rahe hain. Sorted list ko beech se do team me kaato:
chhoti team ka SABSE BADA aur badi team ka SABSE CHHOTA, yahi do beech ke hain. Dono top pe chahiye = do heap.

**TEMPLATE**

```
priority_queue<double> maxHeap;                                      CHHOTI team. top = unme sabse bada
priority_queue<double, vector<double>, greater<double>> minHeap;     BADI team.   top = unme sabse chhota

addNum(num):
    if (maxHeap.empty() || maxHeap.top() >= num)     empty PEHLE, warna khaali ka top() crash
        maxHeap.push(num);                           chhoti team ke border se chhota ya barabar: chhoti team
    else
        minHeap.push(num);

    if (maxHeap.size() < minHeap.size())             niyam: maxHeap barabar ya EK zyada. Number kisi bhi
        double it = minHeap.top();                   team me gaya ho sakta, isliye dono taraf ki jaanch
        minHeap.pop();
        maxHeap.push(it);
    else if (maxHeap.size() > minHeap.size() + 1)
        double it = maxHeap.top();
        maxHeap.pop();
        minHeap.push(it);

findMedian():
    if (maxHeap.size() == minHeap.size())
        return (maxHeap.top() + minHeap.top()) / 2.0;        even: dono border ka average
    return maxHeap.top();                                    odd: extra hamesha maxHeap me
```

**Naam pe mat jao: maxHeap me CHHOTE rehte hain**

```
aaya     maxHeap (chhoti team)     minHeap (badi team)      median
 5        5                                                   5
15        5                         15                        (5 + 15) / 2 = 10
 1        5 1                       15                        5
 3        5 3 1                     15                        size 3 aur 1, farak 2: top 5 udhar bhejo
          3 1                       5 15                      (3 + 5) / 2 = 4
```

[CODE](../14_HEAP/05_median_from_data_stream.cpp)

---

## 9. THROTTLING: sabse chhota uthao, padosi hatao (Amazon OA)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **SHART:** har baar bache hue me sabse chhota uthao (barabar to chhota index), phir wo aur uske dono padosi (i - 1, i + 1) hatao · **LAUTANA:** uthaye hue number ka kul jod

```
index:  0  1  2  3  4  5
val  :  4  2  9  1  7  3
Output: 6        (1 uthaya, 9 aur 7 hate.   2 uthaya, 4 hata.   3 uthaya.)
```

**Pehchaan:** "baar-baar sabse chhota" = MIN-heap. Par heap ke BEECH se padosi nikaal nahi sakte,
isliye hata hua `vis` me likho, aur jab wo top pe aaye tab chhod do.
Burst Balloons jaisa lagta hai par wo nahi: yahan niyam tay hai (hamesha sabse chhota), chunna kuch nahi, to DP nahi.

**TEMPLATE**

```
vector<bool> vis(n, false);
long long ans = 0;
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;      MIN-heap
for (int i = 0; i < n; i++)
    pq.push({responseTimes[i], i});          {value, index}. Barabar value pe pair chhota index pehle deta

while (!pq.empty())
    int index = pq.top().second;
    pq.pop();
    if (vis[index] == false)                 hata hua top pe aaya to bas chhod do
        ans += responseTimes[index];
        vis[index] = true;                   khud bhi
        if (index - 1 >= 0) vis[index - 1] = true;
        if (index + 1 < n) vis[index + 1] = true;
return ans;
```

```
nikla {value, index}      kiya
{1, 3}                    liya, ans 1.   index 2 aur 4 hate
{2, 1}                    liya, ans 3.   index 0 aur 2 hate
{3, 5}                    liya, ans 6.   index 4 pehle se hata
{4, 0}  {7, 4}  {9, 2}    teeno hate hue, chhode
```

Padosi hamesha ASLI index wale (i - 1, i + 1). Bache hue numbers me naye padosi nahi bante.

[CODE](../14_HEAP/09_throttling_min_remove_neighbours.cpp)
