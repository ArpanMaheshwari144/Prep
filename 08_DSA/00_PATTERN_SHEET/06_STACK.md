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

Har number ke RIGHT me pehla usse BADA number do. Na mile to -1.

```
[4, 5, 2, 10, 8]   ->   [5, 10, 10, -1, -1]
```

Jinka jawab abhi nahi mila wo stack me baithe hain. Stack me INDEX, taaki pata ho `ans` me kahan likhna hai.

```
vector<int> ans(n, -1);   stack<int> st;             na mile to -1
for (int i = 0; i < n; i++)
    while (!st.empty() && nums[st.top()] < nums[i])  while: 10 aaya to 2 aur 5 dono nikle
        int topp = st.top();  st.pop();
        ans[topp] = nums[i];                         jawab TOP ka hai, ans[i] nahi
    st.push(i);                                      while ke BAAD, har number
return ans;
```

`<` kyun, jab bada dhoondh rahe? Shart TOP ki taraf se hai: top chhota pad gaya, tabhi use jawab mila.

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

Har din ke baad usse GARAM din kitne din baad aata? Na aaye to 0.

```
[73, 74, 75, 71, 69, 72, 76, 73]   ->   [1, 1, 4, 2, 1, 1, 0, 0]
```

**Upar NEXT GREATER copy kar, bas:**

```
vector<int> ans(n, 0);                       na mile to 0
ans[topp] = i - topp;                        value ki jagah doori
```

[CODE](../06_STACK/04_daily_temperatures.cpp)

---

## 3. NEXT GREATER ELEMENT II (LC-503)

Array GOL hai: aakhri number ke baad phir pehla. Har number ka agla BADA do, na mile to -1.

```
[1, 2, 1]   ->   [2, -1, 2]          aakhri 1 ko ghoom ke 2 mila, isliye do chakkar
```

**Upar NEXT GREATER copy kar, bas:**

```
for (int i = 0; i < 2 * n; i++)              do chakkar. ans ka size n hi
    while (!st.empty() && nums[st.top()] < nums[i % n])
        ans[topp] = nums[i % n];
    st.push(i % n);                          TEENO jagah i % n, warna array ke bahar
```

[CODE](../06_STACK/06_next_greater_element_II.cpp)

---

## 4. ONLINE STOCK SPAN (LC-901)

Daam ek-ek din aata. Har din batao: aaj ko mila ke peeche kitne LAGAATAR din ka daam aaj se kam <ins>**ya BARABAR**</ins> tha.

```
80, 60, 70, 60, 75   ->   1, 1, 2, 1, 4
```

Stack me JODI {price, span}.

**Upar NEXT GREATER ka pop / push copy kar, bas:**

```diff
  stack<pair<int, int>> st;                            next() ke BAHAR, warna har din khaali milega

  int span = 1;                                        aaj ka din khud bhi gino
- while (!st.empty() && st.top().first <= price)       = kyun: sawaal ne BARABAR wale din bhi maange
      span += st.top().second;                         75 aaya: 70 ka span 2 hai (60 usi me gina hua), poora 2 jodo
      st.pop();
  st.push({price, span});
  return span;
```

[CODE](../06_STACK/11_online_stock_span.cpp)

---

## 5. NEXT SMALLER ELEMENT

Har number ke RIGHT me pehla usse CHHOTA number do. Na mile to -1.

```
[4, 5, 2, 10, 8]   ->   [2, 2, -1, 8, -1]
```

**Upar NEXT GREATER copy kar, bas:**

```
while (!st.empty() && nums[st.top()] > nums[i])      top bada hai, aaya hua chhota: top ko jawab mila
```

[CODE](../06_STACK/07_next_smaller_element.cpp)

---

## 6. PREVIOUS SMALLER ELEMENT

Har number ke LEFT me pehla usse CHHOTA number do. Na mile to -1.

```
[4, 5, 2, 10, 8]   ->   [-1, 4, -1, 2, 2]
```

**Upar NEXT SMALLER copy kar, bas:**

```
for (int i = n - 1; i >= 0; i--)             jawab LEFT me hai, to left wala BAAD me aana chahiye: loop ulta
```

[CODE](../06_STACK/09_previous_smaller_element.cpp)

---

## 7. PREVIOUS GREATER ELEMENT

Har number ke LEFT me pehla usse BADA number do. Na mile to -1.

```
[4, 5, 2, 10, 8]   ->   [-1, -1, 5, -1, 10]
```

**Upar PREVIOUS SMALLER copy kar (loop ulta hi), bas:**

