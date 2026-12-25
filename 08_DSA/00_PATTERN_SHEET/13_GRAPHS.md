# PATTERN 13: GRAPHS

Graph = tree + 2 cheez: `left / right` ki jagah `adj[node]`, aur cycle ho sakti hai isliye `vis`.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| A se B pahunch sakte? | ek BFS, bahar koi loop nahi | Path Exists |
| kitne group / kitne tukde | har andekhe pe naya traversal, count++ | Islands, Components |
| sabse bada tukda | wahi, bas DFS ginti lautaye | Max Area |
| do group, jude hue ALAG group me | 2 rang wala BFS | Bipartite |
| jude hue SAME group me, edge ek-ek aati | DSU | DSU |
| ghira hua / dono kinaron tak pahunche | boundary se ULTA DFS | Surrounded, Pacific |
| kam se kam minute / kadam | BFS, level by level | Rotting, Word Ladder |
| pehle ye, phir wo / teer wala chakkar | indegree | Course Schedule, Build Order |
| deep copy, node me `neighbors` | BFS + map (purana -> naya) | Clone Graph |
| sabse sasta, edge pe weight | min-heap | Dijkstra |
| sabse sasta + zyada se zyada k stop | Dijkstra, heap ki jagah queue | Cheapest Flights |
| sabko jodo, kul kharcha minimum | Dijkstra, dist ki jagah vis + sum | Prim |
| sirf 1 se bhara RECTANGLE | graph nahi, stack | Maximal Rectangle (06 STACK) |

---

## 1. FIND IF PATH EXISTS IN GRAPH (LC-1971)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n node + bina disha wale edges + source, destination · **LAUTANA:** source se destination tak koi raasta hai? haan / na

```
Input:  n = 3, edges = [[0,1],[1,2],[2,0]], source = 0, destination = 2
Output: true
```

**Pehchaan:** "A se B pahunch sakte?" = ek source se EK BFS. Bahar koi loop nahi.

**TEMPLATE** (yahi BFS aage Components, Bipartite, Clone me copy hoga)

```
for (auto &it : edges)                       u = it[0], v = it[1]
    adj[u].push_back(v);
    adj[v].push_back(u);                     bina disha ka, isliye dono taraf

vector<bool> vis(n, false);
q.push(source);
vis[source] = true;                          warna ghoom ke source dobara queue me aa jaata

while (!q.empty())
    int node = q.front();  q.pop();
    if (node == destination) return true;    POP pe poochho: source hi destination ho to bhi pakda jaaye
    for (auto &it : adj[node])
        if (!vis[it])
            vis[it] = true;                  PUSH karte hi mark, pop pe nahi
            q.push(it);

return false;                                queue khaali ho gayi: destination doosre group me tha
```

**PUSH pe hi mark kyun**

```
0 --- 1
 \   /
   2          0 se shuru

PUSH pe mark :  0 nikla, 1 aur 2 daale, dono mark.   1 nikla, 2 pehle se mark.      2 queue me EK baar
POP pe mark  :  0 nikla, 1 aur 2 daale.   1 nikla, 2 abhi mark nahi, phir daala.    2 queue me DO baar
```

[CODE](../13_GRAPHS/01_path_exists.cpp)

---

## 2. NUMBER OF ISLANDS (LC-200)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** grid ('1' = zameen, '0' = paani) · **SHART:** upar, neeche, left, right se jude '1' milke ek island · **LAUTANA:** KITNE island

```
Input:  1 1 0
        1 0 0
        0 0 1
Output: 2
```

**Pehchaan:** grid + "kitne tukde" = har andekhe '1' se DFS, aur count++.

**TEMPLATE** (yahi aage Max Area me copy hoga)

```
void DFS(grid, i, j, m, n)                   m = row, n = col
    if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] == '0') return;
                                             bahar wali jaanch PEHLE, warna grid[-1][0] padh ke crash
    grid[i][j] = '0';                        dubo do. Yahi vis hai, alag vis nahi chahiye
    DFS(grid, i + 1, j, m, n);               neeche
    DFS(grid, i - 1, j, m, n);               upar
    DFS(grid, i, j + 1, m, n);               right
    DFS(grid, i, j - 1, m, n);               left

numIslands:
for i, for j
    if (grid[i][j] == '1')                   naya '1' mila = naya island
        DFS(grid, i, j, m, n);               poora island dubo do, taaki uske baaki cell dobara na ginein
        count++;
return count;
```

[CODE](../13_GRAPHS/02_number_of_islands.cpp)

---

