# PATTERN 6: STACK

Stack = jo sabse BAAD me aaya, wahi sabse PEHLE chahiye.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| har number ka agla / pichhla bada ya chhota | BAAP template (for + while) | Next Greater, Next Smaller, Previous Smaller |
| kitne din baad garam din | baap, ans me doori | Daily Temperatures |
| gol array | baap, 2n chakkar + `i % n` | Next Greater II |
| bars ka sabse bada rectangle | Next Smaller + Previous Smaller, phir width | Histogram |
| 0 / 1 matrix me sirf 1 ka rectangle | har row pe Histogram | Maximal Rectangle |
| HAR subarray ke min ka sum | Next Smaller + Previous Smaller, phir ginti | Sum of Subarray Minimums |
| daam ek-ek aata, peeche kitne din kam ya barabar | stack me {price, span} | Stock Span |
| bracket ki jodi sahi hai? | khula push, band aaya to top se milao | Valid Parentheses |
| sirf ( ), kitne jodne padenge | stack nahi, do ginti | Min Add |
| O(1) me min bhi chahiye | stack me {val, ab tak ka min} | Min Stack |
| stack se queue banao | do stack, palto | Queue using Stacks |
| operator number ke BAAD aata | number push, operator pe do nikaalo | Reverse Polish |
| gaadiyan, overtake nahi, kitne fleet | paas wali pehle, waqt ka stack | Car Fleet |
| line me + aur - takraate | naya aaya top se bhidta | Asteroid Collision |
| k digit hatao, sabse chhota number | bada top hatao, k ki had tak | Remove K Digits |

**Stack nahi:** paani bharna (Trapping) = two pointer. Bracket BANANE hon (Generate Parentheses) = backtracking.

---

## 1. NEXT GREATER ELEMENT (BAAP)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **LAUTANA:** naya array: har number ke RIGHT me pehla usse BADA, uski VALUE. Na mile to -1

```
Input:  nums = [4, 5, 2, 10, 8]
Output: [5, 10, 10, -1, -1]
```

**Pehchaan:** "har ek ka agla bada". Jinka jawab abhi nahi mila unhe kahin RAKHNA padega,
aur jo sabse baad me rakha uska jawab sabse pehle milta hai = stack.

**Stack me:** INDEX. Value rakhte to pata hi nahi chalta `ans` me kahan likhna hai.

**TEMPLATE** (for + while. Neeche ke 9 sawaal isi se bante hain)

```
vector<int> ans(nums.size(), -1);            -1: jise bada mila hi nahi, wo -1 hi rahe
stack<int> st;                               INDEX

for (int i = 0; i < nums.size(); i++)        seedha loop: jawab RIGHT me hai, wo baad me aayega
    while (!st.empty() && nums[st.top()] < nums[i])      top chhota, aaya hua bada: top ko jawab mil gaya
        int topp = st.top();                 pehle bachao, pop ke baad top badal jaata
        st.pop();
        ans[topp] = nums[i];                 jawab TOP ka hai, ans[i] nahi
    st.push(i);                              while ke BAAD, har number. Chhota ho tab bhi: uska jawab aage milega

return ans;
```

**`while` kyun, `if` kyun nahi**

```
index :   0    1    2    3    4
nums  :   4    5    2   10    8

i         stack       top < aaya ?
0 (4)     [ ]         khaali                                         push, [0]
1 (5)     [0]         4 < 5  haan      ans[0] = 5                    push, [1]
2 (2)     [1]         5 < 2  nahi      5 abhi intezaar kare          push, [1 2]
3 (10)    [1 2]       2 < 10 haan      ans[2] = 10
          [1]         5 < 10 haan      ans[1] = 10                   push, [3]
4 (8)     [3]         10 < 8 nahi                                    push, [3 4]

i = 3 pe if hota to sirf 2 nikalta, 5 reh jaata.   10 aur 8 stack me hi bache = -1
```

