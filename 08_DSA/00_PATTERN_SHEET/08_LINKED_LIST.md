## PATTERN 8 — LINKED LIST


> [!IMPORTANT]
> **BROAD IDEA:** pointer manipulation. 3 broad-trick: FAST/SLOW · REVERSE (3-pointer) · DUMMY node.
>
> **KAB:** node / next diya · middle · cycle · ulta karo · nth from end · do list jodo

> [!WARNING]
> **★ DHYAAN:** jodna / hatana -> DUMMY node (head bhi badal sakta)

> [!WARNING]
> **★ EDGE (fast-slow):** loop ka SHURU chahiye -> milne ke baad slow ko HEAD pe, dono 1-1 step.
>
> sirf "loop hai ya nahi" poocha to ye step nahi chahiye.

### LOOP-CONDITION (while me kya likhun)

> [!IMPORTANT]
> **LOOP-CONDITION (while me kya likhun) -- ek sawaal: aakhri node ka bhi kaam hai, ya sirf uske NEXT ko dekhna?**
>
> **★ PEHLE SOCHO: curr ko ROKNA KAHAN hai?** (Arpan, k-group REDO_2)
> - **Rokna hi nahi, bas ginna / har node chhoona** -> `while (curr != NULL)`, aage badhte jao. Yahan `curr->next` pe roka
>   to aakhri node (1->2->3->4->5 me 5) gina hi nahi jaayega. k-group me pehle k node ginte waqt yahi.
> - **Bilkul AAKHRI node PE rukna hai** (tail pakad ke aage jodna) -> `while (curr->next != NULL)`, curr aakhri node pe khada milega.

```
     while (curr != NULL)        // har node ka apna kaam (get / remove / count / print) -> ZYADATAR yahi
     while (curr->next != NULL)  // curr ka NEXT dekhna, ya aakhri node PE rukna (tail pakad ke aage jodna)
     // A->B->NULL: curr!=NULL B tak jaake B ka kaam karta; curr->next!=NULL B se pehle ruk jaata
```

**★ YAHAN NAHI MILEGI:** merge K sorted lists -> PATTERN 14 (HEAP)
node/list dikhta hai, par asli kaam MIN-HEAP of current heads ka hai
(jodne ka engine — dummy + tail — wahi hai jo merge-TWO me hai)



████████████████████████████████████████████████

#### ── FAMILY: FAST/SLOW (slow 1 kadam, fast 2 kadam ya gap; middle / cycle / palindrome / nth-from-end) ──

### ▸ MIDDLE OF LIST  = FAST/SLOW ka BASE (slow 1, fast 2)

**SAWAAL** Linked list ka head diya hai. Beech wala node lautao. Agar list ki lambai even hai aur do beech wale node hain, to doosra wala lautao.

- **e.g.** `1->2->3->4->5->6 -> 4`
- **kyun:** 6 node me beech ke do 3 aur 4 -> doosra = 4 (odd 1->2->3->4->5 hota to 3)

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 1->2->3->4->5 aur 1->2->3->4: dono ke dabbe + NULL banao, ek ungli 1 kadam, doosri 2 kadam, dono head se
> - tez wali jab aage na badh sake tab ruko: dheemi kahan khadi? 4 wali list me beech ke do me se kaun mila, sawaal kaunsa maangta? dekh

> [!WARNING]
> **Galti:** while me sirf ek check (ya `fast->next` pehle)  ->  **Sahi:** `fast != NULL && fast->next != NULL`, isi kram me
> **Kyun:** koi ek check hataya to `fast->next->next` NULL pe crash.
> **Bachaav (copy pe):** sirf `fast->next != NULL` rakh ke 1->2->3->4 chalao: fast NULL pe pahuncha, agla check kya padhega? ab sirf `fast != NULL` rakh ke 1->2->3 chalao: fast 3 pe, fast->next->next kya hai? dono check kis kram me chahiye, dekh

**CODE**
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



████████████████████████████████████████████████

### ▸ DETECT CYCLE  = MIDDLE wala fast/slow, milte hi cycle (Floyd)

