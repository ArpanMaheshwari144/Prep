## PATTERN 5 — MATRIX

> [!CAUTION]
> ## Arpan bhai, ye MATRIX hai.
>
> **BROAD IDEA:** 2D grid pe index-navigation (boundary/direction careful; copy-pen pe grid banao).
>
> **Aasaan shabdon me:** 2D grid pe index ka khel. Copy pe grid bana, boundary aur disha dhyaan se.
>
> **Yaad hai?** 25-Nov tune kaha tha: matrix ke chaaron (set zeroes, spiral, transpose, count servers) turant dimaag me aa gaye.

**Is file ke upar:** KAB · yahan nahi milengi

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** 2D matrix pe index ka khel: spiral, transpose, set zeroes, row / col ginti

<br>

---

<br>

### Kab NAHI

**★ YAHAN NAHI MILENGI** (grid dikhti hai, par technique alag hai):

- number of islands · rotting oranges · max area of island  ->  **PATTERN 13 (GRAPHS)**
  - grid hai, par kaam BFS/DFS ka hai — visit + mark + neighbors
- search 2D matrix  ->  **PATTERN 7 (BINARY SEARCH)**
  - naam me matrix hai, par rows sorted hain -> ek lambi sorted array maan lo

<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: ROW / COL KE DO ARRAY (2 pass)  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Set Matrix Zeroes (LC-73) -> Count Servers That Communicate (LC-1267).**
>
> Dhaancha (dono me same, tera hi code): DO pass. Pass-1 me har row / col ka hisaab do array me, pass-2 me usse faisla.
> ```
> Set Matrix Zeroes (LC-73)
>     vector<int> zeroRow(row, -1);                  (ek khaana har row ka)
>     vector<int> zeroCol(col, -1);                  (ek khaana har col ka)
>
>     for (int i = 0; i < row; i++)                  pass-1: sirf nishaan
>         for (int j = 0; j < col; j++)
>             if (matrix[i][j] == 0) {
>                 zeroRow[i] = 0;
>                 zeroCol[j] = 0;
>             }
>
>     for (int i = 0; i < row; i++)                  pass-2: ab 0 karo
>         for (int j = 0; j < col; j++)
>             if (zeroRow[i] == 0 || zeroCol[j] == 0)
>                 matrix[i][j] = 0;
>
>
> Count Servers That Communicate (LC-1267)           <- upar wala, bas NISHAAN ki jagah GINTI
>     vector<int> rowCount(m, 0);                    (m = kitni row)
>     vector<int> colCount(n, 0);                    (n = kitne col)
>
>     for (int i = 0; i < m; i++)                    pass-1: gino
>         for (int j = 0; j < n; j++)
>             if (grid[i][j] == 1) {
>                 rowCount[i]++;
>                 colCount[j]++;
>             }
>
>     int count = 0;
>     for (int i = 0; i < m; i++)                    pass-2: faisla
>         for (int j = 0; j < n; j++)
>             if (grid[i][j] == 1 && (rowCount[i] > 1 || colCount[j] > 1))
>                 count++;                           (> 1: khud ke alawa koi aur bhi)
>     return count;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Set Matrix Zeroes, LC-73):** pass-2 ki condition galat likhi, poori matrix 0 ho gayi (12-Jun).
>
> **Raasta:** ungli (0,0) wale 1 pe rakh.
>
> ```
> 1  1  1
> 1  0  1
> 1  1  1
> ```
>
> - Row 0 me koi asli 0 hai? Col 0 me?
> - Pass-2 ki shart yahan sach honi chahiye ya jhooth?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Dono me nahi. zeroRow[0] = -1, zeroCol[0] = -1.
> - Jhooth. (0,0) 1 hi rahega. Apni shart isi 1 pe chala ke dekh.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Set Matrix Zeroes, LC-73):** ek hi pass me nishaan bhi aur 0 bhi
>
> **Raasta:** matrix = [[1, 1, 1], [1, 0, 1], [1, 1, 1]]   (sahi [[1, 0, 1], [0, 0, 0], [1, 0, 1]])
>
> ```
> ek hi pass, 0 milte hi uski row aur col 0 kar di:
> (1,1)  asli 0              ->  row 1 aur col 1 sab 0
> (1,2)  pehle 1 tha, ab 0   ->  row 1 aur col 2 sab 0
> (2,1)  pehle 1 tha, ab 0   ->  row 2 aur col 1 sab 0
> (2,2)  pehle 1 tha, ab 0   ->  row 2 aur col 2 sab 0
> ant me [[1, 0, 0], [0, 0, 0], [0, 0, 0]]      (galat)
> ```
>
> Yaad aaya? Ek hi pass me seedha `matrix[i][j] = 0` kar diya to kya bigadta?
>
> <details><summary>Soch liya? Ab milao (Arpan, 18-Dec sheet revise)</summary>
>
> Usi waqt 0 kar diya to aage ka loop un NAYE 0 ko bhi asli 0 samjhega, wo apni row / col 0 karenge, aur chalte-chalte
> poori matrix 0 ho jaayegi (is test case me sirf (0,0) bach gaya). Isliye pehle sirf YAAD rakho asli 0 kahan the, 0 baad me karo.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Count Servers, LC-1267):** `rowCount[i] >= 1` likha tha.
>
> **Raasta:** sahi jawab 2. Ungli (2,2) wale server pe rakh, uska rowCount[2] = 1.
>
> ```
> 1  1  0
> 0  0  0
> 0  0  1
> ```
>
> - Wo 1 kaun hai, saathi ya khud?
> - `>= 1` se ye server gina gaya ya nahi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Khud hai.
> - Akela bhi gina gaya, 3 aaya. Saathi tab jab ginti `> 1`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Count Servers, LC-1267):** jodi ko ek maan ke gina, 4 ki jagah 3 bola (19-Nov grill).
>
> **Raasta:** (grill me grid alag thi, uska sahi 4.) Wahi galti upar wali grid pe dekh, row 0.
>
> - (0,0) pe ungli: baat kar sakta?
> - (0,1) pe ungli: baat kar sakta?
> - Sawaal server ki ginti maangta ya jodi ki?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan, (0,1) se.
> - Haan, (0,0) se.
> - Server ki. Dono alag-alag gino, row 0 se 2.
>
> </details>

### ▸ SET MATRIX ZEROES (LC-73)

**SAWAAL**

m x n matrix di hai.
Jis cell me 0 hai, uski poori row aur poora column 0 kar do.
Isi matrix me badlaav karna hai (in-place).

**Example 1**
```
Input:  matrix = [[1,1,1],[1,0,1],[1,1,1]]
Output: [[1,0,1],[0,0,0],[1,0,1]]
Kyun:   1 1 1        1 0 1
        1 0 1   ->   0 0 0
        1 1 1        1 0 1
        0 cell (1,1) pe -> row 1 aur col 1 poore 0, baaki same.
