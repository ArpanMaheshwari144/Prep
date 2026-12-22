## PATTERN 13 — GRAPHS (BFS/DFS + visited)

> [!CAUTION]
> ## Arpan bhai, ye GRAPHS hai.
>
> Tera hi kehna (13-Dec): graph me sab BFS hi hai. Components, bipartite, rotting, flights, Dijkstra, sab uske roop. DSU apni alag cheez.
>
> **Yaad hai?** Lenskart (11-Oct) aur Neuron7 (29-Nov), dono OA me topo sort aaya, aur dono baar tune turant pehchana.

<br>

---

<br>

**GRAPH KA NAKSHA: sab BFS ka hi roop** (queue + visited)

```
                                   BFS  (queue + visited)
                                    |
   ------------------------------------------------------------------------------
   |                  |                  |                   |                  |
 VISITED            RANG               LEVEL               DISTANCE           INDEGREE
 dekha ya nahi?     do rang: 0 / 1     sz = ek round       sabse sasta        jis pe 0 teer
 (true / false)     padosi ulta rang   (ek minute / step)  pehle nikle        aate, wo pehle
   |                  |                  |                   |                  |
 Path Exists        Bipartite          Rotting Oranges     Dijkstra           Course Schedule
 Components                            Word Ladder         Flights            Build Order
 Clone Graph
 (map = visited)
```

- **Islands / Max Area:** DFS se likhe, par wahi chaal: har andekhe pe naya traversal.
- **Flights:** heap nahi, queue + stops.
- **DSU:** ALAG algorithm (parent + rank), BFS nahi.

<br>

---

<br>

**Is file ke upar:** KAB · tree se graph · BFS ya DFS (RUK) · input kaise · outer loop (sabse badi trick) · BFS / DFS code · visited kab · level BFS · grid ke padosi

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** edges / adjacency list / grid diya · "kitne group?" · "A se B pahunch sakte?" · "kam se kam kitne step?"

<br>

---

<br>

> [!IMPORTANT]
> **BROAD IDEA:** graph = nodes + edges. TREE bhi ek graph hai (special) -> Graph = Tree + 2 cheez:
>
> (1) CYCLE ho sakti -> VISITED chahiye (warna A->B->C->A infinite loop)
>
> (2) pointers ki jagah ADJACENCY LIST.
>
> **TREE se transfer:** BFS = queue (level-order jaisa) · DFS = recursion (left/right ki jagah adj[node]). bas 'visited' add karo.
>
> **visited HAMESHA (cycle rok) -> push/enter ke waqt mark.**

<br>

---

<br>

### BFS ya DFS? (pehle ye dekho)

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **BFS ya DFS? Tasveer pehle** (14-Dec tune dono ulte bol diye the, isliye ye dabba):
>
> $\color{orange}{\textbf{BFS = LEHAR / makdi ka jaala.}}$ Paani me pathar: pehle paas wale, phir unke paas wale. Pehle chhota, phir bada hota jaata, kyunki queue me har baari agla level. Queue me daalo, nikalo.
>
> $\color{lime}{\textbf{DFS = EK GALLI.}}$ Ek raasta pakdo, jahan tak ja sako jao, deewar aayi to laut ke agli galli. Recursion (ya apne stack se).
>
> **Batti kab jale (teen bucket):**
> 1. **"Kam se kam step / minute / kadam"** aur raaste pe weight nahi -> **BFS, aankh meech ke** (level-order). Lehar jis level pe pehli baar pahunchi wahi sabse chhota; DFS pehla mila raasta deta, chhota nahi. (rotting oranges, word ladder)
> 2. **"Kitne tukde / sabse bada tukda / A se B pahunch sakte?"** -> **dono chalte**, bas poora group ghoomna hai, order se farak nahi. Likhna chhota = **DFS**. Jude hue hisse ki shape kaisi bhi ho (seedhi, ya L / T letter jaisi mudi hui), sab gin leta. (grid: islands, max area of island · graph: path exists, connected components, clone graph, cycle (dosti wala graph))
> 3. **Saare raaste ghoomne hain** (ant tak jao, laut ke doosra) -> **sirf DFS**. (tree: inorder / preorder / postorder, diameter, max path sum, height · backtrack: subsets, permutations, combinations, combination sum · grid me raasta: word search) Har recursion DFS nahi: binary search / merge sort recursion hain par raaste nahi ghoomte.
>
> **Ek hi sawaal poochh:** isme sabse kam kadam maange hain? $\color{orange}{\textbf{Haan -> BFS.}}$ $\color{lime}{\textbf{Nahi -> DFS}}$ (aasaan hai).
>
> **CYCLE:** dosti (dono taraf, A — B) = BFS / DFS, bas jahan se aaye (parent) usko cycle mat gino · teer (ek taraf, Maths -> Physics) = Kahn's (indegree), saare na nikle to cycle (Course Schedule).

**DFS NAHI LAGTA:**
1. **SEEDHI DEEWAR wali shape** (rectangle / square, sirf 1 se bhara) -> maximal rectangle = har row histogram (**STACK**, 06_STACK). DFS kone pe mud ke L / T letter jaisi mudi hui shape bhi gin leta:
   ```
   1 0 1 0 0
   1 0 1 1 1        DFS   = 13  (saare jude 1, mude hue kone samet)
   1 1 1 1 1        jawab = 6   (beech ki 2 row x 3 col, poora bhara rectangle)
   1 0 0 1 0
   ```
2. **WEIGHT wala sabse chhota raasta** -> **Dijkstra** (min-heap).
3. **ORDER chahiye** (pehle ye, phir wo) / teer wale graph me cycle -> **topo sort** Kahn's (BFS + indegree). (DFS se bhi banta, par folder me Kahn's)

<br>

---

<br>

### INPUT-FORM pehchano (pehle ye -- kab adj-list banani, kab NAHI):

`unordered_map<int, vector<int>> adj;` (ya `vector<int> adj[n];`)
- **edges[] + undirected** -> `adj[u]+=v; adj[v]+=u;` **DONO taraf** (path-exists, CC, dijkstra{v,w})
- **edges[] + directed** -> sirf `adj[u]+=v;` + `indegree[v]++` (course-schedule / topo)
- **GRID (2D) diya** -> **adj-list NAHI** -> padosi = 4-dir `dirs`, cell khud node (islands, rotting, max-area)
- **graph[] / node.neighbors already** -> build SKIP, seedha traverse (bipartite, clone-graph)

<br>

---

<br>

### DECISION-GUIDE (koi graph-Q se pehle):

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Q1 OUTER-LOOP chahiye? (SABSE bada -- yehi trick)**
>
> kitne group / poora graph / disconnected -> HAAN · ek source -> target / ek hi component -> NAHI: sirf source se EK traversal (Path-Exists). Poora neeche Q1 me.
>
> **Aasaan shabdon me:** "kitne group / toota graph" -> har andekhe node pe naya traversal. "ek source se target" -> ek hi traversal.

```cpp
for (i : all nodes)  if (!vis[i]) { count++; BFS(i); }   // sirf unvisited pe: naya group (CC, Islands)
```

<br>

---

<br>

**Q2 code: BFS aur DFS saath-saath** (kab kaunsa = upar RUK dabba)

```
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
```

GRID pe: adj[node] ki jagah 4-direction (Q3 dirs); visited = cell ko SINK ('0'/'2').

<br>

> [!WARNING]
> <details open><summary><b>COPY PE CHALAO (poore pattern ke liye)</b></summary>
>
> - BFS me nishaan (visited) kab lagaye: triangle 0-1-2 (0-1, 1-2, 2-0), 0 se BFS. queue aur vis ki line bana. pehle vis NIKAALTE waqt laga ke dry run kar: 1 nikla tab 2 ka vis kya tha, 2 queue me kitni baar gaya? ab DAALTE waqt laga ke wahi kar: 2 kitni baar gaya? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> ★ EDGE (BFS grid / word ladder): visited ANDAR DAALTE waqt mark karo, nikaalte waqt nahi
> (warna ek node kai baar queue me).
>
> </details>
>
> </details>

<br>

---

<br>

**Q2b BFS ke ANDAR: PLAIN ya LEVEL-ORDER?** (rotting me chhoota tha)
- "reach / connected / count / islands" -> **PLAIN BFS** (level-count nahi)
- "kitne STEPS / MINUTES / shortest-dist" -> **LEVEL-ORDER**, ek queue-size snapshot = ek level = ek step:
```
     while (!q.empty()) { int sz = q.size(); while (sz--) { ... push nbrs } steps++; }
```
**sz pehle pakdo; steps++ level ke baad, andar nahi** (rotting, min-steps-in-grid, word-ladder)

<br>

---

<br>

**Q3 neighbours kaise?** edges -> adj[node] · grid -> 2 TRICK (ratta, apne aap nahi aate):

```
          (a) vector<vector<int>> dirs = {{1,0},{-1,0},{0,1},{0,-1}};   // neeche, upar, right, left
              for (auto &d : dirs) { int nr = r + d[0], nc = c + d[1]; ... }
          (b) if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] == ?)   // bounds PEHLE, grid baad:
              //   bahar index pe && pehle hi ruk jaata. HAR grid-Q me; '==?' per-Q (islands/rotting == '1')
```

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): single-source traversal (ek source se ek BFS, target mila? koi OUTER-loop nahi) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: ek source se EK BFS, bahar koi loop nahi.**
> Khaas lines:
> ```
> Find if Path Exists in Graph (LC-1971)
> adj[u].push_back(v);
> adj[v].push_back(u);                               (undirected -> dono taraf)
> q.push(source);
> vis[source] = true;
> while (!q.empty()) {
>     int node = q.front();
>     q.pop();
>     if (node == destination)                       (pop ke theek baad)
>         return true;
>     for (auto &it : adj[node]) {
>         if (!vis[it]) {
>             vis[it] = true;                        (push ke saath hi mark)
>             q.push(it);
>         }
>     }
> }
> return false;                                      (queue khaali, destination nahi mila)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **CHECK KA JAAL:** `destination mila?` padosi PUSH karte waqt poochha.
>
> **Raasta:** test case: n = 1, edges = [], source = 0, destination = 0   (sahi true)
> ```
> 0 push hua         queue = [0]
> 0 nikla            queue khaali, 0 ka koi padosi nahi
> loop khatam        return false   (GALAT)
> ```
>
> - Padosi push karte waqt wala check kitni baar chala?
> - Check pop ke theek baad hota to 0 nikalte hi kya lautata?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Ek baar bhi nahi. Koi padosi push hi nahi hua.
> - true, kyunki 0 hi destination hai.
> - Isliye node NIKAALTE hi, pop ke theek baad: `if (node == destination) return true;`
>
> </details>

### ▸ FIND IF PATH EXISTS IN GRAPH (LC-1971)

**SAWAAL**

n node (0 se n-1), bina disha wale (undirected) edges, ek source aur ek destination diye hain.
Kya source se destination tak koi rasta hai? true ya false lautao.

**Example 1**
```
Input:  n = 6, edges = [[0,1],[0,2],[3,5],[5,4],[4,3]], source = 0, destination = 5
Output: false
Kyun:   0 ke saath sirf 1, 2 jude hain: group {0, 1, 2}.
        5 doosre group {3, 4, 5} me hai.
        dono group ke beech koi edge nahi, to 0 se 5 tak koi rasta nahi.
