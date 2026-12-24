## PATTERN 8 — LINKED LIST

> [!CAUTION]
> ## Arpan bhai, ye LINKED LIST hai. Yahan pattern kam, COPY zyada.
>
> **Copy aur pen saath le ke baith.** Copy pe dabbe aur teer nahi bana sakta, to aaj ye file mat khol, chhod de. Kal copy ke saath aana.
>
> Teen-chaar chaal hain (fast / slow, reverse, dummy node), bas. Baaki sab copy pe teer kheench ke nikalta hai.
>
> **BROAD IDEA:** pointer manipulation. 3 broad-trick: FAST/SLOW · REVERSE (3-pointer) · DUMMY node.
>
> **Yaad hai?**
> - **Reverse k-group:** copy pe ek-ek node ghuma ke 3rd, 2nd, 1st kiya tha, tab bana tha. Aur wahin tune khud pakda tha: pehle soch, `curr` ko rokna kahan hai.
> - **Reorder list:** `size / 2` aur stack ka top node, dono tune copy pe hi nikaale the.
> - **Copy random pointer:** "random / deep copy" sunte hi dimaag bola MAP. Phir copy pe purane aur naye dabbe ki jodi bana ke dekha.
> - **Swap pairs:** dekhte hi yaad aaya. first, second pakdo, phir reverse wala loop.
>
> Bina copy ke ye sawaal sirf ratta hain. Copy pe chalaya to code apne aap aata hai.

**Is file ke upar:** KAB · dummy node · while me kya likhun (curr ko rokna kahan)

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** node / next diya · middle · cycle · ulta karo · nth from end · do list jodo

<br>

---

<br>

> [!WARNING]
> **★ DHYAAN:** jodna / hatana -> DUMMY node (head bhi badal sakta)
>
> ```
> DUMMY NODE (jab head khud hat / badal sakta)
>
> list: [6] -> [1] -> NULL        val 6 hatana hai
>
> BINA dummy:   head hi 6 hai -> pehle head ke liye alag if / while,
>               phir baaki ke liye alag loop. Do jagah kaam.
>
> DUMMY ke saath:
>               [0] -> [6] -> [1] -> NULL      curr = dummy
>               curr->next = 6 ?  haan -> curr->next = curr->next->next
>               [0] -> [1] -> NULL             head bhi usi ek loop me hat gaya
>               jawab = dummy->next = [1]
>
> KAB: hatana / jodna jahan pehla node bhi badal sakta
>      (tere code me: merge lists, add two numbers, swap pairs.
>       remove elements aur remove nth bhi dummy se hote, par tera code wahan bina dummy ka hai)
> ```

<br>

---

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **While me kya likhun? Ek sawaal: aakhri node ka bhi kaam hai, ya sirf uske NEXT ko dekhna?**
>
> **★ PEHLE SOCHO:** $\color{orange}{\textbf{curr ko ROKNA KAHAN hai?}}$ (Arpan, k-group REDO_2)
> - **Rokna hi nahi, bas ginna / har node chhoona** -> `while (curr != NULL)`, aage badhte jao. Yahan `curr->next` pe roka
>   to aakhri node (1->2->3->4->5 me 5) gina hi nahi jaayega. k-group me pehle k node ginte waqt yahi.
> - **Bilkul AAKHRI node PE rukna hai** (tail pakad ke aage jodna) -> `while (curr->next != NULL)`, curr aakhri node pe khada milega.

**Tasveer, `A -> B -> NULL`:**

```
while (curr != NULL)          curr = A (kaam)  ->  B (kaam)  ->  NULL, ruka      B ka kaam bhi hua
while (curr->next != NULL)    curr = A (kaam)  ->  B, B->next NULL, ruka         curr B pe khada (tail), B ka kaam nahi
```

- `while (curr != NULL)`: har node ka apna kaam (get / remove / count / print) -> ZYADATAR yahi.
- `while (curr->next != NULL)`: curr ka NEXT dekhna, ya aakhri node PE rukna (tail pakad ke aage jodna).

<br>

---

<br>

**★ YAHAN NAHI MILEGI:** merge K sorted lists -> PATTERN 14 (HEAP)
node/list dikhta hai, par asli kaam MIN-HEAP of current heads ka hai
(jodne ka engine — dummy + tail — wahi hai jo merge-TWO me hai)



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: FAST / SLOW  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 5 sawaal EK HI PARIVAAR ke: Middle of the Linked List (LC-876) -> Linked List Cycle (LC-141) -> Linked List Cycle II (LC-142) -> Find the Duplicate Number (LC-287) -> Palindrome Linked List (LC-234).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MIDDLE OF THE LINKED LIST (LC-876)

**SAWAAL**

Linked list ka head diya hai. Beech wala node lautao.
Agar list ki length even hai aur do beech wale node hain, to doosra wala lautao.

**Example 1**
```
Input:  head = 1->2->3->4->5->6
Output: 4
Kyun:   6 node me beech ke do 3 aur 4 -> doosra = 4
```

**Example 2**
```
Input:  head = 1->2->3->4->5
Output: 3
Kyun:   5 node, odd: 3 ke left me do (1,2), right me do (4,5) -> beech 3.
```