```
while (!st.empty() && nums[st.top()] < nums[i])      top chhota hai, aaya hua bada: top ko jawab mila
```

[CODE](../06_STACK/13_next_smaller_prev_greater.cpp)

---

## 8. LARGEST RECTANGLE IN HISTOGRAM (LC-84)

Bars ki height di hai, har bar ki width 1. Sabse bade rectangle ka AREA do.

```
[2, 1, 5, 6, 2, 3]   ->   10          5 aur 6 wale do bar, height 5:  5 x 2
```

Har bar pe khade ho: left aur right me tab tak phailo jab tak usse CHHOTA bar na mile. Yaani Previous Smaller + Next Smaller.

**Upar NEXT SMALLER aur PREVIOUS SMALLER dono copy kar, bas:**

```diff
  ans[topp] = i;                               INDEX kyun: width nikaalni hai, aur width index se hi banti hai

- nextSmaller:  vector<int> ans(n, n);         n kyun: chhota mila hi nahi, to bar aakhir tak phaila. Deewar aakhri bar ke BAAD
  prevSmaller:  vector<int> ans(n, -1);        -1 kyun: left me bhi wahi, deewar index 0 se PEHLE

  int ans = INT_MIN;
  for (int i = 0; i < n; i++)
      int width = ns[i] - ps[i] - 1;           - 1 kyun: dono deewar khud rectangle me nahi
      ans = max(ans, heights[i] * width);
  return ans;
```

**`n` ki jagah -1 rakha to?**

```
[2, 4]     bar 0 (height 2):  ps = -1,  right me chhota koi nahi

n rakha    width = 2 - (-1) - 1  =  2      area 2 x 2 = 4       sahi, dono bar pe phaila
-1 rakha   width = -1 - (-1) - 1 = -1      area -2              galat, width minus me
```

[CODE](../06_STACK/08_largest_rectangle_histogram.cpp)

---

## 9. SUM OF SUBARRAY MINIMUMS (LC-907)

Har subarray ka minimum nikaalo, un sabka SUM do, `% (1e9 + 7)`.

```
[1, 5, 3, 4, 2]   ->   34
```

Ek-ek number pe khade ho, aur poochho: ye kitne subarray ka min hai?

**1. PS aur NS kahan se aaye**

```
index :   0   1   2   3   4
arr   :   1   5   3   4   2
          ^       ^       ^
          PS      i       NS

3 pe khade hain, i = 2.  3 kahan tak sabse chhota hai?
left jao   :  5 bada hai, chalo.   1 CHHOTA hai, ruko.    ps = 0
right jao  :  4 bada hai, chalo.   2 CHHOTA hai, ruko.    ns = 4

1 ya 2 subarray me aa gaya to min 3 nahi rahega. Isliye wahin rukna hai.
```

**2.** <ins>**`i - ps` aur `ns - i`**</ins> **kyun**

```
l = i - ps = 2 - 0 = 2      subarray kitni jagah se SHURU ho sakta  :  5 se, 3 se
r = ns - i = 4 - 2 = 2      subarray kitni jagah pe KHATAM ho sakta :  3 pe, 4 pe
```

**3. `l * r` kyun**

```
5 se shuru  :   [5, 3]    [5, 3, 4]
3 se shuru  :   [3]       [3, 4]

2 shuru, har ek ke saath 2 khatam  =  2 x 2  =  4 subarray
```

**4. `arr[i] * l * r` kyun**

```
chaaron ka min 3 hai:   3 + 3 + 3 + 3  =  3 x 4  =  12

aise hi har number ka hissa:   5 + 5 + 12 + 4 + 8 = 34
```

**5. Ek taraf `>=` kyun**

```
[2, 2]     subarray teen:  [2]  [2]  [2, 2]      sahi jawab 6

dono me >      doosra 2 pehle 2 ko nahi rokta.   [2, 2] dono ne gin liya      8
ns me >=       pehla 2 doosre 2 pe ruk gaya.     [2, 2] sirf doosre ne gina   6
```

**CODE: upar HISTOGRAM ke ns aur ps copy kar, bas:**

```diff
- nextSmaller:  nums[st.top()] >= nums[i]
  prevSmaller:  nums[st.top()] >  nums[i]

  long long sum = 0;   int M = 1e9 + 7;
  for (int i = 0; i < n; i++)
      long long l = i - ps[i];
      long long r = ns[i] - i;
      sum = (sum + arr[i] * l * r) % M;
  return sum;
```

[CODE](../06_STACK/17_sum_of_subarray_minimums.cpp)

---

## 10. MAXIMAL RECTANGLE (LC-85)