- **`<` hi, `<=` nahi:** `[2, 2]` me doosra 2 pehle 2 se bada nahi hai.
- **`!st.empty()` pehle:** khaali stack pe `st.top()` crash.
- **Nishaan ulta lagta hai:** bada dhoondh rahe aur likha `<`. Kyunki shart TOP ki taraf se hai: top chhota pad gaya, tabhi use jawab mila.

**Chhe bhai ek nazar me**

| | loop | while ki shart | `ans[top]` me | na mile to |
|---|---|---|---|---|
| Next Greater | 0 se n - 1 | `nums[st.top()] < nums[i]` | `nums[i]` | -1 |
| Daily Temperatures | 0 se n - 1 | `<` | `i - topp` (doori) | 0 |
| Next Greater II | 0 se 2n - 1, har jagah `i % n` | `<` | `nums[i % n]` | -1 |
| Next Smaller | 0 se n - 1 | `>` | `nums[i]` | -1 |
| Previous Smaller | n - 1 se 0 | `>` | `nums[i]` | -1 |
| Previous Greater | n - 1 se 0 | `<` | `nums[i]` | -1 |

Bas do faisle: **NEXT = loop seedha, PREV = loop ulta. GREATER = `<`, SMALLER = `>`.**

[CODE](../06_STACK/03_next_greater_element.cpp)

---

## 2. DAILY TEMPERATURES (LC-739)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** har din ka temperature · **LAUTANA:** naya array: har din ke RIGHT me pehla usse GARAM din kitne din baad, yaani DISTANCE. Na mile to 0

```
Input:  temps = [73, 74, 75, 71, 69, 72, 76, 73]
Output: [1, 1, 4, 2, 1, 1, 0, 0]
```

**Pehchaan:** agla bada hi hai, bas number nahi, DOORI maangi.

**Upar NEXT GREATER copy kar, bas:**

```
vector<int> ans(n, 0);                       -1 nahi: garam din na mile to 0 chahiye
ans[topp] = i - topp;                        value ki jagah doori. 72 (din 5) aaya: ans[4] = 1, ans[3] = 5 - 3 = 2
```

Stack me INDEX isiliye kaam aaya: doori `i - topp` sirf index se nikalti hai.

[CODE](../06_STACK/04_daily_temperatures.cpp)

---

## 3. NEXT GREATER ELEMENT II (LC-503)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** GOL array (aakhri number ke baad phir pehla) · **LAUTANA:** naya array: har number ka agla BADA, uski VALUE. Na mile to -1

```
Input:  nums = [1, 2, 1]
Output: [2, -1, 2]
```

**Pehchaan:** agla bada + "gol". Ek chakkar me aakhri wale ka jawab nahi milta, isliye do chakkar.

**Upar NEXT GREATER copy kar, bas:**

```
if (nums.size() == 0) return {};
vector<int> ans(n, -1);                      size n hi, 2n nahi
for (int i = 0; i < 2 * n; i++)              do chakkar
    while (!st.empty() && nums[st.top()] < nums[i % n])
        ans[topp] = nums[i % n];
    st.push(i % n);                          TEENO jagah i % n. Sirf i likha to nums[3] array ke bahar
```

```
pehla chakkar khatam :  aakhri 1 (index 2) stack me baitha hai, jawab nahi mila
i = 4  ->  4 % 3 = 1 :  phir 2 aaya.  1 < 2, ans[2] = 2          ghoom ke mil gaya
```

[CODE](../06_STACK/06_next_greater_element_II.cpp)

---

## 4. ONLINE STOCK SPAN (LC-901)

> $\color{orange}{\textbf{MAANGTA}}$ · **BANANA:** `next(price)`, daam ek-ek din aata · **LAUTANA:** har baar span = aaj ko mila ke peeche kitne LAGAATAR din ka daam aaj se kam ya BARABAR

```
Input:  next: 80, 60, 70, 60, 75
Output: 1, 1, 2, 1, 4
```