## 3. MAX AREA OF ISLAND (LC-695)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** grid (1 = zameen, 0 = paani) · **SHART:** upar, neeche, left, right se jude 1 milke ek island · **LAUTANA:** SABSE BADE island me kitne cell (island na ho to 0)

```
Input:  1 1 0
        1 0 0
        0 0 1
Output: 3
```

**Pehchaan:** grid + "sabse bada tukda" = Islands hi, bas har tukde ka size chahiye.

**Upar ISLANDS copy kar, bas DFS ab ginti lautata hai:**

```
if (... || grid[i][j] == 0) return 0;        return; ki jagah. Bahar ya paani = 0 cell
grid[i][j] = 0;
int neeche = DFS(grid, i + 1, j, m, n);      chaaron ka jawab pakdo
int upar   = DFS(grid, i - 1, j, m, n);
int right  = DFS(grid, i, j + 1, m, n);
int left   = DFS(grid, i, j - 1, m, n);
return 1 + left + right + upar + neeche;     1 = ye cell khud.  (0,0) se 3 aata, (2,2) se 1

int ans = 0;                                 INT_MIN nahi: island hi na ho to 0 lautana hai
ans = max(ans, DFS(grid, i, j, m, n));       count++ ki jagah
```

Grid yahan int ki hai (0 / 1), Islands me char thi ('0' / '1').

[CODE](../13_GRAPHS/05_max_area_of_island.cpp)

---

## 4. NUMBER OF CONNECTED COMPONENTS (LC-323)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n node + bina disha wale edges · **LAUTANA:** KITNE alag group

```
Input:  n = 5, edges = [[0,1],[1,2],[3,4]]
Output: 2
```

**Pehchaan:** edges + "kitne group" = Islands wali hi baat, bas grid ki jagah adj.

**Bahar ISLANDS ka loop, andar PATH EXISTS ka BFS copy kar, bas:**

```
for (int i = 0; i < n; i++)                  sirf 0 se chalte to {3, 4} wala group dikhta hi nahi
    if (!vis[i])                             grid[i][j] == '1' ki jagah
        q.push(i);
        vis[i] = true;
        count++;                             if ke ANDAR. Bahar likha to har node gin jaata, jawab n aata
        while (!q.empty()) ...               PATH EXISTS wala BFS. destination wali line nahi
return count;
```

[CODE](../13_GRAPHS/03_connected_components.cpp)

---

## 5. IS GRAPH BIPARTITE (LC-785)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** `graph[i]` = node i ke padosi · **SHART:** saare node DO group me, har edge ke dono sire ALAG group me · **LAUTANA:** bant sakte? haan / na

```
Input:  graph = [[1,3],[0,2],[1,3],[0,2]]        (chaukor 0-1-2-3-0)
Output: true
```

**Pehchaan:** "do team, jude hue ALAG team me" = 2 rang wala BFS.
Jude hue SAME group me daalne hon tab DSU. Yahan ulta hai, isliye DSU nahi.

**Upar CONNECTED COMPONENTS copy kar, bas `vis` ki jagah `color`:**

```
vector<int> color(m, -1);                    -1 = abhi rang nahi.  adj nahi banani, graph[i] khud padosi hai
for (int i = 0; i < m; i++)
    if (color[i] == -1)                      sirf bina rang wale se. Rang wale pe dobara BFS = rang bigad jaata
        if (BFS(graph, color, i) == false) return false;
return true;

bool BFS(graph, vector<int> &color, int node)        & zaroori: bina & ke rang copy me lagta, yaad nahi rehta
    q.push(node);
    color[node] = 0;                         pehle rang do, warna padosi ka 1 - (-1) = 2 ban jaata
    while (!q.empty())
        int node = q.front();  q.pop();
        for (auto &it : graph[node])
            if (color[it] == -1)
                color[it] = 1 - color[node];         padosi ko ulta rang: 0 ka 1, 1 ka 0
                q.push(it);
            else
                if (color[it] == color[node])        Components me dekhe hue ko chhod dete the.
                    return false;                    Yahan milao: padosi ka rang same = nahi ho sakta
    return true;
```

```
chaukor  0-1-2-3-0 :  rang 0 1 0 1                                           true
triangle 0-1-2     :  0 ko rang 0.  1 aur 2 dono ko rang 1.  1 ka padosi 2 bhi 1     false
```

[CODE](../13_GRAPHS/08_is_bipartite.cpp)

---

## 6. CLONE GRAPH (LC-133)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** jude hue graph ka ek node · **SHART:** poore graph ki copy, har node NAYA, neighbors bhi naye wale · **LAUTANA:** diye hue node ka NAYA node

