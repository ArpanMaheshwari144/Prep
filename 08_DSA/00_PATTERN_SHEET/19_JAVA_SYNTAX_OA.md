# JAVA SYNTAX (OA ke liye) — logic tera, ye sirf shabd

OA / system-write se pehle 5 minute ek nazar. Har dabba = ek kaam. Upar Java, neeche chhota C++ (sirf yaad dilane ko).

---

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
s1.compareTo(s2)          // String ABC kram   (C++: s1 < s2)

// do shart: time bada pehle, barabar ho to naam ABC
list.sort((a, b) -> {
    if (!a.getValue().equals(b.getValue()))           // ★ do Integer ko != / == se nahi, .equals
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
- Map ke andar map / list: pehle `new HashMap<>()` / `new ArrayList<>()` khud banao.
- `Integer` aur `String` ko `==` se mat milao, `.equals()` lagao.
- PriorityQueue default CHHOTA pehle (C++ ulta).
- C++ `priority_queue<int, vector<int>, greater<int>>` = MIN heap = Java ka seedha `new PriorityQueue<>()`. `greater` dekh ke max mat samjho (3-Dec grill me ulta padha).
- `list.get(i)` size se bahar = IndexOutOfBounds. `i < Math.min(n, list.size())`.
