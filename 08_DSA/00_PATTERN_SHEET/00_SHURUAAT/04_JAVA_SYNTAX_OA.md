# OA SYNTAX (C++ + Java) — logic tera, ye sirf shabd

OA / system-write se pehle 5 minute ek nazar. Upar C++ ke OA tools, phir Java (har dabba = ek kaam, neeche chhota C++ yaad dilane ko).

---

## ★ C++ OA KE TOOLS — jo DSA nahi, par OA me aata (27-Oct Wise se; pehle 00_SHURU me tha)

```cpp
// STRING TODNA (log "s1 200 success", "name:score", CSV)
#include <sstream>
stringstream ss(line);  string a, b, c;
ss >> a >> b >> c;                       // space se tukde: a="s1", b="200", c="success"
int x = stoi(b);                         // string -> int
string part; stringstream ss2(line);
while (getline(ss2, part, ','))  { }     // comma (ya ':') se tukde
// CSV "ravi,maths,40": >> sirf SPACE pe todta, comma pe nahi -> har tukda getline se (5-Nov grill)
stringstream ss3(line);  string name, sub, marks;
getline(ss3, name, ',');                 // "ravi"   (pehle ',' tak)
getline(ss3, sub, ',');                  // "maths"
getline(ss3, marks, ',');                // "40"     (aakhri, comma na ho tab bhi bacha utha leta)
mp[name] += stoi(marks);                 // misaal: CSV MARKS TOTAL (03/OA_TOOLS/13)
int pos = line.find(' ');                // pehla space
string left = line.substr(0, pos), right = line.substr(pos + 1);

// MINUS % (C++ me -2 % 26 = -2, 24 NAHI)
int r = ((x % m) + m) % m;               // hamesha 0..m-1  (Caesar peeche khiskana, remainder)
char sh = 'A' + ((c - 'A' - k) % 26 + 26) % 26;   // k > 26 bhi chalega

// TIME "HH:MM" -> minute (misaal: SHIFT MINUTES 03/OA_TOOLS/14)
stringstream st(t);  string hh, mm;
getline(st, hh, ':');  getline(st, mm, ':');
int mins = stoi(hh) * 60 + stoi(mm);     // sab MINUTE me badlo: 22:30 -> 1350
int diff = (end - start + 1440) % 1440;  // raat 12 ke paar minus aaye -> ek din (24*60) jodo, Caesar ka +26 jaisa
int t2 = (mins + m + 1440) % 1440;       // m minute aage / peeche (minus bhi)
int H = t2 / 60, M = t2 % 60;            // minute -> wapas HH:MM (1430 -> 23:50), print me 10 se chhota ho to aage "0"
```

---

# JAVA

## 1. List (C++ `vector`)
```java
List<Integer> v = new ArrayList<>();
v.add(5);            // push_back
v.get(0);            // v[0]
v.set(0, 7);         // v[0] = 7
v.size();            // size()
v.isEmpty();         // empty()
v.remove(v.size() - 1);   // pop_back
for (int x : v) { }       // for (auto x : v)
```

## 2. Map (C++ `unordered_map` / `map`)
```java
Map<String, Integer> mp = new HashMap<>();   // unordered_map
Map<String, Integer> tm = new TreeMap<>();   // map (keys sorted)
Map<String, Integer> lm = new LinkedHashMap<>(); // jis order me daala, usi order me (C++ me seedha koi nahi)

mp.put("alice", 10);                  // mp["alice"] = 10
mp.get("alice");                      // mp["alice"]  ★ na mile to NULL (C++ me 0) -> int me daala to crash
mp.getOrDefault("bob", 0);            // na mile to 0
mp.put(k, mp.getOrDefault(k, 0) + 1); // mp[k]++
mp.containsKey("alice");              // mp.count("alice")
mp.remove("alice");                   // mp.erase("alice")
```

## 3. Map pe loop (C++ `for (auto &p : mp)`)
```java
for (String k : mp.keySet()) { }              // sirf keys
for (int val : mp.values()) { }               // sirf values
for (var e : mp.entrySet()) {                 // dono
    e.getKey();     // p.first
    e.getValue();   // p.second
}
```

## 4. Pair (C++ `pair<string,int>`)
```java
Map.Entry<String, Integer> p = Map.entry("alice", 60);   // {"alice", 60}
p.getKey();    // first
p.getValue();  // second

int[] q = {3, 5};    // dono int hon to array bhi chalta: q[0], q[1]
```

## 5. Map ke andar Map
```java
Map<String, Map<String, Integer>> mp = new HashMap<>();
mp.put("alice", new HashMap<>());          // pehle andar wala map BANAO (C++ me apne aap banta)
mp.get("alice").put("Engineer", 100);
mp.get("alice").containsKey("Engineer");
```

