# PATTERN 5: MATRIX

2D grid pe index ka khel. Yahan koi ek template nahi: har sawaal ki apni chaal hai.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| jis cell me 0, uski poori row aur col 0 karo | do pass: pehle nishaan, phir 0 | Set Matrix Zeroes |
| server, same row ya col me koi aur ho | do pass: pehle ginti, phir `> 1` | Count Servers |
| ghadi ki disha me, bahar se andar | chaar deewar: top, right, bottom, left | Spiral Matrix |
| row ko column banao | `ans[i][j] = matrix[j][i]`, naya col x row | Transpose |
| 90 degree ghumao, usi matrix me | transpose (swap se) + har row ulti | Rotate Image |

**Matrix nahi:** islands, rotting oranges = GRAPHS (BFS / DFS). Search 2D Matrix = BINARY SEARCH. Sirf 1 ka rectangle = STACK.

---

## 1. SET MATRIX ZEROES ([LC-73](https://leetcode.com/problems/set-matrix-zeroes/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** number ki matrix · **SHART:** jis cell me 0, uski poori row aur poora col 0 · **LAUTANA:** kuch nahi, USI matrix ko badlo

```
Input:  1 1 1        Output:  1 0 1
        1 0 1                 0 0 0
        1 1 1                 1 0 1
```

**Pehchaan:** 0 dekhte hi row / col 0 nahi kar sakte, warna naye bane 0 bhi asli lagenge.
Isliye pehle sirf YAAD rakho asli 0 kahan the, 0 baad me karo.

**TEMPLATE**

```
vector<int> zeroRow(row, -1);                -1 = is row me koi 0 nahi dikha. Ek khaana har row ka
vector<int> zeroCol(col, -1);                ek khaana har col ka. Map nahi chahiye, do vector kaafi

for i, for j                                 PASS 1: sirf nishaan, matrix ko haath nahi
    if (matrix[i][j] == 0)
        zeroRow[i] = 1;
        zeroCol[j] = 1;

for i, for j                                 PASS 2: ab 0 karo
    if (zeroRow[i] == 1 || zeroCol[j] == 1)  || : row ya col, koi ek bhi nishaan wala ho to 0
        matrix[i][j] = 0;
```

**Ek hi pass me 0 kyun nahi kar sakte**

```
ek hi pass, 0 milte hi uski row aur col 0 kar di:
(1,1)  asli 0              ->  row 1 aur col 1 sab 0
(1,2)  pehle 1 tha, ab 0   ->  ise bhi asli samjha, row 1 aur col 2 sab 0
(2,1)  pehle 1 tha, ab 0   ->  row 2 aur col 1 sab 0
(2,2)  pehle 1 tha, ab 0   ->  row 2 aur col 2 sab 0

ant me   1 0 0        sahi   1 0 1
         0 0 0               0 0 0
         0 0 0               1 0 1
```

[CODE](../05_MATRIX/01_set_matrix_zeroes.cpp)

---

## 2. COUNT SERVERS THAT COMMUNICATE ([LC-1267](https://leetcode.com/problems/count-servers-that-communicate/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** 0 / 1 grid, 1 = server · **SHART:** baat tabhi jab do server ek hi row ya ek hi col me · **LAUTANA:** kitne server kisi doosre se baat kar sakte hain

```
Input:  1 1 0
        0 0 0
        0 0 1
Output: 2        (row 0 ke dono. (2,2) wala akela hai)
```

**Pehchaan:** har server pe uski poori row aur col ghoomna bhaari hai. Pehle gin ke rakh lo: har row me kitne, har col me kitne.
Set Matrix Zeroes jaisa hi do pass, bas nishaan ki jagah GINTI.

**TEMPLATE**

```
vector<int> rowCount(m, 0);                  m = kitni row
vector<int> colCount(n, 0);                  n = kitne col

for i, for j                                 PASS 1: gino
    if (grid[i][j] == 1)
        rowCount[i]++;
        colCount[j]++;

for i, for j                                 PASS 2: faisla
    if (grid[i][j] == 1 && (rowCount[i] > 1 || colCount[j] > 1))
        ans++;                               server ki ginti, jodi ki nahi: row 0 ke dono alag-alag gine

return ans;
```

**`> 1` kyun, `>= 1` kyun nahi**

```
rowCount = [2, 0, 1]        colCount = [1, 1, 1]

(2,2) wala server:  rowCount[2] = 1,  colCount[2] = 1.   Wo 1 khud wahi hai, saathi koi nahi

> 1   ->  2      sahi
>= 1  ->  3      akela bhi gin liya
```

[CODE](../05_MATRIX/04_count_servers_communicate.cpp)

---

## 3. SPIRAL MATRIX ([LC-54](https://leetcode.com/problems/spiral-matrix/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** matrix · **SHART:** spiral order: bahar se andar, ghadi ki disha me · **LAUTANA:** saare number ki ek LIST

```
Input:  1 2 3
        4 5 6
        7 8 9
Output: [1, 2, 3, 6, 9, 8, 7, 4, 5]
```

**Pehchaan:** chaar deewar: top, bottom, left, right. Ek deewar chhaapo, use turant andar khiskao. Jab deewarein ek doosre ko paar kar jaayein, khatam.

**TEMPLATE**

