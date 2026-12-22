## PATTERN 9 — DESIGN (data-structure)

> [!CAUTION]
> ## Arpan bhai, ye DESIGN hai.
>
> **BROAD IDEA:** data-structure ko khud banao (built-in ke bina) -> array + pointers/nodes se.
>
> **Aasaan shabdon me:** HashMap = dabbon ki line, har dabbe me chain. LRU = map (kahan) + doubly linked list (order).
>
> **Yaad hai?** 30-Nov tune kaha tha: LRU achha sawaal hai, doubly linked list lagti hai.

**Is file ke upar:** KAB · HashMap ka dhaancha

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** "class banao": HashMap / HashSet built-in ke bina · LRU cache · get / put O(1)

<br>

---

<br>

> [!IMPORTANT]
> **★ DHYAAN:** HashMap: array of buckets, har bucket ek list · index = hash(key) % size · same key aaye to update



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: BUCKETS + CHAIN  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Design HashMap (LC-706) -> Design HashSet (LC-705).**
>
> Dhaancha (tera hi code): dabbon (buckets) ka array, har dabbe me ek CHAIN (linked list).
> ```
> vector<Entry *> buckets;                           (cap = 16 dabbe, constructor me resize: sab NULL)
> int index = hash<string>{}(key) % cap;             (key kis dabbe me)
> Entry *curr = buckets[index];                      (us dabbe ki chain pe chalo)
> ```
>
> Ab har kaam:
> ```
> Design HashMap (LC-706)
>     put:     dabba khaali  ->  buckets[index] = node;   count++;
>              warna chain pe chalo:
>                  key mili      ->  curr->value = val;   return;    (turant, JAAL 1)
>                  aakhri node   ->  curr->next = node;   count++;   (naya peeche jodo)
>
>     get:     chain pe chalo, key mili  ->  return curr->value;   warna -1
>
>     remove:  chain pe chalo, prev saath rakho (shuru me prev = NULL), key mili to:
>                  if (prev != NULL)
>                      prev->next = curr->next;      (beech wala hatao)
>                  else
>                      buckets[index] = curr->next;  (chain ka PEHLA hatao)
>                  count--;
>              har kadam ke ant me:
>                  prev = curr;                      (JAAL 2)
>                  curr = curr->next;
>
>
> Design HashSet (LC-705)                            <- upar wala HashMap, bas VALUE nahi (count ka naam sz)
>     add:       key mili  ->  badalne ko value hi nahi, seedha return;
>     contains:  get jaisa, bas true / false
>     remove:    bilkul same
> ```
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(HashMap ka put, LC-706 + HashSet ka add, LC-705), JAAL 1:** key mil gayi, phir bhi loop chalta raha
>
> test case: put("a",1)  put("b",2)  put("a",5)   (maan lo dono ek hi dabbe me)
> ```
> a pe       key mili, value 5       par loop aage chalta raha
> b pe       key nahi, aage NULL     naya a peeche jud gaya
> chain      a -> b -> a             count 3   (GALAT)
> sahi       a -> b                  count 2
> ```
>
> - a pe value badalte hi `return;` hota, to loop b tak jaata?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, wahin khatam. Naya a judta hi nahi, count 2 hi rehta.
> - HashSet ke add me bhi key mili to seedha `return;`.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(HashMap LC-706 + HashSet LC-705 ka remove), JAAL 2:** `prev = prev->next` likha tha
>
> ```
> shuru me               curr = pehla node,  prev = NULL
> prev = prev->next      NULL ka next = CRASH
> ```
>
> - curr aage badhne se PEHLE kahan khada hai?
> - `prev = curr` likha to prev kahan aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pehle node pe.
> - Wahin, pehle node pe. Yahi to chahiye tha.
> - Isliye `prev = curr;` phir `curr = curr->next;`
>
> </details>
>
> **Copy pe likh:** dabba 3 me `a -> b -> c`. Pehle `a` hatao, phir `b`.
>
> - Dono baar kaunsi line chali?
> - `buckets[3]` kahan pe aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Dono baar `buckets[index] = curr->next;`. `a` hatne ke baad `b` hi chain ka PEHLA hai.
> - Pehle b pe, phir c pe.
>
> </details>

