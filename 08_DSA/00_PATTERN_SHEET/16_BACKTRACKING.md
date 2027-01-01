# PATTERN 16: BACKTRACKING

Backtracking = ped. Ek cheez daalo (push), uske saath aage jao (solve), wapas aa ke nikaalo (pop), phir agli cheez.

## Recursion alag se kuch nahi, loop ke andar loop hai

`i` ruka rehta hai, `j` apna poora kaam khatam karta hai, tab `i` aage badhta hai. `solve(i + 1)` = andar ek aur loop, uska apna `i`.
Kitne loop chahiye pehle se pata nahi, isliye function khud ko bulata hai.

```
for (i = index; ...)          upar wala loop
    push
    solve(i + 1)              ye bhi ek poora for loop hai. Upar wala yahin ruka hai
    pop                       wo loop khatam hua, tabhi yahan aaye. Ab i++
```

```
rotiyan 1, 2, 3.     pakda = push,   ruka = solve,   rakha = pop

i ke haath 1      j ke haath 2      k ke haath 3       [1, 2, 3]
i ke haath 1      j ke haath 2      k ne 3 rakhi, aage kuch nahi, gaya
i ke haath 1      j ne 2 rakhi, 3 pakdi                [1, 3]
i abhi bhi 1 pakde ruka hai, jab tak j poora na ho
```

## Ek hi template, bas teen khaali jagah

```
solve(index, temp):
    jawab likho                     (A) kab?
    for (i = ___ ; ...)             (B) kahan se?
        push
        solve( ___ )                (C) aage kya bheja?
        pop
```

```
(B) i = index     aage hi dekhna, [2,1] nahi chahiye     Subsets, Combinations, Combination Sum
    i = 0         [2,1] bhi chahiye, saath me used[]     Permutations
    i = 0         har jagah ka apna dabba                Letter Combinations

(C) i + 1         jo uthaya uske aage se                 Subsets, Combinations
    i             wahi number dobara le sakte            Combination Sum
    index + 1     agla dabba                             Letter Combinations
    kuch nahi     har call 0 se hi chalti hai            Permutations
```

<ins>**Element nikaala to turant `i` badhao, loop ka ek chakkar poora ho gaya.**</ins>

```
[1, 1, 6]

1 liya         [1]            index 0, i 0
1 liya         [1, 1]         index 1, i 1
6 liya         [1, 1, 6]      index 2, i 2

6 pop          [1, 1]         chakkar poora, i++
                              i 2 se 3.  3 < size?  nahi, loop khatam, call khatam

peeche aaye                   index 1, i 1       ye call yahin ruki hui thi, iska i hila nahi
1 pop          [1]            iska bhi chakkar poora, i++
                              i 1 se 2.  2 < size?  haan, saamne 6
6 liya         [1, 6]
```

Combinations me loop `i = index` hi rehta hai, bas PEHLI call `solve(1)`: number 1 se shuru hain.

## Sawaal dekh ke pehchaan

Example ka OUTPUT dekho, wahi batata hai loop kahan se chalega aur agli call me kya jaayega.

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| saare subset, ya k size ke saare group. `[1,2]` aur `[2,1]` ek hi | loop `i = index`, agli call `solve(i + 1)` | Subsets, Combinations |
| jod = target, ek hi number baar-baar: `[2,2,3]` | loop `i = index`, agli call `solve(i)` | Combination Sum |
| input me dohraaye number, par jawab me dohra nahi | sort + `i != index && nums[i] == nums[i - 1]` pe skip | Combination Sum II, Subsets II |
| saare ORDER: `[1,2,3]` aur `[2,1,3]` alag | loop `i = 0` + `used[]`, index hai hi nahi | Permutations |
| string ko tukdon me kaatne ke saare tareeke | loop `i = index` (i = tukde ka aakhri akshar), call `solve(i + 1)` | Palindrome Partitioning |
| har jagah ka akshar ALAG dabbe se: `"ad"` | loop `i = 0` (dabbe ke andar), call `solve(index + 1)` | Letter Combinations |
| n jode bracket ke saare sahi roop | loop nahi, do alag `if` | Generate Parentheses |
| grid me paas-paas chal ke word banao | mark, 4 taraf, un-mark | Word Search |