0 / 1 ki matrix di hai. Sirf 1 wale sabse bade rectangle ka AREA do.

```
0 1 1 0
1 1 1 1
1 1 1 1
1 1 0 0       ->   8        (beech ki do row:  2 x 4)
```

<ins>**TRICK: 2D ko 1D banao. Histogram 1D me aata hai, to har row ko GROUND LEVEL maano aur upar ke 1 = building.**</ins>

**1. Building kaise banti hai, row by row**

```
H1            0    1    1    0                     # #
                                                 0 1 1 0       area 2

  row 1     + 1  + 1  + 1  + 1
H2            1    2    2    1                     # #
                                                 # # # #
                                                 1 2 2 1       area 4

  row 2     + 1  + 1  + 1  + 1
H3            2    3    3    2                     # #
                                                 # # # #
                                                 # # # #
                                                 2 3 3 2       area 8   (2 x 4)

  row 3     + 1  + 1    0    0        0 aaya: jodna nahi, seedha = 0
H4            3    4    0    0                     #
                                                 # #
                                                 # #
                                                 # #
                                                 3 4 0 0       area 6   (3 x 2)

jawab = max(2, 4, 8, 6) = 8
```

**2. `+= 1` kyun, `= 0` kyun**

```
1 aaya    heights[j] += 1       building pe ek manzil aur
0 aaya    heights[j] = 0        ground hi khaali. Upar teen 1 the, par building hawa me nahi latak sakti
```

**3. Har row pe histogram kyun, sirf aakhri pe kyun nahi**

```
aakhri row (H4) 6 deti hai.  Asli 8 row 2 (H3) pe tha
```

**CODE: upar HISTOGRAM ka poora function copy kar, bas:**

```
vector<int> heights(col, 0);                              har COLUMN ki ek building
int maxi = INT_MIN;
for (int i = 0; i < row; i++)
    for (int j = 0; j < col; j++)
        if (matrix[i][j] == 1) heights[j] += 1;           LeetCode pe matrix char ki hai: '1' likhna
        else                   heights[j] = 0;
    maxi = max(maxi, largestRectangleArea(heights));      j loop ke BAHAR: poori row bhar gayi, ab histogram
return maxi;
```

[CODE](../06_STACK/10_maximal_rectangle.cpp)

---

## 11. REMOVE K DIGITS (LC-402)

Ek number (string) aur k diya hai. Theek k digit hatao, order wahi rahe, bacha number SABSE CHHOTA ho. Aage ke zero hata do.

```
"10200", k = 1   ->   "200"
```

<ins>**TRICK: chhota digit AAGE chahiye. To jab chhota aaye aur top usse bada ho, top hata do.**</ins>

```
aaya     top bada hai?                         stack        k
 1       khaali                                1            1
 0       1 > 0 haan, k bacha hai: 1 hatao      0            0
 2       0 > 2 nahi                            0 2          0
 0       2 > 0 haan, par k khatam              0 2 0        0
 0       0 > 0 nahi                            0 2 0 0      0

stack se nikaala     "0020"       top pehle nikalta, isliye ULTA
peeche ke 0 hatao    "002"        ulte ke PEECHE = asli number ke AAGE
reverse              "200"
```

**TEMPLATE**

```
for har digit
    while (stack khaali nahi  &&  k > 0  &&  top > aaya)
        pop,  k--
    push

while (k > 0)  pop,  k--            "12345", k = 2: kahin chhota aaya hi nahi, k bacha reh gaya. 5, 4 hatao: "123"

stack khaali  ->  return "0"        "9", k = 1: saare digit hi hat gaye

stack se ans me nikaalo
ans ke peeche ke 0 hatao
ans khaali  ->  return "0"          "100", k = 1: bacha "00", dono zero hat gaye
reverse(ans)
```

[CODE](../06_STACK/18_remove_k_digits.cpp)

---

## 12. VALID PARENTHESES (LC-20)

String me sirf `( ) [ ] { }`. Har khula bracket sahi type se aur sahi order me band hota hai? true / false.

```
"([)]"   ->   false          ) aaya, par sabse baad me [ khula tha
```

<ins>**TRICK: band wale ko hamesha sabse BAAD wala khula chahiye = stack ka top.**</ins>

```
for har bracket
    if (khula)   push
    else
        if (stack khaali)            return false        ")" : khula koi tha hi nahi
        if (top se jodi nahi bani)   return false
        pop

return stack khaali hai?                                 "(" : khula bacha reh gaya, to false
```

[CODE](../06_STACK/01_valid_parentheses.cpp)

---

