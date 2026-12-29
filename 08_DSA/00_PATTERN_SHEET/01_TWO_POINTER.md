# PATTERN 01: TWO POINTER

Do ungli ek saath chalao: dono kinaron se andar, ya ek padhne wali (fast) aur ek likhne wali (slow). Ek hi chakkar me kaam, O(n).

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| in-place hatao / aage karo, order wahi rahe | slow, fast dono 0 se | Move Zeroes, Remove Duplicates, Remove Element |
| aage se aur peeche se same? | dono kinare, milao, andar aao | Palindrome (teeno) |
| dono kinaron ke galat wale aapas me badlo | dono kinare, dono galat ho tab swap | Reverse Vowels, Sort by Parity |
| SORTED me jodi, jod = target | dono kinare, jod chhota to left, bada to right | Two Sum II, Sum of Squares |
| teen number ka jod 0 | sort + ek pakka + Two Sum II | 3Sum |
| do line ke beech SABSE BADA paani | dono kinare, chhoti line hilao | Container |
| har gaddhe ka paani JODO | dono kinare + leftMax, rightMax | Trapping |
| sorted hai, bada number kinare pe | jawab PEECHE se bharo | Squares, Merge Sorted |
| sirf 0, 1, 2 | teen ungli: low, mid, high | Sort Colors |
| ek string doosri me usi kram me | har string pe ek ungli | Is Subsequence |
| kitni substring palindrome | har i se BAHAR phailo | Palindromic Substrings |

**Kab NAHI:** bina sorted array me jodi ka jod = hashing (03). Sabse bada EK block (Histogram) = stack (06). Lagaatar hissa jiska jod / ginti chahiye = sliding window (02).

---

## 1. MOVE ZEROES ([LC-283](https://leetcode.com/problems/move-zeroes/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number, beech me 0 bhi · **SHART:** saare 0 end me, baaki usi order me, naya array nahi (in-place) · **LAUTANA:** kuch nahi, wahi array badlo

```
Input:  nums = [0,1,0,3,12]
Output: [1,3,12,0,0]
```

**Pehchaan:** in-place + order wahi rahe = ek ungli padhe (fast), ek yaad rakhe agla non-zero kahan baithega (slow).

**TEMPLATE** (yahi aage Remove Duplicates aur Remove Element me copy hoga)

```
int slow = 0, fast = 0;                      dono 0 se. fast ko 1 se shuru mat karo

while (fast < nums.size())
    if (nums[fast] != 0)                     jaanch FAST pe, slow pe nahi
        swap(nums[slow], nums[fast]);
        slow++;                              jagah bhar gayi, tabhi slow aage
    fast++;                                  if ke BAHAR: fast har baar chalta hai
```

**Jaanch `fast` pe kyun, `slow` pe kyun nahi**

```
sahi  :  fast 1 (1) gaya index 0 pe      1  0  0  3  12
         fast 3 (3) gaya index 1 pe      1  3  0  0  12
         fast 4 (12) gaya index 2 pe     1  3  12 0  0

fast = 1 se, aur "nums[slow] == 0 ho to swap" likha hota:
         jawab 1  0  3  12  0 aata.      1 aur 3 ke beech 0 reh gaya
```

Slow sirf jagah hai. Kya uthana hai wo fast tay karta hai.

[CODE](../01_TWO_POINTER/01_move_zeroes.cpp)

---

## 2. REMOVE DUPLICATES FROM SORTED ARRAY ([LC-26](https://leetcode.com/problems/remove-duplicates-from-sorted-array/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** SORTED number, kuch dohraye · **SHART:** har number ek baar, isi array me, pehle k index pe wahi unique number · **LAUTANA:** kitne bache (k)

```
Input:  nums = [1,1,2]
Output: k = 2, [1,2,...]
```

**Pehchaan:** sorted hai, to dohra number hamesha bagal me. "Naya number" = jo pichhle rakhe hue se alag ho.

