## PATTERN 5 — MATRIX


> [!IMPORTANT]
> **BROAD IDEA:** 2D grid pe index-navigation (boundary/direction careful; copy-pen pe grid banao).
>
> **KAB:** 2D matrix pe index ka khel: spiral, transpose, set zeroes, row / col ginti

### Kab NAHI

**★ YAHAN NAHI MILENGI** (grid dikhti hai, par technique alag hai):

- number of islands · rotting oranges · max area of island  ->  **PATTERN 13 (GRAPHS)**
  - grid hai, par kaam BFS/DFS ka hai — visit + mark + neighbors
- search 2D matrix  ->  **PATTERN 7 (BINARY SEARCH)**
  - naam me matrix hai, par rows sorted hain -> ek lambi sorted array maan lo

---

── (STANDALONE — har ek apni index-navigation) ──



████████████████████████████████

### ▸ SET MATRIX ZEROES (LC-73)

**SAWAAL** m x n matrix di hai. Jis cell me 0 hai, uski poori row aur poora column 0 kar do. Isi matrix me badlaav karna hai (in-place).

- **e.g.** `[[1,1,1],[1,0,1],[1,1,1]] -> [[1,0,1],[0,0,0],[1,0,1]]`
- **kyun:** 0 cell (1,1) pe -> row 1 aur col 1 poore 0, baaki same
- **aur e.g.** `[[0,1,2,0],[3,4,5,2],[1,3,1,5]] -> [[0,0,0,0],[0,4,5,0],[0,3,1,0]]` · `[[1,0]] -> [[0,0]]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye matrix bana (3 row, 4 column):
>
> ```
>        c0 c1 c2 c3
>  r0  [ 0  1  2  0 ]
>  r1  [ 3  4  5  2 ]
>  r2  [ 1  3  1  5 ]
> ```
>
> **1. Pehle sawaal dekh, kya maang raha hai:** jis cell me 0 hai, uski POORI row aur POORA column 0 kar do. Naya matrix nahi, isi me.
> e.g. `[[1, 0], [1, 1]]`: 0 (r0, c1) pe -> row 0 aur col 1 zero -> `[[0, 0], [1, 0]]`.
>
> **2. Do nishaan ki list: zeroRow (har row ke liye), zeroCol (har col ke liye). Shuru me koi nishaan nahi.** Ab poori matrix pe loop chala. Har cell pe:
> - 0 hai? -> uski row aur uske col pe nishaan
> - un row / col ke khaane 0 kab karne, abhi ya baad me, wo step 3
>
> Har 0 ki ek line bhar:
>
> ```
> (r, c) jahan 0 | zeroRow | zeroCol
> ---------------+---------+--------
>                |         |
>                |         |
> ```
>
> **3.** (r0, c0) pe pehla 0 mila: wahin turant row 0 aur col 0 ke saare khaane 0 kar diye. Ab (r0, c1) pe pahuncha to kya mila? Wo asli 0 tha? Aise hi chalta raha to ant me matrix kitni 0 bani? To 0 kab bharna chahiye?
>
> **4.** Ant me grid likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* ek hi pass me mark bhi aur 0 bhi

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



████████████████████████████████

### ▸ COUNT SERVERS THAT COMMUNICATE (LC-1267, JP)

**SAWAAL** Ek grid di hai jisme 1 = server. Do server baat kar sakte hain agar wo ek hi row ya ek hi column me hon. Kitne server kisi doosre server se baat kar sakte hain, wo ginti lautao.

- **e.g.** `[[1,1,0,0],[0,0,1,0],[0,0,1,1]] -> 5`
- **kyun:** (0,0)-(0,1) row 0, (1,2)-(2,2) col 2, (2,3)-(2,2) row 2 -> paanchon ka saathi = 5
- **aur e.g.** `[[1,1,0],[0,0,0],[0,0,1]] -> 2` · `[[1,0,0],[0,1,0],[0,0,1]] -> 0` · `[[1,1,1]] -> 3`

```
       c0 c1 c2 c3
 r0  [ 1  1  0  0 ]    r0 me do server -> dono ka saathi
 r1  [ 0  0  1  0 ]    r1 me akela, par col 2 me neeche (2,2) hai
 r2  [ 0  0  1  1 ]    r2 me do server
