# PATTERN 9: DESIGN

"Class banao" wale sawaal: built-in ke bina apna data structure, har kaam O(1) me.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| HashMap banao, built-in ke bina | dabbon ki line, har dabbe me chain | Design HashMap |
| HashSet banao, built-in ke bina | wahi HashMap, bas value nahi | Design HashSet |
| get / put O(1), bhar jaaye to sabse purana nikaalo | map (KAHAN) + doubly linked list (KRAM) | LRU Cache |

**Yahan nahi:** Min Stack aur Queue using Stacks bhi "class banao" hain, par wo 06 STACK me hain.

---

## 1. DESIGN HASHMAP ([LC-706](https://leetcode.com/problems/design-hashmap/))

> $\color{orange}{\textbf{MAANGTA}}$ · **BANANA:** put (key ho to value badlo, warna jodo), get (value, na mile to -1), remove, size · **SHART:** string key, int value, built-in map mana

```
Input:  put("a",1)  put("b",2)  put("a",5)  get("a")  size()  remove("b")  get("b")
Output: get("a") -> 5,  size() -> 2,  get("b") -> -1
```

**Pehchaan:** dabbon (buckets) ki ek line. Key ka hash `% cap` = kaunsa dabba.
Do key ek hi dabbe me aa jaayein to us dabbe me CHAIN (linked list) ban jaati hai.

```
buckets[0]  ->  NULL
buckets[1]  ->  | apple | 5 |  ->  NULL
buckets[2]  ->  | cat | 9 |  ->  | dog | 4 |  ->  NULL        do key ek hi dabbe me = chain
```

**TEMPLATE** (yahi aage HashSet me copy hoga)

```diff
  struct Entry { string key; int value; Entry *next; };       ek node = | key | value | next |

  int sz;                                      kitni key hain
  int cap;                                     kitne dabbe, 16
  vector<Entry *> buckets;                     buckets[i] = us dabbe ki chain ka PEHLA node, ya nullptr

  MyHashMap():
      sz = 0,  cap = 16
      buckets.resize(cap);                     resize nahi kiya to buckets[index] pe phatega

  put(key, val):
      int index = hash<string>{}(key) % cap;   hash bada number hai. % cap se 0 .. cap - 1 ke dabbe me aata
      Entry *node = new Entry(key, val);
      if (buckets[index] == nullptr)           dabba khaali: naya node hi pehla
          buckets[index] = node;
          sz++;
      else
          Entry *head = buckets[index];
          while (head != NULL)                 head->next != NULL nahi: AAKHRI node ki key bhi dekhni hai
              if (head->key == key)
                  head->value = val;           key pehle se hai: naya nahi jodna, sirf value badlo
-                 return;
              else
                  if (head->next == nullptr)   chain ka ant: yahin jodo
                      head->next = node;
                      sz++;
              head = head->next;
```

**Ye laal kyun:** `return` na ho to loop aage chalta rehta hai, aur wahi key chain ke ant me dobara jud jaati hai.

```
put("a",1)  put("b",2)  put("a",5)        (maan lo a aur b ek hi dabbe me)

return ke saath :  a(5) -> b(2)                  sz 2
return ke bina  :  a(5) -> b(2) -> a(5)          sz 3
```

```
  get(key):
      int index = hash<string>{}(key) % cap;
      Entry *head = buckets[index];
      while (head != NULL)
          if (head->key == key) return head->value;
          head = head->next;
      return -1;                               poori chain dekh li, key nahi mili

  remove(key):
      int index = hash<string>{}(key) % cap;
      Entry *head = buckets[index];
      Entry *prev = NULL;                      pehle node ke peeche koi nahi
      while (head != NULL)
          if (head->key == key)
              if (prev != NULL) prev->next = head->next;        beech wala hata
              else              buckets[index] = head->next;    PEHLA hi hata: dabbe ka pehla badlo
              sz--;
          prev = head;                         prev = prev->next NAHI: prev shuru me NULL hai, crash
          head = head->next;
```

**remove me do raaste kyun**

```
PEHLA hatana (prev NULL):                    BEECH wala hatana (prev hai):
   buckets[i] -> [A] -> [B] -> NULL             [A] -> [B] -> [C] -> NULL      B hatana hai
                 head                           prev   head
   buckets[i] = head->next                      prev->next = head->next
   buckets[i] -> [B] -> NULL                    [A] -> [C] -> NULL
```

[CODE](../09_DESIGN/01_hashmap.cpp)

---

## 2. DESIGN HASHSET ([LC-705](https://leetcode.com/problems/design-hashset/))

> $\color{orange}{\textbf{MAANGTA}}$ · **BANANA:** add (dohri nahi daalni), contains (true / false), remove, size · **SHART:** sirf string key, value nahi, built-in set mana

```
Input:  add("apple")  add("banana")  add("apple")  contains("apple")  size()
        remove("apple")  contains("apple")
Output: contains -> true,  size() -> 2,  contains -> false
```

**Pehchaan:** HashMap hi hai, bas value nahi. Dabbe wahi, chain wahi, ungli wahi.

**Upar HASHMAP copy kar, bas:**

```
struct Entry { string key; Entry *next; };   value hata do. Node = | key | next |

add(key):                                    put jaisa
    if (head->key == key)
        return;                              HashMap me yahan value badalte the. Yahan bas dohri mat daalo

contains(key):                               get jaisa
    if (head->key == key) return true;       HashMap me value lautate the
    ...
    return false;                            HashMap me -1 tha

remove(key):                                 HashMap wala hi
```

