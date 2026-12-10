## PATTERN 9 — DESIGN (data-structure)


> [!IMPORTANT]
> **BROAD IDEA:** data-structure ko khud banao (built-in ke bina) -> array + pointers/nodes se.
>
> **KAB:** "class banao": HashMap / HashSet built-in ke bina · LRU cache · get / put O(1)

> [!IMPORTANT]
> **★ DHYAAN:** HashMap: array of buckets, har bucket ek list · index = hash(key) % size · same key aaye to update



████████████████████████████████

### ▸ DESIGN HASHMAP (LLD)

**SAWAAL** Built-in map use kiye bina apna HashMap banao (string key, int value). put(key, val): key pehle se ho to value badlo, warna naya jodo. get(key): value lautao, na mile to -1. remove(key): key hatao.

- **e.g.** `put("a",1) put("b",2) put("a",5) get("a") -> 5 · size() -> 2 · remove("b") get("b") -> -1`
- **kyun:** "a" dobara aaya to naya node nahi, value 5 ho gayi -> keys sirf a,b = 2 · b hata to -1
- **aur e.g.** `put("x",1) get("y") -> -1 · put("x",2) get("x") -> 2 · size() -> 1`

### VISUAL

```
VISUAL:                                      Entry = | key | value | next |
   buckets
   ┌────┐
 0 │ - ──┼──> NULL
   ├────┤
 1 │ - ──┼──> | apple | 5 | - ─|──> NULL
   ├────┤
 2 │ - ──┼──> | cat | 9 | - ─|──> | dog | 4 | - ─|──> NULL     <- COLLISION (chain)
   └────┘
   buckets[i] = us chain ka HEAD (ya NULL).
```

### REMOVE head vs beech

```
REMOVE head (prev==null):            REMOVE beech (prev exist):
   buckets[i]->[A]->[B]->NULL           [A]->[B]->[C]->NULL   (remove B)
               ^curr                          ^prev ^curr
   buckets[i] = curr->next              prev->next = curr->next
   => buckets[i]->[B]->NULL             => [A]->[C]->NULL
(redo ke liye poora code: file 08_DSA/09_DESIGN/01_hashmap.cpp)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye calls ek-ek karke chala: `put("a",1)  put("b",2)  put("a",5)  get("a")  size()  remove("b")  get("b")`
>
> **1. Pehle sawaal dekh, kya maang raha hai:** apna map: put = key nayi to jodo, purani to sirf VALUE badlo (dohri key nahi). get = value, na ho to -1. remove = key hatao. size = kitni key.
> e.g. `put("x",1) put("x",2)`: x ek hi baar, value 2 -> size 1.
>
> **2. Buckets ka array (cap = 16 khaane, sab khaali), har khaane me ek CHAIN (linked list). key ka khaana = hash(key) % cap.** Maan lo "a" aur "b" dono ek hi khaane me gaye (collision), taaki chain dikhe. count = 0. Har call pe:
> - key ka khaana nikaal
> - put: chain pe ungli chala; key mili -> value badlo; chain khatam -> aakhir me naya node jodo, count +1
> - get: chain pe chala, mili to value, warna -1
> - remove: chain pe chala (curr, aur uske peeche prev); mili -> peeche wale ko aage wale se jodo, count -1
>
> Har call ki ek line bhar:
>
> ```
> call | khaana | chain (head se) | count | lautaya
> -----+--------+-----------------+-------+--------
>      |        |                 |       |
>      |        |                 |       |
> ```
>
> remove("b") ki har ungli ki ek line:
>
> ```
> curr | prev | key mili? | kaun kisse juda | phir prev, curr kahan?
> -----+------+-----------+-----------------+-----------------------
>      |      |           |                 |
> ```
>
> **3.** put("a",5) wali line pe ruk: a mili, value 5 kar di. Ab ungli wahin roki ya chain pe aage chalti rahi? Chalti rahi to b pe pahunchi, b ke aage NULL: wahan kya jud jaata, count kitna hota?
>
> **4.** remove("b") me: prev shuru me kahan (head ke peeche koi nahi)? a pe key nahi mili, prev ko aage kaise khiskaoge? `prev = prev->next` likha to prev abhi kya hai, uska next kya?
>
> **5.** Aakhri get("b") aur size likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* put me key MILI, update kiya par `return` nahi (end pe duplicate node) · remove me `prev = prev->next` (NULL->next crash)

**CODE**
```cpp
struct Entry {                              // Entry = | key | value | next |
    string key;
    int value;
    Entry *next;
    Entry(string k, int v) : key(k), value(v), next(nullptr) {}
};

