## PATTERN 9 — DESIGN (data-structure)


> [!IMPORTANT]
> **BROAD IDEA:** data-structure ko khud banao (built-in ke bina) -> array + pointers/nodes se.
>
> **KAB:** "class banao": HashMap / HashSet built-in ke bina · LRU cache · get / put O(1)

> [!IMPORTANT]
> **★ DHYAAN:** HashMap: array of buckets, har bucket ek list · index = hash(key) % size · same key aaye to update



<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: BUCKETS + CHAIN  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Design HashMap -> Design HashSet.**
> (array of buckets, har bucket ek chain; index = hash % cap)
> Saancha (tera hi code):
> ```
> hashmap   int index = hash<string>{}(key) % cap;
>           while (curr != NULL) { if (curr->key == key) { curr->value = val; return; } ... }
> hashset   if (curr->key == key) return;   <- upar wala put(), bas value nahi
> remove    if (prev != NULL) prev->next = curr->next; else buckets[index] = curr->next;
>           (dono me same)
> ```
> Pehla poora samajh; agle me bas dekh "kya badla".


████████████████████████████████

### ▸ DESIGN HASHMAP (LLD)

**SAWAAL** Built-in map use kiye bina apna HashMap banao (string key, int value). put(key, val): key pehle se ho to value badlo, warna naya jodo. get(key): value lautao, na mile to -1. remove(key): key hatao.

- **e.g.** `put("a",1) put("b",2) put("a",5) get("a") -> 5 · size() -> 2 · remove("b") get("b") -> -1`
- **kyun:** "a" dobara aaya to naya node nahi, value 5 ho gayi -> keys sirf a,b = 2 · b hata to -1
- **aur e.g.** `put("x",1) get("y") -> -1 · put("x",2) get("x") -> 2 · size() -> 1`

<details><summary>VISUAL (dry run ke baad khol)</summary>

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

</details>

<details><summary>REMOVE head vs beech (dry run ke baad khol)</summary>

