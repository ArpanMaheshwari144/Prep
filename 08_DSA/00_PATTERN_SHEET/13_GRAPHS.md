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
> bas 'visited' add karo.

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
          (a) vector<vector<int>> dirs = {{1,0},{-1,0},{0,1},{0,-1}};   // neeche, upar, right, left
              for (auto &d : dirs) { int nr = r + d[0], nc = c + d[1]; ... }
          (b) if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] == ?)   // bounds PEHLE, grid baad:
              //   bahar index pe && pehle hi ruk jaata. HAR grid-Q me; '==?' per-Q (islands/rotting == '1')
```

> [!IMPORTANT]
> **visited HAMESHA (cycle rok) -> push/enter ke waqt mark.**

#### ── AKELA SAWAAL (koi parivaar nahi): single-source traversal (ek source se ek BFS, target mila? koi OUTER-loop nahi) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: ek source se ek BFS.**
> Saancha (tera hi code):
> ```
> adj      adj[u].push_back(v);   adj[v].push_back(u);       (undirected -> dono taraf)
> shuru    q.push(source);   vis[source] = true;
> loop     if (node == destination) return true;             (pop pe check)
>          if (!vis[it]) { vis[it] = true;   q.push(it); }    (push ke saath hi mark)
> ```



████████████████████████████████

### ▸ PATH EXISTS (LC-1971)

**SAWAAL** n node (0 se n-1), bina disha wale (undirected) edges, ek source aur ek destination diye hain. Kya source se destination tak koi rasta hai? true ya false lautao.

- **e.g.** `n=6, edges=[[0,1],[0,2],[3,5],[5,4],[4,3]], src=0, dst=5 -> false`
- **kyun:** 0 ke saath sirf 1,2 jude; 5 alag group {3,4,5} me, beech me koi edge nahi
- **aur e.g.** `n=3, edges=[[0,1],[1,2],[2,0]], src=0, dst=2 -> true` · `n=1, edges=[], src=0, dst=0 -> true`

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
0 --- 1        3 --- 5
|               \   /
2                 4
src 0 ka group {0,1,2}, dst 5 ka group {3,4,5}; beech me koi edge nahi -> false
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye graph bana: n = 3, edges `[[0,1],[1,2],[2,0]]`, src = 0, dst = 2
>
> ```
>   0 ------- 1
>    \       /
>     \     /
>        2
> ```
>
> **Sawaal:** src se edges pe chalte-chalte dst tak pahunch sakte ho? Edge bina disha ki hai: 0-1 ka matlab 0 se 1 bhi, 1 se 0 bhi.
> Jawab true hona chahiye: 0 aur 2 ke beech seedha edge hai.
>
> **Chal, saath chalte hain.** Har edge dono taraf likh (0: 1, 2 · 1: 0, 2 · 2: 1, 0). Queue me src 0.
>
> **pop 0:** dst nahi. Padosi 1 aur 2, dono pehli baar dikhe. Dono queue me: [1, 2].
>
> **pop 1:** dst nahi. Padosi 0 aur 2. 0 abhi-abhi nikla, 2 queue me baitha hai. Dono ko "naya" maan ke phir daaloge? "Pehle aa chuka" kab se maanoge: queue me daalte hi, ya nikalte waqt? Aur 0 ka naam kab likha tha?
>
> **pop 2:** ye dst hai -> true.
>
> **Dekha?** Har padosi pe ek hi sawaal: ye pehle aa chuka ya naya. Wo yaad kis cheez me rakhoge, aur usme naam kab likhoge (src ka bhi)?
> Ab n = 1, edges `[]`, src = dst = 0 soch: 0 ka koi padosi hi nahi. "dst mila?" wali jaanch kahan rakhoge ki ye bhi pakda jaaye?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `vis` pop pe mark, source mark nahi (cycle se dobara push) · `== destination` padosi push karte waqt (src == dst chhoota)
>
> </details>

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



<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: COUNT COMPONENTS  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Number of Islands -> Connected Components -> Max Area of Island.**
> Saancha (tera hi code):
> ```
> islands     if (grid[i][j] == '1') { DFS(grid, i, j, m, n);   count++; }
>             grid[i][j] = '0';   DFS(grid, i + 1, j, m, n);   DFS(grid, i - 1, j, m, n);
>             DFS(grid, i, j + 1, m, n);   DFS(grid, i, j - 1, m, n);
> components  if (!vis[i]) { q.push(i);   vis[i] = true;   count++; }
>             for (auto &it : adj[node])  if (!vis[it]) { vis[it] = true;   q.push(it); }
> max area    if (grid[i][j] == 1)  ans = max(ans, DFS(grid, i, j, m, n));
>             grid[i][j] = 0;   return 1 + left + right + upar + neeche;
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ NUMBER OF ISLANDS (LC-200)

**SAWAAL** Ek grid di hai jisme '1' = zameen aur '0' = paani. Upar, neeche, right, left (4 disha) se jude '1' milke ek island bante hain. Kitne island hain, wo ginti lautao.