**Pehchaan:** peeche ke chhote din nigalne hain = Next Greater wala pop. Bas poora array haath me nahi.

**Stack me:** JODI {price, span}. Index nahi: jo din nikal gaya uski ginti uske nigalne wale ke paas rehni chahiye.

**Upar NEXT GREATER ka pop / push copy kar, bas:**

```diff
  stack<pair<int, int>> st;                    next() ke BAHAR, warna har din khaali milega

  int span = 1;                                aaj ka din khud bhi gino
- while (!st.empty() && st.top().first <= price)       Next Greater me < tha. Yahan <=
      span += st.top().second;                 wo apne peeche walon ko pehle hi nigal chuka, uska span jodo
      st.pop();
  st.push({price, span});
  return span;
```

**Ye laal kyun:** sawaal "kam ya BARABAR" bolta hai, aur Next Greater se copy karte waqt `<` hi reh jaata hai.

```
next: 5, 5, 6        sahi 1, 2, 3
<=  :  1, 2, 3       doosre 5 ne pehle 5 ko gin liya
<   :  1, 1, 3       doosre 5 ne pehle 5 ko nahi gina
```

```
aaya     nikla            span                stack
 80      koi nahi         1                   {80,1}
 60      koi nahi         1                   {80,1} {60,1}
 70      60               1 + 1 = 2           {80,1} {70,2}
 60      koi nahi         1                   {80,1} {70,2} {60,1}
 75      60, phir 70      1 + 1 + 2 = 4       {80,1} {75,4}
```

[CODE](../06_STACK/11_online_stock_span.cpp)

---

## 5. NEXT SMALLER ELEMENT

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **LAUTANA:** naya array: har number ke RIGHT me pehla usse CHHOTA, uski VALUE. Na mile to -1

```
Input:  nums = [4, 5, 2, 10, 8]
Output: [2, 2, -1, 8, -1]
```

**Pehchaan:** agla CHHOTA.

**Upar NEXT GREATER copy kar, bas shart ulti:**

```
while (!st.empty() && nums[st.top()] > nums[i])      top bada hai, aaya hua chhota: top ko jawab mila
                                                     >= nahi: barabar chhota nahi hota
```

2 aaya (i = 2) to 5 bhi nikla, 4 bhi. Dono ka jawab 2.

[CODE](../06_STACK/07_next_smaller_element.cpp)

---

## 6. PREVIOUS SMALLER ELEMENT

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **LAUTANA:** naya array: har number ke LEFT me pehla usse CHHOTA, uski VALUE. Na mile to -1

```
Input:  nums = [4, 5, 2, 10, 8]
Output: [-1, 4, -1, 2, 2]
```

**Pehchaan:** pichhla chhota = jawab LEFT me.

**Upar NEXT SMALLER copy kar, bas loop ulta:**

```
for (int i = nums.size() - 1; i >= 0; i--)   jawab LEFT me hai, to jawab dene wala BAAD me aana chahiye
```

Shart wahi `>`. Ulte loop me 2 (i = 2) aaya to 10 aur 8 dono nikle: dono ka jawab 2, aur 2 unke left me hai.
Loop seedha chalaya to yahi code NEXT smaller ban jaata.

[CODE](../06_STACK/09_previous_smaller_element.cpp)

---

## 7. NEXT SMALLER + PREVIOUS GREATER

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **LAUTANA:** do function, do naye array: (A) RIGHT me pehla CHHOTA (B) LEFT me pehla BADA. Dono me VALUE, na mile to -1

```
Input:  nums = [4, 5, 2, 10, 8]
Output: nextSmaller [2, 2, -1, 8, -1]     prevGreater [-1, -1, 5, -1, 10]
```

**Pehchaan:** upar ki table ki do line. Har function me bas do cheez tay karni: loop ki disha aur nishaan.

```
nextSmaller :  NEXT = loop seedha.   SMALLER:  nums[st.top()] > nums[i]
prevGreater :  PREV = loop ulta.     GREATER:  nums[st.top()] < nums[i]
```