File me chain pe chalne wali ungli ka naam yahan `curr` hai (HashMap me `head` tha), aur remove me key milte hi `return;` hai. Kaam wahi.

[CODE](../09_DESIGN/02_hashset.cpp)

---

## 3. LRU CACHE ([LC-146](https://leetcode.com/problems/lru-cache/))

> $\color{orange}{\textbf{MAANGTA}}$ · **BANANA:** fixed capacity ka cache: get(key) (value, na ho to -1), put(key, val) (daalo ya badlo) · **SHART:** dono O(1)

Bhar jaaye to wo key hatao jise sabse lambe samay se chhua nahi (get bhi chhoona hai).

```
Input:  cap = 2:  put(1,1)  put(2,2)  get(1)  put(3,3)  get(2)  put(4,4)  get(1)  get(3)  get(4)
Output: get(1) -> 1,  get(2) -> -1,  get(1) -> -1,  get(3) -> 3,  get(4) -> 4
```

**Pehchaan:** har call pe do sawaal, aur ek DS dono ka jawab nahi deta.
- Key KAHAN hai, turant: **map**.
- Sabse taaza kaun, sabse purana kaun: **doubly linked list**, kram ke liye.

```
mp :   1 -> node        3 -> node
              |               |
head  <->  | 1 |   <->   | 3 |  <->  tail
(dummy)    sabse taaza   sabse purana   (dummy)
```

**TEMPLATE** (yahan template = poora code hi hai, method-method)

```diff
  struct Node { int key, val; Node *prev; Node *next; };      key bhi node me: map se KEY se hi hatana hota hai

  int cap;
  unordered_map<int, Node *> mp;               key -> uska NODE, value nahi: node mila to beech se seedha nikal jaata
  Node *head;  Node *tail;                     dono dummy. head ke baad sabse taaza, tail se pehle sabse purana

  LRUCache(capacity):
      cap = capacity;                          "int cap = capacity" nahi: wo naya local banta, class wala khaali
      head = new Node(-1, -1);
      tail = new Node(-1, -1);
      head->next = tail;                       dummy isliye: khaali list me bhi nullptr ki jaanch nahi karni padti
      tail->prev = head;

  removeNode(node):                            beech se nikaalo. Peeche wala chahiye, isliye list DOUBLY hai
      node->prev->next = node->next;
      node->next->prev = node->prev;

  addFront(node):                              head ke theek baad = sabse taaza
      Node *nxt = head->next;                  pehle pakdo. Seedha head->next = node likha to aage ki list gum
      head->next = node;
      node->prev = head;
      node->next = nxt;
      nxt->prev = node;

  get(key):
      if (mp.count(key) == 0) return -1;       mp[key] se mat poochho: key na ho to khaali entry ban jaati
      Node *node = mp[key];
      removeNode(node);                        chhua = taaza: purani jagah se nikaalo, aage lagao
      addFront(node);
      return node->val;

  put(key, value):
      if (mp.count(key) > 0)                   purani key
          Node *node = mp[key];
          node->val = value;
          removeNode(node);                    get jaisa DONO. Sirf addFront kiya to purani jagah bhi juda rehta
          addFront(node);
          return;
      else
          if (mp.size() == cap)                bhara hai: PEHLE purana nikaalo, phir naya daalo
              Node *toBeRemoved = tail->prev;  sabse purana. tail khud dummy hai
              removeNode(toBeRemoved);
-             mp.erase(toBeRemoved->key);
          Node *newNode = new Node(key, value);
          addFront(newNode);
          mp[key] = newNode;
```

**Ye laal kyun:** map KEY se dhoondhta hai. Node ki `val` de di to map se kuch nahi hat-ta. Node me key isiliye rakhi hai.

```
cap = 2:  put(1,100)  put(2,200)  get(1)  put(3,300)  get(2)           sahi -1

erase(toBeRemoved->key) :  mp.erase(2).     map me 1 aur 3 bache.                        get(2) = -1
erase(toBeRemoved->val) :  mp.erase(200).   200 naam ki key hai hi nahi, 2 padi rahi.        get(2) = 200
```

**Kram kaise chalta hai**

```
cap = 2                 list (left = taaza, right = purana)
put(1,100)              1
put(2,200)              2 1
get(1) = 100            1 2          1 ko chhua: beech se nikal ke aage
put(3,300)              3 1          bhara tha, right wala 2 nikla
get(2) = -1
```

**Purani key ke `put` me `removeNode` kyun**

```
cap = 2:  put(1,1)  put(2,2)  put(1,10)  put(3,3)  get(1)              sahi 10

removeNode + addFront :  put(1,10) ke baad sabse purana 2.   put(3,3) pe 2 nikla.   get(1) = 10
sirf addFront         :  put(1,10) ke baad bhi tail->prev 1 hi raha.   put(3,3) pe 1 nikal gaya.   get(1) = -1
```

**List doubly kyun:** sabse purana `tail->prev` se seedha milta hai, aur beech se nikaalne ke liye node ko apna peeche wala pata hona chahiye.
Singly me peeche wala dhoondhne ko poori list ghoomni padti.

[CODE](../09_DESIGN/03_lru_cache.cpp)