- **e.g.** `[[1,1,0],[1,0,0],[0,0,1]] -> 2`
- **kyun:** (0,0),(0,1),(1,0) ek group; (2,2) akela, uske 4 padosi paani; to 2
- **aur e.g.** `[[1,1,1,1,0],[1,1,0,1,0],[1,1,0,0,0],[0,0,0,0,0]] -> 1` · `[[1,0,1,0,1]] -> 3`

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
1 1 0        A A .
1 0 0   ->   A . .
0 0 1        . . B
A aur B do alag tukde (4 disha se jude nahi) -> 2
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye grid bana ('1' = zameen, '0' = paani):
>
> ```
>       c0 c1 c2
>  r0 [ 1  1  0 ]
>  r1 [ 1  0  0 ]
>  r2 [ 0  0  1 ]
> ```
>
> **Sawaal:** island = 1 ka aisa tukda jo upar / neeche / left / right se juda ho (tircha nahi gina). Kitne island?
> Jawab 2 hona chahiye: (0,0), (0,1), (1,0) ek island, aur (2,2) akela doosra.
>
> **Chal, saath chalte hain.** Grid pe r0 se, left se right, har cell dekh.
>
> **cell (0,0):** 1 hai. Naya island, count 1. Isse jude saare 1 dhoondh: right (0,1), neeche (1,0). Teeno ek island.
>
> **cell (0,1):** 1 hai. Par ye to abhi (0,0) wale island me aa chuka. Yahan phir count + 1? Grid dekh ke kaise pata chalega ki ye pehle gina ja chuka?
>
> **cell (0,2), (1,1), (1,2), (2,0), (2,1):** paani, aage.
>
> **cell (2,2):** 1, chaaron taraf paani ya kinara. Naya island, count 2.
>
> **Dekha?** Har 1 pe ek hi sawaal: ye kisi pichhle island me aa chuka, ya naya hai. Alag vis banaoge, ya grid me hi kuch kar doge?
> (0,0) se upar (-1,0) dekhne gaye: grid[-1][0] padhne se pehle kya dekhna hoga? Aur paani wale cell pe pahunch ke rukna hai ya aage?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `grid[i][j] == '0'` bounds se pehle (bahar index padha) · base me `'0'` check nahi (poora grid kha jaata)
>
> </details>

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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
0 --- 1 --- 2        3 --- 4
do tukde, beech me koi edge nahi -> 2
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ISLANDS ka bhai.
- Islands me padosi grid ke 4 khaane the. Yahan grid nahi, padosi kahan se milenge?
- copy pe n=4, edges [[0,1],[2,3]] bana: Islands jaisa outer loop chalao, naya group kab gina?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye graph bana: n = 5, edges `[[0,1],[1,2],[3,4]]`
>
> ```
> 0 --- 1 --- 2        3 --- 4
> ```
>
> **Sawaal:** group = nodes jo edges se aapas me jude hain (seedhe, ya beech wale node se ho ke). Kitne alag group?
> Jawab 2 hona chahiye: {0, 1, 2} aur {3, 4}.
>
> **Chal, saath chalte hain.** Node 0 se 4 tak ek-ek dekh. Har edge dono taraf likh.
>
> **i = 0:** abhi tak kuch nahi dekha. Naya group, count 1. 0 se BFS: 0 -> 1 -> 2 pahunche.
>
> **i = 1:** 1 to i = 0 wale BFS me aa chuka. Yahan count badhega? Yahan se BFS phir chalega?
>
> **i = 2:** wahi baat, aa chuka.
>
> **i = 3:** kisi BFS me nahi aaya. Naya group, count 2. BFS: 3 -> 4.
>
> **i = 4:** aa chuka. Count 2.
>
> **Dekha?** Har i pe ek hi sawaal: ye kisi pichhle BFS me aa chuka? Count aur BFS dono us jaanch ke andar ya bahar?
> Aur i = 0 se BFS shuru kiya: 0 ka naam kab likha, warna 1 pop hone pe padosi 0 kaisa dikhega?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `count++` / BFS `if (!vis[i])` ke bahar (har node gina = n) · start node mark nahi (start dobara q me)
>
> </details>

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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
1 1 0        A A .
1 0 0   ->   A . .      A = 3 cell, B = 1 cell
0 0 1        . . B      kitne island nahi, sabse bade ka SIZE maanga -> 3
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ISLANDS ka bhai.
- Islands me kitne tukde hain wo gina tha. Yahan har tukde ka kya ginna hai, aur DFS ko kya lautana padega?
- copy pe [[1,1],[1,0]] bana: (0,0) se dubaate hue har cell pe kitna juda, ant me kitna aaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye grid bana (1 = zameen, 0 = paani):
>
> ```
>       c0 c1 c2
>  r0 [ 1  1  0 ]
>  r1 [ 1  0  0 ]
>  r2 [ 0  0  1 ]
> ```
>
> **Sawaal:** island ka AREA = us tukde me kitne cell. Sabse bade island ka area chahiye (kitne island, wo nahi). Koi island na ho to 0.
> Jawab 3 hona chahiye: (0,0), (0,1), (1,0) wala island 3 cell, (2,2) wala 1 cell.
>
> **Chal, saath chalte hain.** Islands wala hi dubana, bas ab har DFS batayega: yahan se kitne cell dube.
>
> **cell (0,0):** 1 hai, DFS(0,0). Ise duba diya (0 bana). Neeche (1,0) gaya.
>
> **DFS(1,0):** neeche paani, upar (0,0) ab dub chuka, right paani, left kinara. Chaaron 0 laute. Par (1,0) khud zameen thi. To DFS(1,0) kitna lautaye: chaaron ka jod 0, ya kuch aur?
>
> **DFS(0,1):** (0,0) ka right. Iske chaaron taraf bhi paani, kinara, ya duba hua. DFS(1,0) jaisa hi.
>
> **Wapas DFS(0,0):** neeche se aaya, right se aaya. Island 3 cell ka hai, to DFS(0,0) 3 lautaye, kaise?
>
> **cell (2,2):** akela, area 1. Sabse bada 3.
>
> **Dekha?** Har DFS ek hi sawaal ka jawab deta: is cell se shuru karke kitne cell dube. Chaaron taraf ka jod to aa gaya, ye cell khud kahan gina?
> Aur DFS(0,0) ne upar DFS(-1,0) bulaya: grid[-1][0] padhne se pehle kya dekhna hai?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `grid[i][j] == 0` bounds se pehle (bahar index padha)
>
> `ans = INT_MIN` se shuru kiya (aadat). Area kabhi minus nahi, `ans = 0` hi.
>
> </details>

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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: COUNT COMPONENTS  ────────────</b></p>

