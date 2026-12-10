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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. cap jitne buckets ka khamba bana (sab khaali). key ka index: hash bahut bada number, cap dabbon me kaise laoge?
> 2. maan lo "a" aur "b" ek hi index pe. put("a",1): bucket khaali, node laga, count.
> 3. put("b",2): bucket bhara, chain pe ungli chala, har node ki key dekh. ungli kab tak chale, aakhri node ki key bhi dekhni hai? (curr != NULL aur curr->next != NULL dono chala ke dekh.) key na mili to naya node kahan jodoge, count?
> 4. put("a",5): chain pe chala, key mili: value badla. ab aage chalna hai? count?
> 5. get("b"): chain pe chala, mili to value, na mili to?
> 6. remove("a") aur remove("b") alag-alag: prev aur curr ki ungli, prev shuru me kahan? head hata to bucket ka head kaun, beech wala to kaun jude? har kadam pe prev, curr kaise khiskein? sheet ke VISUAL aur "REMOVE head vs beech" picture se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: put me key MILI, value update ki par return nahi
>   **Copy pe:** chain [a,1] -> [b,2] pe put("a",5): value badal ke ruko mat, loop chalne do: curr b pe gaya, b->next NULL -> kya juda? chain me kitne "a", count kitna? dekh.
> - Pehle likha tha: remove me advance `prev = prev->next`
>   **Copy pe:** remove("b") me prev = NULL se shuru, a pe key nahi mili, prev = prev->next likho: NULL ka next kya hai? ungli kahan honi thi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - put me key MILI, value update ki par return nahi  ->  **Sahi:** update + TURANT `return`  **Kyun:** loop aage chalta, chain ke end pe DUPLICATE node lag jaata aur size galat (test pass ho ke bhi code galat).
> - remove me advance `prev = prev->next`  ->  **Sahi:** `prev = curr; curr = curr->next`  **Kyun:** shuru me prev NULL hai, `NULL->next` crash.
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
                                                 //   e.g. hash(key) = 1234567 (maan lo), cap 16  (sahi jawab slot 7):
                                                 //     1234567 % 16 = 7 -> buckets[7]
                                                 //     % cap bhool gaye: buckets[1234567] -> 16 slot ke bahar (CRASH, GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 1. buckets ka khamba bana. add("apple"): index nikaal, bucket khaali to node, sz.
