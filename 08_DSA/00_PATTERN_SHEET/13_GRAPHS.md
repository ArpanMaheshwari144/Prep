## PATTERN 13 — GRAPHS (BFS/DFS + visited)


> [!IMPORTANT]
> **KAB:** edges / adjacency list / grid diya · "kitne group?" · "A se B pahunch sakte?" · "kam se kam kitne step?"

> [!IMPORTANT]
> **BROAD IDEA:** graph = nodes + edges. TREE bhi ek graph hai (special) -> Graph = Tree + 2 cheez:
>
> (1) CYCLE ho sakti -> VISITED chahiye (warna A->B->C->A infinite loop)
>
> (2) pointers ki jagah ADJACENCY LIST.

> [!IMPORTANT]
> **TREE se transfer:** BFS = queue (level-order jaisa) · DFS = recursion (left/right ki jagah adj[node]).
> bas 'visited' add.

### DFS KAB LAGTA, KAB NAHI (pehle ye dekho)

```
DFS = ek raasta pakdo, jahan tak ja sako jao, ruk gaye to laut ke agla raasta. Recursion se likhte (ya apne stack se).
      Tree ka har traversal aur backtracking bhi yahi chalna hai: ant tak jao, laut ke doosra.
      (har recursion DFS nahi: binary search / merge sort recursion hain par raaste nahi ghoomte)

DFS LAGTA (jude hue cheezein, SHAPE KUCH BHI chalegi):
  grid      islands (kitne tukde) · max area of island (sabse bada tukda) · word search (grid me raasta)
  graph     path exists · connected components · clone graph · cycle dhoondhna
  tree      inorder / preorder / postorder · diameter · max path sum · height
  backtrack subsets · permutations · combinations · combination sum (saare raaste ghoom ke)

DFS NAHI LAGTA:
  SEEDHI DEEWAR wali shape (rectangle / square, sirf 1 se bhara)
      -> maximal rectangle = har row histogram (STACK). DFS kone pe mud ke L / T bhi gin leta:
         [[1,0,1,0,0],[1,0,1,1,1],[1,1,1,1,1],[1,0,0,1,0]] pe DFS = 13, jawab 6.   (06_STACK)
  KAM SE KAM step / minute (bina weight)
      -> BFS level-order (rotting oranges, word ladder). DFS pehla mila raasta deta, chhota wala nahi.
  WEIGHT wala sabse chhota raasta
      -> Dijkstra (min-heap).
  KRAM chahiye (pehle ye, phir wo) / cycle hai ya nahi
      -> topo sort Kahn's (BFS + indegree). (DFS se bhi banta, par folder me Kahn's)

PEHCHAAN EK LINE: shape kuch bhi chalegi -> DFS · seedhi deewar chahiye -> DFS nahi · "kam se kam" -> BFS.
```

### INPUT-FORM pehchano (pehle ye -- kab adj-list banani, kab NAHI):

```
      unordered_map<int, vector<int>> adj;    // ya  vector<int> adj[n];
      edges[] + undirected -> adj[u]+=v; adj[v]+=u;  DONO taraf      (path-exists, CC, dijkstra{v,w})
      edges[] + directed   -> sirf adj[u]+=v; + indegree[v]++        (course-schedule/topo)
      GRID (2D) diya       -> adj-list NAHI -> padosi = 4-dir `dirs`, cell khud node
                              (islands, rotting, max-area)
      graph[]/node.neighbors already -> build SKIP, seedha traverse  (bipartite, clone-graph)
```

### DECISION-GUIDE (koi graph-Q se pehle):

```
   Q1  OUTER-LOOP chahiye? (SABSE bada -- yehi trick)
        kitne group / poora graph / disconnected -> HAAN:
             for (i : all nodes)  if (!vis[i]) { count++; BFS(i); }   // sirf unvisited pe: naya group
                                                                      //   (CC, Islands)
        ek source -> target / ek hi component -> NAHI: sirf source se EK traversal   (Path-Exists)
```

```
   Q2  DFS ya BFS? (connectivity ke liye dono same)
        BFS = shortest-path / level (unweighted) · DFS = recursion, code chhota
        BFS (queue):                          DFS (recursion):
            vis[start] = true;                    void dfs(int node) {
            q.push(start);                            vis[node] = true;
            while (!q.empty()) {                      for (int nbr : adj[node])
                int node = q.front();                     if (!vis[nbr]) dfs(nbr);
                q.pop();                              }
                for (int nbr : adj[node])
                    if (!vis[nbr]) {
                        vis[nbr] = true;   // PUSH pe mark: warna ek node queue me do baar
                        q.push(nbr);
                    }
            }
        GRID pe: adj[node] ki jagah 4-direction (Q3 dirs); visited = cell ko SINK ('0'/'2').
```

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - BFS me nishaan (visited) kab lagaye: triangle 0-1-2 (0-1, 1-2, 2-0), 0 se BFS. queue aur vis ki line bana. pehle vis NIKAALTE waqt laga ke dry run kar: 1 nikla tab 2 ka vis kya tha, 2 queue me kitni baar gaya? ab DAALTE waqt laga ke wahi kar: 2 kitni baar gaya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ★ EDGE (BFS grid / word ladder): visited ANDAR DAALTE waqt mark karo, nikaalte waqt nahi
> (warna ek node kai baar queue me).
>
> </details>

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - queue / stack / heap se nikaalte waqt ka jaal: ye code copy pe likh:
>   ```cpp
>   queue<pair<int,int>> q; q.push({1,5}); q.push({2,7});
>   auto &it = q.front(); q.pop();
>   int a = it.first;
>   ```
>   queue ke dabbe bana, `it` ka teer front wale dabbe pe khinch. pop karte hi wo dabba kahan gaya, `it` ab kis cheez pe teer kar raha? a me kya padhoge, pakka 1? ab `&` hata ke (`auto it = q.front();`) wahi kar: `it` ke paas apni copy hai ya teer? aur bina `&` ke, pop se pehle padh lo to? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ★ EDGE (queue / stack / heap se nikaalna): "auto &it = q.front(); q.pop();" = TOOTA reference (pop ke baad it kachra).
> copy lo (auto it = q.front()) ya pehle padho phir pop. tests sanyog se pass ho jaate, isliye chhupa rehta (rotting REDO_1).
>
> </details>

```
   Q2b BFS ke ANDAR: PLAIN ya LEVEL-ORDER? (rotting me chhoota tha)
        "reach / connected / count / islands"   -> PLAIN BFS (level-count nahi)
        "kitne STEPS / MINUTES / shortest-dist"  -> LEVEL-ORDER, ek queue-size snapshot = ek level = ek step:
             while (!q.empty()) { int sz = q.size(); while (sz--) { ... push nbrs } steps++; }
             // sz pehle pakdo; steps++ level ke baad, andar nahi   (rotting, min-steps-in-grid, word-ladder)
```

```
   Q3  neighbours kaise? edges -> adj[node] · grid -> 2 TRICK (ratta, apne aap nahi aate):
          (a) vector<vector<int>> dirs = {{1,0},{-1,0},{0,1},{0,-1}};   // neeche, upar, daaye, baaye
              for (auto &d : dirs) { int nr = r + d[0], nc = c + d[1]; ... }
          (b) if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] == ?)   // bounds PEHLE, grid baad:
              //   bahar index pe && pehle hi ruk jaata. HAR grid-Q me; '==?' per-Q (islands/rotting == '1')
```

> [!IMPORTANT]
> **visited HAMESHA (cycle rok) -> push/enter ke waqt mark.**