<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: MULTI-SOURCE / LEVEL BFS  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Rotting Oranges -> Word Ladder.**
> Saancha (tera hi code):
> ```
> rotting      if (grid[i][j] == 2)  q.push({i, j});   int sz = q.size();   while (sz--)   mins++;
>              if (nR >= 0 && nR < m && nC >= 0 && nC < n && grid[nR][nC] == 1) { grid[nR][nC] = 2;
>              q.push({nR, nC}); }
> word ladder  q.push({beginWord, 1});   st.erase(beginWord);
>              if (st.find(word) != st.end()) { st.erase(word);   q.push({word, steps + 1}); }
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ ROTTING ORANGES (LC-994)

**SAWAAL** Ek grid me 0 = khaali, 1 = taaza santra, 2 = sada santra. Har minute har sada santra apne 4 taraf ke taaze santron ko sada deta hai. Saare santre sadne me kam se kam kitne minute lagenge, wo lautao. Kabhi na sad paayein to -1.

- **e.g.** `[[2,1,1],[1,1,0],[0,1,1]] -> 4`
- **kyun:** min 1: (0,1),(1,0) · min 2: (0,2),(1,1) · min 3: (2,1) · min 4: (2,2); sab sad gaye
- **aur e.g.** `[[2,1,1],[0,1,1],[1,0,1]] -> -1` · `[[0,2]] -> 0`

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
shuru         kis minute me sada
2 1 1         0 1 2
1 1 0   ->    1 2 .
0 1 1         . 3 4
sabse der se sadne wala (2,2) minute 4 pe -> 4
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye grid bana (0 = khaali, 1 = taaza santra, 2 = sada santra):
>
> ```
>       c0 c1 c2
>  r0 [ 2  1  1 ]
>  r1 [ 1  1  0 ]
>  r2 [ 0  1  1 ]
> ```
>
> **Sawaal:** har minute har sada santra apne upar / neeche / left / right ke taaze santre sada deta hai. Saare sadne me kam se kam kitne minute? Koi taaza kabhi na sade to -1.
> Jawab 4 hona chahiye: minute 1 me (0,1), (1,0) · minute 2 me (0,2), (1,1) · minute 3 me (2,1) · minute 4 me (2,2).
>
> **Chal, saath chalte hain.** Saare sade santre ek saath shuru karte hain. Queue me abhi sirf (0,0).
>
> **level 1:** (0,0) nikla. Right (0,1) aur neeche (1,0) taaze -> sade, queue me. Ek minute beeta.
>
> **level 2:** (0,1) nikla: right (0,2) aur neeche (1,1) taaze. Phir (1,0) nikla: right me wahi (1,1). (1,1) ko dono dekh rahe: queue me kitni baar jaaye? Use "sada" kab likhoge ki doosra use dobara na daale?
>
> **level 3, 4:** (0,2) aur (1,1) nikle, (2,1) sada. Phir (2,1) nikla, (2,2) sada.
>
> **level 5:** (2,2) nikla, kisi ko nahi sadaya. Queue khaali. Kitne level chale, aur jawab kitna chahiye? Aur `[[0]]` pe queue shuru se khaali: ek bhi level nahi chala, jawab?
>
> **Dekha?** Ek level = ek minute. Ginti level ke baad badhe ya har santre pe? Aakhri level kisi ko nahi sadata, uska kya karoge ki `[[0]]` jaisa khaali case na toote?
> Aur loop ke baad grid me koi taaza bacha to?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `mins++` `while (sz--)` ke andar (har santra = ek minute) · end me sirf `return mins - 1` (`[[0]]` pe -1) · `grid = 2` pop pe (do baar push)
>
> </details>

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

<details><summary>EXAMPLE (hit -> cog, level-wise) (dry run ke baad khol)</summary>

```
★★ EXAMPLE (yahi yaad -> poora recall flash):  begin=hit, end=cog, dict={hot,dot,dog,lot,log,cog}
    Level 1:  hit
    Level 2:  hot                    (hit->hot)
    Level 3:  dot, lot               (hot->dot, hot->lot)
    Level 4:  dog, log               (dot->dog, lot->log)
    Level 5:  cog == endWord -> 5    [hit hot dot dog cog = 5 WORDS]