class MyHashMap {                           // ARRAY (buckets), har slot ek CHAIN
    int count;                              // kitne pairs
    int cap;                                // slots = 16
    vector<Entry *> buckets;                // buckets[i] = chain ka HEAD, khud POINTER: isliye
                                            //   array-assign (buckets[i] = X) + node-link (X->next) MIX

public:
    MyHashMap() {
        count = 0;
        cap = 16;
        buckets.resize(cap);                // resize -> sab slot nullptr
    }

    void put(string key, int val) {
        int index = hash<string>{}(key) % cap;   // ★ % cap: hash bada number, slot 0..cap-1 me laana
        Entry *node = new Entry(key, val);
        if (buckets[index] == nullptr) {    // khaali slot: naya node hi chain ka head
            buckets[index] = node;
            count++;
        }
        else {                              // same index (collision) -> chain me jodo
            Entry *curr = buckets[index];
            // curr != NULL (curr->next != NULL nahi): AAKHRI node pe bhi khade hoke uski key dekhni hai;
            // wahan else ke if me curr->next == NULL dikhega -> usi ke next me naya node jod denge
            while (curr != NULL) {
                if (curr->key == key) {
                    curr->value = val;      // key MILI -> value update
                    return;                 // ★ TURANT return: warna END pe DUPLICATE node + count++
                }                           // (chain ke ANDAR update pe phat-ta; test-pass != code-sahi)
                else {
                    if (curr->next == nullptr) {   // next null = chain ka END: yahin jodo
                        curr->next = node;  //   (agle round naya node match hoke return)
                        count++;
                    }
                }
                curr = curr->next;
            }
        }
    }

    int get(string key) {
        int index = hash<string>{}(key) % cap;
        Entry *curr = buckets[index];
        while (curr != NULL) {
            if (curr->key == key)
                return curr->value;
            curr = curr->next;
        }
        return -1;                          // poori chain dekh li, key nahi mili
    }

    void remove(string key) {
        int index = hash<string>{}(key) % cap;
        Entry *curr = buckets[index];
        Entry *prev = NULL;                 // prev=NULL: head ke peeche koi node nahi
        while (curr != NULL) {
            if (curr->key == key) {
                if (prev != NULL)
                    prev->next = curr->next;        // BEECH: [A]->[B]->[C], B hata -> A->next = C
                else
                    buckets[index] = curr->next;    // ★ prev NULL = HEAD hi hata: bucket ka head badlo
                count--;
            }
            prev = curr;                    // prev = prev->next NAHI: prev NULL -> crash
            curr = curr->next;
        }
    }

    int size() {
        return count;
    }
};
```

**Milte-julte (mann ho to):** LC-706 Design HashMap



████████████████████████████████

### ▸ DESIGN HASHSET (LLD)

**SAWAAL** Built-in set use kiye bina apna HashSet banao (sirf string key). add(key): dohrav nahi daalna. contains(key): hai to true, warna false. remove(key): hatao.

- **e.g.** `add("apple") add("banana") add("apple") · contains("apple") -> true · size() -> 2 · remove("apple") -> contains false`
- **kyun:** doosra "apple" pehle se tha, kuch nahi juda -> 2 key · remove ke baad apple gayab
- **aur e.g.** `add("a") add("b") remove("a") · contains("a") -> false · contains("b") -> true · size() -> 1`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar HASHMAP ka bhai.
- HashMap me har node me key aur value dono the. Set me value ka kya karoge, aur dohri key aaye to put jaisa update karoge ya kuch aur?
- copy pe add("apple") add("apple") chala: chain me kitne node bane, size kitna?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye calls ek-ek karke chala: `add("apple")  add("banana")  add("apple")  contains("apple")  size()  remove("apple")  contains("apple")`
>
> **1. Pehle sawaal dekh, kya maang raha hai:** apna set: sirf key, value nahi. add = key daalo, par dohri nahi. contains = hai to true. remove = hatao. size = kitni key.
> e.g. `add("a") add("a")`: a ek hi baar -> size 1.
>
> **2. Upar HASHMAP wala hi dhaancha: buckets ka array, har khaane me chain, khaana = hash(key) % cap.** Maan lo "apple" aur "banana" ek hi khaane me, taaki chain dikhe. sz = 0. Har call pe:
> - key ka khaana nikaal
> - add: chain pe chala; key mili -> kya karna, step 3; chain khatam -> aakhir me naya node, sz +1
> - contains: chain pe chala, mili to true, warna false
> - remove: chain pe chala (curr aur prev); mili -> peeche wale ko aage wale se jodo, sz -1
>
> Har call ki ek line bhar:
>
> ```
> call | chain (head se) | key mili? | sz | lautaya
> -----+-----------------+-----------+----+--------
>      |                 |           |    |
>      |                 |           |    |
> ```
>
> **3.** Doosre add("apple") pe ruk: apple chain me mil gayi. Ab kya karoge? Chain pe aage chalte rahe to aakhir me kya jud jaata, sz kitna?
>
> **4.** Isi chain pe remove("banana") hota: curr apple pe key nahi mili, prev ko aage kaise khiskaoge? `prev = prev->next` likha to prev abhi kya hai, uska next?
>
> **5.** Aakhri contains("apple") aur sz likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* remove me `prev = prev->next` (prev NULL, crash)

**CODE**
```cpp
struct Entry {                              // HashMap ka EXACT code, bas VALUE nahi: | key | next |
    string key;
    Entry *next;
    Entry(string k) : key(k), next(nullptr) {}
};