jis server ki row aur col dono me koi doosra nahi, sirf wahi ginti se bahar (yahan aisa koi nahi -> 5)
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SET MATRIX ZEROES ka bhai.
- Set zeroes me pass-1 me row / col pe bas nishaan lagaya tha (0 hai ya nahi). Yahan server ka saathi hai ya nahi, wo nishaan se pata chalega ya kuch aur likhna padega?
- copy pe [[1,0],[1,1]] pe sirf nishaan laga ke dekh: (0,0) ke col 0 pe nishaan hai, par us col me (0,0) ke alawa koi aur server hai, ye nishaan ne bataya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye grid bana (1 = server):
>
> ```
>        c0 c1 c2
>  r0  [ 1  1  0 ]
>  r1  [ 0  0  0 ]
>  r2  [ 0  0  1 ]
> ```
>
> **1. Pehle sawaal dekh, kya maang raha hai:** do server baat kar sakte jab ek hi row ya ek hi col me hon. Kitne server kisi DOOSRE server se baat kar sakte?
> e.g. (r0, c0): row 0 me (r0, c1) bhi server -> baat karta, gina. (r2, c2): row 2 me akela, col 2 me bhi akela -> nahi gina.
>
> **2. Upar SET ZEROES jaisa row / col ka hisaab, par nishaan ki jagah GINTI: rowCount (har row me kitne server), colCount (har col me). Shuru me sab 0.** Ab grid pe loop chala. Har cell pe:
> - server (1) hai? -> uski row ki ginti +1, col ki ginti +1
> - is server ki row ya col me koi AUR server? -> count +1
> - ginti aur ye jaanch ek saath ya alag, wo step 3
>
> Har server ki ek line bhar:
>
> ```
> (r, c) server | rowCount[r] | colCount[c] | koi aur? | count
> --------------+-------------+-------------+----------+------
>               |             |             |          |
>               |             |             |          |
> ```
>
> **3.** (r0, c0) wali line pe ruk: ginti ke saath-saath turant jaancha. Us waqt rowCount[0] kitna tha? (r0, c1) gina ja chuka tha? (r0, c0) gina gaya, jabki iska saathi hai?
>
> **4.** (r2, c2) wali line pe: "koi aur" ki jagah "koi bhi" (`>= 1`) jaancha to ye server gina gaya? Iska saathi hai?
>
> **5.** count likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `rowCount[i] >= 1` (khud ko gin liya) · ginti aur check ek hi pass me

> [!IMPORTANT]
> [[1,0],[1,1]] -> 3  ·  [[1,0],[0,1]] -> 0

**SAAR**
```
DRY-RUN [[1,0],[1,1]]:
    pass-1:  rowCount=[1,2]  colCount=[2,1]
    (0,0): row0=1, col0=2>1 -> YES
    (1,0): row1=2>1          -> YES
    (1,1): row1=2>1          -> YES     => 3
```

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



████████████████████████████████

### ▸ SPIRAL MATRIX (LC-54)

**SAWAAL** m x n matrix di hai. Uske saare numbers spiral kram me (bahar se andar ki taraf, ghadi ki sui ki disha me) ek list me lautao.

- **e.g.** `[[1,2,3],[4,5,6],[7,8,9]] -> [1,2,3,6,9,8,7,4,5]`
- **kyun:** upar 1,2,3 -> right col 6,9 -> neeche ulta 8,7 -> left col upar 4 -> beech 5
- **aur e.g.** `[[1,2,3,4],[5,6,7,8],[9,10,11,12]] -> [1,2,3,4,8,12,11,10,9,5,6,7]` · `[[1,2],[3,4]] -> [1,2,4,3]`

```
1 -> 2 -> 3
          |
4 -> 5    6
^         |
7 <- 8 <- 9
bahar ka gola pehle (1 2 3 6 9 8 7 4), phir andar ka (5)
```