#### ── FAMILY: single-source traversal (ek source se ek BFS, target mila? koi OUTER-loop nahi) ──



████████████████████████████████

### ▸ PATH EXISTS (LC-1971)

**SAWAAL** n node (0 se n-1), bina disha wale (undirected) edges, ek source aur ek destination diye hain. Kya source se destination tak koi rasta hai? true ya false lautao.

- **e.g.** `n=6, edges=[[0,1],[0,2],[3,5],[5,4],[4,3]], src=0, dst=5 -> false`
- **kyun:** 0 ke saath sirf 1,2 jude; 5 alag group {3,4,5} me, beech me koi edge nahi
- **aur e.g.** `n=3, edges=[[0,1],[1,2],[2,0]], src=0, dst=2 -> true` · `n=1, edges=[], src=0, dst=0 -> true`

```
0 --- 1        3 --- 5
|               \   /
2                 4
src 0 ka group {0,1,2}, dst 5 ka group {3,4,5}; beech me koi edge nahi -> false
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · n=3, edges=[[0,1],[1,2],[2,0]], src=0, dst=2 (sheet band, copy khol, pen utha)
> 1. adj list khud bana (har edge kis-kis taraf?). q me shuru me kaun, vis me shuru me kaun?
> 2. Har pop ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> pop node | node == dst? | padosi it | vis[it] pehle? | push? | q (aage se)
> ---------+--------------+-----------+----------------+-------+------------
>          |              |           |                |       |
>          |              |           |                |       |
>          |              |           |                |       |
> ```
>
> 3. Table me pop 1 wali line dekh: vis push ki jagah pop pe lagta, to 2 q me kitni baar jaata?
> 4. `n=1, edges=[], src=0, dst=0` pe: `node == destination` check padosi push karte waqt hota to kya lautta?
> 5. Loop khatam pe kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `vis` pop pe mark, source mark nahi (cycle se dobara push) · `== destination` padosi push karte waqt (src == dst chhoota)

**CODE**
```cpp
bool validPath(int n, vector<vector<int>> &edges, int source, int destination) {
    unordered_map<int, vector<int>> adj;
    for (auto &it : edges) {
        int u = it[0];
        int v = it[1];
        adj[u].push_back(v);
        adj[v].push_back(u);                // undirected -> dono taraf
    }
    queue<int> q;
    vector<bool> vis(n, false);
    q.push(source);
    vis[source] = true;                     // ★ src bhi mark: warna cycle se ghoom ke src dobara push
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        if (node == destination)            // pop pe check: src == dst wala case bhi pakda jaata
            return true;
        for (auto &it : adj[node]) {
            if (!vis[it]) {
                vis[it] = true;             // ★ push ke saath hi mark: warna ek node queue me do baar
                q.push(it);
            }
        }
    }
    return false;                           // queue khaali -> koi path nahi (alag group)
}
```

**Milte-julte (mann ho to):** LC-841 Keys and Rooms



████████████████████████████████

#### ── FAMILY: COUNT components (outer-loop + FLOOD each; Islands = grid, CC = adj-list, bas neighbour badla) ──

### ▸ NUMBER OF ISLANDS (LC-200)

**SAWAAL** Ek grid di hai jisme '1' = zameen aur '0' = paani. Upar, neeche, daayein, baayein (4 disha) se jude '1' milke ek island bante hain. Kitne island hain, wo ginti lautao.

- **e.g.** `[[1,1,0],[1,0,0],[0,0,1]] -> 2`
- **kyun:** (0,0),(0,1),(1,0) ek group; (2,2) akela, uske 4 padosi paani; to 2
- **aur e.g.** `[[1,1,1,1,0],[1,1,0,1,0],[1,1,0,0,0],[0,0,0,0,0]] -> 1` · `[[1,0,1,0,1]] -> 3`

```
1 1 0        A A .
1 0 0   ->   A . .
0 0 1        . . B
A aur B do alag tukde (4 disha se jude nahi) -> 2
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · grid = [[1,1,0],[1,0,0],[0,0,1]] (sheet band, copy khol, pen utha)
> 1. grid copy pe bana, m, n aur count khud likh.
> 2. Outer scan ki ek line har cell pe, jab tak scan khatam na ho:
>
> ```
> i,j | grid[i][j] | '1'? DFS | is DFS me kaun-kaun '0' bane | count
> ----+------------+----------+------------------------------+------
>     |            |          |                              |
>     |            |          |                              |
>     |            |          |                              |
> ```
>
> 3. DFS(0,0) se upar DFS(-1,0) gaya: base me `grid[i][j] == '0'` bounds se PEHLE likha hota, to kya padhna padta?
> 4. (0,2) paani hai: base me `'0'` check na hota to DFS wahan rukta? aage kahan tak jaata?
> 5. Scan khatam pe count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `grid[i][j] == '0'` bounds se pehle (bahar index padha) · base me `'0'` check nahi (poora grid kha jaata)

**CODE**
```cpp
void DFS(vector<vector<char>> &grid, int i, int j, int m, int n) {
    if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] == '0')   // ★ BASE ek hi if, sab || se
        return;                             // bounds PEHLE, '0' baad: bahar index pe grid padhne se
                                            //   pehle ruk jaata. '0' base me: warna poora grid kha jaata
    grid[i][j] = '0';                       // ★ SINK = visited, dobara na gino
    DFS(grid, i + 1, j, m, n);              // 4-dir: neeche
    DFS(grid, i - 1, j, m, n);              // upar
    DFS(grid, i, j + 1, m, n);              // right
    DFS(grid, i, j - 1, m, n);              // left
}

int numIslands(vector<vector<char>> &grid) {
    int m = grid.size();
    int n = grid[0].size();
    int count = 0;
    for (int i = 0; i < m; i++) {           // outer: har cell scan
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '1') {        // har naya '1' = naya island
                DFS(grid, i, j, m, n);      // poora island dubo do
                count++;
            }
        }
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-1254 Number of Closed Islands · LC-733 Flood Fill



████████████████████████████████

### ▸ CONNECTED COMPONENTS (LC-323)

**SAWAAL** n node (0 se n-1) aur bina disha wale edges diye hain. Graph me kitne alag-alag group (connected components) hain, wo ginti lautao.

- **e.g.** `n=5, edges=[[0,1],[1,2],[3,4]] -> 2`
- **kyun:** {0,1,2} ek group, {3,4} doosra; dono ke beech koi edge nahi
- **aur e.g.** `n=5, edges=[[0,1],[1,2],[2,3],[3,4]] -> 1` · `n=3, edges=[] -> 3`

```
0 --- 1 --- 2        3 --- 4
do tukde, beech me koi edge nahi -> 2
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ISLANDS ka bhai.
- Islands me padosi grid ke 4 khaane the. Yahan grid nahi, padosi kahan se milenge?
- copy pe n=4, edges [[0,1],[2,3]] bana: Islands jaisa outer loop chalao, naya group kab gina?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · n=5, edges=[[0,1],[1,2],[3,4]] (sheet band, copy khol, pen utha)
> 1. adj list (dono taraf), vis line aur count khud likh.
> 2. Outer loop ke har i ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> i | vis[i]? | count | BFS: pop -> push (kaun-kaun) | vis line
> --+---------+-------+------------------------------+---------
>   |         |       |                              |
>   |         |       |                              |
>   |         |       |                              |
> ```
>
> 3. Table me i=1 wali line dekh: `count++` agar `if (!vis[i])` ke bahar hota, to yahan count kitna hota, aur ant me kitna?
> 4. i=0 pe 0 push hua par mark nahi kiya: 1 pop hone pe padosi 0 ka vis kya milta?
> 5. Loop khatam pe count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `count++` / BFS `if (!vis[i])` ke bahar (har node gina = n) · start node mark nahi (start dobara q me)