```

**Example 2**
```
Input:  matrix = [[0,1,2,0],[3,4,5,2],[1,3,1,5]]
Output: [[0,0,0,0],[0,4,5,0],[0,3,1,0]]
Kyun:   0 do jagah: (0,0) aur (0,3).
        row 0 poori 0, col 0 aur col 3 poore 0. Beech ke 4,5 / 3,1 bache.
```

**Example 3**
```
Input:  matrix = [[1,0]]
Output: [[0,0]]
Kyun:   0 row 0 me hai, aur row 0 hi poori matrix hai -> sab 0.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
>        c0 c1 c2
>  r0  [ 1  1  1 ]
>  r1  [ 1  0  1 ]
>  r2  [ 1  1  1 ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 0 sirf (r1, c1) pe. Row 1 aur col 1 poore 0 -> [[1,0,1],[0,0,0],[1,0,1]]
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> (r0, c0) se (r1, c0) tak   sab 1                 -> kuch nahi
> (r1, c1)   0 mila          -> row 1, col 1 turant 0 kar di
> (r1, c2)   ab yahan 0 dikh raha                  -> ye ASLI 0 hai?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. (r1, c2) ka 0 asli tha ya abhi tune banaya? Iski bhi row / col 0 kar di to (r0, c2) aur (r2, c2) ka kya hua? Jawab se mila?
> 2. To asli 0 kahan-kahan the, wo pehle kahan yaad rakhoge, aur 0 kab bharoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **2 pass:** pass-1 me sirf yaad (`zeroRow[i]`, `zeroCol[j]`), matrix ko haath nahi. Pass-2 me har cell: row ya col marked -> 0.
> - **`||`:** row ya col koi ek bhi marked ho to 0.
> - **map nahi:** sirf "ye row / col marked hai ya nahi" chahiye, do vector kaafi.
> - **Arpan (12-Jun):** "pehle traverse, matrix ki 0 ko yaad rakho, and then phir dobara traverse, jo yaad rakha hai usko 0 kar do."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> ek hi pass me mark bhi aur 0 bhi
>
> pass-2 ki condition galat: poori matrix 0 ho gayi (12-Jun, copy pe (0,0) wale 1 pe condition chala ke khud pakda)
>
> </details>

**CODE**
```cpp
void setZeroes(vector<vector<int>> &matrix) {   // in-place, 2 marker array, O(m+n) space
    int row = matrix.size();
    int col = matrix[0].size();
    vector<int> zeroRow(row, -1);           // -1 = unmarked
    vector<int> zeroCol(col, -1);
    for (int i = 0; i < row; i++)           // ★ pass-1: sirf MARK karo
        for (int j = 0; j < col; j++)
            if (matrix[i][j] == 0) {        // 2 pass: ek hi pass me 0 kiya to naye 0 bhi mark ho jaate
                zeroRow[i] = 0;
                zeroCol[j] = 0;
            }
    for (int i = 0; i < row; i++)           // pass-2: marked ho to 0
        for (int j = 0; j < col; j++)
            if (zeroRow[i] == 0 || zeroCol[j] == 0)   // || : row ya col koi ek bhi marked -> 0
                matrix[i][j] = 0;
}
```

**Milte-julte (mann ho to):** LC-289 Game of Life



<br>

<p align="center">████████████████</p>

<br>

### ▸ COUNT SERVERS THAT COMMUNICATE (LC-1267, JP)

**SAWAAL**

Ek grid di hai jisme 1 = server.
Do server baat kar sakte hain agar wo ek hi row ya ek hi column me hon.
Kitne server kisi doosre server se baat kar sakte hain, wo ginti lautao.

**Example 1**
```
Input:  grid = [[1,1,0,0],[0,0,1,0],[0,0,1,1]]
Output: 5
Kyun:   1 1 0 0
        0 0 1 0
        0 0 1 1
        (0,0)-(0,1) row 0, (1,2)-(2,2) col 2, (2,3)-(2,2) row 2 -> paanchon ka saathi = 5
```

**Example 2**
```
Input:  grid = [[1,1,0],[0,0,0],[0,0,1]]
Output: 2
Kyun:   (0,0)-(0,1) row 0 me saath -> 2.
        (2,2) ki row aur col me koi aur server nahi -> akela, nahi gina.
```

**Example 3**
```
Input:  grid = [[1,0,0],[0,1,0],[0,0,1]]
Output: 0
Kyun:   teeno server alag row aur alag col me. Kisi ka saathi nahi.
```

**Example 4**
```
Input:  grid = [[1,1,1]]
Output: 3
Kyun:   teeno ek hi row me, sab ek-doosre se baat kar sakte.
```

<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

```
       c0 c1 c2 c3
 r0  [ 1  1  0  0 ]    r0 me do server -> dono ka saathi
 r1  [ 0  0  1  0 ]    r1 me akela, par col 2 me neeche (2,2) hai
 r2  [ 0  0  1  1 ]    r2 me do server
jis server ki row aur col dono me koi doosra nahi, sirf wahi ginti se bahar (yahan aisa koi nahi -> 5)
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SET MATRIX ZEROES ka bhai.
- Set zeroes me pass-1 me row / col pe bas nishaan lagaya tha (0 hai ya nahi). Yahan server ka saathi hai ya nahi, wo nishaan se pata chalega ya kuch aur likhna padega?
- copy pe [[1,0],[1,1]] pe sirf nishaan laga ke dekh: (0,0) ke col 0 pe nishaan hai, par us col me (0,0) ke alawa koi aur server hai, ye nishaan ne bataya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (1 = server)
>
> ```
>        c0 c1 c2 c3
>  r0  [ 1  1  0  0 ]
>  r1  [ 0  0  1  0 ]
>  r2  [ 0  0  1  1 ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 5.  (r0, c0) aur (r0, c1) row 0 me saath · (r1, c2) aur (r2, c2) col 2 me saath
>     (r2, c3) row 2 me (r2, c2) ke saath. Akela koi nahi.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> (r0, c0)   row 0 me aur koi?   (r0, c1) haan      -> gina 1
> (r0, c1)   row 0 me aur koi?   (r0, c0) haan      -> gina 2
> (r1, c2)   row 1 me akela. col 2 me aur koi?      -> poora col 2 ghoomna padega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har server pe uski poori row aur poora col ghoomna bhaari hai. Pehle se kya gin ke rakhoge ki seedha bata sako "row 1 me kitne, col 2 me kitne"?
> 2. (r1, c2) ki row 1 ki ginti 1 aayi: wo 1 kaun hai? To "saathi hai" bolne ke liye ginti kitni honi chahiye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **pass-1 ginti:** `rowCount[i]++`, `colCount[j]++` har server pe. Pass-2 me check.
> - **`> 1`:** ginti me server khud bhi hai, isliye 1 = akela.
> - **`||`:** row ya col, koi ek me saathi kaafi.
> - **ginti SERVERS ki:** row 0 ke dono alag-alag gine jaate, jodi ko ek nahi -> 5.
> - **Arpan (28-Aug):** "ek col ya ek row me ek se zyada server hai to answer hua wo... ye easy problem nikla agar aise dikhe." · "sunne me hard tha, lekin waise hard nahi."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `rowCount[i] >= 1` (khud ko gin liya) · ginti aur check ek hi pass me
>
> grill (19-Nov, alag grid: row 0 me 2 server, column 2 me 2, ek kone me akela -> sahi 4): jodi ko ek maan ke gina, isliye 4 ki jagah 3 bola. Ginti har server ki hoti hai, jodi ki nahi.
>
> </details>

> [!IMPORTANT]
> **Aur test examples:** [[1,0],[1,1]] -> 3  ·  [[1,0],[0,1]] -> 0

<details><summary>SAAR: DRY-RUN [[1,0],[1,1]] (dry run ke baad khol)</summary>

```
DRY-RUN [[1,0],[1,1]]:
    pass-1:  rowCount=[1,2]  colCount=[2,1]
    (0,0): row0=1, col0=2>1 -> YES
    (1,0): row1=2>1          -> YES
    (1,1): row1=2>1          -> YES     => 3
```

</details>

**CODE**
```cpp
int countServers(vector<vector<int>> &grid) {   // set zeroes ki 2 marker trick, MARK ki jagah COUNT
    int m = grid.size();
    int n = grid[0].size();
    vector<int> rowCount(m, 0);             // 0 se: abhi kisi row / col me koi server gina nahi
    vector<int> colCount(n, 0);
    for (int i = 0; i < m; i++)             // pass-1: poori ginti, tabhi pass-2 me pata akela ya nahi
        for (int j = 0; j < n; j++)
            if (grid[i][j] == 1) {
                rowCount[i]++;
                colCount[j]++;
            }
    int count = 0;
    for (int i = 0; i < m; i++)             // pass-2: check
        for (int j = 0; j < n; j++)
            if (grid[i][j] == 1 && (rowCount[i] > 1 || colCount[j] > 1))   // ★ >1 : khud ke alawa koi aur
                count++;                    // || : row ya col koi ek kaafi
    return count;                           // O(m*n)
}
```

**Milte-julte (mann ho to):** LC-1582 Special Positions in a Binary Matrix



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: ROW / COL KE DO ARRAY (2 pass)  ────────────</b></p>

<br>
<br>
<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): top / bottom / left / right ki chaar deewar, har round andar khisko ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: chaar deewar.**
> Khaas lines:
> ```
> Spiral Matrix (LC-54)
> int top = 0, bottom = row - 1, left = 0, right = col - 1;
> while (top <= bottom && left <= right) {
>
>     for (int i = left; i <= right; i++)            1. top row: left -> right
>         ans.push_back(matrix[top][i]);
>     top++;
>
>     for (int i = top; i <= bottom; i++)            2. right col: top -> bottom
>         ans.push_back(matrix[i][right]);
>     right--;
>
>     if (top <= bottom)                             GUARD
>         for (int i = right; i >= left; i--)        3. bottom row: right -> left
>             ans.push_back(matrix[bottom][i]);
>     bottom--;                                      (if ke BAHAR)
>
>     if (left <= right)                             GUARD
>         for (int i = bottom; i >= top; i--)        4. left col: bottom -> top
>             ans.push_back(matrix[i][left]);
>     left++;                                        (if ke BAHAR)
> }
> return ans;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Spiral Matrix, LC-54):** loop ek hi baar chalaya, ek gola (8-Jul).
>
> **Raasta:** ek gole me 1 2 3 6 9 8 7 4 chhapa. Ungli beech ke 5 pe rakh.
>
> ```
> 1  2  3
> 4  5  6
> 7  8  9
> ```
>
> - Ab top, bottom, left, right kitne-kitne hain?
> - while ki shart sach hai ya jhooth?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Chaaron 1.
> - 1 <= 1 sach. while ek baar aur chalega, 5 aa jaayega. Har gole pe ek chakkar.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Spiral Matrix, LC-54):** 3 aur 4 wala loop bina guard
>
> **Guard kyun?**
>
> **Raasta 1:** matrix = [[1, 2, 3]]  (ek hi row), sahi output [1, 2, 3]
>
> ```
> shuru:          top = 0, bottom = 0, left = 0, right = 2
>
> 1. top row      1 2 3
>                 top = 1
>
> 2. right col    i = 1 se 0 tak, kuch nahi
>                 right = 1
>
> 3. bottom row   top <= bottom ?   1 <= 0  NAHI  ->  skip
>                 (guard na hota: row 0 ulti dobara, 2 1 aur chhapte: [1, 2, 3, 2, 1], galat)
>                 bottom = -1
>
> 4. left col     left <= right ?   0 <= 1  haan
>                 par i = -1 se 1 tak ulta, kuch nahi
>                 left = 1
>
> while           top <= bottom ?   1 <= -1  nahi  ->  khatam
> output          [1, 2, 3]
> ```
>
> **Raasta 2:** ab tu copy pe: [[1], [2], [3]]  (ek hi col).
>
> - 4 wala guard na ho to kaunsa number dobara aata?
>
> <details><summary>Chala liya? Ab milao</summary>
>
> - 2 dobara: guard ke bina output [1, 2, 3, 2].
> - Guard ke saath [1, 2, 3].
>
> (Tera 8-Jul wala fisla: 3x4 `m2` pe 6 dobara chhapa tha, wo 3 WALE guard ke bina aata hai: beech ki row 6 7 seedhi bhi chhapi, ulti bhi.)
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: 3 x 3 matrix</b> (chaar deewar kahan khadi)</summary>
>
> ```
> ( .  = chhap chuka )
>
> KADAM 1    top row: left se right
>              1     2     3     <- top = 0
>              4     5     6
>              7     8     9     <- bottom = 2
>              ^           ^
>             left       right
>             (left = 0, right = 2)
>            chhapa:   1 2 3
>            top++      top 0 se 1 pe gaya, baaki teen KHADE
>
> KADAM 2    right col: top se bottom
>              .     .     .
>              4     5     6     <- top = 1
>              7     8     9     <- bottom = 2
>              ^           ^
>             left       right
>             (left = 0, right = 2)
>            chhapa:   6 9
>            right--      right 2 se 1 pe gaya, baaki teen KHADE
>
> KADAM 3    GUARD top <= bottom ?  1 <= 2 haan.  bottom row: right se left
>              .     .     .
>              4     5     .     <- top = 1
>              7     8     .     <- bottom = 2
>              ^     ^
>             left right
>             (left = 0, right = 1)
>            chhapa:   8 7
>            bottom--      bottom 2 se 1 pe gaya, baaki teen KHADE
>
> KADAM 4    GUARD left <= right ?  0 <= 1 haan.  left col: bottom se top
>              .     .     .
>              4     5     .     <- top = 1, bottom = 1
>              .     .     .
>              ^     ^
>             left right
>             (left = 0, right = 1)
>            chhapa:   4
>            left++      left 0 se 1 pe gaya, baaki teen KHADE
>
> KADAM 5    while ?  top 1 <= bottom 1, left 1 <= right 1.  haan, doosra gola
>              .     .     .
>              .     5     .     <- top = 1, bottom = 1
>              .     .     .
>                    ^
>                left = 1
>               right = 1
>            top row chhapa:   5
>            top++      top 1 se 2 pe gaya, baaki teen KHADE
>
> KADAM 6    doosre gole ka baaki hissa   (top = 2, bottom = 1, left = 1, right = 1)
>            right col      i = 2 se 1 tak, kuch nahi       right = 0
>            bottom row     2 <= 1 ?  nahi, GUARD ne roka   bottom = 0
>            left col       1 <= 0 ?  nahi, GUARD ne roka   left = 2
>            while          2 <= 0 ?  nahi, khatam
>
> ans = [1, 2, 3, 6, 9, 8, 7, 4, 5]
> ```
>
> </details>

### ▸ SPIRAL MATRIX (LC-54)

**SAWAAL**

m x n matrix di hai.
Uske saare numbers spiral order me (bahar se andar ki taraf, ghadi ki sui ki disha me) ek list me lautao.

**Example 1**
```
Input:  matrix = [[1,2,3],[4,5,6],[7,8,9]]
Output: [1,2,3,6,9,8,7,4,5]
Kyun:   1 2 3
        4 5 6
        7 8 9
        upar 1,2,3 -> right col 6,9 -> neeche ulta 8,7 -> left col upar 4 -> beech 5
```

**Example 2**
```
Input:  matrix = [[1,2,3,4],[5,6,7,8],[9,10,11,12]]
Output: [1,2,3,4,8,12,11,10,9,5,6,7]
Kyun:   1   2   3   4
        5   6   7   8
        9  10  11  12
        upar 1,2,3,4 -> right col 8,12 -> neeche ulta 11,10,9 -> left col upar 5 -> beech 6,7
```

**Example 3**
```
Input:  matrix = [[1,2],[3,4]]
Output: [1,2,4,3]
Kyun:   upar 1,2 -> right col 4 -> neeche ulta 3. Beech me kuch nahi bacha.
```

<details><summary>Tasveer (e.g. ki) (dry run ke baad khol)</summary>

```
1 -> 2 -> 3
          |
4 -> 5    6
^         |
7 <- 8 <- 9
bahar ka gola pehle (1 2 3 6 9 8 7 4), phir andar ka (5)
```

</details>

**SAAR**

```
PATTERN — har chakkar ke 4 kadam:
   TOP row     left -> right    phir top++
   RIGHT col   top -> bottom    phir right--
   BOTTOM row  right -> left    phir bottom--   (if top <= bottom)
   LEFT col    bottom -> top    phir left++     (if left <= right)
```

<details><summary>misaal: ek row · ek col (dry run ke baad khol)</summary>

```
   [[1,2,3]]  ek row
      top row:  1 2 3   ->  top++  ->  top=1, bottom=0
      right col: (i=1..0) kuch nahi  ->  right--  ->  right=1
      bottom row?  top <= bottom ?  1 <= 0  NO  -> skip   (warna 2 1 dobara)

   [[1],[2],[3]]  ek col
      top row: 1  ->  top++  ->  top=1
      right col: 2 3  ->  right--  ->  left=0, right=-1
      bottom row: guard paas, par (i=-1..0) kuch nahi  ->  bottom=1
      left col?    left <= right ?  0 <= -1 NO  -> skip   (warna 2 dobara)
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
>        c0 c1 c2
>  r0  [ 1  2  3 ]
>  r1  [ 4  5  6 ]
>  r2  [ 7  8  9 ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [1, 2, 3, 6, 9, 8, 7, 4, 5]   bahar ka gola pehle, beech ka 5 aakhir me
> ```
>
> **▸ CODE KI TARAH CHAL** (chaar deewar: top, right, bottom, left)
>
> ```
> top row 0      1 2 3     -> top = 1
> right col 2    6 9       -> right = 1
> bottom row 2   8 7       -> bottom = 1
> left col 0     4         -> left = 1          5 abhi bacha
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Chaar loop ek baar chale, 5 reh gaya. 5 kaise aayega: chaaron loop dobara chalane padenge? Kab tak (top, bottom, left, right kya bolte hain)?
> 2. Doosre chakkar me top = bottom = left = right = 1. 5 chhapa, top = 2 hua. Ab kaunsi do deewar cross ho gayi jo bolti hain "ruk jaao"?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`while (top <= bottom && left <= right)`:** loop ek baar nahi, har gole pe ek baar. 3x3 = 2 gole.
> - **har deewar chhaapo, turant andar khisko:** `top++`, `right--`, `bottom--`, `left++`.
> - **3rd / 4th loop pe guard:** `if (top <= bottom)`, `if (left <= right)`. 3x3 pe bina guard bhi chal jaata, tera 3x4 (`m2`) pe bina guard 6 dobara chhapa tha (8-Jul).
> - **Arpan (12-Jun):** "top chala le upar wali row ke liye, phir last column, last row and first col, aise ghumate."
> - **Arpan (8-Jul):** "ye loop do baar chala, maine ek baar dry run karke chala gaya likhne... easy tha, bus haath se dry run karna tha." · "10 page kharab kiye is question ke liye, tab pata chala."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> 3rd / 4th loop bina guard
>
> function ko void samjha, `return ans;` nahi -> crash (12-Jun) · sirf top row `1 2 3` aayi, baaki loop chale hi nahi (12-Jun) · 4 loop bina while, index range galat: `1 2 4 2`, aur beech ka 5 chhoot raha tha (12-Jun) · dimaag me loop ek hi baar chalaya (ek gola), `m2` 3x4 pe guard bina 6 dobara (8-Jul)
>
> </details>

**CODE**
```cpp
vector<int> spiralOrder(vector<vector<int>> &matrix) {
    int row = matrix.size();
    int col = matrix[0].size();
    int top = 0, bottom = row - 1, left = 0, right = col - 1;   // -1 : inclusive, isliye loop <=
    vector<int> ans;
    while (top <= bottom && left <= right) {   // <= : ek akeli row / col bachi ho tab bhi chhaapni hai
        for (int i = left; i <= right; i++)
            ans.push_back(matrix[top][i]);  // top row L->R : [top][i]
        top++;                              // turant: right col wala loop ye corner dobara na le
        for (int i = top; i <= bottom; i++)
            ans.push_back(matrix[i][right]);   // right col T->B : [i][right]
        right--;                            // turant: bottom row wala loop ye corner dobara na le
        if (top <= bottom)                  // ★ GUARD: bottom row bachi? (ek hi row -> ulti dobara)
            for (int i = right; i >= left; i--)
                ans.push_back(matrix[bottom][i]);   // bottom row R->L : [bottom][i]
        bottom--;
        if (left <= right)                  // ★ GUARD: left col bachi? (ek hi col -> dobara)
            for (int i = bottom; i >= top; i--)
                ans.push_back(matrix[i][left]);     // left col B->T : [i][left]
        left++;
    }
    return ans;
}
// guard sirf 3rd / 4th loop pe: 1st / 2nd ko while(top<=bottom && left<=right) bacha leta
```

**Milte-julte (mann ho to):** LC-59 Spiral Matrix II · LC-885 Spiral Matrix III



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): ans[i][j] = matrix[j][i], naya col x row ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: transpose.**
> Khaas lines:
> ```
> Transpose Matrix (LC-867)
> vector<vector<int>> ans(col, vector<int>(row, -1));     (naya: col x row, ulta)
> for (int i = 0; i < col; i++)                           (i = ans ki row)
>     for (int j = 0; j < row; j++)                       (j = ans ka col)
>         ans[i][j] = matrix[j][i];
> return ans;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Transpose Matrix, LC-867):** `ans` ka size row x col rakha tha.
>
> **Raasta:** matrix = [[1, 2, 3], [4, 5, 6]]. Ungli 3 pe, wo (0,2) pe hai. Naye me (2,0) pe jaayega.
>
> - Naye me kam se kam kitni row chahiye?
> - Galat wale `row x col` me kitni row thi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 row (0, 1, 2).
> - Sirf 2. Purana 2 x 3 tha, naya 3 x 2 = col x row.
>
> </details>
>
> **JAAL (Transpose Matrix): loop kahan tak?**
>
> **Raasta:** matrix = [[1, 2, 3], [4, 5, 6]]   (row = 2, col = 3, ans = 3 x 2)
>
> ```
> matrix wali range se chala (i < row, j < col):
> i = 0, j = 0    ans[0][0] = matrix[0][0] = 1
> i = 0, j = 1    ans[0][1] = matrix[1][0] = 4
> i = 0, j = 2    ans[0][2] = matrix[2][0]      dono array ke BAHAR
> ```
>
> - ans ki ek row me kitne khaane hain? j galat wale me kahan tak gaya?
> - Loop ANS ke khaane bhar raha hai. To i kahan tak, j kahan tak?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 khaane (0, 1). j 2 tak chala gaya. matrix me bhi row 2 hai hi nahi.
> - ans 3 x 2 hai: `i < col`, `j < row`.
>
> </details>

### ▸ TRANSPOSE MATRIX (LC-867)

**SAWAAL**

m x n matrix di hai.
Uska transpose lautao, matlab row ko column bana do: matrix[i][j] naye matrix me res[j][i] pe jaayega (naya size n x m).

**Example 1**
```
Input:  matrix = [[1,2,3],[4,5,6]]
Output: [[1,4],[2,5],[3,6]]
Kyun:   1 2 3          1 4
        4 5 6    ->    2 5
                       3 6
        pehli row 1,2,3 ban gayi pehla col; 2x3 se 3x2.
```

**Example 2**
```
Input:  matrix = [[1,2,3],[4,5,6],[7,8,9]]
Output: [[1,4,7],[2,5,8],[3,6,9]]
Kyun:   har row ek col ban gayi: 1,2,3 pehla col, 4,5,6 doosra, 7,8,9 teesra.
        3x3 ka size 3x3 hi rehta.
```

**Example 3**
```
Input:  matrix = [[5]]
Output: [[5]]
Kyun:   ek hi cell (0,0), ulta karne pe bhi (0,0).
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (2 row, 3 column)
>
> ```
>        c0 c1 c2
>  r0  [ 1  2  3 ]
>  r1  [ 4  5  6 ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [[1, 4], [2, 5], [3, 6]]   pehli row bani pehla col; 3 row, 2 column
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> (r0, c0) = 1    naye me (0, 0)
> (r0, c1) = 2    naye me (1, 0)
> (r0, c2) = 3    naye me (2, 0)    -> naye me row 2 hai? naya kis size ka banega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. (r1, c0) = 4 naye me kahan gaya? Ye aur upar ke teen, chaaron mila ke bata: purana (i, j) naye me kahan jaata?
> 2. Naya matrix purane jitna (2 row x 3 col) banaya to 3 kahan rakhoge? Naya kitni row, kitne col ka, aur loop kiske size pe chalaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **(i, j) -> (j, i):** loop naye ke size pe, `ans[i][j] = matrix[j][i]`.
> - **naya size `col x row`:** purane jitna banaya to non-square pe bahar (row 2 hai hi nahi).
> - **Arpan (8-Jul), copy pe index se pattern khud nikla:** "0,0 -> 0,0 · 0,1 -> 1,0 · 1,0 -> 0,1 · 0,2 -> 2,0" = (i, j) naye me (j, i).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `ans` ka size `row x col` (non-square pe bahar)
>
> </details>

**CODE**
```cpp
vector<vector<int>> transpose(vector<vector<int>> &matrix) {
    int row = matrix.size();
    int col = matrix[0].size();
    vector<vector<int>> ans(col, vector<int>(row, -1));   // ★ naya col x row size (non-square bhi)
    for (int i = 0; i < col; i++)           // outer i < col
        for (int j = 0; j < row; j++)       // inner j < row
            ans[i][j] = matrix[j][i];
    return ans;
}
```

**Milte-julte (mann ho to):** LC-566 Reshape the Matrix



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): 90 clockwise = transpose (usi matrix me) + har row ulti ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski trick: ghumana mat socho. Pehle TRANSPOSE, phir har ROW ULTI.**
> ```
> Rotate Image (LC-48)
>
> 1 2 3       transpose       1 4 7       har row ulti       7 4 1
> 4 5 6       --------->      2 5 8       ------------>      8 5 2
> 7 8 9                       3 6 9                          9 6 3
>
> for (int i = 0; i < n; i++)
>     for (int j = i; j < n; j++)          (j = i se, 0 se nahi)
>         swap(matrix[i][j], matrix[j][i]);
>
> transpose POORA hone ke baad:
> for (int i = 0; i < n; i++)
>     reverse(matrix[i].begin(), matrix[i].end());
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Rotate Image, LC-48):** swap ki jagah `matrix[i][j] = matrix[j][i]` likha tha (12-Jun).
>
> **Raasta:** matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]. Ungli 2 aur 4 ki jodi pe. (0,1) me 4 likh diya.
>
> - Ab (1,0) me 2 chahiye. Wo 2 kahin bacha hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, 4 ne use mita diya.
> - Ek hi matrix me dono ko saath badalna hai, isliye `swap`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Rotate Image, LC-48) JAAL: j = 0 se chalaya.**
>
> **Raasta:** matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]
>
> ```
> sirf 2 aur 4 ki jodi dekh:
> i = 0, j = 1    (0,1) aur (1,0) swap         ->  2 ki jagah 4, 4 ki jagah 2
> i = 1, j = 0    (1,0) aur (0,1) phir swap    ->  2 aur 4 wapas apni jagah
> 3 aur 7, 6 aur 8 ke saath bhi yahi           ->  matrix jaisi thi waisi hi   (galat)
> ```
>
> - 2 aur 4 ki jodi kitni baar swap hui? Kitni baar honi chahiye thi?
> - `j = i` se chala to i = 1 wali row me (1,0) dobara aayega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 baar hui, 1 baar honi chahiye thi.
> - Nahi, j 1 se shuru hoga. i se pehle wali jodiyan upar ki row me swap ho chuki.
>
> </details>