### ▸ DESIGN HASHMAP (LC-706)

**SAWAAL**

Built-in map use kiye bina apna HashMap banao (string key, int value).
put(key, val): key pehle se ho to value badlo, warna naya jodo.
get(key): value lautao, na mile to -1.
remove(key): key hatao.

**Example 1**
```
Input:  put("a",1)  put("b",2)  put("a",5)  get("a")  size()  remove("b")  get("b")
Output: get("a") -> 5,  size() -> 2,  get("b") -> -1
Kyun:   "a" dobara aaya to naya key nahi juda, bas uski value 1 se 5 ho gayi. Isliye get("a") = 5.
        keys sirf do hain: a aur b. Isliye size 2.
        remove("b") ke baad b hai hi nahi, isliye get("b") = -1.
```

**Example 2**
```
Input:  put("x",1)  get("y")  put("x",2)  get("x")  size()
Output: get("y") -> -1,  get("x") -> 2,  size() -> 1
Kyun:   "y" kabhi daala hi nahi, isliye -1.
        "x" dobara aaya to value 1 se 2 badli, naya key nahi. Key sirf ek (x), size 1.
```

**Dabbon ki tasveer:**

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (calls ek-ek karke chala)
>
> ```
> put("a",1)  put("b",2)  put("a",5)  get("a")  size()  remove("b")  get("b")
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> get("a") = 5,   size = 2,   aakhri get("b") = -1
> ```
>
> **▸ CODE KI TARAH CHAL** (16 bucket, har bucket ek chain; maan lo "a", "b" ek hi bucket me)
>
> ```
> put("a",1)    bucket khaali               -> a head              chain: a        count 1
> put("b",2)    a pe key nahi, aage NULL    -> b aakhir me juda    chain: a -> b   count 2
> put("a",5)    pehle hi node pe a mila     -> value 5             ungli aage chalti rahi to?
> remove("b")   curr a pe (peeche koi nahi), phir curr b pe        -> a kahan se milega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. put me key milte hi kya karoge? Ungli aage chalti rehti to b ke baad NULL pe kya ho jaata, count kitna hota?
> 2. remove me peeche wala node (prev) curr ke saath-saath kaise khiskega, jab shuru me peeche koi hai hi nahi (`prev = prev->next` likha to)? Aur pehle hi node pe key mil jaati to kisko badalna padega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har call ek hi kaam:** bucket = `hash<string>{}(key) % cap`, chain pe ungli chala, key mili ya chain khatam.
> - **put me key MILI:** value badlo aur TURANT `return`, warna end pe dohri node + `count++`.
> - **remove:** `prev = curr` (`prev = prev->next` NAHI, prev NULL pe crash). prev NULL = head hi hata -> `buckets[index] = curr->next`, warna `prev->next = curr->next`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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



<br>

<p align="center">████████████████</p>

<br>

### ▸ DESIGN HASHSET (LC-705)

**SAWAAL**

Built-in set use kiye bina apna HashSet banao (sirf string key).
add(key): dohrav nahi daalna.
contains(key): hai to true, warna false.
remove(key): hatao.

**Example 1**
```
Input:  add("apple")  add("banana")  add("apple")  contains("apple")  size()  remove("apple")  contains("apple")
Output: contains("apple") -> true,  size() -> 2,  contains("apple") -> false
Kyun:   doosra "apple" aaya to wo pehle se tha, kuch nahi juda. Set me sirf apple, banana: size 2.
        remove("apple") ke baad apple gayab, isliye aakhri contains = false.
