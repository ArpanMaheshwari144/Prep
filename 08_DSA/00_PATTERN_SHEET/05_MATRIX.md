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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> zeroCol:        [ ]  [ ]
>                  c0   c1
> zeroRow r0 [ ] [ 1    0 ]
>         r1 [ ] [ 1    1 ]
> ```
>
> 1. pehle copy pe ye grid bana (matrix = [[1,0],[1,1]]), row ke aage zeroRow, col ke upar zeroCol ke khaali dabbe.
> 2. pass-1: har cell dekh, 0 mila to us row aur col pe tick. grid me abhi kuch mat badal: badal dete to kya hota?
> 3. pass-2: har cell pe zeroRow aur zeroCol dekh. 0 karne ke liye dono tick chahiye ya ek kaafi?
> 4. naya grid likh, e.g. se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: ek hi pass me mark bhi aur 0 bhi
>   **Copy pe:** [[0,1],[1,1]] pe ek hi chakkar me tick bhi lagao aur turant row / col 0 bhi karo, aage chalte raho. (1,0) jo abhi 0 bana, us pe bhi tick lagi? aakhir me (1,1) kya bana, uski row / col me asli 0 tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - ek hi pass me mark bhi aur 0 bhi  ->  **Sahi:** pass-1 sirf mark, pass-2 me 0  **Kyun:** naye bane 0 bhi mark ho jaate, matrix faltu 0 se bhar jaati.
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
                                            //   e.g. [[0,1,1],[1,1,1]]  (sahi jawab [[0,0,0],[0,1,1]]):
                                            //     pass-1: sirf (0,0) pe 0 -> zeroRow[0] = 0, zeroCol[0] = 0
                                            //     pass-2: row 0 poori 0, col 0 poora 0 -> [[0,0,0],[0,1,1]]
                                            //     ek hi pass me turant 0: (0,0) pe row 0 = [0,0,0] ban gayi
                                            //     aage (0,1) pe ye NAYA 0 mila -> col 1 bhi 0 · (0,2) -> col 2 bhi 0
                                            //     -> [[0,0,0],[0,0,0]] (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> colCount:         [ ]  [ ]
>                    c0   c1
> rowCount r0 [ ]  [ 1    0 ]
>          r1 [ ]  [ 1    1 ]
> ```
>
> 1. pehle copy pe ye grid bana (grid = [[1,0],[1,1]]). rowCount, colCount ke dabbe: shuru me kya?
> 2. pass-1: har server pe uski row aur col ki ginti badha. poori ginti pehle kyun, beech me check karte to?
> 3. pass-2: (0,0) pe khade ho, row ki ginti aur col ki ginti dekh. ginti me wo khud bhi hai, to saathi kab pakka? row ya col, dono chahiye?
> 4. (1,0), (1,1) pe yahi kar, count gin.
> 5. sheet ke DRY-RUN [[1,0],[1,1]] se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `rowCount[i] >= 1`
>   **Copy pe:** [[1,0],[0,1]] pe har row ke aage aur col ke upar server gino, phir rowCount[i] >= 1 se gino. kitne aaye? picture me kisi server ka saathi hai? ginti me server khud bhi gina tha? dekh.
> - Pehle likha tha: ginti aur check ek hi pass me
>   **Copy pe:** [[1,0],[1,1]] pe ginte-ginte hi check karo: (0,0) pe pahunche tab col 0 ki ginti kitni thi? (0,0) ka saathi (1,0) hai ya nahi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `rowCount[i] >= 1`  ->  **Sahi:** `rowCount[i] > 1 || colCount[j] > 1`  **Kyun:** server khud bhi ginti me hai, saathi ke liye 1 se zyada chahiye.
> - ginti aur check ek hi pass me  ->  **Sahi:** pass-1 poori ginti, pass-2 check  **Kyun:** aadhi ginti pe pata nahi chalta ki server akela hai ya nahi.
>
> </details>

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
                                            //   e.g. [[1,0],[0,1]]  (sahi jawab 0):
                                            //     pass-1: rowCount = [1,1], colCount = [1,1]
                                            //     (0,0): rowCount[0] = 1 > 1? nahi · colCount[0] = 1 > 1? nahi -> nahi gina
                                            //     (1,1): rowCount[1] = 1, colCount[1] = 1 -> nahi gina -> count 0
                                            //     > 1 ki jagah >= 1: dono server khud ko gin ke pass -> count 2 (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>       c0  c1  c2