class MyHashSet {
    int sz;
    int cap;
    vector<Entry *> buckets;

public:
    MyHashSet() {
        sz = 0;
        cap = 16;
        buckets.resize(cap);
    }

    void add(string key) {                  // HashMap ke put() jaisa
        int index = hash<string>{}(key) % cap;
        Entry *node = new Entry(key);
        if (buckets[index] == nullptr) {    // bucket khaali -> node laga + sz++
            buckets[index] = node;
            sz++;
        }
        else {
            Entry *curr = buckets[index];
            while (curr != nullptr) {
                if (curr->key == key)
                    return;                 // ★ mili -> kuch nahi (duplicate skip)
                else {
                    if (curr->next == nullptr) {
                        curr->next = node;  // na-mili -> chain END me append + sz++ (HashMap jaisa)
                        sz++;
                    }
                }
                curr = curr->next;
            }
        }
    }

    bool contains(string key) {             // get() jaisa, value ki jagah true / false
        int index = hash<string>{}(key) % cap;
        Entry *curr = buckets[index];
        while (curr != nullptr) {
            if (curr->key == key)
                return true;
            curr = curr->next;
        }
        return false;
    }

    void remove(string key) {               // HashMap ka remove HUBAHU
        int index = hash<string>{}(key) % cap;
        Entry *curr = buckets[index];
        Entry *prev = NULL;
        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr)
                    buckets[index] = curr->next;    // HEAD hata -> bucket ko curr->next se jodo
                else
                    prev->next = curr->next;        // beech: prev->next = curr->next
                sz--;
                return;
            }
            prev = curr;                    // ★ prev = prev->next NAHI: NULL->next CRASH
            curr = curr->next;
        }
        return;
    }

    int size() {
        return sz;
    }
};
```

**Milte-julte (mann ho to):** LC-705 Design HashSet



████████████████████████████████

### ▸ LRU CACHE (LC-146)

**SAWAAL** Ek fixed capacity wala cache banao. get(key): value lautao, na ho to -1. put(key, val): daalo ya badlo. Dono O(1) me. Cache bhar jaaye to wo key hatao jo sabse lambe samay se use nahi hui (least recently used).

- **e.g.** `cap=2: put(1,1) put(2,2) get(1) -> 1 · put(3,3) · get(2) -> -1 · put(4,4) · get(1) -> -1 · get(3) -> 3 · get(4) -> 4`
- **kyun:** get(1) se 1 taaza, put(3) pe 2 sabse purana -> hata · put(4) pe ab 1 purana -> hata, bache 3,4
- **aur e.g.** `cap=1: put(2,1) get(2) -> 1 · put(3,2) get(2) -> -1 · get(3) -> 2` · `cap=2: put(2,1) put(2,2) get(2) -> 2 · put(1,1) put(4,1) get(2) -> -1`

### VISUAL

```
VISUAL:                     Node = | key | val | prev | next |
   mp:{ 1->●, 3->● }
          │    │
          v    v
    [HEAD]<->|1|<->|3|<->[TAIL]
    (dummy)  MRU   LRU   (dummy)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** cap = 2. Ye calls ek-ek karke chala: `put(1,100)  put(2,200)  get(1)  put(3,300)  get(2)`