**Upar MOVE ZEROES copy kar, bas:**

```diff
  if (nums[slow] != nums[fast])                nums[fast] != 0 ki jagah. slow ab PICHHLE UNIQUE pe khada hai
-     slow++;                                  PEHLE aage. Move Zeroes me pehle kaam, phir slow++ tha
      nums[slow] = nums[fast];                 swap ki jagah seedha likho
  return slow + 1;                             slow index hai, ginti ek zyada
```

**Ye laal kyun:** Move Zeroes me slow KHAALI jagah pe khada tha, to pehle bharo phir badho. Yahan slow ek RAKHE HUE number pe khada hai, us pe likha to wo mit jaata.

```
index :  0  1  2
nums  :  1  1  2

fast 1 (1) :  nums[0] jaisa, chhodo
fast 2 (2) :  naya.   slow 0 -> 1,  nums[1] = 2         1  2  2      k = 1 + 1 = 2

pehle likha, phir slow++ :   nums[0] = 2                 2  1  2      pehla 1 mit gaya
```

[CODE](../01_TWO_POINTER/09_remove_duplicates_sorted.cpp)

---

## 3. REMOVE ELEMENT ([LC-27](https://leetcode.com/problems/remove-element/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number + val · **SHART:** val wale saare hatao, isi array me, pehle k me val na ho · **LAUTANA:** kitne bache (k)

```
Input:  nums = [3,2,2,3], val = 3
Output: k = 2, [2,2,...]
```

**Pehchaan:** Move Zeroes hi hai: wahan 0 chhoda, yahan val.

**Upar MOVE ZEROES copy kar, bas:**

```
if (nums[fast] != val)                       0 ki jagah val
    nums[slow] = nums[fast];                 swap ki jagah seedha likho: peeche kya bacha, farak nahi
    slow++;                                  kram Move Zeroes wala (pehle likho). Remove Duplicates wala nahi:
                                             index 0 pe khud val ho sakta hai, use chhoda to wo reh jaata
return slow;                                 + 1 nahi: slow agli KHAALI jagah pe hai, wahi ginti
```

**Teeno ek nazar me**

| | Move Zeroes | Remove Duplicates | Remove Element |
|---|---|---|---|
| slow kahan khada | agli khaali jagah | pichhla unique | agli khaali jagah |
| kise rakhna | `nums[fast] != 0` | `nums[slow] != nums[fast]` | `nums[fast] != val` |
| kram | swap, phir `slow++` | `slow++`, phir likho | likho, phir `slow++` |
| lautana | kuch nahi | `slow + 1` | `slow` |

[CODE](../01_TWO_POINTER/14_remove_element.cpp)

---

## 4. VALID PALINDROME (sirf chhote character) ([GFG](https://www.geeksforgeeks.org/problems/palindrome-string0817/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string, sirf lowercase character · **SHART:** aage se aur peeche se ek jaisi · **LAUTANA:** haan / na

```
Input:  s = "racecar"
Output: true
```

**Pehchaan:** "aage-peeche same" = ek ungli shuru pe, ek aakhir pe, milao aur andar aao.

**TEMPLATE** (yahi aage Palindrome Full aur Palindrome II me copy hoga)

```
int left = 0, right = s.size() - 1;          size - 1: aakhri index. size pe kuch nahi hai

while (left <= right)
    if (s[left] != s[right])
        return false;                        ek bhi alag, aage dekhne ki zaroorat nahi
    left++;
    right--;

return true;                                 beech ka akela character khud se same, farak nahi
```

[CODE](../01_TWO_POINTER/02_valid_palindrome.cpp)

---

## 5. VALID PALINDROME ([LC-125](https://leetcode.com/problems/valid-palindrome/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string me kuch bhi: space, comma, bade character, digit · **SHART:** palindrome, sirf letter aur digit gino, bade-chhote ek maano · **LAUTANA:** haan / na