**CODE**
```cpp
int countComponents(int n, vector<vector<int>> &edges) {
    unordered_map<int, vector<int>> adj;
    for (auto &it : edges) {
        int u = it[0];
        int v = it[1];
        adj[u].push_back(v);
        adj[v].push_back(u);                // undirected -> dono taraf
    }
    queue<int> q;
    vector<bool> vis(n, false);             // sab unvisited
    int count = 0;                          // abhi koi group nahi gina
    for (int i = 0; i < n; i++) {           // ★ outer-loop: DISCONNECTED groups bhi cover
        if (!vis[i]) {                      // count++ AUR BFS dono iske ANDAR: warna har node gine (= n)
            q.push(i);
            vis[i] = true;                  // start bhi push ke saath mark
            count++;                        // ★ har UNVISITED node = naya component
            while (!q.empty()) {            // = PATH-EXISTS ka body
                int node = q.front();
                q.pop();
                for (auto &it : adj[node]) {   // neighbours = adj[node] (islands me 4-dir) = yahi farak
                    if (!vis[it]) {
                        vis[it] = true;
                        q.push(it);
                    }
                }
            }
        }
    }
    return count;
}
```

**Milte-julte (mann ho to):** LC-547 Number of Provinces



████████████████████████████████

### ▸ MAX AREA OF ISLAND (LC-695)

**SAWAAL** Ek grid di hai jisme 1 = zameen aur 0 = paani (4 disha se jude 1 = ek island). Sabse bade island me kitne cell hain, wo lautao. Koi island na ho to 0.

- **e.g.** `[[1,1,0],[1,0,0],[0,0,1]] -> 3`
- **kyun:** island {(0,0),(0,1),(1,0)} = 3 cell, island {(2,2)} = 1 cell; max 3
- **aur e.g.** `[[0,0,0,0,0]] -> 0` · `[[1,1],[1,0]] -> 3`

```
1 1 0        A A .
1 0 0   ->   A . .      A = 3 cell, B = 1 cell
0 0 1        . . B      kitne island nahi, sabse bade ka SIZE maanga -> 3
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ISLANDS ka bhai.
- Islands me kitne tukde hain wo gina tha. Yahan har tukde ka kya ginna hai, aur DFS ko kya lautana padega?
- copy pe [[1,1],[1,0]] bana: (0,0) se dubaate hue har cell pe kitna juda, ant me kitna aaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · grid = [[1,1,0],[1,0,0],[0,0,1]] (sheet band, copy khol, pen utha)
> 1. grid copy pe bana, ans khud likh. DFS ke 4 call kis kram me: neeche, upar, right, left.
> 2. Pehle island ki har call ka lautaya bhar (bahar / paani = 0):
>
> ```
> DFS(0,0) = 1 + neeche ___ + upar ___ + right ___ + left ___ = ___
>   neeche DFS(1,0) = 1 + ___ + ___ + ___ + ___ = ___
>   right  DFS(0,1) = 1 + ___ + ___ + ___ + ___ = ___
>
> i,j | grid[i][j] == 1? | DFS lautaya | ans
> ----+------------------+-------------+----
>     |                  |             |
>     |                  |             |
> ```
>
> 3. DFS(1,0) ke chaaro padosi 0 laute. Return me `1 +` na hota to DFS(1,0) kya lautata, aur DFS(0,0) kitna?
> 4. Scan khatam pe ans kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `grid[i][j] == 0` bounds se pehle (bahar index padha)

**CODE**
```cpp
int DFS(vector<vector<int>> &grid, int i, int j, int m, int n) {
    if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] == 0)
        return 0;                           // bounds / paani -> 0 (bounds PEHLE)
    grid[i][j] = 0;                         // sink (visited)
    int neeche = DFS(grid, i + 1, j, m, n);
    int upar = DFS(grid, i - 1, j, m, n);
    int right = DFS(grid, i, j + 1, m, n);
    int left = DFS(grid, i, j - 1, m, n);
    return 1 + left + right + upar + neeche;   // ★ 1 = ye cell khud + chaaron taraf ka area
}

int maxAreaOfIsland(vector<vector<int>> &grid) {
    int m = grid.size();
    int n = grid[0].size();
    int ans = 0;                            // 0 se: area >= 0, koi island nahi -> 0
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1)
                ans = max(ans, DFS(grid, i, j, m, n));   // har island ka area, sabse bada rakho
        }
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-1020 Number of Enclaves



████████████████████████████████

#### ── FAMILY: MULTI-SOURCE / level-BFS (saare sources EK saath queue; sz-snapshot = ek level = ek minute) ──

### ▸ ROTTING ORANGES (LC-994)

**SAWAAL** Ek grid me 0 = khaali, 1 = taaza santra, 2 = sada santra. Har minute har sada santra apne 4 taraf ke taaze santron ko sada deta hai. Saare santre sadne me kam se kam kitne minute lagenge, wo lautao. Kabhi na sad paayein to -1.

- **e.g.** `[[2,1,1],[1,1,0],[0,1,1]] -> 4`
- **kyun:** min 1: (0,1),(1,0) · min 2: (0,2),(1,1) · min 3: (2,1) · min 4: (2,2); sab sad gaye
- **aur e.g.** `[[2,1,1],[0,1,1],[1,0,1]] -> -1` · `[[0,2]] -> 0`