```

**Example 2**
```
Input:  n = 3, edges = [[0,1],[1,2],[2,0]], source = 0, destination = 2
Output: true
Kyun:   edge [2,0] seedha 0 aur 2 ko jodta hai (bina disha ka, dono taraf chalta). Rasta hai.
```

**Example 3**
```
Input:  n = 1, edges = [], source = 0, destination = 0
Output: true
Kyun:   source aur destination ek hi node hai. Wahin khade ho, pahunch gaye.
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (edge bina disha ki: 0-1 matlab 0 se 1 bhi, 1 se 0 bhi)
>
> ```
> n = 3, edges [[0,1],[1,2],[2,0]], src = 0, dst = 2
>
>   0 ------- 1
>    \       /
>     \     /
>        2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 0 aur 2 ke beech seedha edge   ->  true
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> adj     0: 1, 2   1: 0, 2   2: 1, 0          queue: [0]
> pop 0   dst ? nahi   padosi 1, 2 naye        -> queue [1, 2]
> pop 1   dst ? nahi   padosi 0 (nikal chuka), 2 (queue me)   -> dobara daaloge?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. "Pehle aa chuka" kis cheez me yaad rakhoge, aur naam kab likhoge: queue me daalte hi ya nikalte waqt? Aur 0 (src) ka naam kab?
> 2. pop 2 pe dst mila. "dst mila?" wali jaanch pop pe rakhoge ya padosi push karte waqt?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **BFS + `vis`:** har padosi pe ek hi sawaal, pehle aa chuka ya naya.
> - **push ke saath hi mark, src bhi:** warna cycle se 0 phir push, aur ek node queue me do baar.
> - **`== dst` pop pe:** tab n = 1, edges `[]`, src = dst = 0 bhi pakda jaata (0 ka koi padosi hi nahi).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: COUNT COMPONENTS  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 4 sawaal EK HI PARIVAAR ke: Number of Islands (LC-200) -> Number of Connected Components in an Undirected Graph (LC-323) -> Is Graph Bipartite? (LC-785) -> Max Area of Island (LC-695).** Dil sabka: bahar loop har ANDEKHE pe ek naya traversal.
>
> Dhaancha = Number of Islands (tera hi code):
> ```
> for (int i = 0; i < m; i++) {
>     for (int j = 0; j < n; j++) {
>         if (grid[i][j] == '1') {                   (andekha)
>             DFS(grid, i, j, m, n);
>             count++;                               (naya island)
>         }
>     }
> }
> return count;
>
> DFS:  if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] == '0')
>           return;                                  (grid ke bahar ya paani: ruko)
>       grid[i][j] = '0';                            (dekh liya)
>       DFS(grid, i + 1, j, m, n);
>       DFS(grid, i - 1, j, m, n);
>       DFS(grid, i, j + 1, m, n);
>       DFS(grid, i, j - 1, m, n);
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Number of Islands, LC-200 · Max Area of Island, LC-695):** base me `grid[i][j] == '0'` bounds se PEHLE likha tha.
>
> **Raasta:** (0,0) pe khade ho, upar gaye: `DFS(grid, -1, 0, m, n)`.
>
> - Galat wali line ne sabse pehle kaunsa cell padha?
> - Bounds pehle hote to `i < 0` pe kya hota?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `grid[-1][0]` padha. Ye array ke bahar hai, crash.
> - `i < 0` sach hote hi `||` wahin ruk jaata, grid padha hi nahi jaata.
> - Isliye bounds pehle, `grid[i][j] == '0'` sabse baad me.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Number of Islands, LC-200):** base me `'0'` wala check hi nahi tha.
>
> **Raasta:** grid `[[1,0,1]]`, sahi 2. (0,0) se right gaye, (0,1) paani hai.
>
> - Bina check ke (0,1) pe ruke?
> - (0,2) wala doosra island bacha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi ruke, aage (0,2) tak pahunch gaye.
> - Nahi bacha, use bhi kha gaye.
> - Upar se (0,1) aur (0,2) ek doosre ko bulaate rehte, DFS kabhi rukta nahi.
> - Isliye base me `grid[i][j] == '0'` pe return.
>
> </details>
>
> Ab har sawaal me sirf "kya badla":
> ```
> Number of Connected Components in an Undirected Graph (LC-323)            <- grid nahi, adj; DFS ki jagah BFS
>     adj[u].push_back(v);
>     adj[v].push_back(u);                           (undirected -> dono taraf)
>     for (int i = 0; i < n; i++) {
>         if (!vis[i]) {
>             q.push(i);
>             vis[i] = true;
>             count++;
>             while (!q.empty()) {                   (Path Exists wala BFS, bas destination check nahi)
>                 int node = q.front();
>                 q.pop();
>                 for (auto &it : adj[node]) {
>                     if (!vis[it]) {
>                         vis[it] = true;
>                         q.push(it);
>                     }
>                 }
>             }
>         }
>     }
>     return count;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Number of Connected Components, LC-323):** `count++` ko `if (!vis[i])` ke BAHAR likha tha.
>
> **Raasta:** n = 4, edges `[[0,1],[2,3]]`, sahi 2. i = 0 ke BFS ne 1 ko bhi mark kar diya.
>
> - Ab i = 1 pe ungli. Count badhna chahiye?
> - Naya BFS kis-kis i se chala?
> - Bahar likha to count kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi badhna, 1 dekha hua hai.
> - Sirf i = 0 aur i = 2 se. Sahi count 2.
> - 4 aaya, har i pe badh gaya. Isliye `count++` `if (!vis[i])` ke ANDAR.
>
> </details>
>
> ```
> Is Graph Bipartite? (LC-785)                       <- Components hi, vis ki jagah RANG
>     adj nahi banana, `graph` khud adj hai
>     bahar loop, har i pe:
>         if (color[i] == -1) {                      (-1 = andekha)
>             if (BFS(graph, color, i) == false)
>                 return false;                      (ek group fail = poora fail)
>         }
>     loop ke baad:  return true;
>
>     BFS ke andar:
>         q.push(node);
>         color[node] = 0;                           (shuru wale ko rang)
>         while (!q.empty()) {
>             int node = q.front();
>             q.pop();
>             for (auto &it : graph[node]) {
>                 if (color[it] == -1) {
>                     color[it] = 1 - color[node];   (padosi ko ulta rang)
>                     q.push(it);
>                 }
>                 else {
>                     if (color[it] == color[node])  (NAYA: dekha hua bhi milao)
>                         return false;
>                 }
>             }
>         }
>         return true;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Is Graph Bipartite, LC-785):** "do team, jhagde wale alag" sun ke DSU bol diya (7-Oct aur 19-Oct, do baar).
>
> **Raasta:** edge 0-1 pe ungli rakho.
>
> - DSU 0 aur 1 ko SAME group me daalega ya ALAG?
> - Sawaal 0 aur 1 ko SAME team me chahta ya ALAG?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - SAME. DSU jude hue ko ek group me daalta.
> - ALAG. Isliye do rang wala BFS.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Is Graph Bipartite, LC-785):** bahar loop me HAR node pe BFS chala diya, `color[i] == -1` dekha nahi.
>
> **Raasta:** chaukor `[[1,3],[0,2],[1,3],[0,2]]`, sahi true. i = 0 ka BFS ho gaya.
>
> ```
> node  :  0   1   2   3
> rang  :  0   1   0   1
> ```
>
> Ab i = 1 pe BFS dobara chala:
>
> - Shuru me 1 ka rang kya ban gaya?
> - Uske padosi 0 ka rang kya hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 se 0 ho gaya, kyunki BFS shuru wale ko 0 deta.
> - Wo bhi 0. Same rang mila, galat false.
> - Isliye BFS sirf `color[i] == -1` pe. Rang wale pe dobara nahi.
>
> </details>
>
> ```
> Max Area of Island (LC-695)                        <- Islands hi, count ki jagah AREA lautao
>     int ans = 0;                                   (island hi nahi -> 0)
>     if (grid[i][j] == 1)                           (yahan number 1 / 0, '1' nahi)
>         ans = max(ans, DFS(grid, i, j, m, n));
>     loop ke baad:  return ans;
>     DFS base:  return 0;                           (bahar ya paani ka area 0)
>     DFS ant:   return 1 + left + right + upar + neeche;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Max Area of Island, LC-695):** `ans = INT_MIN` se shuru kiya (aadat).
>
> **Raasta:** grid `[[0]]`, sahi 0. Koi 1 hai hi nahi.
>
> - `max` wali line chali?
> - Ant me kya lauta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi chali.
> - INT_MIN hi laut gaya.
> - Area kabhi minus nahi hota, isliye `ans = 0` se shuru.
>
> </details>
>
> Copy pe likh: n = 4, edges `[[0,1],[2,3]]`. Bipartite me kisko kaunsa rang?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> BFS 0 se          0 ka rang 0
>                   1 ka rang 1
> naya BFS 2 se     2 ka rang 0
>                   3 ka rang 1
> ```
>
> </details>

### ▸ NUMBER OF ISLANDS (LC-200)

**SAWAAL**

Ek grid di hai jisme '1' = zameen aur '0' = paani.
Upar, neeche, right, left (4 disha) se jude '1' milke ek island bante hain.
Kitne island hain, wo ginti lautao.

**Example 1**
```
Input:  grid = [[1,1,0],[1,0,0],[0,0,1]]
Output: 2
Kyun:   1 1 0
        1 0 0
        0 0 1
        (0,0), (0,1), (1,0) aapas me jude: ek island.
        (2,2) akela, uske 4 padosi paani: doosra island. Kul 2.
```

**Example 2**
```
Input:  grid = [[1,1,1,1,0],[1,1,0,1,0],[1,1,0,0,0],[0,0,0,0,0]]
Output: 1
Kyun:   1 1 1 1 0
        1 1 0 1 0
        1 1 0 0 0
        0 0 0 0 0
        saari zameen ek doosre se judi hai ((1,3) upar (0,3) se juda). Ek hi island.
```

**Example 3**
```
Input:  grid = [[1,0,1,0,1]]
Output: 3
Kyun:   teeno '1' ke beech paani hai, koi kisi se juda nahi. 3 alag island.
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** ('1' = zameen, '0' = paani; upar / neeche / left / right se jude, tircha nahi)
>
> ```
>       c0 c1 c2
>  r0 [ 1  1  0 ]
>  r1 [ 1  0  0 ]
>  r2 [ 0  0  1 ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> {(0,0), (0,1), (1,0)} ek island, (2,2) akela doosra   ->  2
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> (0,0)  1 hai   naya island, count 1   jude 1 dhoondh: (0,1), (1,0)
> (0,1)  1 hai   par (0,0) wale island me aa chuka   -> count + 1 phir?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. (0,1) pe grid dekh ke kaise pata chalega ki ye pehle gina ja chuka? Alag vis banaoge, ya grid me hi kuch kar doge?
> 2. (0,0) se upar (-1,0) dekhne gaye: grid[-1][0] padhne se pehle kya dekhna hoga? Paani wale cell pe pahunch ke rukna hai ya aage?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **outer loop + DFS:** har naya '1' = naya island, count++, phir DFS se poora island dubo do.
> - **SINK = visited:** `grid[i][j] = '0'`, alag vis nahi; (0,1) tak pahunchte hi wo paani ho chuka.
> - **BASE ek hi if:** bounds PEHLE, phir `'0'`; dono pe `return`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `grid[i][j] == '0'` bounds se pehle (bahar index padha) · base me `'0'` check nahi (paani pe bhi chalta rehta, DFS kabhi rukta nahi)
>
> </details>

**CODE**
```cpp
void DFS(vector<vector<char>> &grid, int i, int j, int m, int n) {
    if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] == '0')   // ★ BASE ek hi if, sab || se
        return;                             // bounds PEHLE, '0' baad: bahar index pe grid padhne se
                                            //   pehle ruk jaata. '0' base me: warna DFS kabhi rukta nahi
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



<br>

<p align="center">████████████████</p>

<br>

### ▸ NUMBER OF CONNECTED COMPONENTS IN AN UNDIRECTED GRAPH (LC-323)

**SAWAAL**

n node (0 se n-1) aur bina disha wale edges diye hain.
Graph me kitne alag-alag group (connected components) hain, wo ginti lautao.

**Example 1**
```
Input:  n = 5, edges = [[0,1],[1,2],[3,4]]
Output: 2
Kyun:   0-1-2 ek group, 3-4 doosra group.
        dono ke beech koi edge nahi. Kul 2.
```

**Example 2**
```
Input:  n = 5, edges = [[0,1],[1,2],[2,3],[3,4]]
Output: 1
Kyun:   0-1-2-3-4 ek hi lambi line me jude hain. Ek hi group.
```

**Example 3**
```
Input:  n = 3, edges = []
Output: 3
Kyun:   koi edge nahi, har node akela apna group: {0}, {1}, {2}. Kul 3.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
0 --- 1 --- 2        3 --- 4
do tukde, beech me koi edge nahi -> 2
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar ISLANDS ka bhai.
- Islands me padosi grid ke 4 cells the. Yahan grid nahi, padosi kahan se milenge?
- copy pe n=4, edges [[0,1],[2,3]] bana: Islands jaisa outer loop chalao, naya group kab gina?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (group = edges se aapas me jude nodes, seedhe ya beech wale node se ho ke)
>
> ```
> n = 5, edges [[0,1],[1,2],[3,4]]
>
> 0 --- 1 --- 2        3 --- 4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> {0, 1, 2} aur {3, 4}   ->  2
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> i = 0   kuch nahi dekha   naya group, count 1   BFS: 0 -> 1 -> 2
> i = 1   i = 0 wale BFS me aa chuka            -> count badhega? BFS phir?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har i pe "pichhle BFS me aa chuka?" jaanch. Count aur BFS dono us jaanch ke andar ya bahar?
> 2. i = 0 se BFS shuru kiya: 0 ka naam kab likha, warna 1 pop hone pe padosi 0 kaisa dikhega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **outer loop + BFS:** har UNVISITED i = naya group, `count++`; outer loop se alag-alag tukde bhi cover.
> - **`count++` aur BFS dono `if (!vis[i])` ke ANDAR:** warna har node gina (= n).
> - **start bhi push ke saath mark:** andar ka BFS = Path Exists ka body, padosi = `adj[node]` (Islands me 4 disha).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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
                                            // ★ warna 0 --- 1 me 1 pop hone pe padosi 0 unvisited dikhta, 0 dobara q me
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



<br>

<p align="center">████████████████</p>

<br>

### ▸ IS BIPARTITE (LC-785)

**SAWAAL**

Adjacency list wala graph diya hai.
Kya saare nodes ko do group me aise baant sakte hain ki har edge ke dono sire alag group me hon?
true ya false lautao.

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar CONNECTED COMPONENTS ka bhai.
- Components me har node pe sirf "dekha / nahi dekha" (vis) tha. Yahan har node pe kya rakhoge?
- Padosi pehle se dekha hua mila, to Components me chhod diya tha. Yahan bhi chhod doge?

</details>

**Example 1**
```
Input:  graph = [[1,2,3],[0,2],[0,1,3],[0,2]]
Output: false
Kyun:   0-1-2 triangle hai: 0 red, 1 blue (0 ka padosi).
        2 ka padosi 0 (red) bhi hai aur 1 (blue) bhi. 2 ke liye koi rang nahi bachta.
```

**Example 2**
```
Input:  graph = [[1],[0],[3],[2]]
Output: true
Kyun:   edges sirf 0-1 aur 2-3. Group A = {0, 2}, group B = {1, 3}.
        har edge ke dono sire alag group me. Ho gaya.
```

**Example 3**
```
Input:  graph = [[1,2],[0,2],[0,1]]
Output: false
Kyun:   0-1-2 seedha triangle: 0 red, 1 blue, 2 dono ka padosi, koi rang nahi bachta.
```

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

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Do baar "do group" sun ke DSU pe gaya.**
>
> 1. Jinke beech edge hai unhe SAME group chahiye ya ALAG?
> 2. 4 ka gol (0-1-2-3-0) aur 3 ka gol (0-1-2-0): dono me cycle, phir bhi ek true ek false kyun?
>
> Jawab neeche "TU YAHAN FISLA THA" wale dabbe me.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (graph[i] = node i ke padosi)
>
> ```
> [[1,3],[0,2],[1,3],[0,2]]
>
>   0 ------- 1
>   |         |
>   |         |
>   3 ------- 2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 0, 2 ek rang; 1, 3 doosra rang. Har edge ke dono sire alag   ->  true
> ```
>
> **▸ CODE KI TARAH CHAL** (color [-1, -1, -1, -1], -1 = abhi koi rang nahi)
>
> ```
> BFS 0 se    0 ko rang ?
> pop 0       padosi 1, 3 bina rang   -> ulta rang 1, queue me
> pop 1       padosi 0 rang 0, alag theek · padosi 2 bina rang -> rang 0
> pop 3       padosi 2 pehle se rang 0, 3 ka rang 1 -> ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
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
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> BFS shuru me `color[node] = 0` nahi (flip `1 - (-1)` = 2) · outer loop me har node pe BFS (purana rang badal deta)
>
> - 7-Oct + 19-Oct grill: "do team / do kamre, jhagde wale alag" sun ke DSU bola (19-Oct Kahn bhi socha). DSU jude logon ko SAME group me daalta, yahan jude ko ALAG chahiye = 2 rang wala BFS. Cycle to dono me hai: n = 4, [[0,1],[1,2],[2,3],[3,0]] -> true; n = 3, [[0,1],[1,2],[2,0]] -> false.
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
                color[it] = 1 - color[node];   // ★ 0 -> 1, 1 -> 0  (tera comment: `!color[node]` bhi same, !0 = 1, !1 = 0)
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
                                            // ★ warna copy wale chaukor me BFS(1) color[1] ko 1 se 0 kar deta,
                                            //   padosi 0 bhi 0 = same rang = galat false, sahi true
            if (BFS(graph, color, i) == false)
                return false;               // ek bhi component fail -> poora false
        }
    }
    return true;
}
```

**Milte-julte (mann ho to):** LC-886 Possible Bipartition



<br>

<p align="center">████████████████</p>

<br>

### ▸ MAX AREA OF ISLAND (LC-695)

**SAWAAL**

Ek grid di hai jisme 1 = zameen aur 0 = paani (4 disha se jude 1 = ek island).
Sabse bade island me kitne cell hain, wo lautao.
Koi island na ho to 0.

**Example 1**
```
Input:  grid = [[1,1,0],[1,0,0],[0,0,1]]
Output: 3
Kyun:   1 1 0
        1 0 0
        0 0 1
        island {(0,0), (0,1), (1,0)} = 3 cell, island {(2,2)} = 1 cell.
        ginti nahi, sabse bade ka size maanga: 3.
