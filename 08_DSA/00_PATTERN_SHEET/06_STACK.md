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

# PARIVAAR 1: agla / pichhla, bada / chhota (1 se 7)

## 1. NEXT GREATER ELEMENT (BAAP) ([GFG](https://www.geeksforgeeks.org/problems/next-larger-element-1587115620/1))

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

## 2. DAILY TEMPERATURES ([LC-739](https://leetcode.com/problems/daily-temperatures/))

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

## 3. NEXT GREATER ELEMENT II ([LC-503](https://leetcode.com/problems/next-greater-element-ii/))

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

## 4. ONLINE STOCK SPAN ([LC-901](https://leetcode.com/problems/online-stock-span/))

Daam ek-ek din aata. Har din batao: aaj ko mila ke peeche kitne LAGAATAR din ka daam aaj se kam <ins>**ya BARABAR**</ins> tha.

```
80, 60, 70, 60, 75   ->   1, 1, 2, 1, 4
```

Stack me JODI {price, span}.

**Upar NEXT GREATER ka pop / push copy kar, bas:**

```diff
  stack<pair<int, int>> st;                            next() ke BAHAR, warna har din khaali milega

  int span = 1;                                        aaj ka din khud bhi gino
- while (!st.empty() && st.top().first <= price)       = kyun: 60, 60 -> 1, 2.  sirf < likha to 1, 1
      span += st.top().second;                         75 aaya: 70 ka span 2 hai (60 usi me gina hua), poora 2 jodo
      st.pop();
  st.push({price, span});
  return span;
```

[CODE](../06_STACK/11_online_stock_span.cpp)

---

## 5. NEXT SMALLER ELEMENT ([GFG](https://www.geeksforgeeks.org/problems/immediate-smaller-element1142/1))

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

## 6. PREVIOUS SMALLER ELEMENT ([GFG](https://www.geeksforgeeks.org/problems/previous-smaller-element/1))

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

## 7. PREVIOUS GREATER ELEMENT ([GFG](https://www.geeksforgeeks.org/problems/previous-greater-element/1))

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

# PARIVAAR 2: next smaller + previous smaller (8 se 10)

## 8. LARGEST RECTANGLE IN HISTOGRAM ([LC-84](https://leetcode.com/problems/largest-rectangle-in-histogram/))

Bars ki height di hai, har bar ki width 1. Sabse bade rectangle ka AREA do.

```
[2, 1, 5, 6, 2, 3]   ->   10          5 aur 6 wale do bar, height 5:  5 x 2
```

Har bar pe khade ho: left aur right me tab tak phailo jab tak usse CHHOTA bar na mile. Yaani Previous Smaller + Next Smaller.

**NS / PS yaad na aaye to: ek bar pakdo, uske saath CHALO, dekho kahan ruka**

```
index    0  1  2  3
height   3  5  4  1

3 ko right chalao    5 bada, chalo.  4 bada, chalo.  1 CHHOTA, ruk gaya      ->  yahi NEXT SMALLER,  index 3
3 ko left chalao     koi hai hi nahi                                         ->  yahi PREVIOUS SMALLER,  -1

bar      right me ruka      left me ruka      chaudai            area
 3       index 3            -1                3 - (-1) - 1 = 3    9     sabse bada
 5       index 2            index 0           2 - 0 - 1    = 1    5     5 ke theek bagal me hi 4 chhota hai, 1 tak mat bhaago
 4       index 3            index 0           3 - 0 - 1    = 2    8
 1       4 (array khatam)   -1                4 - (-1) - 1 = 4    4
```

Stack bas isi chaal ko tez karta hai.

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

## 9. SUM OF SUBARRAY MINIMUMS ([LC-907](https://leetcode.com/problems/sum-of-subarray-minimums/))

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

## 10. MAXIMAL RECTANGLE ([LC-85](https://leetcode.com/problems/maximal-rectangle/))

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

# PARIVAAR 3: aaya to top se bhida, jo bache wo ulta karke do (11, 12)

## 11. REMOVE K DIGITS ([LC-402](https://leetcode.com/problems/remove-k-digits/))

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

## 12. ASTEROID COLLISION ([LC-735](https://leetcode.com/problems/asteroid-collision/))

Line me asteroid hain. `+` right ja raha, `-` left aa raha, number = size. Takraayein to chhota phat-ta hai, barabar ho to dono. Ant me jo bache, line ke order me do.

```
[3, 5, -6, 2, -1, 4]   ->   [-6, 2, 4]
```

<ins>**TRICK: takkar tabhi jab pehle se `+` ho aur baad me `-` aaye. Naya aaya sabse AAKHRI bache se bhidta hai = stack ka top.**</ins>