```

</details>

<details><summary>TEMPLATE: TERA (steps PAIR me) vs MERA (size-loop) (dry run ke baad khol)</summary>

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

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ROTTING ORANGES ka DOOR ka bhai: sirf "har level = ek kadam" wali ginti same hai. Shuruaat kitni jagah se, aur padosi kaise milenge, dono alag (10-Dec Arpan ne pakda).
- Rotting me padosi grid ke 4 khaane pehle se taiyaar the aur har level = ek minute. Yahan padosi kahin likhe hi nahi: kaun padosi hai, wo kaise dhoondhoge? aur level kya gin raha?
- copy pe a -> c, list = [a,b,c] chala: level 1 me kaun, level 2 me kaun? c kis level pe mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye likh: beginWord = "hit", endWord = "cog", wordList = `["hot", "dot", "dog", "lot", "log", "cog"]`
>
> **Sawaal:** ek kadam = word ka sirf EK akshar badlo, aur naya word list me ho. hit se cog tak sabse chhote raaste me kitne WORD (hit aur cog dono gine)? Raasta na ho to 0.
> Jawab 5 hona chahiye: hit -> hot -> dot -> dog -> cog.
>
> **Chal, saath chalte hain.** Queue me hit. Padosi kahin likhe nahi: har jagah pe 'a' se 'z' rakh ke dekh, list me mila to padosi.
>
> **pop hit:** jagah 0 pe a..z ghumaya: ait, bit, ... zit, koi list me nahi. Ab jagah 1 pe 'o' rakh ke "hot" banana hai. Par word abhi "zit" pada hai: jagah 1 badli to kya banega? Jagah 0 ke baad word ka kya karna tha?
>
> **pop hot:** dot aur lot mile, list se hata ke queue me.
>
> **pop dot, lot:** dog aur log mile. **pop dog:** cog mila. **pop log:** cog to pehle hi list se hat chuka.
>
> **pop cog:** endWord. hit ke saath ginti kitne se shuru ki thi ki yahan 5 aaye?
>
> **Dekha?** Har pop pe ek hi sawaal: is word ke kaun-kaun padosi list me abhi bache hain. Mila to list se hata diya, wahi visited ka kaam.
> Ab "a" -> "c", list `["a", "b", "c"]` soch: "a" khud list me hai. Wo dobara queue me na aaye, iske liye shuru me kya?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `word[i]` restore nahi (word bigad jaata) · `st.erase(beginWord)` nahi (begin dobara q me) · `q.push({beginWord, 0})` (begin bhi ek word)
>
> Grill me pehle backtracking dimaag me aaya. Par kam se kam kadam = level by level = BFS (hit -> hot -> dot ...).
>
> </details>

<details><summary>★ VISITED trick (Arpan) (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **★ VISITED trick (Arpan):** dict-set se word ERASE karo jaise hi use karo -> alag visited-set NAHI chahiye

</details>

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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: MULTI-SOURCE / LEVEL BFS  ────────────</b></p>

<br>
<br>

████████████████████████████████

**★★ OA ME 2 BAAR AAYA (Lenskart, Neuron7) — OA se pehle ek nazar zaroor.**

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: TOPO SORT  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Course Schedule -> Build Order.**
> Saancha (tera hi code):
> ```
> course schedule  queue<int> q;   if (indegree[i] == 0)  q.push(i);   int node = q.front();
>                  indegree[it]--;   if (indegree[it] == 0)  q.push(it);
>                  return ans.size() == numCourses;
> build order      priority_queue<int, vector<int>, greater<int>> pq;
>                  if (indegree[i] == 0)  pq.push(i);   int node = pq.top();
>                  indegree[it]--;   if (indegree[it] == 0)  pq.push(it);
>                  if (ans.size() == n)  return ans;   return {};
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ COURSE SCHEDULE (LC-207)

**SAWAAL** numCourses courses aur prerequisites diye hain, [a, b] ka matlab: a padhne se pehle b padhna zaroori hai. Kya saare course poore kiye ja sakte hain? true ya false lautao.