**SAWAAL** Linked list ka head diya hai. Agar list me cycle hai (koi node wapas kisi pichhle node pe point karta hai) to true, warna false.

- **e.g.** `3->2->0->-4, aur -4 ka next = 2 wala node -> true`
- **kyun:** -4 ke baad phir 2 pe aa gaye -> 2,0,-4,2,... chakkar kabhi NULL nahi aata

```
3 -> 2 -> 0 -> -4
     ^          |
     +----------+
aage chalte raho, NULL kabhi nahi aata -> cycle hai -> true
```

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 1->2->3, aur 3 ka teer wapas 2 pe: dabbe + gol teer banao, middle wala hi khel: ek ungli 1 kadam, ek 2 kadam
> - middle me tez ungli NULL pe rukti thi; yahan kabhi NULL aata hai? to dono ungliyon ke saath kya hota, kitne kadam me kuch khaas dikhta? dekh

> [!WARNING]
> **Galti:** `slow == fast` check move se PEHLE  ->  **Sahi:** move ke BAAD check
> **Kyun:** shuru me dono head pe hain, pehle check kiya to turant true.
> **Bachaav (copy pe):** 1->2->NULL (cycle nahi) pe chalne se PEHLE check karo: slow aur fast kahan khade, kya bola? ab pehle chalo phir check: kya bola? dekh

**CODE**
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



████████████████████████████████████████████████

### ▸ FIND DUPLICATE NUMBER (LC-287)   [= DETECT CYCLE ka ARRAY-application]

**SAWAAL** Array me n+1 number hain aur har value 1 se n ke beech hai, isliye ek number zaroor dohraya gaya hai. Wo number lautao. Extra jagah O(1) aur array ko badalna mana hai.

- **e.g.** `[1,3,4,2,2] -> 2`
- **kyun:** n=4, values 1..4 me 2 do baar aaya

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - nums = [2,2,1]: index ke dabbe 0, 1, 2 banao, har dabbe se teer nums[i] wale dabbe pe
> - kis dabbe pe do teer aate hain? 0 se teer pakad ke chalo, gol ghere me pehli baar kis dabbe pe ghuse?
> - do ungli 0 se: ek 1 teer, ek 2 teer chale, kahan mile? phir ek ungli wapas 0 pe, dono 1-1 teer: kahan takraayi, aur wo kaunsa dabba tha? dekh

> [!IMPORTANT]
> values 1..n + n+1 slot -> koi value 2 baar point -> loop; cycle ki ENTRY = duplicate
> [1,3,4,2,2]: 0->1->3->2->4->2->4... (loop 2, 4; entry 2 = dup)
>
> PHASE-1: slow 1, 3, 2, 4 · fast 3, 4, 4, 4 -> 4 pe mile
> PHASE-2: slow 0 -> 1 -> 3 -> 2 · fast 4 -> 2 -> 4 -> 2 -> 2 pe mile = jawab 2

> [!IMPORTANT]
> **CHAABI:** value = POINTER (`i -> nums[i]`), cycle ki ENTRY = duplicate. PHASE-1 slow/fast milao, PHASE-2 `slow = 0`, dono 1-1 kadam, jahan mile wahi jawab.

> [!WARNING]
> **Galti:** seedha `while (slow != fast)`  ->  **Sahi:** loop se PEHLE ek kadam (`slow = nums[slow], fast = nums[nums[fast]]`)
> **Kyun:** dono 0 pe hain, while chalta hi nahi.
> **Bachaav (copy pe):** [2,2,1] pe slow = fast = 0 rakh ke seedha `while (slow != fast)` likho: loop ek baar bhi chala? dekh
>
> **Galti:** PHASE-2 me dono 0 pe  ->  **Sahi:** sirf `slow = 0`, fast meet point pe hi rahe
> **Kyun:** entry tabhi milti jab ek shuru se aur ek meet point se chale.
> **Bachaav (copy pe):** PHASE-1 ke baad slow aur fast dono 0 pe rakh do: PHASE-2 ka while chalega? kya lautega? 0 kisi ki value hai bhi? ek ko kahan se chalna chahiye tha, dekh