>
> **1. Pehle sawaal dekh, kya maang raha hai:** cache me sirf cap jitni key. Bhar gaya aur nayi key aayi to wo key hatao jise sabse LAMBE samay se haath nahi lagaya (**LRU** = least recently used). get bhi "haath lagana" hai. get aur put dono O(1).
> e.g. cap 2: put(1) put(2) get(1): ab sabse purana 2 hai (1 ko abhi chhua).
>
> **2. Do cheez: map (key -> list ka node, dhoondhna O(1)) + doubly list (kram). List: `[HEAD] <-> [TAIL]`, dono nakli. Taaza HEAD ke paas, purana TAIL ke paas.** Har call pe:
> - get: map me hai? -> node list se nikaal, HEAD ke turant baad laga (taaza), value lautao; nahi to -1
> - put, key pehle se: value badlo, node ko taaza karo
> - put, nayi key: bhara hai? -> TAIL ke paas wala (sabse purana) list se bhi hatao, map se bhi. Phir naya node HEAD ke baad, map me likh
>
> Har call ki ek line bhar:
>
> ```
> call | map me? | bhara? | kaun nikla | list (HEAD -> TAIL) | map keys | lautaya
> -----+---------+--------+------------+---------------------+----------+--------
>      |         |        |            |                     |          |
>      |         |        |            |                     |          |
> ```
>
> **3.** put(3,300) wali line pe ruk: TAIL ke paas kaun nikla? Use map se hatane ke liye `mp.erase(node->val)` diya: map se kya hata? Phir get(2) kya lautata, sahi kya?
>
> **4.** HEAD ke baad node lagate waqt pehle `head->next = node` likh diya. Ab node->next me kya daaloge? Jo node pehle HEAD ke baad tha, wo ab kaise milega? Kis cheez ko pehle pakad ke rakhna tha?
>
> **5.** Key hai ya nahi, ye `if (mp[5])` se jaancha (5 kabhi daala hi nahi): map me ab kya ban gaya, mp.size() kitna? "bhara?" wala hisaab sahi rahega?
>
> **6.** `put(1,100) put(2,200) put(1,10) put(3,300) get(1)` pe chala: put(1,10) me node ko sirf HEAD ke baad laga diya, purani jagah se nikaala nahi. Teer bana ke dekh: put(3,300) pe TAIL ke paas kaun mila, get(1) kya deta? Sahi 10.
>
> **7.** Constructor me `int cap = capacity;` likha: class wala cap kya reh gaya?
>
> **8.** Saare lautaye likh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* key check ke liye `mp[key]` (khaali entry ban jaati) · DLL rewire me seedha overwrite, `nxt` pehle nahi pakda (aage wala chhoota) · constructor me `int cap = capacity;` (naya local, shadowing) · put me key pehle se ho to sirf `addFront` (`removeNode` bhoola) · `mp.erase(lru->val)` (key se nahi)

**CODE**
```cpp
struct Node {                               // Node = | key | val | prev | next |
    int key, val;
    Node *prev, *next;
    Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {                            // get + put DONO O(1): hashmap (KAHAN) + DLL (ORDER)
    int cap;
    unordered_map<int, Node *> mp;          // key -> DLL node ka POINTER (find O(1))
    Node *head, *tail;                      // dummy [HEAD] <-> MRU .. LRU <-> [TAIL] dummy (edge clean)

public:
    LRUCache(int capacity) {
        cap = capacity;
        head = new Node(-1, -1);            // TRAP: yahan "Node *head =" likha = shadowing (naya local)
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
    }

    void removeNode(Node *node) {           // beech se nikal, O(1)
        node->next->prev = node->prev;
        node->prev->next = node->next;
    }

    void addFront(Node *node) {
        Node *nxt = head->next;             // ★ nxt PEHLE pakdo: head->next overwrite se pehle (TRAP)
        head->next = node;
        node->prev = head;

        node->next = nxt;
        nxt->prev = node;                   // node ab head ke turant baad = sabse naya (MRU)
    }

    int get(int key) {
        if (mp.count(key) > 0) {            // count se: mp[key] chup-chaap entry bana deta
            Node *node = mp[key];
            removeNode(node);
            addFront(node);                 // access = recent -> front pe
            return node->val;
        }
        return -1;
    }

    void put(int key, int value) {
        if (mp.count(key) > 0) {
            Node *node = mp[key];
            node->val = value;
            removeNode(node);               // ★ DONO, get() jaisa. sirf addFront = node purani
            addFront(node);                 //   jagah bhi juda -> wahi evict (put1 put2
        }                                   //   put(1,10) put3 -> get(1) = -1, sahi 10)
        else {
            if (mp.size() == cap) {         // ★ FULL: pehle evict, phir naya (check add se PEHLE)
                Node *toBeRemoved = tail->prev;     // tail->prev = sabse purana (tail khud dummy)
                removeNode(toBeRemoved);
                mp.erase(toBeRemoved->key); // ★ KEY se (->val NAHI: wo key hi nahi,
            }                               //   kuch nahi hatta; test me key != val, 1,100)
            Node *newNode = new Node(key, value);
            addFront(newNode);
            mp[key] = newNode;
        }
    }
};
```

**Milte-julte (mann ho to):** LC-460 LFU Cache