[CODE](../06_STACK/13_next_smaller_prev_greater.cpp)

---

## 8. LARGEST RECTANGLE IN HISTOGRAM (LC-84)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** bars ki height, har bar ki width 1 · **SHART:** rectangle lagaatar bars pe · **LAUTANA:** sabse bade rectangle ka AREA

```
6 |             #
5 |         #   #
4 |         #   #
3 |         #   #       #
2 | #       #   #   #   #
1 | #   #   #   #   #   #
  +-----------------------
    0   1   2   3   4   5

Input:  heights = [2, 1, 5, 6, 2, 3]
Output: 10        (index 2 ki height 5: left me index 1 pe ruka, right me index 4 pe. Beech me 2 bar, 5 x 2)
```

**Pehchaan:** har bar pe khade ho, left aur right tab tak phailo jab tak chhota bar na mile.
"Kahan rukun" har bar pe baar-baar dhoondhna = Previous Smaller + Next Smaller.
(Next GREATER nahi: rectangle bade bar ko andar le leta hai, CHHOTE pe rukta hai.)

**Stack me:** INDEX, aur `ans` me bhi INDEX. Width index se hi banti hai.

**Upar NEXT SMALLER aur PREVIOUS SMALLER dono copy kar, bas:**

```diff
  ans[topp] = i;                               number ki jagah INDEX

- nextSmaller:  vector<int> ans(n, n);         Next Smaller me -1 tha. Yahan n
  prevSmaller:  vector<int> ans(n, -1);        chhota na mile to -1: left ki deewar index 0 se PEHLE hai

          ns = [1, 6, 4, 4, 6, 6]
          ps = [-1, -1, 1, 2, 1, 4]

  int ans = INT_MIN;
  for (int i = 0; i < n; i++)                  har bar pe khade ho: rectangle ki height wahi
      int width = ns[i] - ps[i] - 1;           i = 2:  4 - 1 - 1 = 2
      ans = max(ans, heights[i] * width);      5 * 2 = 10
  return ans;
```

**Ye laal kyun:** upar ka Next Smaller copy karte waqt -1 hi reh jaata hai. Yahan right ki deewar aakhri bar ke BAAD chahiye.

```
[2, 4]      n rakha   ->  bar 0 ki width 2 - (-1) - 1 = 2,  area 4        sahi
            -1 rakha  ->  width -1 - (-1) - 1 = -1                        galat
            n - 1     ->  aakhri bar chhoot gaya, area 2                  galat
```

**Do aur wajah**

```
width me - 1 :   dono deewar khud andar nahi. Sirf 4 - 1 = 3 kiya to ek deewar gin li

dono me >    :   barabar pe mat ruko. [3, 3, 3, 3] me dono jagah >= likha to 3 aata, sahi 12
```

Har bar pe khade kyun: sabse bada rectangle kisi na kisi bar ki height jitna hi ooncha hoga.

[CODE](../06_STACK/08_largest_rectangle_histogram.cpp)

---

## 9. SUM OF SUBARRAY MINIMUMS (LC-907)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **SHART:** HAR lagaatar subarray ka minimum · **LAUTANA:** un saare minimum ka kul sum, `% (1e9 + 7)`

```
Input:  arr = [3, 1, 2, 4]
Output: 17
```

**Pehchaan:** "HAR subarray ke min ka SUM" = har element pe khade ho ke poochho: main kitne subarray ka min hoon?

```
index :  0  1  2  3  4  5  6  7  8
arr   :  0  3  4  5  2  3  4  1  4          index 4 ka 2:  left deewar index 0,  right deewar index 7

left se shuru ho sakta :  3 se, 4 se, 5 se, ya khud 2 se     4 tarike   =  i - ps  =  4 - 0
right pe khatam        :  2 pe, 3 pe, ya 4 pe                3 tarike   =  ns - i  =  7 - 4

4 x 3 = 12 subarray, sabka min 2
```