## 13. MINIMUM ADD TO MAKE PARENTHESES VALID (LC-921)

String me sirf `(` aur `)`. Kam se kam kitne bracket jodein ki valid ho jaaye?

```
"()))(("   ->   4            do ) akele, do ( khule
```

<ins>**TRICK: bracket ek hi type ka hai, to stack nahi, do ginti: kitne `(` khule, kitne `)` akele.**</ins>

```
for har bracket
    if (khula)
        khule++
    else                             band aaya
        if (khule > 0)   khule--     jodi ban gayi
        else             akele++     iske liye khula tha hi nahi

return khule + akele
```

[CODE](../06_STACK/05_min_add_make_valid.cpp)

---

## 14. MIN STACK (LC-155)

Normal stack hi hai: push, pop, top. Bas ek kaam aur: `getMin()` = abhi stack me jo pada hai, usme sabse chhota kaun. Wo bhi O(1), yaani poora stack dhoondhna mana.

```
push 5, push 3, push 7      stack me 5 3 7       getMin = 3
pop, pop                    stack me 5           getMin = 5
```

**Dikkat:** ek variable me sabse chhota = 3 rakh liya. 3 pop ho gaya, ab 5 kahan se laayein? Purana wala to mita diya.

<ins>**TRICK: har number ke saath uske time ka sabse chhota bhi rakh do: {number, yahan tak ka sabse chhota}.**</ins>

```
push 5     {5, 5}      akela hai, khud hi sabse chhota
push 3     {3, 3}      3 aur neeche wala 5, chhota 3
push 7     {7, 3}      7 aur neeche wala 3, chhota 3
```

**TEMPLATE**

```
push:     x = stack khaali ? val : min(val, st.top().second)       x = yahan tak ka sabse chhota
          st.push({val, x})
top:      st.top().first
getMin:   st.top().second
```

[CODE](../06_STACK/02_min_stack.cpp)

---

## 15. IMPLEMENT QUEUE USING STACKS (LC-232)

Queue banani hai: jo PEHLE aaya, wahi pehle nikle. Par andar sirf stack use kar sakte ho.

```
push 5, push 6, push 7
pop  ->  5 chahiye
```

**Dikkat:** stack me 5 sabse neeche daba hai, pop karoge to 7 niklega.

<ins>**TRICK: do stack. Ek ka maal doosre me palto, order ulta ho jaata: 5 upar aa jaata.**</ins>

```
input                    output            (right wala = top)
5 6 7
       palta      ->     7 6 5            ab top 5 hai, pop se 5 nikla
```

**Output khaali ho tabhi palto. Kyun?**

```
input  8                 output  7 6      5 nikal chuka, phir 8 aaya. Ab 6 ki baari

abhi palta to            output  7 6 8    8 upar aa gaya, 6 se pehle niklega. Galat
```

**TEMPLATE**

```
push:     input.push(x)

pop:      if (output khaali)
              while (input khaali nahi)
                  output.push(input.top()),  input.pop()
          x = output.top(),  output.pop(),  return x

peek:     pop jaisa hi, bas nikaalna nahi: return output.top()

empty:    input aur output DONO khaali
```

[CODE](../06_STACK/12_queue_using_stacks.cpp)

---

## 16. EVALUATE REVERSE POLISH NOTATION (LC-150)

Hisaab ulte tareeke se likha hai: operator apne dono number ke BAAD aata hai. Jawab nikaalo.

```
["4", "13", "5", "/", "+"]   ->   6          13 / 5 = 2,   4 + 2 = 6
```

<ins>**TRICK: operator aaya to use sabse BAAD wale do number chahiye = stack ke top ke do. Jawab wapas stack me.**</ins>

```
aaya      kya hua                             stack (right wala = top)
 4        number, push                        4
 13       number, push                        4 13
 5        number, push                        4 13 5
 /        5 nikla, 13 nikla.  13 / 5 = 2      4 2
 +        2 nikla, 4 nikla.   4 + 2 = 6       6
```

**Pehle nikla wo `b`, baad me nikla wo `a`. Kyun?**

```
"/" pe stack me top 5 hai, uske neeche 13.  Chahiye 13 / 5

b = 5,  a = 13      a / b = 13 / 5 = 2       sahi
ulta liya to                5 / 13 = 0       galat
```

**TEMPLATE**

```
for har token
    if (operator)
        b = st.top(),  pop
        a = st.top(),  pop
        st.push(solve(a, b, token))          solve: token dekh ke a + b, a - b, a * b, a / b
    else
        st.push(stoi(token))                 token string hai, number banao

return st.top()
```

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