### ▸ ROTATE IMAGE (LC-48)

**SAWAAL**

n x n matrix di hai. Use 90 degree CLOCKWISE (ghadi ki sui ki disha) ghuma do.
Wahi matrix badlo (in-place), doosri matrix bana ke copy NAHI karna. Kuch lautana nahi.

**Example 1**
```
Input:  matrix = [[1,2,3],[4,5,6],[7,8,9]]
Output: [[7,4,1],[8,5,2],[9,6,3]]
Kyun:   1 2 3          7 4 1
        4 5 6    ->    8 5 2
        7 8 9          9 6 3
        pehla column neeche se upar (7,4,1) ban gaya pehli row.
```

**Example 2**
```
Input:  matrix = [[5,1,9,11],[2,4,8,10],[13,3,6,7],[15,14,12,16]]
Output: [[15,13,2,5],[14,3,4,1],[12,6,8,9],[16,7,10,11]]
Kyun:   pehla column neeche se upar 15,13,2,5 = pehli row. Baaki column bhi aise hi.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar TRANSPOSE ka bhai.
- Transpose me naya matrix banaya tha. Yahan naya banana mana hai, aur matrix square hai. Usi matrix me (i, j) aur (j, i) kaise badloge?
- Transpose ke baad copy pe dekh: jawab se kya farak bacha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
>          j = 0   j = 1   j = 2
> i = 0      1       2       3
> i = 1      4       5       6
> i = 2      7       8       9
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 7 4 1
> 8 5 2
> 9 6 3
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> kadam 1, transpose (usi matrix me):  (i, j) <-> (j, i)
>     i = 0:  j = 0  (0,0) apne se hi          1 waisa
>             j = 1  (0,1) <-> (1,0)           2 aur 4 badle
>             j = 2  (0,2) <-> (2,0)           3 aur 7 badle
>     i = 1:  j = 1 se shuru ...
>
>     ab:     1 4 7
>             2 5 8
>             3 6 9
>
> kadam 2:  har row ulti  ->  ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. i = 1 pe j ko 0 se chalaya to (1,0) <-> (0,1) phir se hoga. 2 aur 4 kahan pahunchenge?
> 2. Kadam 2 ke baad matrix kya bani? Aankh wale jawab se milao.
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **j = i se:** 0 se chalaya to har jodi DO baar swap hogi, matrix wapas waisi hi ban jaayegi (transpose hi nahi hoga).
> - **kadam 2:** `1 4 7` ulti = `7 4 1`, `2 5 8` -> `8 5 2`, `3 6 9` -> `9 6 3` = jawab.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> - 12-Jun: transpose me matrix[i][j] = matrix[j][i] (copy) likha, swap nahi. [[1,2,3],[4,5,6],[7,8,9]] pe values overwrite hui (7 4 1 / 8 5 4 / 9 8 7), aur laga doosri matrix chahiye. Nahi: swap(matrix[i][j], matrix[j][i]), same matrix me.
> - 12-Jun: swap ke baad j galat jagah se shuru kiya, 2 aur 4 do baar swap hue (7 2 1 / 8 5 4 / 9 6 3). j = i se.
>
> </details>

**CODE**
```cpp
void rotate(vector<vector<int>> &matrix)
{
    int n = matrix.size();
    for (int i = 0; i < n; i++)
    {
        // j = i se chalega, 0 se nahi: warna jo jodi pehle swap ho chuki, wo dobara swap ho jaayegi
        // aur matrix wapas waisi hi ban jaayegi (transpose hi nahi hoga)
        for (int j = i; j < n; j++)
        {
            swap(matrix[i][j], matrix[j][i]);
        }
    }

    for (int i = 0; i < n; i++)
    {
        reverse(matrix[i].begin(), matrix[i].end());
    }
}
```

**Milte-julte (mann ho to):** LC-1886 Determine Whether Matrix Can Be Obtained By Rotation