**Upar HISTOGRAM ke ns aur ps copy kar, bas:**

```diff
- nextSmaller me  >=                           Histogram me > tha. Yahan EK taraf barabar pe bhi ruko
  prevSmaller me  >                            doosri taraf nahi

  long long sum = 0;                           guna int me nahi samata
  int M = 1e9 + 7;
  for (int i = 0; i < n; i++)
      long long l = i - ps[i];                 left se kitne tarike
      long long r = ns[i] - i;                 right se kitne tarike
      long long totalWays = l * r;             itne subarray ka min ye number
      long long totalSum = arr[i] * totalWays;
      sum = (sum + totalSum) % M;
  return sum;
```

**Ye laal kyun:** Histogram ka code copy karte waqt dono jagah `>` hi reh jaata hai. Barabar number ho to ek subarray do baar gin jaata.

```
[2, 2]   sahi 6:  [2] [2] [2,2]
dono me >    :  8       [2,2] dono 2 ne gin liya, do baar
dono me >=   :  4       [2,2] kisi ne nahi gina
ek me >=     :  6       [2,2] sirf ek ne gina
```

Histogram me dono `>` chalta tha, kyunki wahan max lena tha, jodna nahi.

[CODE](../06_STACK/17_sum_of_subarray_minimums.cpp)

---

## 10. MAXIMAL RECTANGLE (LC-85)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** 0 / 1 ki matrix · **SHART:** rectangle me sirf 1 · **LAUTANA:** sabse bade rectangle ka AREA

```
Input:  1 0 1 0 0
        1 0 1 1 1
        1 1 1 1 1
        1 0 0 1 0
Output: 6        (row 1 aur 2, aakhri 3 column)
```

**Pehchaan:** grid + 1 / 0 dekh ke DFS mat lagana. DFS jude hue saare 1 deta (13), tedhi shape.
Rectangle ki deewar seedhi hoti hai = har row ko zameen maano, upar ke 1 = khambe = Histogram.

**Upar HISTOGRAM ka poora function copy kar, har row pe ek baar bula, bas:**

```
vector<int> heights(col, 0);                 col jitna: har COLUMN ka ek khamba
int maxi = INT_MIN;
for (int i = 0; i < row; i++)
    for (int j = 0; j < col; j++)
        if (matrix[i][j] == 1) heights[j] += 1;      upar wale khambe pe ek aur
                                                     LeetCode pe matrix char ki hai: wahan '1' likhna, warna jawab 0
        else                   heights[j] = 0;       0 aaya: khamba toot gaya, seedha 0
    maxi = max(maxi, largestRectangleArea(heights));     j loop ke BAHAR: pehle poori row bharo
return maxi;
```

```
row 0 ke baad :  1 0 1 0 0      histogram 1      maxi 1
row 1 ke baad :  2 0 2 1 1      histogram 3      maxi 3
row 2 ke baad :  3 1 3 2 2      histogram 6      maxi 6
row 3 ke baad :  4 0 0 3 0      histogram 4      maxi 6
```

[CODE](../06_STACK/10_maximal_rectangle.cpp)

---

## 11. REMOVE K DIGITS (LC-402)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number string `num` + k · **SHART:** theek k digit hatao, order wahi rahe · **LAUTANA:** SABSE CHHOTA bacha number (string), aage ke zero hata ke. Kuch na bache to "0"

```
Input:  num = "1432219", k = 3
Output: "1219"
```

**Pehchaan:** "k digit hatao, sabse chhota, order wahi" = Next Smaller jaisa pop: bada top hatao taaki chhota aage aaye.

**Stack me:** digit (char). Chhote neeche rehte hain.

**TEMPLATE**