```
aaya     kya hua                                          stack (right wala = top)
 3       plus, push                                       3
 5       plus, push                                       3 5
-6       5 chhota, phata.  3 chhota, phata.  -6 bacha      -6
 2       plus, push                                       -6 2
-1       top 2 bada hai, -1 khud phata                    -6 2
 4       plus, push                                       -6 2 4
```

**TEMPLATE**

```
for har asteroid
    if (plus)
        push                                            right ja raha, kisi se takkar nahi
    else
        while (stack khaali nahi  &&  top plus  &&  top < abs(aaya))
            pop                                         <  kyun : top chhota hai, wahi phatega.  -6 aaya: 5 phata, 3 phata

        if (stack khaali nahi  &&  top == abs(aaya))
            pop                                         == kyun : [8, -8] barabar, DONO phate. Isliye -8 push bhi nahi

        else if (stack khaali  ||  top minus)
            push                                        khaali  : [3, 5, -6] sab phod diye, -6 zinda
                                                        minus   : [-2, -6] dono left ja rahe, takkar nahi

                                                        teeno nahi chale : [5, 10, -5] top 10 bada hai, -5 khud phat gaya

stack se ans me nikaalo,  reverse(ans)
```

[CODE](../06_STACK/16_asteroid_collision.cpp)

### DHAANCHA: Remove K Digits aur Asteroid saamne-saamne

Sirf kram dekho, poori shart upar apne-apne template me.

```
REMOVE K DIGITS                         ASTEROID COLLISION

for har digit                           for har asteroid
    while (top bada, k > 0)                 if (plus)
        pop,  k--                               push
    push                                    else
                                                while (top plus, top chhota)
while (k > 0)                                       pop
    pop,  k--                                   if (barabar)
                                                    pop
                                                else if (khaali  ||  top minus)
                                                    push

------------------- yahan se dono ek jaise -------------------

stack se ans me nikaalo                 stack se ans me nikaalo
ans ke peeche ke 0 hatao
reverse(ans)                            reverse(ans)
```

- **Remove K:** `while` ke baad hamesha push. 0 reverse se PEHLE hatao.
- **Asteroid:** upar `if (plus)`, kyunki plus bina takkar push hota hai. `while` ke BAAD `if / else if`, kyunki takkar ke baad push pakka nahi.

---

# PARIVAAR 4: BRACKET (13, 14)

## 13. VALID PARENTHESES ([LC-20](https://leetcode.com/problems/valid-parentheses/))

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

## 14. MINIMUM ADD TO MAKE PARENTHESES VALID ([LC-921](https://leetcode.com/problems/minimum-add-to-make-parentheses-valid/))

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

# AKELE (15 se 18)

## 15. MIN STACK ([LC-155](https://leetcode.com/problems/min-stack/))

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

## 16. IMPLEMENT QUEUE USING STACKS ([LC-232](https://leetcode.com/problems/implement-queue-using-stacks/))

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

## 17. EVALUATE REVERSE POLISH NOTATION ([LC-150](https://leetcode.com/problems/evaluate-reverse-polish-notation/))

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

## 18. CAR FLEET ([LC-853](https://leetcode.com/problems/car-fleet/))

Ek lane ki sadak, sab gaadiyan `target` tak ja rahi hain. Overtake mana. Tez gaadi aage wali dheemi ko pakad le to uske peeche hi chalti hai: dono ek FLEET. Kitne fleet pahunchenge?

```
target = 12,  position = [10, 8, 0, 5, 3],  speed = [2, 4, 1, 1, 3]   ->   3
```

<ins>**FORMULA: time = (target - position) / speed**</ins>

```
3 pe khadi, har ghante 3 chalti, jaana 12 tak :   3 -> 6 -> 9 -> 12      3 ghante      (12 - 3) / 3 = 3
```

<ins>**TRICK: target ke paas wali se shuru. Aage wali se ZYADA time = naya fleet. Kam ya barabar = usi me atak gayi.**</ins>

```
position   speed    time     aage wale fleet ka time                       stack
  10         2        1      koi nahi               naya fleet             1
   8         4        1      1, saath pahunche      wahi fleet             1
   5         1        7      1, wo nikal gaya       naya fleet             1 7
   3         3        3      7, overtake mana       atak gayi, wahi fleet  1 7
   0         1       12      7, wo nikal gaya       naya fleet             1 7 12

stack me 3 time = 3 fleet
```

**TEMPLATE**

```
cars = {position, speed} ki jodi,  bade position se chhote tak sort      greater<pair<int, int>>()
stack<double> st                                                         int liya to 1.5 ghante 1 ban jaata

for har car
    timeTaken = (double)(target - pos) / speed
    if (stack khaali  ||  timeTaken > st.top())
        st.push(timeTaken)

return st.size()
```

[CODE](../06_STACK/15_car_fleet.cpp)