```

**Example 2**
```
Input:  grid = [[0,0,0,0,0]]
Output: 0
Kyun:   poori grid paani, koi island hi nahi. Isliye 0.
```

**Example 3**
```
Input:  grid = [[1,1],[1,0]]
Output: 3
Kyun:   1 1
        1 0
        teeno 1 aapas me jude: ek hi island, 3 cell.
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (1 = zameen, 0 = paani; AREA = us tukde me kitne cell)
>
> ```
>       c0 c1 c2
>  r0 [ 1  1  0 ]
>  r1 [ 1  0  0 ]
>  r2 [ 0  0  1 ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> {(0,0), (0,1), (1,0)} = 3 cell,  (2,2) = 1 cell   ->  sabse bada 3
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> DFS(0,0)   zameen, duba do (0)   neeche (1,0) gaya
> DFS(1,0)   chaaron taraf paani / boundary / duba hua   -> chaaron 0 laute
>            par (1,0) khud zameen thi                 -> DFS(1,0) kitna lautaye?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Chaaron taraf ka jod to aa gaya, ye cell khud kahan gina? Wapas DFS(0,0) 3 kaise lautaye?
> 2. DFS(0,0) ne upar DFS(-1,0) bulaya: grid[-1][0] padhne se pehle kya dekhna hai?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Islands wala hi dubana:** bas ab har DFS batata hai is cell se kitne cell dube.
> - **`return 1 + left + right + upar + neeche`:** 1 = ye cell khud.
> - **base `return 0`:** bounds PEHLE, phir paani. Bahar loop me `ans = max(ans, DFS(...))`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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
                                            // ★ grid[i][j] == 0 pehle likha to DFS(-1, 0) pe grid[-1][0] padhta = bahar index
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
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: BOUNDARY SE ULTA DFS  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Surrounded Regions (LC-130) -> Pacific Atlantic Water Flow (LC-417).** Dil dono ka: har cell se mat dhoondho, ULTA chalo. Boundary ke cell se DFS, vis mark, phir poora grid ghoom ke dekho.
>
> **Surrounded Regions ki trick: jo O BOUNDARY se connected hai, wo kabhi surrounded nahi ho sakta (X nahi banega). Baaki saare O surrounded hain -> X.** (Striver G-14)
> ```
> Surrounded Regions (LC-130)
>
> Striver ka board:
>
>            j = 0       j = m - 1
> i = 0        X  O  X  X
>              X  O  X  X
>              X  O  O  X
>              X  O  X  X
> i = n - 1    X  X  O  O
>
> boundary pe O = ek taraf se bahar khula -> kabhi surrounded nahi. Usse connected O bhi nahi.
>
> step 1: boundary ke HAR O se DFS (first row, last row, first col, last col), jo O chhua -> vis
>             is board pe:  (0,1) se DFS -> (1,1) (2,1) (2,2) (3,1)
>                           (4,2) se DFS -> (4,3)
>
> step 2: poore board pe chalo:
>             O hai aur vis NAHI  ->  X            (boundary tak raasta nahi = surrounded)
>             O hai aur vis HAI   ->  waisa hi     (boundary se juda)
>             is board pe: saaton O vis -> koi X nahi, board same
> ```
>
> **Copy pe likh:** upar ke board me sirf (0,1) ko X kar do.
>
> - Ab DFS kahan se chalega?
> - Kaun-kaun X banega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sirf (4,2) se. Wo (4,3) ko bhi bacha leta.
> - (1,1) (2,1) (2,2) (3,1). Inko kisi ne nahi chhua, ye chaaron X.
>
> </details>
>
> Ab Pacific Atlantic me sirf "kya badla" (upar wala hi, teen farak):
> ```
> Pacific Atlantic Water Flow (LC-417)
>
> (1) padosi me kab jao: 'O' ki jagah HEIGHT. DFS me prevCellVal saath bhejo
>         (jis cell se aaye uski height). Bounds call se pehle nahi, DFS ke ANDAR sabse upar:
>
>         if (row < 0 || row >= heights.size() || col < 0 || col >= heights[0].size())
>             return;
>         if (prevCellVal > heights[row][col] || vis[row][col])
>             return;                                 (ulta chal rahe: padosi bada ya barabar chahiye)
>         vis[row][col] = true;
>         for (auto &it : dirs)                       (newRow = row + it[0], newCol = col + it[1])
>             DFS(heights, newRow, newCol, heights[row][col], vis);
>
> (2) ek vis nahi, DO vis:
>         first row + first col  ->  DFS(..., INT_MIN, pacificVisited)
>         last row  + last col   ->  DFS(..., INT_MIN, atlanticVisited)
>
> (3) ant me poora grid ghoomo:
>         if (pacificVisited[i][j] && atlanticVisited[i][j])
>             ans.push_back({i, j});
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Pacific Atlantic, LC-417):** return wali if me `||` ki jagah `&&` likh diya: `if (prevCellVal > heights[row][col] && vis[row][col])`
>
> **Raasta:** heights `[[1, 1]]`.
>
> ```
> (0,0) se (0,1) gaye
> (0,1) se wapas (0,0) aaye        yahan ungli rakh
> ```
>
> - `1 > 1` sach hai?
> - (0,0) ka vis sach hai?
> - `&&` se ruke?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Jhooth.
> - Sach, (0,0) pehle hi dekh chuke.
> - Nahi ruke. `&&` ko dono sach chahiye, isliye recursion kabhi khatam nahi hua.
> - `||` likho: rukne ke liye koi EK wajah kaafi.
>
> </details>

### ▸ SURROUNDED REGIONS (LC-130)

**SAWAAL**

m x n board diya, har cell me 'X' ya 'O'. Jo O (ya O ka group, upar / neeche / left / right se connected) chaaron taraf se X se surrounded hai, use X bana do. Board ko wahin badlo (in-place), kuch return nahi.

**Example 1**
```
Input:   X X X X          Output:  X X X X
         X O O X                   X X X X
         X X O X                   X X X X
         X O X X                   X O X X
Kyun:    beech ke 3 O boundary se connected nahi -> X.
         neeche wala O last row pe (boundary) -> X nahi ban sakta.
```

**Example 2**
```
Input:   X O X X          Output:  same, kuch nahi badla
         X O X X
         X O O X
         X O X X
         X X O O
Kyun:    do alag group, dono boundary se jude:
         (1) col 1 ke O + (2,2): first row ke O (0,1) se connected -> bache.
         (2) last row ke (4,2), (4,3): khud boundary pe -> bache.
         koi surrounded nahi.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (Striver ke board ki do tasveer)
>
> ```
>   (1) boundary se connected NAHI        (2) boundary se connected
>        c0 c1 c2 c3                           c0 c1 c2 c3
>    r0   X  X  X  X                       r0   X  O  X  X
>    r1   X  X  X  X                       r1   X  O  X  X
>    r2   X  O  O  X                       r2   X  O  O  X
>    r3   X  O  O  X                       r3   X  O  X  X
>    r4   X  X  X  X                       r4   X  X  O  O
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> (1) saare 4 O -> X        (2) kuch nahi badla
> ```
>
> **▸ CODE KI TARAH CHAL** (tasveer 2)
>
> ```
> step 1   boundary ghoomo (r0, r4, c0, c3), O mila to DFS, jo chhua wo vis
>          r0 me (r0,c1) pe O -> DFS
>              (r0,c1) -> (r1,c1) -> (r2,c1) -> (r2,c2)
>              (r2,c1) -> (r3,c1)
>          r4 me (r4,c2) pe O -> DFS
>              (r4,c2) -> (r4,c3)
>          c0, c3 me naya O nahi ((r4,c3) pehle se vis)
> step 2   poora grid ghoomo: jo O vis NAHI  ->  ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Tasveer 1 me boundary (r0, r4, c0, c3) pe koi O hai? To step 1 me DFS kitni baar chala, kitne O vis hue?
> 2. Step 2 me tasveer 2 pe koi O bina vis bacha? Tasveer 1 pe kaun-kaun bacha? Jo bacha wo boundary se connected hai ya surrounded?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **ulta socho:** surrounded dhoondhne ki jagah, boundary se connected wale pehle pakdo. Wo kabhi X nahi banenge.
> - **boundary = 4 edges:** first row (i = 0), last row (i = n - 1), first column (j = 0), last column (j = m - 1).
> - **step 1:** chaaron boundary pe jo O mile, usse DFS, jo chhua wo vis.
> - **step 2:** jo O bacha aur vis nahi, wahi surrounded -> X.
>
> </details>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Ye tune khud pakda (19-Dec, REDO_1 10/10):** "Boundary se shuru karo. Jo boundary se connected hai, wo kabhi surrounded ho hi nahi sakta, kyunki ek taraf se bahar khula hai. To boundary se DFS chala ke sabko visited kar do. Jo visited ho gaye, wo hamare nahi, wo convert hone ke nahi. Isliye aakhri for loop me `!vis` likha tha."
>
> Ratta nahi, pattern hai: kuch "andar band" dhoondhna ho to andar se mat dhoondho, BOUNDARY se ulta chalo. Pacific Atlantic bhi yahi (neeche).

**CODE**
```cpp
void dfs(int row, int col, vector<vector<int>> &vis, vector<vector<char>> &mat, vector<vector<int>> &dirs)
{
    vis[row][col] = 1;
    int n = mat.size();
    int m = mat[0].size();

    for (auto &it : dirs)
    {
        int newRow = row + it[0];
        int newCol = col + it[1];
        if (newRow >= 0 && newRow < n && newCol >= 0 && newCol < m && !vis[newRow][newCol] && mat[newRow][newCol] == 'O')
        {
            dfs(newRow, newCol, vis, mat, dirs);
        }
    }
}

void fill(int n, int m, vector<vector<char>> &mat)
{
    vector<vector<int>> dirs = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
    vector<vector<int>> vis(n, vector<int>(m, 0));

    for (int j = 0; j < m; j++)                  // first row + last row
    {
        if (!vis[0][j] && mat[0][j] == 'O')
            dfs(0, j, vis, mat, dirs);
        if (!vis[n - 1][j] && mat[n - 1][j] == 'O')
            dfs(n - 1, j, vis, mat, dirs);
    }

    for (int i = 0; i < n; i++)                  // first column + last column
    {
        if (!vis[i][0] && mat[i][0] == 'O')
            dfs(i, 0, vis, mat, dirs);
        if (!vis[i][m - 1] && mat[i][m - 1] == 'O')
            dfs(i, m - 1, vis, mat, dirs);
    }

    for (int i = 0; i < n; i++)                  // bache O jo vis nahi = surrounded -> X
        for (int j = 0; j < m; j++)
            if (!vis[i][j] && mat[i][j] == 'O')
                mat[i][j] = 'X';
}
```

**Milte-julte (mann ho to):** LC-1020 Number of Enclaves



<br>

<p align="center">████████████████</p>

<br>

### ▸ PACIFIC ATLANTIC WATER FLOW (LC-417)

**SAWAAL**