```
Input:  s = "A man, a plan, a canal: Panama"
Output: true
```

**Pehchaan:** upar wala hi, bas jo character ginti me nahi us pe ungli ko akele aage badhna hai.

**Upar VALID PALINDROME copy kar, bas loop ke andar:**

```
if (tolower(s[left]) == tolower(s[right]))   upar != pe false tha. Yahan ULTA: pehle "same hai?" poochho,
    left++;                                  kyunki alag hone ki wajah space / comma bhi ho sakti hai
    right--;
else if (!isalnum(s[left]))                  left letter / digit nahi: sirf left hile
    left++;
else if (!isalnum(s[right]))
    right--;
else
    return false;                            dono letter / digit hain, phir bhi alag: tabhi false
```

```
left 0 (A),      right 29 (a) :  chhota karke same, dono andar
left 1 (space),  right 28 (m) :  alag.  space ginti me nahi, sirf left aage.   Yahan false bolte to galat
left 2 (m),      right 28 (m) :  same, dono andar
```

[CODE](../01_TWO_POINTER/16_valid_palindrome_full.cpp)

---

## 6. VALID PALINDROME II ([LC-680](https://leetcode.com/problems/valid-palindrome-ii/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string · **SHART:** palindrome ho, ya zyada se zyada EK character hata ke ban jaaye · **LAUTANA:** haan / na

```
Input:  s = "abca"
Output: true        ('c' hatao "aba", ya 'b' hatao "aca")
```

**Pehchaan:** pehle mismatch tak sab upar jaisa. Mismatch pe ek hatane ka mauka hai, par kaunsa hatana hai pata nahi: dono try karo.

**Upar VALID PALINDROME (4) copy kar, bas:**

```
if (s[left] != s[right])                     return false ki jagah DO RAASTE:
    return isPalindrome(s, left + 1, right) || isPalindrome(s, left, right - 1);
                                             left wala hata ke dekho, YA right wala. Koi ek bana to true.
                                             Seedha return: mauka ek hi tha, aage loop nahi chalana

bool isPalindrome(string s, int left, int right)        upar wala (4) hi, alag function. Bas 0 aur size - 1
                                                        ki jagah left, right bahar se aate hain
```

```
a b c a      left 0, right 3 :  a, a same
             left 1, right 2 :  b, c alag.   isPalindrome(s, 2, 2) = "c" true.   jawab true

a b c d a    left 1, right 3 :  b, d alag.   (2, 3) = "cd" nahi,   (1, 2) = "bc" nahi.   jawab false
```

[CODE](../01_TWO_POINTER/10_valid_palindrome_II.cpp)

---

## 7. REVERSE VOWELS OF A STRING ([LC-345](https://leetcode.com/problems/reverse-vowels-of-a-string/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string · **SHART:** sirf vowels (a e i o u, bade bhi) ka order ulta, baaki character apni jagah · **LAUTANA:** badli hui string

```
Input:  s = "hello"
Output: "holle"
```

**Pehchaan:** Palindrome (5) jaisi chaal: jo ginti me nahi us pe ungli akele hile. Bas milane ki jagah SWAP.

**Upar VALID PALINDROME (5) copy kar, bas:**

```
while (left < right)                         <= ki jagah <. Mil gaye to ruko: akele ko khud se swap nahi karna
    if (isVowel(s[left]) && isVowel(s[right]))
        swap(s[left], s[right]);             dono vowel: badlo, dono andar
        left++;
        right--;
    else if (!isVowel(s[left]))              !isalnum ki jagah !isVowel
        left++;
    else                                     left vowel pe khada hai, to right hi vowel nahi
        right--;
return s;                                    return false wali shaakh gayi: yahan galat kuch hota hi nahi

isVowel me bade A E I O U bhi                "IceCreAm" me I aur A bhi vowel
```

```
h e l l o      left 0 (h), right 4 (o) :  h vowel nahi, left aage
               left 1 (e), right 4 (o) :  dono vowel, swap.     h o l l e
               left 2 (l), right 3 (l) :  left aage.   left 3, right 3, ruk gaye
```