- **e.g.** `numCourses=2, prereq=[[1,0],[0,1]] -> false`
- **kyun:** 1 ke liye 0 pehle, 0 ke liye 1 pehle = CYCLE; dono ek doosre ka wait karte
- **aur e.g.** `numCourses=2, prereq=[[1,0]] -> true` · `numCourses=3, prereq=[[1,0],[2,1],[0,2]] -> false`

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
0 ----> 1
^       |
+-------+
0 ko 1 chahiye, 1 ko 0 chahiye.
Dono ka indegree 1 hai, kisi ka 0 nahi, isliye koi shuru hi nahi ho sakta -> false
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Do input likh, numCourses = 2 dono me:
> - A: prerequisites `[[1,0]]`
> - B: prerequisites `[[1,0],[0,1]]`
>
> ```
> (0)          (1)          <- dono course, teer tu lagayega
> ```
>
> **Sawaal:** [a, b] ka matlab: a padhne se PEHLE b padhna zaroori. Saare course poore ho sakte? true ya false.
> Jawab: A true (pehle 0, phir 1), B false (0 ko 1 chahiye, 1 ko 0).
>
> **Chal, saath chalte hain.** Teer "pehle wala -> baad wala". Indegree = kisi course ke kitne prereq abhi bache.
>
> **A, teer banate waqt:** [1, 0] padha. Teer 0 -> 1 ya 1 -> 0? Indegree kiska 1 hona chahiye, yaani kise abhi rukna hai? [a, b] me se kaun pehle wala?
>
> **A, shuru:** indegree [0, 1]. Course 0 ka koi prereq nahi, ready, queue me.
>
> **A, pop 0:** padh liya. 0 ka teer 1 pe: 1 ka indegree 0, ab 1 ready. **pop 1:** padh liya. 2 course, 2 padhe.
>
> **B, shuru:** indegree [1, 1]. Kisi ka 0 nahi, queue khaali. Ek bhi course nahi padha.
>
> **Dekha?** Har pop pe ek hi sawaal: kiska aakhri prereq ab poora hua, wo ready. B me koi shuru hi nahi hua.
> To true / false kis ginti se tay karoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `u = it[0]`, `v = it[1]` (ulti disha, indegree galat course pe)
>
> </details>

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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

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

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar COURSE SCHEDULE ka bhai.
- Course Schedule me ready course queue me jis kram me aaye usi kram me nikle. Yahan ready me se kaun pehle nikalna hai?
- copy pe n=4, [3->1, 2->1, 1->0] bana: shuru me ready kaun, unme se pehle kaun banega? 1 kab ready hua?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja. Copy pe likh:** n = 6, `[5->2, 5->0, 4->0, 4->1, 2->3, 3->1]`
>
> ```
> 5 ---> 2 ---> 3 ---> 1
> 5 ---> 0
> 4 ---> 0
> 4 ---> 1
> ```
>
> **Aankh se dekh:** shuru me sirf 4, 5 pe koi shart nahi. Jawab `4 5 0 2 3 1`.
>
> **Ab code ki tarah ek-ek karke chal:** (Course Schedule wala indegree)
>
> ```
> indegree   0:2  1:2  2:1  3:1  4:0  5:0     ready {4, 5}
> 4 bana     0:1  1:1                         ready {5}
> 5 bana     2:0  0:0                         ready {2, 0}   -> agla kaun?
> ```
>
> **Pattern aaya?** Haan -> seedha code likh.
> Nahi -> ye do sawaal copy pe likh:
> 1. 5 ke baad dabbe me 2 aur 0 aaye. Dabba queue hota to agla kaun nikalta, aur poora kram kya banta? Sahi `4 5 0 2 3 1` se mila?
> 2. 1 dabbe me kab aaya? 4 ke baad hi kyun nahi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **min-heap:** `priority_queue<int, vector<int>, greater<int>>`, daalne ka kram bhool ke sabse chhota `top()` pe. Queue hota to `4 5 2 0 3 1` (galat).
> - **1 tab hi** jab 4 AUR 3 dono ban chuke (indegree 0).
> - **`vector<int> ans;` khaali se,** ant me `ans.size() == n` nahi to cycle -> `{}`.
>
> </details>
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `vector<int> ans(n, 0)` + `push_back` (size 2n, hamesha `{}`) · `priority_queue<int>` (max-heap) · `front()` (heap me `top()`)
>
> "4 5 0 1" socha: 1 tab hi aa sakta hai jab 4 AUR 3 dono ho chuke hon. Indegree 0 hone se pehle koi nahi nikalta.
>
> </details>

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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: TOPO SORT  ────────────</b></p>

<br>
<br>

████████████████████████████████

#### ── AKELA SAWAAL (koi parivaar nahi): CLONE / deep-copy (BFS + map purana -> naya; map = cycle-rok + clone-dhundo) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: CLONE = map me clone bana, phir clones JOD.**
> Saancha (tera hi code):
> ```
> seed     mp[node] = clone;   q.push(node);
> banana   if (mp.find(it) == mp.end()) { newClone ...;   mp[it] = newClone;   q.push(it); }
> jodna    mp[curr]->neighbors.push_back(mp[it]);         (clone pehle se ho tab bhi)
> ```

### ▸ CLONE GRAPH (LC-133)

**SAWAAL** Ek juda hua (connected), bina disha wala graph ka ek node diya hai. Poore graph ki nayi copy (deep copy) banao: naye node aur naye neighbours, aur copy ka wahi node lautao.

- **e.g.** `adjList [[2,4],[1,3],[2,4],[1,3]] -> [[2,4],[1,3],[2,4],[1,3]] (sab naye node)`
- **kyun:** square 1-2-3-4-1; har node ka naya clone, aur clone ke neighbours bhi clone hi, purane nahi
- **aur e.g.** `adjList [[]] -> [[]]` · `adjList [] -> []` · `adjList [[2],[1]] -> [[2],[1]]` (sab naye node)

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
purana:  1 --- 2        copy:  1' --- 2'
         |     |               |      |
         4 --- 3               4' --- 3'