**Example 3**
```
Input:  head = 1
Output: 1
Kyun:   ek hi node, wahi beech.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> 1 -> 2 -> 3 -> 4 -> 5                            jawab 3
>
> Node *slow = head;                               slow 1 teer, fast 2 teer
> Node *fast = head;
>
> while (fast != NULL && fast->next != NULL)       fast 5 pe, aage NULL: ruko
>     slow = slow->next;                           2,  3
>     fast = fast->next->next;                     3,  5
>
> return slow;                                     3
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> [1]->[2]->[3]->[4]->[5]->NULL
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> dabba 3.  5 dabbe, beech wala 3
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> shuru       slow 1   fast 1          (slow 1 teer, fast 2 teer)
> chakkar 1   slow 2   fast 3
> chakkar 2   slow 3   fast 5          fast->next = NULL. Ab?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. fast 5 pe khada, aage NULL. Loop ab ruke ya chale? Shart me kya-kya jaanchoge, aur kis order me (fast pehle ya `fast->next` pehle)?
> 2. Shart me sirf "fast NULL nahi" likha to fast 5 pe ek chakkar aur chalta: `fast->next->next` kya padhta? slow kahan pahunchta?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **slow / fast dono head se:** slow 1 teer, fast 2 teer. Fast list ke ant pe -> slow beech me.
> - **`while (fast != NULL && fast->next != NULL)`:** fast pehle (NULL ka `->next` = crash), phir `fast->next`.
> - **`return slow`:** dabba lautao, value nahi. Even list me yahi doosra beech wala deta.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> while me sirf ek check (ya `fast->next` pehle)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Dhaancha = Middle of the Linked List (tera hi code). Copy pe do ungli: slow ek kadam, fast do kadam. (khol)</summary>
>
> ```
> Node *slow = head;
> Node *fast = head;
> while (fast != NULL && fast->next != NULL) {
>     slow = slow->next;
>     fast = fast->next->next;
> }
> return slow;
> ```
>
> </details>
>
> **Copy pe likh:** do list, dono pe upar wala loop chalao.
>
> - `1 -> 2 -> 3 -> 4 -> 5` pe slow kahan ruka?
> - `1 -> 2 -> 3 -> 4` pe slow kahan ruka? (even me beech ke do me kaunsa?)
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> 1 -> 2 -> 3 -> 4 -> 5
> shuru        slow 1      fast 1
> round 1      slow 2      fast 3
> round 2      slow 3      fast 5         fast->next NULL, ruko
>
> 1 -> 2 -> 3 -> 4
> shuru        slow 1      fast 1
> round 1      slow 2      fast 3
> round 2      slow 3      fast NULL      ruko
> ```
>
> - Dono pe slow 3 pe ruka.
> - Even me beech ke do me se DOOSRA.
>
> </details>
>
> **DO CHECK KA JAAL (Middle of the Linked List, LC-876):** while me sirf EK check likha (ya `fast->next` pehle) to?
>
> **Raasta:** ek round ke baad fast pe ungli rakh.
>
> ```
> 1 -> 2            fast NULL pe
> 1 -> 2 -> 3       fast 3 pe, 3 ke aage NULL
> ```
>
> - Dono jagah `fast->next->next` kya padhega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Dono jagah crash. Isliye do check.
> - `fast != NULL` PEHLE, `fast->next != NULL` baad me.
>
> </details>
>
> Ab har sawaal me sirf "kya badla":
>
> **1. Linked List Cycle (LC-141)**: upar wala hi, bas slow / fast mile to `return true;`.
>
> <details><summary>Lines (khol)</summary>
>
> ```
> while (fast != NULL && fast->next != NULL) {
>     slow = slow->next;
>     fast = fast->next->next;
>     if (slow == fast)                              (dono ke kadam ke BAAD)
>         return true;
> }
> return false;                                      (loop khatam = chakkar nahi)
> ```
>
> </details>
>
> **CYCLE KA JAAL (Linked List Cycle, LC-141):** `if (slow == fast)` kadam se PEHLE rakha to?
>
> test case: 1 -> 2 -> NULL   (chakkar nahi, sahi false)
> ```
> if PEHLE rakha:
> slow 1 pe, fast 1 pe
> slow == fast             true   (GALAT, abhi koi hila hi nahi)
> ```
>
> - Wahi if kadam ke BAAD rakha, to round 1 me slow aur fast kahan?
> - Ab kya lauta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - slow 2 pe, fast NULL pe. Barabar nahi.
> - fast NULL, loop khatam, `return false`. Sahi.
>
> </details>
>
> **2. Linked List Cycle II (LC-142)**: Cycle wala milan, phir DOOSRA daur.
>
> <details><summary>Lines (khol)</summary>
>
> ```
> bool cycle = false;
> mile to:   cycle = true;   break;                  (fast milne ki jagah pe hi ruke)
>
> if (!cycle)                                        (faisla flag se, pointer dekh ke nahi)
>     return NULL;
>
> slow = head;                                       (sirf slow shuru pe wapas)
> while (slow != fast) {
>     slow = slow->next;                             (ab DONO ek-ek kadam)
>     fast = fast->next;
> }
> return slow;                                       (jahan mile = chakkar ka DARWAZA)
> ```
>
> </details>
>
> **FLAG KA JAAL (Linked List Cycle II, LC-142):** loop ke baad `if (slow != fast) return NULL` likha, `cycle` flag nahi to?
>
> test case: head = 1   (ek hi node, chakkar nahi, sahi NULL)
> ```
> shuru                slow 1 pe, fast 1 pe
> fast->next NULL      loop ek baar bhi nahi chala
> slow != fast ?       nahi, dono 1 pe hi hain
> nateeja              "chakkar mila" samjha, node 1 lautaya   (GALAT)
> ```
>
> - Loop chala hi nahi, to `cycle` abhi kya hai?
> - `if (!cycle)` kya lautayega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `false`. `cycle = true` wali line aayi hi nahi.
> - `return NULL`, sahi. Isliye faisla flag se, pointer dekh ke nahi.
>
> </details>
>
> **3. Find the Duplicate Number (LC-287)**: Cycle II hi, bas node ki jagah INDEX (next = `nums[index]`). Chakkar pakka hai, isliye flag / NULL nahi.
>
> <details><summary>Lines (khol)</summary>
>
> ```
> int slow = 0, fast = 0;                            (index 0 se)
> ek kadam:   slow = nums[slow];
> do kadam:   fast = nums[nums[fast]];
>
> slow = nums[slow], fast = nums[nums[fast]];        (while se PEHLE ek baar chala do)
> pehla while (slow != fast):    slow ek kadam, fast do kadam
> slow = 0;                                          (sirf slow wapas)
> doosra while (slow != fast):   dono ek-ek kadam
> return slow;                                       (darwaza = dohraaya number)
> ```
>
> </details>
>
> **PEHLE KADAM KA JAAL (Find the Duplicate Number, LC-287):** seedha `while (slow != fast)` likh diya, uske pehle wali line nahi to?
>
> test case: nums = [1, 3, 4, 2, 2]   (sahi 2)
> ```
> slow 0, fast 0           pehla while (slow != fast) chala hi nahi
> slow = 0, fast 0         doosra while bhi nahi chala
> return 0                 GALAT
> ```
>
> - Wo line pehle chala di, to slow aur fast kahan pahunche? Ab pehla while chalega?
> - Doosre while se pehle DONO ko 0 pe rakha to kya hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - slow = nums[0] = 1. fast = nums[nums[0]] = nums[1] = 3. Alag hain, while chalega.
> - Dono 0 pe = doosra while chala hi nahi, 0 lauta.
> - Isliye sirf `slow = 0;`. fast milne ki jagah pe hi rahe.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: nums = [1, 3, 4, 2, 2]</b> (Find the Duplicate: slow, fast kis index pe khade)</summary>
>
> ```
> KADAM 1    dono index 0 pe
>            index     0     1     2     3     4
>            nums      1     3     4     2     2
>                      ^
>                     slow
>                     fast
>
> KADAM 2    while se PEHLE wala ek kadam
>            slow = nums[0] = 1
>            fast = nums[nums[0]] = nums[1] = 3
>            index     0     1     2     3     4
>            nums      1     3     4     2     2
>                            ^           ^
>                           slow        fast
>
> KADAM 3    pehla while: slow ek kadam, fast do
>            slow = nums[1] = 3
>            fast = nums[nums[3]] = nums[2] = 4
>            index     0     1     2     3     4
>            nums      1     3     4     2     2
>                                        ^     ^
>                                       slow  fast
>
> KADAM 4    pehla while: slow ek kadam, fast do
>            slow = nums[3] = 2
>            fast = nums[nums[4]] = nums[2] = 4
>            index     0     1     2     3     4
>            nums      1     3     4     2     2
>                                  ^           ^
>                                 slow        fast
>
> KADAM 5    pehla while: slow ek kadam, fast do
>            slow = nums[2] = 4
>            fast = nums[nums[4]] = nums[2] = 4
>            index     0     1     2     3     4
>            nums      1     3     4     2     2
>                                              ^
>                                             slow
>                                             fast
>            mil gaye, pehla while khatam
>
> KADAM 6    slow = 0, sirf slow wapas
>               pehle                                    ab
>            index     0     1     2     3     4      index     0     1     2     3     4
>            nums      1     3     4     2     2      nums      1     3     4     2     2
>                                              ^                ^                       ^
>                                             slow             slow                    fast
>                                             fast
>            fast index 4 pe hi KHADA
>
> KADAM 7    doosra while: ab DONO ek-ek kadam
>            slow = nums[0] = 1
>            fast = nums[4] = 2
>            index     0     1     2     3     4
>            nums      1     3     4     2     2
>                            ^     ^
>                           slow  fast
>
> KADAM 8    doosra while: ab DONO ek-ek kadam
>            slow = nums[1] = 3
>            fast = nums[2] = 4
>            index     0     1     2     3     4
>            nums      1     3     4     2     2
>                                        ^     ^
>                                       slow  fast
>
>            ek kadam aur:  slow = nums[3] = 2,  fast = nums[4] = 2
>            dono index 2 pe mil gaye, return 2
> ```
>
> </details>
>
> **4. Palindrome Linked List (LC-234)**: do jode hue.
>
> <details><summary>Lines (khol)</summary>
>
> ```
> Node *mid = middleNode(head);                      (upar wala MIDDLE)
> Node *rev = reverseList(mid);                      (neeche wala REVERSE)
> while (head != NULL && rev != NULL) {              (jo pehle NULL, wahin ruko)
>     if (head->val == rev->val) {
>         head = head->next;
>         rev = rev->next;
>     }
>     else
>         return false;
> }
> return true;
> ```
>
> </details>
>
> **`||` KA JAAL (Palindrome Linked List, LC-234):** while me `&&` ki jagah `||` likha to?
>
> Aur socha tha reverse ke baad dono jud ke ek lambi list ban gayi. Nahi, do alag chain banti hain.
>
> test case: 1 -> 2 -> 2 -> 1
> ```
> reverse ke baad do chain:
> head:   [1] -> [2] -> [2] -> NULL
> rev:    [1] -> [2] -> NULL                         (rev ka [2] = head ka aakhri [2], wahi node)
>
> 1 vs 1     same
> 2 vs 2     same
> ab         head [2] pe khada, rev NULL pe
> ```
>
> - `||` likha to loop ek baar aur chala?
> - Chala to `rev->val` ne kya padha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan, head abhi NULL nahi hai.
> - NULL ka val = crash. Isliye `&&`: jo pehle NULL hua, wahin ruko.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *middleNode(Node *head) {              // fast end pe -> slow MIDDLE pe
    Node *slow = head;                      // dono head se: even list me 2nd middle milta
    Node *fast = head;
    while (fast != NULL && fast->next != NULL) {   // ★ fast pehle check (NULL->next crash);
        slow = slow->next;                  //   fast->next check hataya -> fast->next->next crash
        fast = fast->next->next;
    }
    return slow;                            // [1,2,3,4] -> 3 (2nd middle) · [1,2,3] -> 2
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal LINKED LIST CYCLE (LC-141) me. Yahi code copy kar, bas:
> ```
> while ke andar, kadam ke BAAD     if (slow == fast) return true;
> return slow     ki jagah          return false;
> ```

**Milte-julte (mann ho to):** LC-2095 Delete the Middle Node of a Linked List



<br>

<p align="center">████████████████</p>

<br>

### ▸ LINKED LIST CYCLE (LC-141)

**SAWAAL**

Linked list ka head diya hai.
Agar list me cycle hai (koi node wapas kisi pichhle node pe point karta hai) to true, warna false.

**Example 1**
```
Input:  head = 3->2->0->-4, aur -4 ka next = 2 wala node
Output: true
Kyun:   -4 ke baad phir 2 pe aa gaye -> 2,0,-4,2,... chakkar kabhi NULL nahi aata
```

**Example 2**
```
Input:  head = 1->2, koi chakkar nahi
Output: false
Kyun:   1 -> 2 -> NULL. List khatam ho gayi, wapas kahin nahi gaye.
```

**Example 3**
```
Input:  head = 1 (akela)
Output: false
Kyun:   1 ka next NULL, chakkar banne ko koi node hi nahi.
```

<details><summary>Cycle ki tasveer (dry run ke baad khol)</summary>

```
3 -> 2 -> 0 -> -4
     ^          |
     +----------+
aage chalte raho, NULL kabhi nahi aata -> cycle hai -> true
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MIDDLE ka bhai.
- Middle me slow 1, fast 2 chale aur fast NULL pe ruka. Yahan chakkar ho to fast kabhi NULL pe pahunchega? to kab rukoge?
- copy pe 1->2->3->4 (4 wapas 2 pe) aur bina chakkar wali 1->2->3, dono pe slow / fast chala ke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala MIDDLE copy kar, bas ye badla
>
> ```diff
> 3 -> 2 -> 0 -> -4 -> (wapas 2)                   jawab true
>
>     while ke andar, dono ke kadam ke BAAD:       slow  2,  0, -4
>                                                  fast  0,  2, -4      mile
>     if (slow == fast)
>         return true;
>
> return false;                                    fast NULL tak pahuncha = chakkar nahi
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (-4 ka teer wapas 2 pe)
>
> ```
> [3]->[2]->[0]->[-4]
>       ^          |
>       +----------+
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true:  3, 2, 0, -4, phir 2, 0, -4 ...  NULL aata hi nahi
> ```
>
> **▸ CODE KI TARAH CHAL** (slow 1 teer, fast 2 teer, dono 3 se)
>
> ```
> shuru      [3]->[2]->[0]->[-4]     dono 3 pe: "ek dabbe pe?" abhi poochha to?
>            s,f
> round 1    [3]->[2]->[0]->[-4]     slow 2 pe, fast 0 pe
>                  s    f
> round 2    [3]->[2]->[0]->[-4]     slow 0 pe, fast -4 se wapas 2 pe
>                  f    s
> round 3    [3]->[2]->[0]->[-4]     dono -4 pe, mil gaye!
>                           s,f
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Shuru me dono 3 pe the, "ek dabbe pe?" ka jawab haan. 1->2->NULL (cycle nahi) pe bhi shuru me yahi aata. To ye sawaal chalne se pehle poochhna hai ya baad?
> 2. Cycle me fast kabhi NULL tak nahi pahunchta, to rukne ka sawaal kya hai? Cycle na ho to 1->2->NULL pe loop kab ruka, kya lautaya?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Floyd:** slow 1 teer, fast 2 teer, dono head se. Cycle ho to fast ghoom ke slow ko pakdega.
> - **`if (slow == fast) return true` move ke BAAD:** pehle poochha to shuru me hi true.
> - **`while (fast != NULL && fast->next != NULL)`:** fast NULL tak pahuncha = list khatam, cycle nahi, `return false`.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `slow == fast` check move se PEHLE
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool hasCycle(Node *head) {                 // Floyd: cycle ho to tez-dheema MILENGE
    Node *slow = head;                      // dono head se: cycle ho to fast ghoom ke slow ko pakdega
    Node *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)                   // ★ check move ke BAAD: dono head se shuru,
            return true;                    //   pehle check karte to turant true
    }
    return false;                           // fast NULL tak pahuncha = list ka end, cycle nahi
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal LINKED LIST CYCLE II (LC-142) me. Yahi code copy kar, bas:
> ```
> while se pehle               bool cycle = false;
> return true     ki jagah     cycle = true;  break;
> while ke baad                if (!cycle) return NULL;
>                              slow = head;                fast wahin khada rahe
>                              dono EK-EK kadam            jahan mile wahi jawab
> ```

**Milte-julte (mann ho to):** LC-202 Happy Number (number me chakkar, wahi slow / fast)



<br>

<p align="center">████████████████</p>

<br>

### ▸ LINKED LIST CYCLE II (LC-142)

**SAWAAL**

Linked list ka head diya hai.
Agar cycle hai to wo node lautao jahan se cycle shuru hoti hai, warna NULL.

**Example 1**
```
Input:  head = 3->2->0->-4, aur -4 ka next = 2 wala node
Output: node 2
Kyun:   chakkar 2,0,-4,2,... hai. 3 chakkar ke bahar hai.
        bahar se andar pehla kadam 2 pe padta -> entry 2
```

**Example 2**
```
Input:  head = 1->2, aur 2 ka next = 1
Output: node 1
Kyun:   chakkar 1,2,1,2,... head khud chakkar me hai -> entry 1
```

**Example 3**
```
Input:  head = 1 (koi chakkar nahi)
Output: NULL
Kyun:   chakkar hi nahi, to shuru hone wala node bhi nahi.
```

<details><summary>Cycle entry ki tasveer (dry run ke baad khol)</summary>

```
3 -> [2] -> 0 -> -4
      ^           |
      +-----------+
3 chakkar ke bahar; head se chalo to chakkar me pehla node 2 -> wahi lautao (true / false nahi)
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar DETECT CYCLE ka bhai.
- Detect me sirf milna dekha tha. Yahan chakkar SHURU kahan hota hai, wo chahiye.
- milne ke baad kya karoge? copy pe 3->2->0->-4 (-4 se 2) pe milne ki jagah nikaal, phir head se aur milne ki jagah se ginti kar ke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala CYCLE copy kar, mile to `return true` ki jagah
>
> ```diff
> 3 -> 2 -> 0 -> -4 -> (wapas 2)                   jawab node 2  (chakkar ka darwaza)
>
> bool cycle = false;
>
>     if (slow == fast)                            -4 pe mile
>         cycle = true;
>         break;                                   fast yahin khada rahe
>
> if (!cycle)                                      faisla flag se: ek hi node pe loop chalta hi nahi,
>     return NULL;                                 slow aur fast dono head pe, bina chakkar ke barabar
>
> slow = head;                                     sirf slow wapas
> while (slow != fast)                             ab DONO ek-ek teer
>     slow = slow->next;                           3 se 2
>     fast = fast->next;                           -4 se 2       mile
>
> return slow;                                     2
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (-4 ka teer wapas 2 pe)
>
> ```
> [3]->[2]->[0]->[-4]
>       ^          |
>       +----------+
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> dabba 2:  3 cycle ke bahar, 3 se chalo to cycle me pehla kadam 2 pe (cycle ka DARWAZA)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> milan      [3]->[2]->[0]->[-4]     upar DETECT CYCLE wala (slow 1, fast 2 teer): -4 pe mile
>                           s,f
> darwaza    [3]->[2]->[0]->[-4]     par darwaza 2 hai, -4 nahi
>                  ^
> ginti      -4 se 2 tak kitne teer?   head 3 se 2 tak kitne?   -> kuch dikha?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Ek ungli head 3 pe, ek -4 pe. Dono ko kitne-kitne teer chalaoge ki 2 pe saath milein? Fast ko pehle jaisa 2 teer chalaya to kahan milenge?
> 2. [1]->NULL pe milan wala loop ek baar bhi chala? Loop ke baad slow aur fast dono kahan? "slow aur fast alag hain to cycle nahi" se faisla kiya to kya lautta (sahi NULL)? Milan hua ya nahi, ye loop ke baad kaise yaad rakhoge (pointer dekh ke nahi)?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **milan:** DETECT CYCLE wala; mile to `cycle = true; break;` (fast milan pe hi ruke).
> - **`bool cycle` flag:** faisla flag se, `slow != fast` se NAHI. 1 node pe loop chalta hi nahi, dono head pe = galat head. Flag false -> `return NULL`.
> - **darwaza:** sirf slow wapas head pe, fast milan pe; dono 1-1 teer. Milan se darwaza aur head se darwaza ki distance BARABAR, jahan mile wahi darwaza.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
ListNode *detectCycle(ListNode *head) {
    if (head == NULL)
        return NULL;
    ListNode *slow = head;   // ★ dono head se: milan DETECT CYCLE wala (slow 1 teer, fast 2 teer)
    ListNode *fast = head;
    bool cycle = false;                     // ★ flag: 1 node pe bina cycle bhi slow==fast hota
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            cycle = true;
            break;                          // break: fast meet point pe hi ruke
        }
    }
    if (!cycle)                             // flag se decide, `slow != fast` se NAHI:
        return NULL;                        //   1 node pe loop chalta hi nahi, dono head pe = galat head
    slow = head;                            // sirf slow head pe, fast meet point pe
    while (slow != fast) {                  // PHASE-2: dono 1-1 kadam (meet aur head se entry barabar)
        slow = slow->next;
        fast = fast->next;
    }
    return slow;
}                                           // detect cycle + find dup + cycle II = teeno wahi Floyd
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal FIND THE DUPLICATE NUMBER (LC-287) me. Yahi code copy kar, node ki jagah INDEX, bas:
> ```
> slow->next           ki jagah     nums[slow]
> fast->next->next     ki jagah     nums[nums[fast]]
> while se PEHLE                    dono ko ek kadam chala do, warna dono 0 pe barabar
> pehla while          ki jagah     while (slow != fast)     andar ka if / break nahi, mile to khud rukta
> slow = head          ki jagah     slow = 0          (cycle flag nahi, chakkar pakka hai)
> doosre while me                   fast = nums[fast]        ab ek hi kadam
> ```