[CODE](../01_TWO_POINTER/12_reverse_vowels.cpp)

---

## 8. SORT ARRAY BY PARITY ([LC-905](https://leetcode.com/problems/sort-array-by-parity/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number · **SHART:** saare even pehle, saare odd baad me, aapas me kisi bhi order me · **LAUTANA:** wahi array, badla hua

```
Input:  nums = [3,1,2,4]
Output: [4,2,1,3]        (koi bhi jisme even pehle)
```

**Pehchaan:** do hi hisse hain, to do ungli kaafi. Left pe odd aur right pe even = dono galat jagah, aapas me badlo.

**Upar REVERSE VOWELS copy kar, bas:**

```
if (nums[left] % 2 != 0 && nums[right] % 2 == 0)        "dono vowel" ki jagah "left ODD aur right EVEN"
    swap(nums[left], nums[right]);
    left++;
    right--;
else if (nums[left] % 2 == 0)                left even = pehle se sahi jagah, left aage
    left++;
else                                         left odd hai, to right bhi odd = right sahi jagah
    right--;
return nums;
```

Left even aur right odd ho to dono pehle se sahi hain. Wahan swap kar diya to bigad jaata, isliye swap sirf pehli shaakh me.

```
3 1 2 4      left 0 (3), right 3 (4) :  odd, even.  swap     4 1 2 3
             left 1 (1), right 2 (2) :  odd, even.  swap     4 2 1 3
```

[CODE](../01_TWO_POINTER/13_sort_array_by_parity.cpp)

---

## 9. TWO SUM II - INPUT ARRAY IS SORTED ([LC-167](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** SORTED number + target · **SHART:** do number ka jod = target · **LAUTANA:** dono ke index, 1 se gine hue (na mile to -1, -1)

```
Input:  numbers = [2,7,11,15], target = 9
Output: [1,2]
```

**Pehchaan:** SORTED + jodi ka jod. Jod chhota aaya to left aage (bada number milega), bada aaya to right peeche.
Sorted na hota to hashmap (03 HASHING).

**TEMPLATE** (yahi aage Sum of Squares aur 3Sum me copy hoga)

```
int left = 0, right = nums.size() - 1;

while (left < right)                         <= nahi: ek hi number do baar gin jaata
    if (nums[left] + nums[right] == target)
        return {left + 1, right + 1};        + 1: sawaal index 1 se ginta hai
    else if (nums[left] + nums[right] < target)
        left++;                              jod chhota: left aage gaya to hi jod badhega
    else
        right--;                             2 + 15 = 17 bada,  2 + 11 = 13 bada,  2 + 7 = 9 mila

return {-1, -1};
```

[CODE](../01_TWO_POINTER/07_two_sum_sorted.cpp)

---

## 10. SUM OF SQUARE NUMBERS ([LC-633](https://leetcode.com/problems/sum-of-square-numbers/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ek number c · **SHART:** do poore number a, b jinka a * a + b * b = c (a aur b same bhi, 0 bhi) · **LAUTANA:** haan / na

```
Input:  c = 5
Output: true        (1 * 1 + 2 * 2)
```

**Pehchaan:** array diya hi nahi, par jodi wahi hai: 0 se sqrt(c) tak ke number khud ek sorted line hain. Us line pe Two Sum II.

**Upar TWO SUM II copy kar, bas:**

```
int low = 0, high = sqrt(c);                 array ke kinaron ki jagah. low 0 se: c = 4 pe 0 + 4 bhi jawab.
                                             high sqrt(c): isse bada number akela hi c paar kar deta
while (low <= high)                          < ki jagah <=. Yahan ek hi number do baar chalta hai:
                                             c = 2 pe low 1, high 1,  1 + 1 = 2.   < se false aata
    long long ans = (long long)low * low + (long long)high * high;
                                             cast guna se PEHLE. 46341 * 46341 int me nahi samaata
    if (ans == c) return true;               index ki jagah true
    else if (ans < c) low++;
    else high--;
return false;
```

