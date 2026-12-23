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
- **Surrounded Regions / Pacific Atlantic:** boundary se ULTA DFS (andar se mat dhoondho).
- **Prim (Min Cost to Connect All Points):** Dijkstra hi, bas dist ki jagah sirf wt push.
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
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `vis` pop pe mark, source mark nahi (cycle se dobara push) · `== destination` padosi push karte waqt (src == dst chhoota)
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
> **▸ COPY + TEMPLATE** (graph copy pe likh, phir har STEP ke neeche wala node chala; atka tabhi neeche CODE khol)
>
> ```
> n = 3, edges [[0,1],[1,2],[2,0]], source = 0, destination = 2
>
>   0 ------- 1               edge bina disha ki: 0-1 matlab 0 se 1 bhi, 1 se 0 bhi
>    \       /
>     \     /
>        2                    0 aur 2 ke beech seedha edge   ->  true
>
>
> STEP 1: adj banao
>
>     edges pe loop         ->  u = it[0],  v = it[1]
>                               adj[u].push_back(v);
>                               adj[v].push_back(u);
>         [0,1]             adj[0] me 1, adj[1] me 0      dono taraf kyun: undirected
>         teeno ke baad     0: 1, 2     1: 0, 2     2: 1, 0
>
>
> STEP 2: q,  vis = n saare false
>
>     q.push(source);
>         queue [0]                              shuru wala andar
>
>     vis[source] = true;
>         vis[0] = true                          source bhi mark, warna cycle se 0 phir push
>                                                <- YAHAN FISLA THA
>
>
> STEP 3: jab tak q khaali nahi
>
>     node nikaalo (front, pop)
>
>     node == destination   ->  return true;
>         0 nikla           0 == 2 ? nahi        padosi dekho
>                                                pop pe kyun: source = destination = 0 bhi pakda jaata
>                                                <- YAHAN FISLA THA (push pe poochha tha)
>
>     har padosi it pe loop
>     !vis[it]              ->  vis[it] = true;
>                               q.push(it);
>         0 ke padosi 1, 2  dono naye            dono mark, queue [1, 2]
>                                                push ke saath hi mark kyun: pop pe mark karte to
>                                                2 queue me do baar jaata     <- YAHAN FISLA THA
>
>
> STEP 4: return false;                          queue khaali, destination nahi mila
>                                                (Example 1: 5 doosre group me)
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **BFS kyun:** source se jahan tak pahunch sakte ho sab dekh lo, beech me destination mila to true.
> - **`vis` kyun:** 0-1-2 gol hai. Bina `vis` ghoom ke 0 baar-baar andar aata. Har padosi pe ek hi sawaal, pehle aa chuka ya naya.
> - **bahar loop kyun nahi:** sirf source ka group dekhna hai, baaki group se matlab nahi.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche CONNECTED COMPONENTS (LC-323) aur CLONE GRAPH (LC-133) me.
> ```
> CONNECTED COMPONENTS (LC-323)
> sawaal       kitne alag group hain
> kyun wahi    ek group poora ghoomna = yahi BFS
> badla 1      source ek nahi        har andekhe i se BFS shuru, count++
> badla 2      STEP 3 me             node == destination wali line nahi
>
> CLONE GRAPH (LC-133)
> sawaal       poore graph ki nayi copy banao
> kyun wahi    ek node diya, wahin se poora graph ghoomna = yahi BFS
> badla 1      vis ki jagah          mp = purana node -> naya node (mp me hai = dekh chuke)
> badla 2      har padosi pe         naya nahi bana to banao, phir hamesha jodo
> ```

**Milte-julte (mann ho to):** LC-841 Keys and Rooms



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: COUNT COMPONENTS  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 4 sawaal EK HI PARIVAAR ke: Number of Islands (LC-200) -> Number of Connected Components in an Undirected Graph (LC-323) -> Is Graph Bipartite? (LC-785) -> Max Area of Island (LC-695).** Dil sabka: bahar loop har ANDEKHE pe ek naya traversal.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `grid[i][j] == '0'` bounds se pehle (bahar index padha) · base me `'0'` check nahi (paani pe bhi chalta rehta, DFS kabhi rukta nahi)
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
> **▸ COPY + TEMPLATE** (grid copy pe likh, phir har STEP ke neeche wala cell chala; atka tabhi neeche CODE khol)
>
> ```
>           j=0 j=1 j=2          '1' = zameen, '0' = paani
>   i=0  [   1   1   0  ]        upar / neeche / left / right se jude, tircha nahi
>   i=1  [   1   0   0  ]
>   i=2  [   0   0   1  ]        {(0,0), (0,1), (1,0)} ek island, (2,2) akela doosra   ->  2
>
> m = row,  n = col,  count = 0                  alag vis nahi: '1' ko '0' kar dena hi vis
>
> pehli call: DFS(0, 0)                          STEP 1 ko pehla '1' yahin milta
>
>
> DFS(i, j) = ek island poora dubo do
>
>     grid ke bahar  ||  grid[i][j] == '0'   ->  return;
>         DFS(-1, 0)        i < 0                bahar, yahin ruko
>                                                bahar PEHLE kyun: warna grid[-1][0] padha, crash
>                                                <- YAHAN FISLA THA
>         DFS(1, 1)         paani                ruko
>                                                '0' kyun dekha: warna paani pe bhi chalta rehta
>                                                <- YAHAN FISLA THA (ye check hi nahi tha)
>
>     grid[i][j] = '0';
>         (0,0)             1 se 0               dekh liya, dobara nahi ginna
>
>     chaaron taraf DFS:    (i + 1, j)  (i - 1, j)  (i, j + 1)  (i, j - 1)
>         (0,0) ka neeche   (1,0) zameen         ye bhi dubega
>         (0,0) ka upar     (-1,0) bahar         wahin se laut aaya
>         (0,0) ka right    (0,1) zameen         ye bhi dubega
>         (0,0) ka left     (0,-1) bahar         wahin se laut aaya
>
>
> STEP 1: poore grid pe loop (i, j)
>
>     grid[i][j] == '1'     ->  DFS(i, j);
>                               count++;
>         (0,0)             1 hai                naya island, (0,1) aur (1,0) bhi dube, count 1
>         (0,1)             ab 0                 (0,0) wale island me aa chuka, count nahi badhega
>         (2,2)             1 hai                naya island, count 2
>
>
> STEP 2: return count;                          2
>
> grid ke bahar = i < 0  ||  i >= m  ||  j < 0  ||  j >= n
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **bahar loop kyun:** island alag-alag jagah pade hain. Ek DFS ek hi island dubata, doosra dhoondhne ko poora grid ghoomna padega.
> - **DFS kyun:** ek '1' mila to usse jude saare '1' usi island ke. Sabko abhi dubo do, warna wahi island dobara gina jaayega.
> - **`'0'` kar dena kyun:** wahi vis hai. Alag vis banane ki zaroorat nahi.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche teeno bhai me: CONNECTED COMPONENTS (LC-323), IS BIPARTITE (LC-785), MAX AREA OF ISLAND (LC-695).
> ```
> CONNECTED COMPONENTS (LC-323)
> sawaal       n node aur edges diye, kitne alag group hain
> kyun wahi    har andekhe pe naya traversal, count++
> badla 1      grid ka loop (i, j)    ki jagah   i = 0 se n - 1
> badla 2      grid[i][j] == '1'      ki jagah   !vis[i]
> badla 3      DFS chaaron taraf      ki jagah   BFS, padosi adj[node] se
>
> IS BIPARTITE (LC-785)
> sawaal       node do group me baanto, har edge ke dono sire alag group me
> kyun wahi    graph tukdon me ho sakta, har andekhe node pe naya BFS
> badla 1      grid[i][j] == '1'      ki jagah   color[i] == -1
> badla 2      count++                ki jagah   BFS false laaya to return false
> badla 3      andekhe padosi ko ulta rang, dekha hua same rang ka nikla to false
>
> MAX AREA OF ISLAND (LC-695)
> sawaal       sabse bade island me kitne cell
> kyun wahi    wahi grid, wahi dubana
> badla 1      DFS base me            return;    ki jagah   return 0;
> badla 2      DFS ke ant me          return 1 + left + right + upar + neeche;
> badla 3      count++                ki jagah   ans = max(ans, DFS(i, j));
> ```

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `count++` / BFS `if (!vis[i])` ke bahar (har node gina = n) · start node mark nahi (start dobara q me)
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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
0 --- 1 --- 2        3 --- 4
do tukde, beech me koi edge nahi -> 2
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar ISLANDS ka bhai.
- Islands me padosi grid ke 4 cells the. Yahan grid nahi, padosi kahan se milenge?
- copy pe n=4, edges [[0,1],[2,3]] bana: Islands jaisa outer loop chalao, naya group kab gina?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = bahar upar wale ISLANDS ka loop, andar PATH EXISTS ka BFS
>
> ```
> n = 5, edges [[0,1],[1,2],[3,4]]       group = edges se aapas me jude nodes,
>                                                seedhe ya beech wale node se ho ke
> 0 --- 1 --- 2        3 --- 4
>                                        {0, 1, 2} aur {3, 4}   ->  2
>
>
> STEP 1: adj banao, dono taraf (undirected)     Path Exists ka STEP 1 hi
>         q,  vis = n saare false,  count = 0
>
>
> STEP 2: i = 0 se n - 1 loop                    Islands me yahan (i, j) tha
>
>     !vis[i]               ->  q.push(i);
>                               vis[i] = true;
>                               count++;
>                               BFS:  node nikaalo, har padosi it pe loop
>                                     !vis[it]   ->  vis[it] = true;
>                                                    q.push(it);
>         i = 0             andekha              naya group, count 1.  BFS: 0 -> 1 -> 2
>                                                0 bhi mark kyun: warna 1 nikalne pe padosi 0
>                                                andekha dikhta, dobara q me     <- YAHAN FISLA THA
>         i = 1             vis                  i = 0 wale BFS me aa chuka, kuch nahi
>         i = 2             vis                  kuch nahi
>         i = 3             andekha              naya group, count 2.  BFS: 3 -> 4
>         i = 4             vis                  kuch nahi
>                                                count++ aur BFS dono if ke ANDAR kyun:
>                                                bahar likha to har node gina, 5 aata
>                                                <- YAHAN FISLA THA
>
>
> STEP 3: return count;                          2
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **bahar loop kyun:** 0 se chale to 3 aur 4 tak kabhi nahi pahunchoge. Alag tukde ke liye naya BFS chahiye.
> - **BFS andar kyun:** ek hi baar me poora group mark ho jaata, isliye us group ka doosra node dobara nahi gina jaata.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Bahar ka loop upar ISLANDS me, andar ka BFS upar PATH EXISTS me. Neeche IS BIPARTITE (LC-785) me bhi yahi.
> ```
> sawaal       node do group me baanto, har edge ke dono sire alag group me
> kyun wahi    wahi bahar loop, wahi BFS
> badla 1      vis                    ki jagah   color (-1 = andekha)
> badla 2      dekhe hue padosi ko chhodo nahi, milao: same rang to return false
> ```

**Milte-julte (mann ho to):** LC-547 Number of Provinces



<br>

<p align="center">████████████████</p>

<br>

### ▸ IS BIPARTITE (LC-785)

**SAWAAL**

Adjacency list wala graph diya hai.
Kya saare nodes ko do group me aise baant sakte hain ki har edge ke dono sire alag group me hon?
true ya false lautao.

**JOD ↑**

<details open><summary>Jod dekh</summary>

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> BFS shuru me `color[node] = 0` nahi (flip `1 - (-1)` = 2) · outer loop me har node pe BFS (purana rang badal deta)
>
> - 7-Oct + 19-Oct grill: "do team / do kamre, jhagde wale alag" sun ke DSU bola (19-Oct Kahn bhi socha). DSU jude logon ko SAME group me daalta, yahan jude ko ALAG chahiye = 2 rang wala BFS. Cycle to dono me hai: n = 4, [[0,1],[1,2],[2,3],[3,0]] -> true; n = 3, [[0,1],[1,2],[2,0]] -> false.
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
> Jawab upar "TU YAHAN FISLA THA" wale dabbe me.

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala CONNECTED COMPONENTS hi, vis ki jagah RANG
>
> ```
> graph = [[1,3],[0,2],[1,3],[0,2]]              graph[i] = node i ke padosi
>                                                adj nahi banana, graph khud adj hai
>   0 ------- 1
>   |         |                                  0, 2 ek rang; 1, 3 doosra rang
>   |         |                                  har edge ke dono sire alag   ->  true
>   3 ------- 2
>
> m = graph.size()
> color = m saare -1                             -1 = abhi koi rang nahi (0 aur 1 asli rang)
>
> pehli call: BFS(0)                             STEP 1 ko 0 hi pehla bina rang wala mila
>
>
> BFS(node), true / false lautata
>
>     q.push(node);
>     color[node] = 0;
>         color[0] = 0                           shuru wale ko rang zaroor kyun: warna padosi ka
>                                                ulta rang 1 - (-1) = 2     <- YAHAN FISLA THA
>
>     node nikaalo, har padosi it pe loop
>
>     color[it] == -1            ->  color[it] = 1 - color[node];
>                                    q.push(it);
>         0 nikla           1, 3 bina rang       dono ko ulta rang 1, queue [1, 3]
>         1 nikla           2 bina rang          2 ko ulta rang 0, queue [3, 2]
>
>     color[it] == color[node]   ->  return false;
>         1 nikla           0 ka rang 0          1 ka rang 1, alag, theek
>         3 nikla           2 ka rang 0          3 ka rang 1, alag, theek (naya rang nahi, sirf milao)
>                                                NAYA kyun: Components me dekha hua chhod diya tha
>
>     queue khaali               ->  return true;
>                                                is tukde me koi takraav nahi
>
>
> STEP 1: i = 0 se m - 1 loop                    kyun: graph tukdon me ho sakta
>
>     color[i] == -1             ->  BFS(i) false laaya to return false;
>         i = 0             bina rang            BFS(0) chala, true laaya
>         i = 1, 2, 3       rang mil chuka       BFS dobara nahi     <- YAHAN FISLA THA
>                                                ek tukda fail = poora fail
>
>
> STEP 2: return true;
> ```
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

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **rang kyun, vis kyun nahi:** sirf "dekha ya nahi" kaafi nahi. Ye bhi yaad rakhna hai ki node kis group me gaya. -1 = andekha, isliye color hi vis.
> - **`1 - color[node]` kyun:** jude hue ko ALAG group chahiye. 0 ka ulta 1, 1 ka ulta 0.
> - **false kab:** edge ke dono sire same rang nikle, ab koi raasta nahi bacha.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar CONNECTED COMPONENTS (LC-323) me, wahan color ki jagah vis.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `grid[i][j] == 0` bounds se pehle (bahar index padha)
>
> `ans = INT_MIN` se shuru kiya (aadat). Area kabhi minus nahi, `ans = 0` hi.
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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
1 1 0        A A .
1 0 0   ->   A . .      A = 3 cell, B = 1 cell
0 0 1        . . B      kitne island nahi, sabse bade ka SIZE maanga -> 3
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar ISLANDS ka bhai.
- Islands me kitne tukde hain wo gina tha. Yahan har tukde ka kya ginna hai, aur DFS ko kya lautana padega?
- copy pe [[1,1],[1,0]] bana: (0,0) se dubaate hue har cell pe kitna juda, ant me kitna aaya?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala ISLANDS hi copy kar, bas teen jagah badla (AREA = us tukde me kitne cell)
>
> ```
>           j=0 j=1 j=2          1 = zameen, 0 = paani (yahan number 1 / 0 hai, '1' nahi)
>   i=0  [   1   1   0  ]
>   i=1  [   1   0   0  ]        {(0,0), (0,1), (1,0)} = 3 cell
>   i=2  [   0   0   1  ]        (2,2) = 1 cell            ->  sabse bada 3
>
>
> DFS base:    grid ke bahar  ||  grid[i][j] == 0   ->  return 0;
>         DFS(-1, 0)        bahar                0 kyun: bahar ya paani ka area 0
>                                                bahar PEHLE, grid baad     <- YAHAN FISLA THA
>
>
> DFS ant:     return 1 + left + right + upar + neeche;
>         DFS(1, 0)         1 + 0 + 0 + 0 + 0 = 1      1 kyun: ye cell khud bhi zameen
>                                                      chaaron taraf paani / boundary / duba hua
>         DFS(0, 0)         1 + 0 + 1 + 0 + 1 = 3      right (0,1) se 1, neeche (1,0) se 1
>
>
> STEP 1: ans = 0                                island hi nahi to 0
>                                                INT_MIN nahi: area kabhi minus nahi hota
>                                                <- YAHAN FISLA THA
>         grid[i][j] == 1   ->  ans = max(ans, DFS(i, j));      (Islands me count++ tha)
>         (0,0)             max(0, 3) = 3
>         (2,2)             max(3, 1) = 3        chhota island, ans wahi
>
>
> STEP 2: return ans;                            3
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **wahi Islands kyun:** tukda dhoondhna aur dubana wahi hai, bas ab har DFS batata hai is cell se kitne cell dube.
> - **max kyun:** kitne island nahi, sabse bade ka size maanga hai.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar NUMBER OF ISLANDS (LC-200) me. Iske neeche koi bhai nahi, parivaar yahin khatam.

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
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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
> **▸ COPY + TEMPLATE** (Striver ke board ki do tasveer; copy pe likh, phir har STEP ke neeche wala cell chala; atka tabhi neeche CODE khol)
>
> ```
>   (1) boundary se connected NAHI             (2) boundary se connected
>
>              j = 0       j = m - 1                      j = 0       j = m - 1
>   i = 0        X  X  X  X                    i = 0        X  O  X  X
>                X  X  X  X                                 X  O  X  X
>                X  O  O  X                                 X  O  O  X
>                X  O  O  X                                 X  O  X  X
>   i = n - 1    X  X  X  X                    i = n - 1    X  X  O  O
>
>   saare 4 O -> X                             kuch nahi badla
>
> boundary pe O = ek taraf se bahar khula -> kabhi surrounded nahi. Usse connected O bhi nahi.
>
> n = row, m = col, dirs = 4 padosi, vis = n x m saare 0
>
> pehli call: dfs(0, 1)                          tasveer 2 me STEP 1 ko pehla O yahin mila
>
>
> dfs(row, col) = is O se jude saare O pe vis
>
>     vis[row][col] = 1;
>         vis[0][1] = 1
>
>     dirs pe loop          ->  newRow = row + it[0],  newCol = col + it[1]
>     mat ke andar  &&  !vis[newRow][newCol]  &&  mat[newRow][newCol] == 'O'
>                           ->  dfs(newRow, newCol);
>         (0,1) ka upar     (-1,1) bahar         nahi jaana (andar PEHLE dekha, mat baad me)
>         (0,1) ka left     (0,0) X              nahi jaana
>         (0,1) ka right    (0,2) X              nahi jaana
>         (0,1) ka neeche   (1,1) O, vis nahi    dfs(1, 1)
>                                                aage (1,1) -> (2,1) -> (2,2)
>                                                     (2,1) -> (3,1)
>
>
> STEP 1: boundary, do loop
>
>     j = 0 se m - 1        first row (0, j)      last row (n - 1, j)
>     i = 0 se n - 1        first col (i, 0)      last col (i, m - 1)
>
>     chaaron pe shart ek hi:    !vis  &&  'O'   ->  dfs
>         (0,1)             O, vis nahi          dfs: (1,1) (2,1) (2,2) (3,1) bhi vis
>         (4,2)             O, vis nahi          dfs: (4,3) bhi vis
>         (4,3)             O, par vis           dobara nahi
>         first col         koi O nahi           kuch nahi
>         last col          (4,3) pehle se vis   kuch nahi
>
>         tasveer 1         boundary pe O nahi   dfs ek baar bhi nahi chala
>
>
> STEP 2: poora board
>
>     !vis  &&  'O'         ->  mat[i][j] = 'X';
>         tasveer 2         saaton O vis         koi X nahi, board same
>         tasveer 1         (2,1) (2,2)          bina vis ke O, chaaron X
>                           (3,1) (3,2)
>                                                !vis kyun: boundary tak raasta nahi = surrounded
>                                                vis HAI = boundary se juda, waisa hi chhodo
>
> mat ke andar = newRow >= 0, newRow < n, newCol >= 0, newCol < m
> ```
>
> **Teeno jagah wahi shart: `!vis && 'O'`.** STEP 1 me us pe dfs, STEP 2 me us pe X.
>
> **Copy pe likh (tasveer 2):** upar ke board me sirf (0,1) ko X kar do.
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

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **ulta kyun:** surrounded dhoondhne ki jagah, boundary se connected wale pehle pakdo. Wo kabhi X nahi banenge.
> - **boundary hi kyun:** bahar khulne ka raasta sirf chaar edge se: first row, last row, first col, last col.
> - **vis kyun:** "ye O bach gaya" ka nishaan. STEP 2 me jis O pe nishaan nahi, wahi surrounded.

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Ye tune khud pakda (19-Dec, REDO_1 10/10):** "Boundary se shuru karo. Jo boundary se connected hai, wo kabhi surrounded ho hi nahi sakta, kyunki ek taraf se bahar khula hai. To boundary se DFS chala ke sabko visited kar do. Jo visited ho gaye, wo hamare nahi, wo convert hone ke nahi. Isliye aakhri for loop me `!vis` likha tha."
>
> Ratta nahi, pattern hai: kuch "andar band" dhoondhna ho to andar se mat dhoondho, BOUNDARY se ulta chalo. Pacific Atlantic bhi yahi (neeche).

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale PACIFIC ATLANTIC (LC-417) me.
> ```
> sawaal       kis-kis cell se paani DONO samundar tak pahunchta
> kyun wahi    har cell se mat dhoondho, boundary se andar chalo, vis mark, phir poora board
> badla 1      ek vis                 ki jagah   do: pacificVisited, atlanticVisited
> badla 2      padosi 'O' ho          ki jagah   padosi ki height badi ya barabar
>              (iske liye pichhle cell ki height, prevCellVal, saath bhejo)
> badla 3      !vis  &&  'O'  ->  X   ki jagah   dono vis true  ->  ans me daalo
> ```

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> (REDO_1, 19-Dec) return wali if me `&&` likh diya: `if (prevCellVal > heights[row][col] && vis[row][col])`. Sahi `||`: koi EK bhi wajah ho (padosi chhota YA pehle dekh chuke) to ruko. `&&` se visited cell pe dobara ghus jaata, wapas aata, wapas ghusta -> recursion kabhi nahi rukti, poora code phat jaata. Ek shabd, aur galti dhoondhna mushkil.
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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SURROUNDED REGIONS ka bhai.
- Surrounded me har O se dhoondha nahi, boundary se andar chale. Yahan har cell se dono samundar dhoondhoge, ya samundar se andar?
- Surrounded me padosi me jaane ki shart 'O' thi. Yahan kya hogi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SURROUNDED REGIONS hi (boundary se DFS, phir poora board), teen jagah badla (MIK ki video ka board)
>
> ```
> Tera board (MIK):
>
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
>
> ek cell, (1,3) = 4:
> PACIFIC:   (1,3) = 4  ->  upar (0,3) = 3    4 se 3 pe paani gira, (0,3) first row = PACIFIC
> ATLANTIC:  (1,3) = 4  ->  right (1,4) = 4   barabar, paani gaya, (1,4) last col = ATLANTIC
> dono -> (1,3) ans me
>
> har cell se dhoondhna = bahut kaam. ULTA chal: boundary wale to pehle se samundar ko
> chhoo rahe, wahin se andar
>
> dirs = 4 padosi
> m = row,  n = col,  ans khaali                 (yahan m row hai, Surrounded me n row tha)
> DO vis, dono m x n saare false                 pacificVisited, atlanticVisited
>
> pehli call: DFS(0, 0, INT_MIN, pacificVisited)
>
>
> DFS(row, col, prevCellVal, vis)                prevCellVal = jis cell se aaye uski height
>
>     heights ke bahar      ->  return;
>         (0,2) ka upar     (-1,2) bahar         yahin ruko (bahar PEHLE, heights baad me)
>
>     prevCellVal > heights[row][col]  ||  vis[row][col]   ->  return;
>
>         (0,2) = 2 = prev   ->  padosi neeche (1,2) = 3
>                                2 <= 3 ? haan -> (1,2) bhi PACIFIC
>                                (3 pe gira paani 2 pe aayega, aur 2 se PACIFIC)
>
>         (0,4) = 5 = prev   ->  padosi neeche (1,4) = 4
>                                5 <= 4 ? nahi -> is raaste se band
>                                (4 pe gira paani 5 pe chadh nahi sakta)
>
>                                                padosi bada ya barabar kyun: ulta chal rahe,
>                                                paani asal me padosi se MERE pe girega
>                                                || kyun: rukne ko koi EK wajah kaafi
>                                                <- YAHAN FISLA THA (&& likha)
>
>     vis[row][col] = true;
>
>     dirs pe loop          ->  newRow = row + it[0],  newCol = col + it[1]
>                               DFS(newRow, newCol, heights[row][col], vis);
>                                                heights[row][col] kyun: padosi ka pichhla main hoon
>         (1,4) ka raasta:  (0,3) = 3 -> (1,3) = 4 -> (1,4) = 4
>                                                ek raasta (5 wala) band, doosre se pahuncha
>
>
> STEP 1: boundary, WAHI do loop
>
>     j = 0 se n - 1        first row (0, j)  ->  pacific      last row (m - 1, j)  ->  atlantic
>     i = 0 se m - 1        first col (i, 0)  ->  pacific      last col (i, n - 1)  ->  atlantic
>
>     chaaron pe:           DFS(..., INT_MIN, uska vis)
>         (0,0) = 1         INT_MIN > 1 ? nahi   INT_MIN kyun: boundary cell height pe kabhi na ruke
>
>
> STEP 2: poora board
>
>     pacificVisited[i][j]  &&  atlanticVisited[i][j]   ->  ans.push_back({i, j});
>         (1,3)             dono T               ans me
>         (0,0)             sirf pacific T       nahi
> ```
>
> <details><summary>MIK ki tasveer, poora bhara hua (dry run ke baad khol)</summary>
>
> **MIK ki tasveer, poora bhara hua** (T = yahan se paani pahunchta):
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

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **boundary se kyun:** Surrounded me "kaun bahar se juda" dhoondha tha, yahan "kaun samundar se juda". Boundary ke cell samundar ko chhoote hi hain.
> - **do vis kyun:** ek cell pacific tak pahunchta ho aur atlantic tak nahi. Dono alag yaad rakhne padenge.
> - **prevCellVal kyun:** jaana hai ya nahi, ye pichhle cell ki height se tay hota hai.

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Ye tune khud pakda (19-Dec, REDO_1 10/10): DFS ko prev me `heights[row][col]` kyun, `heights[newRow][newCol]` kyun nahi?**
>
> Shuru me boundary pe khade, prev = `INT_MIN`, abhi koi pichhla hai hi nahi. Maan lo [1, 2, 3], 1 pe khade: 1 ki jaanch ho gayi, vis ho gaya. Ab padosi 2 ke liye "pichhla" kaun hai? Main, yaani 1. To padosi ko MERI height deni padegi, `heights[row][col]`. `heights[newRow][newCol]` bhejoge to padosi apne aap se tulna karega, pichhla chhoot jaayega (aur `newRow` abhi bahar bhi ho sakta, bound ki jaanch to DFS ke andar hoti hai).

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar SURROUNDED REGIONS (LC-130) me. Iske neeche koi bhai nahi, parivaar yahin khatam.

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
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `mins++` `while (sz--)` ke andar (har santra = ek minute) · end me sirf `return mins - 1` (`[[0]]` pe -1) · `grid = 2` pop pe (do baar push)
>
> - 21-Aug REDO_1: shuru me queue me FRESH (1) daale. Daalne hain saare SADE (2) ek saath, wahi se failta hai.
> - 21-Aug REDO_1: simple BFS chalaya, sz wala level loop nahi = minute gin hi nahi paaya. Har minute = ek level.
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
> **▸ COPY + TEMPLATE** (grid copy pe likh, phir har STEP ke neeche wala minute chala; atka tabhi neeche CODE khol)
>
> ```
>           j=0 j=1 j=2          0 = khaali, 1 = taaza, 2 = sada
>   i=0  [   2   1   1  ]        har minute sada santra upar / neeche / left / right
>   i=1  [   1   1   0  ]        ke taaze sada deta
>   i=2  [   0   1   1  ]
>
> min 1: (0,1), (1,0)   min 2: (0,2), (1,1)   min 3: (2,1)   min 4: (2,2)   ->  4
>
>
> STEP 1: q = queue {row, col},  m = row,  n = col
>
>     poore grid pe loop
>     grid[i][j] == 2       ->  q.push({i, j});
>         (0,0)             sada                 queue [(0,0)]
>                                                SAARE sade ek saath pehle hi, sadna wahin se failta
>                                                <- YAHAN FISLA THA (taaze 1 daal diye the)
>
>
> STEP 2: dirs = 4 padosi,  mins = 0
>
>     jab tak q khaali nahi
>
>     sz = q.size();                             andar wale loop se PEHLE pakdo, push se size badalta
>
>     sz baar, while (sz--)                      sirf is minute wale sade
>                                                <- YAHAN FISLA THA (ye loop hi nahi tha)
>
>         row, col padho, PHIR pop
>         4 padosi:  nR = it[0] + row,  nC = it[1] + col
>         grid ke andar  &&  grid[nR][nC] == 1   ->  grid[nR][nC] = 2;
>                                                    q.push({nR, nC});
>
>             round 1       (0,0) nikla          (0,1), (1,0) taaze, dono sade, queue me
>             round 2       (0,1), (1,0) nikle   (1,1) dono ka padosi, par ek hi baar sada
>                                                push ke saath hi 2 kyun: warna (1,1) do baar
>                                                queue me     <- YAHAN FISLA THA
>
>     mins++;                                    sz wale loop ke BAHAR: ek round = ek minute
>                                                <- YAHAN FISLA THA (andar likha tha)
>             aakhri round  (2,2) nikla          kisi ko nahi sadaya, phir bhi mins 5 ho gaya
>
>
> STEP 3: poore grid pe dobara loop
>
>     grid[i][j] == 1       ->  return -1;       koi taaza bach gaya
>         is grid me        koi 1 nahi bacha     aage chalo
>
>
> STEP 4: return mins == 0 ? mins : mins - 1;    5 - 1 = 4
>                                                - 1 kyun: aakhri round faltu tha
>                                                mins == 0 kyun: [[0]] pe loop chala hi nahi,
>                                                0 - 1 = -1 galat     <- YAHAN FISLA THA
>
> grid ke andar = nR >= 0  &&  nR < m  &&  nC >= 0  &&  nC < n
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **BFS kyun:** "kam se kam kitne minute" = lehar. Ek round me jitne sade, wo sab ek hi minute ke.
> - **saare sade pehle hi queue me kyun:** sab ek saath sadana shuru karte, koi kisi ka wait nahi karta.
> - **alag vis kyun nahi:** taaze ko 2 kar diya, wahi vis hai.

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

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche WORD LADDER (LC-127) me, par wo DOOR ka bhai: sirf "har level = ek kadam" wali ginti same.
> ```
> sawaal       beginWord se endWord tak sabse chhote raste me kitne word
> kyun wahi    "sabse chhota raasta" = level by level = BFS
>
>                    ROTTING ORANGES              WORD LADDER
> shuru              saare sade ek saath          sirf beginWord
> padosi             grid ke 4 cell, taiyaar      khud banao, har character a se z
> vis                grid[nR][nC] = 2             st.erase(word)
> ginti              sz wala loop, mins++         {word, steps} saath me, steps + 1
> lautana            mins - 1                     endWord nikla to steps
> ```

**Milte-julte (mann ho to):** LC-542 01 Matrix · LC-1162 As Far from Land as Possible



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): WORD LADDER, {word, steps} jodi, padosi = har character a-z badal ke ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: padosi list me nahi diye; har character ko a se z badlo, set me mila = padosi. Mila to set se HATAO.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `word[i]` restore nahi (word bigad jaata) · `st.erase(beginWord)` nahi (begin dobara q me) · `q.push({beginWord, 0})` (begin bhi ek word)
>
> Grill me pehle backtracking dimaag me aaya. Par kam se kam kadam = level by level = BFS (hit -> hot -> dot ...).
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
> - Neeche ke template wale trace me cog pehli baar kis steps pe mila?
> - Uske baad bhi doosre raaste dekhne padenge?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 5 pe.
> - Nahi, wahi sabse chhota hai. Ruk jao.
> - Level by level = BFS. Backtracking saare raaste ghoomta.
>
> </details>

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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar ROTTING ORANGES ka DOOR ka bhai: sirf "har level = ek kadam" wali ginti same hai. Shuruaat kitni jagah se, aur padosi kaise milenge, dono alag (10-Dec Arpan ne pakda).
- Rotting me padosi grid ke 4 cells pehle se taiyaar the aur har level = ek minute. Yahan padosi kahin likhe hi nahi: kaun padosi hai, wo kaise dhoondhoge? aur level kya gin raha?
- copy pe a -> c, list = [a,b,c] chala: level 1 me kaun, level 2 me kaun? c kis level pe mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (word copy pe likh, phir har STEP ke neeche wala word chala; atka tabhi neeche CODE khol)
>
> ```
> beginWord = "hit", endWord = "cog"
> wordList  = ["hot", "dot", "dog", "lot", "log", "cog"]
>
> ek kadam = sirf EK character badlo, naya word list me ho; hit aur cog dono gino
> hit -> hot -> dot -> dog -> cog   ->  5
>
>
> STEP 1: st = set me saari wordList             st hi vis hai: jo mila use hatao
>
>
> STEP 2: q = queue {word, steps}
>
>     q.push({beginWord, 1});
>         {hit, 1}                               1 kyun, 0 nahi: begin bhi ek word
>                                                <- YAHAN FISLA THA (0 likha)
>
>     st.erase(beginWord);
>         "a" -> "c", list ["a", "b", "c"]       "a" list me bhi hai, dobara queue me na aaye
>                                                <- YAHAN FISLA THA
>
>
> STEP 3: jab tak q khaali nahi
>
>     word, steps nikaalo (front, pop)
>
>     word == endWord       ->  return steps;
>         hit == cog ? nahi                      padosi banao
>
>     word ke har index i pe loop                padosi kahin likhe nahi, khud banane padenge
>
>         original = word[i];
>             i = 0         original = 'h'       asli character rakh lo
>
>         ch = 'a' se 'z' loop   ->  word[i] = ch;
>             i = 0         ait, bit, ... zit    koi list me nahi
>             i = 1         hat, hbt, ... hot    hot list me mila
>
>         st me mila             ->  st.erase(word);
>                                    q.push({word, steps + 1});
>             hot           st se hatao          use karte hi hatao, dobara na uthe
>                           {hot, 2} andar       hit pe steps 1 tha, + 1
>
>         word[i] = original;
>             i = 0         "zit" se "hit"       character wapas kyun: warna i = 1 pe "zot" banta,
>                                                "hot" kabhi nahi     <- YAHAN FISLA THA
>
>     poora trace:
>         pop {hit, 1}   ->  hot         push {hot, 2}
>         pop {hot, 2}   ->  dot, lot    push {dot, 3} {lot, 3}
>         pop {dot, 3}   ->  dog         push {dog, 4}
>         pop {lot, 3}   ->  log         push {log, 4}
>         pop {dog, 4}   ->  cog         push {cog, 5}
>         pop {log, 4}   ->  cog bana     push kuch nahi
>         pop {cog, 5}   ==  endWord     return 5     (hit hot dot dog cog)
>
>
> STEP 4: return 0;                              queue khaali, endWord nahi mila (Example 2)
>
> C++ ka SYNTAX:  unordered_set<string> st(begin(wordList), end(wordList));
>                 st.find(word) != st.end()      (= st me mila)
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

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **BFS kyun:** kam se kam kadam = level by level. cog pehli baar jis steps pe nikla, wahi sabse chhota.
> - **a se z kyun:** padosi list me nahi diye. Ek character badal ke jo word bane aur st me ho, wahi padosi.
> - **steps saath me kyun:** har word khud jaanta hai wo kitne number ka word hai, sz wala loop nahi chahiye.