copy ke node naye; 1' ke padosi 2', 4' (purane 2, 4 nahi)
```

</details>

<details><summary>SAAR (dry run ke baad khol)</summary>

```
VISUAL (A-B graph):
    original:  A --- B
    (1) clone map me daalo:  mp = { A->A' ,  B->B' }     // naye node, abhi LOOSE (jude nahi)
    (2) clones ko JODO:      A' --- B'                    // mp[A]->neighbors += mp[B]
    => naya deep-copy graph  A'-B'  taiyaar
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye graph bana: adjList `[[2],[1]]` (node 1 ka padosi 2, node 2 ka padosi 1)
>
> ```
> purana:   1 ------- 2
>
> naya:     1'        2'      <- yahan banenge, abhi khaali
> ```
>
> **Sawaal:** DEEP COPY = har node ka NAYA node (1', 2'), aur naye node ki padosi list me bhi NAYE node. Naye graph se koi teer purane graph pe nahi jaana chahiye.
> Jawab: 1' -- 2' (1' ka padosi 2', 2' ka padosi 1'), aur 1' lautao.
>
> **Chal, saath chalte hain.** Ek map: purana -> uska naya. Queue me purane node.
>
> **shuru:** 1 ka clone 1' bana. 1 queue me. 1' ka naam map me likha? Na likha to aage kya hoga, soch.
>
> **pop 1:** padosi 2. 2 ka clone abhi nahi bana -> 2' bana, map me 2 -> 2', 2 queue me. 1' ki list me 2' juda.
>
> **pop 2:** padosi 1. 1 ka clone pehle se bana hai, naya clone nahi chahiye. Par 2' ki list me 1' judna hai ya nahi? Agar 1' map me hota hi nahi, to yahan kya hota?
>
> **queue khaali:** 1' -- 2' taiyaar.
>
> **Dekha?** Har padosi pe do alag kaam: (1) iska clone bana hua hai? nahi to banao (2) curr' ki list me iska clone jodo. Pehla kabhi-kabhi, doosra kab-kab?
> Aur "clone bana hua hai?" map se kaise poochhoge ki poochhne se hi khaali entry na ban jaaye?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> start node ka seed `mp[node] = clone` nahi (doosra clone ban jaata) · check `mp[it]` se (khaali entry ban jaati, `find` se)
>
> Grill (24-Nov): "deep copy" padhte hi LC-138 Copy List with Random Pointer pe chala gaya, "graph" shabd chhoot gaya. Map wali baat sahi thi. Pehle dekh node me `neighbors` hai ya `next + random`.
>
> </details>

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

#### ── AKELA SAWAAL (koi parivaar nahi): GRAPH-COLOURING / bipartite (2 group me baant sakte? odd-cycle? -> 2-COLOUR BFS) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: 2 rang wala BFS.**
> Saancha (tera hi code):
> ```
> bahar    vector<int> color(m, -1);   for (i) if (color[i] == -1) BFS(...);   (graph toota ho sakta)
> shuru    color[node] = 0;
> loop     if (color[it] == -1) { color[it] = 1 - color[node];   q.push(it); }
>          else if (color[it] == color[node]) return false;
> ```

### ▸ IS BIPARTITE (LC-785)

**SAWAAL** Adjacency list wala graph diya hai. Kya saare nodes ko do group me aise baant sakte hain ki har edge ke dono sire alag group me hon? true ya false lautao.

- **e.g.** `[[1,2,3],[0,2],[0,1,3],[0,2]] -> false`
- **kyun:** 0-1-2 triangle: 0 red, 1 blue, 2 dono ka padosi, koi rang nahi bachta
- **aur e.g.** `[[1],[0],[3],[2]] -> true` · `[[1,2],[0,2],[0,1]] -> false`