```
for (int i = 0; i < num.size(); i++)
    while (!st.empty() && k > 0 && st.top() - '0' > num[i] - '0')
        st.pop();                            Next Smaller jaisa, bas k > 0 ki had aur. Sirf hatana, ans nahi
        k--;
    st.push(num[i]);

while (k > 0) { st.pop(); k--; }             k bacha reh gaya ("12345"): peeche se hatao, bade wahin hain

if (st.empty()) return "0";                  "9", k = 1: sab hat gaya

stack se ans me nikaalo                      ulta aata hai: "10200", k = 1 pe stack 0 2 0 0, nikla "0020"
while (ans.size() != 0 && ans.back() == '0') ans.pop_back();
                                             ulte ke PEECHE ke 0 = asli number ke AAGE ke 0. "0020" ka "002"
if (ans.size() > 0) { reverse(begin(ans), end(ans)); return ans; }      "002" ka "200"
return "0";                                  zero hatate-hatate sab khatam: "100", k = 1
```

**Teen wajah**

```
>  hi, >= nahi :  "112", k = 1     >  se "11",   >= se "12".     barabar ko hatane se kuch chhota nahi hota

bacha hua k    :  "12345", k = 2   loop me kuch nikla hi nahi.   Peeche ke do hatao: "123"

"0" teen jagah :  "9", k = 1       stack khaali                                  "0"
                  "10200", k = 1   aage ka zero hatao                            "200"
                  "100", k = 1     zero hatane ke baad kuch nahi bacha           "0"
```

[CODE](../06_STACK/18_remove_k_digits.cpp)

---

## 12. VALID PARENTHESES (LC-20)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string, sirf ( ) [ ] { } · **SHART:** har khula bracket sahi type se aur sahi order me band · **LAUTANA:** haan / na (true / false)

```
Input:  s = "([)]"
Output: false        ( khula, [ khula, par ) aaya jabki sabse upar [ khula hai
```

**Pehchaan:** band wale ko hamesha sabse BAAD wala khula chahiye = stack.

**Stack me:** khule bracket.

**TEMPLATE**

```
for (auto &it : s)
    if (it == '(' || it == '[' || it == '{')
        st.push(it);
    else
        if (st.empty()) return false;        band aaya aur rakha kuch nahi. st.top() mat chhoo, crash
        char ch = st.top();
        st.pop();
        if ((ch == '(' && it == ')') || (ch == '[' && it == ']') || (ch == '{' && it == '}'))
            continue;
        else
            return false;                    ) aaya, top pe [ tha

return st.empty();                           true nahi: "(" me khula bacha reh jaata, wo false hai
```

[CODE](../06_STACK/01_valid_parentheses.cpp)

---

## 13. MINIMUM ADD TO MAKE PARENTHESES VALID (LC-921)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string, sirf ( aur ) · **SHART:** bracket jod ke valid banao · **LAUTANA:** sabse kam kitne bracket jodne padenge

```
Input:  s = "()))(("
Output: 4        (do ) akele, do ( khule)
```

**Pehchaan:** bracket ek hi tarah ka hai, to "kaunsa khula" yaad rakhne ki zaroorat nahi. Stack nahi, do ginti.

**TEMPLATE**

```
int open_needed = 0;                         akele ) : inhe pehle ( chahiye tha
int close_needed = 0;                        khule ( : inka ) aana baaki

for (auto &it : s)
    if (it == '(')
        close_needed++;
    else
        if (close_needed > 0) close_needed--;
        else                  open_needed++;         koi khula nahi, ye ) akela

return open_needed + close_needed;           dono bache hue = utne jodne padenge
```

[CODE](../06_STACK/05_min_add_make_valid.cpp)

---

## 14. MIN STACK (LC-155)

> $\color{orange}{\textbf{MAANGTA}}$ · **BANANA:** stack: push, pop, top, getMin (abhi stack me sabse chhota) · **SHART:** chaaron O(1)

```
Input:  push(5) push(3) push(7) getMin() pop() getMin() pop() getMin()
Output: 3, 3, 5
```

**Pehchaan:** min bhi O(1) me chahiye, aur pop ke baad PURANA min wapas aana chahiye.

**Stack me:** JODI {val, yahan tak ka min}.

**TEMPLATE**