## 6. Sort
```java
Collections.sort(v);                              // chhota pehle
v.sort((a, b) -> Integer.compare(b, a));          // bada pehle

// comparator ka niyam: minus lautaya = a pehle, plus = b pehle
Integer.compare(x, y)     // chhota pehle
Integer.compare(y, x)     // bada pehle
s1.compareTo(s2)          // String ABC order   (C++: s1 < s2)

// do shart: time bada pehle, barabar ho to naam ABC
list.sort((a, b) -> {
    if (!a.getValue().equals(b.getValue()))           // ★ do Integer ko != / == se nahi, .equals
                                                      // ★ == do Integer OBJECT ka reference milaata, value nahi: -128..127 (cache) me
                                                      // ★ chal jaata, uske bahar 1000 == 1000 false aa sakta = galat order, chhupa bug
        return Integer.compare(b.getValue(), a.getValue());
    return a.getKey().compareTo(b.getKey());
});
```

## 7. PriorityQueue (C++ `priority_queue`)
```java
PriorityQueue<Integer> minPq = new PriorityQueue<>();                             // ★ Java default = CHHOTA pehle
PriorityQueue<Integer> maxPq = new PriorityQueue<>(Collections.reverseOrder());   // bada pehle
PriorityQueue<Map.Entry<String,Integer>> pq = new PriorityQueue<>((a, b) -> ...); // apna comparator (sort jaisa hi)

pq.add(x);       // push
pq.peek();       // top
pq.poll();       // top + pop ek saath  (khaali ho to null)
pq.size();  pq.isEmpty();
```

## 8. Stack / Queue / Deque
```java
Deque<Integer> st = new ArrayDeque<>();   // stack
st.push(1);  st.peek();  st.pop();

Queue<Integer> q = new ArrayDeque<>();    // queue
q.add(1);    q.peek();   q.poll();
```

## 9. String
```java
StringBuilder sb = new StringBuilder();   // string s;
sb.append("x").append(5);                 // s += "x"; s += to_string(5);
sb.length();                              // s.size()
sb.toString();                            // aakhir me String

s.length();   s.charAt(i);   s.substring(l, r);   // r shamil NAHI
s.equals(t);                                      // ★ String ko == se nahi
                                                  // ★ == reference milaata (same object?), character nahi: input / substring / split se bani
                                                  // ★ "abc" aur doosri "abc" pe false aa sakta; .equals character milaata
s.split(",");                                     // tukde
Integer.parseInt("42");   String.valueOf(42);
```

## 10. Choti cheezein
```java
Math.min(a, b);  Math.max(a, b);  Math.abs(x);
while (n-- > 0) { }      // ★ C++ ka while(n--) Java me nahi chalta, shart true/false chahiye
var x = new ArrayList<Integer>();   // C++ auto (sirf method ke andar)
long big = 1L * a * b;   // overflow se bachao
```

---

## JAAL (in pe phisle)
- `mp.get(k)` na mile to `null` -> `int t = mp.get(k)` = NullPointerException. `getOrDefault` lagao.
- ginti badhane me `put` aur `getOrDefault` ALAG-ALAG nahi, EK line me: `mp.put(k, mp.getOrDefault(k, 0) + 1);` (getOrDefault put ke ANDAR). Grill me socha tha "getOrDefault galat aayega, sirf put +1": galat, bina getOrDefault naya key pe `get` = null = NullPointerException.
- Map ke andar map / list: pehle `new HashMap<>()` / `new ArrayList<>()` khud banao.
- `Integer` aur `String` ko `==` se mat milao, `.equals()` lagao.
- PriorityQueue default CHHOTA pehle (C++ ulta).
- TreeMap = KEY ke chhote se bade order me (put 5, 1, 3 -> 1, 3, 5), daalne ka order NAHI; daalne ka order = LinkedHashMap (10-Dec ulta bola tha).
- C++ `priority_queue<int, vector<int>, greater<int>>` = MIN heap = Java ka seedha `new PriorityQueue<>()`. `greater` dekh ke max mat samjho (3-Dec grill me ulta padha).
- Heap me `new int[]{key, ginti}` daala to comparator usi pe jo chahiye: ginti se = `a[1] - b[1]` (4-Dec TopK me `a[0]` likha, number se sort ho gaya). `poll()` = top + pop ek saath, `peek()` = sirf dekho.
- Comparator (Arpan 14-Dec): `a - b` kiya aur MINUS aaya = a pehle = ASCENDING (chhote se bada, C++ sort jaisa). Baaki ke liye `b - a` = DESCENDING. (14-Dec NatWest se pehle `a - b` ko descending bola tha.)
- `list.get(i)` size se bahar = IndexOutOfBounds. `i < Math.min(n, list.size())`.
- C++ `vector<int> ans(n, n)` (fixed size + default) = `int[] ans = new int[n]; Arrays.fill(ans, n);`. `new ArrayList<>(n)` KHAALI banata (size 0, n sirf jagah), `get(i)` = IndexOutOfBounds (5-Dec grill me ArrayList bola). Stack ka top = `peek()`, `poll()` queue wala; khaali = `isEmpty()`.