<br>

> [!IMPORTANT]
> **★ VISITED trick (Arpan):** dict-set se word ERASE karo jaise hi use karo -> alag visited-set NAHI chahiye

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai. Upar ROTTING ORANGES (LC-994) door ka bhai: sirf "har level = ek kadam" same.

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
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `u = it[0]`, `v = it[1]` (ulti disha, indegree galat course pe)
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
> **▸ COPY + TEMPLATE** = **Kahn BFS (topo)**, tera hi code (A aur B copy pe likh, phir har STEP ke neeche dono chala; atka tabhi neeche CODE khol)
>
> ```
> [a, b] = a padhne se PEHLE b zaroori           numCourses = 2 dono me
>
> (0)          (1)                               teer tu lagayega
>
> A: prerequisites [[1,0]]                       pehle 0, phir 1             ->  true
> B: prerequisites [[1,0],[0,1]]                 0 ko 1 chahiye, 1 ko 0      ->  false
>
>
> STEP 1: adj,  indegree = numCourses saare 0    indegree = kitne prereq abhi bache
>
>     prerequisites pe loop
>
>     u = it[1];
>     v = it[0];                                 teer "pehle wala -> baad wala"
>         [1, 0]            u = 0, v = 1         teer 0 -> 1     <- YAHAN FISLA THA (ulta likha)
>
>     adj[u].push_back(v);
>     indegree[v]++;                             teer v pe laga, v ka ek prereq aur
>         A                 indegree [0, 1]
>         B                 indegree [1, 1]
>
>
> STEP 2: q,  ans khaali,  i = 0 se numCourses - 1 loop
>
>     indegree[i] == 0      ->  q.push(i);
>         A                 0 ready              queue [0]
>         B                 kisi ka 0 nahi       queue khaali
>
>
> STEP 3: jab tak q khaali nahi
>
>     node nikaalo (front, pop)
>     ans.push_back(node);
>         A                 0 nikla              ans [0]
>         B                 loop chala hi nahi   ans khaali
>
>
> STEP 4: isi while ke andar, node ke har padosi it pe loop
>
>     indegree[it]--;
>         A                 1 ka indegree 0      0 padh liya, 1 ka ek prereq poora
>
>     indegree[it] == 0     ->  q.push(it);
>         A                 1 ready              queue [1], phir 1 nikla, ans [0, 1]
>
>
> STEP 5: return ans.size() == numCourses;
>         A                 2 == 2               true
>         B                 0 == 2 ? nahi        false
>                                                cycle wale ka indegree kabhi 0 nahi,
>                                                queue me aata hi nahi
> ```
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

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **indegree kyun:** "a se pehle b" = teer. Jis pe koi teer nahi, use kisi ka wait nahi, wahi pehle padho.
> - **queue kyun:** ek course padhte hi kuch naye ready ho sakte hain, unhe line me lagate jao.
> - **ginti kyun:** gol chakkar (CYCLE) wale kabhi ready nahi hote, isliye ans chhota reh jaata.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale BUILD ORDER me.
> ```
> sawaal       module banao, ready me se sabse chhota pehle, poora order lautao
> kyun wahi    "ye pehle, phir wo" = wahi teer, wahi indegree
> badla 1      u = it[1], v = it[0]   ki jagah   u = it[0], v = it[1]     ([a -> b] = a pehle, phir b)
> badla 2      queue, front()         ki jagah   MIN-heap, top()          (ready me se chhota pehle)
> badla 3      true / false           ki jagah   ans, ya chakkar ho to {}
> ```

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `vector<int> ans(n, 0)` + `push_back` (size 2n, hamesha `{}`) · `priority_queue<int>` (max-heap) · `front()` (heap me `top()`)
>
> "4 5 0 1" socha: 1 tab hi aa sakta hai jab 4 AUR 3 dono ho chuke hon. Indegree 0 hone se pehle koi nahi nikalta.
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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar COURSE SCHEDULE ka bhai.
- Course Schedule me ready course queue me jis order me aaye usi order me nikle. Yahan ready me se kaun pehle nikalna hai?
- copy pe n=4, [3->1, 2->1, 1->0] bana: shuru me ready kaun, unme se pehle kaun banega? 1 kab ready hua?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala COURSE SCHEDULE hi copy kar, bas teen jagah badla
>
> ```
> n = 6, [5->2, 5->0, 4->0, 4->1, 2->3, 3->1]
>
> 5 ---> 2 ---> 3 ---> 1
> 5 ---> 0
> 4 ---> 0
> 4 ---> 1                                       shuru me sirf 4, 5 pe koi shart nahi
>                                                ->  4 5 0 2 3 1
>
>
> STEP 1: u = it[0];
>         v = it[1];                             [a -> b] = a pehle, phir b
>                                                (Course Schedule me ulta tha)
>         [5 -> 2]          u = 5, v = 2         teer 5 -> 2
>
>         indegree   0:2  1:2  2:1  3:1  4:0  5:0
>
>
> STEP 2: queue ki jagah MIN-heap pq             sabse chhota upar
>
>         priority_queue<int, vector<int>, greater<int>> pq;      (C++ ka SYNTAX)
>                                                greater<int> kyun: priority_queue<int> max-heap hai
>                                                <- YAHAN FISLA THA
>         indegree 0 wale   4, 5                 heap {4, 5}
>
>         vector<int> ans;                       KHAALI se: ans(n, 0) + push_back = size 2n
>                                                <- YAHAN FISLA THA
>
>
> STEP 3, 4: node = pq.top();                    heap me top(), front() nahi     <- YAHAN FISLA THA
>            pq.pop();
>            padosi ka indegree--, 0 hua to pq.push(it);
>
>         4 bana     0:1  1:1                    heap {5}
>                                                1 abhi nahi: 3 bana nahi     <- YAHAN FISLA THA
>         5 bana     2:0  0:0                    heap {0, 2}
>         0 bana                                 heap {2}
>                                                0 pehle kyun: chhota. queue hoti to 2 pehle nikalta,
>                                                4 5 2 0 3 1 (galat)
>
>
> STEP 5: ans.size() == n   ->  return ans;      6 == 6, poora order
>         warna             ->  return {};       cycle tha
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

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **indegree kyun:** a banne ke baad hi b. Wahi Course Schedule wala teer.
> - **heap kyun:** ek saath kai module ready hote, unme se sabse chhota pehle chahiye. Queue sirf aane ka order jaanti.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar COURSE SCHEDULE (LC-207) me. Iske neeche koi bhai nahi, parivaar yahin khatam.



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: TOPO SORT  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): CLONE / deep-copy (BFS + map purana -> naya; map = cycle-rok + clone-dhundo) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: map me purana -> naya. Naya nahi bana to banao, phir naye JODO.**
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> start node ka seed `mp[node] = clone` nahi (jodte waqt `mp[curr]` = NULL, crash) · check `mp[it]` se (khaali entry ban jaati, `find` se)
>
> Grill (24-Nov): "deep copy" padhte hi LC-138 Copy List with Random Pointer pe chala gaya, "graph" shabd chhoot gaya. Map wali baat sahi thi. Pehle dekh node me `neighbors` hai ya `next + random`.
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
> **▸ COPY + TEMPLATE** (DEEP COPY = har node ka NAYA node, aur naye ki padosi list me bhi NAYE node; purane pe koi teer nahi)
>
> ```
> adjList [[2],[1]]   (node 1 ka padosi 2, node 2 ka padosi 1)
>
> purana:   1 ------- 2
>
> naya:     1'        2'      <- yahan banenge, abhi khaali
>
> 1' -- 2'  (1' ka padosi 2', 2' ka padosi 1')   ->  1' lautao
>
>
> STEP 1: shuru wale ka naya banao
>
>     node NULL             ->  return nullptr;  khaali graph (Example 3)
>
>     mp = purana node -> naya node              mp hi vis hai
>     q                                          queue me PURANE node
>
>     clone = new Node();
>     clone->val = node->val;
>         1'                val 1
>
>     mp[node] = clone;
>         mp: 1 -> 1'                            shuru wala bhi map me kyun: warna jodte waqt
>                                                mp[curr] NULL, crash     <- YAHAN FISLA THA
>
>     q.push(node);
>         queue [1]
>
>
> STEP 2: jab tak q khaali nahi
>
>     curr nikaalo (front, pop), curr->neighbors ke har padosi it pe loop
>
>     (a) BANAO:   it mp me nahi   ->  newClone = new Node();
>                                      newClone->val = it->val;
>                                      mp[it] = newClone;
>                                      q.push(it);
>         pop 1             padosi 2 mp me nahi  2' bana, mp: 2 -> 2', queue [2]
>         pop 2             padosi 1 mp me HAI   naya nahi, push nahi (warna cycle me kabhi na rukta)
>                                                find se poochho: mp[it] khaali entry bana deta
>                                                <- YAHAN FISLA THA
>
>     (b) JODO:    mp[curr]->neighbors.push_back(mp[it]);
>         pop 1             1' ki list me 2'
>         pop 2             2' ki list me 1'     if ke BAHAR, har baar: naya pehle se ho tab bhi jodo
>
>
> STEP 3: return mp[node];                       1'
>
> C++ ka SYNTAX:  unordered_map<Node *, Node *> mp;
>                 mp.find(it) == mp.end()        (= mp me nahi)
> ```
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

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **BFS kyun:** sirf ek node diya hai, baaki tak uske padosi se hi pahunchoge.
> - **map kyun:** do kaam ek saath. Dekh chuke ya nahi (cycle-rok), aur purane ka naya kaun hai (clone-dhundo).
> - **do kaam alag kyun:** node ek baar banta hai, par jod har edge pe lagti hai.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar PATH EXISTS (LC-1971) wala BFS hi, vis ki jagah mp. BANAO + JODO wali baat aur kahin nahi, ye akela hai.

**Milte-julte (mann ho to):** LC-138 Copy List with Random Pointer



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: WEIGHTED SHORTEST PATH  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Dijkstra -> Cheapest Flights Within K Stops (LC-787) -> Min Cost to Connect All Points (LC-1584, Prim).**
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> heap me `{node, dist}` (node baar-baar khulta) · stale skip `wt >= dist[node]` (src khud skip, sab INF) · `dist[]` 0 se (relax kabhi sach nahi)
>
> Undirected graph me sirf `adj[u]` me daala, `adj[v]` me nahi ("ohhhh shit"). Haath se trace kiya tab pakda.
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
> **▸ COPY + TEMPLATE** = Dijkstra, tera hi code (graph copy pe likh, phir har STEP ke neeche wala node chala; atka tabhi neeche CODE khol)
>
> ```
> n = 4, src = 0                                 edge pe number = weight
>                                                kam edge wala raasta zaroori nahi sasta ho
>        4
>   0 ------- 1
>   |       / |
>  1|    2/   |1                                 node 1: 0 -> 2 -> 1 = 3 (seedha 4 se sasta)
>   |   /     |                                  node 3: 0 -> 2 -> 1 -> 3 = 4
>   2 ------- 3
>        5                                       ->  [0, 3, 1, 4]
>
>
> STEP 1: adj banao                              adj[node] me {padosi, edge ka weight}
>
>     edges pe loop         ->  u = it[0],  v = it[1],  w = it[2]
>                               adj[u].push_back({v, w});
>                               adj[v].push_back({u, w});
>         1-2 (2)           adj[1] me {2, 2},  adj[2] me {1, 2}
>                                                dono taraf kyun: warna 0 -> 2 -> 1 banta hi nahi
>                                                <- YAHAN FISLA THA (adj[v] bhool gaya)
>
>
> STEP 2: pq = MIN-heap {dist, node}
>
>     priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
>                                                (C++ ka SYNTAX)
>                                                dist PEHLE kyun: heap pehle number se kholta,
>                                                sabse sasta upar     <- YAHAN FISLA THA
>
>     dist = n saare 1e9                         dist = abhi tak ka sabse sasta
>                                                1e9 kyun: pehla mila raasta hamesha sasta lage
>                                                <- YAHAN FISLA THA (0 se bhara)
>     dist[src] = 0;
>     pq.push({0, src});
>         {0, 0}                                 0 pe khade ho, kharcha 0
>
>
> STEP 3: jab tak pq khaali nahi
>
>     wt, node nikaalo (top, pop)
>
>     wt > dist[node]       ->  continue;
>         {0, 0} nikla      0 > 0 ? nahi         aage chalo
>                                                >= nahi kyun: src hi chhoot jaata
>                                                <- YAHAN FISLA THA
>         {4, 1} nikla      4 > 3 ? haan         purana, mehenga parcha, chhodo
>
>     node ke har padosi it pe loop              it.first = padosi, it.second = edge ka weight
>
>     wt + it.second < dist[it.first]   ->  dist[it.first] = wt + it.second;
>                                           pq.push({wt + it.second, it.first});
>         {0, 0} nikla      padosi 1:  0 + 4 = 4 < 1e9      dist[1] = 4,  {4, 1} andar
>                           padosi 2:  0 + 1 = 1 < 1e9      dist[2] = 1,  {1, 2} andar
>         {1, 2} nikla      padosi 0:  1 + 1 = 2 < 0 ?      nahi, chhodo
>                           padosi 1:  1 + 2 = 3 < 4        dist[1] = 3,  {3, 1} andar
>                           padosi 3:  1 + 5 = 6 < 1e9      dist[3] = 6,  {6, 3} andar
>         {3, 1} nikla      padosi 0, 2:  7, 5              sasta nahi, chhodo
>                           padosi 3:  3 + 1 = 4 < 6        dist[3] = 4,  {4, 3} andar
>         {4, 1} nikla      purana, chhoda
>         {4, 3} nikla      kisi ko sasta nahi kiya
>         {6, 3} nikla      6 > 4, purana, chhoda
>
>
> STEP 4: return dist;                           [0, 3, 1, 4]
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **heap kyun, queue kyun nahi:** edge pe weight hai. Kam edge ka matlab sasta nahi, isliye sabse sasta pehle nikaalo.
> - **`dist[]` kyun:** ek node tak kai raaste, sabse sasta yaad rakhna hai.
> - **purana parcha kyun:** sasta raasta milte hi naya parcha daala, par purana heap me pada rehta hai.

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

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche dono bhai me: CHEAPEST FLIGHTS (LC-787) aur MIN COST TO CONNECT ALL POINTS (LC-1584, Prim).
> ```
> CHEAPEST FLIGHTS WITHIN K STOPS (LC-787)
> sawaal       src se dst sabse sasta kiraya, beech me zyada se zyada k stop
> kyun wahi    KUL kiraya chahiye, isliye wahi dist[], wahi "sasta mila to dist badlo, andar daalo"
> badla 1      adj dono taraf         ki jagah   ek hi taraf (flight u -> v)
> badla 2      heap {dist, node}      ki jagah   queue {stops, {node, distance}}
> badla 3      wt > dist[node]        ki jagah   stops > k    ->  continue
> badla 4      return dist            ki jagah   dist[dst], 1e9 hi raha to -1
>
> MIN COST TO CONNECT ALL POINTS (LC-1584, Prim)
> sawaal       saare points jodne ki sabse kam keemat
> kyun wahi    wahi MIN-heap {wt, node}, sabse sasti jod pehle nikaalo
> badla 1      edges diye nahi, points se khud banao
> badla 2      dist[]                 ki jagah   vis[] + sum
> badla 3      wt > dist[node]        ki jagah   vis[node]    ->  continue
> badla 4      push me wt + edge      ki jagah   sirf edge ka wt (poora raasta nahi, jodne ki keemat)
> ```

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> Pehli baar (29-Nov) 11/11, par code LeetCode se uthaya tha, phir dry run maanga.
>
> Darr (7-Dec): "priority queue ki jagah queue laga dun, ya k stops me kuch aur laga dun." Pehchaan: stops ki had = queue, sirf sasta = Dijkstra heap.
>
> (20-Dec REDO_1, 11/11) Prim dimaag me tha, isliye shuru me dist array bhool gaya. **Galti:** Prim jaisa socha (wahan dist array nahi, sirf vis + sum). **Sahi:** yahan Dijkstra wala `dist(n, 1e9)` chahiye, har shehar ka ab tak ka sabse sasta. **Kyun:** Prim me har node ek baar judta hai, kiraya jodna nahi; yahan raaste ka kul kiraya chahiye, isliye dist.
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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar DIJKSTRA ka bhai.
- Dijkstra me bas sabse sasta rasta chahiye tha. Yahan ek aur shart kya hai, aur wo shart har entry ke saath kaise chalegi?
- copy pe n=3, 0->1(100), 1->2(100), 0->2(500), src 0, dst 2, k=0 chala: sabse sasta rasta kaunsa, beech me kitne stop? k=0 pe kaunsa bacha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala DIJKSTRA hi copy kar, heap ki jagah QUEUE, saath me STOPS
>
> ```
> n = 4, src = 0, dst = 3, k = 1
>
>   0 --100--> 1 --600--> 3
>   ^          |          ^
>  100        100        200
>   |          v          |
>   +--------- 2 ---------+
>
> 0 -> 1 -> 2 -> 3 = 400 sasta, par beech me 2 stop (1, 2) > k
> 0 -> 1 -> 3 = 700, beech me 1 stop   ->  700
>
>
> STEP 1: adj[it[0]].push_back({it[1], it[2]});
>         0->1 (100)        adj[0] me {1, 100}   EK hi taraf: flight 0 se 1 jaati, 1 se 0 nahi
>
>
> STEP 2: q = queue {stops, {node, distance}}    Dijkstra me MIN-heap tha
>         q.push({0, {src, 0}});                 heap kyun nahi: har entry stops + 1 se aati,
>                                                queue apne aap stops ke order me
>
>         dist = n saare 1e9,  dist[src] = 0;    Dijkstra wala hi     <- YAHAN FISLA THA (bhool gaya)
>         dist              [0, 1e9, 1e9, 1e9]
>
>
> STEP 3: jab tak q khaali nahi
>
>     0 nikla to 0->1 = 100 se {1, 1, 100} queue me gaya. Ab wo nikla:
>
>     nikla             stops > k ?      padosi             ({stops, node, distance})
>     {1, 1, 100}       1 > 1 nahi       1->2 = 200, dist[2] = 200, daala {2, 2, 200}
>                                        1->3 = 700, dist[3] = 700, daala {2, 3, 700}
>     {2, 2, 200}       2 > 1 haan       yahin ruka, 2->3 = 400 wala raasta nahi banta
>
>     stops, node, distance nikaalo              distance = queue wali, IS raaste ki
>
>     stops > k             ->  continue;        Dijkstra ki "wt > dist[node]" wali line ki jagah
>
>     har padosi v, edge ka weight adjEdgeDistance
>
>     distance + adjEdgeDistance < dist[v]   ->  dist[v] = distance + adjEdgeDistance;
>                                                q.push({stops + 1, {v, distance + adjEdgeDistance}});
>                                                distance kyun, dist[node] nahi: dist[node] zyada
>                                                stop wale raaste ka ho sakta
>                                                (CODE me && stops <= k bhi hai: upar continue
>                                                ho chuka, isliye wo hamesha sach)
>
>
> STEP 4: return dist[dst] == 1e9 ? -1 : dist[dst];
>         dist[3] = 700                          1e9 hi raha = raasta nahi mila, -1
>
> C++ ka SYNTAX:  vector<pair<int, int>> adj[n];
>                 queue<pair<int, pair<int, int>>> q;
>                 it.first = stops,   it.second.first = node,   it.second.second = distance
> ```
>
> - Arpan (29-Nov): "stops +1 me hi aata, priority queue ka koi matlab nahi, hum distance nahi rakh rahe. Distance pe chalo to priority queue usko rakhne se mana kar deta."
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

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **`dist[]` kyun:** src se dst tak ka KUL kiraya chahiye, Dijkstra jaisa.
> - **queue kyun:** shart sirf sasta nahi, STOPS ki had bhi hai. Kam stop wale pehle nikalne chahiye.
> - **stops saath me kyun:** ek hi shehar pe alag raaste alag stop le ke aate hain, har entry apna stops khud rakhe.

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

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar DIJKSTRA me. Neeche Min Cost to Connect (Prim) bhi Dijkstra ka bhai hai, par wahan dist[] nahi, vis[] + sum.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> - **Pehle kahan fisla (REDO_1, 18-Dec):** loop se pehle `vis[0] = true` likh diya ("kisi sawaal me dekha tha"). Pehla pop {0, 0} hi `continue` ho jaata, kuch push nahi, Example 1 pe jawab 0 (sahi 20). BFS me vis PUSH pe lagta hai, yahan POP pe.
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

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar DIJKSTRA ka bhai.
- Dijkstra ne queue me kya daala tha, aur sawaal ne kya maanga tha? Yahan sawaal kya maang raha hai: shuru se poora raasta, ya bas jodne ki keemat?
- dist[] yahan chahiye? Ya kisi aur cheez se pata chalega ki point jud chuka?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala DIJKSTRA hi (wahi MIN-heap), dist[] ki jagah vis[] + sum (MIK video jaisa: 2D plane pe points plot karo, har point ko index ka naam do = node)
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
>
> jodne ke bahut tareeke, sab "connected", par keemat alag:
> ek tareeka:     0-1, 1-2, 2-3, 3-4, 0-3  =  4 + 9 + 10 + 4 + 7 = 34   (sab jude, par mehenga)
> doosra tareeka: 0-1, 1-3, 1-2, 3-4       =  4 + 3 + 9 + 4      = 20   (isse sasta nahi)
>
> "sab connected + kul weight MINIMUM" = MST  ->  Prim
>
> CODE me do function hain:
>         dijkstra(n, adj)                       STEP 1 se 4 (CODE me upar likha hai)
>         minCostConnectPoints(points)           STEP 5 (CODE me neeche, par chalta PEHLE yahi:
>                                                adj banata, phir dijkstra ko deta)
>
>
> STEP 1: pq = MIN-heap {wt, node}
>
>     priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
>                                                (C++ ka SYNTAX, Dijkstra wala hi)
>     vis = n saare false                        yahan vis[0] = true NAHI     <- YAHAN FISLA THA
>     pq.push({0, 0});                           node 0 se shuru, uska kharcha 0
>     sum = 0
>
>
> STEP 2: jab tak pq khaali nahi
>
>     wt, node nikaalo (top, pop)
>
>     vis[node]             ->  continue;        Dijkstra ki "wt > dist[node]" wali line ki jagah
>         {7, 3} nikla      3 jud chuka          dobara nahi jodna
>
>     vis[node] = true;                          POP pe mark (BFS me PUSH pe tha)
>
>     sum += wt;                                 pop pe jodo: pehli baar nikla = sabse sasti jod
>         nikla {0, 0}      sum = 0
>         nikla {4, 1}      sum = 4
>         nikla {3, 3}      sum = 7
>         nikla {4, 4}      sum = 11
>         nikla {9, 2}      sum = 20             beech me {7, 3} aur dono {7, 4} nikle, continue
>
>
> STEP 3: node ke har padosi ngbr, edge ka weight ngbrWt
>
>     vis[ngbr] == false    ->  pq.push({ngbrWt, ngbr});
>         nikla {0, 0}      daala 1:4  2:13  3:7  4:7          (node:wt)
>         nikla {4, 1}      daala 2:9  3:3  4:7
>                                                3 ke liye 3 daala, 4 + 3 = 7 nahi:
>                                                poora raasta nahi, sirf jodne ki keemat maangi
>         nikla {3, 3}      daala 2:10  4:4
>         nikla {4, 4}      daala 2:14
>
>
> STEP 4: return sum;                            20
>
>
> STEP 5: minCostConnectPoints: adj khud banao   sawaal ne edges nahi diye, sirf points
>
>     adj = n khaali list
>     i = 0 se,  j = i + 1 se loop
>         i = 0             j = 1, 2, 3, 4
>         i = 1             j = 2, 3, 4          1-0 dobara nahi, i = 0 pe ho chuka
>
>     x1 = points[i][0],  y1 = points[i][1]
>     x2 = points[j][0],  y2 = points[j][1]
>     d = abs(x1 - x2) + abs(y1 - y2);
>         0-1               |0 - 2| + |0 - 2| = 4
>
>     adj[i].push_back({j, d});
>     adj[j].push_back({i, d});
>         0-1               adj[0] me {1, 4}  aur usi waqt adj[1] me {0, 4}
>                                                dono ek saath kyun: taaki i = 1 pe 1-0 dobara
>                                                na nikaalna pade (MIK)
>
>     return dijkstra(n, adj);
>
> C++ ka SYNTAX:  vector<vector<pair<int, int>>> adj(n);
> ```
>
> - Arpan (16-Dec): "Prim alag algorithm nahi, Dijkstra hi hai. dist ki jagah sirf wt, relax nahi, vis + sum. Dijkstra me poora raasta maanga tha, isliye dist; yahan nahi maanga."

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **heap kyun:** har baar jude hue points se sabse sasti jod chahiye, wahi top pe.
> - **`dist[]` kyun nahi:** shuru se poora raasta nahi maanga, bas jodne ki keemat. Isliye push me sirf edge ka wt.
> - **`vis` kyun:** ek point ek hi baar judta hai. Pehli baar nikla = sabse sasti jod, baad wale mehenge.

<br>

> [!IMPORTANT]
> **PEHCHAAN / SAAR:** "return the minimum cost to make all points connected" = sab jude + kul weight minimum = MST (MIK: "sawaal padhte hi pakda"). Code = Dijkstra, bas 2 line badli: push me sirf edge wt, dist[] ki jagah vis[] + pop pe sum. Edges nahi diye to pehle adj khud banao.
>
> **JUDA:** Dijkstra (upar, wahi heap + {wt, node}) · Cheapest Flights (upar, wahi parivaar) · source: codestorywithMIK Graph Concepts video 35 (youtube hsr7KolYDH0).

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Upar DIJKSTRA me. Iske neeche koi bhai nahi, parivaar yahin khatam.

**Milte-julte (mann ho to):** LC-1135 Connecting Cities With Minimum Cost



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: WEIGHTED SHORTEST PATH  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): DSU / Union-Find (groups / same-set + edges ek-ek MERGE; BFS = pura traverse, DSU = incremental) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, alag family: DSU.** Groups banane hain, edge ek-ek aati hai aur do group jodti hai.
>
> **Pehle sawaal padh.** Template aur "ye template aur kahan" sawaal ke neeche hain.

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

> [!CAUTION]
> $\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$
>
> `unite` me `x`-`y` khud joda (root nahi, group toota) · same group? `parent[x] == parent[y]` (`find(x) == find(y)` chahiye)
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

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
0 --- 1 --- 2        3 --- 4
leader 0              leader 3
parent[i] == i sirf 0 aur 3 ka -> 2 group
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar CONNECTED COMPONENTS se milta-julta (kitne group).
- Wahan poora graph BFS se ghooma tha. Yahan edges ek-ek karke aa rahi: [0,1] aate hi 0 aur 1 ek group me kaise likhoge?
- Phir [1,2] aaya: 2 kis leader ke neeche jaayega?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (har group ka ek LEADER (root): node ka parent uske upar wala, root ka parent khud wahi)
>
> ```
> n = 5, edges [[0,1],[1,2],[3,4]]               {0, 1, 2} aur {3, 4}   ->  2
>
> class DSU ke andar:  parent, rnk               rnk = tree ki approx height
>
>
> STEP 1: DSU(n)
>
>     parent.resize(n);
>     rnk.assign(n, 0);
>     i = 0 se n - 1 loop   ->  parent[i] = i;   shuru me har node khud apna leader
>
>         node   :  0  1  2  3  4
>         parent :  0  1  2  3  4
>         rnk    :  0  0  0  0  0
>
>
> STEP 2: find(x) = x ka LEADER
>
>     x == parent[x]        ->  return x;
>         find(0)           parent[0] = 0        khud ka parent khud = leader, yahin ruko
>
>     return parent[x] = find(parent[x]);
>         maan lo parent [0, 0, 1], yaani 2 -> 1 -> 0
>         find(2)           leader 0             raaste me hi parent[2] = 0 likh do, agli baar seedha
>
>
> STEP 3: unite(x, y)
>
>     unite    leader       rnk              kya hua                      parent
>     0, 1     0 aur 1      0, 0 barabar     1 ko 0 ke neeche             [0, 0, 2, 3, 4]
>                                            rnk[0] = 1
>     1, 2     0 aur 2      1, 0             chhota 2 ko 0 ke neeche      [0, 0, 0, 3, 4]
>              (1 ka leader 0 hai, isliye 0 aur 2 judenge)
>
>     u_x = find(x);
>     u_y = find(y);                             x, y khud nahi, unke LEADER jodo
>                                                <- YAHAN FISLA THA
>
>     u_x == u_y                 ->  return;     pehle se ek group
>
>     rnk[u_x] < rnk[u_y]        ->  parent[u_x] = u_y;       chhota rank bade ke neeche
>     warna rnk[u_y] < rnk[u_x]  ->  parent[u_y] = u_x;
>     warna barabar              ->  parent[u_y] = u_x;
>                                    rnk[u_x]++;              rnk sirf yahan badhta
>
>
> STEP 4: ginti, countComponents(n, edges)
>
>     DSU dsu(n);
>     edges pe loop         ->  dsu.unite(e[0], e[1]);
>     count = 0
>     i = 0 se n - 1 loop
>     dsu.find(i) == i      ->  count++;         ek leader = ek group
>         i = 0             find 0 = 0           count 1
>         i = 1, 2          leader 0             nahi
>         i = 3             find 3 = 3           count 2
>         i = 4             leader 3             nahi
>     return count;                              2
>
>
> same group?   find(x) == find(y)               parent[x] == parent[y] nahi:
>                                                parent beech wala ho sakta
>                                                <- YAHAN FISLA THA
> ```

> [!NOTE]
> **YE TEMPLATE YAHAN KYUN?**
> - **leader kyun:** group ka naam chahiye. Do node ek group me = dono ka leader ek.
> - **unite kyun:** edges ek-ek karke aati hain, har edge do alag group ko ek kar deti hai.
> - **rank + seedha leader kyun:** tree lamba na ho, warna har baar leader dhoondhne me poora raasta chadhna padta.

<details open><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Aur kahin nahi, ye akela hai. Upar CONNECTED COMPONENTS (LC-323) ka sawaal yahi hai, par wahan BFS se
> poora graph ghoomte hain, yahan edges ek-ek karke group jodti hain.

**Milte-julte (mann ho to):** LC-684 Redundant Connection · LC-547 Number of Provinces