[CODE](../01_TWO_POINTER/15_sum_of_square_numbers.cpp)

---

## 11. 3SUM ([LC-15](https://leetcode.com/problems/3sum/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number (minus bhi, dohraye bhi), sorted nahi · **SHART:** teen number ka jod 0, ek hi group do baar nahi · **LAUTANA:** saare group ki LIST

```
Input:  nums = [-1,0,1,2,-1,-4]
Output: [-1,-1,2], [-1,0,1]
```

**Pehchaan:** teen number = ek ko pakka karo (i), baaki do ka jod = -nums[i]. Ye baaki kaam Two Sum II hai, isliye pehle SORT.

**Upar TWO SUM II copy kar, bas use ek loop ke andar rakho:**

```diff
  sort(begin(nums), end(nums));                -4 -1 -1 0 1 2.  Two Sum II sorted pe hi chalta hai

  for (int i = 0; i < nums.size(); i++)
      if (i > 0 && nums[i] == nums[i - 1])     dohra i chhodo, warna wahi group dobara.
          continue;                            i > 0 PEHLE, warna nums[-1]

      int low = i + 1, high = nums.size() - 1, sum = -nums[i];       low i ke BAAD se, 0 se nahi

      while (low < high)
          if (nums[low] + nums[high] == sum)
              ans.push_back({nums[low], nums[high], nums[i]});        return ki jagah: aur group bhi ho sakte
              while (low < high && nums[low] == nums[low + 1])   low++;
              while (low < high && nums[high] == nums[high - 1]) high--;
                                               low < high PEHLE, warna nums[low + 1] bahar padh sakta hai
-             low++;
-             high--;
          else if (nums[low] + nums[high] < sum) low++;
          else high--;

  return ans;
```

**Ye laal kyun:** dohra chhodne wale do loop ungli ko AAKHRI dohre pe chhodte hain, naye number pe nahi. Ek kadam aur na chalo to wahi group phir banta hai.

```
-2 0 0 2 2,  i = 0 (-2),  sum = 2

low 1 (0), high 4 (2) :  0 + 2 = 2 mila.    [0, 2, -2] likha
dohra chhoda          :  low 1 -> 2 (aakhri 0),   high 4 -> 3 (aakhri 2)
                         low 2 (0), high 3 (2) :  abhi bhi wahi 0 aur 2 pe khade hain

low++, high-- kiya    :  low 3, high 2.  loop khatam
nahi kiya             :  phir 0 + 2 = 2, phir wahi group, ungli hilti hi nahi.  Kabhi nahi rukta
```

Dohra TEEN jagah chhodna hai: i pe, low pe, high pe. Teeno se wahi group dobara aa sakta hai.

[CODE](../01_TWO_POINTER/04_three_sum.cpp)

---

## 12. CONTAINER WITH MOST WATER ([LC-11](https://leetcode.com/problems/container-with-most-water/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** khadi lines ki height · **SHART:** koi bhi DO line chuno, paani = chhoti line ki height x beech ka distance · **LAUTANA:** sabse zyada paani

```
Input:  height = [1,8,6,2,5,4,8,3,7]
Output: 49        (index 1 (8) aur index 8 (7):  7 x 7)
```

**Pehchaan:** do line ke beech SABSE BADA paani. Dono kinaron se shuru: distance wahin sabse bada hai, andar aaye to sirf ghatega.

**TEMPLATE**

```
int low = 0, high = height.size() - 1, max_area = INT_MIN;

while (low < high)                           < : ek hi line pe distance 0
    int width = high - low;
    int area = width * min(height[low], height[high]);      paani chhoti line tak hi rukta hai
    max_area = max(max_area, area);          seedha max_area = area nahi: 49 ke baad agla 18 aata hai

    if (height[low] < height[high])          CHHOTI line hilao: paani wahi rok rahi hai.
        low++;                               Badi hilayi to distance ghata, chhoti wahi rahi: area sirf ghatega
    else
        high--;

return max_area;
```