Kab backtracking NAHI: LIST maangi = backtracking. Sirf GINTI / max / min maangi = DP (17).
HAAN / NA dono me aata: Word Break me index 6 pe kaise bhi pahuncho, aage ka jawab wahi = DP. Word Search me kaunse cell use ho chuke uspe jawab badalta = backtracking.

---

## 1. SUBSETS ([LC-78](https://leetcode.com/problems/subsets/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number, sab alag · **SHART:** kitne bhi lo · **LAUTANA:** saare subset ki LIST, khaali bhi

```
Input:  nums = [1,2,3]
Output: [[],[1],[2],[3],[1,2],[1,3],[2,3],[1,2,3]]
```

**Pehchaan:** "SAARE subset" = list chahiye = backtracking. `[2,1]` wahi `[1,2]` hai, isliye sirf aage dekhna hai.

**Khud bharo:** (Combinations se Palindrome Partitioning tak sab isi ko badal ke bante)

```
solve(index, temp):
    ______________________              jawab kab likhna? [], [1], [1,2] sab subset hain
    for (i = ___ ; i < size ; i++)      [2,1] nahi chahiye
        push nums[ ___ ]                index khada rehta, i bhaagta
        solve( ___ )                    jo abhi uthaya uske aage se
        pop

pehli call solve(0)                     temp BAHAR banao aur & se bhejo: saari call ka ek hi temp
```

Base case alag se nahi: `index == n` hua to loop chalta hi nahi, call apne aap laut jaati.
"Chhodo" wali alag call bhi nahi: pop ke baad `i++` se agla number lena hi pichhle ko chhodna hai.

**`pop_back` kyun: [1, 3] kab bana**

```
index 0   i = 0   [1]
  index 1   i = 1   [1, 2]
    index 2   i = 2   [1, 2, 3]
  index 1   i = 2   [1, 3]         3 nikla, 2 nikla. index wahi, sirf i badha
index 0   i = 1   [2]

copy pe aise hi likho: har call ki ek line, index aur i saath.

2 andar pada rehta to 3 daalne pe phir [1, 2, 3] hi banta.
```

`index` ko pop nahi karna padta: `int index` har call ka apna hai. `temp` `&` se gaya hai, sabka ek hi, isliye haath se pop.

Jawab is order me bante: `[] [1] [1,2] [1,2,3] [1,3] [2] [2,3] [3]`

[CODE](../16_BACKTRACKING/01_subsets.cpp) (file me `solve2` dekho, upar wala `solve` purana lo / chhodo hai)

---

## 2. COMBINATIONS ([LC-77](https://leetcode.com/problems/combinations/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n aur k, number 1 se n tak · **SHART:** theek k number, order ka matlab nahi (`[1,2]` aur `[2,1]` ek hi) · **LAUTANA:** saare tareeke ki LIST

```
Input:  n = 4, k = 2
Output: [[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]
```

**Pehchaan:** Subsets hi, bas har subset nahi, sirf k size wale.

**Khud bharo:**

```
solve(index, temp):
    ______________________              jawab kab likhna? Subsets me har call me tha
    for (i = ___ ; i ___ n ; i++)       n khud bhi ek number hai: < ya <= ?
        push i                          nums hai hi nahi, number khud i
        solve( ___ )
        pop

pehli call solve(1)                     number 1 se shuru hain
```

**Loop phir se 1 se kyun nahi**

```
1 ko chuna     saathi 2, 3, 4       [1,2] [1,3] [1,4]      1 ka kaam khatam
2 ko chuna     loop phir 1 se       [2,1]                  ye [1,2] ban chuka. Isliye 2 sirf apne aage dekhe
```

[CODE](../16_BACKTRACKING/03_combinations.cpp)