```
shuru         kis minute me sada
2 1 1         0 1 2
1 1 0   ->    1 2 .
0 1 1         . 3 4
sabse der se sadne wala (2,2) minute 4 pe -> 4
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · grid = [[2,1,1],[1,1,0],[0,1,1]] (sheet band, copy khol, pen utha)
> 1. Scan karke shuru me q me kaun-kaun jaayega, khud likh. mins = ?
> 2. Har level (ek `while (!q.empty())` chakkar) ki ek line bhar, jab tak q khaali na ho:
>
> ```
> sz | is level me pop | naye 2 bane (push) | q (level ke baad) | mins
> ---+-----------------+--------------------+-------------------+-----
>    |                 |                    |                   |
>    |                 |                    |                   |
>    |                 |                    |                   |
> ```
>
> 3. (1,1) dekh: (0,1) aur (1,0) dono ka padosi hai, dono ek hi level me pop. `grid = 2` pop pe likhte to (1,1) q me kitni baar jaata?
> 4. `mins++` agar `while (sz--)` ke andar hota, to pehle level ke baad mins kitna hota?
> 5. Aakhri level ne koi naya santra nahi sadaya, phir bhi mins++ hua: isliye return me kya karoge? `[[0]]` pe mins kitna aata, tab?
> 6. Loop khatam pe 1 bacha? Kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `mins++` `while (sz--)` ke andar (har santra = ek minute) · end me sirf `return mins - 1` (`[[0]]` pe -1) · `grid = 2` pop pe (do baar push)

**CODE**
```cpp
int orangesRotting(vector<vector<int>> &grid) {   // tree LEVEL-ORDER grid pe; har level = 1 minute
    queue<pair<int, int>> q;
    int m = grid.size();
    int n = grid[0].size();
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 2)
                q.push({i, j});             // ★ MULTI-SOURCE = level-0 (saare rotten PEHLE)
        }
    }
    vector<vector<int>> dirs = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};   // 4-dir
    int mins = 0;
    while (!q.empty()) {
        int sz = q.size();                  // while se PEHLE pakdo: andar push se size badalta
        while (sz--) {                      // sz baar = sirf is minute wale rotten
            int row = q.front().first;
            int col = q.front().second;
            q.pop();                        // pehle row / col padho, PHIR pop
            for (auto &it : dirs) {
                int nR = it[0] + row;
                int nC = it[1] + col;
                if (nR >= 0 && nR < m && nC >= 0 && nC < n && grid[nR][nC] == 1) {   // bounds PEHLE
                    grid[nR][nC] = 2;       // ★ push ke saath hi 2: warna doosra rotten bhi push karta
                    q.push({nR, nC});
                }
            }
        }
        mins++;                             // poora level = 1 minute (while(sz--) ke BAHAR)
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1)
                return -1;                  // fresh bacha -> impossible
        }
    }
    return mins == 0 ? mins : mins - 1;     // ★ last level extra -> -1. EDGE: koi santra hi nahi ->
}                                           //   mins = 0 -> mins-1 = -1 galat, sahi 0
```

**Milte-julte (mann ho to):** LC-542 01 Matrix · LC-1162 As Far from Land as Possible



████████████████████████████████

### ▸ WORD LADDER (LC-127)

**SAWAAL** beginWord, endWord aur ek wordList di hai. Har kadam pe sirf ek akshar badal sakte ho, aur beech ka har word wordList me hona chahiye. beginWord se endWord tak sabse chhote raste me kitne word aate hain (beginWord bhi gino), wo lautao. Na pahunch sako to 0.

- **e.g.** `hit -> cog, list=[hot,dot,dog,lot,log,cog] -> 5`
- **kyun:** hit -> hot -> dot -> dog -> cog = 5 word (begin aur end dono gine)
- **aur e.g.** `hit -> cog, list=[hot,dot,dog,lot,log] -> 0` · `a -> c, list=[a,b,c] -> 2`

### EXAMPLE (hit -> cog, level-wise)

```
★★ EXAMPLE (yahi yaad -> poora recall flash):  begin=hit, end=cog, dict={hot,dot,dog,lot,log,cog}
    Level 1:  hit
    Level 2:  hot                    (hit->hot)
    Level 3:  dot, lot               (hot->dot, hot->lot)
    Level 4:  dog, log               (dot->dog, lot->log)
    Level 5:  cog == endWord -> 5    [hit hot dot dog cog = 5 WORDS]
```

### TEMPLATE: TERA (steps PAIR me) vs MERA (size-loop)

```
   TERA (level PAIR me)                              │  MERA (per-layer SIZE-loop)
   ──────────────────────────────────────────────────┼──────────────────────────────────────
   st = {wordList}   (lookup + visited)              │  st = {wordList}
   q<pair<string,int>>;  push {beginWord,1}          │  q<string>;  push beginWord;  level=1  // + st.erase(beginWord): begin dobara na aaye
   while(!q):                                        │  while(!q):
     word = front.first; steps = front.second; pop   │    sz = q.size();  repeat sz baar:
     word==endWord -> return steps                   │      word = pop
     for pos i:  original = word[i]                  │      word==endWord -> return level
       for ch 'a'..'z':  word[i] = ch                │      for pos i:  original = word[i]
         word in st? erase(word) +                   │        for ch 'a'..'z':  word[i] = ch
                     push {word, steps+1}            │          word in st? erase(word) + push word
       word[i] = original   (RESTORE)                │        word[i] = original   (RESTORE)
   return 0                                          │    level++   (poora layer khatam)
                                                     │  return 0
   FARAK sirf level-track: TERA steps PAIR me (push me steps+1) · MERA size-loop + baad me level++.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ROTTING ORANGES ka DOOR ka bhai: sirf "har level = ek kadam" wali ginti same hai. Shuruaat kitni jagah se, aur padosi kaise milenge, dono alag (Arpan 10-Dec ne pakda).
- Rotting me padosi grid ke 4 khaane pehle se taiyaar the aur har level = ek minute. Yahan padosi kahin likhe hi nahi: kaun padosi hai, wo kaise dhoondhoge? aur level kya gin raha?
- copy pe a -> c, list = [a,b,c] chala: level 1 me kaun, level 2 me kaun? c kis level pe mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · hit -> cog, list = [hot,dot,dog,lot,log,cog] (sheet band, copy khol, pen utha)
> 1. st me kya daaloge? q me shuru me {hit, ?}: steps kitne se shuru, aur kyun?
> 2. Har pop ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> pop {word, steps} | word == endWord? | i pe badla, st me mila (erase + push) | st me bacha
> ------------------+------------------+--------------------------------------+------------
>                   |                  |                                      |
>                   |                  |                                      |
>                   |                  |                                      |
> ```
>
> 3. hit pe position 0 me 'a'..'z' ghumaya aur `word[i] = original` nahi kiya: position 1 kis word se shuru hoti? hot milta?
> 4. dot pop hua tab lot st me hai ya nahi? erase na karte to lot dobara q me jaata?
> 5. Loop khatam pe kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `word[i]` restore nahi (word bigad jaata) · `st.erase(beginWord)` nahi (begin dobara q me) · `q.push({beginWord, 0})` (begin bhi ek word)

> [!IMPORTANT]
> **★ VISITED trick (Arpan):** dict-set se word ERASE karo jaise hi use karo -> alag visited-set NAHI chahiye

**CODE**
```cpp
int ladderLength(string beginWord, string endWord, vector<string> &wordList) {
    unordered_set<string> st(begin(wordList), end(wordList));   // dict = lookup + visited dono
    queue<pair<string, int>> q;
    q.push({beginWord, 1});                 // begin = 1 word
    st.erase(beginWord);                    // begin dobara na aaye
    while (!q.empty()) {
        string word = q.front().first;
        int steps = q.front().second;
        q.pop();
        if (word == endWord)
            return steps;
        for (int i = 0; i < word.size(); i++) {
            char original = word[i];
            for (char ch = 'a'; ch <= 'z'; ch++) {
                word[i] = ch;
                if (st.find(word) != st.end()) {
                    st.erase(word);         // ★ use karte hi ERASE = visited, alag visited-set nahi
                    q.push({word, steps + 1});
                }
            }
            word[i] = original;             // ★ RESTORE zaroori (warna word bigad jaata)
        }
    }
    return 0;                               // endWord dict me nahi -> 0
}
```

**Milte-julte (mann ho to):** LC-433 Minimum Genetic Mutation · LC-126 Word Ladder II



████████████████████████████████

#### ── FAMILY: TOPO-SORT / cycle-detect (DIRECTED; prereq + can-finish -> Kahn's = BFS + indegree) ──

**★★ OA ME 2 BAAR AAYA (Lenskart, Neuron7) — OA se pehle ek nazar zaroor.**

### ▸ COURSE SCHEDULE (LC-207)

**SAWAAL** numCourses courses aur prerequisites diye hain, [a, b] ka matlab: a padhne se pehle b padhna zaroori hai. Kya saare course poore kiye ja sakte hain? true ya false lautao.

- **e.g.** `numCourses=2, prereq=[[1,0],[0,1]] -> false`
- **kyun:** 1 ke liye 0 pehle, 0 ke liye 1 pehle = CYCLE; dono ek doosre ka wait karte
- **aur e.g.** `numCourses=2, prereq=[[1,0]] -> true` · `numCourses=3, prereq=[[1,0],[2,1],[0,2]] -> false`

```
0 ----> 1
^       |
+-------+
0 ko 1 chahiye, 1 ko 0 chahiye.
Dono ka indegree 1 hai, kisi ka 0 nahi, isliye koi shuru hi nahi ho sakta -> false
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · numCourses=2, prereq=[[1,0]], phir [[1,0],[0,1]] (sheet band, copy khol, pen utha)
> 1. [1,0] ka matlab: kaun pehle padhna hai? teer kis se kis par? `u` aur `v` me it[0], it[1] me se kya rakhoge? adj aur indegree khud likh.
> 2. indegree 0 wale q me. Har pop ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> pop node | ans | padosi it: indegree[it]-- | 0 hua? push | q
> ---------+-----+---------------------------+-------------+--
>          |     |                           |             |
>          |     |                           |             |
> ```
>
> 3. Ab [[1,0],[0,1]] pe wahi kar: indegree line kya bani, shuru me q me kaun? ans.size() kitna, numCourses kitna?
> 4. Dono input pe loop khatam pe kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `u = it[0]`, `v = it[1]` (ulti disha, indegree galat course pe)

**CODE**
```cpp
bool canFinish(int numCourses, vector<vector<int>> &prerequisites) {
    unordered_map<int, vector<int>> adj;
    vector<int> indegree(numCourses, 0);    // indegree = kitne prereq BACHE; 0 = ready
    for (auto &it : prerequisites) {
        int u = it[1];
        int v = it[0];                      // edge u -> v (pre -> course)
        adj[u].push_back(v);
        indegree[v]++;                      // ★ v ka ek prereq aur
    }
    queue<int> q;
    vector<int> ans;
    for (int i = 0; i < numCourses; i++) {  // har course check: kai ek saath start ho sakte
        if (indegree[i] == 0)
            q.push(i);                      // koi prereq nahi -> queue
    }
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        ans.push_back(node);
        for (auto &it : adj[node]) {
            indegree[it]--;                 // ek prereq pura
            if (indegree[it] == 0)
                q.push(it);                 // sab pure -> ready
        }
    }
    return ans.size() == numCourses;        // ★ cycle wale ka indegree KABHI 0 nahi -> queue me aate hi
}                                           //   nahi -> size < n -> false
```

**Milte-julte (mann ho to):** LC-210 Course Schedule II · LC-802 Find Eventual Safe States



████████████████████████████████

### ▸ BUILD ORDER — ready me se SABSE CHHOTA pehle

**SAWAAL** n module hain (0 se n-1). [a -> b] ka matlab: a banne ke baad hi b ban sakta hai. Ek baar me ek hi module banta hai. Jo module ready hain (jinki saari dependency ban chuki), unme se sabse chhote number wala pehle banao. Poora kram lautao. Cycle ho to khaali list.

- **e.g.** `n=4, [0->1]  ->  0 1 2 3`
- **kyun:** shuru me ready = {0, 2, 3} (1 ko 0 chahiye) -> sabse chhota 0 -> ab 1 bhi ready = {1, 2, 3} -> 1 -> 2 -> 3
- (queue lagate to 0 2 3 1 aata: 1 baad me ready hua to line me peeche lagta)
- **aur e.g.** `n=3, [2->0, 1->0]  ->  1 2 0` · `n=4, [3->1, 2->1, 1->0]  ->  2 3 1 0` · `n=2, [0->1, 1->0]  ->  []`

```
0 ----> 1        2        3
(1 ko 0 chahiye, 2 aur 3 pe koi shart nahi)