```
Input:  adjList = [[2,4],[1,3],[2,4],[1,3]]        (chaukor 1-2-3-4-1)
Output: wahi shakal, par saare node naye
```

**Pehchaan:** "deep copy" + node me `neighbors` list. (`next + random` ho to wo Linked List wala sawaal hai.)

**TEMPLATE** = PATH EXISTS ka BFS, bas `vis` ki jagah `mp`: purana node -> naya node

```
if (!node) return nullptr;
unordered_map<Node *, Node *> mp;            do kaam ek saath: dekh chuke ya nahi, aur purane ka naya kaun
Node *clone = new Node();
clone->val = node->val;
mp[node] = clone;                            pehla bhi map me, warna neeche mp[curr] khaali, crash
q.push(node);

while (!q.empty())
    Node *curr = q.front();  q.pop();
    for (auto &it : curr->neighbors)
        if (mp.find(it) == mp.end())         find se poochho. mp[it] likhte hi khaali entry ban jaati
            Node *newClone = new Node();
            newClone->val = it->val;
            mp[it] = newClone;
            q.push(it);                      sirf naye pe push, warna cycle me kabhi nahi rukta
        mp[curr]->neighbors.push_back(mp[it]);       if ke BAHAR: node ek baar banta, jod har edge pe

return mp[node];
```

**Jodna `if` ke bahar kyun**

```
1 --- 2
pop 1 :  2 map me nahi, 2' banaya.           1' ki list me 2' joda
pop 2 :  1 map me hai, naya nahi banaya.     phir bhi 2' ki list me 1' joda
jod if ke andar hota to 2' ki list khaali reh jaati
```

[CODE](../13_GRAPHS/07_clone_graph.cpp)

---

## 7. SURROUNDED REGIONS (LC-130)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** board, 'X' aur 'O' · **SHART:** jo O (ya O ka group) chaaron taraf se X se ghira, use X bana do · **LAUTANA:** kuch nahi, wahi board badal do

```
Input:   X X X X          Output:  X X X X
         X O O X                   X X X X
         X X O X                   X X X X
         X O X X                   X O X X
```

**Pehchaan:** "ghira hua" seedha dhoondhna mushkil hai, isliye ULTA chalo.
Boundary pe jo O hai wo ek taraf se bahar khula hai, kabhi ghira nahi. Usse juda O bhi nahi.

**TEMPLATE** (n = row, m = col, dirs = 4 padosi, vis = n x m saare 0)

**STEP 1: boundary ke O se dfs**

```
for j = 0 se m - 1
    (0, j)        !vis && 'O'  ->  dfs            first row
    (n - 1, j)    !vis && 'O'  ->  dfs            last row
for i = 0 se n - 1
    (i, 0)        !vis && 'O'  ->  dfs            first col
    (i, m - 1)    !vis && 'O'  ->  dfs            last col
```

**dfs: is O se jude saare O pe vis**

```
vis[row][col] = 1;
for (auto &it : dirs)
    newRow = row + it[0];
    newCol = col + it[1];
    if (mat ke andar && !vis[newRow][newCol] && mat[newRow][newCol] == 'O')
        dfs(newRow, newCol);                      "andar" PEHLE dekho, mat baad me, warna crash
```

**STEP 2: poora board, jo O bach gaya wo X**

```
for i, for j
    if (!vis[i][j] && mat[i][j] == 'O')           boundary tak raasta nahi mila = ghira hua
        mat[i][j] = 'X';
```

Teeno jagah wahi shart: `!vis && 'O'`. STEP 1 me us pe dfs, STEP 2 me us pe X.

Upar ke example me boundary pe ek hi O hai, (3,1). Uske padosi sab X, to sirf wahi vis hua.
Beech ke teen O ko kisi ne nahi chhua, teeno X.

[CODE](../13_GRAPHS/14_surrounded_regions.cpp)

---

## 8. PACIFIC ATLANTIC WATER FLOW (LC-417)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** height ki grid (PACIFIC upar + left, ATLANTIC neeche + right) · **SHART:** paani barabar ya kam height wale padosi me jaata, DONO tak pahunche · **LAUTANA:** aise cell ki LIST

```
Input:  1 2 2 3 5
        3 2 3 4 4
        2 4 5 3 1
        6 7 1 4 5
        5 1 1 2 4
Output: [[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]
```

**Pehchaan:** "kinare tak pahunche" = har cell se dhoondhna bahut kaam. Kinare se ULTA andar chalo.

**Upar SURROUNDED ki chaal copy kar (boundary se DFS, phir poora board), bas:**