---

## 3. COMBINATION SUM ([LC-39](https://leetcode.com/problems/combination-sum/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** positive number (sab alag) + target · **SHART:** jod theek target, ek number baar-baar · **LAUTANA:** saare tareeke ki LIST
>
> $\color{red}{\textbf{Padosi:}}$ LIST ki jagah "kitne tareeke" ya "kam se kam kitne" ho to Coin Change (17, DP)

```
Input:  candidates = [2,3,6,7], target = 7
Output: [[2,2,3],[7]]
```

**Pehchaan:** Output me `[[2,2,3],[7]]` LIST hai, ek number nahi.
Output me 2 do baar hai jabki input me ek hi 2 tha = wahi number dobara le sakte.

**Khud bharo:**

```
solve(index, target, temp):
    ______________________              ek line: kab ruk jaana hai
    ______________________              ek line: kab likhna hai
    for (i = index; i < size; i++)
        push nums[i]
        solve( ___ , target - nums[i])  wahi number dobara le sakte
        pop
```

Dono line sirf `target` pe banti hain, kyunki har call me wahi ghat raha hai.

```
2 daala            [2]           5 bacha
phir 2             [2,2]         3 bacha
phir 2             [2,2,2]       1 bacha, aage sab minus, 2 wapas nikla
i++ se 3           [2,2,3]       0 bacha, likha
```

**`solve(i)` hi, `solve(index)` kyun nahi**

```
[2, 3], target 7.   index = 0, loop ne 3 uthaya: i = 1, index ab bhi 0

solve(i)      = solve(1)     3 se aage chalo              [2,2,3]
solve(index)  = solve(0)     wapas 2 pe laut gaye         [2,2,3]  [2,3,2]  [3,2,2]     dohrav
```

Yahan loop ke andar se `index` nahi bhejte: wo apni jagah se hilta hi nahi.

**Yahin se Coin Change II: coupon wahi, bill wahi, bas sawaal ki shakal badli**

```
coupon 2, 3, 5      bill 8

"tareeke DIKHAO"         2+2+2+2    2+3+3    3+5      LIST       Combination Sum (yahi)
"KITNE tareeke hain"     3                            GINTI      Coin Change II (17, DP)
```

Dikhana hai to har tareeka haath me banana padega: push, `solve(i)`, pop.
Sirf ginna hai to banao mat: `take + notTake`. Dono me take pe `i` wahi rehta hai, coupon dobara le sakte hain.

[CODE](../16_BACKTRACKING/04_combination_sum.cpp) (file me `solve2` dekho, upar wala `solve` purana lo / chhodo hai)

---

## 4. COMBINATION SUM II ([LC-40](https://leetcode.com/problems/combination-sum-ii/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (dohraaye bhi) + target · **SHART:** jod theek target, har index zyada se zyada EK baar · **LAUTANA:** saare ALAG tareeke ki LIST

```
Input:  candidates = [10,1,2,7,6,1,5], target = 8
Output: [[1,1,6],[1,2,5],[1,7],[2,6]]
```

**Pehchaan:** Combination Sum hi, par do baat badli: number dobara nahi le sakte, aur input me same number do baar hai.
Do 1 hain: `[1,1,6]` chahiye (do alag index), par `[1,7]` sirf EK baar.

**Upar COMBINATION SUM copy kar, bas:**

```diff
  sort pehli call se pehle                           same number paas-paas aa jaayein

  for (i = index; i < size; i++)
-     if ( ____________ && nums[i] == nums[i - 1]) continue;       neeche ki KAATNA / BACHANA pe chala ke dekh
      push nums[i]
      solve( ___ , target - nums[i])                 har number ek hi baar
      pop
```

**[1, 7] do baar kahan se aata hai**

```
1, 1, 6, 7     target 8

pehle 1 ko chuna        aage khade:   1, 6, 7
doosre 1 ko chuna       aage khade:      6, 7        ye dono pehle 1 ke paas bhi the, to sirf dohrav
```