**Milte-julte (mann ho to):** LC-160 Intersection of Two Linked Lists



<br>

<p align="center">████████████████</p>

<br>

### ▸ FIND THE DUPLICATE NUMBER (LC-287)

**SAWAAL**

Array me n+1 number hain aur har value 1 se n ke beech hai, isliye ek number zaroor dohraya gaya hai.
Wo number lautao.
Extra jagah O(1) aur array ko badalna mana hai.

**Example 1**
```
Input:  nums = [1,3,4,2,2]
Output: 2
Kyun:   5 number, to n = 4: values 1..4 me 2 do baar aaya
```

**Example 2**
```
Input:  nums = [3,1,3,4,2]
Output: 3
Kyun:   5 number, n = 4: 1, 2, 4 ek-ek baar, 3 do baar (index 0 aur index 2 pe).
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar CYCLE II ka bhai, bas list nahi array.
- array ko list kaise maanoge: index i ka "next" kya hoga?
- copy pe [1,3,4,2,2] me 0 se teer kheench ke dekh: chakkar banta hai? chakkar ka darwaza kaun?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala CYCLE II, bas node ki jagah INDEX, next = `nums[index]`
>
> ```diff
> index:  0  1  2  3  4
> nums :  1  3  4  2  2                            jawab 2
>
> int slow = 0, fast = 0;
>
> -slow = nums[slow] wali line chhod ke seedha while   FISLA: dono 0 pe, while chala hi nahi (13-Oct)
> slow = nums[slow], fast = nums[nums[fast]];      while se PEHLE ek kadam:  slow 1,  fast 3
>
> while (slow != fast)
>     slow = nums[slow];                           3,  2,  4
>     fast = nums[nums[fast]];                     4,  4,  4       4 pe mile
>
> slow = 0;                                        sirf slow wapas, chakkar pakka hai to flag nahi
> while (slow != fast)                             ab DONO ek-ek
>     slow = nums[slow];                           1,  3,  2
>     fast = nums[fast];                           2,  4,  2       2 pe mile
>
> return slow;                                     2
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1  2  3  4
> nums :  1  3  4  2  2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2.  do baar aaya (index 3 aur 4)
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> teer: index i -> nums[i]       0->1   1->3   2->4   3->2   4->2
> 0 se chal:   0 -> 1 -> 3 -> 2 -> 4 -> 2 -> 4 ...       chakkar!
> dabba 2 pe do teer aate (3 se aur 4 se)                  <- chakkar ka darwaza
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Darwaza 2 aur dohraaya number 2: ye ek hi kyun nikle? Bina teer kheenche darwaza kis tareeke se dhoondhoge (upar CYCLE II)?
> 2. slow aur fast dono 0 pe shuru: `while (slow != fast)` pehli baar me chalega? Milne ke baad kaunsi ungli wapas 0 pe jaayegi, aur fast ab kitne teer chalega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **array = list:** index i ka next `nums[i]`. Value 1..n, n + 1 dabbe -> koi dabba do teer khata = chakkar, darwaza = dohraaya number.
> - **CYCLE II (Floyd):** `slow = nums[slow]`, `fast = nums[nums[fast]]`. Loop se PEHLE ek kadam, warna dono 0 pe, loop chalta hi nahi.
> - **milne ke baad:** sirf slow 0 pe, dono 1-1 teer; jahan mile wahi jawab. Yahan: pehle 4 pe mile, phir 2 pe.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> seedha `while (slow != fast)` (pehla kadam nahi) · PHASE-2 me dono 0 pe
>
> </details>

<br>