```
m = row, n = col                                  Surrounded me n row tha, yahan m
ek vis ki jagah DO: pacificVisited, atlanticVisited

STEP 1
for j = 0 se n - 1                                Surrounded me yahan m - 1 tha: m / n ka matlab ulta hai
    DFS(0, j,      INT_MIN, pacificVisited);      first row = PACIFIC
    DFS(m - 1, j,  INT_MIN, atlanticVisited);     last row  = ATLANTIC
for i = 0 se m - 1
    DFS(i, 0,      INT_MIN, pacificVisited);      first col = PACIFIC
    DFS(i, n - 1,  INT_MIN, atlanticVisited);     last col  = ATLANTIC
                                                  INT_MIN: boundary ka cell kisi bhi height ka ho, ruke nahi

DFS(row, col, prevCellVal, vis)                   prevCellVal = jis cell se aaye uski height
    if (heights ke bahar) return;                 bahar PEHLE
    if (prevCellVal > heights[row][col] || vis[row][col]) return;
                                                  rukne ko EK wajah kaafi, isliye ||. && likha to rukta hi nahi
    vis[row][col] = true;
    for (auto &it : dirs)
        DFS(newRow, newCol, heights[row][col], vis);      padosi ka "pichhla" MAIN hoon: MERI height bhejo

STEP 2
if (pacificVisited[i][j] && atlanticVisited[i][j]) ans.push_back({i, j});
```

**`prevCellVal > height` pe ruko, ye ulta kyun lagta hai**

```
Hum samundar se andar chal rahe hain. Asli paani ulti taraf behta hai: padosi se MERE pe girega.
To padosi mujhse bada ya barabar hona chahiye.

(0,2) = 2 se neeche (1,2) = 3 :   2 > 3 nahi, aage jao.    3 pe gira paani 2 pe aayega, wahan se PACIFIC
(0,4) = 5 se neeche (1,4) = 4 :   5 > 4, ruk jao.          4 pe gira paani 5 pe chadh nahi sakta
```

`heights[newRow][newCol]` bheja to padosi apne aap se tulna karega (hamesha chalega), aur newRow bahar bhi ho sakta.

[CODE](../13_GRAPHS/15_pacific_atlantic.cpp)

---

## 9. ROTTING ORANGES (LC-994)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** grid (0 khaali, 1 taaza santra, 2 sada santra) · **SHART:** har minute har sada apne 4 taraf ke taaze sada deta · **LAUTANA:** sab sadne ke sabse kam minute (koi na sade to -1)

```
Input:  2 1 1
        1 1 0
        0 1 1
Output: 4
```

**Pehchaan:** "kam se kam minute" + kai jagah se EK SAATH failna = saare sade pehle hi queue me, aur ek round = ek minute.

**TEMPLATE** (yahi "ek round = ek kadam" wala BFS)

```
for i, for j
    if (grid[i][j] == 2) q.push({i, j});     SADE daalo, taaze nahi: failate sade hain. Saare ek saath

int mins = 0;
while (!q.empty())
    int sz = q.size();                       pehle pakdo: andar push hoga to size badal jaayega
    while (sz--)                             sirf IS minute wale. Ye loop na ho to minute gin hi nahi sakte
        row, col = q.front();  q.pop();      pehle padho, phir pop
        for (auto &it : dirs)
            nR = it[0] + row,  nC = it[1] + col
            if (nR >= 0 && nR < m && nC >= 0 && nC < n && grid[nR][nC] == 1)
                grid[nR][nC] = 2;            push ke saath hi sada do, warna doosra sada bhi ise daal deta
                q.push({nR, nC});
    mins++;                                  while (sz--) ke BAHAR: ek poora round = ek minute

for i, for j
    if (grid[i][j] == 1) return -1;          koi taaza bach gaya: us tak sadan pahunchi hi nahi
return mins == 0 ? mins : mins - 1;
```

**Aakhir me `mins - 1` kyun**

```
round    nikle            naye sade          mins
  1      (0,0)            (0,1) (1,0)          1
  2      (0,1) (1,0)      (0,2) (1,1)          2
  3      (0,2) (1,1)      (2,1)                3
  4      (2,1)            (2,2)                4
  5      (2,2)            koi nahi             5        aakhri round khaali gaya, 5 - 1 = 4

[[0]] :  loop chala hi nahi, mins 0.   0 - 1 = -1 galat hota, isliye 0 pe 0 hi lautao
```

[CODE](../13_GRAPHS/04_rotting_oranges.cpp)

---

## 10. WORD LADDER (LC-127)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** beginWord, endWord, wordList · **SHART:** har kadam EK character badlo, beech ka har word list me · **LAUTANA:** sabse chhote raaste me kitne WORD, begin bhi gino (na pahunche to 0)