<details><summary>SAAR (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja. Copy pe likh:** `[[1,3],[0,2],[1,3],[0,2]]` (graph[i] = node i ke padosi)
>
> ```
>   0 ------- 1
>   |         |
>   |         |
>   3 ------- 2
> ```
>
> **Aankh se dekh:** 0, 2 ek rang; 1, 3 doosra rang. Har edge ke dono sire alag. Jawab true.
>
> **Ab code ki tarah ek-ek karke chal:** (color [-1, -1, -1, -1], -1 = abhi koi rang nahi)
>
> ```
> BFS 0 se    0 ko rang ?
> pop 0       padosi 1, 3 bina rang   -> ulta rang 1, queue me
> pop 1       padosi 0 rang 0, alag theek · padosi 2 bina rang -> rang 0
> pop 3       padosi 2 pehle se rang 0, 3 ka rang 1 -> ?
> ```
>
> **Pattern aaya?** Haan -> seedha code likh.
> Nahi -> ye do sawaal copy pe likh:
> 1. 0 ka rang -1 hi chhoda to padosi 1 ka ulta rang `1 - color[0]` kitna aata? 0 ko rang kab doge?
> 2. pop 3 pe padosi 2 pehle se rangeen mila: use naya rang doge, ya sirf milaoge? Kab false bolna hai?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **BFS + color:** shuru node ko `color[node] = 0`, phir har padosi pe teen raaste: bina rang -> `1 - color[node]` + push · alag rang -> theek · SAME rang -> `return false`.
> - **bahar loop:** `for (i) if (color[i] == -1) BFS(...)`, graph tukdon me ho sakta; pehle se rangeen pe dobara BFS nahi.
>
> </details>
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> BFS shuru me `color[node] = 0` nahi (flip `1 - (-1)` = 2) · outer loop me har node pe BFS (purana rang badal deta)
>
> </details>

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



<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: WEIGHTED SHORTEST PATH  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Dijkstra -> Cheapest Flights Within K Stops.**
> Saancha (tera hi code):
> ```
> dijkstra  pq.push({0, src});   if (wt > dist[node])  continue;
>           if (wt + it.second < dist[it.first]) { dist[it.first] = wt + it.second;
>           pq.push({wt + it.second, it.first}); }
> flights   q.push({0, {src, 0}});   if (stops > k)  continue;
>           if (distance + adjEdgeDistance < dist[v] && stops <= k)
>           { dist[v] = distance + adjEdgeDistance;
>           q.push({stops + 1, {v, distance + adjEdgeDistance}}); }
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".

### ▸ DIJKSTRA

**SAWAAL** n node, bina disha wale weight wale edges {u, v, w} aur ek source diya hai. Source se har node tak pahunchne ka sabse kam kul weight lautao.

- **e.g.** `n=4, edges 0-1(4), 0-2(1), 1-2(2), 1-3(1), 2-3(5), src=0 -> [0,3,1,4]`
- **kyun:** node 1: seedha 4 se sasta 0->2->1 = 3; node 3: 0->2->1->3 = 4 (0->2->3 = 6)
- **aur e.g.** `n=3, edges 0-1(1), 1-2(1), 0-2(5), src=0 -> [0,1,2]` · `n=2, edges 0-1(7), src=1 -> [7,0]`

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye graph bana (edge pe number = weight), n = 4, src = 0:
>
> ```
>        4
>   0 ------- 1
>   |       / |
>  1|    2/   |1
>   |   /     |
>   2 ------- 3
>        5
> ```
>
> **Sawaal:** src se har node tak sabse KAM kul weight (raaste ke saare edge ka jod). Kam edge wala raasta zaroori nahi sasta ho.
> Jawab `[0, 3, 1, 4]` hona chahiye: node 1 tak 0 -> 2 -> 1 = 3 (seedha 4 se sasta), node 3 tak 0 -> 2 -> 1 -> 3 = 4.
>
> **Chal, saath chalte hain.** dist line = abhi tak ka sabse sasta. dist[0] = 0, baaki abhi koi raasta nahi mila (kis number se bharoge, soch). Ek dabba jisme se sabse kam dist wali entry pehle nikle.
>
> **pop (dist 0, node 0):** padosi 1 tak 0 + 4 = 4, padosi 2 tak 0 + 1 = 1. Dono sabse saste, dabbe me.
>
> **agla pop:** dabbe me (4, node 1) aur (1, node 2). Pehle kaun nikalna chahiye? Node 1 ki 4 abhi pakki hai?
>
> **pop (1, node 2):** 2 se 1 tak 1 + 2 = 3, pehle wale 4 se sasta: dist[1] = 3, dabbe me. 2 se 3 tak 1 + 5 = 6.
>
> **pop (3, node 1):** 1 se 3 tak 3 + 1 = 4, 6 se sasta: dist[3] = 4. Dabbe me abhi (4, node 1) bhi pada hai.
>
> **pop (4, node 1):** node 1 ki dist ab 3 hai, ye entry purani. Isse aage chaloge? Aur pehli pop (0, node 0) bhi to dist[0] ke barabar thi: "purani" ki jaanch barabar pe bhi lagti to src hi chhoot jaata?
>
> **Dekha?** Har pop pe do sawaal: ye entry taazi hai ya purani, aur padosi ko sasta raasta mila? Dabbe me pair kis kram me rakhoge ki sabse kam dist upar aaye?
> Aur dist line kis se bharoge ki pehla mila raasta hamesha "sasta" lage?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> heap me `{node, dist}` (node baar-baar khulta) · stale skip `wt >= dist[node]` (src khud skip, sab INF) · `dist[]` 0 se (relax kabhi sach nahi)
>
> Undirected graph me sirf `adj[u]` me daala, `adj[v]` me nahi ("ohhhh shit"). Haath se trace kiya tab pakda.
>
> </details>

<details><summary>PEHCHAAN / SAAR (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** visited kyun nahi: dist[] + STALE-skip = visited ka kaam; strict relax -> undirected me bhi loop nahi
> negative weight -> Dijkstra FAIL (dist ghatta rehta) -> Bellman-Ford.

</details>

<details><summary>{node, dist} ULTA likha to (trace) (dry run ke baad khol)</summary>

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

</details>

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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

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

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar DIJKSTRA ka bhai.
- Dijkstra me bas sabse sasta rasta chahiye tha. Yahan ek aur shart kya hai, aur wo shart har entry ke saath kaise chalegi?
- copy pe n=3, 0->1(100), 1->2(100), 0->2(500), src 0, dst 2, k=0 chala: sabse sasta rasta kaunsa, beech me kitne stop? k=0 pe kaunsa bacha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja. Copy pe likh:** n = 4, src = 0, dst = 3, k = 1
>
> ```
>   0 --100--> 1 --600--> 3
>   ^          |          ^
>  100        100        200
>   |          v          |
>   +--------- 2 ---------+
> ```
>
> **Aankh se dekh:** 0 -> 1 -> 2 -> 3 = 400 sasta, par beech me 2 stop (1, 2) > k. 0 -> 1 -> 3 = 700, beech me 1 stop. Jawab 700.
>
> **Ab code ki tarah ek-ek karke chal:** (queue {stops, node, kiraya}, dist [0, INF, INF, INF])
>
> ```
> nikla {0, 0, 0}     0->1 = 100              -> daala {1, 1, 100}
> nikla {1, 1, 100}   1->2 = 200, 1->3 = 700  -> daala {2, 2, 200}, {2, 3, 700}
> nikla {2, 2, 200}   yahan se 2->3 = 400 banta -> ?
> ```
>
> **Pattern aaya?** Haan -> seedha code likh.
> Nahi -> ye do sawaal copy pe likh:
> 1. {2, 2, 200} nikla: ise aage chalne doge? Kis cheez se rokoge?
> 2. Queue me entries kis kram me nikli: sabse saste kiraye ke, ya stops ke? Heap (sabse sasta pehle) chahiye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`if (stops > k) continue;`** {2, 2, 200} yahin rukta, 400 wala raasta nahi banta.
> - **plain queue, heap nahi:** har entry stops + 1 se aati, queue apne aap stops ke kram me. Kiraya jodo entry ki apni dist se, `dist[node]` se nahi.
> - Arpan (29-Nov): "stops +1 me hi aata, priority queue ka koi matlab nahi, hum distance nahi rakh rahe. Distance pe chalo to priority queue usko rakhne se mana kar deta."
>
> </details>
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> Pehli baar (29-Nov) 11/11, par code LeetCode se uthaya tha, phir dry run maanga.
>
> Darr (7-Dec): "priority queue ki jagah queue laga dun, ya k stops me kuch aur laga dun." Pehchaan: stops ki had = queue, sirf sasta = Dijkstra heap.
>
> </details>

<details><summary>PEHCHAAN / SAAR (dry run ke baad khol)</summary>

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** shart = STOPS ki had, sirf sasta nahi. Queue me har cheez stops +1 se aati, isliye queue apne aap stops ke kram me chalti (level = stops), heap ki zaroorat hi nahi. dist[] sirf faltu push rokta.

</details>

<details><summary>HEAP (dist se) lagaya to kyun toota (trace) (dry run ke baad khol)</summary>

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

</details>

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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: WEIGHTED SHORTEST PATH  ────────────</b></p>

<br>
<br>

████████████████████████████████

#### ── AKELA SAWAAL (koi parivaar nahi): DSU / Union-Find (groups / same-set + edges ek-ek MERGE; BFS = pura traverse, DSU = incremental) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, alag family: DSU.** Groups banane hain, edge ek-ek aati hai aur do group jodti hai.
> Saancha (tera hi code):
> ```
> shuru    parent[i] = i;                                 (har node khud apna leader)
> find     if (x == parent[x]) return x;   return parent[x] = find(parent[x]);
> unite    int u_x = find(x);   int u_y = find(y);   if (u_x == u_y) return;
>          if (rnk[u_x] < rnk[u_y]) parent[u_x] = u_y;      (chhota bade ke neeche)
>          barabar rank -> parent[u_y] = u_x;   rnk[u_x]++;
> ginti    if (dsu.find(i) == i) count++;                 (sirf root apna parent khud)
> ```

### ▸ DSU (Union-Find)

**SAWAAL** n node (0 se n-1) aur bina disha wale edges diye hain. Union-Find (DSU) se batao ki kitne alag group hain.

- **e.g.** `n=5, edges=[[0,1],[1,2],[3,4]] -> 2`
- **kyun:** unite 0-1, 1-2 -> ek leader; 3-4 -> doosra leader; parent[i]==i wale 2 bache
- **aur e.g.** `n=4, edges=[[0,1],[2,3],[1,2]] -> 1` · `n=3, edges=[] -> 3`

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
0 --- 1 --- 2        3 --- 4
leader 0              leader 3
parent[i] == i sirf 0 aur 3 ka -> 2 group
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke CONNECTED COMPONENTS ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** n = 5, edges `[[0,1],[1,2],[3,4]]`. Neeche do line bana:
>
> ```
> node   :  0  1  2  3  4
> parent :  0  1  2  3  4     (shuru me har node khud apna leader)
> rnk    :  0  0  0  0  0
> ```
>
> **Sawaal:** edges se jude nodes ek group. Kitne group? DSU me har group ka ek LEADER (root): har node ka parent uske upar wala, aur root ka parent khud wahi.
> Jawab 2 hona chahiye: {0, 1, 2} aur {3, 4}.
>
> **Chal, saath chalte hain.** Har edge pe unite. Chhoti rnk wala bade ke neeche; barabar ho to y wala x wale ke neeche, aur x wale ki rnk + 1.
>
> **unite(0,1):** 0 aur 1 dono khud leader, rnk barabar. 1 ko 0 ke neeche. parent [0, 0, 2, 3, 4], rnk[0] = 1.
>
> **unite(1,2):** 1 ko 2 se jodna. Seedha 1 ko 2 ke neeche laga do (parent[1] = 2)? Tab 0 kahan gaya, 0 aur 2 ek group dikhte? Kise kiske neeche lagana chahiye?
>
> **unite(3,4):** 3 aur 4 dono khud leader, 4 ko 3 ke neeche.
>
> **ek group?** maan lo parent [0, 0, 1] hai (2 -> 1 -> 0). `parent[2] == parent[0]` kya kehta? 2 aur 0 ek group ke hain ya nahi?
>
> **Dekha?** Har unite aur har "ek group?" pe ek hi sawaal: is node ka asli leader kaun. Wo kaise nikaaloge, aur raaste me jo node chadhe unhe agli baar ke liye kya likh doge?
> Aur ant me group kaise ginoge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> `unite` me `x`-`y` khud joda (root nahi, group toota) · same group? `parent[x] == parent[y]` (`find(x) == find(y)` chahiye)
>
> </details>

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