```
low 0 (1), high 8 (7) :  8 x 1 = 8.     1 chhoti, low++
low 1 (8), high 8 (7) :  7 x 7 = 49.    7 chhoti, high--
low 1 (8), high 7 (3) :  6 x 3 = 18     max 49 hi raha
```

[CODE](../01_TWO_POINTER/03_container_most_water.cpp)

---

## 13. TRAPPING RAIN WATER ([LC-42](https://leetcode.com/problems/trapping-rain-water/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** buildings ki height, har ek 1 chaudi · **SHART:** baarish ka paani gaddhon me rukta hai · **LAUTANA:** saare gaddhon ka KUL paani

```
Input:  height = [4,2,0,3,2,5]
Output: 9        (paani 0 2 4 1 2 0)
```

**Pehchaan:** Container = do line ke beech sabse bada paani. Yahan har gaddhe ka paani JODNA hai.
(Sabse bada EK block = Histogram, wo stack hai, ye nahi.)

Har building pe khade ho: paani = min(left ka sabse ooncha, right ka sabse ooncha) - apni height.
Har baar dono taraf dobara dhoondhna bekaar hai, isliye leftMax aur rightMax saath me chalte hain.

**TEMPLATE**

```diff
  int n = height.size();
  int left = 0, right = n - 1, leftMax = 0, rightMax = 0, ans = 0;

  while (left < right)                         < : jahan milte hain wo sabse oonchi deewar hai, us pe paani nahi
-     if (height[left] <= height[right])       faisla DEEWAR pe, leftMax / rightMax pe nahi
          if (leftMax > height[left])
              ans += leftMax - height[left];   leftMax se neeche hoon: itna paani mere upar
          else
              leftMax = height[left];          main hi nayi sabse oonchi deewar, mujh pe paani nahi
          left++;
      else                                     wahi sab right pe
          if (rightMax > height[right])
              ans += rightMax - height[right];
          else
              rightMax = height[right];
          right--;

  return ans;
```

**Ye laal kyun:** left wali deewar chhoti (ya barabar) hai, matlab right me usse badi deewar pakki khadi hai.
To left ka paani sirf leftMax se tay hoga, isliye left ko nipta do. leftMax / rightMax dekh ke taraf chuni to galat.

```
4 |  #     #
3 |  #     #                 index 1: left 4, right 4, apni 1     paani 3
2 |  #     #                 index 3: right me deewar nahi, beh jaata
1 |  #  #  #  #
  +------------
     0  1  2  3              jawab 3

sahi  (deewar pe)  :  4 <= 1 nahi, right 3: rightMax = 1.   4 <= 4, left 0: leftMax = 4.
                      1 <= 4, left 1:  4 > 1, ans += 3.                                    jawab 3
galat (leftMax <= rightMax pe) :  left 0: leftMax = 4.   right 3: rightMax = 1.   right 2: rightMax = 4.
                      Index 1 tak koi pahuncha hi nahi.                                   jawab 0
```

[CODE](../01_TWO_POINTER/17_trapping_rain_water.cpp)

---

## 14. SQUARES OF A SORTED ARRAY ([LC-977](https://leetcode.com/problems/squares-of-a-sorted-array/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** SORTED number (minus bhi) · **SHART:** dobara sort() nahi, O(n) · **LAUTANA:** naya array, har number ka square, wo bhi sorted

```
Input:  nums = [-4,-1,0,3,10]
Output: [0,1,9,16,100]
```

**Pehchaan:** -4 ka square 16, 3 ke 9 se bada. Yaani sabse BADA square hamesha kisi KINARE pe hai, beech me nahi.
Isliye dono kinare milao, aur jawab PEECHE se bharo.