```
Input:  beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: 5        (hit -> hot -> dot -> dog -> cog)
```

**Pehchaan:** "sabse chhota raasta" = BFS. Backtracking saare raaste ghoomta; BFS me jo pehli baar mila wahi sabse chhota.
Padosi kahin diye nahi: har character ko a se z badlo, set me mila = padosi.

**TEMPLATE**

```
unordered_set<string> st(begin(wordList), end(wordList));     set = list bhi, vis bhi
q.push({beginWord, 1});                      1: begin khud ek word hai
st.erase(beginWord);                         warna list me hua to dobara aa jaata

while (!q.empty())
    word, steps = q.front();  q.pop();       steps saath me, isliye sz wala loop nahi chahiye
    if (word == endWord) return steps;
    for (int i = 0; i < word.size(); i++)
        char original = word[i];
        for (char ch = 'a'; ch <= 'z'; ch++)
            word[i] = ch;
            if (st.find(word) != st.end())
                st.erase(word);              mila to set se HATAO: yahi vis hai
                q.push({word, steps + 1});
        word[i] = original;                  wapas rakho, phir agla i

return 0;                                    cog list me tha hi nahi
```

**`word[i] = original` aur `erase` kyun**

```
hit, i = 0 :  ait, bit ... zit.  Wapas 'h' na rakho to "zit" reh jaata,
              phir i = 1 pe "zot" banta, "hot" kabhi nahi milta

pop {dog, 4} :  cog mila, set se hataya, {cog, 5} daala
pop {log, 4} :  log se bhi cog banta hai, par set me ab nahi, dobara nahi daala
pop {cog, 5} :  endWord, return 5
```

[CODE](../13_GRAPHS/11_word_ladder.cpp)

---

## 11. COURSE SCHEDULE (LC-207)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** numCourses + `[a, b]` ki list · **SHART:** a padhne se pehle b zaroori · **LAUTANA:** saare course poore ho sakte? sirf haan / na

```
Input:  numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: false        (1 ko 0 chahiye, 0 ko 1 chahiye = chakkar)
```

**Pehchaan:** "pehle ye, phir wo" = indegree. `indegree[x]` = x se pehle kitne course abhi BACHE hain. 0 = abhi padh sakte.

**TEMPLATE** (yahi aage Build Order me copy hoga)

```
vector<int> indegree(numCourses, 0);
for (auto &it : prerequisites)
    int u = it[1];                           [1,0] = 1 se pehle 0.  Jo PEHLE padhna hai wo u
    int v = it[0];
    adj[u].push_back(v);                     teer u -> v, yaani 0 -> 1
    indegree[v]++;                           v se pehle ek course aur

for (int i = 0; i < numCourses; i++)
    if (indegree[i] == 0) q.push(i);         jis pe koi shart nahi wahi shuru ho sakta. Kai ek saath ho sakte

while (!q.empty())
    int node = q.front();  q.pop();
    ans.push_back(node);                     padh liya
    for (auto &it : adj[node])
        indegree[it]--;                      node ho gaya, to uske baad walon ki ek shart kam
        if (indegree[it] == 0) q.push(it);   saari shart poori, ab ye ready

return numCourses == ans.size();             chakkar wale kabhi 0 pe nahi aate, isliye ans chhota reh jaata
```

`vis` yahan nahi chahiye: node tabhi queue me jaata jab indegree 0 ho, aur wo ek hi baar hota.

**Indegree 0 wale se hi kyun, aur ginti kyun milate**

```
4 course, [[1,0],[2,0],[3,1],[3,2]]                    chakkar, [[1,0],[2,1],[0,2]]

node        0  1  2  3      queue                      node      0  1  2
shuru       0  1  1  2      [0]                        shuru     1  1  1      queue khaali
0 nikla     0  0  0  2      [1, 2]
1 nikla     0  0  0  1      [2]      3 abhi 2 ka wait   koi shuru hi nahi ho saka
2 nikla     0  0  0  0      [3]                        ans me 0 course, 0 != 3, false
3 nikla                     khaali
ans = 0 1 2 3, 4 == 4, true
```

[CODE](../13_GRAPHS/06_course_schedule.cpp) (is file me `u = it[0]`, `v = it[1]` hai, teer ulte. Jawab same: chakkar ulta karo to bhi chakkar)

---

## 12. BUILD ORDER: ready me se SABSE CHHOTA pehle

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n module + `[a -> b]` ki list · **SHART:** a banne ke baad hi b, ready me se sabse chhota number pehle · **LAUTANA:** poore ORDER ki LIST (chakkar ho to khaali)