> [!IMPORTANT]
> **TEER KA CHAKKAR:** values 1..n + n+1 slot -> koi value 2 baar point -> loop; cycle ki ENTRY = duplicate
> [1,3,4,2,2]: 0->1->3->2->4->2->4... (loop 2, 4; entry 2 = dup)
>
> PHASE-1: slow 1, 3, 2, 4 · fast 3, 4, 4, 4 -> 4 pe mile
> PHASE-2: slow 0 -> 1 -> 3 -> 2 · fast 4 -> 2 -> 4 -> 2 -> 2 pe mile = jawab 2

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int findDuplicate(vector<int> &nums) {
    int slow = 0, fast = 0;                 // 0 se: value 1..n, koi 0 pe point nahi -> 0 cycle ke bahar
    slow = nums[slow], fast = nums[nums[fast]];   // ★ PEHLE ek kadam: 0 pe hi rahe to loop chalega nahi
    while (slow != fast) {                  // PHASE-1: cycle me tez-dheema milne tak
        slow = nums[slow];
        fast = nums[nums[fast]];
    }
    slow = 0;                               // ★ sirf slow wapas 0 pe, fast meet point pe hi rahe
    while (slow != fast) {                  // PHASE-2 entry: ab fast bhi 1 kadam, 2 nahi
        slow = nums[slow];                  //   (meet se aur 0 se entry tak distance BARABAR = Floyd)
        fast = nums[fast];
    }
    return slow;                            // jahan mile wahi cycle entry = duplicate
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal PALINDROME LINKED LIST (LC-234) me ye nahi, MIDDLE + REVERSE dono copy kar, bas:
> ```
> mid = middleNode(head)     rev = reverseList(mid)
> phir head aur rev saath chalao, val alag mila to false
> ```

**Milte-julte (mann ho to):** LC-442 Find All Duplicates in an Array (yahan tareeka alag: index pe nishaan)



<br>

<p align="center">████████████████</p>

<br>

### ▸ PALINDROME LINKED LIST (LC-234)

**SAWAAL**

Linked list ka head diya hai.
Agar list aage se aur peeche se ek jaisi padhi jaati hai to true, warna false.

**Example 1**
```
Input:  head = 1->2->2->1
Output: true
Kyun:   1,2,2,1 ulta bhi 1,2,2,1
```

**Example 2**
```
Input:  head = 1->2->3
Output: false
Kyun:   1,2,3 ulta 3,2,1, alag
```

**Example 3**
```
Input:  head = 1->2
Output: false
Kyun:   1,2 ulta 2,1, alag
```

**Example 4**
```
Input:  head = 1->2->3->2->1
Output: true
Kyun:   1,2,3,2,1 ulta bhi 1,2,3,2,1 (beech ka 3 akela, apne aap se hi milta)
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MIDDLE ka bhai (aur neeche wale REVERSE ka).
- pehle aadhe ko doosre aadhe se milana hai: beech kaise pakdoge?
- doosra aadha peeche se kaise padhoge, bina extra jagah ke?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala MIDDLE + neeche wala REVERSE
>
> ```diff
> 1 -> 2 -> 3 -> 2 -> 1                            jawab true
>
> Node *mid = middleNode(head);                    beech wala 3
> Node *rev = reverseList(mid);                    rev:   1 -> 2 -> 3 -> NULL
>                                                  head:  1 -> 2 -> 3 -> NULL     (wahi 3)
>
> while (head != NULL && rev != NULL)              jo pehle NULL, wahin ruko
>     if (head->val == rev->val)                   1 1,  2 2,  3 3
>         head = head->next;
>         rev = rev->next;
>     else
>         return false;
>
> return true;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> [1]->[2]->[3]->[2]->[1]->NULL
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true.  aage se 1 2 3 2 1, peeche se bhi 1 2 3 2 1
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> MIDDLE        slow 3 pe ruka
> REVERSE(3)    3 se aage ke teer ulte, 3 ka next NULL,  rev = aakhri wala 1
>
>               [1]->[2]->[3]<-[2]<-[1]
>               head       |         rev
>                          v
>                         NULL
>
> head se       [1]->[2]->[3]->NULL        (pehle 2 ka teer abhi bhi 3 pe)
> rev se        [1]->[2]->[3]->NULL        (wahi [3], naya dabba nahi)
> milao         1 vs 1
>               2 vs 2
>               3 vs 3     dono usi [3] pe khade
>               aage       head NULL, rev NULL  ->  ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. head aur rev ko saath chala ke milao: kab tak chaloge? Shart me "dono bache hon" (`&&`) ya "koi ek bacha ho" (`||`)?
> 2. Tasveer me [3] ek hai ya do? head wali aur rev wali chain jud ke ek lambi 1->2->3->1->2->3 bani, ya do alag chain jo ek hi [3] pe khatam?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **MIDDLE + REVERSE:** `mid = middleNode(head)`, `rev = reverseList(mid)`. Peeche se padhne ka tareeka = doosra aadha ulta.
> - **do alag chain:** head se 1->2->3->NULL, rev se 1->2->3->NULL. Beech wala 3 dono me SHARED, jud ke lambi list nahi banti.
> - **`while (head != NULL && rev != NULL)`:** jo pehle NULL, wahin ruko. Value alag -> false.
> - asli list badal gayi (doosra aadha ulta); check ke liye theek.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> while me `||` · asli list pe reverse, list wapas nahi
>
> (9-Jul) socha tha reverse ke baad list wahan jud jaati (1->2->3->1->2->3). Asal me "list toot jaati, append nahi hoti": mid se reverse kiya, 3 ka next NULL, do alag chain
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *middleNode(Node *head);               // isi sheet me upar: MIDDLE OF LIST (LC-876), slow 1 / fast 2
Node *reverseList(Node *head);              // isi sheet me neeche: REVERSE LINKED LIST (LC-206), prev / curr / next

bool isPalindrome(Node *head) {
    Node *mid = middleNode(head);           // slow / fast
    Node *rev = reverseList(mid);           // ★ 2nd half ulta (rev = naya head)
    while (head != NULL && rev != NULL) {   // && : even me rev half chhota, jo pehle NULL wahin ruko
        if (head->val == rev->val) {
            head = head->next;
            rev = rev->next;
        }
        else
            return false;
    }
    return true;                            // khaali list -> true
}   // list badalti hai: 2nd half ulta (2->next = NULL); check ke liye theek. Na todni ho to dummy copy pe chalao
```

</details>

**Milte-julte (mann ho to):** LC-143 Reorder List (wahan bhi aakhri aadha ulta chahiye, tera code stack se, neeche)



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: FAST / SLOW  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): REMOVE NTH FROM END, fast pehle n AAGE, phir dono ek-ek ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: slow / fast jaisa dikhta, par fast do kadam NAHI chalta. Pehle fast ko n aage bhejo (FASLA bana), phir dono ek-ek kadam.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ REMOVE NTH NODE FROM END OF LIST (LC-19)

**SAWAAL**

Linked list ka head aur ek number n diya hai.
List ke end se gina hua n-va node hatao aur naya head lautao.

**Example 1**
```
Input:  head = 1->2->3->4->5, n = 2
Output: 1->2->3->5
Kyun:   end se gino 5 (1st), 4 (2nd) -> 4 hata
```

**Example 2**
```
Input:  head = 1, n = 1
Output: khaali
Kyun:   end se 1st = khud 1 (head hi). Wahi hata, kuch nahi bacha.
```

**Example 3**
```
Input:  head = 1->2, n = 1
Output: 1
Kyun:   end se 1st = 2 -> 2 hata, bacha 1.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MIDDLE se milta-julta (do ungli), par alag sawaal.
- Middle me fast slow se dugna tez tha. Yahan dono ki raftaar ek, bas fast ko pehle kitna aage bhejoge?
- fast aakhri pe ho tab slow kahan khada hona chahiye taaki hatana aasaan ho? copy pe 1->2->3->4->5, n=2 chala. aur 1, n=1 pe kya hua?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> 1 -> 2 -> 3 -> 4 -> 5,  n = 2                    jawab  1 -> 2 -> 3 -> 5
>
> Node *slow = head;
> Node *fast = head;
>
> for (int i = 1; i <= n; i++)
>     fast = fast->next;                           fast 2 aage: 3 pe
>
> if (fast == NULL)                                while se PEHLE:  1 -> 2, n = 2 pe fast NULL
>     return head->next;                           = head hi hatana tha
>
> while (fast->next != NULL)                       fast AAKHRI node pe ruke, NULL pe nahi
>     slow = slow->next;                           2,  3
>     fast = fast->next;                           4,  5
>
> slow->next = slow->next->next;                   while ke BAHAR:  3 ka teer 5 pe, 4 hata
> return head;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> [1]->[2]->[3]->[4]->[5]->NULL      n = 2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1->2->3->5:  end se 5 pehla, 4 doosra, to 4 hatega
> ```
>
> **▸ CODE KI TARAH CHAL** (4 hatana = 3 ka teer 5 pe, to slow 3 pe ruke; dono 1-1 teer, bas fast pehle se aage)
>
> ```
> fast aage   [1]->[2]->[3]->[4]->[5]->NULL     fast ko 2 teer aage bheja
>              s         f
> chakkar 1   [1]->[2]->[3]->[4]->[5]->NULL
>                   s         f
> chakkar 2   [1]->[2]->[3]->[4]->[5]->NULL     slow 3 pe aa gaya, fast aakhri dabbe pe (NULL pe nahi)
>                        s         f
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Fast aakhri dabbe pe hai, NULL pe nahi. To loop ki shart fast ke baare me kya? `fast != NULL` likhi to ek chakkar aur: slow kahan, kaunsa dabba hat-ta?
> 2. 1->2, n = 2 pe: fast 2 teer aage = NULL. Hatana kise tha? Ab loop me `fast->next` padhoge to? Loop se pehle kya jaanchna padega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **gap:** fast pehle n teer aage, phir dono 1-1 teer; gap wahi rehta. Dummy nahi, dono head se.
> - **`while (fast->next != NULL)`:** fast AAKHRI dabbe pe ruke -> slow hatane wale ke PEHLE. Loop ke bahar ek hi baar `slow->next = slow->next->next`.
> - **`if (fast == NULL) return head->next`:** fast pehle hi list ke bahar = head hi hatana hai. Ye check loop se PEHLE.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `fast == NULL` ka check nahi (ya while ke baad)
>
> (20-Jun) "dummy ki kya zaroorat, mujhe nahi lag raha" bola, phir head hatne wala case (n = length) hi atka: "sab handle ho gaya, dummy wala case nahi"
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Remove Nth Node From End of List (LC-19)
> Node *slow = head;
> Node *fast = head;
> for (int i = 1; i <= n; i++)
>     fast = fast->next;                                 (n ka FASLA)
> if (fast == NULL)                                      (while se PEHLE)
>     return head->next;                                 (fast bahar = HEAD hi hatana tha)
> while (fast->next != NULL) {                           (fast AAKHRI node pe ruke)
>     slow = slow->next;
>     fast = fast->next;
> }
> slow->next = slow->next->next;                         (loop ke BAHAR, ek baar)
> return head;
> ```
>
> </details>
>
> **Copy pe likh:** `1 -> 2 -> 3 -> 4 -> 5`, n = 2. Fast ko 2 aage bhej, phir dono chala.
>
> - Slow kahan ruka?
> - Kaunsa node hata?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Slow 3 pe ruka.
> - 4 hata.
>
> </details>
>
> **HEAD KA JAAL (Remove Nth, LC-19):** `fast == NULL` ka check nahi lagaya (ya while ke baad lagaya) to?
>
> test case: 1 -> 2, n = 2   (sahi output: 2)
> ```
> fast 2 kadam aage          NULL pe
> while (fast->next ...)     NULL ka next = CRASH
> ```
>
> - fast NULL pe pahuncha, matlab kaunsa node hatna tha?
> - Check while ke BAAD lagaya to bacha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - HEAD khud. Isliye `return head->next;`, yaani 2.
> - Nahi, crash to while pe hi ho gaya. `if (fast == NULL)` while se PEHLE.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: 1 -> 2 -> 3 -> 4 -> 5, n = 2</b> (slow kab khada, kab chala)</summary>
>
> ```
> KADAM 1    dono head pe
>               1 -> 2 -> 3 -> 4 -> 5 -> NULL
>               ^
>              slow
>              fast
>
> KADAM 2    for, i = 1: sirf fast aage
>               pehle                               ab
>               1 -> 2 -> 3 -> 4 -> 5 -> NULL       1 -> 2 -> 3 -> 4 -> 5 -> NULL
>               ^                                   ^    ^
>              slow                                slow fast
>              fast
>            slow 1 pe hi KHADA
>
> KADAM 3    for, i = 2: sirf fast aage
>               pehle                               ab
>               1 -> 2 -> 3 -> 4 -> 5 -> NULL       1 -> 2 -> 3 -> 4 -> 5 -> NULL
>               ^    ^                              ^         ^
>              slow fast                           slow      fast
>            slow 1 pe hi KHADA
>
> KADAM 4    fast->next = 4, NULL nahi: dono ek-ek kadam
>               pehle                               ab
>               1 -> 2 -> 3 -> 4 -> 5 -> NULL       1 -> 2 -> 3 -> 4 -> 5 -> NULL
>               ^         ^                              ^         ^
>              slow      fast                           slow      fast
>
> KADAM 5    fast->next = 5, NULL nahi: dono ek-ek kadam
>               pehle                               ab
>               1 -> 2 -> 3 -> 4 -> 5 -> NULL       1 -> 2 -> 3 -> 4 -> 5 -> NULL
>                    ^         ^                              ^         ^
>                   slow      fast                           slow      fast
>
> KADAM 6    fast->next = NULL, while khatam
>            slow 3 pe, hatana 4 hai
>               pehle                               ab
>               1 -> 2 -> 3 -> 4 -> 5 -> NULL       1 -> 2 -> 3 -> 5 -> NULL
>                         ^                                   ^
>                        slow                                slow
>            slow->next = slow->next->next, 3 ka teer ab 5 pe
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *removeNthFromEnd(Node *head, int n) { // FAST/SLOW GAP: pehle fast n kadam aage, phir dono saath
    Node *slow = head;                      // dummy nahi, dono head se
    Node *fast = head;
    for (int i = 1; i <= n; i++)
        fast = fast->next;                  // fast n kadam aage -> dono me n ka gap
    if (fast == NULL)                       // ★ ye check loop se PEHLE: 1->2, n = 2 pe fast = NULL, neeche while me fast->next = crash
        return head->next;                  // ★ fast list se bahar = head hi hatana hai
    while (fast->next != NULL) {            // ★ fast AAKHRI node pe ruke -> slow hatane wale ke PEHLE
        slow = slow->next;                  // dono saath, gap wahi
        fast = fast->next;
    }
    slow->next = slow->next->next;          // while ke BAHAR: loop khatam, ek hi baar hatao
    return head;                            // head nahi hata
}
```

</details>

**Milte-julte (mann ho to):** LC-61 Rotate List · LC-1721 Swapping Nodes in a Linked List



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): REMOVE ELEMENTS, prev sirf no-match pe aage ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: match pe prev->next = curr->next (prev wahin), no-match pe prev = curr; head hatna ho to alag if.** (prev = aakhri BACHA hua node, curr = jise abhi dekh raha.) Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ REMOVE LINKED LIST ELEMENTS (LC-203)

**SAWAAL**

Linked list ka head aur ek number val diya hai.
Jitne bhi node ki value val hai, sab hatao (head bhi ho sakta hai).
Naya head lautao.

**Example 1**
```
Input:  head = 1->2->6->3->4->5->6, val = 6
Output: 1->2->3->4->5
Kyun:   dono 6 wale node (beech wala aur aakhri) nikal gaye, baaki order waisa hi
```

**Example 2**
```
Input:  head = 7->7->7->7, val = 7
Output: khaali
Kyun:   har node 7 hai, head bhi. Sab hat gaye, kuch nahi bacha.
```

**Example 3**
```
Input:  head = khaali, val = 1
Output: khaali
Kyun:   list me koi node hi nahi, hatane ko kuch nahi.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar REMOVE NTH ka bhai.
- wahan ek node hataya tha (pichhle ka next aage). Yahan kai node, aur pehla (head) bhi hat sakta hai.
- head khud hat gaya to naya head kaun bachayega? copy pe 7->7->7 chala.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> 1 -> 2 -> 6 -> 3 -> 4 -> 5 -> 6,  val = 6        jawab  1 -> 2 -> 3 -> 4 -> 5
>
> Node *prev = NULL;                               prev = aakhri BACHA hua node
> Node *curr = head;
>
> while (curr != NULL && head != NULL)
>     if (curr->val == val && prev == NULL)
>         head = head->next;                       shuru wala hi hatana (7 -> 7 -> 2 me)
>     else if (curr->val == val && prev != NULL)
>         prev->next = curr->next;                 6 aaya: 2 ka teer 3 pe, prev 2 pe hi khada
>     else
>         prev = curr;                             SIRF no-match pe:  1, 2, 3, 4, 5
>
>     curr = curr->next;                           teeno ke baad
>
> return head;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> [1]->[2]->[6]->[3]->[4]->[5]->[6]->NULL      val = 6
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1->2->3->4->5.  dono 6 gaye
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> curr 1   rakhna     prev = 1
> curr 2   rakhna     prev = 2
> curr 6   hatana     2 ka teer 3 pe       list: 1->2->3->4->5->6.   prev ab?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 6 hataya. prev 2 pe hi rahe ya hata hua 6 prev bane? Kyun? prev kab-kab hilna chahiye?
> 2. Shuru me curr 1 ke peeche koi dabba nahi: prev kya rakhoge? Aur aakhri 6 pe pahunch ke kiska teer badloge, list kahan khatam hogi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **prev / curr:** prev = curr se pichhla BACHA hua dabba, shuru me `NULL`.
> - **match + prev NULL** -> head hi hata: `head = head->next`. **match + prev hai** -> `prev->next = curr->next`, prev wahin.
> - **`prev = curr` SIRF no-match pe:** hata hua dabba prev bana to agle lagaatar val wale pe galat teer badlega.
> - `curr = curr->next` har case ke ant me.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> har case me `prev = curr` (hata hua dabba prev ban jaata)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Remove Linked List Elements (LC-203)
> Node *prev = NULL;   Node *curr = head;
> while (curr != NULL && head != NULL)
>     match + prev == NULL   ->  head = head->next;            (shuru wala hatana)
>     match + prev != NULL   ->  prev->next = curr->next;
>     no match               ->  prev = curr;
>     teeno ke baad          ->  curr = curr->next;
> return head;
> ```
>
> </details>
>
> **Copy pe likh:** `7 -> 7 -> 2 -> 7`, val = 7.
>
> - Har kadam pe prev kahan hai?
> - Har kadam pe head kahan hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> curr pehla 7       match         prev NULL      head doosre 7 pe
> curr doosra 7      match         prev NULL      head 2 pe
> curr 2             match nahi    prev 2         head 2 pe
> curr aakhri 7      match         prev 2 hi      2 ka teer NULL
> ```
>
> </details>
>
> **PREV KA JAAL (Remove Elements, LC-203):** har case me `prev = curr` kar diya, match pe bhi to?
>
> test case: 1 -> 6 -> 6 -> 2, val = 6   (sahi 1 -> 2)
> ```
> curr 1            rakhna                                prev = 1
> curr pehla 6      1 ka teer doosre 6 pe                 prev = pehla 6      (hata hua node prev ban gaya)
> curr doosra 6     PEHLE 6 ka teer 2 pe                  1 ka teer abhi bhi doosre 6 pe
> curr 2            rakhna
> output  1 -> 6 -> 2   (GALAT)
> ```
>
> - Doosra 6 hatate waqt kiska teer badla?
> - Kiska badalna chahiye tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pehle 6 ka, jo khud hat chuka tha.
> - 1 ka. Isliye match pe prev WAHIN khada rahe.
> - `prev = curr;` sirf no-match pe.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *removeElements(Node *head, int val) { // val wale SAARE node hatao
    if (!head)
        return NULL;
    Node *prev = NULL;                      // prev=NULL: head ke peeche koi node nahi
    Node *curr = head;
    while (curr != NULL && head != NULL) {  // head NULL = sab node hat gaye, aage kuch nahi
        if (curr->val == val && prev == NULL)
            head = head->next;              // HEAD hata (ya saare node same val)
        else if (curr->val == val && prev != NULL)
            prev->next = curr->next;        // ★ beech ka hata; prev = curr NAHI (curr hata hua node)
        else
            prev = curr;                    // ★ prev SIRF no-match pe aage, warna [1,6,6,2] val=6 fail
        curr = curr->next;                  // har case ke end me
    }
    return head;
}
```

</details>

**Milte-julte (mann ho to):** LC-83 Remove Duplicates from Sorted List · LC-237 Delete Node in a Linked List



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MERGE TWO SORTED, nakli head + tail ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: nakli head (dummy) banao, tail us pe; dono me chhota tail ke peeche jodo; ant me dummy->next.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MERGE TWO SORTED LISTS (LC-21)

**SAWAAL**

Do SORTED linked list di hain.
Dono ko jod ke ek sorted list banao aur uska head lautao.

**Example 1**
```
Input:  a = 1->2->4, b = 1->3->4
Output: 1->1->2->3->4->4
Kyun:   dono ke saare number milake sorted: 1,1,2,3,4,4
```

**Example 2**
```
Input:  a = khaali, b = khaali
Output: khaali
Kyun:   dono me kuch nahi, jodne ko kuch nahi.
```

**Example 3**
```
Input:  a = khaali, b = 0
Output: 0
Kyun:   a khaali hai, to jawab bas b ka 0.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar REMOVE ELEMENTS ka bhai.
- wahan head hatne pe alag `if` (`prev == NULL`) likhna pada tha. Yahan do list me se chhota utha ke jodna hai: pehla node kaun banega, uske liye bhi alag `if` likhoge, ya shuru me ek nakli head rakh loge?
- ek list khatam ho jaaye aur doosri me bache hon to unka kya? copy pe 1->2->4 aur 1->3->4.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> a = 1 -> 2 -> 4,   b = 1 -> 3 -> 4               jawab  1 -> 1 -> 2 -> 3 -> 4 -> 4
>
> Node *dummy = new Node(0);                       nakli head
> Node *tail = dummy;
>
> while (a != NULL && b != NULL)                   ek khatam hote hi ruko
>     if (a->val <= b->val)                        1 aur 1 BARABAR bhi yahin, warna loop atak jaata
>         tail->next = a;
>         a = a->next;
>         tail = tail->next;                       a se:  1,  2,  4
>
>     else if (b->val < a->val)                    yahi teen line, b ke saath
>                                                  b se:  1,  3
>
> while (a != NULL)                                a bacha: wahi teen line
> while (b != NULL)                                b bacha: wahi teen line.  Yahan b ka 4 bacha
>
> return dummy->next;                              0 nakli tha, uske aage se
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> a: [1]->[2]->[4]->NULL
> b: [1]->[3]->[4]->NULL
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1->1->2->3->4->4   (naye dabbe nahi, yahi dabbe jodne hain)
> ```
>
> **▸ CODE KI TARAH CHAL** (head kaun banega pata nahi, to aage nakli dabba [0], tail us pe)
>
> ```
> shuru                            [0]                             tail [0] pe;  a 1 pe, b 1 pe
> round 1   a 1 vs b 1 : a ka 1    [0]->[1]                        a ab 2 pe
> round 2   a 2 vs b 1 : b ka 1    [0]->[1]->[1]                   b ab 3 pe
> round 3   a 2 vs b 3 : a ka 2    [0]->[1]->[1]->[2]              a ab 4 pe
> round 4   a 4 vs b 3 : b ka 3    [0]->[1]->[1]->[2]->[3]         b ab 4 pe
> round 5   a 4 vs b 4 : a ka 4    [0]->[1]->[1]->[2]->[3]->[4]    a ab NULL
>           a khatam, b me [4] bacha   -> ab?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Loop me "koi ek bhi bacha ho to chalo" rakha to agle round `a->val` kya padhta? Kab rukna tha, aur b ke bache 4 ka kya?
> 2. Nakli dabbe se padh: 0->1->1->2->3->4->4. Ye 0 kaun hai, a ya b me tha? Jawab nakli dabbe se padhoge ya uske aage se?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **dummy + tail:** nakli dabba [0], head ka alag case nahi. Har round dono ke aage wale me chhota `tail->next` pe, phir `tail = tail->next`.
> - **`while (a != NULL && b != NULL)`:** ek list khatam hote hi ruko; jo bacha wo loop ke baad tail ke peeche.
> - **`a->val <= b->val`:** barabar wala case bhi lo.
> - **`return dummy->next`:** 0 nakli hai, asli head uske aage.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `while` me `||` · `return dummy`
>
> Dono barabar (`1` aur `1`) pe fasa: shart me barabar wala case bhi lena padta (`<=`), warna ek hi list se aage nahi badhta.
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Merge Two Sorted Lists (LC-21)
> Node *dummy = new Node(0);                         (nakli head)
> Node *tail = dummy;
> while (a != NULL && b != NULL) {
>     if (a->val <= b->val) {                        (barabar bhi yahin)
>         tail->next = a;
>         a = a->next;
>         tail = tail->next;
>     }
>     else if (b->val < a->val)                      (yahi teen line, b ke saath)
> }
> while (a != NULL)                                  (a bacha: wahi teen line)
> while (b != NULL)                                  (b bacha: wahi teen line, b ke saath)
> return dummy->next;
> ```
>
> </details>
>
> **JAAL 1 (Merge Two, LC-21):** while me `&&` ki jagah `||` likha to?
>
> test case: a = 1 -> 2 -> 4, b = 1 -> 3 -> 4
> ```
> 5 round ke baad     1 -> 1 -> 2 -> 3 -> 4
> a                   khatam (NULL)
> b                   [4] bacha
> ```
>
> - `||` likha to loop ek aur baar chala?
> - Chala to `a->val` ne kya padha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Haan, b abhi NULL nahi hai.
> - NULL ka val = crash. Isliye `&&`, aur bacha hua loop ke baad jodo.
>
> </details>
>
> **JAAL 2 (Merge Two, LC-21):** dono BARABAR wala case chhoot gaya to?
>
> test case: a = 1, b = 1
> ```
> if (a->val < b->val)          1 < 1 ?   nahi
> else if (b->val < a->val)     1 < 1 ?   nahi
> na a hila, na b hila   ->   loop wahin atka, kabhi khatam nahi
> ```
>
> - Pehle if me `<=` ho to 1 aur 1 pe kya hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `1 <= 1` sach. a ka 1 juda, a aage gaya, loop chal pada.
> - Isliye `if (a->val <= b->val)`.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *mergeTwoLists(Node *a, Node *b) {
    Node *dummy = new Node(0);              // ★ dummy: head ka special case nahi
    Node *tail = dummy;                     // tail dummy se shuru
    while (a != NULL && b != NULL) {        // && : ek list khatam hote hi ruko, baaki neeche jodte
        if (a->val <= b->val) {             // ★ <= (sirf < nahi): barabar wala case bhi lo. 1 aur 1 pe < aur > alag likhe to
                                            //   koi branch nahi chalti, na a hilta na b = loop atak jaata
            tail->next = a;
            a = a->next;
            tail = tail->next;
        }
        else if (b->val < a->val) {         // yahan strict < : barabar upar <= me ja chuka, yahan sirf b chhota
            tail->next = b;
            b = b->next;
            tail = tail->next;
        }
    }
    while (a != NULL) {                     // baaki a jod do (already sorted)
        tail->next = a;
        a = a->next;
        tail = tail->next;
    }
    while (b != NULL) {                     // baaki b jod do
        tail->next = b;
        b = b->next;
        tail = tail->next;
    }
    return dummy->next;                     // dummy skip -> asli head
}
```

</details>

**Milte-julte (mann ho to):** LC-88 Merge Sorted Array · LC-23 Merge k Sorted Lists (HEAP pattern me)



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): ADD TWO NUMBERS, carry ke saath jodo ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: dono list ya carry bacha ho tab tak chalo; naya node = sum % 10, carry = sum / 10.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ ADD TWO NUMBERS (LC-2)