ready   = {0, 2, 3}   -> sabse chhota 0 bano
0 bana  -> 1 bhi ready = {1, 2, 3} -> 1 -> 2 -> 3
ans     = 0 1 2 3
```

```
MIN-heap: ready me sabse chhota upar
n = 4, [0 -> 1]

                                  (0)      (1)     (2)     (3)
                                   ^        ^       ^       ^
        .---.   .---.   .---.    .-|-.    .-|-.   .-|-.   .-|-.
        |  0|   |  0|   |  0|    |  0|    |  1|   |  2|   |  3|
        '---'   |  2|   |  2|    |  2|    |  2|   |  3|   '---'
                '---'   |  3|    |  3|    |  3|   '---'
                        '---'    '---'    '---'
daala : +0      +2      +3      phir +1

ans = 0 1 2 3
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar COURSE SCHEDULE ka bhai.
- Course Schedule me ready course queue me jis kram me aaye usi kram me nikle. Yahan ready me se kaun pehle nikalna hai?
- copy pe n=4, [3->1, 2->1, 1->0] bana: shuru me ready kaun, unme se pehle kaun banega? 1 kab ready hua?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · n=4, [0->1] (sheet band, copy khol, pen utha)
> 1. adj aur indegree khud likh. ready (indegree 0) kaun? ans shuru me kaisa?
> 2. Har pop ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> top (pop) | ans | padosi it: indegree[it]-- | 0 hua? push | pq (chhota upar)
> ----------+-----+---------------------------+-------------+-----------------
>           |     |                           |             |
>           |     |                           |             |
>           |     |                           |             |
> ```
>
> 3. Heap ki jagah queue hoti to pop ka kram kya hota? sawaal ready me se kaun pehle maangta?
> 4. `priority_queue<int>` (default) me {0,2,3} daalo: top pe kaun aata?
> 5. Loop khatam pe ans kya bacha, size n hai? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `vector<int> ans(n, 0)` + `push_back` (size 2n, hamesha `{}`) · `priority_queue<int>` (max-heap) · `front()` (heap me `top()`)

**CODE**
```cpp
vector<int> buildOrder(int n, vector<vector<int>> &deps) {
    vector<int> indegree(n, 0);
    unordered_map<int, vector<int>> adj;
    for (auto &it : deps) {
        int u = it[0];
        int v = it[1];
        adj[u].push_back(v);
        indegree[v]++;
    }
    priority_queue<int, vector<int>, greater<int>> pq;   // ★ min-heap: sabse chhota top
    for (int i = 0; i < n; i++) {           // (id string ho -> heap <string>)
        if (indegree[i] == 0)
            pq.push(i);
    }
    vector<int> ans;                        // KHAALI se: ans(n,0) + push_back = size 2n, galat
    while (!pq.empty()) {
        int node = pq.top();                // n=4, [0->1]: heap {0,2,3} -> 0 -> 1 ready -> {1,2,3}
        pq.pop();                           //   = 0 1 2 3 (queue hota to 0 2 3 1 -> GALAT)
        ans.push_back(node);
        for (auto &it : adj[node]) {
            indegree[it]--;
            if (indegree[it] == 0)
                pq.push(it);
        }
    }
    if (ans.size() == n)
        return ans;
    return {};                              // loop / self-loop [0->0] -> indegree kabhi 0 nahi -> khaali
}
```



████████████████████████████████

#### ── FAMILY: CLONE / deep-copy (BFS + map purana -> naya; map = cycle-rok + clone-dhundo) ──

### ▸ CLONE GRAPH (LC-133)

**SAWAAL** Ek juda hua (connected), bina disha wala graph ka ek node diya hai. Poore graph ki nayi copy (deep copy) banao: naye node aur naye neighbours, aur copy ka wahi node lautao.

- **e.g.** `adjList [[2,4],[1,3],[2,4],[1,3]] -> [[2,4],[1,3],[2,4],[1,3]] (sab naye node)`
- **kyun:** square 1-2-3-4-1; har node ka naya clone, aur clone ke neighbours bhi clone hi, purane nahi
- **aur e.g.** `adjList [[]] -> [[]]` · `adjList [] -> []` · `adjList [[2],[1]] -> [[2],[1]]` (sab naye node)

```
purana:  1 --- 2        copy:  1' --- 2'
         |     |               |      |
         4 --- 3               4' --- 3'