```

**Example 2**
```
Input:  add("a")  add("b")  remove("a")  contains("a")  contains("b")  size()
Output: contains("a") -> false,  contains("b") -> true,  size() -> 1
Kyun:   a daala phir hata diya, isliye false. b abhi bhi hai, isliye true.
        set me bacha sirf b, size 1.
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar HASHMAP ka bhai.
- HashMap me har node me key aur value dono the. Set me value ka kya karoge, aur dohri key aaye to put jaisa update karoge ya kuch aur?
- copy pe add("apple") add("apple") chala: chain me kitne node bane, size kitna?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (calls ek-ek karke chala)
>
> ```
> add("apple")  add("banana")  add("apple")  contains("apple")  size()  remove("apple")  contains("apple")
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> contains("apple") = true,   size = 2,   remove ke baad contains("apple") = false
> ```
>
> **▸ CODE KI TARAH CHAL** (upar HASHMAP wala dhaancha; maan lo apple, banana ek hi bucket me)
>
> ```
> add("apple")      bucket khaali                   -> apple head          sz 1
> add("banana")     apple pe key nahi, aage NULL    -> apple -> banana     sz 2
> add("apple")      pehle hi node pe apple mila     -> dohri nahi, badalne ko value bhi nahi: ab?
> remove("apple")   apple head, peeche koi nahi     -> bucket ka head kaun banega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. HashMap wala hi chakkar: bucket, chain, ungli. Bas add me key mil jaaye to kya karoge?
> 2. remove me prev curr ke peeche-peeche kaise chalega? banana hatana hota to curr ko apple pe key nahi milti, aur prev abhi NULL hai: `prev = prev->next` likha to?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **HashMap ka hi code, bas value nahi:** node = `| key | next |`.
> - **add me key MILI:** seedha `return` (dohri skip), na mili to chain ke end me jodo + `sz++`.
> - **remove HUBAHU HashMap jaisa:** prev NULL = head hata -> `buckets[index] = curr->next`; aage badhne ko `prev = curr`.
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
>
> remove me `prev = prev->next` (prev NULL, crash)
>
> - 25-Oct REDO_1: add me chain pe chalte hue "key pehle se mili to return" khud nahi likh paaya, sheet dekhi. Bina iske duplicate jud jaata.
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
<br>
<br>


#### ── AKELA SAWAAL (koi parivaar nahi): LRU (hashmap = KAHAN + doubly linked list = ORDER) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: map (kahan) + doubly linked list (order).**
> Khaas lines:
> ```
> LRU Cache (LC-146)
> unordered_map<int, Node *> mp;                     (key -> node KAHAN hai)
> head <-> ... <-> tail                              (dono nakli; head ke paas = NAYA, tail ke paas = PURANA)
>
> constructor:        head->next = tail;   tail->prev = head;      (shuru me khaali, dono aapas me jude)
>
> removeNode(node):                                  (dono padosi aapas me jodo, do teer)
>     node->next->prev = node->prev;
>     node->prev->next = node->next;
>
> addFront(node):                                    (head aur uske agle ke BEECH, chaar teer)
>     Node *nxt = head->next;                        (PEHLE pakdo, warna gum)
>     head->next = node;
>     node->prev = head;
>     node->next = nxt;
>     nxt->prev = node;
>
> key hai?            mp.count(key) > 0              (mp[key] se mat poochho, khaali entry ban jaati)
> get:   nahi mila    ->  return -1;
>        mila         ->  removeNode(node);  addFront(node);  return node->val;
> put:   mila         ->  node->val = value;
>                         removeNode(node);  addFront(node);            (DONO, JAAL 1)
>        nahi mila    ->  bhara (mp.size() == cap) to PEHLE sabse purana hatao:
>                             Node *toBeRemoved = tail->prev;
>                             removeNode(toBeRemoved);
>                             mp.erase(toBeRemoved->key);               (KEY se, JAAL 2)
>                         phir  addFront(newNode);   mp[key] = newNode;
> ```
> **Copy pe likh:** head <-> 1 <-> 2 <-> tail. Ab 3 aaya, cap = 2.
>
> - Kaun gaya?
> - 3 kahan baitha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 gaya. Tail ke paas = sabse purana.
> - Head ke theek baad: head <-> 3 <-> 1 <-> tail
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(LRU, LC-146), JAAL 1:** purani key ka put aaya to sirf `addFront` kiya tha
>
> test case: cap = 2:  put(1,1)  put(2,2)  put(1,10)  put(3,3)  get(1)   (sahi 10)
> ```
> put(1,10)     sirf addFront(1) kiya
>               1 aage aa gaya, par tail->prev abhi bhi 1 hi hai
> put(3,3)      cache bhara, tail->prev nikaalo
>               1 hi nikal gaya
> get(1)        -1   (GALAT)
> ```
>
> - put(1,10) pe pehle `removeNode(1)` hota, to tail->prev kaun banta?
> - Phir put(3,3) pe kaun nikalta, aur get(1) kya deta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 banta, kyunki 1 aage chala gaya.
> - 2 nikalta, get(1) = 10. Sahi.
> - Isliye `removeNode(node); addFront(node);` DONO, get jaisa.
>
> </details>
>
> $\color{#FF4D4D}{\pmb{\mathbf{TU\ YAHAN\ FISLA\ THA}}}$ **(LRU, LC-146), JAAL 2:** erase me node ki `val` de di thi
>
> test case: cap = 2:  put(1,100)  put(2,200)  get(1)  put(3,300)  get(2)   (sahi -1)
> ```
> nikalne wala node     | key 2 | val 200 |
> mp.erase(200)         map me 200 naam ki key hai hi nahi
>                       2 wahin padi reh gayi
> get(2)                200   (GALAT)
> ```
>
> - Map kisse dhoondhta hai, key se ya val se?
> - `mp.erase(2)` hota to get(2) kya deta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Key se.
> - -1, sahi. Isliye node ki KEY do: `mp.erase(toBeRemoved->key);`
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: head <-> 1 <-> 2 <-> tail, ab put 3, cap = 2</b> (kaunsa teer kab juda)</summary>
>
> ```
> KADAM 1    cache bhara (size 2 = cap 2), sabse purana pakdo
>            toBeRemoved = tail->prev = 2
>               head <-> 1 <-> 2 <-> tail
>                              ^
>                         toBeRemoved
>
> KADAM 2    removeNode(2): do teer
>            node->next->prev = node->prev      tail ka prev ab 1
>            node->prev->next = node->next      1 ka next ab tail
>               head <-> 1 <-> tail
>            mp.erase(2)      KEY se
>
> KADAM 3    addFront(3): pehle nxt pakdo
>            nxt = head->next = 1
>               head <-> 1 <-> tail
>                        ^
>                       nxt
>
> KADAM 4    head aur 3 aapas me
>            head->next = node      head ka next ab 3
>            node->prev = head      3 ka prev ab head
>               head <-> 3     1 <-> tail
>                        ^     ^
>                       node  nxt
>            head ab 1 ko nahi jaanta. 1 gum nahi hua, kyunki nxt ne pakad rakha hai
>
> KADAM 5    3 aur 1 aapas me
>            node->next = nxt       3 ka next ab 1
>            nxt->prev = node       1 ka prev ab 3
>               head <-> 3 <-> 1 <-> tail
>                        ^     ^
>                       node  nxt
>            mp[3] = node
> ```
>
> </details>
>
> **Doubly kyun, singly kyun nahi (Arpan, 14-Dec):** sabse kam use hua = PEECHE wala, use mitana hai. Singly me peeche wale se pehle wala node chahiye, to har baari poora traverse karo, phir mitao. Doubly me seedha tail pakdo, `tail->prev` = peeche wala, khatam.

### ▸ LRU CACHE (LC-146)

**SAWAAL**

Ek fixed capacity wala cache banao.
get(key): value lautao, na ho to -1.
put(key, val): daalo ya badlo. Dono O(1) me.
Cache bhar jaaye to wo key hatao jo sabse lambe samay se use nahi hui (least recently used).

**Example 1**
```
Input:  cap = 2:  put(1,1)  put(2,2)  get(1)  put(3,3)  get(2)  put(4,4)  get(1)  get(3)  get(4)
Output: get(1) -> 1,  get(2) -> -1,  get(1) -> -1,  get(3) -> 3,  get(4) -> 4
Kyun:   get(1) ne 1 ko chhua, ab 1 taaza aur 2 sabse purana.
        put(3,3) pe cache bhara hai, to sabse purana 2 hata. Isliye get(2) = -1.
        put(4,4) pe ab 1 sabse purana (3 baad me aaya), to 1 hata. Isliye get(1) = -1.
        bache sirf 3 aur 4.