**SAAR**
```
PATTERN — har chakkar ke 4 kadam:
   TOP row     left -> right    phir top++
   RIGHT col   top -> bottom    phir right--
   BOTTOM row  right -> left    phir bottom--   (if top <= bottom)
   LEFT col    bottom -> top    phir left++     (if left <= right)
```

### misaal: ek row · ek col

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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye matrix bana (3 row, 4 column):
>
> ```
>  [  1   2   3   4 ]
>  [  5   6   7   8 ]
>  [  9  10  11  12 ]
> ```
>
> **1. Pehle sawaal dekh, kya maang raha hai:** saare number SPIRAL kram me: bahar ka gola pehle (ghadi ki sui ki disha), phir andar ka.
> e.g. `[[1, 2], [3, 4]]`: upar 1, 2 -> right col neeche 4 -> neeche ulta 3 -> `[1, 2, 4, 3]`.
>
> **2. Chaar deewar: top = 0, bottom = aakhri row, left = 0, right = aakhri col.** Ab chakkar chala, jab tak top <= bottom aur left <= right. Har chakkar ke 4 kadam:
> - top row: left se right, phir top++
> - right col: top se bottom, phir right--
> - bottom row: right se left, phir bottom--
> - left col: bottom se top, phir left++
>
> Har kadam ki ek line bhar:
>
> ```
> kadam | top | bottom | left | right | ans me jude
> ------+-----+--------+------+-------+------------
>       |     |        |      |       |
>       |     |        |      |       |
> ```
>
> **3.** Doosre chakkar me bottom row wale kadam se pehle ruk: top aur bottom kitne? Neeche wali row bachi bhi hai? Bina jaanche chala diya to kaunsa number dobara chhapa?
>
> **4.** `[[1], [2], [3]]` (ek column) pe chala: left col wale kadam pe left aur right kitne? Bina jaanche chalaya to kya dobara aaya?
>
> **5.** ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* 3rd / 4th loop bina guard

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



████████████████████████████████

### ▸ TRANSPOSE MATRIX (LC-867)

**SAWAAL** m x n matrix di hai. Uska transpose lautao, matlab row ko column bana do: matrix[i][j] naye matrix me res[j][i] pe jaayega (naya size n x m).

- **e.g.** `[[1,2,3],[4,5,6]] -> [[1,4],[2,5],[3,6]]`
- **kyun:** pehli row 1,2,3 ban gayi pehla col; 2x3 se 3x2
- **aur e.g.** `[[1,2,3],[4,5,6],[7,8,9]] -> [[1,4,7],[2,5,8],[3,6,9]]` · `[[5]] -> [[5]]`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye matrix bana (2 row, 3 column):
>
> ```
>  [ 1  2  3 ]
>  [ 4  5  6 ]
> ```
>
> **1. Pehle sawaal dekh, kya maang raha hai:** TRANSPOSE = row ko column bana do: pehli row naye ka pehla column. matrix[i][j] naye me [j][i] pe jaata.
> e.g. `[[1, 2]]` (1 row, 2 col) -> `[[1], [2]]` (2 row, 1 col).
>
> **2. Naya ans bana (kitni row, kitne col, wo step 3), phir do loop se har khaana bhar.** Ab loop chala. Har (i, j) pe:
> - matrix[j][i] padh
> - ans[i][j] me likh
>
> Har khaane ki ek line bhar:
>
> ```
> i | j | matrix[j][i] | ans[i][j]
> --+---+--------------+----------
>   |   |              |
>   |   |              |
> ```
>
> **3.** ans ko matrix jitna hi (2 row x 3 col) bana diya: 3 (matrix[0][2]) ko ans[2][0] me jaana hai. ans me row 2 hai? To ans kitni row, kitne col ka?
>
> **4.** ans likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `ans` ka size `row x col` (non-square pe bahar)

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

**Milte-julte (mann ho to):** LC-48 Rotate Image · LC-566 Reshape the Matrix