**SAWAAL**

Do linked list di hain, har node me ek digit hai aur number ulta rakha hai (ikai wala digit pehle).
Dono numbers jodo aur jawab bhi isi ulte tareeke se list me lautao.

**Example 1**
```
Input:  l1 = 2->4->3, l2 = 5->6->4
Output: 7->0->8
Kyun:   asli number 342 aur 465. 342 + 465 = 807 -> ulta likho 7->0->8
        2+5 = 7, 4+6 = 10 (0, carry 1), 3+4+1 = 8
```

**Example 2**
```
Input:  l1 = 0, l2 = 0
Output: 0
Kyun:   0 + 0 = 0
```

**Example 3**
```
Input:  l1 = 9->9->9->9->9->9->9, l2 = 9->9->9->9
Output: 8->9->9->9->0->0->0->1
Kyun:   asli number 9999999 aur 9999. Jod = 10009998 -> ulta likho 8,9,9,9,0,0,0,1
        aakhri carry 1 ka naya node bana, isliye jawab 8 digit ka.
```

<details><summary>Jod ki tasveer (dry run ke baad khol)</summary>

```
   2 -> 4 -> 3      (padho ulta = 342)
 + 5 -> 6 -> 4      (padho ulta = 465)
 ---------------
   7 -> 0 -> 8      (padho ulta = 807)
       carry 1 agle node me
ikai pehle hai, isliye left se hi jodte chalo, carry daayi taraf jaata
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MERGE TWO ka bhai.
- Merge me nakli head + tail se naya list banaya tha. Yahan bhi wahi, bas har naye dabbe me kya daaloge?
- dono list khatam, par haath me abhi bhi kuch bacha ho to? copy pe 9->9 + 1 chala.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (dummy + tail upar MERGE TWO jaisa)
>
> ```diff
> a = 2 -> 4 -> 3,   b = 5 -> 6 -> 4               jawab  7 -> 0 -> 8   (342 + 465 = 807)
>
> int carry = 0;
>
> while (a != NULL || b != NULL || carry > 0)      carry bacha to bhi chalo:  99 + 1 me aakhri 1
>     int sum = 0;
>     if (a != nullptr)
>         sum += a->val;
>         a = a->next;
>     if (b != nullptr)                            yahi do line, b ke saath
>
>     sum += carry;                                7,   10,   3 + 4 + 1 = 8
>     tail->next = new Node(sum % 10);             7,   0,    8
>     tail = tail->next;
>     carry = sum / 10;                            0,   1,    0
>
> return dummy->next;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> a: [2]->[4]->[3]->NULL      (ulta padho = 342)
> b: [5]->[6]->[4]->NULL      (ulta padho = 465)
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 7->0->8.   342 + 465 = 807, ulta 7, 0, 8
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> shuru      dummy, tail = dummy, carry 0
> round 1    2 + 5 + 0 = 7      naya dabba 7
> round 2    4 + 6 + 0 = 10     dabbe me kya, haath me kya?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Round 2 me 10 aaya: dabbe me kaunsa digit daaloge aur agle round me kya le jaoge? Dono kis ginti se nikloge?
> 2. Round 3 ke baad a aur b dono khatam. Loop ki shart me kya-kya likhoge ki haath me carry bacha hota to wo bhi ek dabba banta?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **MERGE jaisa dummy + tail**, saath me `carry`. Jawab `dummy->next`.
> - **`sum % 10` dabbe me, `carry = sum / 10`** agle round me. Round 2: dabba 0, carry 1. Round 3: 3 + 4 + 1 = 8.
> - **`while (a != NULL || b != NULL || carry > 0)`:** list khatam, carry bacha -> ek aur dabba. a ya b NULL ho to uski jagah 0.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> while me sirf `l1 || l2` (bacha carry gum)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Add Two Numbers (LC-2)
> dummy + tail  (upar MERGE TWO jaisa),   int carry = 0;
> while (a != NULL || b != NULL || carry > 0) {
>     int sum = 0;
>     if (a != nullptr) {
>         sum += a->val;
>         a = a->next;
>     }
>     if (b != nullptr) {
>         sum += b->val;
>         b = b->next;
>     }
>     sum += carry;                                  (pichhle round ka carry)
>     tail->next = new Node(sum % 10);
>     tail = tail->next;
>     carry = sum / 10;
> }
> return dummy->next;
> ```
>
> </details>
>
> **CARRY KA JAAL (Add Two Numbers, LC-2):** while me sirf dono list dekhi, `carry > 0` chhoot gaya to?
>
> test case: a = 9 -> 9, b = 1   (99 + 1 = 100, sahi 0 -> 0 -> 1)
> ```
> round 1    9 + 1 + 0 = 10      node 0,  carry 1      b khatam
> round 2    9 + 0 + 1 = 10      node 0,  carry 1      a bhi khatam
> sirf a aur b dekha to loop yahin ruka   ->   0 -> 0   (GALAT)
> ```
>
> - Haath me kya reh gaya?
> - `carry > 0` bhi shart me ho to round 3 me kya bana?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - carry 1 reh gaya.
> - 0 + 0 + 1 = 1, ek aur node: 0 -> 0 -> 1. Isliye `|| carry > 0`.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *addTwoNumbers(Node *a, Node *b) {
    Node *dummy = new Node(0);              // dummy + tail (MERGE jaisa) + ek CARRY
    Node *tail = dummy;
    int carry = 0;
    while (a != NULL || b != NULL || carry > 0) {   // ★ || carry: 999 + 1 -> list khatam, carry 1 bacha
        int sum = 0;                                 //   -> ek aur node (leading 1)
        if (a != nullptr) {                 // a hai to jodo, a aage
            sum += a->val;
            a = a->next;
        }
        if (b != nullptr) {                 // b hai to jodo, b aage
            sum += b->val;
            b = b->next;
        }
        sum += carry;                       // pichhle step ka carry
        tail->next = new Node(sum % 10);    // digit jodo
        tail = tail->next;
        carry = sum / 10;                   // agle ke liye
    }
    return dummy->next;                     // dummy nakli, asli head uske next pe
}
```

</details>

**Milte-julte (mann ho to):** LC-445 Add Two Numbers II



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): SWAP PAIRS, prev / first / second / temp ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: prev, first, second, temp (aage wala) pakdo; second -> first -> temp, aur prev -> second.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ SWAP NODES IN PAIRS (LC-24)

**SAWAAL**

Linked list di hai. Har do paas-paas wale node ki jodi aapas me badal do.
Value nahi badalni, node ki jagah badalni hai.
Naya head lautao.

**Example 1**
```
Input:  head = 1->2->3->4->5
Output: 2->1->4->3->5
Kyun:   (1,2) -> 2,1 · (3,4) -> 4,3 · 5 akela, waise hi
```

**Example 2**
```
Input:  head = 1->2->3->4
Output: 2->1->4->3
Kyun:   (1,2) -> 2,1 · (3,4) -> 4,3. Koi akela nahi bacha.
```

**Example 3**
```
Input:  head = 1
Output: 1
Kyun:   ek hi node, jodi banti hi nahi, waise hi.
```