> 2. maan lo add("banana") usi index pe: chain pe ungli chala, har node ki key dekh. ungli kab tak chale, aakhri node ki key bhi dekhni hai? na mili to kahan jodo, sz?
> 3. add("apple") dobara: chain pe mili, ab kya?
> 4. contains: chain chala, true / false.
> 5. remove: prev, curr ki ungli; prev kahan se? head vs beech, kaise jodo, ungli kaise khiskao? dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: remove me advance `prev = prev->next`
>   **Copy pe:** "x", "y" ek index pe, chain [x] -> [y]. remove("y") pe prev = NULL, curr = x nahi mila; prev = prev->next likho. NULL ka next? prev ki ungli kahan honi chahiye thi? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - remove me advance `prev = prev->next`  ->  **Sahi:** `prev = curr; curr = curr->next`  **Kyun:** prev NULL se non-head remove pe `NULL->next` crash.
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> map: {  }                 (key -> node)
> 
> [HEAD] <-> [TAIL]         (dono nakli)
> ```
>
> 1. pehle copy pe ye bana (cap = 2): map ka dabba aur list, HEAD / TAIL dono nakli. taaza kis taraf rakhoge, purana kis taraf?
> 2. put(1,100): map me hai? kaise poochhoge bina nayi entry banaye? nahi, aur full bhi nahi: node bana, HEAD ke paas jod. links kis kram me badloge ki HEAD ke aage wala haath se na chhoote?
> 3. put(2,200): yahi. list likh.
> 4. get(1): map me mila: node purani jagah se nikaal, HEAD ke paas laga, value lautao.
> 5. put(3,300): map me nahi, full: kaun jaayega? list se nikaal, map se kis cheez se hatao, key ya val? ye naya jodne se pehle ya baad? phir naya jod.
> 6. get(2): kya aaya? put(1,10) jaisa update ho to node ke saath kaunse do kaam? apni list sheet ke VISUAL se milao. dekh.
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: key check ke liye `mp[key]`
>   **Copy pe:** get(5) pe mp[5] se check karo, phir mp.size() dekho: badha? cache me 5 kabhi daala tha? dekh.
> - Pehle likha tha: DLL rewire me seedha overwrite
>   **Copy pe:** HEAD <-> 1 <-> TAIL pe addFront(2): pehle head->next = 2 likh do. ab 1 tak kaise pahunchoge? dekh.
> - Pehle likha tha: constructor me member ka type dobara likha (`int cap = capacity;`)
>   **Copy pe:** paper pe nahi dikhega: constructor me "int cap = capacity;" likha to cap naam ke kitne dabbe bane, class wale me kya gaya? dekh.
> - Pehle likha tha: put me key pehle se ho to sirf `addFront`
>   **Copy pe:** put(1,100) put(2,200) put(1,10) pe sirf addFront karo: 1 purani jagah se kata? links kheench ke dekho, phir put(3,300) pe TAIL ke paas kaun hai, kaun gaya? dekh.
> - Pehle likha tha: `mp.erase(lru->val)`
>   **Copy pe:** put(1,100) put(2,200) put(3,300): 1 nikla. mp.erase(lru->val) = mp.erase(100): map se kya hata? phir get(1) kya deta? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - key check ke liye `mp[key]`  ->  **Sahi:** `mp.count(key)` / `mp.find(key)`  **Kyun:** `mp[key]` missing key pe chup-chaap nayi entry daal deta.
> - DLL rewire me seedha overwrite  ->  **Sahi:** overwrite se PEHLE `nxt` temp me pakdo  **Kyun:** link badalte hi aage wala node haath se chala jaata.
> - constructor me member ka type dobara likha (`int cap = capacity;`)  ->  **Sahi:** sirf `cap = capacity;`  **Kyun:** type likha to naya local ban jaata (shadowing), member khaali reh jaata.
> - put me key pehle se ho to sirf `addFront`  ->  **Sahi:** pehle `removeNode`, phir `addFront`  **Kyun:** node purani jagah pe bhi juda rehta, `tail->prev` use hi dekhta, abhi update hua wahi evict (cap=2: put1, put2, put(1,10), put3 -> get(1) = -1, sahi 10).
> - `mp.erase(lru->val)`  ->  **Sahi:** `mp.erase(toBeRemoved->key)`  **Kyun:** map me val naam ki key hi nahi, kuch nahi hatta; gaya hua key wapas milta, size badhta rehta. Test me key != val rakho (1,100), warna ye chhup jaata.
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
                                            //   e.g. [H]<->A<->[T], addFront(B)  (sahi jawab [H] B A [T]):
                                            //     nxt = head->next = A
                                            //     head->next = B, B->prev = H
                                            //     B->next = nxt (A), A->prev = B -> [H] B A [T]
                                            //     nxt na pakdo: head->next = B ke baad B->next = head->next = B khud -> B->B->B (GOL, GALAT)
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
                                                    //   e.g. cap 2: put(1) put(2) get(1) put(3)  (sahi: 2 nikle):
                                                    //     put(1), put(2) -> [H] 2 1 [T] (naya head ke paas)
                                                    //     get(1) -> 1 aage -> [H] 1 2 [T]
                                                    //     put(3): full -> tail->prev = 2 -> nikla -> [H] 3 1 [T] -> get(2) = -1
                                                    //     head->next se nikaalte: 1 nikalta, jo abhi use hua (GALAT)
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