copy ke node naye; 1' ke padosi 2', 4' (purane 2, 4 nahi)
```

**SAAR**
```
VISUAL (A-B graph):
    original:  A --- B
    (1) clone map me daalo:  mp = { A->A' ,  B->B' }     // naye node, abhi LOOSE (jude nahi)
    (2) clones ko JODO:      A' --- B'                    // mp[A]->neighbors += mp[B]
    => naya deep-copy graph  A'-B'  taiyaar
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · adjList [[2],[1]] (1 --- 2) (sheet band, copy khol, pen utha)
> 1. Upar purana graph, neeche naye ke liye jagah. Start node 1 ka clone kab banega, mp me kab jaayega? q me kaun?
> 2. Har pop ki ek line bhar, jab tak loop khatam na ho:
>
> ```
> pop curr | padosi it | mp me hai? (nahi -> naya clone + push) | jodo: kiski list me kaun | mp | q
> ---------+-----------+----------------------------------------+--------------------------+----+--
>          |           |                                        |                          |    |
>          |           |                                        |                          |    |
> ```
>
> 3. pop 2 wali line: padosi 1 pehle se mp me hai. jodna agar `if` ke andar hota, to 2' ki list me 1' judta?
> 4. `mp[node] = clone` BFS se pehle na likhte, to pop 2 pe padosi 1 mp me milta? 1 ke kitne clone bante?
> 5. Loop khatam pe kya lautaya? neeche wale graph se koi teer upar gaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* start node ka seed `mp[node] = clone` nahi (doosra clone ban jaata) · check `mp[it]` se (khaali entry ban jaati, `find` se)

**CODE**
```cpp
Node *cloneGraph(Node *node) {
    if (!node)
        return nullptr;                     // khaali graph
    unordered_map<Node *, Node *> mp;       // purana (A) -> clone (A'); value hi clone
    queue<Node *> q;
    Node *clone = new Node();
    clone->val = node->val;
    mp[node] = clone;                       // ★ seed bhi map me: warna cycle pe isi node ka doosra clone
    q.push(node);
    while (!q.empty()) {
        Node *curr = q.front();
        q.pop();
        for (auto &it : curr->neighbors) {
            if (mp.find(it) == mp.end()) {  // (a) BANANA. find se check: mp[it] khaali entry bana deta
                Node *newClone = new Node();
                newClone->val = it->val;
                mp[it] = newClone;
                q.push(it);                 // push sirf naye pe: warna cycle me infinite loop
            }
            mp[curr]->neighbors.push_back(mp[it]);   // ★ (b) JODNA: A' ki list me B'
        }                                   // clone pehle se ho tab bhi edge jodni hai
    }
    return mp[node];                        // start node ka clone = naye graph ka shuru
}
// DFS: recursion + same map -> map me hai? return; nahi -> clone + map -> har nbr recurse + jodo
```

**Milte-julte (mann ho to):** LC-138 Copy List with Random Pointer



████████████████████████████████

#### ── FAMILY: GRAPH-COLOURING / bipartite (2 group me baant sakte? odd-cycle? -> 2-COLOUR BFS) ──

### ▸ IS BIPARTITE (LC-785)

**SAWAAL** Adjacency list wala graph diya hai. Kya saare nodes ko do group me aise baant sakte hain ki har edge ke dono sire alag group me hon? true ya false lautao.

- **e.g.** `[[1,2,3],[0,2],[0,1,3],[0,2]] -> false`
- **kyun:** 0-1-2 triangle: 0 red, 1 blue, 2 dono ka padosi, koi rang nahi bachta
- **aur e.g.** `[[1],[0],[3],[2]] -> true` · `[[1,2],[0,2],[0,1]] -> false`

**SAAR**
```
INPUT: graph[i] = node i ke saare neighbours (adj-list KHUD di hai, banani nahi)
    [[1,3],[0,2],[1,3],[0,2]]  -> true        [[1,2,3],[0,2],[0,1,3],[0,2]] -> false
        0 --- 1                                    0 --- 1
        |     |      square = 4-cycle              | \   |      0-1-2 triangle = odd cycle
        3 --- 2      2 rang ho jaate               3 --- 2

DRY-RUN (triangle 0-1-2):
    node 0 -> rang 0
    padosi node 1, 2, 3 -> rang 1
    node 1 (rang 1) ka padosi node 2 bhi rang 1 -> SAME -> false        (odd cycle pakda gaya)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · graph = [[1,2,3],[0,2],[0,1,3],[0,2]] (sheet band, copy khol, pen utha)
> 1. Graph copy pe bana, color line khud likh (shuru me kya?). Outer loop kis i pe BFS chalayega?
> 2. Har pop ki ek line bhar, jab tak loop khatam na ho ya conflict na mile:
>
> ```
> pop node | color[node] | padosi it | color[it] pehle | kya kiya (rang / theek / conflict)
> ---------+-------------+-----------+-----------------+----------------------------------
>          |             |           |                 |
>          |             |           |                 |
>          |             |           |                 |
> ```
>
> 3. Start pe `color[node] = 0` na likhte to color[0] = -1 rehta: padosi ko `1 - color[node]` se kya rang milta?
> 4. Ab [[1],[0],[3],[2]] pe chala. i=1 pe color[1] pehle se ranga hai: `color[i] == -1` check na ho aur BFS phir chale, to color[1] kya ban jaata, padosi 0 se takraata?
> 5. Kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* BFS shuru me `color[node] = 0` nahi (flip `1 - (-1)` = 2) · outer loop me har node pe BFS (purana rang badal deta)

**CODE**
```cpp
bool BFS(vector<vector<int>> &graph, vector<int> &color, int node) {
    queue<int> q;
    q.push(node);
    color[node] = 0;                        // START ko rang ZAROORI, warna flip galat
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        for (auto &it : graph[node]) {
            if (color[it] == -1) {          // (a) uncolored -> ULTA rang + push
                color[it] = 1 - color[node];   // ★ 0 -> 1, 1 -> 0
                q.push(it);
            }
            else {
                if (color[it] == color[node])   // (b) pehle se rang + SAME = conflict
                    return false;
            }
        }
    }
    return true;                            // is component me conflict nahi
}

bool isBipartite(vector<vector<int>> &graph) {
    int m = graph.size();
    vector<int> color(m, -1);               // -1 = abhi rang nahi (0 aur 1 asli rang)
    for (int i = 0; i < m; i++) {           // ★ har node se: graph disconnected ho sakta
        if (color[i] == -1) {               // -1 check PEHLE: rang wale pe BFS dobara nahi
            if (BFS(graph, color, i) == false)
                return false;               // ek bhi component fail -> poora false
        }
    }
    return true;
}
```

**Milte-julte (mann ho to):** LC-886 Possible Bipartition



████████████████████████████████

#### ── FAMILY: WEIGHTED shortest-path (edges pe weight -> Dijkstra; kam edges != kam weight, BFS kaafi nahi) ──

### ▸ DIJKSTRA

**SAWAAL** n node, bina disha wale weight wale edges {u, v, w} aur ek source diya hai. Source se har node tak pahunchne ka sabse kam kul weight lautao.

- **e.g.** `n=4, edges 0-1(4), 0-2(1), 1-2(2), 1-3(1), 2-3(5), src=0 -> [0,3,1,4]`
- **kyun:** node 1: seedha 4 se sasta 0->2->1 = 3; node 3: 0->2->1->3 = 4 (0->2->3 = 6)
- **aur e.g.** `n=3, edges 0-1(1), 1-2(1), 0-2(5), src=0 -> [0,1,2]` · `n=2, edges 0-1(7), src=1 -> [7,0]`

```
       4
  0 ------- 1
  |       / |
 1|    2/   |1
  |   /     |
  2 ------- 3
       5