```
stack<pair<int, int>> st;

push(val):
    int minVal = st.empty() ? val : min(st.top().second, val);       khaali pe top mat padho
    st.push({val, minVal});

pop():       st.pop();
top():       return st.top().first;
getMin():    return st.top().second;
```

**Ek akela `min` variable kyun nahi**

```
push 5, 3, 7   stack:  {5,5}  {3,3}  {7,3}        min 3
pop            {7,3} gaya                         min 3
pop            {3,3} gaya                         min 5, neeche wali jodi me pehle se likha tha

ek hi variable hota to 3 pe atka rehta: purana 5 wapas kahan se aata?
```

[CODE](../06_STACK/02_min_stack.cpp)

---

## 15. IMPLEMENT QUEUE USING STACKS (LC-232)

> $\color{orange}{\textbf{MAANGTA}}$ · **BANANA:** queue (pehle aaya, pehle gaya): push, pop, peek, empty · **SHART:** andar sirf stack

```
Input:  push(5) push(6) push(7) pop() push(8) pop()
Output: 5, 6
```

**Pehchaan:** stack ulta nikaalta hai. Ulte ka ulta = seedha, isliye do stack.

**Stack me:** `input` me naye, `output` me palte hue (jo pehle aaya wo upar).

**TEMPLATE**

```
push(x):   input.push(x);

pop():
    if (output.empty())                      KHAALI ho tabhi palto. Maal pada ho aur palta to order bigadta
        while (!input.empty())
            output.push(input.top());
            input.pop();
    int x = output.top();                    pehle bachao, phir pop
    output.pop();
    return x;

peek():    pop() jaisa hi, bas output.top() lautao, nikaalo mat
empty():   input aur output DONO khaali
```

```
                 input        output       (right wala = top)
push 5 6 7       5 6 7
pop                           7 6 5        palta, 5 nikla, bacha 7 6
push 8           8            7 6
pop              8            7            output khaali nahi, palta nahi, 6 nikla
```

[CODE](../06_STACK/12_queue_using_stacks.cpp)

---

## 16. EVALUATE REVERSE POLISH NOTATION (LC-150)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** token (string) ki list: number ya operator (+ - * /) · **SHART:** operator apne dono number ke BAAD aata · **LAUTANA:** hisaab ka jawab, ek number

```
Input:  tokens = ["4", "13", "5", "/", "+"]
Output: 6        (13 / 5 = 2,  4 + 2 = 6)
```

**Pehchaan:** operator ko hamesha sabse BAAD wale do number chahiye = stack.

**Stack me:** number. Operator aaya to do nikaalo, jawab wapas daalo.

**TEMPLATE**

```
for (auto &token : tokens)
    if (token == "+" || token == "-" || token == "/" || token == "*")
        int b = st.top();  st.pop();         pehle nikla wo b
        int a = st.top();  st.pop();
        int ans = solve(a, b, token);        solve = token dekh ke a + b, a - b, a / b, a * b
        st.push(ans);
    else
        st.push(stoi(token));

return st.top();
```

`b` pehle kyun: "/" aaya to stack me upar 5 tha, neeche 13. Chahiye 13 / 5 = 2. Ulta kiya to 5 / 13 = 0.
C++ ka int `/` zero ki taraf kaatta hai: 13 / 5 = 2, -7 / 2 = -3.

[CODE](../06_STACK/14_evaluate_reverse_polish_notation.cpp)

---

## 17. CAR FLEET (LC-853)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ek lane, manzil `target` + har gaadi ki position, speed · **SHART:** overtake mana · **LAUTANA:** kitne fleet manzil pe pahunchenge

Fleet = tez gaadi aage wali dheemi ko pakad le to uske peeche chalti hai, dono ek fleet.

```
Input:  target = 12, position = [10, 8, 0, 5, 3], speed = [2, 4, 1, 1, 3]
Output: 3
```

**Pehchaan:** overtake mana hai, to har gaadi ko sirf uske AAGE wali rok sakti hai. Isliye aage wali pehle dekho.