```
Input:  n = 4, edges = [0 -> 1]
Output: 0 1 2 3
```

**Pehchaan:** Course Schedule hi hai, bas ready walon me se CHHOTA pehle chahiye = queue ki jagah min-heap.

**Upar COURSE SCHEDULE copy kar, bas:**

```diff
- int u = it[0];  int v = it[1];               [a -> b] = a pehle. Course Schedule me ulta likha tha
  priority_queue<int, vector<int>, greater<int>> pq;      queue ki jagah MIN-heap
  int node = pq.top();  pq.pop();              heap me top(), front() nahi
  vector<int> ans;                             khaali rakho. ans(n, 0) + push_back se size 2n ho jaata
  if (ans.size() == n) return ans;
  return {};                                   chakkar tha
```

**Ye laal kyun:** upar wala code copy karte waqt yahi line chupke se galat reh jaati hai.

```
Course Schedule   [1, 0]     1 se pehle 0 chahiye.   Pehle wala it[1] pe hai, to u = it[1]
Build Order       [0 -> 1]   0 ke baad 1 banega.     Pehle wala it[0] pe hai, to u = it[0]

it[1] hi chhod diya to n = 4, [0 -> 1] pe 1 0 2 3 aata.  Sahi 0 1 2 3
```

**Heap kyun, queue kyun nahi**

```
n = 4, [0 -> 1]      shuru me ready: 0, 2, 3
heap  :  0 nikla, 1 ready hua.  Ab heap me 1 2 3, sabse chhota 1.      0 1 2 3   sahi
queue :  0 nikla, 1 ready hua, par line me 2 aur 3 ke peeche laga.     0 2 3 1   galat
```

[CODE](../13_GRAPHS/12_build_order_smallest_first.cpp)

---

## 13. DIJKSTRA

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n node + bina disha wale edges {u, v, w} + ek source · **LAUTANA:** source SE HAR node tak ka sabse kam weight, har node ka ALAG number (array)
>
> $\color{red}{\textbf{Padosi:}}$ kisi ek jagah SE nahi, SABKO jodna ho aur KUL kharcha maange to Prim (15)

```
     4
0 ------- 1
|       / |
|1   2/   |1
|   /     |
2 ------- 3
     5

Input:  n = 4, edges = 0-1(4), 0-2(1), 1-2(2), 1-3(1), 2-3(5), src = 0
Output: [0, 3, 1, 4]
```

**Pehchaan:** edge pe WEIGHT + "sabse sasta". Kam edge ka matlab sasta nahi: 0 -> 1 seedha 4 ka, ghoom ke 0 -> 2 -> 1 = 3 ka.
Isliye queue nahi, min-heap: jo sabse sasta hai wo pehle nikle.

**TEMPLATE** (yahi aage Cheapest Flights aur Prim me copy hoga)

```
for (auto &it : edges)                       u = it[0], v = it[1], w = it[2]
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});                bina disha ka, dono taraf

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
                                             MIN-heap {dist, node}. dist PEHLE, tabhi sabse sasta upar aata

vector<int> dist(n, 1e9);                    dist[x] = src se x tak ab tak ka sabse sasta. 1e9 = pahunche nahi
dist[src] = 0;
pq.push({0, src});

while (!pq.empty())
    int wt = pq.top().first;                 wt = src se is node tak ka POORA raasta
    int node = pq.top().second;
    pq.pop();
    if (wt > dist[node]) continue;           purana mehenga parcha, chhodo
    for (auto &it : adj[node])               it.first = padosi,  it.second = us edge ka weight
        if (wt + it.second < dist[it.first])             mere raaste se padosi sasta pad raha hai?
            dist[it.first] = wt + it.second;             pehle dist badlo
            pq.push({wt + it.second, it.first});         phir naya parcha. wt + edge = poora raasta

return dist;
```

**`wt > dist[node]` pe continue kyun**

Sasta raasta milte hi naya parcha daalte hain, par purana parcha heap me pada rehta hai.

```
{0, 0} nikla     dist[1] = 4,  dist[2] = 1                   heap:  {1,2}  {4,1}
{1, 2} nikla     1 + 2 = 3 < 4,  dist[1] = 3                 heap:  {3,1}  {4,1}  {6,3}
                 1 + 5 = 6,      dist[3] = 6                 {4,1} ab purana ho gaya
{3, 1} nikla     3 + 1 = 4 < 6,  dist[3] = 4                 heap:  {4,1}  {4,3}  {6,3}
{4, 1} nikla     4 > dist[1] = 3                             purana, chhoda
{4, 3} nikla     kisi ko sasta nahi kiya
{6, 3} nikla     6 > dist[3] = 4                             purana, chhoda
```