**CODE**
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
        slow = nums[slow];                  //   (meet se aur 0 se entry tak doori BARABAR = Floyd)
        fast = nums[fast];
    }
    return slow;                            // jahan mile wahi cycle entry = duplicate
}
```



████████████████████████████████████████████████

### ▸ LINKED LIST CYCLE II (LC-142)   [= DETECT CYCLE + phase-2 ENTRY]

**SAWAAL** Linked list ka head diya hai. Agar cycle hai to wo node lautao jahan se cycle shuru hoti hai, warna NULL.

- **e.g.** `3->2->0->-4, aur -4 ka next = 2 wala node -> node 2`
- **kyun:** chakkar 2,0,-4,2,... hai, bahar se andar pehla kadam 2 pe padta -> entry 2

```
3 -> [2] -> 0 -> -4
      ^           |
      +-----------+
3 chakkar ke bahar; head se chalo to chakkar me pehla node 2 -> wahi lautao (true / false nahi)
```

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 3->2->0->-4, -4 ka teer 2 pe: 3 bahar, gol ghera 2, 0, -4 banao
> - slow 1, fast 2 kadam chalao, kahan mile? milte hi chalte rahoge ya ruk jaoge? ab ek ungli head (3) pe, ek milne wali jagah pe, dono 1-1 kadam: kahan takrayi? wo ghere ka kaunsa dabba hai, dekh

> [!WARNING]
> **Galti:** loop ke baad `if (slow != fast) return NULL`  ->  **Sahi:** alag `cycle` flag, sirf loop ke andar `slow == fast` milne pe true
> **Kyun:** 1 node bina cycle pe loop chalta hi nahi, slow == fast == head reh jaate, head return ho jaata (sahi NULL).
> **Bachaav (copy pe):** akela dabba 1->NULL pe chalao: while ek baar bhi chala? slow aur fast kahan khade, `slow != fast` kya kehta? kya lauta, aur cycle thi bhi? "mile" ka pata kis jagah chalna chahiye tha, dekh

**CODE**
```cpp
ListNode *detectCycle(ListNode *head) {
    if (head == NULL)
        return NULL;
    ListNode *slow = head;   // ★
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



████████████████████████████████████████████████

### ▸ PALINDROME LL (LC-234)  = MIDDLE + REVERSE (2nd half) + compare

**SAWAAL** Linked list ka head diya hai. Agar list aage se aur peeche se ek jaisi padhi jaati hai to true, warna false.

- **e.g.** `1->2->2->1 -> true · 1->2->3 -> false`
- **kyun:** 1,2,2,1 ulta bhi 1,2,2,1 · 1,2,3 ulta 3,2,1 alag

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 1->2->2->1: dabbe banao, middleNode se mid dhoondo, mid se aage wala hissa ulta karke alag line me likho
> - ab do ungli: ek head se, ek rev se, saath-saath milao. kaun pehle NULL pe pahuncha, aur us waqt doosra kahan tha? dekh

> [!WARNING]
> **Galti:** while me `||`  ->  **Sahi:** `head != NULL && rev != NULL`
> **Kyun:** jo pehle NULL ho wahin rukna hai, warna NULL ka `->val` crash.
> **Bachaav (copy pe):** 1->2->2->1 pe `||` se chalao: rev NULL ho gaya par head abhi kahan hai? agla compare kya padhega? dekh
>
> **Galti:** asli list pe reverse, list wapas nahi  ->  **Sahi:** list na todni ho to copy pe chalao
> **Kyun:** 2nd half ulta ho jaata, list badal jaati.
> **Bachaav (copy pe):** check ke baad asli list head se padho: 1 -> 2 -> ? kahan ruki? shuru me 4 dabbe the na, dekh

**CODE**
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



████████████████████████████████████████████████

### ▸ REMOVE NTH FROM END  = FAST/SLOW ka GAP wala (fast n aage, dummy nahi)

**SAWAAL** Linked list ka head aur ek number n diya hai. List ke end se gina hua n-va node hatao aur naya head lautao.

- **e.g.** `1->2->3->4->5, n=2 -> 1->2->3->5`
- **kyun:** end se gino 5 (1st), 4 (2nd) -> 4 hata

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 1->2->3, n=1: dabbe banao, fast ko n kadam aage le jao, phir dono saath chalao
> - hatana 3 hai. slow ko kis dabbe pe rukna chahiye taaki 3 kaat sake, aur kiska teer kahan modoge? fast us waqt kahan hoga, to while kab tak chale? dekh

> [!WARNING]
> **Galti:** `fast == NULL` ka check nahi (ya while ke baad)  ->  **Sahi:** n kadam ke baad, while se PEHLE `if (fast == NULL) return head->next`
> **Kyun:** `fast == NULL` = head hi hatana hai, aur `fast->next` NULL pe crash.
> **Bachaav (copy pe):** 1->2, n=2 pe fast 2 kadam aage: fast kahan pahuncha? ab `while (fast->next != NULL)` kya padhega? aur end se 2nd dabba kaun hai, kise hatana tha? dekh

**CODE**
```cpp
Node *removeNthFromEnd(Node *head, int n) { // FAST/SLOW GAP: pehle fast n kadam aage, phir dono saath
    Node *slow = head;                      // dummy nahi, dono head se
    Node *fast = head;
    for (int i = 1; i <= n; i++)
        fast = fast->next;                  // fast n kadam aage -> dono me n ka gap
    if (fast == NULL)
        return head->next;                  // ★ fast list se bahar = head hi hatana hai
    while (fast->next != NULL) {            // ★ fast AAKHRI node pe ruke -> slow hatane wale ke PEHLE
        slow = slow->next;                  // dono saath, gap wahi
        fast = fast->next;
    }
    slow->next = slow->next->next;          // while ke BAHAR: loop khatam, ek hi baar hatao
    return head;                            // head nahi hata
}
```



████████████████████████████████████████████████

### ▸ REMOVE ELEMENTS (delete by val, LC-203)

**SAWAAL** Linked list ka head aur ek number val diya hai. Jitne bhi node ki value val hai, sab hatao (head bhi ho sakta hai). Naya head lautao.

- **e.g.** `1->2->6->3->4->5->6, val=6 -> 1->2->3->4->5`
- **kyun:** dono 6 wale node (beech wala aur aakhri) nikal gaye, baaki kram waisa hi

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - [6,1,6], val=6: teen dabbe, dono 6 laal, do ungli prev (shuru me kahan?) aur curr
> - pehla 6 head hai, uske peeche koi dabba nahi: use kaise hataoge? aakhri 6 hatane me kiska teer badla?
> - prev kab aage khiske, har dabbe pe ya sirf kabhi? dekh

> [!WARNING]
> **Galti:** har case me `prev = curr`  ->  **Sahi:** `prev = curr` SIRF no-match pe
> **Kyun:** match pe curr hata hua node hai, prev wahi rahe; warna `[1,6,6,2]`, val=6 fail.
> **Bachaav (copy pe):** [1,6,6,2], val=6 pe har case me prev = curr karke chalao: doosre 6 pe prev kis dabbe pe tha, teer kiska badla? ab 1 se padho, list kya bani? dekh

**CODE**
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



████████████████████████████████████████████████

#### ── FAMILY: DUMMY node (nakli head + tail; naye node jodte jao; ans = dummy->next; head ka case apne aap) ──

### ▸ MERGE TWO SORTED (LC-21)

**SAWAAL** Do SORTED linked list di hain. Dono ko jod ke ek sorted list banao aur uska head lautao.

- **e.g.** `a: 1->2->4, b: 1->3->4 -> 1->1->2->3->4->4`
- **kyun:** har baar dono ke aage wale me se chhota uthao: 1,1,2,3,4,4

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - a: 1->4, b: 2->3: dono line banao, upar ek nakli dabba, uske baad jodte jao
> - har baar dono ke aage wale me se kaun uthaya, tail kahan khiski? ek list khatam to doosri ka bacha hua kaise juda?
> - asli head nakli dabbe ke kahan hai? dekh

> [!WARNING]
> **Galti:** `while` me `||`  ->  **Sahi:** `&&`, baaki bachi list loop ke baad seedha jodo
> **Kyun:** ek list khatam hote hi NULL ka `->val` crash.
> **Bachaav (copy pe):** a: 1->3, b: 2 pe `||` se chalao: 2 judne ke baad b = NULL, agla compare b->val padhta hai? dekh
>
> **Galti:** `return dummy`  ->  **Sahi:** `return dummy->next`
> **Kyun:** dummy nakli node hai, asli head uske aage.
> **Bachaav (copy pe):** dummy se list padho: pehla number kya aaya? wo a ya b me tha kya, dekh

**CODE**
```cpp
Node *mergeTwoLists(Node *a, Node *b) {
    Node *dummy = new Node(0);              // ★ dummy: head ka special case nahi
    Node *tail = dummy;                     // tail dummy se shuru
    while (a != NULL && b != NULL) {        // && : ek list khatam hote hi ruko, baaki neeche jodte
        if (a->val <= b->val) {
            tail->next = a;
            a = a->next;
            tail = tail->next;
        }
        else if (b->val < a->val) {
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



████████████████████████████████████████████████

### ▸ ADD TWO NUMBERS  = MERGE TWO jaisa DUMMY + tail, bas carry

**SAWAAL** Do linked list di hain, har node me ek digit hai aur number ulta rakha hai (ikai wala digit pehle). Dono numbers jodo aur jawab bhi isi ulte tareeke se list me lautao.

- **e.g.** `2->4->3 + 5->6->4 -> 7->0->8`
- **kyun:** 342 + 465 = 807 · 2+5=7, 4+6=10 (0, carry 1), 3+4+1=8

```
   2 -> 4 -> 3      (padho ulta = 342)
 + 5 -> 6 -> 4      (padho ulta = 465)
 ---------------
   7 -> 0 -> 8      (padho ulta = 807)
       carry 1 agle node me
ikai pehle hai, isliye left se hi jodte chalo, carry daayi taraf jaata
```

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - a: 5->6, b: 7 (ulta padho: 65 + 7): school wala jod, har dabbe ke neeche digit, upar carry
> - merge jaisa nakli dabba + tail; b khatam hone ke baad a ka 6 akela kaise juda, carry ke saath? har dabbe me kya gaya, agle ko kya bheja? dekh

> [!WARNING]
> **Galti:** while me sirf `l1 || l2`  ->  **Sahi:** `|| carry > 0` bhi
> **Kyun:** 999 + 1 me dono list khatam, carry 1 bacha, ek aur node (leading 1) chahiye.
> **Bachaav (copy pe):** a: 9, b: 1 pe `a || b` se chalao: pehle chakkar ke baad loop chala? list kya bani? kaagaz pe 9 + 1 kitna, carry kahan gaya? dekh

**CODE**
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



████████████████████████████████████████████████

### ▸ SWAP NODES IN PAIRS  = DUMMY + 3-player rewire (order + temp-save)

**SAWAAL** Linked list di hai. Har do paas-paas wale node ki jodi aapas me badal do. Value nahi badalni, node ki jagah badalni hai. Naya head lautao.

- **e.g.** `1->2->3->4->5 -> 2->1->4->3->5`
- **kyun:** (1,2) -> 2,1 · (3,4) -> 4,3 · 5 akela, waise hi

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 1->2->3->4: dummy->1->2->3->4 dabbe, pehli jodi (1,2) gol karo, prev dummy pe
> - teer modo taaki 2 aage aaye: kis kram me modoge ki 3 na khoye? jodi ke baad prev aur first kis dabbe pe chahiye taaki (3,4) bhi jude? dekh

> [!WARNING]
> **Galti:** `second->next = first` pehle, `temp` baad me  ->  **Sahi:** `temp = second->next` PEHLE bachao
> **Kyun:** link badalte hi aage ki list gum.
> **Bachaav (copy pe):** pehle 2 ka teer 1 pe modo, phir temp = second->next lo: temp kya aaya? 3 tak ab kaise pahunchoge, dekh
>
> **Galti:** advance me `prev = second`  ->  **Sahi:** `prev = first`
> **Kyun:** swap ke baad purana first is jodi ka tail hai.
> **Bachaav (copy pe):** pehli jodi ke baad prev = 2 rakho, agli jodi (3,4) swap karke prev->next = 4: ab dummy se padho 1 kahan gaya? swap ke baad pehli jodi ka aakhri dabba kaun tha, dekh

**CODE**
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
        prev = first;                       // ★ ADVANCE: prev = purana first
        first = temp;                       //   first = agli jodi ka pehla
    }                                       // har iteration SIRF ek jodi; rewire ORDER + temp = crux
    return dummy->next;                     // naya head = pehli jodi ka second
}
```



████████████████████████████████████████████████

#### ── FAMILY: REVERSE (3-pointer: prev / curr / next se link ulta; reverse khud + palindrome ka 2nd half) ──

### ▸ REVERSE LINKED LIST  = 3-pointer (prev / curr / next) ka BASE

**SAWAAL** Linked list ka head diya hai. Poori list ulti karo aur naya head lautao.

- **e.g.** `1->2->3->4->5 -> 5->4->3->2->1`
- **kyun:** har node ka teer ulta, purana aakhri (5) naya head

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 1->2->3: teen dabbe, prev NULL, curr 1; har chakkar me ek teer ulta karo
> - har chakkar ke ant me prev aur curr kahan? teer modne se pehle kya bachana pada? loop rukne pe naye pehle dabbe ko kaun pakde hai? dekh

> [!WARNING]
> **Galti:** `curr->next = prev` pehle, `nextt` baad me  ->  **Sahi:** `nextt = curr->next` PEHLE bachao
> **Kyun:** link ulatte hi aage ka raasta gum.
> **Bachaav (copy pe):** pehle 1 ka teer NULL pe modo, phir nextt = curr->next lo: nextt kya aaya? 2 kahan gaya, dekh
>
> **Galti:** `return curr`  ->  **Sahi:** `return prev`
> **Kyun:** curr NULL pe ruka, prev = aakhri node = naya head.
> **Bachaav (copy pe):** loop khatam hone pe curr kahan hai aur prev kahan? curr lautaya to kya mila, dekh

**CODE**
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



████████████████████████████████████████████████

### ▸ REVERSE NODES IN K-GROUP (LC-25)  = REVERSE-LL (3-ptr) + RECURSION

**SAWAAL** Linked list aur ek number k diya hai. Har k node ke group ko ulta karo (node badalne hain, value nahi). Aakhir me k se kam node bachein to unhe waise hi chhod do.

- **e.g.** `1->2->3->4->5, k=3 -> 3->2->1->4->5`
- **kyun:** pehla group 1,2,3 -> 3,2,1 · bache 4,5 sirf 2 (\< 3) -> waise hi

### VISUAL (k=2)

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

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 1->2->3->4->5, k=3: k ke ghere banao [1,2,3] [4,5]
> - pehla ghera ulta karo: naya pehla kaun, aakhri kaun? aakhri ka teer kis ghere ki taraf jaana chahiye? aur [4,5] ke liye sawaal kya kehta, ulta karne se pehle kya pata hona chahiye? dekh

> [!WARNING]
> **Galti:** bina gine ulta shuru  ->  **Sahi:** pehle k node GINO, kam ho to `return head`
> **Kyun:** warna leftover (k se kam) bhi ulta ho jaata.
> **Bachaav (copy pe):** [4,5] pe bina gine 3-pointer chalao: kya bana? sawaal k se kam wale ke liye kya kehta, dekh
>
> **Galti:** recurse / stitch galat jagah  ->  **Sahi:** `head->next = reverseKGroup(nextt, k)`
> **Kyun:** `nextt` = agle group ka head, aur `head` ab is group ka TAIL hai.
> **Bachaav (copy pe):** pehla ghera ulta hone ke baad dabbe 1, 3 aur nextt (4) pe ungli rakho: abhi kaunsa dabba ghere ka aakhri hai, uska teer kahan khula hai? aur agle ghere ka pehla kaun pakde hai? dekh

**CODE**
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



████████████████████████████████████████████████

#### ── FAMILY: HASHMAP-AS-GLUE (map<old*, new*> = purane node ko naye se jodne wala gond; LRU me bhi) ──

### ▸ COPY LIST w/ RANDOM POINTER (LC-138) = HASHMAP old->new + 2 PASS

**SAWAAL** Linked list ke har node me val, next aur ek random pointer hai (kisi bhi node pe ya NULL). Iski poori nayi copy (deep copy) banao. Copy ke random pointer copy wale node pe hi hone chahiye, purani list pe nahi.

- **e.g.** `vals=[7,13,11,10,1], random index=[-1,0,4,2,0] -> naye node, wahi structure`
- **kyun:** copy ke 13 ka random copy wale 7 pe (original 7 pe nahi) · 7 ka random NULL hi

**SAAR**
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

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - [7]->[13], 7~>13, 13~>7: upar purani line, neeche nayi line 7', 13', beech me purana->naya teer (mp)
> - 7' ka random kis par jaana chahiye? upar wale 7 ka random dekho, phir beech ka teer pakdo. neeche ke saare dabbe kab tak ban jaane chahiye? dekh

> [!WARNING]
> **Galti:** `mp[currRand->random]`  ->  **Sahi:** `mp[curr->random]` (ORIGINAL se padho)
> **Kyun:** copy ka random abhi NULL hota.
> **Bachaav (copy pe):** PASS 2 me 7' (currRand) ka random abhi kya hai? mp me usse kya milega? dekh
>
> **Galti:** 1 pass me next aur random dono  ->  **Sahi:** 2 PASS (pehle saare clone, phir random)
> **Kyun:** random aage ke node pe bhi ho sakta, 1 pass me wo clone bana hi na ho.
> **Bachaav (copy pe):** ek hi pass me 7' banate waqt random bhi lagao: 7 ka random 13, kya 13' ab tak bana? dekh

**CODE**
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





████████████████████████████████████████████████

### ▸ REORDER LIST (LC-143)  = STACK (peeche wale node) + JODTE JAO

**SAWAAL** List di hai L0 -> L1 -> ... -> Ln. Use L0 -> Ln -> L1 -> Ln-1 -> ... banao (node idhar-udhar karne hain, value nahi). Kuch lautana nahi.

- **e.g.** `1->2->3->4 -> 1->4->2->3` · `1->2->3->4->5 -> 1->5->2->4->3`
- **kyun:** aage se ek, peeche se ek, baari-baari. Peeche wala chahiye = stack ka top.

### DRY RUN (1 -> 2 -> 3 -> 4)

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

> [!TIP]
> **COPY PE CHALAO** (yahi chaabi hai)
> - 1->2->3->4 -> 1->4->2->3: dabbe banao, bagal me saare dabbe stack me daalo (top kaun?), size gino
> - har chakkar: curr ke baad stack ka top, top ke baad curr ka purana agla. kitne chakkar me jawab poora hua, size se kya rishta? aakhri jude dabbe ka teer abhi kahan hai? dekh

> [!WARNING]
> **Galti:** loop ke baad `curr->next = NULL` bhool gaya  ->  **Sahi:** `while (K--)` ke baad `curr->next = NULL;`
> **Kyun:** beech wala aakhri node abhi bhi purane agle ko point karta, list gol ghoomti rehti.
> **Bachaav (copy pe):** 1->2->3 pe chalao (K = 1): chakkar ke baad 2 ka teer kahan hai? 1 se padhte jao, kab rukte ho? dekh

**CODE**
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

    // 1->2->3->4 stack mei daalo and copy per likho apne aap pata chal jayega kya karna hai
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