**Stack me:** har fleet ka WAQT (manzil tak kitne ghante), `double` me. Index ya position nahi.

**TEMPLATE**

```
vector<pair<int, int>> cars;
for (int i = 0; i < n; i++)
    cars.push_back({position[i], speed[i]});
sort(begin(cars), end(cars), greater<pair<int, int>>());        target ke paas wali pehle

stack<double> st;                            double: (10 - 7) / 2 = 1.5, int me 1 ban ke galat fleet milata
for (auto &it : cars)
    int pos = it.first;
    int speed = it.second;
    double timeTaken = (double)(target - pos) / speed;          waqt = kitna door / speed
    if (st.empty() || timeTaken > st.top())          ZYADA waqt = aage wali ko pakad nahi paayi = naya fleet
        st.push(timeTaken);                          kam ya barabar = aage wali me mil gayi. Pop nahi

return st.size();                            GINTI maangi hai. st.top() me to waqt pada hai
```

```
gaadi        waqt     aage wala fleet
(10, 2)        1      koi nahi             naya fleet
(8, 4)         1      1 > 1 nahi           usi ke saath pahunchi
(5, 1)         7      7 > 1                naya fleet
(3, 3)         3      3 > 7 nahi           tez hai, par peeche atak gayi
(0, 1)        12      12 > 7               naya fleet            stack me 3 waqt = 3 fleet
```

[CODE](../06_STACK/15_car_fleet.cpp)

---

## 18. ASTEROID COLLISION (LC-735)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number: value = size, + right ja raha, - left aa raha · **SHART:** takraayein to chhota phat-ta, barabar ho to dono · **LAUTANA:** naya array: jo bache, line ke order me

```
Input:  [3, 5, -6, 2, -1, 4]
Output: [-6, 2, 4]
```

**Pehchaan:** naya aaya hamesha sabse AAKHRI bache hue se bhidta hai = stack ka top. Takkar tabhi jab + ke baad - aaye.

**Stack me:** bache hue asteroid (value).

**TEMPLATE**

```
if (asteroids[i] > 0)
    st.push(asteroids[i]);                   PLUS aaya: right ja raha, kisi se nahi takrata
else                                         MINUS aaya: teen line, ISI order me
    while (!st.empty() && st.top() > 0 && st.top() < abs(asteroids[i]))
        st.pop();                            chhote plus phodo. top > 0: top bhi minus ho to takkar nahi

    if (!st.empty() && st.top() == abs(asteroids[i]))
        st.pop();                            barabar: top phata, aur aaya hua bhi (isliye push nahi)
    else if (st.empty() || st.top() < 0)
        st.push(asteroids[i]);               saamne koi plus nahi bacha, aaya hua zinda
                                             teeno nahi chale = top BADA plus hai, aaya hua khud phat gaya

stack se ans me nikaalo, phir reverse(begin(ans), end(ans));        top pehle nikalta, isliye ulta aata
return ans;                                                         sort nahi: line ka ORDER chahiye
```

```
aaya     kya hua                                    stack (right wala = top)
 3       plus, push                                 3
 5       plus, push                                 3 5
-6       5 < 6 phata,  3 < 6 phata,  khaali, push   -6
 2       plus, push                                 -6 2
-1       top 2 bada hai, -1 khud phata              -6 2
 4       plus, push                                 -6 2 4
```

**Barabar wala case alag `if` me kyun, `while` me `<=` kyun nahi**

```
[8, -8]   sahi []
alag if       :  8 barabar, pop.  -8 push nahi hua.                          []     sahi
while me <=   :  8 pop, stack khaali.  Phir "khaali hai" wali line ne -8 push kar diya.     [-8]   galat
```

`else if` hi, seedha `else` nahi: `[5, 10, -5]` me top 10 bada bacha. `else` hota to phata hua -5 bhi push ho jaata.

[CODE](../06_STACK/16_asteroid_collision.cpp)