kam edge != kam weight: 0->1 seedha 4, ghoom ke 0->2->1 = 3 -> dist = [0,3,1,4]
```

```
MIN-heap {dist, node}: sabse kam dist upar
src = 0

                          {0,0}                {1,2}            {3,1}
                            ^                    ^                ^
        .------.        .---|--.             .---|--.         .---|--.
        | {0,0}|        | {0,0}|             | {1,2}|         | {3,1}|
        '------'        '------'             | {4,1}|         | {4,1}|
                                             '------'         | {6,3}|
                                                              '------'
daala : +{0,0}     phir +{4,1} +{1,2}   phir +{3,1} +{6,3}   phir +{4,3}

          {4,1}      {4,3}      {6,3}
            ^          ^          ^
        .---|--.   .---|--.   .---|--.
        | {4,1}|   | {4,3}|   | {6,3}|
        | {4,3}|   | {6,3}|   '------'
        | {6,3}|   '------'
        '------'
nikla : purana     lo         purana

purana = wt > dist[node], pop karke chhoda
ans = dist [0,3,1,4]
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · n=4, edges 0-1(4), 0-2(1), 1-2(2), 1-3(1), 2-3(5), src=0 (sheet band, copy khol, pen utha)
> 1. adj dono taraf {padosi, weight} khud likh. dist line shuru me kya, src pe kya? heap me pehli entry kya, kis kram me?
> 2. Har pop ki ek line bhar, jab tak heap khaali na ho:
>
> ```
> pop {wt, node} | wt > dist[node]? | padosi: wt + edge < dist[it]? | dist | pq (chhota upar)
> ---------------+------------------+------------------------------+------+-----------------
>                |                  |                              |      |
>                |                  |                              |      |
>                |                  |                              |      |
> ```
>
> 3. Pehli pop {0,0} pe: `>` ki jagah `>=` hota to ye line kya karti? dist line ant me kya bachti?
> 4. Heap me {node, dist} daalte to node 1 (dist 4) aur node 2 (dist 1) me pehle kaun nikalta? node 1 kitni baar khulta?
> 5. Loop khatam pe dist line kya bachi? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* heap me `{node, dist}` (node baar-baar khulta) · stale skip `wt >= dist[node]` (src khud skip, sab INF) · `dist[]` 0 se (relax kabhi sach nahi)

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** visited kyun nahi: dist[] + STALE-skip = visited ka kaam; strict relax -> undirected me bhi loop nahi
> negative weight -> Dijkstra FAIL (dist ghatta rehta) -> Bellman-Ford.

### {node, dist} ULTA likha to (trace)

```
  upar wale e.g. pe:
    {node, dist}:
       0 nikla
       node1 (dist 4) pehle nikla, kyunki node NUMBER chhota -> 4 pakka nahi (asli 3: 0->2->1), node 3 ko 5 bataya
       node2 nikla -> node1 = 3
       node1 DOBARA khula -> node 3 = 4
       = har node kai baar khulta, bade graph pe bahut dheema
    {dist, node}:
       0 nikla
       (1, node2) nikla
       (3, node1) nikla, sirf EK baar, seedha sahi
       (4, node3) nikla -> khatam
```

**CODE**
```cpp
vector<int> dijkstra(int n, vector<vector<int>> &edges, int src) {
    unordered_map<int, vector<pair<int, int>>> adj;
    for (auto &it : edges) {
        int u = it[0];
        int v = it[1];
        int w = it[2];
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});           // undirected DONO taraf
    }
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;   // {dist,node}
    vector<int> dist(n, 1e9);               // INF se: pehla rasta hamesha chhota lage
                                            // ★ sawaal weight 1e9 ke paas de -> tabhi long long + INF = LLONG_MAX
    dist[src] = 0;                          // src khud 0
    pq.push({0, src});
    while (!pq.empty()) {
        int wt = pq.top().first;            // node tak ki dist
        int node = pq.top().second;
        pq.pop();
        // ★ > strictly (>= nahi): taaza entry ka wt == dist[node] hota. >= = src {0,src} khud skip -> sab INF
        if (wt > dist[node])                // STALE skip (sirf > : barabar wala taaza entry)
            continue;
        for (auto &it : adj[node]) {        // it.first = nbr, it.second = EDGE weight (dist[node] NAHI)
            if (wt + it.second < dist[it.first]) {   // ★ RELAX: naya rasta chhota? (< strict: barabar pe
                dist[it.first] = wt + it.second;     //   dobara push bekaar, loop ka khatra)
                pq.push({wt + it.second, it.first}); // pehle dist update, phir push
            }
        }
    }
    return dist;
}
```

**Milte-julte (mann ho to):** LC-743 Network Delay Time · LC-1514 Path with Maximum Probability



████████████████████████████████

### ▸ CHEAPEST FLIGHTS WITHIN K STOPS (LC-787)

**SAWAAL** n shehar, flights {from, to, price} (ek taraf). src se dst sabse sasta kiraya, beech me ZYADA SE ZYADA k stop. Raasta nahi -> -1.

- **e.g.** `n=4, flights 0->1(100), 1->2(100), 2->0(100), 1->3(600), 2->3(200), src=0, dst=3, k=1 -> 700`
- **kyun:** 0->1->3 = 700 (beech me 1 stop). 0->1->2->3 = 400 sasta hai, par beech me 2 stop (1, 2) > k
- **aur e.g.** `n=3, flights 0->1(100), 1->2(100), 0->2(500), src=0, dst=2, k=1 -> 200` · `same, k=0 -> 500`

```
   0 --100--> 1 --600--> 3
   ^          |          ^
  100        100        200
   |          v          |
   +--------- 2 ---------+
  (2->0 = 100, 1->2 = 100, 2->3 = 200)
```