```

**Example 2**
```
Input:  cap = 1:  put(2,1)  get(2)  put(3,2)  get(2)  get(3)
Output: get(2) -> 1,  get(2) -> -1,  get(3) -> 2
Kyun:   jagah sirf ek. put(3,2) aate hi 2 ko jagah khaali karni padi.
        isliye doosra get(2) = -1, aur get(3) = 2.
```

**Example 3**
```
Input:  cap = 2:  put(2,1)  put(2,2)  get(2)  put(1,1)  put(4,1)  get(2)
Output: get(2) -> 2,  get(2) -> -1
Kyun:   put(2,2) me 2 pehle se tha, to sirf value 1 se 2 badli (naya key nahi). get(2) = 2.
        put(1,1) ke baad cache me 2 aur 1; 2 ko aakhri baar get(2) pe chhua, 1 uske baad aaya.
        put(4,1) pe bhara, sabse purana 2 hata. Isliye aakhri get(2) = -1.
```

**Map + list ki tasveer:**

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (cap = 2, calls ek-ek karke chala)
>
> ```
> put(1,100)  put(2,200)  get(1)  put(3,300)  get(2)
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> get(1) = 100,   get(2) = -1   (put(3) pe 2 nikal gaya)
> ```
>
> **▸ CODE KI TARAH CHAL** (har call ke baad order: taaza left, purana right)
>
> ```
> put(1,100)   order [1]
> put(2,200)   order [2, 1]       1 ab purana
> get(1)       100, 1 ko chhua   -> beech se utha ke left     order [1, 2]
> put(3,300)   bhar gaya         -> right wala 2 nikla        order [3, 1]     dono O(1) me kaise?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Har call pe do sawaal: key kahan hai (turant), aur order me sabse taaza / sabse purana kaun. Ek DS dono nahi deta: kaunse do milke? Beech se nikaalne ke liye node ko aage AUR peeche dono pata hone chahiye: kaunsi list?
> 2. put(3) pe nikaalte waqt map se kya hataoge: key 2 ya value 200? Aur put(1,10) jaisi purani key aaye to node ko purani jagah se nikaaloge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **LRU** = least recently used, jise sabse LAMBE samay se haath nahi lagaya. get bhi "haath lagana" hai.
> - **map + doubly linked list:** `unordered_map<int, Node *>` = key kahan (O(1)), DLL = order. Dummy head ke baad sabse taaza, dummy tail ke pehle sabse purana.
> - **chhua (get / purani key ka put):** `removeNode` + `addFront` DONO.
> - **bhara:** `tail->prev` nikaalo, `mp.erase(toBeRemoved->key)` (KEY se, val se nahi).
>
> </details>
>
> <details open><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{ARPAN\ BHAI,\ TU\ YAHAN\ FISLA\ THA}}}$ (khula: copy se pehle bhi padh)</summary>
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

> [!NOTE]
> **Asli duniya me LRU: Redis ye map + list NAHI chalata** (14-Dec, LinkedIn post + redis.io docs se jaancha)
>
> - Hamara LRU: har key pe 2 pointer + har GET pe list me aage khiskao. Crore keys pe ye mehenga.
> - Redis: har key ke saath bas "aakhri baar kab chhui" ka time. Memory (`maxmemory`) bhar gayi to **5 random key utha, jo sabse der se idle, use nikaal** (`maxmemory-samples 5`, badhao to asli LRU ke paas). Redis 3.0 se achhe ummeedwaron ka ek pool bhi rakhta.
> - Kabhi-kabhi sabse purani key nahi nikalti, par lagbhag hamesha koi purani hi nikalti. Docs: asli LRU zyada memory khaata, isliye andaza.
>
> **Interview me bolne laayak:** "DS (map + doubly linked list) aasaan hissa hai. Asli sawaal: kitna EXACT chahiye, aur har key pe uski keemat kya?"


