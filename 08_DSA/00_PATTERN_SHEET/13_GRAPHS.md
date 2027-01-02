<a id="top"></a>

# PATTERN 13: GRAPHS

# **CONNECTED / COMPONENTS KI BAAT AAYI = SEEDHA GRAPH ME KOODO. AUR KAHIN NAHI.**

| Kya maanga? | Chalo |
|---|---|
| kam se kam kadam / minute | [BFS](#bfs) |
| grid me kitne tukde, kitna bada | [DFS](#dfs) |
| pehle ye, phir wo | [TOPO](#topo) |
| ek jagah SE sabse sasta raasta | [DIJKSTRA](#dijkstra) |
| SABKO jodo, KUL kharcha kam | [PRIM](#prim) |
| kaun kiske group me, faltu edge | [DSU](#dsu) |

## ADJ KAISE BANEGA? Input dekho

**EDGES**, jaise [Course Schedule](#course-schedule)

```
edges = [[0,1], [0,2], [1,3]]            har dabba = EK edge

for (auto &it : edges)
    u = it[0]                            0
    v = it[1]                            1
    adj[u].push_back(v)
```

**GRAPH**, jaise [Safe States](#safe-states)

```
graph = [[1,2], [3], [], []]             dabba i = node i, andar uske SAARE padosi

for (int i = 0; i < n; i++)              i = 0
    for (int j = 0; j < graph[i].size(); j++)
        adj[i].push_back(graph[i][j])    0 -> 1,  0 -> 2
```

**MATRIX pe CHALNA hai**, jaise [01 Matrix](#01-matrix)

```
adj nahi, dirs

dirs = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}}         upar, left, right, neeche
newRow = row + it[0],  newCol = col + it[1]       pehle dekho "andar hai?", phir baaki
```

---

<a id="bfs"></a>

# PARIVAAR 1: BFS (1 se 7)

```
A se B pahunch sakte?                     Path Exists              ek BFS, bahar koi loop nahi
kitne group                               Components               har andekhe pe naya BFS, count++
do group, jude hue ALAG group me          Bipartite                2 rang
deep copy, node me neighbors              Clone Graph              map (purana -> naya)
kam se kam kadam / minute                 Rotting, Word Ladder     level by level
har khaane se sabse PAAS X kitni door     01 Matrix                saare X pehle queue me
```

## 1. FIND IF PATH EXISTS IN GRAPH ([LC-1971](https://leetcode.com/problems/find-if-path-exists-in-graph/))

Kuch node, beech me sadak (dono taraf chalti hai). A se B tak pahunch sakte ho?

```
edges :  0 - 1,  1 - 2          3 akela

0 se 2 :   0 -> 1 -> 2          haan
0 se 3 :   0, 1, 2 ghoom liye, 3 nahi mila          na
```

<a id="t-bfs"></a>

> **BAAP TEMPLATE** (BFS, aage Components me yahi copy hoga)

```
adj banao                          sadak dono taraf hai, to dono me daalo
q.push(source),  vis[source] = true

while (!q.empty())
    node = front, pop
    if (node == destination)  return true
    for (it : adj[node])           it = padosi
        if (!vis[it])              warna 0 se 1, phir 1 se 0, gol ghoomte rahenge
            vis[it] = true         daalte hi mark, nikaalte waqt nahi
            q.push(it)
return false                       sab ghoom liya, nahi mila
```

**Daalte hi mark kyun**

```
0 - 1,  0 - 2,  1 - 2

daalte hi      :   0 ne 1, 2 daale, dono mark.    1 nikla: 2 pehle se mark            2 queue me EK baar
nikaalte waqt  :   0 ne 1, 2 daale.               1 nikla: 2 mark nahi, phir daala    2 queue me DO baar
```

[CODE](../13_GRAPHS/01_BFS/01_path_exists.cpp)

---

## 2. NUMBER OF CONNECTED COMPONENTS (LC-323 Premium hai, iska [GFG](https://www.geeksforgeeks.org/problems/number-of-provinces/1))

Kuch log, kuch aapas me dost. Dost ka dost bhi usi group me. Kul kitne alag group?

```
0 - 1 - 2          ek group
3 - 4              doosra group          jawab 2
```

```
i = 0 :      vis nahi,   count = 1,   BFS ne 0, 1, 2 mark kar diye
i = 1, 2 :   vis hai,    chhodo
i = 3 :      vis nahi,   count = 2,   BFS ne 3, 4 mark kar diye
i = 4 :      vis hai,    chhodo
```

<a id="t-components"></a>

**Upar [PATH EXISTS ka BFS](#t-bfs) copy kar, bas uske bahar loop:**

```
for i = 0 se n - 1                     sirf 0 se chalte to 3, 4 dikhte hi nahi
    if (!vis[i])
        count++                        if ke ANDAR, warna har banda gin jaata, jawab 5
        q.push(i),  vis[i] = true
        while (!q.empty())             PATH EXISTS wala BFS, poora group mark ho jaata
            node = front, pop
            for (it : adj[node])
                if (!vis[it])  vis[it] = true,  q.push(it)
return count
```

[CODE](../13_GRAPHS/01_BFS/02_connected_components.cpp)

---

## 3. IS GRAPH BIPARTITE ([LC-785](https://leetcode.com/problems/is-graph-bipartite/))

Logon ko do team me baanto, laal aur neeli. Jinke beech line hai wo ALAG team me. Baant sakte ho?

```
0 - 1 - 2 - 3 - 0        0 laal,  1 neela,  2 laal,  3 neela.     3 aur 0 alag            haan

0 - 1 - 2 - 0            0 laal,  1 neela,  2 bhi neela (0 ka padosi).    1 aur 2 judi, same rang     na
```

<ins>**TRICK: `vis` ki jagah `color`.**</ins> Sirf "dekha ya nahi" kaafi nahi, kaunsa rang diya wo bhi yaad rakhna hai.

**TEMPLATE**

```
m = graph.size()
color sab -1                                       -1 = abhi rang nahi

for i = 0 se m - 1                                 har tukde pe, jaise CONNECTED COMPONENTS
    if (color[i] == -1)
        if (BFS(graph, i, color) == false)
            return false                           ek bhi tukda fail, to poora false
return true


BFS(graph, node, &color):                          color & se, warna rang copy me lagega
    q.push(node),  color[node] = 0                 rang pehle do, warna padosi ka 1 - (-1) = 2 ban jaata

    while (!q.empty())
        curr = front, pop
        for (it : graph[curr])                     adj nahi banani, graph khud padosi deta hai
            if (color[it] == -1)
                color[it] = 1 - color[curr]        ulta rang: 0 ka 1, 1 ka 0
                q.push(it)
            else if (color[it] == color[curr])
                return false                       judi hain, phir bhi same team
    return true
```

[CODE](../13_GRAPHS/01_BFS/03_is_bipartite.cpp)

---

## 4. CLONE GRAPH ([LC-133](https://leetcode.com/problems/clone-graph/))

Graph ki poori copy banao: wahi number, wahi jod, par har node NAYA.

```
asli :   1 --- 2                copy :   1' --- 2'

1 nikla :   2 map me nahi, 2' banaya.          1' ki list me 2' joda
2 nikla :   1 map me hai, naya nahi banaya.    phir bhi 2' ki list me 1' joda
```

**TEMPLATE**

```
if (!node)  return NULL

unordered_map<Node*, Node*> mp                         purana -> uska naya.  1 -> 1'
queue<Node*> q

Node *clone = new Node()                               STEP 1: pehle node ki copy, 1'
clone->val = node->val
mp[node] = clone
q.push(node)                                           queue me PURANA jaata hai, 1

while (!q.empty())                                     STEP 2: padosi ki copy banao, phir jodo
    Node *curr = q.front()
    q.pop()

    for (auto &it : curr->neighbors)
        if (mp.count(it) == 0)                         mp[it] se mat poochho, khaali entry ban jaati
            Node *newClone = new Node()                2'
            newClone->val = it->val
            mp[it] = newClone                          2 -> 2'
            q.push(it)

        mp[curr]->neighbors.push_back(mp[it])          1' me 2' joda.  if ke BAHAR: andar hota to 2' ki list khaali rehti

return mp[node]                                        1'
```

[CODE](../13_GRAPHS/01_BFS/04_clone_graph.cpp)

---

## 5. ROTTING ORANGES ([LC-994](https://leetcode.com/problems/rotting-oranges/))

2 = sada, 1 = taaza, 0 = khaali. Har minute sada hua apne chaar taraf ke taaze ko sada deta hai. Sab sadne me kitne minute? Koi bach jaaye to -1.

```
2 1 1      ->   2 2 1   ->   2 2 2          jawab 2
2 1 1   0 1     aakhri 1 tak raasta nahi    jawab -1
```

**Saare sade hue PEHLE HI queue me, sab ek saath phailte hain. Ek round = ek minute.** DFS nahi: wo ek hi taraf andar tak ghus jaata.

```
round 1 :   index 0 nikla,   1 sada            mins = 1
round 2 :   index 1 nikla,   2 sada            mins = 2
round 3 :   index 2 nikla,   koi nahi sada     mins = 3        khaali round, isliye mins - 1 = 2
```

**TEMPLATE**

```
har cell :   grid == 2   ->   q.push({i, j})

while (!q.empty())
    sz = q.size()                      pehle pakdo, andar push hoga to size badal jaayega
    while (sz--)                       sirf IS minute wale
        row, col = front, pop
        for (it : dirs)
            newRow = row + it[0],  newCol = col + it[1]
            if (grid ke andar hai && grid[newRow][newCol] == 1)
                grid[newRow][newCol] = 2          push ke saath hi sada do, yahi vis hai
                q.push({newRow, newCol})
    mins++                             while (sz--) ke BAHAR: poora round khatam = ek minute

koi 1 bacha   ->   return -1
return mins == 0 ? 0 : mins - 1        ek bhi sada nahi tha to loop chala hi nahi, 0 - 1 = -1 galat hota
```

[CODE](../13_GRAPHS/01_BFS/05_rotting_oranges.cpp)

---

<a id="01-matrix"></a>

## 6. 01 MATRIX ([LC-542](https://leetcode.com/problems/01-matrix/))

Grid me 0 aur 1. Har khaane ke liye batao: sabse PAAS wala 0 kitne kadam door hai? (Khaana khud 0 hai to 0.)

```
0 0 0            0 0 0
0 1 0     ->     0 1 0
1 1 1            1 2 1          neeche beech wala 1 : sabse paas ka 0 do kadam door
```

**Har 1 se 0 dhoondhne mat niklo, ULTA socho: saare 0 ek saath nikalte hain.** Jo 0 kisi 1 tak pehle pahuncha, wahi uska sabse paas wala.

```
shuru      saare 0 queue me                 dist 0
phir       0 ke bagal wale 1                dist 1
phir       unke bagal wale 1                dist 2
```

**Queue me 3 cheez dekh ke Dijkstra mat samajhna.** Teen isliye ki jagah hi do number ki hai: `row, col`, aur teesra `steps`. Har kadam ka daam 1 hai, to queue me paas wala apne aap pehle aata hai. Kadam ka daam alag-alag ho (4, 1, 7) tab Dijkstra.

**TEMPLATE**

```
dist[n][m] sab 0,  vis[n][m] sab 0
queue me {{row, col}, steps}

har cell :   mat[i][j] == 0   ->   q.push({{i, j}, 0}),  vis[i][j] = 1        saare 0 PEHLE HI queue me

while (!q.empty())
    row, col, steps = front, pop
    dist[row][col] = steps                                   nikla to uska jawab pakka
    for (it : dirs)
        newRow = row + it[0],  newCol = col + it[1]
        if (grid ke andar hai && vis[newRow][newCol] == 0)
            q.push({{newRow, newCol}, steps + 1})
            vis[newRow][newCol] = 1                          push ke saath hi, warna wahi khaana do baar aata
return dist
```

[CODE](../13_GRAPHS/01_BFS/06_01_matrix.cpp)

---

## 7. WORD LADDER ([LC-127](https://leetcode.com/problems/word-ladder/))

Ek word se doosre tak jao. Har baar EK akshar badlo, bana hua word list me hona chahiye. Sabse chhote raaste me kitne word (shuru wala bhi gino)? Na pahunche to 0.

```
hot se dog,  list : hot, dog, dot          hot -> dot -> dog          3
```

**Sabse chhota raasta = BFS.** Padosi `dirs` se nahi milte: har akshar ko a se z badlo, jo set me mila wahi padosi.

```
{hot, 1} nikla :   dot mila, set se hataya          {dot, 2} daala
{dot, 2} nikla :   dog mila, set se hataya          {dog, 3} daala        hot dobara nahi, wo pehle hi hata diya
{dog, 3} nikla :   yahi endWord                     return 3
```

**TEMPLATE**

```
st = list ka set                       set: har baar poori list nahi ghoomni
q.push({beginWord, 1}),  st.erase(beginWord)

while (!q.empty())
    word, level = front, pop           level saath me hai, isliye Oranges wala sz loop nahi
    if (word == endWord)  return level
    for har index i
        original = word[i]
        for ch = 'a' se 'z'
            word[i] = ch
            if (word set me hai)
                st.erase(word)         yahi vis hai
                q.push({word, level + 1})
        word[i] = original             wapas rakho, phir agla akshar
return 0
```

**Wapas kyun rakhna:** `dot` me i = 0 ke baad `zot` reh jaata, i = 1 ke baad `zzt`. Phir aakhri akshar badalne pe `zzg` banta, `dog` kabhi nahi milta.

[CODE](../13_GRAPHS/01_BFS/07_word_ladder.cpp)

<br>

<p align="center"><b>BFS KHATAM</b> (1 se 7) &nbsp;·&nbsp; <a href="#top">upar wali table</a></p>

---

<br><br>

<a id="dfs"></a>

# PARIVAAR 2: DFS, grid pe (8 se 11)

```
kitne tukde                               Islands                  har andekhe pe naya DFS, count++
sabse bada tukda                          Max Area                 wahi, bas DFS ginti lautaye
ghira hua / dono kinaron tak pahunche     Surrounded, Pacific      boundary se ULTA DFS
sirf 1 se bhara RECTANGLE                 Maximal Rectangle        graph nahi, 06 STACK
```

## 8. NUMBER OF ISLANDS ([LC-200](https://leetcode.com/problems/number-of-islands/))

1 = zameen, 0 = paani. Upar, neeche, left, right se judi zameen ek island. Kul kitne island?

```
1 1 0
1 0 0          upar left ke teeno jude          island 1
0 0 1          neeche right wala akela          island 2          jawab 2
```

```
(0,0) pe 1 mila :   DFS ne teeno 1 ko 0 kar diya,   count = 1
aage badhe      :   (0,1), (1,0) ab 0 hain,         dobara nahi gine
(2,2) pe 1 mila :   DFS,                            count = 2
```

<a id="t-dfs"></a>

> **BAAP TEMPLATE** (aage Max Area me yahi copy hoga)

```
for har cell
    if (grid[i][j] == '1')
        DFS(i, j)                      poora island dubo do
        count++

void DFS(i, j)                         void kyun: ginti upar loop me ho rahi, DFS ko kuch lautana nahi
    if (bahar nikal gaye || grid[i][j] == '0')  return        bahar wali jaanch PEHLE, warna crash
    grid[i][j] = '0'                   dubo diya, yahi vis hai
    DFS(neeche), DFS(upar), DFS(right), DFS(left)
```

**Interviewer bole "grid mat badlo":** grid jitna bada `vis` lo aur DFS ko dono bhejo. `grid` batata hai paani hai ya zameen, `vis` batata hai ghoom chuke ya nahi. `grid[i][j] = '0'` ki jagah `vis[i][j] = true`, aur jahan-jahan zameen dekhte ho wahan `vis` bhi dekho: DFS me `|| vis[i][j]` pe return (warna do khaane ek doosre ko bulaate rahenge), bahar loop me `&& !vis[i][j]` (warna wahi island dobara gina jaayega).

[CODE](../13_GRAPHS/02_DFS_GRID/01_number_of_islands.cpp)

---

## 9. MAX AREA OF ISLAND ([LC-695](https://leetcode.com/problems/max-area-of-island/))

Wahi naksha. Sabse BADE island me kitne khaane?

```
1 1 0
1 0 0          upar left wala   1 + 1 + 1 = 3
0 0 1          akela            1                    jawab 3
```

**Upar [ISLANDS](#t-dfs) copy kar, bas:**

```
ans = 0                                island hi na ho to 0 lautana hai
count++  ki jagah   ans = max(ans, DFS(i, j))

int DFS(i, j)                          ab size lautana hai, isliye void nahi
    if (bahar || grid[i][j] == 0)  return 0          paani ka size 0
    grid[i][j] = 0
    return 1 + DFS(neeche) + DFS(upar) + DFS(right) + DFS(left)          1 = ye khaana khud
```

Grid yahan int ki hai (0 / 1), Islands me char thi ('0' / '1').

[CODE](../13_GRAPHS/02_DFS_GRID/02_max_area_of_island.cpp)

---

## 10. SURROUNDED REGIONS ([LC-130](https://leetcode.com/problems/surrounded-regions/))

Jo O chaaron taraf se X se ghire hain, unhe X bana do. Jo kinare tak pahunchte hain, unhe chhodo.

```
X X X X                    X X X X
X O O X          ->        X X X X          beech ke teen ghire the
X X O X                    X X X X
X O X X                    X O X X          ye kinare pe hai, bahar khula
```

<ins>**TRICK: ULTA chalo, boundary ke O se.**</ins> Boundary ka O ghira nahi ho sakta, aur usse juda koi O bhi nahi.

```
boundary pe O sirf (3,1)          DFS chala,  vis ho gaya          bach gaya
beech ke teen O                   kisi ne chhua hi nahi            X bana do
```

**TEMPLATE** (n = row, m = col)

```
for j = 0 se m - 1
    if (!vis[0][j]     && mat[0][j] == 'O')       dfs(0, j)              pehli row
    if (!vis[n - 1][j] && mat[n - 1][j] == 'O')   dfs(n - 1, j)          aakhri row

for i = 0 se n - 1
    if (!vis[i][0]     && mat[i][0] == 'O')       dfs(i, 0)              pehla col
    if (!vis[i][m - 1] && mat[i][m - 1] == 'O')   dfs(i, m - 1)          aakhri col

for har cell
    if (!vis[i][j] && mat[i][j] == 'O')
        mat[i][j] = 'X'                           boundary se raasta nahi mila

dfs(row, col)
    vis[row][col] = 1
    for (it : dirs)
        newRow = row + it[0],  newCol = col + it[1]
        if (mat ke andar hai && !vis[newRow][newCol] && mat[newRow][newCol] == 'O')
            dfs(newRow, newCol)                   "andar" PEHLE dekho, warna crash
```

[CODE](../13_GRAPHS/02_DFS_GRID/03_surrounded_regions.cpp)

---

## 11. PACIFIC ATLANTIC WATER FLOW ([LC-417](https://leetcode.com/problems/pacific-atlantic-water-flow/))

Paani barabar ya neeche wali jagah behta hai. Kaunse cell se paani DONO samundar tak pahunchta hai? Pacific = upar + left, Atlantic = neeche + right.

```
1  2  3          9 :   9 -> 2 -> upar  Pacific,   9 -> 4 -> right  Atlantic        dono, jawab me
8  9  4          1 :   Pacific pe hi hai.  2 aur 8 dono bade, chadhega nahi        jawab me nahi
7  6  5
```

**Wahi SURROUNDED wali chaal: samundar se ULTA andar chalo.** `vis` do: ek Pacific ka, ek Atlantic ka.

**Kab rukna hai?** Main deewar pe khada hoon, peeche samundar. Aage ka paani mere upar se peeche tabhi jaayega jab aage wali deewar mujhse chhoti NA ho.

```
2 se 9 pe :     peeche 2, aage 9        9 ka paani 2 pe girega, samundar tak       aage badho
8 se 1 pe :     peeche 8, aage 1        1 ka paani 8 pe chadh nahi sakta           ruko
```

**TEMPLATE** (n = row, m = col, jaise SURROUNDED me. CODE me ulta naam hai: m row, n col)

```
for j = 0 se m - 1
    DFS(0, j,      INT_MIN, pacific)          upar
    DFS(n - 1, j,  INT_MIN, atlantic)         neeche
for i = 0 se n - 1
    DFS(i, 0,      INT_MIN, pacific)          left
    DFS(i, m - 1,  INT_MIN, atlantic)         right

for har cell
    if (pacific[i][j] && atlantic[i][j])   ans me daalo

DFS(row, col, prev, vis)                      prev = peeche wali deewar. Samundar ki koi deewar nahi, INT_MIN
    if (row < 0 || row >= n || col < 0 || col >= m)  return         bahar wali jaanch PEHLE
    if (prev > heights[row][col] || vis[row][col])  return          peeche wali badi, ya ghoom chuke
    vis[row][col] = true
    for (it : dirs)
        newRow = row + it[0],  newCol = col + it[1]
        DFS(newRow, newCol, heights[row][col], vis)                 ab meri deewar peeche wali ban gayi
```

[CODE](../13_GRAPHS/02_DFS_GRID/04_pacific_atlantic.cpp)

<br>

<p align="center"><b>DFS KHATAM</b> (8 se 11) &nbsp;·&nbsp; <a href="#top">upar wali table</a></p>

---

<br><br>

<a id="topo"></a>

# PARIVAAR 3: TOPO, pehle ye phir wo (12 se 15)

```
pehle ye, phir wo / teer wala chakkar     Course, Build Order      indegree
gol me na phase                           Safe States              graph ulta, phir indegree
sorted words, akshar ka order             Alien Dictionary         pehla farak = teer, phir indegree
```

<a id="course-schedule"></a>

## 12. COURSE SCHEDULE ([LC-207](https://leetcode.com/problems/course-schedule/))

Kuch course doosre ke baad hi le sakte ho. `[1, 0]` = 1 lene se pehle 0. Kya saare course poore ho sakte hain?

```
[1, 0], [2, 1]           0 -> 1 -> 2                        haan
[1, 0], [0, 1]           0 aur 1 ek doosre ke intezaar me   na
```

```
indegree ka hisaab

[1,0], [2,0], [3,1], [3,2]                              chakkar  [1,0], [0,1]

node        0  1  2  3      queue                       node      0  1
shuru       0  1  1  2      0                           shuru     1  1       queue khaali
0 liya      0  0  0  2      1, 2
1 liya      0  0  0  1      2       3 abhi 2 ke wait    koi shuru hi nahi ho saka
2 liya      0  0  0  0      3                           topo me 0 course, 0 != 2, na
3 liya                      khaali
topo me 4 course, 4 == 4, haan
```

<a id="t-topo"></a>

> **BAAP TEMPLATE** (KAHN, aage Build Order me yahi copy hoga, `while` wala hissa Safe States aur Alien me bhi)

```
for (it : prerequisites)
    u = it[1],  v = it[0]              jo PEHLE hona hai wo u:  0 -> 1
    adj[u].push_back(v)
    indegree[v]++                      teer v ki taraf ja raha hai

indegree 0 wale sab  ->  q.push

while (!q.empty())
    node = front, pop
    topo.push_back(node)
    for (it : adj[node])
        indegree[it]--                 node ho gaya, iske baad walon ki ek shart kam
        if (indegree[it] == 0)  q.push(it)

return topo.size() == numCourses       chakkar wale kabhi 0 pe nahi aate, size chhota reh jaata
```

`vis` nahi chahiye: node ek hi baar 0 pe aata hai.

[CODE](../13_GRAPHS/03_TOPO/01_course_schedule.cpp)

---

## 13. BUILD ORDER: ready me se SABSE CHHOTA pehle

`0 -> 1` = 0 banne ke baad hi 1. Poora ORDER do. Ek saath kai ready hon to sabse chhota pehle. Chakkar ho to khaali list.

```
4 module,  0 -> 1          ->   0 1 2 3
```

**Queue kyun nahi, min-heap kyun?** Shuru me ready: 0, 2, 3. Phir 0 nikla, 1 ready hua:

```
queue :   2, 3, 1         1 line me sabse peeche laga          0 2 3 1        galat
heap  :   1, 2, 3         sabse chhota upar                    0 1 2 3        sahi
```

**Upar [COURSE SCHEDULE](#t-topo) copy kar, bas:**

```
u = it[0],  v = it[1]              yahan 0 -> 1 seedha likha hai, pehle wala it[0] pe
queue ki jagah min-heap            front() ki jagah top()

topo.size() == n   ->   return topo
warna              ->   return {}                chakkar tha
```

**u kahan hai, ye har baar sawaal se poochho: PEHLE kya hona hai?**

```
Course Schedule   [1, 0]     1 se pehle 0        pehle wala it[1] pe
Build Order       [0, 1]     0 ke baad 1         pehle wala it[0] pe

copy karte waqt it[1] reh gaya to 1 0 2 3 aata, sahi 0 1 2 3
```

[CODE](../13_GRAPHS/03_TOPO/02_build_order_smallest_first.cpp)

---

<a id="safe-states"></a>

## 14. FIND EVENTUAL SAFE STATES ([LC-802](https://leetcode.com/problems/find-eventual-safe-states/))

Terminal node = jiske aage koi raasta nahi. Safe node = wahan se koi bhi raasta pakdo, terminal pe hi rukoge. Saare safe node do, chhote se bade.

```
0 -> 1, 2     1 -> 2, 3     2 -> 5     3 -> 0     4 -> 5     5 ->     6 ->

jawab   2 4 5 6                 0 -> 1 -> 3 -> 0 gol ghoom raha
```

<ins>**SAWAAL ASAL ME YE HAI: GRAPH ULTA KARO, PHIR KIS-KIS KI INDEGREE 0 HO JAAYEGI?**</ins>

**ULTA KYUN:** sawaal OUTDEGREE ki baat karta hai (aage kitne raaste), topo sirf INDEGREE jaanta hai. Teer ulta kar do, outdegree hi indegree ban gayi.

```
node             0  1  2  3  4  5  6       queue
ulti indegree    2  2  1  1  1  0  0       5, 6           terminal: shuru se 0
5 liya           2  2  0  1  0             6, 2, 4        5 ki taraf 2 aur 4 aa rahe the
2 liya           1  1     1                4
4 liya           1  1     1                khaali         0, 1, 3 gol me, kabhi 0 nahi hue
```

**TEMPLATE**

```
adj = graph se                                     STEP 1: upar "ADJ KAISE BANEGA" ka GRAPH wala
indegree sab 0

for i = 0 se n - 1                                 STEP 2: teer ulta
    for (it : adj[i])
        adjRev[it].push_back(i)                    0 -> 1 tha, ab 1 -> 0
        indegree[i]++                              ulta hua to teer i ki taraf aaya

indegree 0 wale sab  ->  q.push                    5, 6

while (!q.empty())                                 STEP 3: wahi COURSE SCHEDULE wala
    node = front, pop
    ans.push_back(node)
    for (it : adjRev[node])                        yahan bhi adjRev
        indegree[it]--
        if (indegree[it] == 0)  q.push(it)

sort(ans)                                          queue se 5 6 2 4 nikla
return ans                                         2 4 5 6.  size dekhna nahi, jo bache wahi safe nahi
```

<ins>**`while` KE ANDAR `adj[node]` REH JAATA HAI, WAHAN `adjRev[node]`.**</ins>

[CODE](../13_GRAPHS/03_TOPO/03_find_eventual_safe_states.cpp)

---

## 15. ALIEN DICTIONARY (LC-269 Premium hai, iska [GFG](https://www.geeksforgeeks.org/problems/alien-dictionary/1))

Words alien ke order me sorted diye hain. Akshar ka order batao. Ban hi na sake to `""`.

```
baa
abcd        pehla farak   b a        b -> a
abca        pehla farak   d a        d -> a
cab         pehla farak   a c        a -> c
cad         pehla farak   b d        b -> d             jawab   b d a c
```

![b se a, a se c, b se d, d se a](images/alien_dictionary.svg)

<ins>**SAWAAL ASAL ME YE HAI: DO PADOSI WORD KA PEHLA FARAK = EK TEER. PHIR TOPO.**</ins>

```
node         a  b  c  d      queue
inDegree     2  0  1  1      b
b liya       1     1  0      d
d liya       0     1         a
a liya             0         c                          b d a c
```

**TEMPLATE** (`while` wala hissa upar [COURSE SCHEDULE](#t-topo) se)

```
adj
inDegree(26, 0)
exists(26, false)                              ye GFG me pehle k tha

for (word : words)
    for (ch : word)
        exists[ch - 'a'] = true                jo words me hain unhi ke saath khelna hai, aur koi nahi

for (i = 0;  i < words.size() - 1;  i++)
    s1 = words[i]                              baa
    s2 = words[i + 1]                          abcd
    len = min(s1.size(), s2.size())            3

    j = 0
    while (j < len && s1[j] == s2[j])          same hai, koi dikkat nahi, aage badho
        j++

    if (j < len)                               farak mila:  b aur a
        u = s1[j] - 'a'                        b
        v = s2[j] - 'a'                        a
        adj[u].push_back(v)                    b -> a
        inDegree[v]++
    else if (s1.size() > s2.size())            abcd, abc :  sab same, par lamba pehle. Ban hi nahi sakta
        return ""

for (i = 0;  i < 26;  i++)
    if (inDegree[i] == 0 && exists[i])         q me jaayega b.   z words me hai hi nahi, use kyun daalein
        q.push(i)

while (!q.empty())                             poora COURSE SCHEDULE wala, bas topo ki jagah:
    ans += (char)(node + 'a')                  number se wapas akshar

kisi ki inDegree 0 nahi hui  ->  return ""     wo ans me aaya hi nahi, cycle me phasa hai  (z, x, z)
warna                        ->  return ans    b d a c
```

[CODE](../13_GRAPHS/03_TOPO/04_alien_dictionary.cpp)

<br>

<p align="center"><b>TOPO KHATAM</b> (12 se 15) &nbsp;·&nbsp; <a href="#top">upar wali table</a></p>

---

<br><br>

<a id="dijkstra"></a>

# PARIVAAR 4: DIJKSTRA (16 se 21)

```
ek jagah SE sabse sasta                   Dijkstra, Network Delay  min-heap
raaste ka SABSE BADA kadam kam ho         Minimum Effort           + ki jagah max
zyada se zyada k stop                     Cheapest Flights         heap ki jagah queue
SABKO jodo, KUL kharcha kam               Prim                     dist ki jagah vis + sum
sabse kam time me KITNE raaste            Ways to Arrive           ways[], barabar pe jodo
```

## 16. DIJKSTRA ([GFG](https://www.geeksforgeeks.org/problems/implementing-dijkstra-set-1-adjacency-matrix/1))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n node + bina disha wale edges {u, v, w} + ek source · **LAUTANA:** source SE HAR node tak ka sabse kam weight, har node ka ALAG number (array)
>
> $\color{red}{\textbf{Padosi:}}$ kisi ek jagah SE nahi, SABKO jodna ho aur KUL kharcha maange to Prim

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

<a id="t-dijkstra"></a>

> **BAAP TEMPLATE** (aage Network Delay aur Ways to Arrive me yahi copy hoga, baaki teen ki soch yahi hai)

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

[CODE](../13_GRAPHS/04_DIJKSTRA_PRIM/01_dijkstra.cpp)

---

## 17. NETWORK DELAY TIME ([LC-743](https://leetcode.com/problems/network-delay-time/))

`n` computer hain, 1 se n. Taar ek hi taraf jaata hai, har taar ka apna time hai. Computer `k` se ek signal chhoda, wo saare raaston pe **ek saath** badhta hai. Kitne second me har computer tak pahunch jaayega? Koi ek bhi chhoot jaaye to -1.

```
n = 4,  k = 2

1  <--1--  2  --1-->  3  --1-->  4

computer      1    2    3    4
kab pahuncha  1    0    1    2          Output: 2
```

**Jod kyun nahi, MAX kyun?** Signal 1 aur 3 ki taraf ek saath nikla, baari-baari nahi. To poora kaam tab khatam jab **sabse aakhri** wale (4) tak pahunche, 2 second me. Jod `1 + 1 + 2 = 4` galat hai.

**Upar [DIJKSTRA](#t-dijkstra) copy kar, bas:**

```
adj[u].push_back({v, w})            taar ek taraf hai, ulta wala push nahi

vector<int> dist(n + 1, 1e9)        computer 1 se n hain, index n chahiye
dist[k] = 0                         shuru k se

while loop ke BAAD:
    ans = dist[1] se dist[n] tak ka sabse bada
    ans == 1e9  ->  -1              koi computer chhoot gaya
    warna ans
```

**`i = 1` se kyun, 0 se nahi?** Computer 0 hai hi nahi, `dist[0]` hamesha 1e9 rahega. 0 se chalaya to har baar -1 aayega.

[CODE](../13_GRAPHS/04_DIJKSTRA_PRIM/02_network_delay_time.cpp)

---

## 18. PATH WITH MINIMUM EFFORT ([LC-1631](https://leetcode.com/problems/path-with-minimum-effort/))

Pahaadi grid, har jagah ki oonchai. Upar-left se neeche-right jaana hai. Ek kadam ki mehnat = dono oonchai ka farak. Raaste ki mehnat = uska SABSE BADA ek kadam. Sabse kam mehnat wala raasta, uski mehnat lautao.

```
1 2 2
3 8 2
5 3 5          Output: 2

1, 3, 5, 3, 5      kadam 2 2 2 2      sabse bada 2     <- ye
1, 2, 2, 2, 5      kadam 1 0 0 3      sabse bada 3
```

**TEMPLATE** (soch Dijkstra ki, par adj nahi, grid hai)

```
pq = MIN-heap {diff, {row, col}}                   diff PEHLE, tabhi sabse kam mehnat upar
dist[n][m] sab 1e9
dist[0][0] = 0
pq.push({0, {0, 0}})
dirs = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}}

while (!pq.empty())
    diff, row, col = top, pop                      diff = yahan tak ka sabse bada kadam

    if (row == n - 1 && col == m - 1)
        return diff                                heap se sabse kam pehle nikla, yahi jawab

    for (auto &it : dirs)
        newRow = row + it[0],  newCol = col + it[1]
        if (grid ke andar hai)
            newEffort = max( abs(heights[newRow][newCol] - heights[row][col]),  diff )
            if (newEffort < dist[newRow][newCol])
                dist[newRow][newCol] = newEffort
                pq.push({newEffort, {newRow, newCol}})
return 0
```

**Badli line, `+` ki jagah `max`:** Dijkstra me raasta JUDTA hai (wt + edge). Yahan sabse bada kadam yaad rakhna hai. `+` likha to 1, 2, 2, 2, 5 ka jod 4 sabse kam nikalta, jawab 4 aata, sahi 2.

[CODE](../13_GRAPHS/04_DIJKSTRA_PRIM/03_path_with_minimum_effort.cpp)

---

## 19. CHEAPEST FLIGHTS WITHIN K STOPS ([LC-787](https://leetcode.com/problems/cheapest-flights-within-k-stops/))

Sabse sasta raasta, par beech me zyada se zyada k stop. Flight ek hi taraf jaati hai. Raasta na ho to -1.

```
0 -> 1  100,   1 -> 2  100,   0 -> 2  500           0 se 2

k = 1 :   0 -> 1 -> 2 = 200
k = 0 :   0 -> 2 = 500           200 wala sasta hai, par ek stop leta hai
```

**Heap nahi, QUEUE kyun?** Ab order stops ka chahiye. Stops har baar sirf +1 badhta hai, to queue me apne aap 0, 1, 2 ke order me lagta hai. Heap bhi yahi order deta, sorting ka kharcha faltu.

**TEMPLATE** (soch Dijkstra ki, heap ki jagah queue, `stops` saath me)

```
adj[u].push_back({v, w})                    ek hi taraf
queue me {stops, {node, distance}}          q.push({0, {src, 0}})
dist sab 1e9,  dist[src] = 0

while (!q.empty())
    stops, node, distance = front, pop
    if (stops > k)  continue                wt > dist[node] ki jagah
    for (it : adj[node])
        v = it.first,  edge = it.second     sirf is flight ka daam
        if (distance + edge < dist[v])      wahi Dijkstra wali line
            dist[v] = distance + edge
            q.push({stops + 1, {v, distance + edge}})

return dist[dst] == 1e9 ? -1 : dist[dst]
```

[CODE](../13_GRAPHS/04_DIJKSTRA_PRIM/04_cheapest_flights_k_stops.cpp)

---

<a id="prim"></a>

## 20. MIN COST TO CONNECT ALL POINTS ([LC-1584](https://leetcode.com/problems/min-cost-to-connect-all-points/), Prim)

Kuch ghar hain, sabko taar se jodna hai. Do ghar jodne ka kharcha = |x1 - x2| + |y1 - y2|. Sab jud jaayein, KUL kharcha sabse kam kitna?

```
ghar :   0 (0,0)     1 (0,4)     2 (3,4)

0 - 1 : 4,   1 - 2 : 3,   0 - 2 : 7          4 + 3 = 7, teeno jud gaye          jawab 7
```

$\color{red}{\textbf{Padosi:}}$ Dijkstra poochta hai "0 SE har ghar tak kitna", har ghar ka alag number. Ye "SABKO jodne ka KUL", ek number.

**STEP 1: adj khud banao**, sawaal sirf points deta hai

```
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        int x1 = points[i][0],  y1 = points[i][1];
        int x2 = points[j][0],  y2 = points[j][1];
        int d = abs(x1 - x2) + abs(y1 - y2);
        adj[i].push_back({j, d});
        adj[j].push_back({i, d});
```

**STEP 2: TEMPLATE** (soch Dijkstra ki, `dist` ki jagah `vis` + `sum`)

```
pq = MIN-heap {wt, node}
vis sab false
pq.push({0, 0}),  sum = 0

while (!pq.empty())
    wt, node = top, pop
    if (vis[node])  continue               jud chuka, dobara nahi
    vis[node] = true                       POP pe mark: heap me ek ghar ke kai daam pade, sabse sasta pehle nikla
    sum += wt
    for (it : adj[node])
        if (!vis[it.first])
            pq.push({it.second, it.first})         sirf edge, wt + edge NAHI
return sum
```

**Sirf edge kyun:** naya taar kitne ka laga, bas wahi jodna hai. Poora raasta nahi.

```
{0, 0} nikla     sum = 0          1 (4),  2 (7) daale
{4, 1} nikla     sum = 4          2 (3) daala
{3, 2} nikla     sum = 7          sab jud gaye
{7, 2} nikla     vis hai, chhodo

wt + edge daalte to 2 ka daam 4 + 3 = 7 hota,  sum = 4 + 7 = 11,  galat
```

**DOUBT: `if (vis[node]) continue` hata dun to? `vis` to dobara true hi hoga, farak kya?**

<ins>**Farak `vis` se nahi, uske NEECHE wali line `sum += wt` se padta hai.**</ins>

```
{3, 2} nikla     sum = 7           sab jud gaye, yahi jawab hai.   heap me {7, 2} abhi pada hai

{7, 2} nikla     vis[2] = true     pehle se true tha, kuch nahi bigda
                 sum += 7          sum = 14, ghar 2 ka taar DO baar gin liya, galat
```

```
Prim          har nikaalne pe sum badhta hai                     continue ZAROORI
Dijkstra      sum hai hi nahi, dist sirf SASTA mile to badle     continue hatao to bhi jawab sahi, bas chakkar zyada
```

[CODE](../13_GRAPHS/04_DIJKSTRA_PRIM/05_min_cost_connect_points.cpp)

---

## 21. NUMBER OF WAYS TO ARRIVE AT DESTINATION ([LC-1976](https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/))

0 se n - 1 tak sabse kam time me pahunchna hai. Us sabse kam time me KITNE raaste hain? Jawab `% 1e9 + 7`.

![0 se 8 tak 4 time me 5 raaste](images/ways_to_arrive.svg)

```
8 pe:   5 se aaya   3 + 1 = 4      pehli baar          ways = 3
        6 se aaya   3 + 1 = 4      barabar             ways = 3 + 2 = 5
        7 se aaya   4 + 1 = 5      mehenga, chhodo                            Output: 5
```

**Upar [DIJKSTRA](#t-dijkstra) copy kar, bas:**

```
mod = 1e9 + 7
pq me {long long, long long}
vector<long long> dist(n, LLONG_MAX)
vector<long long> ways(n, 0)
dist[0] = 0,  ways[0] = 1                         0 pe khade hain, 1 raasta

while (!pq.empty())
    long long wt = pq.top().first                 int nahi: 10^9 ki 3 sadak = 3 * 10^9, int me nahi aata
    node, pop

    for (it : adj[node])
        if (wt + it.second < dist[it.first])      itne kam time me pehli baar aaye
            dist[it.first] = wt + it.second
            ways[it.first] = ways[node]           5 tak 3 raaste the, to 8 tak bhi 3
            pq.push({wt + it.second, it.first})

        else if (wt + it.second == dist[it.first])        6 se bhi 8 tak wahi 4 time
            ways[it.first] = (ways[it.first] + ways[node]) % mod
                                                  8 ne 6 se poocha: tere kitne raaste? 2. apne me jode: 3 + 2 = 5
                                                  push nahi, {4, 8} heap me pehle se hai
return ways[n - 1]
```

**`dist` me 1e9 kyun nahi:** yahan ek sadak akeli 1e9 ki ho sakti hai.

```
0 - 1 : 1e9,   1 - 2 : 1e9
0 + 1e9 < 1e9  jhooth, to 1 heap me gaya hi nahi          jawab 0, sahi 1
```

[CODE](../13_GRAPHS/04_DIJKSTRA_PRIM/06_number_of_ways_to_arrive.cpp)

<br>

<p align="center"><b>DIJKSTRA KHATAM</b> (16 se 21) &nbsp;·&nbsp; <a href="#top">upar wali table</a></p>

---

<br><br>

<a id="dsu"></a>

# PARIVAAR 5: DSU (22 se 27)

```
edge ek-ek aati, kaun kiske group me      DSU, Provinces           Provinces ka matrix register hai:
                                                                   [i][j] = 1 matlab i aur j jude, dirs NAHI
faltu edge / kisne chakkar banaya         Redundant                jodne se pehle leader dekho
sab jodne me kitni baar, naya taar nahi   Network Connected        faltu gino, leader - 1
same row ya same column = juda            Most Stones              row aur column khud node
same email = ek hi insaan                 Accounts Merge           account ka index node, map (mail -> index)
```

## 22. DSU (Union-Find) ([GFG](https://www.geeksforgeeks.org/problems/number-of-provinces/1))

n node aur bina disha wale edges. DSU se batao kitne alag group hain.

```
Input:  n = 5, edges = [[0,1],[1,2],[3,4]]
Output: 2
```

**Pehchaan:** group banane hain, edge ek-ek aati hai aur do group ko jodti hai. Har group ka ek LEADER.

<a id="t-dsu"></a>

> **BAAP TEMPLATE** (is parivaar ke paanchon bhai me yahi copy hoga)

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

[CODE](../13_GRAPHS/05_DSU/01_dsu_components.cpp)

---

## 23. NUMBER OF PROVINCES ([LC-547](https://leetcode.com/problems/number-of-provinces/))

`isConnected` = n x n ka register, 1 = juda, 0 = nahi. Kitne alag tukde?

```
Input:  [[1,1,0],[1,1,0],[0,0,1]]
Output: 2

        0 1 2
    0   1 1 0        0 bola: main 1 se juda hoon
    1   1 1 0        1 bola: main 0 se juda hoon
    2   0 0 1        2 bola: main bas khud se        0 - 1    2    ->  2
```

**Upar [DSU](#t-dsu) copy kar, bas edges ki jagah register:**

```
for i, for j:
    if (isConnected[i][j] == 1)       jahan 1 hai wahin jodo, warna 0 wale
        dsu.unite(i, j);              bhi jud jaate aur jawab hamesha 1
```

[CODE](../13_GRAPHS/05_DSU/02_number_of_provinces.cpp)

---

## 24. REDUNDANT CONNECTION ([LC-684](https://leetcode.com/problems/redundant-connection/))

Gaon 1 se n, sadkein ek-ek karke bani. n - 1 kaafi thi, n ban gayi. Ek faltu sadak lautao (kai ho to list me sabse baad wali).

```
Input:  [1,2] [2,3] [3,4] [1,4] [1,5]
Output: [1,4]

1 --- 2
|     |
4 --- 3        5            [1,4] aane se PEHLE hi 1 - 2 - 3 - 4 jude the
```

**Upar [DSU](#t-dsu) copy kar, bas do badlaav:**

```
DSU(n):   parent, rnk ka size n + 1            gaon 1 se n hain, 0 se nahi. size n me parent[n] bahar
          for i = 1 se n:  parent[i] = i

n = edges.size()                               gaon kitne ye diya nahi. n gaon, n hi sadak
har sadak pe, jodne se PEHLE:
    if (find(a) == find(b))  return sadak      dono ka leader pehle se ek = ye sadak faltu
    unite(a, b)                                pehle jod diya to har sadak faltu dikhegi
```

[CODE](../13_GRAPHS/05_DSU/03_redundant_connection.cpp)

---

## 25. MAKE NETWORK CONNECTED ([LC-1319](https://leetcode.com/problems/number-of-operations-to-make-network-connected/))

n computer (0 se n - 1), kuch taar lage hain. Naya taar nahi milega, laga hua nikaal ke kahin aur laga sakte ho. Sab jud jaayein, kam se kam kitni baar? Na ho sake to -1.

```
Input:  n = 4,  [0,1] [0,2] [1,2]
Output: 1

0 --- 1
 \   /          3 akela
   2

faltu taar    [1,2]                0-1 aur 0-2 se teeno pehle hi jude the       1 taar HAI
tukde         {0,1,2}  {3}         2 tukde, unhe jodne ko                       1 taar CHAHIYE
                                   1 >= 1, ho jaayega.  [1,2] nikaal ke 1-3 pe laga do
```

**Upar [DSU](#t-dsu) copy kar (naam 0 se hain, size n), bas:**

```diff
  har taar pe:
      if (find(a) == find(b))  countExtra++      dono pehle se jude the = ye TAAR faltu, nikaal ke kahin aur laga sakte
      unite(a, b)

  har i pe:  if (find(i) == i)  count++          kitne tukde bache

- ans = count - 1                                kitne taar CHAHIYE
- if (countExtra >= ans)  return ans             kitne taar HAIN >= kitne CHAHIYE
  return -1                                      faltu taar kam pad gaye
```

**Ye laal kyun:** `- 1` isliye ki taar tukdon ke **beech** me lagta hai, aur beech hamesha ek kam hote hain.

```
[tukda]                              1 tukda      0 taar
[tukda] --- [tukda]                  2 tukde      1 taar
[tukda] --- [tukda] --- [tukda]      3 tukde      2 taar
```

[CODE](../13_GRAPHS/05_DSU/04_make_network_connected.cpp)

---

## 26. MOST STONES REMOVED ([LC-947](https://leetcode.com/problems/most-stones-removed-with-same-row-or-column/))

Patthar `[row, col]` pe rakhe hain. Ek tabhi hatega jab usi row ya usi column me koi aur bacha ho. Zyada se zyada kitne hatenge?

```
Input:  [0,0] [0,2] [1,3] [3,0] [3,2] [4,3]
Output: 4

        c0  c1  c2  c3
  r0    X   .   X   .
  r1    .   .   .   X
  r2    .   .   .   .          r2 aur c1 khaali
  r3    X   .   X   .
  r4    .   .   .   X
```

**Patthar khud node nahi, uski ROW aur COLUMN node hain.** Patthar unhe jodta hai.

```
row   0 1 2 3 4
col   0 1 2 3   ->   5 6 7 8       + maxRow + 1, warna row 0 aur col 0 ek hi node

patthar    jodo     tukde
[0,0]      0 - 5    {0,5}
[0,2]      0 - 7    {0,5,7}
[1,3]      1 - 8    {0,5,7}    {1,8}
[3,0]      3 - 5    {0,5,7,3}  {1,8}
[3,2]      3 - 7    pehle se saath
[4,3]      4 - 8    {0,5,7,3}  {1,8,4}

har tukde me 1 bachta hai:   6 patthar - 2 tukde = 4
```

**Upar [DSU](#t-dsu) copy kar, bas:**

```diff
  DSU(n):   parent, rnk ka size n + 1
            for i = 0 se n:  parent[i] = i     n bhi: aakhri node 8 chhoota to uska leader 0 ban jaata, jawab 5, sahi 4

  maxRow = 0,  maxCol = 0
  har patthar pe:  dono ka max nikaalo         4 aur 3, grid ka size diya nahi tha

- DSU ds(maxRow + maxCol + 1)                  sabse bada node 8, + 1 chhoota to phata
  unordered_map<int, int> mp

  har patthar pe:
      nodeRow = it[0]
-     nodeCol = it[1] + maxRow + 1
      ds.unite(nodeRow, nodeCol)
      mp[nodeRow] = 1,  mp[nodeCol] = 1        2 aur 6 nahi aayenge. aa gaye to 6 - 4 = 2, GALAT

  count = 0
  mp ke har node pe:  if (find(node) == node)  count++
  return stones.size() - count
```

[CODE](../13_GRAPHS/05_DSU/05_most_stones_removed.cpp)

---

## 27. ACCOUNTS MERGE ([LC-721](https://leetcode.com/problems/accounts-merge/))

Har account me naam, phir uski email. Ek bhi email same = ek hi insaan. Uske saare account jod do, email SORTED. Naam same hona kaafi nahi.

```
Input:
{"John", "j1@com", "j2@com", "j3@com"}   -> 0
{"John", "j4@com"}                       -> 1       naam same, par mail kisi se nahi milti = alag John
{"Raj",  "r1@com", "r2@com"}             -> 2
{"John", "j1@com", "j5@com"}             -> 3       j1@com 0 me bhi hai = 0 wala hi John
{"Raj",  "r2@com", "r3@com"}             -> 4       r2@com 2 me bhi hai = 2 wala hi Raj
{"Mary", "m1@com"}                       -> 5

Output:
{"John", "j1@com", "j2@com", "j3@com", "j5@com"}
{"John", "j4@com"}
{"Raj",  "r1@com", "r2@com", "r3@com"}
{"Mary", "m1@com"}
```

**Email node nahi, ACCOUNT KA INDEX node hai.** Same email do index ko jodti hai.

**STEP 1: map (mail -> index), same mail dikhi to jodo**

```
j1@com -> 0
j2@com -> 0
j3@com -> 0
j4@com -> 1
r1@com -> 2
r2@com -> 2
j1@com            3 pe phir dikhi, map me 0 hai      ->   unite(3, 0)
j5@com -> 3
r2@com            4 pe phir dikhi, map me 2 hai      ->   unite(4, 2)
r3@com -> 4
m1@com -> 5

shuru me      (0)   (1)   (2)   (3)   (4)   (5)      sab akele

ab             0     1     2     5
               |           |
               3           4
```

**STEP 2: har mail apne LEADER ki list me**

```
mergeMail[0]   j1@com  j2@com  j3@com  j5@com        j5@com -> 3, aur 3 ka leader 0
mergeMail[1]   j4@com
mergeMail[2]   r1@com  r2@com  r3@com                r3@com -> 4, aur 4 ka leader 2
mergeMail[3]   khaali
mergeMail[4]   khaali
mergeMail[5]   m1@com
```

**STEP 3: khaali chhodo, baaki sort karo, aage naam lagao**

```
mergeMail[0]   ->   {"John", "j1@com", "j2@com", "j3@com", "j5@com"}        naam = accounts[0][0]
```

Leader 0 ki jagah 3 bhi ban sakta hai. Farak nahi, naam dono ka John.

**Upar [DSU](#t-dsu) copy kar, phir teen step:**

```
DSU ds(n)                                        n = accounts.size()

STEP 1   unordered_map<string, int> mp           mail -> kis index pe pehli baar dikhi
         har account i,  j = 1 se                j = 0 pe naam hai, naam se jodna nahi
             mail = accounts[i][j]
             mp me nahi hai    mp[mail] = i
             pehle se hai      ds.unite(i, mp[mail])

STEP 2   vector<string> mergeMail[n]             n list, har index ki apni, shuru me saari khaali
         mp ke har (mail, index) pe:
             node = ds.find(index)               find hataya to j5@com akeli 3 pe, r3@com akeli 4 pe: 4 ki jagah 6 account
             mergeMail[node].push_back(mail)

STEP 3   har i pe:
             mergeMail[i] khaali  ->  continue   3 aur 4 kisi aur me mil gaye
             sort(mergeMail[i])
             temp = naam accounts[i][0], phir saari mail
             ans.push_back(temp)
```

[CODE](../13_GRAPHS/05_DSU/06_accounts_merge.cpp)