```
queue {stops, node, dist}         dist[] = [0, INF, INF, INF]

nikla {0, 0, 0} -> stops 0 <= 1, chalo
   0->1: 0 + 100 < INF -> dist[1] = 100 -> daala {1, 1, 100}
nikla {1, 1, 100} -> stops 1 <= 1, chalo
   1->2: 100 + 100 < INF -> dist[2] = 200 -> daala {2, 2, 200}
   1->3: 100 + 600 < INF -> dist[3] = 700 -> daala {2, 3, 700}
nikla {2, 2, 200} -> stops 2 > 1 -> continue   (yahin se 2->3 = 400 banta, par 2 stop ho chuke)
nikla {2, 3, 700} -> stops 2 > 1 -> continue

ans = dist[3] = 700
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar DIJKSTRA ka bhai.
- Dijkstra me bas sabse sasta rasta chahiye tha. Yahan ek aur shart kya hai, aur wo shart har entry ke saath kaise chalegi?
- copy pe n=3, 0->1(100), 1->2(100), 0->2(500), src 0, dst 2, k=0 chala: sabse sasta rasta kaunsa, beech me kitne stop? k=0 pe kaunsa bacha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · n=3, flights 0->1(100), 1->2(100), 0->2(500), src=0, dst=2, k=1, phir k=0 (sheet band, copy khol, pen utha)
> 1. adj (sirf ek taraf) khud likh. dist line shuru me kya, src pe kya? q me pehli entry {stops, {node, dist}} kya?
> 2. Har pop ki ek line bhar, jab tak q khaali na ho:
>
> ```
> pop {stops, node, distance} | stops > k? | padosi: distance + edge < dist[v]? | dist | q
> ----------------------------+------------+------------------------------------+------+--
>                             |            |                                    |      |
>                             |            |                                    |      |
>                             |            |                                    |      |
> ```
>
> 3. Ab k=0 pe chala. {1, 1, 100} nikla: `stops > k` check na hota, to dist[2] kya ban jaata? beech me kitne stop the?
> 4. Kiraya `distance` (is entry ki apni dist) me joda, dist[node] me nahi. sheet ke HEAP trace wale input pe {1,2,5} nikla tab dist[2] kya tha? dist[node] jodte to 2->3 kitna banta, wo raasta kitne stop ka?
> 5. Dono k pe dist[dst] kya bacha? Ab neeche code se mila.

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** shart = STOPS ki had, sirf sasta nahi. Queue me har cheez stops +1 se aati, isliye queue apne aap stops ke kram me chalti (level = stops), heap ki zaroorat hi nahi. dist[] sirf faltu push rokta.

### HEAP (dist se) lagaya to kyun toota (trace)

```
  n=4, 0->1(1), 0->2(5), 1->2(1), 2->3(1), src=0, dst=3, k=1  -> sahi jawab 6 (0->2->3)

  heap {dist, node, stops} + Dijkstra jaisa stale skip:
     {0,0,s0} -> daala {1,1,s1}, {5,2,s1}            dist[2] = 5
     {1,1,s1} -> 1->2 = 2 < 5, dist[2] = 2, daala {2,2,s2}
     {2,2,s2} -> stops 2 > 1, chhoda
     {5,2,s1} -> 5 > dist[2] = 2, STALE samajh ke chhoda   <- yahi wala 0->2->3 deta tha
     ans -1   (galat)

  queue {stops, node, dist}:
     {0,0,0} -> daala {1,1,1}, {1,2,5}
     {1,1,1} -> 1->2 = 2 < 5, dist[2] = 2, daala {2,2,2}
     {1,2,5} -> apni dist 5 se: 2->3 = 6, dist[3] = 6   <- queue ki apni dist, dist[2] nahi
     {2,2,2} -> stops 2 > 1, chhoda
     ans 6
```

**CODE**
```cpp
int findCheapestPrice(int n, vector<vector<int>> &flights, int src, int dst, int k)
{
    vector<pair<int, int>> adj[n];
    for (auto &it : flights)
    {
        adj[it[0]].push_back({it[1], it[2]});
    }

    queue<pair<int, pair<int, int>>> q;
    q.push({0, {src, 0}}); // {stops, node, dist}
    vector<int> dist(n, 1e9);
    dist[src] = 0;
    while (!q.empty())
    {
        auto &it = q.front();
        int stops = it.first;
        int node = it.second.first;
        int distance = it.second.second;   // ★ queue wali dist (is raaste ki), dist[node] nahi
        q.pop();

        if (stops > k)                     // ★ k se zyada stop -> aage nahi
        {
            continue;
        }

        for (auto &it : adj[node])
        {
            int v = it.first;
            int adjEdgeDistance = it.second;
            if (distance + adjEdgeDistance < dist[v] && stops <= k)
            {
                dist[v] = distance + adjEdgeDistance;
                q.push({stops + 1, {v, distance + adjEdgeDistance}});
            }
        }
    }

    return dist[dst] == 1e9 ? -1 : dist[dst];
}
```

**Milte-julte (mann ho to):** LC-1928 Minimum Cost to Reach Destination in Time



████████████████████████████████

#### ── FAMILY: DSU / Union-Find (groups / same-set + edges ek-ek MERGE; BFS = pura traverse, DSU = incremental) ──

### ▸ DSU (Union-Find)

**SAWAAL** n node (0 se n-1) aur bina disha wale edges diye hain. Union-Find (DSU) se batao ki kitne alag group hain.

- **e.g.** `n=5, edges=[[0,1],[1,2],[3,4]] -> 2`
- **kyun:** unite 0-1, 1-2 -> ek leader; 3-4 -> doosra leader; parent[i]==i wale 2 bache
- **aur e.g.** `n=4, edges=[[0,1],[2,3],[1,2]] -> 1` · `n=3, edges=[] -> 3`

```
0 --- 1 --- 2        3 --- 4
leader 0              leader 3
parent[i] == i sirf 0 aur 3 ka -> 2 group
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke CONNECTED COMPONENTS ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · n=5, edges=[[0,1],[1,2],[3,4]] (sheet band, copy khol, pen utha)
> 1. parent line aur rnk line shuru me kya? khud likh.
> 2. Har unite ki ek line bhar, jab tak edges khatam na hon:
>
> ```
> unite(x,y) | u_x = find(x) | u_y = find(y) | rnk dekh: kaun kiske neeche | parent | rnk
> -----------+---------------+---------------+-----------------------------+--------+----
>            |               |               |                             |        |
>            |               |               |                             |        |
>            |               |               |                             |        |
> ```
>
> 3. unite(1,2) wali line: `find(1)` ki jagah seedha x = 1 jodte (parent[1] = 2), to find(0) aur find(1) ek hi aate?
> 4. parent = [0,0,1] (2 -> 1 -> 0) maan: find(2) chala. lautte waqt parent[2] me kya likha gaya? `parent[2] == parent[0]` se ek group pata chalta?
> 5. Ant me `find(i) == i` kitne i pe? count kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `unite` me `x`-`y` khud joda (root nahi, group toota) · same group? `parent[x] == parent[y]` (`find(x) == find(y)` chahiye)

**CODE**
```cpp
class DSU {
public:
    vector<int> parent, rnk;                // rnk = tree ki approx height (union-by-rank isi se)
    DSU(int n) {
        parent.resize(n);
        rnk.assign(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;                  // shuru me har node khud apna leader
    }
    int find(int x) {
        if (x == parent[x])
            return x;                       // khud ka parent = ROOT, yahin ruko
        return parent[x] = find(parent[x]); // ★ PATH COMPRESSION: agli baar seedha root
    }
    void unite(int x, int y) {
        int u_x = find(x);                  // ★ ROOT jodo, x-y khud nahi: warna group toot jaata
        int u_y = find(y);
        if (u_x == u_y)
            return;                         // already same set
        if (rnk[u_x] < rnk[u_y])            // UNION BY RANK: chhota bade ke neeche
            parent[u_x] = u_y;
        else if (rnk[u_y] < rnk[u_x])
            parent[u_y] = u_x;
        else {
            parent[u_y] = u_x;
            rnk[u_x]++;                     // barabar rank: jodne se ek level badha
        }
    }
};
// 2 opt (path-compression + union-by-rank) -> find / unite ~O(1)
// same group? -> find(x) == find(y)   (root compare, parent nahi: parent beech ka ho sakta)

int countComponents(int n, vector<vector<int>> &edges) {
    DSU dsu(n);
    for (auto &e : edges)
        dsu.unite(e[0], e[1]);              // har edge -> do node merge
    int count = 0;
    for (int i = 0; i < n; i++)
        if (dsu.find(i) == i)
            count++;                        // sirf root ka parent khud wahi = ek group
    return count;
}
```

**Milte-julte (mann ho to):** LC-684 Redundant Connection · LC-547 Number of Provinces