m x n grid me har cell ki height di hai. PACIFIC samundar grid ke UPAR aur LEFT edge pe hai, ATLANTIC NEECHE aur RIGHT edge pe.
Baarish ka paani ek cell se padosi cell (upar / neeche / left / right) me tabhi jaata hai jab padosi ki height <= is cell ki height ho.
Wo saare cells lautao jahan se paani DONO samundar tak pahunch sake.

**Example 1**
```
Input:  heights = [[1,2,2,3,5],[3,2,3,4,4],[2,4,5,3,1],[6,7,1,4,5],[5,1,1,2,4]]
Output: [[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]
Kyun:   (1,3) = 4:  upar (0,3) = 3 pe gira -> first row -> PACIFIC
                    right (1,4) = 4 pe gira -> last col -> ATLANTIC      dono -> ans
```

**Example 2**
```
Input:  heights = [[1,2],[4,3]]
Output: [[0,1],[1,0],[1,1]]
Kyun:   (0,0) = 1 PACIFIC ko chhoo raha, par dono padosi (2 aur 4) usse bade -> ATLANTIC nahi jaa sakta.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SURROUNDED REGIONS ka bhai.
- Surrounded me har O se dhoondha nahi, boundary se andar chale. Yahan har cell se dono samundar dhoondhoge, ya samundar se andar?
- Surrounded me padosi me jaane ki shart 'O' thi. Yahan kya hogi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (MIK ki video ka board)
>
> ```
>                    ~~~~~~~~~~~~~~  PACIFIC  ~~~~~~~~~~~~~~
>
>                    j = 0    j = 1    j = 2    j = 3    j = 4
>
>          i = 0       1        2        2        3        5
>
>          i = 1       3        2        3        4        4
>
> PACIFIC  i = 2       2        4        5        3        1        ATLANTIC
>
>          i = 3       6        7        1        4        5
>
>          i = 4       5        1        1        2        4
>
>                    ~~~~~~~~~~~~~~  ATLANTIC  ~~~~~~~~~~~~~~
> ```
>
> **▸ AANKH SE DEKH** (ek cell, (1,3) = 4)
>
> ```
> PACIFIC:   (1,3) = 4  ->  upar (0,3) = 3    4 se 3 pe paani gira, (0,3) first row = PACIFIC
> ATLANTIC:  (1,3) = 4  ->  right (1,4) = 4   barabar, paani gaya, (1,4) last col = ATLANTIC
> dono -> (1,3) ans me
> ```
>
> **▸ CODE KI TARAH CHAL** (har cell se dhoondhna = bahut kaam. ULTA chal: boundary wale to pehle se samundar ko chhoo rahe, wahin se andar)
>
> ```
> PACIFIC ke edges = first row (i = 0) + first col (j = 0)
>
> (0,2) = 2 = prev   ->  padosi neeche (1,2) = 3
>                        2 <= 3 ? haan -> (1,2) bhi PACIFIC
>                        (3 pe gira paani 2 pe aayega, aur 2 se PACIFIC)
>
> (0,4) = 5 = prev   ->  padosi neeche (1,4) = 4
>                        5 <= 4 ? nahi -> is raaste se band
>                        (4 pe gira paani 5 pe chadh nahi sakta)
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Ulta chal rahe ho (samundar se andar), to padosi bada chahiye ya chhota? Kyun?
> 2. (1,4) pe 5 wala raasta band hua, phir bhi (1,4) PACIFIC me hai. Kis raaste se?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **padosi bada ya barabar:** ulta chal rahe, paani asal me padosi se MERE pe girega. `prevCellVal > heights[row][col]` -> return.
> - **(1,4) ka raasta:** (0,3) = 3 -> (1,3) = 4 -> (1,4) = 4. Ek raasta band, doosre se pahuncha.
> - **MIK ki tasveer, poora bhara hua** (T = yahan se paani pahunchta):
>
> ```
> pacificVisited                     atlanticVisited                    dono T = ans
> (first row + first col se DFS)     (last row + last col se DFS)
>
>        j=0 j=1 j=2 j=3 j=4               j=0 j=1 j=2 j=3 j=4               j=0 j=1 j=2 j=3 j=4
> i = 0   T   T   T   T   T        i = 0   .   .   .   .   T        i = 0   .   .   .   .   *
> i = 1   T   T   T   T   T        i = 1   .   .   .   T   T        i = 1   .   .   .   *   *
> i = 2   T   T   T   .   .        i = 2   .   .   T   T   T        i = 2   .   .   *   .   .
> i = 3   T   T   .   .   .        i = 3   T   T   T   T   T        i = 3   *   *   .   .   .
> i = 4   T   .   .   .   .        i = 4   T   T   T   T   T        i = 4   *   .   .   .   .
> ```
>
> `*` wale 7 = Example 1 ka jawab.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> (REDO_1, 19-Dec) return wali if me `&&` likh diya: `if (prevCellVal > heights[row][col] && vis[row][col])`. Sahi `||`: koi EK bhi wajah ho (padosi chhota YA pehle dekh chuke) to ruko. `&&` se visited cell pe dobara ghus jaata, wapas aata, wapas ghusta -> recursion kabhi nahi rukti, poora code phat jaata. Ek shabd, aur galti dhoondhna mushkil.
>
> </details>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Ye tune khud pakda (19-Dec, REDO_1 10/10): DFS ko prev me `heights[row][col]` kyun, `heights[newRow][newCol]` kyun nahi?**
>
> Shuru me boundary pe khade, prev = `INT_MIN`, abhi koi pichhla hai hi nahi. Maan lo [1, 2, 3], 1 pe khade: 1 ki jaanch ho gayi, vis ho gaya. Ab padosi 2 ke liye "pichhla" kaun hai? Main, yaani 1. To padosi ko MERI height deni padegi, `heights[row][col]`. `heights[newRow][newCol]` bhejoge to padosi apne aap se tulna karega, pichhla chhoot jaayega (aur `newRow` abhi bahar bhi ho sakta, bound ki jaanch to DFS ke andar hoti hai).

**CODE**
```cpp
vector<vector<int>> dirs = {{1, 0}, {-1, 0}, {0, -1}, {0, 1}};
void DFS(vector<vector<int>> &heights, int row, int col, int prevCellVal, vector<vector<bool>> &vis)
{
    if (row < 0 || row >= heights.size() || col < 0 || col >= heights[0].size())
    {
        return;
    }

    // ★ samundar se andar chal rahe (ulta): prev = jahan se aaya, ye cell = padosi. Padosi chhota = uska paani prev pe nahi chadhta
    //   (0,4) = 5 = prev, neeche (1,4) = 4: 5 > 4 -> return · (0,2) = 2 = prev, neeche (1,2) = 3: 2 > 3 nahi -> aage
    if (prevCellVal > heights[row][col] || vis[row][col])     // ★ ulta: padosi chhota = paani wahan se mere pe nahi aata
    {
        return;
    }

    vis[row][col] = true;
    for (auto &it : dirs)
    {
        int newRow = row + it[0];
        int newCol = col + it[1];

        DFS(heights, newRow, newCol, heights[row][col], vis);   // ★ ab prev = meri height
    }
}

vector<vector<int>> pacificAtlantic(vector<vector<int>> &heights)
{
    int m = heights.size();
    int n = heights[0].size();

    vector<vector<int>> ans;

    vector<vector<bool>> pacificVisited(m, vector<bool>(n, false));
    vector<vector<bool>> atlanticVisited(m, vector<bool>(n, false));

    for (int j = 0; j < n; j++)
    {
        // ★ prev = INT_MIN: boundary ka cell kisi bhi height ka ho, prevCellVal > heights false hi rahe, boundary hamesha T
        //   prev bada hota (maan lo 3) to (0,0) = 1 pe 3 > 1 -> return, boundary hi chhoot jaata
        DFS(heights, 0, j, INT_MIN, pacificVisited);           // first row -> PACIFIC
        DFS(heights, m - 1, j, INT_MIN, atlanticVisited);      // last row  -> ATLANTIC
    }

    for (int i = 0; i < m; i++)
    {
        DFS(heights, i, 0, INT_MIN, pacificVisited);           // first col -> PACIFIC
        DFS(heights, i, n - 1, INT_MIN, atlanticVisited);      // last col  -> ATLANTIC
    }

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (pacificVisited[i][j] && atlanticVisited[i][j])
            {
                ans.push_back({i, j});
            }
        }
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-1020 Number of Enclaves

<br>

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: BOUNDARY SE ULTA DFS  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): ROTTING ORANGES, saare sade ek saath queue me, ek round = ek minute ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: SAARE 2 pehle hi queue me (ek saath sadna shuru), aur `sz` wala loop = ek minute.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Rotting Oranges (LC-994)
> if (grid[i][j] == 2)
>     q.push({i, j});                                (shuru me SAARE sade)
> int mins = 0;
> while (!q.empty()) {
>     int sz = q.size();
>     while (sz--) {                                 (sirf is minute wale sade)
>         int row = q.front().first;
>         int col = q.front().second;
>         q.pop();
>         for (auto &it : dirs) {                    (4 disha)
>             int nR = it[0] + row;
>             int nC = it[1] + col;
>             if (nR >= 0 && nR < m && nC >= 0 && nC < n && grid[nR][nC] == 1) {
>                 grid[nR][nC] = 2;                  (push ke saath hi sada do)
>                 q.push({nR, nC});
>             }
>         }
>     }
>     mins++;                                        (ek round = ek minute, sz wale loop ke BAHAR)
> }
> loop ke baad, poora grid ghoomo:
>     if (grid[i][j] == 1)
>         return -1;                                 (koi taaza bach gaya)
> return mins == 0 ? mins : mins - 1;                (aakhri round me koi naya nahi sadta)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `mins++` ko `while (sz--)` ke ANDAR likha tha.
>
> **Raasta:** `[[2,1,1],[1,1,0],[0,1,1]]`. Round 2 me (0,1) aur (1,0) dono nikle.
>
> - Ek hi minute me nikle ya do minute me?
> - Andar likha to is round me mins kitni baar badha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Ek hi minute me.
> - Do baar. Har santra ek minute ban gaya.
> - Isliye `mins++` sz wale loop ke BAHAR, round khatam hone pe.
>
> </details>
>
> **JAAL 1: KOI TAAZA BACH GAYA.** test case: `[[2,1,1],[0,1,1],[1,0,1]]`, sahi output -1
> ```
> round 1   (0,1) sada
> round 2   (0,2) aur (1,1) sade
> round 3   (1,2) sada
> round 4   (2,2) sada
> round 5   koi naya nahi sada, queue khaali     mins = 5
> (2,0) abhi bhi 1
> ```
>
> - Grid dobara dekhe bina `mins - 1` lautaya to kitna aaya?
> - (2,0) kabhi sada?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 4 aaya, galat. Sahi -1.
> - Nahi, us tak koi pahuncha hi nahi.
> - Isliye loop ke baad poora grid dekho: `if (grid[i][j] == 1) return -1;`
> - Ye tune khud pakda tha (27-Jul): "sab ke baad dobara grid me traverse karna hoga, koi 1 bacha to -1".
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **JAAL 2: MINS KITNA LAUTANA.** Ant me sirf `return mins - 1` likha tha.
>
> **Raasta:** test case: `[[2,1,1],[1,1,0],[0,1,1]]`, sahi output 4
> ```
> shuru            kis minute me sada
> 2  1  1          0  1  2
> 1  1  0          1  2  .
> 0  1  1          .  3  4          <- (2,2) minute 4 pe, sabse aakhri
>
> round 1   (0,1) aur (1,0) sade         mins = 1
> round 2   (0,2) aur (1,1) sade         mins = 2
> round 3   (2,1) sada                   mins = 3
> round 4   (2,2) sada                   mins = 4     sab sad gaye, asli jawab
> round 5   (2,2) queue se nikla,        mins = 5     FALTU round
>           sadane ko koi bacha nahi
> ```
> (2,2) sad to round 4 me gaya, par queue me pada tha, to loop ek baar aur chala. Wahi ek faltu, isliye `- 1`.
>
> Doosra test case: `[[0]]`, sahi output 0. Queue shuru se khaali, loop chala hi nahi, to koi faltu round bhi nahi. mins = 0.
>
> - Pehle test case me `mins - 1` kitna? Sahi?
> - `[[0]]` me `mins - 1` kitna? Sahi?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 5 - 1 = 4, sahi.
> - 0 - 1 = -1, galat. Sahi 0.
> - Isliye mins 0 ho to 0 hi lautao: `return mins == 0 ? mins : mins - 1;`
>
> </details>

### ▸ ROTTING ORANGES (LC-994)

**SAWAAL**

Ek grid me 0 = khaali, 1 = taaza santra, 2 = sada santra.
Har minute har sada santra apne 4 taraf ke taaze santron ko sada deta hai.
Saare santre sadne me kam se kam kitne minute lagenge, wo lautao. Kabhi na sad paayein to -1.

**Example 1**
```
Input:  grid = [[2,1,1],[1,1,0],[0,1,1]]
Output: 4
Kyun:   2 1 1
        1 1 0
        0 1 1
        min 1: (0,1), (1,0) sade · min 2: (0,2), (1,1) · min 3: (2,1) · min 4: (2,2).
        4 minute me sab sad gaye.
```

**Example 2**
```
Input:  grid = [[2,1,1],[0,1,1],[1,0,1]]
Output: -1
Kyun:   2 1 1
        0 1 1
        1 0 1
        (2,0) wala santra: upar (1,0) khaali, right (2,1) khaali. Sadan kabhi pahunchti hi nahi.
        ek santra hamesha taaza rahega, isliye -1.