**Ye laal kyun:** `i > 0 && nums[i] == nums[i - 1]` likha to doosra 1 HAR jagah kat jaata, `[1,1,6]` bhi gum.

```
index 0   i = 0   [1]
  index 1   i = 1   [1, 1]       isi se [1,1,6]             BACHANA
index 0   i = 1   [1]            isi se [1,7] dobara        KAATNA

doosra 1 dono me wahi hai. Har line me i ko usi line ke index se milao.
```

[CODE](../16_BACKTRACKING/08_combination_sum_ii.cpp)

---

## 5. SUBSETS II ([LC-90](https://leetcode.com/problems/subsets-ii/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (dohraaye bhi) · **SHART:** kitne bhi lo · **LAUTANA:** saare ALAG subset ki LIST, khaali bhi

```
Input:  nums = [1,2,2]
Output: [[],[1],[1,2],[1,2,2],[2],[2,2]]
```

**Pehchaan:** Subsets + input me dohraaye number = Combination Sum II wali hi do cheez.

| | Subsets II | Combination Sum II |
|---|---|---|
| kiska code copy | Subsets | Combination Sum |
| jawab kab | har call me `push_back` | `target == 0` pe |
| dono me jodo | sort + `if (i != index && same)` | sort + wahi `if` |
| agli call | `i + 1`, pehle se hai | `i` ko `i + 1` karo |

**Upar SUBSETS copy kar, bas:**

```
sort                        bina sort [2,1,2] me dono 2 paas nahi, skip chookta
if ( ________ ) continue;   push se pehle. Wahi line jo Combination Sum II me
```

```
haath me teen patte: 1, 2, 2

pehla 2 haath me hai, doosra bhi uthaya       [2, 2]     nayi cheez, lo
pehla 2 chhod diya, doosra uthaya             [2]        pehle 2 se ban chuka, chhodo
```

```
[1, 2, 2]
skip nahi         :  [] [1] [1,2] [1,2,2] [1,2] [2] [2,2] [2]       8, [1,2] aur [2] do baar
i != index        :  [] [1] [1,2] [1,2,2] [2] [2,2]                 6
i != 0 likha      :  [] [1] [1,2] [2]                               [1,2,2] aur [2,2] gum
```

[CODE](../16_BACKTRACKING/09_subsets_ii.cpp)

---

## 6. PERMUTATIONS ([LC-46](https://leetcode.com/problems/permutations/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number, sab alag · **SHART:** SAB lene hain, ORDER badle to naya · **LAUTANA:** saare order ki LIST

```
Input:  nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
```

**Pehchaan:** Output me `[1,2,3]` aur `[2,1,3]` dono hain = order matter karta hai.
`[2,1,3]` me 2 ke baad peeche wala 1 aaya, to loop index se nahi, har baar 0 se.

**TEMPLATE** (soch SUBSETS ki, `index` ki jagah `used`)

```
solve(nums, ans, temp, used):                index hai hi nahi
    if (temp.size() == nums.size()) { ans.push_back(temp); return; }     sirf poori lambai pe likho

    for (int i = 0; i < nums.size(); i++)    index ki jagah 0: har jagah koi bhi number aa sakta
        if (used[i]) continue;               0 se chalne pe wahi number dobara na aaye, isliye used
        used[i] = true;
        temp.push_back(nums[i]);
        solve(nums, ans, temp, used);        na i, na i + 1: agli call bhi 0 se hi chalegi
        temp.pop_back();
        used[i] = false;                     lete waqt do kaam kiye the, wapas bhi dono.
                                             Ye bhoole to 1 hamesha ke liye band, [2,1,3] kabhi nahi banta
permute me:
    vector<bool> used(nums.size(), false);   temp ki tarah BAHAR banao, & se bhejo
    solve(nums, ans, temp, used);
```