**Example 4**
```
Input:  head = khaali
Output: khaali
Kyun:   koi node nahi, badalne ko kuch nahi.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MERGE TWO ka bhai (nakli head).
- yahan head khud badal jaata hai (2 aage aata): nakli head kaise madad karega?
- ek jodi palatne me kitne teer badalne padenge, kis order me? copy pe 1->2->3->4.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> 1 -> 2 -> 3 -> 4                                 jawab  2 -> 1 -> 4 -> 3
>
> Node *dummy = new Node(0);
> Node *prev = dummy;                              prev = jodi se PEHLE wala
> prev->next = head;
> Node *first = head;
>
> while (prev->next != nullptr && first->next != nullptr)       poori jodi bachi ho
>     Node *second = first->next;                  first 1,  second 2
>     Node *temp = second->next;                   3 PEHLE bachao, warna gum
>
>     second->next = first;                        2 -> 1
>     first->next = temp;                          1 -> 3
>     prev->next = second;                         dummy -> 2
>
>     prev = first;                                1, ab jodi ka AAKHRI  (2 nahi)
>     first = temp;                                3, agli jodi
>
> return dummy->next;                              2
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> [1]->[2]->[3]->[4]->NULL
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2->1->4->3   (dabbe palatne hain, value nahi)
> ```
>
> **▸ CODE KI TARAH CHAL** (head khud badlega, 2 aage aayega, to aage nakli dabba [d])
>
> ```
> shuru          [d]->[1]->[2]->[3]->[4]     prev = jodi se PEHLE wala (d), first 1, second 2
> jodi (1, 2)    teen teer badalne:  2 -> 1,   1 -> 3,   d -> 2
> jodi ke baad   [d]->[2]->[1]->[3]->[4]     (3 bacha ke)
> jodi (3, 4)    iske PEHLE wala dabba kaun, jiska teer ab 4 pe jaaye?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Sabse pehle 2 -> 1 kar diya: ab 3 tak kaise pahunchoge, koi teer 3 pe bacha? To kya pehle bacha ke rakhna tha?
> 2. 2 ko prev maan liya to 2 -> 4: d se padh, list d->2->4->3, 1 kahan gaya? Agli jodi ke peeche ab kaun khada hai?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **dummy:** head khud badalta, to `prev = dummy` aage; jawab `dummy->next`.
> - **teer ka order:** `temp = second->next` PEHLE bachao -> `second->next = first` -> `first->next = temp` -> `prev->next = second`.
> - **advance:** `prev = first` (purana first, ab jodi ka aakhri), `first = temp`.
> - **`while (prev->next != nullptr && first->next != nullptr)`:** jodi (2 dabbe) bache tab tak.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `second->next = first` pehle, `temp` baad me · advance me `prev = second`
>
> - 17-Jul: dummy -> 1 -> 2 -> 3 -> 4 pe first->next = temp->next likhne laga (1 ko seedha 4 se) = agle pair ka kaam isi round me. Sahi: first->next = temp (1 -> 3); agle round ka prev->next = second khud 1 -> 4 karega.
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Swap Nodes in Pairs (LC-24)
> Node *dummy = new Node(0);
> Node *prev = dummy;
> prev->next = head;
> Node *first = head;
> while (prev->next != nullptr && first->next != nullptr) {      (poori jodi bachi ho tab tak)
>     Node *second = first->next;
>     Node *temp = second->next;                     (aage wala bacha lo)
>     second->next = first;                          (2 -> 1)
>     first->next = temp;                            (1 -> baaki list)
>     prev->next = second;                           (prev -> 2)
>     prev = first;                                  (purana first, ab jodi ka AAKHRI)
>     first = temp;                                  (agli jodi)
> }
> return dummy->next;
> ```
>
> </details>
>
> Copy pe likh: `dummy -> 1 -> 2 -> 3 -> 4`. Prev, first, second, temp ke teer kheench.
>
> **TEMP KA JAAL (Swap Pairs, LC-24):** `second->next = first` pehle kar diya, `temp` baad me pakda to?
>
> **Raasta:** `1 -> 2 -> 3 -> 4`, 2 pe ungli rakh.
>
> ```
> second->next = first       2 ka teer palat ke 1 pe
> temp = second->next        ab 2 ke teer pe chalo
> ```
>
> - temp me kaunsa node aaya?
> - 3 tak jaane wala koi teer bacha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1 aa gaya, chahiye tha 3.
> - Nahi, 3 gum. Isliye `temp = second->next` sabse PEHLE, teer uske baad.
>
> </details>
>
> **PREV KA JAAL (Swap Pairs, LC-24):** aage badhte waqt `prev = second` likha to?
>
> test case wahi 1 -> 2 -> 3 -> 4   (sahi 2 -> 1 -> 4 -> 3)
> ```
> pehli jodi ke baad         dummy -> 2 -> 1 -> 3 -> 4
> prev = second kiya         prev 2 pe
> doosri jodi me             2 ka teer seedha 4 pe
> nateeja                    dummy -> 2 -> 4 -> 3        1 gum   (GALAT)
> ```
>
> - Pehli jodi ke baad 3 ke theek PEHLE kaun khada hai?
> - prev wahan hota to 4 kiske peeche judta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1, yaani purana first.
> - 1 ke peeche: 2 -> 1 -> 4 -> 3, sahi. Isliye `prev = first;`
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: 1 -> 2 -> 3 -> 4</b> (chaaron ungli kahan, prev kahan pahuncha)</summary>
>
> ```
> KADAM 1    jodi 1: chaaron ungli rakho
>               dummy -> 1 -> 2 -> 3 -> 4 -> NULL
>                 ^      ^    ^    ^
>                prev  first  |   temp
>                           second
>
> KADAM 2    jodi 1: teen teer badlo
>            second->next = first      2 ka teer 1 pe
>            first->next = temp        1 ka teer 3 pe
>            prev->next = second       dummy ka teer 2 pe
>
>               dummy -> 2 -> 1 -> 3 -> 4 -> NULL
>                 ^           ^
>                prev       first
>
> KADAM 3    jodi 1 ho gayi: prev aur first aage
>               pehle                                   ab
>               dummy -> 2 -> 1 -> 3 -> 4 -> NULL       dummy -> 2 -> 1 -> 3 -> 4 -> NULL
>                 ^           ^                                       ^    ^
>                prev       first                                    prev  |
>                                                                        first
>            prev = purana first = 1,  first = temp = 3
>
> KADAM 4    jodi 2: chaaron ungli rakho
>               dummy -> 2 -> 1 -> 3 -> 4 -> NULL
>                             ^    ^    ^     ^
>                            prev  |  second temp
>                                first
>
> KADAM 5    jodi 2: teen teer badlo
>            second->next = first      4 ka teer 3 pe
>            first->next = temp        3 ka teer NULL pe
>            prev->next = second       1 ka teer 4 pe
>
>               dummy -> 2 -> 1 -> 4 -> 3 -> NULL
>                             ^         ^
>                            prev     first
>
> KADAM 6    jodi 2 ho gayi: prev aur first aage
>               pehle                                   ab
>               dummy -> 2 -> 1 -> 4 -> 3 -> NULL       dummy -> 2 -> 1 -> 4 -> 3 -> NULL
>                             ^         ^                                       ^     ^
>                            prev     first                                    prev first
>            prev = purana first = 3,  first = temp = NULL
>            prev->next = NULL, while khatam.  return dummy->next = 2
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *swapPairs(Node *head) {               // har do adjacent NODE ki jodi swap (values nahi, pointer)
    if (!head)
        return nullptr;                     // khaali list: swap ko kuch nahi
    Node *dummy = new Node(0);              // dummy: head bhi badlega, usse pehle ek node chahiye
    Node *prev = dummy;                     // prev = jodi se PEHLE wala (pehli jodi ke pehle = dummy)
    prev->next = head;
    Node *first = head;
    while (prev->next != nullptr && first->next != nullptr) {   // jodi (2 node) bache tab tak
        Node *second = first->next;         //   (pehle prev->next, warna NULL->next)
        Node *temp = second->next;          // ★ BACHA lo, warna agli line me gum
        second->next = first;               // 2 -> 1
        first->next = temp;                 // 1 -> baaki list
        prev->next = second;                // prev -> 2 (= is jodi ka naya head)
        prev = first;                       // ★ ADVANCE: prev = purana first (ab jodi ka aakhri). prev = second kiya to 1->2->3->4 pe 2 -> 4 judta: d->2->4->3, 1 gum
        first = temp;                       //   first = agli jodi ka pehla
    }                                       // har iteration SIRF ek jodi; rewire ORDER + temp = crux
    return dummy->next;                     // naya head = pehli jodi ka second
}
```

</details>

**Milte-julte (mann ho to):** LC-25 Reverse Nodes in k-Group (k = 2 wala yahi)



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: REVERSE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 2 sawaal EK HI PARIVAAR ke: Reverse Linked List (LC-206) -> Reverse Nodes in k-Group (LC-25).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ REVERSE LINKED LIST (LC-206)

**SAWAAL**

Linked list ka head diya hai.
Poori list ulti karo aur naya head lautao.

**Example 1**
```
Input:  head = 1->2->3->4->5
Output: 5->4->3->2->1
Kyun:   har node ka teer ulta, purana aakhri (5) naya head
```

**Example 2**
```
Input:  head = 1->2
Output: 2->1
Kyun:   2 ka teer 1 ki taraf, 1 ka teer NULL. Naya head 2.
```