```

**Example 3**
```
Input:  grid = [[0,2]]
Output: 0
Kyun:   koi taaza santra hai hi nahi. Kuch sadana baaki nahi, 0 minute.
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (0 = khaali, 1 = taaza, 2 = sada; har minute sada santra upar / neeche / left / right ke taaze sada deta)
>
> ```
>       c0 c1 c2
>  r0 [ 2  1  1 ]
>  r1 [ 1  1  0 ]
>  r2 [ 0  1  1 ]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> min 1: (0,1), (1,0)   min 2: (0,2), (1,1)   min 3: (2,1)   min 4: (2,2)   ->  4
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> queue: saare sade ek saath = [(0,0)]
> level 1   (0,0) nikla   (0,1), (1,0) taaze -> sade, queue me      1 minute beeta
> level 2   (0,1) nikla -> (0,2), (1,1)   (1,0) nikla -> wahi (1,1)   -> kitni baar daaloge?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. (1,1) ko "sada" kab likhoge ki doosra use dobara na daale? Aur ginti level ke baad badhe ya har santre pe?
> 2. Aakhri level (2,2) nikla, kisi ko nahi sadaya. Kitne level chale aur jawab kitna? Loop ke baad grid me koi taaza bacha to?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **MULTI-SOURCE level BFS:** saare 2 pehle queue me; ek level = ek minute (`sz = q.size()`, `while (sz--)`).
> - **push ke saath hi `grid = 2`:** warna (1,1) do baar queue me.
> - **`mins++` poore level ke baad (`while (sz--)` ke BAHAR):** aakhri level kisi ko nahi sadata, to ant me `mins - 1`; par `[[0]]` pe queue shuru se khaali, mins = 0 -> 0 hi lautao.
> - **ant me koi 1 bacha -> -1.**
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `mins++` `while (sz--)` ke andar (har santra = ek minute) · end me sirf `return mins - 1` (`[[0]]` pe -1) · `grid = 2` pop pe (do baar push)
>
> - 21-Aug REDO_1: shuru me queue me FRESH (1) daale. Daalne hain saare SADE (2) ek saath, wahi se failta hai.
> - 21-Aug REDO_1: simple BFS chalaya, sz wala level loop nahi = minute gin hi nahi paaya. Har minute = ek level.
>
> </details>

<br>

> [!WARNING]
> **▸ COPY PE CHALA: `auto &it = q.front(); q.pop();` KA JAAL** (rotting REDO_1 me hua, queue / stack / heap teeno pe lagta)
>
> ```cpp
> queue<pair<int, int>> q;
> q.push({1, 5});
> q.push({2, 7});
> auto &it = q.front();
> q.pop();
> int a = it.first;
> ```
>
> Queue ke dabbe bana. `it` ka teer front wale dabbe pe kheench.
>
> - pop karte hi wo dabba kahan gaya?
> - `a` me pakka 1 aayega?
> - `&` hata do to `it` ke paas apni copy hai ya teer?
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> - Dabba hat gaya. `it` ka teer ab TOOTA hai.
> - Pakka nahi, kachra bhi aa sakta. Tests sanyog se pass ho jaate, isliye galti chhupi rehti.
> - Apni copy. Pop ke baad bhi 1 hi rahega.
>
> Do sahi tareeke: `auto it = q.front();` (copy lo), ya pehle padho PHIR pop.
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



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): WORD LADDER, {word, steps} jodi, padosi = har character a-z badal ke ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: padosi list me nahi diye; har character ko a se z badlo, set me mila = padosi. Mila to set se HATAO.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
> Khaas lines:
> ```
> Word Ladder (LC-127)
> unordered_set<string> st(begin(wordList), end(wordList));
> q.push({beginWord, 1});                            ({word, steps}, begin bhi 1 word)
> st.erase(beginWord);                               (begin dobara queue me na aaye)
> while (!q.empty()) {
>     string word = q.front().first;
>     int steps = q.front().second;
>     q.pop();
>     if (word == endWord)
>         return steps;
>     for (int i = 0; i < word.size(); i++) {
>         char original = word[i];                   (asli character rakh lo)
>         for (char ch = 'a'; ch <= 'z'; ch++) {
>             word[i] = ch;
>             if (st.find(word) != st.end()) {       (set me mila = padosi)
>                 st.erase(word);                    (dobara na aaye)
>                 q.push({word, steps + 1});
>             }
>         }
>         word[i] = original;                        (character wapas)
>     }
> }
> return 0;                                          (queue khaali, end nahi mila)
> ```
>
> **Raasta:** test case: `hit -> cog`, list `[hot, dot, dog, lot, log, cog]`
> ```
> pop {hit, 1}   ->  hot         push {hot, 2}
> pop {hot, 2}   ->  dot, lot    push {dot, 3} {lot, 3}
> pop {dot, 3}   ->  dog         push {dog, 4}
> pop {lot, 3}   ->  log         push {log, 4}
> pop {dog, 4}   ->  cog         push {cog, 5}
> pop {log, 4}   ->  cog bana     push kuch nahi
> pop {cog, 5}   ==  endWord     return 5     (hit hot dot dog cog)
> ```
>
> - log se bhi cog banta hai. Phir push kyun nahi hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - cog ko dog ne pakda tha, usi waqt `st.erase(word)` se set se hat gaya.
> - log ko set me cog mila hi nahi.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `word[i] = original;` (character wapas) nahi likha tha.
>
> **Raasta:** "hit" me index 0 pe a se z ghuma diya, word ab "zit".
>
> - Ab index 1 pe 'o' rakho. Kya bana?
> - "hot" kabhi banega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - "zot" bana.
> - Kabhi nahi banega, index 0 pe z chipka hua hai.
> - Isliye har index ke baad `word[i] = original;`
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ grill me pehle backtracking dimaag me aaya.
>
> **Raasta:** sawaal me "sabse chhote raste" pe ungli rakho.
>
> - Upar ke trace me cog pehli baar kis steps pe mila?
> - Uske baad bhi doosre raaste dekhne padenge?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 5 pe.
> - Nahi, wahi sabse chhota hai. Ruk jao.
> - Level by level = BFS. Backtracking saare raaste ghoomta.
>
> </details>

### ▸ WORD LADDER (LC-127)

**SAWAAL**

beginWord, endWord aur ek wordList di hai.
Har kadam pe sirf ek character badal sakte ho, aur beech ka har word wordList me hona chahiye.
beginWord se endWord tak sabse chhote raste me kitne word aate hain (beginWord bhi gino), wo lautao.
Na pahunch sako to 0.

**Example 1**
```
Input:  beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: 5
Kyun:   hit -> hot -> dot -> dog -> cog: har kadam pe ek character badla.
        begin aur end dono gine to 5 word. Isse chhota koi rasta nahi.
```

**Example 2**
```
Input:  beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
Output: 0
Kyun:   "cog" wordList me hai hi nahi. Aakhri kadam kabhi nahi le sakte, isliye 0.
```

**Example 3**
```
Input:  beginWord = "a", endWord = "c", wordList = ["a","b","c"]
Output: 2
Kyun:   a -> c seedha ek character badal ke. 2 word (a aur c).
```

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
- Rotting me padosi grid ke 4 cells pehle se taiyaar the aur har level = ek minute. Yahan padosi kahin likhe hi nahi: kaun padosi hai, wo kaise dhoondhoge? aur level kya gin raha?
- copy pe a -> c, list = [a,b,c] chala: level 1 me kaun, level 2 me kaun? c kis level pe mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (ek kadam = sirf EK character badlo, naya word list me ho; hit aur cog dono gino)
>
> ```
> beginWord = "hit", endWord = "cog"
> wordList  = ["hot", "dot", "dog", "lot", "log", "cog"]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> hit -> hot -> dot -> dog -> cog   ->  5
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> queue: [hit]      padosi kahin likhe nahi: har jagah pe 'a'..'z' rakh, list me mila to padosi
> pop hit   jagah 0: ait, bit, ... zit   koi list me nahi
>           jagah 1 pe 'o' rakhna hai, par word abhi "zit"   -> kya banega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Jagah 0 ghumane ke baad word ka kya karna tha? Aur padosi mila (hot), use dobara na uthao, iske liye list ka kya karoge?
> 2. pop cog pe endWord mila. hit ke saath ginti kitne se shuru ki thi ki yahan 5 aaye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **BFS, level = word ginti:** `q.push({beginWord, 1})`, padosi push pe `steps + 1`. Kam se kam kadam = level by level = BFS.
> - **`word[i] = original` RESTORE:** warna word bigad jaata.
> - **set se ERASE = visited:** mila to `st.erase(word)`, alag visited nahi. Shuru me `st.erase(beginWord)`: "a" -> "c", list `["a", "b", "c"]` me "a" dobara queue me na aaye.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> `word[i]` restore nahi (word bigad jaata) · `st.erase(beginWord)` nahi (begin dobara q me) · `q.push({beginWord, 0})` (begin bhi ek word)
>
> Grill me pehle backtracking dimaag me aaya. Par kam se kam kadam = level by level = BFS (hit -> hot -> dot ...).
>
> </details>

<br>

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
                                            //   "hit" jagah 0 ghumane ke baad "zit"; restore nahi to jagah 1 pe 'o' = "zot",
                                            //   "hot" kabhi nahi banta
        }
    }
    return 0;                               // endWord dict me nahi -> 0
}
```

**Milte-julte (mann ho to):** LC-433 Minimum Genetic Mutation · LC-126 Word Ladder II



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: TOPO SORT  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Course Schedule (LC-207) -> Build Order (ready me se sabse chhota pehle).**
>
> **★★ OA me 2 baar aaya (Lenskart, Neuron7). OA se pehle ek nazar zaroor.**
>
> Dhaancha = Course Schedule, poora order (tera hi code):
> ```
> 1. adj + indegree banao
>        for (auto &it : prerequisites) {
>            int u = it[1];
>            int v = it[0];                         ([a, b] = a se pehle b, to teer b -> a)
>            adj[u].push_back(v);
>            indegree[v]++;                         (v pe kitne teer aate)
>        }
>
> 2. indegree 0 wale queue me                       (jinka koi pehle nahi)
>        if (indegree[i] == 0)
>            q.push(i);
>
> 3. while (!q.empty())  ke andar:  nikaalo, ans me daalo        (step 4 bhi isi while ke andar)
>        int node = q.front();
>        q.pop();
>        ans.push_back(node);
>
> 4. uske padosi ka ek teer kam
>        for (auto &it : adj[node]) {
>            indegree[it]--;
>            if (indegree[it] == 0)
>                q.push(it);
>        }
>
> 5. return ans.size() == numCourses;              (kam = chakkar tha)
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Course Schedule, LC-207):** `u = it[0]`, `v = it[1]` likha tha (teer ulta).
>
> **Raasta:** `[[1,0]]`: 1 padhne se pehle 0. Copy pe 0 aur 1 likho, teer "pehle wale" se "baad wale" pe.
>
> - Teer kahan se nikla, kis pe laga?
> - `[1,0]` me 0 kis index pe hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 0 -> 1.
> - Index 1 pe. Aur 1 index 0 pe.
> - Teer `u` se nikalta, `v` pe lagta. Isliye `u = it[1]`, `v = it[0]`, aur indegree 1 ka badha.
>
> </details>
>
> Copy pe likh: 4 course, `[[1,0],[2,0],[3,1],[3,2]]`. Har kadam pe indegree aur queue kya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> node      :  0   1   2   3
>
> shuru        0   1   1   2      queue [0]
> 0 nikla      0   0   0   2      queue [1, 2]
> 1 nikla      0   0   0   1      queue [2]
> 2 nikla      0   0   0   0      queue [3]
> 3 nikla      0   0   0   0      queue khaali
> ```
>
> ans = 0 1 2 3, size 4 = numCourses, true.
>
> </details>
>
> Ab sirf "kya badla":
> ```
> Build Order                                       <- upar wala, DO cheez badli
>
>     (1) teer ki disha:  [a -> b] = a pehle, phir b
>             int u = it[0];
>             int v = it[1];                        (Course Schedule me ulta tha)
>
>     (2) queue ki jagah MIN-HEAP
>             priority_queue<int, vector<int>, greater<int>> pq;      (ready me se chhota pehle)
>             int node = pq.top();
>             pq.pop();
>
>     ant:    if (ans.size() == n)
>                 return ans;
>             return {};                            (chakkar tha)
> ```
>
> **Copy pe likh:** n = 4, edges = `[0->1]`. Queue rakhi to order 0 2 3 1 aata.
>
> - Heap se kya aayega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 0 nikalte hi 1 ready. Ab heap me 1, 2, 3.
> - Sabse chhota 1, isliye order 0 1 2 3.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Build Order):** "4 5 0 1" socha tha.
>
> **Raasta:** n = 6, `[5->2, 5->0, 4->0, 4->1, 2->3, 3->1]`. 4 aur 5 ban gaye. 1 pe ungli rakho.
>
> - Us pe kitne teer aate, kis-kis se?
> - Wo sab ban chuke?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Do teer: 4 se aur 3 se.
> - Nahi, 3 abhi bana nahi. Isliye 1 ready nahi.
> - Sahi order 4 5 0 2 3 1.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Build Order):** `vector<int> ans(n, 0)` banaya, phir usi me `push_back` kiya.
>
> **Raasta:** n = 4.
>
> - Shuru me ans me kitne khaane bhare hain?
> - 4 push ke baad size kitna?
> - `ans.size() == n` sach hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 4, sab zero.
> - 4 + 4 = 8.
> - Nahi, hamesha `{}` lauta. Isliye `vector<int> ans;` khaali se shuru.
>
> </details>

### ▸ COURSE SCHEDULE (LC-207)

**SAWAAL**

numCourses courses aur prerequisites diye hain, [a, b] ka matlab: a padhne se pehle b padhna zaroori hai.
Kya saare course poore kiye ja sakte hain? true ya false lautao.

**Example 1**
```
Input:  numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: false
Kyun:   1 ke liye 0 pehle chahiye, aur 0 ke liye 1 pehle chahiye = CYCLE.
        dono ek doosre ka wait karte rahenge, koi shuru hi nahi hoga.