**Chhoti wajah**

- **`>` hi, `>=` nahi:** barabar wala parcha taaza hai. `>=` likha to shuru ka {0, src} khud chhoot jaata, sab 1e9 reh jaate.
- **`<` hi, `<=` nahi:** barabar pe dobara daalna faltu. 0 weight ki edge ho to do node ek doosre ko daalte hi rehte.
- **{node, dist} ulta likha to:** heap node ke NUMBER se nikaalta. Node 1 (dist 4) pehle nikalta, jabki uska asli 3 hai.
- **weight MINUS ho:** Dijkstra nahi, Bellman-Ford.

**Teeno bhai ek nazar me**

| | Dijkstra | Cheapest Flights | Prim |
|---|---|---|---|
| maanga kya | har node tak POORA raasta | k stop ke andar POORA raasta | sabko JODNE ka kul kharcha |
| kisme rakha | heap {dist, node} | queue {stops, {node, distance}} | heap {wt, node} |
| yaad kya rakha | `dist[]` | `dist[]` | `vis[]` + `sum` |
| kab chhodo | `wt > dist[node]` | `stops > k` | `vis[node]` |
| push me kya | `wt + edge` | `distance + edge`, `stops + 1` | sirf `edge` |

[CODE](../13_GRAPHS/09_dijkstra.cpp)

---

## 14. CHEAPEST FLIGHTS WITHIN K STOPS (LC-787)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n shehar + flights {from, to, price}, ek hi taraf + src, dst, k · **SHART:** beech me zyada se zyada k stop · **LAUTANA:** src se dst ka sabse kam kiraya (raasta nahi to -1)

```
Input:  n = 4, flights = 0->1(100), 1->2(100), 2->0(100), 1->3(600), 2->3(200), src = 0, dst = 3, k = 1
Output: 700        (0->1->2->3 = 400 sasta hai, par usme 2 stop)
```

**Pehchaan:** sabse sasta + STOPS ki had. Stops ki had = queue, sirf sasta = heap.

**Upar DIJKSTRA copy kar, bas:**

```
adj[it[0]].push_back({it[1], it[2]});        ek hi taraf: flight wapas nahi aati

queue<pair<int, pair<int, int>>> q;          {stops, {node, distance}}. heap ki jagah QUEUE:
q.push({0, {src, 0}});                       stops ek-ek karke badhte, queue me apne aap stops ke order me

vector<int> dist(n, 1e9);                    dist yahan bhi chahiye: raaste ka KUL kiraya maanga hai
dist[src] = 0;

auto &it = q.front();                        teeno pehle NIKAAL LO, pop baad me: & hai, pop hote hi it me kachra
    stops = it.first,  node = it.second.first,  distance = it.second.second
q.pop();
if (stops > k) continue;                     "wt > dist[node]" ki jagah

for har padosi:  v = it.first,  adjEdgeDistance = it.second
if (distance + adjEdgeDistance < dist[v] && stops <= k)
    dist[v] = distance + adjEdgeDistance;
    q.push({stops + 1, {v, distance + adjEdgeDistance}});     distance = queue wali, dist[node] NAHI

return dist[dst] == 1e9 ? -1 : dist[dst];
```

**Queue wali `distance` kyun, `dist[node]` kyun nahi**

```
0->1(1), 0->2(5), 1->2(1), 2->3(1), src = 0, dst = 3, k = 1          sahi jawab 6  (0 -> 2 -> 3)

nikla            stops     kiya
node 0 (0)         0       1 (1) aur 2 (5) daale
node 1 (1)         1       2 sasta mila: dist[2] = 2, aur 2 (2) daala
node 2 (5)         1       apni 5 se: 5 + 1 = 6, dist[3] = 6          yahi sahi raasta hai
node 2 (2)         2       2 > 1, chhoda                              ye 0 -> 1 -> 2 wala, do stop ka

dist[2] = 2 se jodte to 3 aata. Galat: wo 2 us raaste ka hai jo zyada stop leta hai.
Heap + "purana chhodo" lagate to {5, node 2} purana ban ke chhoot jaata, jawab -1 aata.
```

[CODE](../13_GRAPHS/13_cheapest_flights_k_stops.cpp)

---

## 15. MIN COST TO CONNECT ALL POINTS (LC-1584, Prim)

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** points[i] = [x, y] · **SHART:** SAARE point jud jaayein, do point jodne ka kharcha = |x1 - x2| + |y1 - y2| · **LAUTANA:** SABKO jodne ka KUL sabse kam kharcha, EK number
>
> $\color{red}{\textbf{Padosi:}}$ ek jagah SE baaki tak ka sabse sasta raasta maange to Dijkstra (13)