**TEMPLATE** (yahi "peeche se bharo" aage Merge Sorted Array me)

```
vector<int> ans(nums.size(), -1);            size pehle se: index pe likhna hai, push_back nahi
int left = 0, right = nums.size() - 1, k = nums.size() - 1;         k = agli khaali jagah, peeche se

while (left <= right)                        <= : aakhri akela number bhi ans[0] me jaana hai.
                                             [-1,2] pe < se [-1,4] aata, sahi [1,4]
    if (nums[left] * nums[left] <= nums[right] * nums[right])
        ans[k] = nums[right] * nums[right];  16 vs 100:  100 gaya index 4 pe
        right--;
        k--;
    else
        ans[k] = nums[left] * nums[left];    16 vs 9:    16 gaya index 3 pe
        left++;
        k--;

return ans;
```

[CODE](../01_TWO_POINTER/06_squares_sorted_array.cpp)

---

## 15. MERGE SORTED ARRAY ([LC-88](https://leetcode.com/problems/merge-sorted-array/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** do SORTED array, nums1 me m asli number + peeche n khaali jagah, nums2 me n number · **SHART:** nums1 me hi milao, sorted rahe · **LAUTANA:** kuch nahi, nums1 badlo

```
Input:  nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3
Output: nums1 = [1,2,2,3,5,6]
```

**Pehchaan:** khaali jagah nums1 ke PEECHE hai. Aage se bhara to nums1 ke asli number mit jaate. Peeche se, bada pehle.

**Upar SQUARES ki tarah peeche se bharo, bas ungli do array pe:**

```
int i = m - 1, j = n - 1, k = m + n - 1;     i = nums1 ka aakhri ASLI, j = nums2 ka aakhri,
                                             k = nums1 ka aakhri index. m = 3, n = 3 pe 2, 2, 5
while (i >= 0 && j >= 0)                     && : koi ek khatam hua to -1 index padh lega
    if (nums1[i] < nums2[j])
        nums1[k] = nums2[j];                 ans[k] ki jagah nums1[k]: naya array nahi
        j--;
        k--;
    else                                     seedha else, "else if >" nahi: barabar (2 vs 2) bhi yahin aaye,
        nums1[k] = nums1[i];                 warna barabar pe na i chalta na j
        i--;
        k--;

while (i >= 0)                               nums1 ke bache pehle se apni jagah hain, ye na ho to bhi chalta
    nums1[k] = nums1[i];  i--;  k--;
while (j >= 0)                               ye ZAROORI: nums2 ke bache abhi nums1 me aaye hi nahi.
    nums1[k] = nums2[j];  j--;  k--;         nums2[j], nums1[j] nahi
```

**Aakhri `while (j >= 0)` kyun zaroori**

```
nums1 = 4 5 _ _  (m = 2),   nums2 = 1 2  (n = 2)

5 vs 2 :  5 gaya index 3 pe.     4 vs 2 :  4 gaya index 2 pe.      nums1 = 4 5 4 5,   i = -1,  j = 1
pehla loop ruk gaya, par 1 aur 2 abhi nums2 me hi pade hain
while (j >= 0) :  2 gaya index 1 pe, 1 gaya index 0 pe.            nums1 = 1 2 4 5
```

[CODE](../01_TWO_POINTER/08_merge_sorted_array.cpp)

---

## 16. SORT COLORS ([LC-75](https://leetcode.com/problems/sort-colors/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** sirf 0, 1, 2 · **SHART:** isi array me sort, sort() nahi, ek hi pass · **LAUTANA:** kuch nahi, wahi array badlo

```
Input:  nums = [2,0,2,1,1,0]
Output: [0,0,1,1,2,2]
```

**Pehchaan:** teen hisse = teen ungli. low = agla 0 kahan, high = agla 2 kahan, mid = padhne wali.

**TEMPLATE**