```

**Example 2**
```
Input:  numCourses = 2, prerequisites = [[1,0]]
Output: true
Kyun:   pehle 0 padho (use kuch nahi chahiye), phir 1. Dono ho gaye.
```

**Example 3**
```
Input:  numCourses = 3, prerequisites = [[1,0],[2,1],[0,2]]
Output: false
Kyun:   1 ko 0 chahiye, 2 ko 1 chahiye, 0 ko 2 chahiye: 0 -> 1 -> 2 -> 0 gol chakkar (CYCLE).
        teeno me se kisi ko bina shart shuru nahi kar sakte.
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** ([a, b] = a padhne se PEHLE b zaroori; teer tu lagayega)
>
> ```
> numCourses = 2 dono me
> A: prerequisites [[1,0]]
> B: prerequisites [[1,0],[0,1]]
>
> (0)          (1)
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> A: pehle 0, phir 1   ->  true
> B: 0 ko 1 chahiye, 1 ko 0   ->  false
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> teer "pehle wala -> baad wala",  indegree = kitne prereq abhi bache
> A   [1, 0] padha   teer 0 -> 1 ya 1 -> 0?   indegree kiska 1?
> A   indegree [0, 1]   0 ready, queue me   pop 0 -> 1 ka indegree 0, ready
> B   indegree [1, 1]   kisi ka 0 nahi, queue khaali
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. [a, b] me se kaun pehle wala? Teer kis se kis pe, aur indegree kiska badhega?
> 2. A me 2 course padhe, B me ek bhi nahi. True / false kis ginti se tay karoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Kahn BFS (topo):** `u = it[1]`, `v = it[0]` (pre -> course), `indegree[v]++`; indegree 0 wale queue me.
> - **har pop pe:** padosi ka `indegree--`, 0 hua to ready, queue me.
> - **`return ans.size() == numCourses`:** cycle wale ka indegree kabhi 0 nahi, queue me aata hi nahi.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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



<br>

<p align="center">████████████████</p>

<br>

### ▸ BUILD ORDER — ready me se SABSE CHHOTA pehle

**SAWAAL**

n module hain (0 se n-1). [a -> b] ka matlab: a banne ke baad hi b ban sakta hai.
Ek baar me ek hi module banta hai.
Jo module ready hain (jinki saari dependency ban chuki), unme se sabse chhote number wala pehle banao.
Poora order lautao. Cycle ho to khaali list.

**Example 1**
```
Input:  n = 4, edges = [0->1]
Output: 0 1 2 3
Kyun:   shuru me ready = {0, 2, 3} (1 ko 0 chahiye). Sabse chhota 0 bana.
        ab 1 bhi ready: {1, 2, 3}. Sabse chhota 1, phir 2, phir 3.
        (queue lagate to 0 2 3 1 aata: 1 baad me ready hua to line me peeche lagta)
```

**Example 2**
```
Input:  n = 3, edges = [2->0, 1->0]
Output: 1 2 0
Kyun:   0 ko 1 aur 2 dono chahiye. Shuru me ready = {1, 2}.
        sabse chhota 1, phir 2. Ab 0 ki saari dependency ban gayi, 0 aakhri.
```

**Example 3**
```
Input:  n = 4, edges = [3->1, 2->1, 1->0]
Output: 2 3 1 0
Kyun:   1 ko 2 aur 3 chahiye, 0 ko 1 chahiye. Shuru me ready = {2, 3}.
        2 bana (1 abhi bhi 3 ka wait kar raha), phir 3. Ab 1 ready, phir 0.
```

**Example 4**
```
Input:  n = 2, edges = [0->1, 1->0]
Output: []
Kyun:   0 ko 1 chahiye, 1 ko 0 chahiye = CYCLE. Koi ready hi nahi, khaali list.
```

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
- Course Schedule me ready course queue me jis order me aaye usi order me nikle. Yahan ready me se kaun pehle nikalna hai?
- copy pe n=4, [3->1, 2->1, 1->0] bana: shuru me ready kaun, unme se pehle kaun banega? 1 kab ready hua?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> n = 6, [5->2, 5->0, 4->0, 4->1, 2->3, 3->1]
>
> 5 ---> 2 ---> 3 ---> 1
> 5 ---> 0
> 4 ---> 0
> 4 ---> 1
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> shuru me sirf 4, 5 pe koi shart nahi   ->  4 5 0 2 3 1
> ```
>
> **▸ CODE KI TARAH CHAL** (Course Schedule wala indegree)
>
> ```
> indegree   0:2  1:2  2:1  3:1  4:0  5:0     ready {4, 5}
> 4 bana     0:1  1:1                         ready {5}
> 5 bana     2:0  0:0                         ready {2, 0}   -> agla kaun?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 5 ke baad dabbe me 2 aur 0 aaye. Dabba queue hota to agla kaun nikalta, aur poora order kya banta? Sahi `4 5 0 2 3 1` se mila?
> 2. 1 dabbe me kab aaya? 4 ke baad hi kyun nahi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **min-heap:** `priority_queue<int, vector<int>, greater<int>>`, daalne ka order bhool ke sabse chhota `top()` pe. Queue hota to `4 5 2 0 3 1` (galat).
> - **1 tab hi** jab 4 AUR 3 dono ban chuke (indegree 0).
> - **`vector<int> ans;` khaali se,** ant me `ans.size() == n` nahi to cycle -> `{}`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): CLONE / deep-copy (BFS + map purana -> naya; map = cycle-rok + clone-dhundo) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: map me purana -> naya. Naya nahi bana to banao, phir naye JODO.**
> Khaas lines:
> ```
> Clone Graph (LC-133)
> if (!node)
>     return nullptr;                                (khaali graph)
> unordered_map<Node *, Node *> mp;                  (purana -> naya)
> Node *clone = new Node();
> clone->val = node->val;
> mp[node] = clone;                                  (shuru wala bhi map me)
> q.push(node);
> while (!q.empty()) {
>     Node *curr = q.front();
>     q.pop();
>     for (auto &it : curr->neighbors) {
>         if (mp.find(it) == mp.end()) {             (iska naya abhi nahi bana)
>             Node *newClone = new Node();
>             newClone->val = it->val;
>             mp[it] = newClone;
>             q.push(it);
>         }
>         mp[curr]->neighbors.push_back(mp[it]);     (JODNE wali line, if ke BAHAR)
>     }
> }
> return mp[node];
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ shuru me `mp[node] = clone` nahi likha tha.
>
> **Raasta:** `[[2],[1]]`, 1 se shuru.
>
> ```
> 1 nikla
> padosi 2          uska naya 2' bana, map me gaya
> ab jodna hai      2' ko 1' ki list me
> ```
>
> - Map me 1 ke saamne kya likha hai?
> - `mp[curr]->neighbors` pe kya hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kuch nahi, 1 map me hai hi nahi.
> - `mp[curr]` = NULL, crash.
> - Isliye queue me daalne se pehle `mp[node] = clone;`
>
> </details>
>
> **JODNE KA JAAL: ye line `if` ke ANDAR ya BAHAR?**
> test case: adjList = [[2],[1]]   (1 aur 2 ek doosre ke padosi)
> ```
> ANDAR likhi:
> pop 1   padosi 2, map me nahi   ->  2' bana,  1' ki list me 2'
> pop 2   padosi 1, map me HAI    ->  if ke andar gaye hi nahi
> ```
>
> - 2' ki list me kya aaya?
> - Kya aana chahiye tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kuch nahi, khaali reh gayi.
> - 1' aana chahiye tha.
> - Isliye line if ke BAHAR: naya pehle se ho tab bhi JODO.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ "deep copy" padhte hi Copy List with Random Pointer (LC-138) pe chala gaya (24-Nov).
>
> **Raasta:** sawaal me node ke andar ungli rakho: `neighbors` likha hai ya `next` + `random`?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `neighbors` likha hai = ye wala, Clone Graph (BFS + map).
> - `next` + `random` hota = LC-138.
>
> </details>
>
> Copy pe likh: 1-2, 2-3, 3-4, 4-1 (chaukor). 1 se shuru, har pop pe map me kya juda?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> shuru      1 juda
> pop 1      2 aur 4 jude
> pop 2      3 juda
> pop 4      naya kuch nahi, sirf jodna
> pop 3      naya kuch nahi, sirf jodna
> ```
>
> </details>

### ▸ CLONE GRAPH (LC-133)

**SAWAAL**

Ek juda hua (connected), bina disha wala graph ka ek node diya hai.
Poore graph ki nayi copy (deep copy) banao: naye node aur naye neighbours.
Copy ka wahi node lautao.

**Example 1**
```
Input:  adjList = [[2,4],[1,3],[2,4],[1,3]]
Output: [[2,4],[1,3],[2,4],[1,3]]   (sab naye node)
Kyun:   square 1-2-3-4-1: node 1 ke padosi 2, 4 · node 2 ke 1, 3 · node 3 ke 2, 4 · node 4 ke 1, 3.
        shakal wahi dikhegi, par har node ka naya clone,
        aur clone ke neighbours bhi clone hi, purane nahi.
```

**Example 2**
```
Input:  adjList = [[]]
Output: [[]]
Kyun:   ek hi node 1, koi padosi nahi. Uska ek naya clone, padosi list khaali.
```

**Example 3**
```
Input:  adjList = []
Output: []
Kyun:   graph khaali, node hi nahi mila (null). Copy bhi khaali.
```

**Example 4**
```
Input:  adjList = [[2],[1]]
Output: [[2],[1]]   (sab naye node)
Kyun:   1 aur 2 ek doosre ke padosi. Dono ke naye clone, aur 1' ka padosi 2' (purana 2 nahi).
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (DEEP COPY = har node ka NAYA node, aur naye ki padosi list me bhi NAYE node; purane pe koi teer nahi)
>
> ```
> adjList [[2],[1]]   (node 1 ka padosi 2, node 2 ka padosi 1)
>
> purana:   1 ------- 2
>
> naya:     1'        2'      <- yahan banenge, abhi khaali
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1' -- 2'  (1' ka padosi 2', 2' ka padosi 1')   ->  1' lautao
> ```
>
> **▸ CODE KI TARAH CHAL** (ek map: purana -> uska naya, queue me purane node)
>
> ```
> shuru   1 ka clone 1' bana, 1 queue me                  1' map me likha?
> pop 1   padosi 2, clone nahi bana -> 2' bana, map 2 -> 2', 2 queue me   1' ki list me 2'
> pop 2   padosi 1, clone pehle se bana   -> naya nahi; par 2' ki list me 1' jude ya nahi?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har padosi pe do kaam: (1) clone bana hua hai? nahi to banao (2) curr' ki list me iska clone jodo. Pehla kabhi-kabhi, doosra kab-kab? Agar 1' map me hota hi nahi, pop 2 pe kya hota?
> 2. "Clone bana hua hai?" map se kaise poochhoge ki poochhne se hi khaali entry na ban jaaye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **BFS + map (purana -> clone):** map hi cycle-rok aur clone-dhundo dono.
> - **seed bhi map me:** `mp[node] = clone` shuru me, warna jodte waqt `mp[curr]` = NULL, crash.
> - **BANANA sirf naye pe** (`mp.find(it) == mp.end()`, `mp[it]` nahi: wo khaali entry bana deta) + push. **JODNA har baar:** `mp[curr]->neighbors.push_back(mp[it])`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> start node ka seed `mp[node] = clone` nahi (jodte waqt `mp[curr]` = NULL, crash) · check `mp[it]` se (khaali entry ban jaati, `find` se)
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
    mp[node] = clone;                       // ★ seed bhi map me: warna neeche mp[curr] = NULL, crash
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



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: WEIGHTED SHORTEST PATH  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Dijkstra -> Cheapest Flights Within K Stops (LC-787) -> Min Cost to Connect All Points (LC-1584, Prim).**
>
> Dhaancha = Dijkstra (tera hi code):
> ```
> adj[u].push_back({v, w});
> adj[v].push_back({u, w});                          (undirected -> dono taraf)
> vector<int> dist(n, 1e9);
> dist[src] = 0;
> pq.push({0, src});                                 (min-heap: {distance, node})
> while (!pq.empty()) {
>     int wt = pq.top().first;
>     int node = pq.top().second;
>     pq.pop();
>     if (wt > dist[node])
>         continue;                                  (purana, mehenga parcha)
>     for (auto &it : adj[node]) {
>         if (wt + it.second < dist[it.first]) {
>             dist[it.first] = wt + it.second;
>             pq.push({wt + it.second, it.first});
>         }
>     }
> }
> return dist;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Dijkstra):** sirf `adj[u]` me daala, `adj[v]` me nahi ("ohhhh shit").
>
> **Raasta:** edges 0-1 (4), 0-2 (1), 1-2 (2), 1-3 (1), 2-3 (5), src = 0. Sahi `[0, 3, 1, 4]`. Sirf adj[u] bhara hai.
>
> - 2 ki list me 1 hai?
> - 0 -> 2 -> 1 wala sasta raasta bana?
> - Galat wala kya lauta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi. 1-2 sirf 1 ki list me gaya.
> - Nahi bana. 1 tak 4 hi raha, 1 + 2 = 3 mila hi nahi.
> - `[0, 4, 1, 5]`. Isliye dono taraf daalo: `adj[u]` me v, `adj[v]` me u.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Dijkstra):** purana parcha chhodne wali line me `wt >= dist[node]` likha tha.
>
> **Raasta:** sabse pehla pop {0, src}.
>
> - wt kitna, dist[src] kitna?
> - `>=` se kya hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Dono 0.
> - 0 >= 0 sach, src hi chhoot gaya. Kuch push nahi hua, baaki sab 1e9 reh gaye.
> - Isliye sirf `>`: barabar wala taaza parcha hai.
>
> </details>
>
> Ab sirf "kya badla":
> ```
> Cheapest Flights Within K Stops (LC-787)           <- heap ki jagah QUEUE, aage STOPS
>     adj[it[0]].push_back({it[1], it[2]});          (flight ek hi taraf ki)
>     vector<int> dist(n, 1e9);                      (dist yahan bhi, Dijkstra jaisa)
>     dist[src] = 0;
>     q.push({0, {src, 0}});                         ({stops, {node, distance}})
>
>     har pop pe:
>         auto &it = q.front();
>         int stops = it.first;
>         int node = it.second.first;
>         int distance = it.second.second;           (queue wali distance, dist[node] nahi)
>         q.pop();
>         if (stops > k)
>             continue;
>
>     uske har padosi pe:
>         int v = it.first;
>         int adjEdgeDistance = it.second;
>         if (distance + adjEdgeDistance < dist[v] && stops <= k) {
>             dist[v] = distance + adjEdgeDistance;
>             q.push({stops + 1, {v, distance + adjEdgeDistance}});
>         }
>
>     return dist[dst] == 1e9 ? -1 : dist[dst];
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Cheapest Flights, LC-787):** Prim dimaag me tha, dist array hi bhool gaya (20-Dec).
>
> **Raasta:** sawaal ki aakhri line pe ungli: "sab ko jodne ki keemat" maanga hai ya "src se dst tak ka KUL kiraya"?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - KUL kiraya. Isliye Dijkstra wala `dist(n, 1e9)`.
> - Sirf sab ko jodna ho (Prim) tab vis + sum.
>
> </details>
>
> **JAAL (Cheapest Flights, LC-787): distance ya dist[node]?** test case: 0->1 (1), 0->2 (5), 1->2 (1), 2->3 (1), src = 0, dst = 3, k = 1, sahi output 6
> ```
> pop {0, 0, 0}     push {1, 1, 1}   aur   push {1, 2, 5}      ({stops, node, distance})
> pop {1, 1, 1}     2 tak 1 + 1 = 2 sasta   ->   dist[2] = 2,   push {2, 2, 2}
> pop {1, 2, 5}     iski apni distance 5, par dist[2] ab 2
> ```
>
> Ab 2 -> 3 (1) jodna hai:
>
> - Queue wali distance me joda to kitna? dist[2] me joda to kitna?
> - dist[2] = 2 wala raasta 3 tak kitne stop leta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 5 + 1 = 6, sahi. 2 + 1 = 3, galat.
> - 0 -> 1 -> 2 -> 3 = 2 stop, k = 1 se zyada.
> - Isliye hamesha queue wali `distance`, `dist[node]` nahi.
>
> </details>
>
> Copy pe likh (Cheapest Flights, LC-787): 0 -> 1 (100), 1 -> 2 (100), 0 -> 2 (500), k = 1, sahi 200.
>
> - Heap ho to 0 ke baad kaun pehle nikalta?
> - Queue me stops kahan rukwate?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 (100), kyunki sasta. Heap daam dekhta, stops ka order toot jaata.
> - `if (stops > k) continue;`
>
> </details>
>
> ```
> Min Cost to Connect All Points (LC-1584, Prim)     <- heap wahi, par dist[] NAHI: vis[] + sum
>
>     1. edges khud banao, har jodi ek baar (j = i + 1 se)
>            int d = abs(x1 - x2) + abs(y1 - y2);
>            adj[i].push_back({j, d});
>            adj[j].push_back({i, d});
>
>     2. vector<bool> vis(n, false);
>        int sum = 0;
>        pq.push({0, 0});                            ({wt, node}, node 0 se shuru)
>
>     3. har pop pe:
>            if (vis[node])
>                continue;
>            vis[node] = true;
>            sum += wt;                              (pop pe hi jodo)
>
>     4. uske har padosi pe:
>            if (vis[ngbr] == false)
>                pq.push({ngbrWt, ngbr});            (sirf EDGE ka wt, poora raasta nahi)
>
>     5. return sum;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(Min Cost to Connect, LC-1584):** loop se pehle `vis[0] = true` likh diya (18-Dec).
>
> **Raasta:** pehla pop {0, 0}. `if (vis[node])` pe ungli rakho.
>
> - vis[0] kya hai?
> - Uske aage ki lines chali?
> - Jawab kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pehle se true.
> - Nahi, seedha `continue`. Kuch push nahi hua.
> - 0, galat.
> - BFS me vis PUSH pe lagta, yahan POP pe: `vis[node] = true;`
>
> </details>