```
node :    0      1      2       3      4
point:  (0,0)  (2,2)  (3,10)  (5,2)  (7,0)

              2
              | 9
       0 ---- 1 ---- 3 ---- 4
          4      3      4

Input:  points = [[0,0],[2,2],[3,10],[5,2],[7,0]]
Output: 20        (4 + 9 + 3 + 4)
```

**Pehchaan:** "sabko jodo, kul kharcha minimum" = Prim. Har baar jude hue group se SABSE SASTA naya node jodo.

**STEP 1: adj khud banao** (sawaal ne edges nahi diye, sirf points)

```
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)          i + 1 se: 1-0 dobara nahi, wo i = 0 pe ho chuka
        d = abs(x1 - x2) + abs(y1 - y2);     0-1:  |0 - 2| + |0 - 2| = 4
        adj[i].push_back({j, d});            dono taraf ek saath
        adj[j].push_back({i, d});
```

**STEP 2: upar DIJKSTRA copy kar, bas `dist` ki jagah `vis` + `sum`:**

```
pq.push({0, 0});                             node 0 se shuru, kharcha 0
if (vis[node]) continue;                     "wt > dist[node]" ki jagah: jud chuka, dobara nahi
vis[node] = true;                            POP pe mark (BFS me PUSH pe tha): heap me ek node ke kai daam pade
                                             hote hain, jo sabse sasta pehle nikla wahi jodna hai
sum += wt;                                   pehli baar nikla = sabse sasti jod
if (vis[ngbr] == false)
    pq.push({ngbrWt, ngbr});                 sirf edge ka weight. wt + ngbrWt NAHI
return sum;
```

**`dist` kyun nahi, aur push me sirf edge kyun**

Dijkstra me shuru se poora raasta maanga tha. Yahan sirf jodne ki keemat, to har jod ka apna weight hi judega.

```
nikla {wt, node}     sum     andar daala (node:wt)
{0, 0}                0      1:4   2:13   3:7   4:7
{4, 1}                4      2:9   3:3    4:7
{3, 3}                7      2:10  4:4               1 se 3 ki jod 3 ki hai.  4 + 3 = 7 daalte to sum me 7 judta
{4, 4}               11      2:14
{7, 3} {7, 4} {7, 4}         jud chuke, chhodo
{9, 2}               20      jawab

wt + edge daalte to jawab 31 aata, sahi 20.
```

[CODE](../13_GRAPHS/16_min_cost_connect_points.cpp)

---

## 16. DSU (Union-Find)

n node aur bina disha wale edges. DSU se batao kitne alag group hain.

```
Input:  n = 5, edges = [[0,1],[1,2],[3,4]]
Output: 2
```

**Pehchaan:** group banane hain, edge ek-ek aati hai aur do group ko jodti hai. Har group ka ek LEADER.

**TEMPLATE**

```
DSU(n):
    parent[i] = i;                           shuru me har node khud apna leader
    rnk saare 0

find(x):                                     x ka leader
    if (x == parent[x]) return x;
    return parent[x] = find(parent[x]);      leader mila to seedha usi se jod do, agli baar raasta chhota

unite(x, y):
    int u_x = find(x);
    int u_y = find(y);                       LEADER jodte hain, x aur y ko khud nahi
    if (u_x == u_y) return;                  pehle se ek hi group
    if (rnk[u_x] < rnk[u_y])       parent[u_x] = u_y;           chhota rank bade ke neeche: tree lamba na ho
    else if (rnk[u_y] < rnk[u_x])  parent[u_y] = u_x;
    else                           parent[u_y] = u_x;  rnk[u_x]++;      barabar the, ek manzil badhi

countComponents:
    for (auto &e : edges) dsu.unite(e[0], e[1]);
    har i pe:  if (dsu.find(i) == i) count++;        jo khud apna leader hai = ek group
```

**`find` se poochho, `parent` se nahi**

```
unite(0, 1)   unite(2, 3)   unite(0, 2)

      0
     / \
    1   2
        |
        3            chaaron ek hi group me

1 aur 3 ek group me?
    parent[1] = 0,  parent[3] = 2        alag dikhe, "nahi" bola, GALAT
    find(1)   = 0,  find(3)   = 0        same, "haan", SAHI
```

`parent` sirf theek upar wala batata hai, `find` sabse upar wala leader.

[CODE](../13_GRAPHS/10_dsu_components.cpp)