```
int low = 0, mid = 0, high = nums.size() - 1;

while (mid <= high)                          <= : high wala number abhi dekha nahi hai.
                                             [2,0,1] pe < se 1 0 2 reh jaata
    if (nums[mid] == 0)
        swap(nums[low], nums[mid]);
        low++;
        mid++;                               low se jo aaya wo mid pehle hi dekh chuka hai, aage badho
    else if (nums[mid] == 1)
        mid++;                               1 beech me hi rehta hai
    else if (nums[mid] == 2)
        swap(nums[mid], nums[high]);
        high--;                              mid++ NAHI
```

**2 mila to `mid++` kyun nahi**

```
index :  0  1  2
nums  :  1  2  0

mid 0 (1) :  mid = 1
mid 1 (2) :  high se swap        1  0  2      high = 1.   mid 1 pe ab 0 aaya hai, jo abhi dekha nahi
mid 1 (0) :  low se swap         0  1  2      sahi

2 pe mid++ bhi kiya hota :  mid 2 > high 1, loop khatam.     1  0  2 reh jaata
```

Low se aaya number dekha hua hota hai (mid wahan se guzar chuka). High se aaya number andekha.

[CODE](../01_TWO_POINTER/05_sort_colors.cpp)

---

## 17. IS SUBSEQUENCE ([LC-392](https://leetcode.com/problems/is-subsequence/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** do string s, t · **SHART:** t me se kuch character hata ke s bane, baaki ka order na badle · **LAUTANA:** haan / na

```
Input:  s = "abc", t = "ahbgdc"
Output: true
```

**Pehchaan:** ek string doosri me USI KRAM me. Har string pe ek ungli: i s pe, j t pe.

**TEMPLATE**

```
int i = 0, j = 0;

while (i < s.size() && j < t.size())         koi ek khatam, ruko
    if (s[i] == t[j])
        i++;                                 mila: dono aage
        j++;
    else
        j++;                                 nahi mila: sirf t aage. s ka wahi character abhi dhoondhna hai

if (i >= s.size())                           i ne poori s paar kar li = saare character kram se mil gaye
    return true;
return false;                                "acb" aur "abc": c ke baad b dhoondha, t khatam, i beech me ruka
```

[CODE](../01_TWO_POINTER/11_is_subsequence.cpp)

---

## 18. PALINDROMIC SUBSTRINGS ([LC-647](https://leetcode.com/problems/palindromic-substrings/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** string · **SHART:** substring palindrome ho, akela character bhi gino, alag jagah wali same substring alag · **LAUTANA:** kitni substring

```
Input:  s = "aaa"
Output: 6        (a, a, a, aa, aa, aaa)
```

**Pehchaan:** sliding window nahi: window badhne pe palindrome kabhi banta hai kabhi toot-ta hai, koi ek disha nahi.
Ulta chalo: har i ko BEECH maan ke bahar phailo. Jab tak dono taraf same, har phailav ek naya palindrome.

**TEMPLATE**

```
void solve(int i, int j, const string &s, int &count)        count me &: bina & ke bahar wala badhta hi nahi
    while (i >= 0 && j < s.size() && s[i] == s[j])           andar hai ya nahi PEHLE, phir s[i] == s[j]
        i--;
        j++;
        count++;                             loop ke ANDAR: har phailav ek naya palindrome

int count = 0;
for (int i = 0; i < s.size(); i++)
    solve(i, i, s, count);                   beech me EK character:  "a",  "aaa"
    solve(i, i + 1, s, count);               beech me DO character:  "aa".  Ye na ho to "abba" chhoot jaata
return count;
```

```
a a a        solve(0, 0) :  a                1
             solve(0, 1) :  aa               1
             solve(1, 1) :  a, phir aaa      2
             solve(1, 2) :  aa               1
             solve(2, 2) :  a                1
             solve(2, 3) :  j bahar          0          kul 6
```

[CODE](../01_TWO_POINTER/18_palindromic_substrings.cpp)