### ▸ DIJKSTRA

**SAWAAL**

n node, bina disha wale weight wale edges {u, v, w} aur ek source diya hai.
Source se har node tak pahunchne ka sabse kam kul weight lautao.

**Example 1**
```
Input:  n = 4, edges = 0-1(4), 0-2(1), 1-2(2), 1-3(1), 2-3(5), src = 0
Output: [0,3,1,4]
Kyun:   node 2: seedha 0->2 = 1.
        node 1: seedha 0->1 = 4, par 0->2->1 = 1 + 2 = 3 sasta. To 3.
        node 3: 0->2->1->3 = 1 + 2 + 1 = 4, jabki 0->2->3 = 1 + 5 = 6. To 4.
```

**Example 2**
```
Input:  n = 3, edges = 0-1(1), 1-2(1), 0-2(5), src = 0
Output: [0,1,2]
Kyun:   node 2: seedha 0->2 = 5, par 0->1->2 = 1 + 1 = 2 sasta. To 2.
```

**Example 3**
```
Input:  n = 2, edges = 0-1(7), src = 1
Output: [7,0]
Kyun:   source 1 hai, to node 1 tak 0. Node 0 tak sirf ek edge, weight 7.
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (edge pe number = weight; kam edge wala raasta zaroori nahi sasta ho)
>
> ```
> n = 4, src = 0
>
>        4
>   0 ------- 1
>   |       / |
>  1|    2/   |1
>   |   /     |
>   2 ------- 3
>        5
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> node 1: 0 -> 2 -> 1 = 3 (seedha 4 se sasta)   node 3: 0 -> 2 -> 1 -> 3 = 4   ->  [0, 3, 1, 4]
> ```
>
> **▸ CODE KI TARAH CHAL** (dist = abhi tak ka sabse sasta, dist[0] = 0; ek dabba, sabse kam dist pehle nikle)
>
> ```
> pop (0, node 0)   padosi 1 = 0 + 4 = 4,  padosi 2 = 0 + 1 = 1   -> dono dabbe me
> dabba: (4, node 1), (1, node 2)                                  -> pehle kaun nikle? 4 pakki hai?
> pop (1, node 2)   2 se 1 = 1 + 2 = 3 < 4  -> dist[1] = 3, dabbe me   2 se 3 = 6
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Dabbe me pair kis order me rakhoge ki sabse kam dist upar aaye? Aur baaki dist shuru me kis number se bharoge ki pehla mila raasta hamesha "sasta" lage?
> 2. Aage chal ke (4, node 1) bhi niklega, jab dist[1] = 3 ho chuka. Isse aage chaloge? Aur (0, node 0) bhi dist[0] ke barabar tha: "purani" ki jaanch barabar pe bhi lagti to src hi chhoot jaata?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **min-heap `{dist, node}`:** dist pehle, warna node number se khulta (node baar-baar khulta).
> - **`dist(n, 1e9)`, `dist[src] = 0`:** INF se, warna relax kabhi sach nahi.
> - **STALE skip `if (wt > dist[node]) continue;`** sirf `>`: barabar wala taaza entry hai. **RELAX** `wt + edge < dist[nbr]` -> dist update, phir push. Undirected me `adj[u]` aur `adj[v]` dono.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> heap me `{node, dist}` (node baar-baar khulta) · stale skip `wt >= dist[node]` (src khud skip, sab INF) · `dist[]` 0 se (relax kabhi sach nahi)
>
> Undirected graph me sirf `adj[u]` me daala, `adj[v]` me nahi ("ohhhh shit"). Haath se trace kiya tab pakda.
>
> </details>

<br>

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** visited kyun nahi: dist[] + STALE-skip = visited ka kaam; strict relax -> undirected me bhi loop nahi
> negative weight -> Dijkstra FAIL (dist ghatta rehta) -> Bellman-Ford.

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
                                            // ★ dist PEHLE: {node, dist} likha to node NUMBER se khulta: copy wale graph me
                                            //   node 1 (dist 4) pehle nikla, jabki asli 3 (0 -> 2 -> 1); node baar-baar khulta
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
            // ★ < strict: <= hota to barabar dist pe bhi dobara push (jawab same, kaam faltu);
            //   0 wt ki edge ho to 0 <-> 1 ek doosre ko push karte rehte, kabhi na rukta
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



<br>

<p align="center">████████████████</p>

<br>

### ▸ CHEAPEST FLIGHTS WITHIN K STOPS (LC-787)

**SAWAAL**

n shehar, flights {from, to, price} (ek taraf).
src se dst sabse sasta kiraya, beech me ZYADA SE ZYADA k stop.
Raasta nahi -> -1.

**Example 1**
```
Input:  n = 4, flights = 0->1(100), 1->2(100), 2->0(100), 1->3(600), 2->3(200), src = 0, dst = 3, k = 1
Output: 700
Kyun:   0->1->3 = 100 + 600 = 700, beech me 1 stop (1). Chalega.
        0->1->2->3 = 100 + 100 + 200 = 400 sasta hai, par beech me 2 stop (1, 2) > k. Nahi chalega.
        isliye 700.
```

**Example 2**
```
Input:  n = 3, flights = 0->1(100), 1->2(100), 0->2(500), src = 0, dst = 2, k = 1
Output: 200
Kyun:   0->1->2 = 100 + 100 = 200, beech me 1 stop. Seedha 0->2 = 500 se sasta.
```

**Example 3**
```
Input:  n = 3, flights = 0->1(100), 1->2(100), 0->2(500), src = 0, dst = 2, k = 0
Output: 500
Kyun:   k = 0: beech me koi stop nahi chalega, to 0->1->2 band.
        bacha sirf seedha 0->2 = 500.
```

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH**
>
> ```
> n = 4, src = 0, dst = 3, k = 1
>
>   0 --100--> 1 --600--> 3
>   ^          |          ^
>  100        100        200
>   |          v          |
>   +--------- 2 ---------+
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 0 -> 1 -> 2 -> 3 = 400 sasta, par beech me 2 stop (1, 2) > k
> 0 -> 1 -> 3 = 700, beech me 1 stop   ->  700
> ```
>
> **▸ CODE KI TARAH CHAL** (queue {stops, node, kiraya}, dist [0, INF, INF, INF])
>
> ```
> nikla {0, 0, 0}     0->1 = 100              -> daala {1, 1, 100}
> nikla {1, 1, 100}   1->2 = 200, 1->3 = 700  -> daala {2, 2, 200}, {2, 3, 700}
> nikla {2, 2, 200}   yahan se 2->3 = 400 banta -> ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. {2, 2, 200} nikla: ise aage chalne doge? Kis cheez se rokoge?
> 2. Queue me entries kis order me nikli: sabse saste kiraye ke, ya stops ke? Heap (sabse sasta pehle) chahiye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`if (stops > k) continue;`** {2, 2, 200} yahin rukta, 400 wala raasta nahi banta.
> - **plain queue, heap nahi:** har entry stops + 1 se aati, queue apne aap stops ke order me. Kiraya jodo entry ki apni dist se, `dist[node]` se nahi.
> - Arpan (29-Nov): "stops +1 me hi aata, priority queue ka koi matlab nahi, hum distance nahi rakh rahe. Distance pe chalo to priority queue usko rakhne se mana kar deta."
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> Pehli baar (29-Nov) 11/11, par code LeetCode se uthaya tha, phir dry run maanga.
>
> Darr (7-Dec): "priority queue ki jagah queue laga dun, ya k stops me kuch aur laga dun." Pehchaan: stops ki had = queue, sirf sasta = Dijkstra heap.
>
> (20-Dec REDO_1, 11/11) Prim dimaag me tha, isliye shuru me dist array bhool gaya. **Galti:** Prim jaisa socha (wahan dist array nahi, sirf vis + sum). **Sahi:** yahan Dijkstra wala `dist(n, 1e9)` chahiye, har shehar ka ab tak ka sabse sasta. **Kyun:** Prim me har node ek baar judta hai, kiraya jodna nahi; yahan raaste ka kul kiraya chahiye, isliye dist.
>
> </details>

<br>

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** shart = STOPS ki had, sirf sasta nahi. Queue me har cheez stops +1 se aati, isliye queue apne aap stops ke order me chalti (level = stops), heap ki zaroorat hi nahi. dist[] sirf faltu push rokta.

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

    // ★ plain queue, heap nahi: har entry stops + 1 se aati, queue apne aap stops ke order me
    //   heap (dist se) + stale skip lagaya to 0->1(1), 0->2(5), 1->2(1), 2->3(1), k=1 me {5, node 2} stale ban ke chhoota: -1, sahi 6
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
                                           //   upar wale graph me {1, node 2, 5}: apni 5 se 2->3 = 6 (sahi);
                                           //   dist[2] = 2 leta to 3 aata = galat (wo 0->1->2 wala, 2 stop ka raasta)
        q.pop();

        if (stops > k)                     // ★ k se zyada stop -> aage nahi
        {
            continue;
        }

        for (auto &it : adj[node])
        {
            int v = it.first;
            int adjEdgeDistance = it.second;
            // ★ dist[v] sirf faltu (mehenga) push rokta, stale skip nahi; stops <= k upar continue ke baad hamesha sach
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



<br>

<p align="center">████████████████</p>

<br>

### ▸ MIN COST TO CONNECT ALL POINTS (LC-1584)

**SAWAAL**

2D plane pe points diye hain: points[i] = [xi, yi].
Do points jodne ki cost = Manhattan distance = |xi - xj| + |yi - yj|.
Saare points jodne ki MINIMUM cost lautao. Har do points ke beech EK hi raasta ho (cycle nahi).

**Example 1**
```
Input:  points = [[0,0],[2,2],[3,10],[5,2],[7,0]]
Output: 20
Kyun:   (0,0)-(2,2) = 4, (2,2)-(5,2) = 3, (5,2)-(7,0) = 4, (2,2)-(3,10) = 9.
        4 + 3 + 4 + 9 = 20. Isse sasta koi jod nahi.