>  r0 [  1   2   3 ]
>  r1 [  4   5   6 ]
>  r2 [  7   8   9 ]
> ```
>
> 1. pehle copy pe ye grid bana. top, bottom, left, right ki ungli rakh: kaunse index pe?
> 2. top row left se right padh, ans me likh. ye row khatam: top ki ungli ka kya karoge?
> 3. right col: kis row se kis row tak padhoge, top abhi kahan hai? padh. right ki ungli ka kya?
> 4. bottom row ulti padhne se pehle: ye row abhi bachi hai ya pehle hi padh chuke? top aur bottom ki ungli dekh ke kaise bataoge? padh, bottom ka kya?
> 5. left col neeche se upar: kis row se kis tak? col bachi hai, left aur right ki ungli se kaise bataoge? padh, left ka kya?
> 6. agla chakkar kab chale, kab ruke: chaaron ungliyon me kya rishta dekhoge? ek akeli row / col bachi ho tab bhi chalna chahiye? ans sheet ki tasveer se milao.
> 7. [[1,2,3]] aur [[1],[2],[3]] pe yahi chala. step 4 / 5 ka sawaal na poochhte to kya dobara chhapta? sheet ke "misaal: ek row · ek col" se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: 3rd / 4th loop bina guard
>   **Copy pe:** [[1,2,3]] pe bina kisi if ke chaaron kadam chalao. ans me kya likha gaya, koi number dobara aaya? jo row padh li, use ulta padhne se pehle kya poochhna tha? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - 3rd / 4th loop bina guard  ->  **Sahi:** bottom row se pehle `if (top <= bottom)`, left col se pehle `if (left <= right)`  **Kyun:** ek hi row / col bachi ho to ulti disha wala loop wahi dobara chhaap deta (`[[1,2,3]]` pe 2 1 dobara).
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
                                            //   e.g. [[1,2,3]]  (sahi jawab [1,2,3]):
                                            //     shuru: top 0, bottom 0, left 0, right 2
                                            //     top row: 1,2,3 -> top = 1 · right col: i = 1..0 kuch nahi -> right = 1
                                            //     guard: top 1 <= bottom 0? nahi -> bottom row SKIP
                                            //     guard na ho: i = 1..0 -> matrix[0][1] = 2, matrix[0][0] = 1 -> [1,2,3,2,1] (GALAT)
            for (int i = right; i >= left; i--)
                ans.push_back(matrix[bottom][i]);   // bottom row R->L : [bottom][i]
        bottom--;
        if (left <= right)                  // ★ GUARD: left col bachi? (ek hi col -> dobara)
                                            //   e.g. [[1],[2],[3]]  (sahi jawab [1,2,3]):
                                            //     shuru: top 0, bottom 2, left 0, right 0
                                            //     top row: 1 -> top = 1 · right col: 2,3 -> right = -1
                                            //     bottom row: i = -1..0 kuch nahi -> bottom = 1
                                            //     guard: left 0 <= right -1? nahi -> left col SKIP
                                            //     guard na ho: i = 1..1 -> matrix[1][0] = 2 -> [1,2,3,2] (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>       c0  c1  c2
>  r0 [  1   2   3 ]
>  r1 [  4   5   6 ]
> ```
>
> 1. pehle copy pe ye grid bana (matrix = [[1,2,3],[4,5,6]]), row aur col gin.
> 2. naya ans grid bana: pehli row naya pehla col banegi, to naye me kitni row, kitne col?
> 3. bahar ka i kis ginti tak, andar ka j kis tak? likh.
> 4. ans[i][j] me purane grid ka kaunsa cell jaata? do cell bhar ke dekh.
> 5. poora bhar, e.g. jaisa aaya? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `ans` ka size `row x col`
>   **Copy pe:** [[1,2,3]] (row 1, col 3) ko ghuma ke khada likhna hai. ans ko row x col = 1 x 3 banao aur 1, 2, 3 khade likhne ki koshish karo. 2 kis row me jaana tha, wo row dabbe me hai? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `ans` ka size `row x col`  ->  **Sahi:** `ans(col, vector<int>(row, -1))`, outer `i < col`, inner `j < row`  **Kyun:** naya matrix ulta size ka hai, non-square pe index bahar chala jaata.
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

**Milte-julte (mann ho to):** LC-48 Rotate Image · LC-566 Reshape the Matrix