```
1 liya         [1]            i 0
2 liya         [1, 2]         0 se chala: 1 used, chhoda.  i 1
3 liya         [1, 2, 3]      0 se chala: 1, 2 used, chhode.  i 2.  poora, likha

3 pop          [1, 2]         3 ka used bhi hata, i++
                              i 2 se 3.  3 < size?  nahi, khatam

peeche aaye                   i 1       ye call yahin ruki hui thi
2 pop          [1]            2 ka used bhi hata, i++
                              i 1 se 2.  2 < size?  haan, saamne 3
3 liya         [1, 3]
2 liya         [1, 3, 2]      agli call phir 0 se: 1 used, 2 khaali hai.  likha
```

[CODE](../16_BACKTRACKING/02_permutations.cpp)

---

## 7. PALINDROME PARTITIONING ([LC-131](https://leetcode.com/problems/palindrome-partitioning/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string · **SHART:** poori kaato, har tukda palindrome · **LAUTANA:** saare tareeke ki LIST
>
> $\color{red}{\textbf{Padosi:}}$ "har tukda di hui LIST me ho, kat sakti hai? haan / na" = Word Break (17, DP)

```
Input:  s = "aab"
Output: [["a","a","b"],["aa","b"]]
```

**Pehchaan:** "SAARE tareeke" + string ke tukde = Subsets hi, bas har chakkar me number nahi, ek TUKDA uthta hai.
Pehla tukda "a" ho, "aa" ho ya "aab", pehle se nahi pata, isliye loop har lambai try karta.

**TEMPLATE** (soch SUBSETS ki, number ki jagah tukda)

```diff
  partition me:  solve(s, 0, curr, ans)

  solve(s, index, curr, ans):
  if (index >= s.size()) { ans.push_back(curr); return; }      sirf poori string kat jaane pe likho

  for (int i = index; i < s.size(); i++)             index = tukde ka PEHLA akshar, i = AAKHRI akshar
      if (isPalindrome(s, index, i))                 neeche ki teeno line iske andar
-         curr.push_back(s.substr(index, ________ ));     "aa" pe chala ke dekh: index 0, i 1
          solve(s, ___ , curr, ans);                 agla tukda is tukde ke BAAD se
          curr.pop_back();

  isPalindrome(s, l, r):
      while (l <= r)
          if (s[l] != s[r]) return false;
          l++;  r--;
      return true;
```

**Ye laal kyun:** `substr` ko aakhri index nahi, LENGTH chahiye. Aur length me dono sire ginte hain, isliye `+ 1`.

```
s = a a b      "aa" kaatna hai:  index = 0,  i = 1

i - index + 1  =  1 - 0 + 1  =  2      substr(0, 2) = "aa"           [a,a,b]  [aa,b]
index - i + 1  =  0 - 1 + 1  =  0      substr(0, 0) = khaali         [a,a,b]  ["",b]
```

Word Break (17) me ulta hai: wahan loop seedha LENGTH pe chalta hai, isliye `substr(index, length)`.

**Agli call `i + 1` hi kyun**

```
solve(i + 1)         [a,a,b]  [aa,b]          sahi: "aa" ke baad b index 2 pe
solve(index + 1)     [a,a,b]  [aa,a,b]        "aa" ke baad index 1 ka "a" dobara aa gaya
```

[CODE](../16_BACKTRACKING/10_palindrome_partitioning.cpp)

---

## 8. LETTER COMBINATIONS OF A PHONE NUMBER ([LC-17](https://leetcode.com/problems/letter-combinations-of-a-phone-number/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** 2 se 9 ke digit ki string, keypad pe har digit = ek dabba (2 = abc, 3 = def) · **SHART:** har dabbe se EK, dabbon ka order wahi · **LAUTANA:** saare shabd ki LIST, khaali string pe khaali

```
Input:  digits = "23"
Output: ["ad","ae","af","bd","be","bf","cd","ce","cf"]
```

**Pehchaan:** "ad" me a digit 2 ke dabbe se aaya, d digit 3 ke dabbe se. Har jagah ka akshar ALAG dabbe se.
`index` = kaunsa digit (dabba), `i` = us digit ka kaunsa akshar (dabbe ke andar).