```

**Example 2**
```
Input:  points = [[3,12],[-2,5],[-4,1]]
Output: 18
Kyun:   (3,12)-(-2,5) = 5 + 7 = 12, (-2,5)-(-4,1) = 2 + 4 = 6. 12 + 6 = 18.
```

**Example 3**
```
Input:  points = [[0,0]]
Output: 0
Kyun:   ek hi point, jodna kuch nahi.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar DIJKSTRA ka bhai.
- Dijkstra ne queue me kya daala tha, aur sawaal ne kya maanga tha? Yahan sawaal kya maang raha hai: shuru se poora raasta, ya bas jodne ki keemat?
- dist[] yahan chahiye? Ya kisi aur cheez se pata chalega ki point jud chuka?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (MIK video jaisa: 2D plane pe points plot karo, har point ko index ka naam do = node)
>
> ```
> points = [[0,0],[2,2],[3,10],[5,2],[7,0]]
>
>   y
>  10 |          2 (3,10)
>     |
>     |
>   2 |      1 (2,2)          3 (5,2)
>   0 |  0 (0,0)                       4 (7,0)
>     +------------------------------------------ x
>
> edge ka weight = |x1 - x2| + |y1 - y2|   (sawaal ne diya)
>   0-1 = |2-0| + |2-0|  = 2 + 2 = 4
>   1-3 = |5-2| + |2-2|  = 3 + 0 = 3
>   1-2 = |3-2| + |10-2| = 1 + 8 = 9
>   3-4 = |7-5| + |0-2|  = 2 + 2 = 4
>   2-3 = |5-3| + |2-10| = 2 + 8 = 10
>   0-3 = |5-0| + |2-0|  = 5 + 2 = 7
> ```
>
> **▸ AANKH SE DEKH** (jodne ke bahut tareeke, sab "connected", par keemat alag)
>
> ```
> ek tareeka:     0-1, 1-2, 2-3, 3-4, 0-3  =  4 + 9 + 10 + 4 + 7 = 34   (sab jude, par mehenga)
> doosra tareeka: 0-1, 1-3, 1-2, 3-4       =  4 + 3 + 9 + 4      = 20   (isse sasta nahi)
>
> "sab connected + kul weight MINIMUM" = MST  ->  Prim
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> Pehle adj khud banao (sawaal ne edges nahi diye, sirf points):
> ```
> i = 0:  j = 1, 2, 3, 4      (j = i + 1 se)
>         0-1 ki distance nikaali  ->  adj[0] me {1, 4}  aur usi waqt adj[1] me {0, 4}
> i = 1:  j = 2, 3, 4         (1-0 dobara nahi, i = 0 pe ho chuka)
> ```
>
> Phir Prim (dabba {wt, node}, sabse chhota pehle; vis sab false; sum = 0):
>
> ```
> nikla {0, 0}   sum = 0    daala 1:4  2:13  3:7  4:7
> nikla {4, 1}   sum = 4    daala 2:9  3:3  4:7
> nikla {3, 3}   sum = 7    daala 2:10  4:4
> nikla {4, 4}   ...
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Node 1 se daalte waqt 3 ke liye `3` daala ya `4 + 3 = 7`? Kyun?
> 2. Aage chal ke {7, 3} bhi niklega, jab 3 jud chuka. Tab kya?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **adj khud banao:** `j = i + 1` se, aur `adj[i]` + `adj[j]` dono ek saath, taaki i = 1 pe 1-0 dobara na nikaalna pade (MIK).
> - **sirf edge ka wt push:** sawaal poora raasta nahi, jodne ki keemat maang raha hai. Isliye `dist + wt` nahi, sirf `wt`.
> - **`if (vis[node]) continue;`** jud chuka to dobara nahi jodna. {7, 3} yahin chhoot jaata.
> - **pop pe `sum += wt`:** jab node pehli baar nikla, wahi sabse sasti jod thi.
> - **Pehle kahan fisla (REDO_1, 18-Dec):** loop se pehle `vis[0] = true` likh diya ("kisi sawaal me dekha tha"). Pehla pop {0, 0} hi `continue` ho jaata, kuch push nahi, Example 1 pe jawab 0 (sahi 20). BFS me vis PUSH pe lagta hai, yahan POP pe.
> - Arpan (16-Dec): "Prim alag algorithm nahi, Dijkstra hi hai. dist ki jagah sirf wt, relax nahi, vis + sum. Dijkstra me poora raasta maanga tha, isliye dist; yahan nahi maanga."
>
> </details>

<br>

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** "return the minimum cost to make all points connected" = sab jude + kul weight minimum = MST (MIK: "sawaal padhte hi pakda"). Code = Dijkstra, bas 2 line badli: push me sirf edge wt, dist[] ki jagah vis[] + pop pe sum. Edges nahi diye to pehle adj khud banao.
>
> **JUDA:** Dijkstra (upar, wahi heap + {wt, node}) · Cheapest Flights (upar, wahi parivaar) · source: codestorywithMIK Graph Concepts video 35 (youtube hsr7KolYDH0).

**CODE**
```cpp
int dijkstra(int n, vector<vector<pair<int, int>>> &adj)
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<bool> vis(n, false);
    pq.push({0, 0}); // {distance, node}
    int sum = 0;

    while (!pq.empty())
    {
        int wt = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (vis[node])                  // ★ jud chuka -> dobara nahi
            continue;

        vis[node] = true;
        sum += wt;                      // ★ pop pe jodo: pehli baar nikla = sabse sasti jod

        for (auto &it : adj[node])
        {
            int ngbr = it.first;
            int ngbrWt = it.second;
            if (vis[ngbr] == false)
            {
                pq.push({ngbrWt, ngbr}); // ★ sirf EDGE ka wt (Dijkstra me dist + wt tha)
                                         //   node 1 (wt 4) se 3 ke liye 3 daalo, 4 + 3 = 7 nahi:
                                         //   sawaal jodne ki keemat maang raha, sum me sirf edge 1-3 = 3 judni hai
            }
        }
    }
    return sum;
}

int minCostConnectPoints(vector<vector<int>> &points)
{
    int n = points.size();
    vector<vector<pair<int, int>>> adj(n);

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)   // ★ j = i + 1 se: har jodi ek hi baar (j = 0 se hota to 1-0 dobara, 0-0 bhi)
        {
            int x1 = points[i][0];      // points = [[0,0],[2,2],[3,10],[5,2],[7,0]], i = 0, j = 1
            int y1 = points[i][1];      //   points[0] = [0,0]  ->  x1 = 0, y1 = 0   ([0] = x, [1] = y)

            int x2 = points[j][0];      //   points[1] = [2,2]  ->  x2 = 2, y2 = 2
            int y2 = points[j][1];

            int d = abs(x1 - x2) + abs(y1 - y2);   // |0 - 2| + |0 - 2| = 2 + 2 = 4

            adj[i].push_back({j, d});   // ★ dono ek saath: 0-1 nikla to adj[0] me {1, 4} aur adj[1] me {0, 4},
            adj[j].push_back({i, d});   //   taaki i = 1 pe 1-0 dobara na nikaalna pade; sirf adj[i] = 1 ko 0 dikhta hi nahi
        }
    }

    return dijkstra(n, adj);
}
```

**Milte-julte (mann ho to):** LC-1135 Connecting Cities With Minimum Cost



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: WEIGHTED SHORTEST PATH  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): DSU / Union-Find (groups / same-set + edges ek-ek MERGE; BFS = pura traverse, DSU = incremental) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, alag family: DSU.** Groups banane hain, edge ek-ek aati hai aur do group jodti hai.
> Khaas lines:
> ```
> DSU (Union-Find)
> parent[i] = i;                                     (har node khud apna leader)
> rnk[i] = 0;
>
> find:   if (x == parent[x])
>             return x;
>         return parent[x] = find(parent[x]);        (raaste ko seedha leader se jodo)
>
> unite:  int u_x = find(x);                         (x nahi, x ka LEADER jodo)
>         int u_y = find(y);
>         if (u_x == u_y)
>             return;                                (pehle se ek group)
>         if (rnk[u_x] < rnk[u_y])
>             parent[u_x] = u_y;                     (chhota rank bade ke neeche)
>         else if (rnk[u_y] < rnk[u_x])
>             parent[u_y] = u_x;                     (tab bhi chhota rank neeche)
>         else {
>             parent[u_y] = u_x;
>             rnk[u_x]++;                            (rnk sirf yahan badhta)
>         }
>
> ginti:  for (int i = 0; i < n; i++)
>             if (dsu.find(i) == i)                  (ek leader = ek group)
>                 count++;
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ `unite` me x aur y khud jod diye, unke leader nahi.
>
> **Raasta:** 0-1 jud chuke. Ab unite(1, 2), aur seedha `parent[1] = 2` kar diya.
>
> ```
> node                 :  0   1   2
> pehle parent         :  0   0   2
> parent[1] = 2 ke baad:  0   2   2
> ```
>
> - 0 ka leader kaun?
> - 2 ka leader kaun?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 0 khud.
> - 2 khud. 0 alag reh gaya, group toot gaya.
> - Isliye pehle `find(1)` = 0 nikaalo, phir 0 aur 2 ko jodo.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ same group dekhne ke liye `parent[x] == parent[y]` likha tha.
>
> **Raasta:** parent [0, 0, 1], yaani 2 -> 1 -> 0. x = 2, y = 0.
>
> - parent[2] kya, parent[0] kya?
> - Asal me 2 aur 0 ek group me hain?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 aur 0, alag dikhe.
> - Haan, teeno ek group.
> - Isliye `find(x) == find(y)`: dono ka leader 0.
>
> </details>
>
> **Copy pe likh:** n = 5, edges `[[0,1],[1,2],[3,4]]`. Saare unite ho gaye.
>
> - Kis-kis i pe `find(i) == i`?
> - count kitna?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - i = 0 aur i = 3 pe.
> - 2.
>
> </details>

### ▸ DSU (Union-Find)

**SAWAAL**

n node (0 se n-1) aur bina disha wale edges diye hain.
Union-Find (DSU) se batao ki kitne alag group hain.

**Example 1**
```
Input:  n = 5, edges = [[0,1],[1,2],[3,4]]
Output: 2
Kyun:   0-1, 1-2 jude: group {0, 1, 2}, ek leader.
        3-4 jude: group {3, 4}, doosra leader. Dono ke beech koi edge nahi. Kul 2.
```

**Example 2**
```
Input:  n = 4, edges = [[0,1],[2,3],[1,2]]
Output: 1
Kyun:   pehle {0, 1} aur {2, 3} do group bane.
        phir edge 1-2 ne dono group jod diye: {0, 1, 2, 3}. Ek hi group.
```

**Example 3**
```
Input:  n = 3, edges = []
Output: 3
Kyun:   koi edge nahi, har node akela apna leader: {0}, {1}, {2}. Kul 3.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
0 --- 1 --- 2        3 --- 4
leader 0              leader 3
parent[i] == i sirf 0 aur 3 ka -> 2 group
```

</details>

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar CONNECTED COMPONENTS se milta-julta (kitne group).
- Wahan poora graph BFS se ghooma tha. Yahan edges ek-ek karke aa rahi: [0,1] aate hi 0 aur 1 ek group me kaise likhoge?
- Phir [1,2] aaya: 2 kis leader ke neeche jaayega?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (har group ka ek LEADER (root): node ka parent uske upar wala, root ka parent khud wahi)
>
> ```
> n = 5, edges [[0,1],[1,2],[3,4]]
>
> node   :  0  1  2  3  4
> parent :  0  1  2  3  4     (shuru me har node khud apna leader)
> rnk    :  0  0  0  0  0
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> {0, 1, 2} aur {3, 4}   ->  2
> ```
>
> **▸ CODE KI TARAH CHAL** (har edge pe unite; chhoti rnk bade ke neeche, barabar ho to y x ke neeche + x ki rnk + 1)
>
> ```
> unite(0,1)   dono khud leader, rnk barabar   -> 1 ko 0 ke neeche   parent [0, 0, 2, 3, 4], rnk[0] = 1
> unite(1,2)   seedha parent[1] = 2 laga do?   -> 0 kahan gaya, 0 aur 2 ek group dikhte?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. unite(1,2) me kise kiske neeche lagana chahiye? 1 ka asli leader kaise nikaaloge, aur raaste me jo node chadhe unhe agli baar ke liye kya likh doge?
> 2. Maan lo parent [0, 0, 1] (2 -> 1 -> 0). `parent[2] == parent[0]` kya kehta? Aur ant me group kaise ginoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **find + path compression:** `if (x == parent[x]) return x;  return parent[x] = find(parent[x]);`
> - **unite ROOT pe:** `u_x = find(x)`, `u_y = find(y)`, same to return; chhoti rnk wala root bade ke neeche, barabar pe `parent[u_y] = u_x`, `rnk[u_x]++`.
> - **same group = `find(x) == find(y)`,** ginti = `if (dsu.find(i) == i) count++` (sirf root apna parent khud).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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