```
REMOVE head (prev==null):            REMOVE beech (prev exist):
   buckets[i]->[A]->[B]->NULL           [A]->[B]->[C]->NULL   (remove B)
               ^curr                          ^prev ^curr
   buckets[i] = curr->next              prev->next = curr->next
   => buckets[i]->[B]->NULL             => [A]->[C]->NULL
(redo ke liye poora code: file 08_DSA/09_DESIGN/01_hashmap.cpp)
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** Ye calls ek-ek karke chala:
>
> ```
> put("a",1)  put("b",2)  put("a",5)  get("a")  size()  remove("b")  get("b")
> ```
>
> **Sawaal:** apna map: put = key nayi to jodo, purani to sirf VALUE badlo (dohri key nahi). get = value, na ho to -1. remove = key hatao. size = kitni key.
> Jawab: get("a") = 5, size = 2, aakhri get("b") = -1.
>
> **Chal, saath chalte hain.** 16 bucket ka array, har bucket me ek chain (linked list), bucket = hash(key) % 16. Maan lo "a" aur "b" dono ek hi bucket me gaye, taaki chain dikhe:
>
> **put("a",1):** bucket khaali. a hi chain ka head. count 1.
>
> **put("b",2):** chain pe ungli: a pe key nahi mili, aage NULL. b aakhir me juda: a -> b. count 2.
>
> **put("a",5):** ungli pehle hi node pe: a mil gaya, value 5. Ab ungli aage chalti rehti to b ke baad NULL pe kya ho jaata, count kitna hota?
>
> **get("a"), size():** 5, 2.
>
> **remove("b"):** ungli (curr) a pe, uske peeche koi nahi. a pe key nahi mili, curr b pe aaya. b hatane ke liye a ko b ke aage wale se jodna hai: a kahan se milega?
>
> **Dekha?** Har call pe ek hi kaam: key ka bucket nikaal, chain pe ungli chala, key mili ya chain khatam.
> put me key milte hi kya karoge? remove me peeche wala node (prev) curr ke saath-saath kaise khiskega, jab shuru me peeche koi hai hi nahi (`prev = prev->next` likha to)?
> Aur pehle hi node pe key mil jaati (peeche koi nahi) to kisko badalna padega?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> put me key MILI, update kiya par `return` nahi (end pe duplicate node) · remove me `prev = prev->next` (NULL->next crash)
>
> Head pe jodne ka tareeka bhi nikala tha: `node->next = buckets[index]; buckets[index] = node;` ("main ulta soch raha tha, ab ye head bana"). Sheet ka code end pe jodta hai, dono chalte.
>
> </details>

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
> **Arpan bhai, copy nikaal.** Ye calls ek-ek karke chala:
>
> ```
> add("apple")  add("banana")  add("apple")  contains("apple")  size()  remove("apple")  contains("apple")
> ```
>
> **Sawaal:** apna set: sirf key, value nahi. add = key daalo, par dohri nahi. contains = hai to true. remove = hatao. size = kitni key.
> Jawab: contains("apple") = true, size = 2, remove ke baad contains("apple") = false.
>
> **Chal, saath chalte hain.** Upar HASHMAP wala hi dhaancha: bucket ka array, har bucket me chain. Maan lo "apple" aur "banana" ek hi bucket me:
>
> **add("apple"):** bucket khaali. apple head. sz 1.
>
> **add("banana"):** apple pe key nahi mili, aage NULL. banana aakhir me juda: apple -> banana. sz 2.
>
> **add("apple"):** pehle hi node pe apple mil gaya. Set me dohri nahi chahiye, aur badalne ko value bhi nahi. Ab kya karoge?
>
> **contains("apple"), size():** true, 2.
>
> **remove("apple"):** apple head hai, peeche koi nahi. Ise hataya to bucket ka head kaun banega?
>
> **Dekha?** HashMap wala hi chakkar: bucket, chain, ungli. Bas add me key mil jaaye to kya karna, ye naya.
> remove me prev curr ke peeche-peeche kaise chalega? banana hatana hota to curr ko apple pe key nahi milti, aur prev abhi NULL hai: `prev = prev->next` likha to?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> remove me `prev = prev->next` (prev NULL, crash)
>
> </details>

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



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: BUCKETS + CHAIN  ────────────</b></p>

<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): LRU (hashmap = KAHAN + doubly linked list = ORDER) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: map (kahan) + doubly linked list (kram).**
> Saancha (tera hi code):
> ```
> dhaancha   unordered_map<int, Node *> mp;   dummy head <-> ... <-> dummy tail
> remove     node->next->prev = node->prev;   node->prev->next = node->next;
> addFront   Node *nxt = head->next;   head->next = node;   node->prev = head;   node->next = nxt;   nxt->prev = node;
> get / put  mila -> removeNode + addFront.   bhara -> toBeRemoved = tail->prev;   mp.erase(toBeRemoved->key);
> ```


████████████████████████████████

### ▸ LRU CACHE (LC-146)

**SAWAAL** Ek fixed capacity wala cache banao. get(key): value lautao, na ho to -1. put(key, val): daalo ya badlo. Dono O(1) me. Cache bhar jaaye to wo key hatao jo sabse lambe samay se use nahi hui (least recently used).

- **e.g.** `cap=2: put(1,1) put(2,2) get(1) -> 1 · put(3,3) · get(2) -> -1 · put(4,4) · get(1) -> -1 · get(3) -> 3 · get(4) -> 4`
- **kyun:** get(1) se 1 taaza, put(3) pe 2 sabse purana -> hata · put(4) pe ab 1 purana -> hata, bache 3,4
- **aur e.g.** `cap=1: put(2,1) get(2) -> 1 · put(3,2) get(2) -> -1 · get(3) -> 2` · `cap=2: put(2,1) put(2,2) get(2) -> 2 · put(1,1) put(4,1) get(2) -> -1`

<details><summary>VISUAL (dry run ke baad khol)</summary>

```
VISUAL:                     Node = | key | val | prev | next |
   mp:{ 1->●, 3->● }
          │    │
          v    v
    [HEAD]<->|1|<->|3|<->[TAIL]
    (dummy)  MRU   LRU   (dummy)
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, copy nikaal.** cap = 2. Ye calls ek-ek karke chala:
>
> ```
> put(1,100)  put(2,200)  get(1)  put(3,300)  get(2)
> ```
>
> **Sawaal:** cache me sirf cap jitni key. Bhar gaya aur nayi key aayi to wo key hatao jise sabse LAMBE samay se haath nahi lagaya (**LRU** = least recently used). get bhi "haath lagana" hai. get aur put dono O(1).
> Jawab: get(1) = 100, get(2) = -1 (put(3) pe 2 nikal gaya).
>
> **Chal, saath chalte hain.** Har call ke baad kram likh: taaza left, purana right:
>
> **put(1,100):** kram [1].
>
> **put(2,200):** kram [2, 1]. 1 ab purana.
>
> **get(1):** 100 lautaya. 1 ko chhua, to 1 beech se utha ke left: kram [1, 2].
>
> **put(3,300):** bhar gaya (2 key). Sabse purana right wala 2 nikla. Kram [3, 1].
>
> **get(2):** -1.
> get(1) pe 1 ko beech se nikaal ke left lagaya, put(3) pe right wala nikaala. Dono O(1) me kaise? Key se uski jagah turant kaise mile, aur beech se nikaal ke left kaise lage?
>
> **Dekha?** Har call pe do sawaal: key kahan hai (turant), aur kram me sabse taaza / sabse purana kaun. Ek DS dono nahi deta: kaunse do milke?
> Kram wali list me beech se nikaalne ke liye node ko apne aage AUR peeche wale dono pata hone chahiye: kaunsi list?
> Aur put(3) pe nikaalte waqt map se kya hataoge: key 2 ya value 200? Aur put(1,10) jaisi purani key aaye to node ko purani jagah se nikaaloge?
>
> **Ab code likh, neeche wale code se mila.**
>
> <details><summary>Pehle kahan fisla tha (dry run ke baad khol)</summary>
>
> key check ke liye `mp[key]` (khaali entry ban jaati) · DLL rewire me seedha overwrite, `nxt` pehle nahi pakda (aage wala chhoota) · constructor me `int cap = capacity;` (naya local, shadowing) · put me key pehle se ho to sirf `addFront` (`removeNode` bhoola) · `mp.erase(lru->val)` (key se nahi)
>
> </details>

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