**TEMPLATE**

```diff
  solve(index, temp, mp, ans, digits):
      if (index >= digits.size()) { ans.push_back(temp); return; }

      string str = mp[digits[index]];                digit '2' ka "abc"
      for (int i = 0; i < str.size(); i++)           0 se: har dabbe ke SAARE akshar. i = index nahi
          temp.push_back(str[i]);
-         solve( ________ , temp, mp, ans, digits);  a ko d chahiye, apna b nahi
          temp.pop_back();

  letterCombinations:
      if (digits.size() == 0) return {};             warna ek khaali shabd [""] aa jaata
      mp['2'] = "abc";  mp['3'] = "def";  ...        key CHARACTER '2' hai, number 2 nahi
                                                     chaar akshar wale do:  '7' = "pqrs",  '9' = "wxyz"
      vector<string> ans;  string temp = "";         function ke ANDAR. Global rakha to doosri baar bulaane
      solve(0, temp, mp, ans, digits);               pe pichhle jawab bhi jud jaate
```

**Ye laal kyun:** a ko d chahiye, apna b nahi. a aur b ek hi dabbe me hain, d AGLE dabbe me.
Khud nikaalo: `i` badhao to kya milta hai (agla akshar), `index` badhao to kya milta hai (agla dabba)? a ko kaunsa chahiye?

```
"23"       index 0 = digit '2' = "abc",     index 1 = digit '3' = "def"

a liya (index 0, i = 0)    agla dabba index 1    d e f          ad ae af
b liya (index 0, i = 1)    agla dabba index 1    phir wahi d e f    bd be bf
                           i + 1 bheja to d (index 1, i 0) phir solve(1): wahi dabba dobara, "addd..." kabhi rukta nahi

loop i = index se chalaya to:  index 1 pe "def" me seedha e se shuru, saare d gum.   9 ki jagah 6
```

**Loop aur agli call, sab ek nazar me**

| Sawaal | loop kahan se | agli call | likhna kab |
|---|---|---|---|
| Subsets | `i = index` | `solve(i + 1)` | har call me |
| Combinations | `i = index`, `<= n` tak | `solve(i + 1)` | `temp.size() == k` |
| Combination Sum | `i = index` | `solve(i)`: wahi number dobara | `target == 0` |
| Combination Sum II | `i = index` + dohra skip | `solve(i + 1)` | `target == 0` |
| Subsets II | `i = index` + dohra skip | `solve(i + 1)` | har call me |
| Permutations | `i = 0` + `used[]` | index hai hi nahi | `temp.size() == nums.size()` |
| Palindrome Partitioning | `i = index` (i = tukde ka aakhri akshar) | `solve(i + 1)` | `index >= s.size()` |
| Letter Combinations | `i = 0` (digit ke akshar pe) | `solve(index + 1)`: agla digit | `index >= digits.size()` |

Ek line me: order matter kare to loop 0 se, nahi to index se. Dobara le sakte to `i`, nahi to `i + 1`.
Loop kisi aur cheez pe ho (digit ke akshar) to `index + 1`.

[CODE](../16_BACKTRACKING/07_letter_combinations_phone.cpp)

---

## 9. GENERATE PARENTHESES ([LC-22](https://leetcode.com/problems/generate-parentheses/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n jode bracket · **SHART:** har bracket sahi khule aur band ho (balanced) · **LAUTANA:** saari sahi string ki LIST

```
Input:  n = 2
Output: ["(())","()()"]
```

**Pehchaan:** har jagah do hi choice: '(' lagao ya ')'. Loop nahi, do `if`.

**TEMPLATE**