```diff
  int top = 0, bottom = row - 1, left = 0, right = col - 1;

  while (top <= bottom && left <= right)       ek chakkar = ek gola. <= : akeli row ya col bhi chhaapni hai
      for (int i = left; i <= right; i++)      1. TOP row, left se right
          ans.push_back(matrix[top][i]);
      top++;                                   chhap gayi, turant andar: agla loop ye kona dobara na le

      for (int i = top; i <= bottom; i++)      2. RIGHT col, top se bottom
          ans.push_back(matrix[i][right]);
      right--;

-     if (top <= bottom)
          for (int i = right; i >= left; i--)  3. BOTTOM row, right se left
              ans.push_back(matrix[bottom][i]);
          bottom--;

      if (left <= right)                       wahi baat left col ke liye
          for (int i = bottom; i >= top; i--)  4. LEFT col, bottom se top
              ans.push_back(matrix[i][left]);
          left++;

  return ans;
```

**Ye laal kyun:** while ne shart upar jaanchi thi, par `top++` aur `right--` uske BAAD hue. Tab tak bottom row ya left col bachi hi na ho, ye ho sakta hai.

```
[[1, 2, 3]]   ek hi row                          [[1], [2], [3]]   ek hi col
top row chhapi 1 2 3,  top = 1,  bottom = 0      top row 1,  right col 2 3,  right = -1,  left = 0

if (top <= bottom) ke saath :  1 2 3             if (left <= right) ke saath :  1 2 3
is if ke bina               :  1 2 3 2 1         is if ke bina               :  1 2 3 2
                               wahi row ulti dobara                             2 dobara
```

**Chaaron deewar kaise khiskti hain**

```
gola 1     top row       1 2 3        top = 1
           right col     6 9          right = 1
           bottom row    8 7          bottom = 1
           left col      4            left = 1

gola 2     top row       5            top = 2          (top = bottom = left = right = 1 tha)
           right col     kuch nahi    right = 0
           bottom row    2 <= 1 nahi, if ne roka
           left col      1 <= 0 nahi, if ne roka

while      2 <= 1 nahi, khatam
```

[CODE](../05_MATRIX/02_spiral_matrix.cpp)

---

## 4. TRANSPOSE MATRIX ([LC-867](https://leetcode.com/problems/transpose-matrix/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** matrix (row x col) · **SHART:** row ban jaaye column: `matrix[i][j]` naye me `[j][i]` pe · **LAUTANA:** NAYI matrix (col x row)

```
Input:  1 2 3        Output:  1 4
        4 5 6                 2 5
                              3 6
```

**Pehchaan:** (i, j) ka number (j, i) pe. Matrix square na ho to shape bhi palat-ti hai: 2 x 3 ka 3 x 2.

**TEMPLATE**

```
vector<vector<int>> ans(col, vector<int>(row, -1));      naya col x row. row x col nahi

for (int i = 0; i < col; i++)                i aur j ANS ke khaane hain, isliye i < col, j < row
    for (int j = 0; j < row; j++)
        ans[i][j] = matrix[j][i];

return ans;
```

**`ans` ka size col x row kyun**

```
3 purane me (0,2) pe hai, naye me (2,0) pe jaayega.
naya row x col (2 x 3) banaya to usme row 2 hai hi nahi. Naya 3 x 2 chahiye = col x row
```

[CODE](../05_MATRIX/03_transpose.cpp)

---

## 5. ROTATE IMAGE ([LC-48](https://leetcode.com/problems/rotate-image/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n x n matrix · **SHART:** 90 degree clockwise ghumao, nayi matrix banana mana · **LAUTANA:** kuch nahi, USI matrix ko badlo

```
Input:  1 2 3        Output:  7 4 1
        4 5 6                 8 5 2
        7 8 9                 9 6 3
```

**Pehchaan:** ghumana mat socho. Pehle TRANSPOSE, phir har ROW ulti.

```
1 2 3       transpose       1 4 7       har row ulti       7 4 1
4 5 6       -------->       2 5 8       ----------->       8 5 2
7 8 9                       3 6 9                          9 6 3
```

**Upar TRANSPOSE ki hi baat (i, j) <-> (j, i), bas usi matrix me:**

```diff
  for (int i = 0; i < n; i++)
-     for (int j = i; j < n; j++)                  Transpose me j = 0 se tha. Yahan j = i se
          swap(matrix[i][j], matrix[j][i]);        = nahi, swap: usi matrix me likh rahe hain

  for (int i = 0; i < n; i++)                      transpose POORA hone ke baad
      reverse(matrix[i].begin(), matrix[i].end());
```

**Ye laal kyun:** j = 0 se chale to har jodi DO baar swap hoti hai, aur matrix wapas waisi hi ban jaati hai.

```
j = 0 se :   i = 0, j = 1   (0,1) aur (1,0) swap        2 aur 4 badle
             i = 1, j = 0   (1,0) aur (0,1) phir swap   2 aur 4 wapas apni jagah

transpose hua hi nahi:  1 2 3 / 4 5 6 / 7 8 9.    Row ulti ke baad  3 2 1 / 6 5 4 / 9 8 7     galat
```

**`swap` kyun, `matrix[i][j] = matrix[j][i]` kyun nahi**

```
(0,1) me 4 likh diya. Ab (1,0) me 2 chahiye, par 2 mit chuka hai.
= se ant me  7 4 1 / 8 5 4 / 9 8 7  aata.   Sahi  7 4 1 / 8 5 2 / 9 6 3
```

[CODE](../05_MATRIX/05_rotate_image.cpp)