**Example 3**
```
Input:  head = khaali
Output: khaali
Kyun:   ulta karne ko koi node nahi.
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> 1 -> 2 -> 3 -> 4 -> 5                            jawab  5 -> 4 -> 3 -> 2 -> 1
>
> Node *prev = NULL;
> Node *curr = head;
> Node *nextt = head;
>
> while (curr != NULL)                             curr 1 pe:
>     nextt = curr->next;                          2 PEHLE pakdo, warna gum
>     curr->next = prev;                           1 ka teer ulta: NULL pe
>     prev = curr;                                 1
>     curr = nextt;                                2
>
> return prev;                                     curr NULL pe ruka, prev 5 pe = naya head
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> NULL   [1]->[2]->[3]->[4]->[5]->NULL
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 5->4->3->2->1->NULL,  naya head 5
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> shuru      prev NULL    curr 1
> round 1    1 ka teer palta:   NULL <- 1        2 wala teer gaya. Ab 2 tak kaise?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Teer palatne se PEHLE 2 ko kaun pakde? Ek round me kaunsi chaar line, kis order me?
> 2. Round 5 ke baad curr aur prev kahan khade hain? Naya head 5 kis ungli ke neeche hai, kise lautaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **3 ungli:** `prev = NULL`, `curr = head`, `nextt`.
> - **har round:** `nextt = curr->next` (pehle bachao) -> `curr->next = prev` -> `prev = curr` -> `curr = nextt`.
> - **`return prev`:** curr NULL pe ruka, prev 5 pe = naya head.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `curr->next = prev` pehle, `nextt` baad me · `return curr`
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Dhaancha = Reverse Linked List (tera hi code). Teen ungli: prev, curr, nextt. (khol)</summary>
>
> ```
> Node *prev = NULL;
> Node *curr = head;
> while (curr != NULL) {
>     nextt = curr->next;                            (aage wala bacha lo)
>     curr->next = prev;                             (teer ULTA)
>     prev = curr;
>     curr = nextt;
> }
> return prev;
> ```
>
> </details>
>
> **NEXTT KA JAAL (Reverse Linked List, LC-206):** `curr->next = prev` pehle kiya, `nextt` baad me to? Aur aakhir me `return curr` likha to?
>
> **Raasta:** `1 -> 2 -> 3`.
>
> - 1 ka teer NULL ki taraf palat, `nextt` pakde bina. Ab 2 tak kaise jaaoge?
> - Loop ruka tab curr kahan khada hai?
> - Aur prev kahan?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi jaa sakte, 2 gum. Isliye `nextt = curr->next` sabse PEHLE.
> - curr NULL pe.
> - prev 3 pe = naya head. Isliye `return prev`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: 1 -> 2 -> 3</b> (Reverse: ek-ek teer ulta, prev aur curr kahan)</summary>
>
> ```
> KADAM 1    shuru
>               NULL    1 -> 2 -> 3 -> NULL
>                ^      ^
>               prev   curr
>
> KADAM 2    round 1
>            nextt = curr->next = 2           (bacha liya)
>            curr->next = prev           1 ka teer ab NULL pe
>            prev = 1, curr = 2
>
>               pehle                             ab
>               NULL    1 -> 2 -> 3 -> NULL       NULL <- 1    2 -> 3 -> NULL
>                ^      ^                                 ^    ^
>               prev   curr                              prev curr
>
> KADAM 3    round 2
>            nextt = curr->next = 3           (bacha liya)
>            curr->next = prev           2 ka teer ab 1 pe
>            prev = 2, curr = 3
>
>               pehle                             ab
>               NULL <- 1    2 -> 3 -> NULL       NULL <- 1 <- 2    3 -> NULL
>                       ^    ^                                 ^    ^
>                      prev curr                              prev curr
>
> KADAM 4    round 3
>            nextt = curr->next = NULL           (bacha liya)
>            curr->next = prev           3 ka teer ab 2 pe
>            prev = 3, curr = NULL
>
>               pehle                             ab
>               NULL <- 1 <- 2    3 -> NULL       NULL <- 1 <- 2 <- 3    NULL
>                            ^    ^                                 ^     ^
>                           prev curr                              prev  curr
>
> KADAM 5    curr NULL, while khatam
>            return prev = 3         naya head: 3 -> 2 -> 1 -> NULL
> ```
>
> </details>
>
> <details><summary>Ab k-Group me kya badla (khol)</summary>
>
> ```
> Reverse Nodes in k-Group (LC-25)                   <- upar wala, bas k tak, phir baaki ko recursion
>     while (currNode && countNode < k) {            (ALAG ungli currNode, head se: pehle GINO)
>         currNode = currNode->next;
>         countNode++;
>     }
>     if (countNode != k)
>         return head;                               (k se kam bache, waise hi)
>     while (curr && count < k) {
>         ... upar wala hi ...
>         count++;
>     }
>     if (nextt != NULL)
>         head->next = reverseKGroup(nextt, k);      (head ab tukde ka AAKHRI, agle tukde se jodo)
>     return prev;
> ```
>
> </details>
>
> **GINTI KA JAAL (Reverse Nodes in k-Group, LC-25):** bina gine ulta shuru kar diya to?
>
> test case: 1 -> 2 -> 3 -> 4 -> 5, k = 3   (sahi 3 -> 2 -> 1 -> 4 -> 5)
> ```
> bina gine ulta kiya:   3 -> 2 -> 1 -> 5 -> 4   (GALAT)
> ```
> 4 aur 5 sirf do the, phir bhi ulte ho gaye.
>
> **JODNE KA JAAL (Reverse Nodes in k-Group, LC-25):** agle tukde se galat jagah joda to?
>
> **Raasta:** Arpan bhai, copy pe likh: `1 -> 2 -> 3 -> 4 -> 5`, k = 3. Ek-ek node ghuma ke 3, 2, 1 bana (yahi pehle kiya tha).
>
> - `curr` ko kahan rokna hai?
> - 1 ka `next` kahan jaayega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> round 1     1 -> NULL                  curr 2 pe
> round 2     2 -> 1 -> NULL             curr 3 pe
> round 3     3 -> 2 -> 1 -> NULL        curr 4 pe, count 3, ruko
> ```
>
> - 3 node ghoom gaye to ruko (`count < k`). curr 4 pe khada hai.
> - 1 = purana head, ab apne tukde ka AAKHRI. Wo agle tukde se judega: `head->next = reverseKGroup(nextt, k);`
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *reverseList(Node *head) {
    Node *prev = NULL;                      // prev=NULL: purana head naya tail, uska next NULL
    Node *curr = head;
    Node *nextt = head;
    while (curr != NULL) {
        nextt = curr->next;                 // ★ nextt pehle BACHAO: link ulta karte hi aage ka raasta gum
        curr->next = prev;                  // curr ka link ULTA (-> prev)
        prev = curr;                        // dono aage
        curr = nextt;
    }
    return prev;                            // ★ curr NULL pe ruka, prev = aakhri node = naya head
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal REVERSE NODES IN K-GROUP (LC-25) me. Yahi code copy kar, bas:
> ```
> pehle GINO          k node hain? nahi to return head, waise hi
> while (curr)        ki jagah     while (curr && count < k),  andar count++
> while ke baad       head->next = reverseKGroup(nextt, k)      head ab is tukde ka AAKHRI node
> ```

**Milte-julte (mann ho to):** LC-92 Reverse Linked List II



<br>

<p align="center">████████████████</p>

<br>

### ▸ REVERSE NODES IN K-GROUP (LC-25)

**SAWAAL**

Linked list aur ek number k diya hai.
Har k node ke group ko ulta karo (node badalne hain, value nahi).
Aakhir me k se kam node bachein to unhe waise hi chhod do.

**Example 1**
```
Input:  head = 1->2->3->4->5, k = 3
Output: 3->2->1->4->5
Kyun:   pehla group 1,2,3 -> 3,2,1 · bache 4,5 sirf 2 (< 3) -> waise hi
```

**Example 2**
```
Input:  head = 1->2->3->4->5, k = 2
Output: 2->1->4->3->5
Kyun:   group 1,2 -> 2,1 · group 3,4 -> 4,3 · bacha 5 akela (< 2) -> waise hi
```

**Example 3**
```
Input:  head = 1->2, k = 2
Output: 2->1
Kyun:   poori list hi ek group (1,2) -> 2,1. Kuch nahi bacha.
```

<details><summary>VISUAL (k=2) (dry run ke baad khol)</summary>

k=2 liya taaki do group + bacha hua dikhe

```
VISUAL ( 1 -> 2 -> 3 -> 4 -> 5 ,  k=2 ):
   GRP1 [1,2]:  1 -> 2 -> (3 4 5)
        rev ->  2 -> 1          (prev=2 = NAYA HEAD ,  1 = TAIL)
        1(TAIL) -> reverseKGroup(3 4 5)     [RECURSE baaki pe]
   GRP2 [3,4]:  3 -> 4 -> (5)
        rev ->  4 -> 3          (3 = TAIL)
        3(TAIL) -> reverseKGroup(5)
   GRP3 [5]:    count=1 < 2 -> return 5      (leftover, waise hi)
   JODO:  2 -> 1 -> 4 -> 3 -> 5
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar REVERSE ka bhai (aur SWAP PAIRS = k 2 wala).
- Reverse me poori list ulti ki thi; yahan sirf k ka tukda. Kitne ulte karoge, aur ulte tukde ko agle tukde se kaun jodega?
- k se kam bache to? copy pe 1->2->3->4->5, k=3.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala REVERSE copy kar, sirf k node tak, bas ye badla
>
> ```diff
> 1 -> 2 -> 3 -> 4 -> 5,  k = 2                    jawab  2 -> 1 -> 4 -> 3 -> 5
>
> while (currNode && countNode < k)                pehle GINO, alag ungli currNode = head se
>     currNode = currNode->next;
>     countNode++;
>
> if (countNode != k)                              5 akela: 1 != 2
>     return head;                                 waise hi
>
> while (curr && count < k)                        upar wali chaar line, count++ ke saath
>                                                  2 -> 1,   nextt 3 pe
>
> if (nextt != NULL)
>     head->next = reverseKGroup(nextt, k);        head = 1, tukde ka AAKHRI:  1 -> (4 -> 3 -> 5)
>
> return prev;                                     2, tukde ka naya head
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> [1]->[2]->[3]->[4]->[5]->NULL      k = 2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2->1->4->3->5.   (1, 2) ulta, (3, 4) ulta, 5 akela waise hi
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> call 1 (head 1)   gino 1, 2 = poore 2     ulta: 2 -> 1      1 ab tukde ka aakhri
> call 2 (head 3)   gino 3, 4 = poore 2     ulta: 4 -> 3
> call 3 (head 5)   gino sirf 5 = 1 < 2     -> ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. call 3 me sirf 5 bacha: ulta karoge? Ulta shuru karne se PEHLE kya pata hona chahiye, aur kam nikle to kya lautaoge?
> 2. call 1 ke baad 1 ka teer kahan? Baaki ka jawab (4->3->5) 1 ke peeche kaun jodega, aur call 1 kise lautayega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **pehle k gino:** k se kam -> `return head` (waise hi).
> - **REVERSE ka 3-pointer, sirf k baar:** `while (curr && count < k)`.
> - **stitch:** `head` ab tukde ka aakhri -> `head->next = reverseKGroup(nextt, k)`. `return prev` = tukde ka naya head.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> bina gine ulta shuru · recurse / stitch galat jagah
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *reverseKGroup(Node *head, int k) {
    if (head == NULL)
        return NULL;
    int countNode = 0;
    Node *currNode = head;
    while (currNode && countNode < k) {     // ★ (1) count-FIRST: pehle k node GINO
        currNode = currNode->next;
        countNode++;
    }
    if (countNode != k)
        return head;                        // k se kam bache (leftover) -> waise hi
    int count = 0;
    Node *prev = NULL;
    Node *curr = head;
    Node *nextt = NULL;
    while (curr && count < k) {             // (2) 3-pointer se sirf k node ulte
        nextt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextt;
        count++;
    }
    if (nextt != NULL)                      // (3) head ab is group ka TAIL -> baaki pe RECURSE + stitch
        head->next = reverseKGroup(nextt, k);   // ★ nextt = agle group ka head
    return prev;                            // prev = is group ka naya head
}
```

</details>

**Milte-julte (mann ho to):** LC-24 Swap Nodes in Pairs · LC-92 Reverse Linked List II



<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: REVERSE  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): COPY RANDOM POINTER, HASHMAP-AS-GLUE (map<old*, new*> = purane node ko naye se jodne wala gond; LRU me bhi) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: pass 1 me har node ka naya bana ke mp[curr] me rakho, pass 2 me random = mp[curr->random].** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ COPY LIST WITH RANDOM POINTER (LC-138)

**SAWAAL**

Linked list ke har node me val, next aur ek random pointer hai (kisi bhi node pe ya NULL).
Iski poori nayi copy (deep copy) banao.
Copy ke random pointer copy wale node pe hi hone chahiye, purani list pe nahi.

**Example 1**
```
Input:  vals = [7,13,11,10,1], random index = [-1,0,4,2,0]
Output: naye node, wahi structure
Kyun:   index  :  0   1   2   3   4
        val    :  7  13  11  10   1
        random : -1   0   4   2   0
        copy ke 13 ka random copy wale 7 pe (original 7 pe nahi) · 7 ka random NULL hi
```

**Example 2**
```
Input:  [[1,1],[2,1]]   (har jodi = [val, random index])
Output: nayi copy, wahi dhaancha
Kyun:   1 ka random index 1 = node 2, aur 2 ka random bhi index 1 = khud 2.
        copy me bhi naye 1 ka random naye 2 pe, naye 2 ka random naye 2 pe.
```

**Example 3**
```
Input:  khaali
Output: khaali
Kyun:   copy karne ko koi node nahi.
```

<details><summary>SAAR (dry run ke baad khol)</summary>

```
VISUAL ( [x]=node · -> next · ~> random ):
  ORIG:  [7] -> [13] -> [11] -> [10] -> [1]
  rand:   7~>NULL   13~>7   11~>1   10~>11   1~>7      (random kahin bhi)
  mp (clone ka pata):  7=>7'   13=>13'   11=>11'   10=>10'   1=>1'

  PASS 1 (har orig ka clone + next jodo; ~> abhi KHAALI):
  COPY:  [7']-> [13']-> [11']-> [10']-> [1']

  PASS 2 (orig se rand padho -> UPAR mp me dekho -> naya utha ke copy pe lagao):
    13' ~>  mp[ 13.rand=7 ]  = 7'         (orig-7 ka naya = 7')
    11' ~>  mp[ 11.rand=1 ]  = 1'
    10' ~>  mp[ 10.rand=11]  = 11'
     1' ~>  mp[ 1.rand=7  ]  = 7'
     7' ~>  NULL
  => saare copy-random COPY ke andar (original pe nahi) = DEEP
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> 7 -> 13 -> 11 -> 10 -> 1                         random:  7 NULL,  13 ka 7,  11 ka 1,  10 ka 11,  1 ka 7
>
> unordered_map<Node *, Node *> mp;                purana -> uska naya
>
> PASS 1,  while (curr)                            saare naye banao + next jodo
>     Node *temp = new Node(curr->val);
>     mp[curr] = temp;                             7 -> 7'
>     if (newHead == NULL)
>         newHead = temp;                          pehla naya = 7'
>         prev = newHead;
>     else
>         prev->next = temp;                       7' -> 13'
>         prev = temp;
>     curr = curr->next;
>
> PASS 2                                           random AAGE bhi ho sakta (11 ka 1), isliye alag pass
> curr = head;
> -currRand ko shuru karna bhool gaya              FISLA: curr 7 pe laut aaya, currRand 7' pe rakha hi nahi (17-Dec)
> Node *currRand = newHead;
>
> while (curr)
>     if (curr->random == NULL)
>         currRand->random = NULL;                 7'
>     else
>         currRand->random = mp[curr->random];     13:  purane ka random 7,  mp[7] = 7'
>     curr = curr->next;
>     currRand = currRand->next;                   dono saath
>
> return newHead;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (`->` = next, `~>` = random, alag rang se)
>
> ```
> [7]->[13]->[11]->[10]->[1]->NULL
> random:  7~>NULL   13~>7   11~>1   10~>11   1~>7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 7'->13'->11'->10'->1'
> random 7'~>NULL, 13'~>7', 11'~>1', 10'~>11', 1'~>7'.   saare teer naye dabbon pe
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> dabba 7    naya 7' bana                  7 ka random NULL   -> 7' ~> NULL
> dabba 13   naya 13', 7'->13'            13 ka random 7     -> 13' ~> 7'.  7' kahan se uthaun?
> dabba 11   naya 11', 13'->11'           11 ka random 1     -> 1' to abhi bana hi nahi!
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Purane 7 se naya 7' kaise dhoondhoge? Kaunsa DS "purana -> naya" yaad rakhe?
> 2. 11 pe 1' bana hi nahi tha. To random kab lagaoge, isi chakkar me ya alag? Aur random kiska padhoge, purane 11 ka ya naye 11' ka?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`unordered_map<Node *, Node *> mp`:** purana -> naya. Ye hi gond hai.
> - **pass 1:** har purane ka naya + next jodo + `mp[curr] = temp`. Random abhi nahi (1' bana hi nahi).
> - **pass 2:** `currRand->random = mp[curr->random]`: PURANE ka random padho, uska naya lagao. NULL to NULL.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `mp[currRand->random]` · 1 pass me next aur random dono
>
> - 17-Dec REDO_2: pass 2 me `currRand` ko `newHead` se shuru karna bhoola.
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Copy List with Random Pointer (LC-138)
> unordered_map<Node *, Node *> mp;                  (GOND: purana -> uska naya)
>
> pass 1 (saare naye banao + next jodo),   curr = head:
>     Node *temp = new Node(curr->val);
>     mp[curr] = temp;
>     pehla naya node     ->  newHead = temp;
>     uske baad wale      ->  prev->next = temp;
>     prev = temp;
>     curr = curr->next;
>
> pass 2 (purani aur nayi list saath-saath chalo):
>     curr = head;                                   (purani, shuru se)
>     Node *currRand = newHead;                      (nayi, shuru se)
>     while (curr) me:
>     curr->random NULL   ->  currRand->random = NULL;
>     warna               ->  currRand->random = mp[curr->random];      (purane ka random, uska NAYA)
>     curr aur currRand dono ek kadam aage
>
> return newHead;
> ```
>
> </details>
>
> **2 pass KYUN:** random AAGE wale node pe bhi ho sakta hai, jo pass 1 me abhi bana hi nahi. Pehle saare naye bana lo, phir random jodo.
>
> Copy pe likh: purane dabbe ek line, neeche naye dabbe. Har purane se uske naye tak dotted teer = map.
> ```
> [7]  ->  [13]  ->  [11]  ->  [10]  ->  [1]          13 ka random = 7
>  :         :         :         :        :           (: = mp)
> [7'] ->  [13'] ->  [11'] ->  [10'] ->  [1']         13' ka random = mp[7] = 7'
> ```
>
> **KISKA RANDOM PADHUN (Copy Random Pointer, LC-138):** `mp[currRand->random]` likha to?
>
> **Raasta:** tasveer me ek ungli 13 pe, ek 13' pe rakh.
>
> - Pass 1 ke baad kiska random teer bana hua hai, 13 ka ya 13' ka?
> - To `currRand->random` ne kya padha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sirf 13 ka.
> - 13' ka random abhi khaali hai, wahi to bharna hai. Isliye purane se padho: `mp[curr->random]`.
>
> </details>
>
> **PASS 2 KA JAAL (Copy Random Pointer, LC-138):** `currRand` ko shuru karna bhoole to?
>
> **Raasta:** tasveer me dono line ke pehle dabbe pe ungli rakh: 7 aur 7'.
>
> - Pass 1 khatam hua to curr kahan khada hai?
> - Pass 2 me curr 7 pe hai. currRand kahan hona chahiye?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - NULL pe. Isliye pehle `curr = head;`
> - 7' pe, taaki dono saath chalein: `Node *currRand = newHead;`
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
Node *copyRandomList(Node *head) {
    if (head == NULL)
        return NULL;
    unordered_map<Node *, Node *> mp;       // ★ old -> new: pass-2 me random ka naya node yahin se
    Node *curr = head;
    Node *prev = NULL;
    Node *newHead = NULL;
    while (curr) {                          // PASS 1: clone + next + map
        Node *temp = new Node(curr->val);
        mp[curr] = temp;                    // 7 => 7'
        if (newHead == NULL) {              // pehla clone = naya head, peeche jodne ko koi nahi
            newHead = temp;
            prev = newHead;
        }
        else {
            prev->next = temp;              // pehle prev->next pe jodo, phir prev aage
            prev = temp;
        }
        curr = curr->next;
    }
    curr = head;                            // PASS 2: random set; dono list shuru se, same position
    Node *currRand = newHead;
    while (curr) {
        if (curr->random == NULL)
            currRand->random = NULL;        // random NULL to NULL
        else
            currRand->random = mp[curr->random];   // ★ ORIGINAL ka random padho (curr), uska NAYA copy
        curr = curr->next;                  //   copy (currRand) se padhte to abhi NULL hota
        currRand = currRand->next;          // dono saath aage
    }
    return newHead;
}   // O(1) space alt = interleave A->A'->B->B' clone (optional, code nahi)
```

</details>

**Milte-julte (mann ho to):** LC-133 Clone Graph (wahi purana -> naya ka map)





<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): REORDER LIST, stack se peechhe wale beech me ghusao ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: saare node stack me, phir size / 2 baar top nikaal ke curr aur curr->next ke beech ghusao; ant me curr->next = NULL.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ REORDER LIST (LC-143)

**SAWAAL**

List di hai L0 -> L1 -> ... -> Ln.
Use L0 -> Ln -> L1 -> Ln-1 -> ... banao (node idhar-udhar karne hain, value nahi).
Kuch lautana nahi.

**Example 1**
```
Input:  head = 1->2->3->4
Output: 1->4->2->3
Kyun:   aage se ek, peeche se ek, baari-baari: 1 (aage), 4 (peeche), 2 (aage), 3 (peeche).
```

**Example 2**
```
Input:  head = 1->2->3->4->5
Output: 1->5->2->4->3
Kyun:   1 (aage), 5 (peeche), 2 (aage), 4 (peeche), beech ka 3 aakhir me.
```

<details><summary>DRY RUN (1 -> 2 -> 3 -> 4) (dry run ke baad khol)</summary>

```
SHURU

   list:     1 -> 2 -> 3 -> 4
   answer:   1 -> 4 -> 2 -> 3

   saare node stack me daale:

        | 4 |  <- top
        | 3 |
        | 2 |
        | 1 |
        +---+

   size = 4,  K = 4 / 2 = 2   (sirf aage ke 1, 2 pe chalna; 4, 3 top ban ke chipkenge)



CHAKKAR 1   (curr = 1)

   answer me 1 ke baad 4 chahiye.  4 kahan milega?  stack ke top pe.

   topNode = st.top() = 4,  pop      stack:  | 3 |
                                             | 2 |
                                             | 1 |

   temp = curr->next = 2             1 ka purana agla bacha liya

   curr->next = topNode              1 -> 4

   topNode->next = temp              4 -> 2

   list:   1 -> 4 -> 2 -> 3 -> (wapas 4)      3 abhi purane 4 pe hai

   curr = temp = 2



CHAKKAR 2   (curr = 2)

   answer me 2 ke baad 3 chahiye.  3 kahan milega?  stack ke top pe.

   topNode = st.top() = 3,  pop      stack:  | 2 |
                                             | 1 |

   temp = curr->next = 3             2 ka agla 3 hi tha

   curr->next = topNode              2 -> 3

   topNode->next = temp              3 -> 3   (3 ka purana "4 wala" hata, ab khud pe)

   list:   1 -> 4 -> 2 -> 3 --+
                          ^   |
                          +---+       3 gol gol ghoom raha

   curr = temp = 3



AAKHIR   (K khatam)

   curr->next = NULL                 3 -> NULL   (gol ghoomna band)

   list:   1 -> 4 -> 2 -> 3 -> NULL   =  answer
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar PALINDROME ka bhai.
- wahan bhi peeche se padhna tha. Yahan aage se ek, peeche se ek, baari-baari: peeche wale node kaise milenge?
- kitne node jodne ke baad rukoge? copy pe 1->2->3->4 aur 1->2->3->4->5 dono.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> 1 -> 2 -> 3 -> 4                                 jawab  1 -> 4 -> 2 -> 3
>
> saare node stack me, size gino                   top 4,  size 4
> int K = size / 2;                                2
> curr = head;
>
> while (K--)                                      round 1:
>     Node *topNode = st.top();                    4
>     st.pop();
>     Node *temp = curr->next;                     2 bacha lo
>     curr->next = topNode;                        1 -> 4
>     topNode->next = temp;                        4 -> 2
>     curr = temp;                                 2
>
> -ye aakhri line bhool gaya tha                   FISLA: round 2 ke baad 3 -> 3, list gol ghoomti rahi (30-Nov)
> curr->next = NULL;                               loop ke BAAD:  3 -> NULL
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> [1]->[2]->[3]->[4]->NULL
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 1->4->2->3.   aage se ek, peeche se ek, baari-baari
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> stack me saare:  1 2 3 4  (top 4)       size 4,  curr 1
>
> round 1   top 4 nikala                  stack: 1 2 3
>           temp = curr ka next = 2       (2 bacha liya)
>           1 -> 4
>           4 -> 2
>           curr = 2                      list: 1 -> 4 -> 2 -> 3      (3 ka teer abhi bhi 4 pe)
> round 2   curr 2, top 3                 -> khud chala
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Round 2 khud chala (curr 2, top 3). Kitne round chalane hain, size 4 se kaise nikaaloge?
> 2. Round khatam hone pe 3 ka teer kahan hai? Head se padho to kab rukte ho? Aakhri dabbe ke liye kya likhna padega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **peeche wale = stack ka top:** saare `st.push(curr)`, `K = size / 2` round.
> - **har round:** `topNode = st.top()`, pop, `temp = curr->next`, `curr->next = topNode`, `topNode->next = temp`, `curr = temp`.
> - **ant me `curr->next = NULL`:** warna round 2 ke baad 3 -> 3, list gol ghoomti.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> loop ke baad `curr->next = NULL` bhool gaya
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Reorder List (LC-143)
> if (head == NULL)
>     return;                                        (khaali list)
> saare node stack me                                (top = AAKHRI node)
> int K = size / 2;
> curr = head;
> while (K--) {
>     Node *topNode = st.top();
>     st.pop();
>     Node *temp = curr->next;                       (aage wala bacha lo)
>     curr->next = topNode;
>     topNode->next = temp;                          (topNode dono ke BEECH baith gaya)
>     curr = temp;
> }
> curr->next = NULL;                                 (loop ke BAAD, ek baar)
> ```
>
> </details>
>
> **AAKHRI TEER KA JAAL (Reorder List, LC-143):** loop ke baad ki EK line `curr->next = NULL;` bhool gaye to?
>
> test case: 1 -> 2 -> 3 -> 4,  K = 2   (sahi 1 -> 4 -> 2 -> 3)
> ```
> round 1    curr 1, top 4, temp 2       1 -> 4 -> 2         curr = 2
> round 2    curr 2, top 3, temp 3       2 -> 3,  3 -> 3     curr = 3      (3 ka teer KHUD pe)
> list:   1 -> 4 -> 2 -> 3 -> 3 -> 3 ...   gol ghoom rahi, kabhi khatam nahi
> ```
>
> - K round ke baad curr kahan khada hai?
> - `curr->next = NULL;` lagayi to list kya bani?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 3 pe, wahi jiska teer khud pe hai.
> - 3 ka teer NULL pe: `1 -> 4 -> 2 -> 3`. Sahi.
>
> </details>
>
> **Arpan bhai, copy pe likh:** `1 -> 2 -> 3 -> 4 -> 5`. Stack bana (neeche 1, upar 5).
>
> - K kitna?
> - 5 kahan ghusa, phir 4 kahan?
> - Ant me kaunsa node NULL pe?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - K = 5 / 2 = 2.
> - 5 gaya 1 aur 2 ke beech. Phir 4 gaya 2 aur 3 ke beech.
> - 3 NULL pe: `1 -> 5 -> 2 -> 4 -> 3`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: 1 -> 2 -> 3 -> 4 -> 5</b> (topNode kahan ghusa, curr kahan pahuncha)</summary>
>
> ```
> KADAM 1    stack bana, curr head pe
>               1 -> 2 -> 3 -> 4 -> 5 -> NULL
>               ^
>              curr
>            stack (upar se):  5 4 3 2 1
>            K = 5 / 2 = 2
>
> KADAM 2    round 1: ungliyan rakho
>               1 -> 2 -> 3 -> 4 -> 5 -> NULL
>               ^    ^              ^
>              curr temp         topNode
>            stack me bacha:  4 3 2 1
>
> KADAM 3    round 1: 5 ko 1 aur 2 ke beech ghusao
>            curr->next = topNode      1 ka teer 5 pe
>            topNode->next = temp      5 ka teer 2 pe
>
>               pehle                                    ab curr = temp
>               1 -> 5 -> 2 -> 3 -> 4 -> (wapas 5)       1 -> 5 -> 2 -> 3 -> 4 -> (wapas 5)
>               ^                                                  ^
>              curr                                               curr
>
> KADAM 4    round 2: ungliyan rakho
>               1 -> 5 -> 2 -> 3 -> 4 -> (wapas 5)
>                         ^    ^    ^
>                        curr temp  |
>                                topNode
>            stack me bacha:  3 2 1
>
> KADAM 5    round 2: 4 ko 2 aur 3 ke beech ghusao
>            curr->next = topNode      2 ka teer 4 pe
>            topNode->next = temp      4 ka teer 3 pe
>
>               pehle                                    ab curr = temp
>               1 -> 5 -> 2 -> 4 -> 3 -> (wapas 4)       1 -> 5 -> 2 -> 4 -> 3 -> (wapas 4)
>                         ^                                                  ^
>                        curr                                               curr
>
> KADAM 6    K round ho gaye, aakhri teer
>            3 ka teer abhi bhi 4 pe hai, list gol ghoom rahi
>
>               pehle                                    curr->next = NULL
>               1 -> 5 -> 2 -> 4 -> 3 -> (wapas 4)       1 -> 5 -> 2 -> 4 -> 3 -> NULL
>                                   ^                                        ^
>                                  curr                                     curr
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
void reorderList(Node *head)
{
    if (head == NULL)
        return;

    stack<Node *> st;
    Node *curr = head;
    int size = 0;
    while (curr != NULL)
    {
        st.push(curr);
        size++;
        curr = curr->next;
    }

    // 1->2->3->4 stack me daalo and copy pe likho, apne aap pata chal jaayega kya karna hai
    int K = size / 2;
    curr = head;
    while (K--)
    {
        Node *topNode = st.top();
        st.pop();

        Node *temp = curr->next;
        curr->next = topNode;
        topNode->next = temp;
        curr = temp;
    }
    curr->next = NULL;        // ★ ye na ho to list gol ghoomti rehti (dry run me 3 -> 3)
}
```

</details>

**Milte-julte (mann ho to):** LC-234 Palindrome Linked List