```
solve(open, close, path, ans, n):
    if (open == n && close == n) { ans.push_back(path); return; }

    if (open < n)                                    '(' n se zyada nahi
        solve(open + 1, close, path + '(', ans, n);  return NAHI lagana: neeche wala if bhi chalna hai

    if (close < open)                                close < n nahi: jitne khule utne hi band ho sakte,
        solve(open, close + 1, path + ')', ans, n);  warna ")(" ban jaata

generateParenthesis:
    solve(0, 0, "", ans, n);
```

Doosra `if` hai, `else if` nahi. SAARE banane hain, to jahan dono shart sach hain wahan DONO raaste chalne chahiye.
`else if` se "(" ke baad sirf "((" banta, "()" wala raasta kabhi nahi: n = 2 pe sirf "(())", "()()" gum.
`pop_back` nahi chahiye: `path + '('` har call ko nayi copy deta hai, purana path waisa hi rehta.

```
"("       open 1
"(("      open 2, ab aur nahi khul sakta
"(()"     phir  "(())"                  likha
wapas "(" pe, open 1, close 0
"()"      phir  "()("   phir  "()()"    likha
```

[CODE](../16_BACKTRACKING/06_generate_parentheses.cpp)

---

## 10. WORD SEARCH ([LC-79](https://leetcode.com/problems/word-search/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** akshar ki grid + ek word · **SHART:** sate hue cell (upar, neeche, left, right) se chalo, ek cell EK baar · **LAUTANA:** word banta hai? haan / na

```
Input:  A B C E
        S F C S
        A D E E        word = "ABCCED"
Output: true           (A -> B -> C -> neeche C -> neeche E -> left D)
```

**Pehchaan:** grid me RAASTA dhoondhna, aur ek cell ek raaste me ek hi baar = mark karo, 4 taraf jao, fail hua to un-mark.
(Islands me cell hamesha ke liye dubo dete the. Yahan wapas kholna padta hai.)

**TEMPLATE**

```
solve(board, word, index, i, j, m, n, vis):
    if (i < 0 || i >= m || j < 0 || j >= n || vis[i][j] || board[i][j] != word[index])
        return false;                        bahar wali jaanch PEHLE, warna board[i][j] hi bahar

    vis[i][j] = true;                        is raaste me ye cell dobara na aaye
    index++;                                 ye akshar mil gaya, ab agla chahiye

    if (solve(board, word, index, i + 1, j, m, n, vis) ||
        solve(board, word, index, i, j + 1, m, n, vis) ||
        solve(board, word, index, i - 1, j, m, n, vis) ||
        solve(board, word, index, i, j - 1, m, n, vis))
        return true;                         || : ek taraf mil gaya to baaki call hoti hi nahi

    vis[i][j] = false;                       un-mark: ye raasta fail, par doosre raaste ko yahi cell chahiye
    return index == word.size();             aakhri akshar pe index = length: chaaron fail, phir bhi true

exist:
    har cell (i, j) pe:
        if (board[i][j] == word[0])
            if (solve(board, word, 0, i, j, m, n, vis) == true) return true;
    return false;                            saare cell dekh liye, kahin nahi mila
```

**Un-mark kyun: laut-te waqt har cell khaali karte aao**

```
1 2 3 4
5 6 7 8

1 -> 2 -> 3 -> 4 -> 8        paancho visited
laute: 8 khaali, 4 khaali, 3 khaali, 2 khaali

1 -> 5 -> 6 -> 7 -> 8        ab ye raasta bhi chalega
1 -> 2 -> 6 -> 7 -> 8        aur ye bhi

un-mark na karte to 8 hamesha visited rehta, 8 tak doosra koi raasta pahunchta hi nahi
```

**`exist` me true pe hi return kyun**

```
C A A        word = "AAB"
A A A
B C D

loop ko pehle (0,1) wala A milta: uske raaste me B nahi, fail.
"fail hua to return false" likha hota to yahin poora jawab false.
Jabki (1,1) -> (1,0) -> (2,0) = A A B hai.   Ek A fail hua to agla A try karo.
```

KOI EK chahiye: loop ke andar true pe return, loop ke baad false.

[CODE](../16_BACKTRACKING/05_word_search.cpp)
