## PATTERN 8 — LINKED LIST


> [!IMPORTANT]
> **BROAD IDEA:** pointer manipulation. 3 broad-trick: FAST/SLOW · REVERSE (3-pointer) · DUMMY node.
>
> **KAB:** node / next diya · middle · cycle · ulta karo · nth from end · do list jodo

> [!WARNING]
> **COPY PE CHALAO (poore pattern ke liye)**
> - head khud badal jaaye tab: [6]->[1]->NULL me se val 6 wale dabbe hatane hain. dabbe aur teer bana, bina kisi extra dabbe ke dry run kar: head ke liye alag `if` likhna pada? ab sabse aage ek nakli dabba [0] laga ke wahi kar: alag `if` bacha? aakhir me asli head kahan se padhoge? dekh.
>
> <details><summary>Copy pe nikaal liya? Ab milao</summary>
>
> **★ DHYAAN:** jodna / hatana -> DUMMY node (head bhi badal sakta)
>
> </details>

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



████████████████████████████████

#### ── FAMILY: FAST/SLOW (slow 1 kadam, fast 2 kadam ya gap; middle / cycle / palindrome / nth-from-end) ──

### ▸ MIDDLE OF LIST (LC-876)

**SAWAAL** Linked list ka head diya hai. Beech wala node lautao. Agar list ki lambai even hai aur do beech wale node hain, to doosra wala lautao.

- **e.g.** `1->2->3->4->5->6 -> 4`
- **kyun:** 6 node me beech ke do 3 aur 4 -> doosra = 4 (odd 1->2->3->4->5 hota to 3)
- **aur e.g.** `1->2->3->4->5 -> 3` · `1 -> 1`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 1->2->3->4->5->6 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai (koi node, naya head, true / false)?
> 2. Dabbe aur teer bana. slow aur fast kahan se shuru, khud soch. Har chakkar ek line:
>
> ```
> [1]->[2]->[3]->[4]->[5]->[6]->NULL
>
> chakkar | slow | fast | fast != NULL && fast->next != NULL?
> --------+------+------+-------------------------------------
>    0    |      |      |
>    1    |      |      |
>    2    |      |      |
> ```
>
> 3. Aakhri chakkar ke baad fast NULL pe hai. Shart me `fast->next` pehle padhte to kya hota?
> 4. 1->2->3->4->5 pe bhi chala: fast 5 pe ruka. Sirf `fast != NULL` rakhte to agla `fast->next->next` kya padhta?
> 5. Loop khatam pe slow kis dabbe pe? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* while me sirf ek check (ya `fast->next` pehle)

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

**Milte-julte (mann ho to):** LC-2095 Delete the Middle Node of a Linked List



████████████████████████████████

### ▸ DETECT CYCLE (LC-141)

**SAWAAL** Linked list ka head diya hai. Agar list me cycle hai (koi node wapas kisi pichhle node pe point karta hai) to true, warna false.

- **e.g.** `3->2->0->-4, aur -4 ka next = 2 wala node -> true`
- **kyun:** -4 ke baad phir 2 pe aa gaye -> 2,0,-4,2,... chakkar kabhi NULL nahi aata
- **aur e.g.** `1->2, koi chakkar nahi -> false` · `1 (akela) -> false`

```
3 -> 2 -> 0 -> -4
     ^          |
     +----------+
aage chalte raho, NULL kabhi nahi aata -> cycle hai -> true
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MIDDLE ka bhai.
- Middle me slow 1, fast 2 chale aur fast NULL pe ruka. Yahan chakkar ho to fast kabhi NULL pe pahunchega? to kab rukoge?
- copy pe 1->2->3->4 (4 wapas 2 pe) aur bina chakkar wali 1->2->3, dono pe slow / fast chala ke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 3->2->0->-4, aur -4 ka teer wapas 2 pe (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Dabbe aur teer bana, slow aur fast dono 3 pe. Har chakkar ek line:
>
> ```
> [3]->[2]->[0]->[-4]
>       ^          |
>       +----------+
>
> chakkar | slow | fast | slow == fast?
> --------+------+------+--------------
>    0    |  3   |  3   |
>    1    |      |      |
>    2    |      |      |
> ```
>
> 3. Chakkar 0 pe (chalne se pehle) hi `slow == fast` check karte to kya bolta?
> 4. 1->2->NULL (chakkar nahi) pe bhi chala: loop kab ruka, kya lautaya?
> 5. Kis chakkar me mile? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `slow == fast` check move se PEHLE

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

**Milte-julte (mann ho to):** LC-202 Happy Number (number me chakkar, wahi slow / fast)



████████████████████████████████

### ▸ LINKED LIST CYCLE II (LC-142)

**SAWAAL** Linked list ka head diya hai. Agar cycle hai to wo node lautao jahan se cycle shuru hoti hai, warna NULL.

- **e.g.** `3->2->0->-4, aur -4 ka next = 2 wala node -> node 2`
- **kyun:** chakkar 2,0,-4,2,... hai, bahar se andar pehla kadam 2 pe padta -> entry 2
- **aur e.g.** `1->2, aur 2 ka next = 1 -> node 1` · `1 (koi chakkar nahi) -> NULL`

```
3 -> [2] -> 0 -> -4
      ^           |
      +-----------+
3 chakkar ke bahar; head se chalo to chakkar me pehla node 2 -> wahi lautao (true / false nahi)
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar DETECT CYCLE ka bhai.
- Detect me sirf milna dekha tha. Yahan chakkar SHURU kahan hota hai, wo chahiye.
- milne ke baad kya karoge? copy pe 3->2->0->-4 (-4 se 2) pe milne ki jagah nikaal, phir head se aur milne ki jagah se ginti kar ke dekh.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 3->2->0->-4, aur -4 ka teer wapas 2 pe (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Dabbe aur teer bana. cycle flag shuru me kya? PHASE-1 detect cycle jaisa. PHASE-2 me kaun kahan se, har chakkar kitne teer, khud soch:
>
> ```
> [3]->[2]->[0]->[-4]
>       ^          |
>       +----------+
>
> PHASE-1:  chakkar | slow | fast | mile? | cycle
>           --------+------+------+-------+------
>              1    |      |      |       |
>              2    |      |      |       |
>
> PHASE-2:  slow | fast | mile?
>           -----+------+------
>                |      |
> ```
>
> 3. PHASE-2 me fast ko 2 teer chalate to kahan milte? wo chakkar ka darwaza hai?
> 4. Akela 1->NULL pe chala: loop chala? Loop ke baad `slow != fast` se faisla karte to kya lautta?
> 5. Kahan mile? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* loop ke baad `if (slow != fast) return NULL` (1 node pe galat head)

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

**Milte-julte (mann ho to):** LC-160 Intersection of Two Linked Lists



████████████████████████████████

### ▸ FIND DUPLICATE NUMBER (LC-287)

**SAWAAL** Array me n+1 number hain aur har value 1 se n ke beech hai, isliye ek number zaroor dohraya gaya hai. Wo number lautao. Extra jagah O(1) aur array ko badalna mana hai.

- **e.g.** `[1,3,4,2,2] -> 2`
- **kyun:** n=4, values 1..4 me 2 do baar aaya
- **aur e.g.** `[3,1,3,4,2] -> 3`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar CYCLE II ka bhai, bas list nahi array.
- array ko list kaise maanoge: index i ka "next" kya hoga?
- copy pe [1,3,4,2,2] me 0 se teer khinch ke dekh: chakkar banta hai? chakkar ka darwaza kaun?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · nums = [3,1,3,4,2] (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Index dabbe 0..4 bana, har dabbe se teer us index pe jo dabbe ki value hai. Chakkar kahan bana, darwaza kaun?
>
> ```
> index: [0] [1] [2] [3] [4]
> nums :  3   1   3   4   2
>
> PEHLA KADAM:  slow = ?   fast = ?
>
> PHASE-1:  slow | fast | mile?
>           -----+------+------
>                |      |
>                |      |
>
> PHASE-2:  slow (0 se) | fast | mile?
>           ------------+------+------
>                       |      |
> ```
>
> 3. Pehla kadam na ho, dono 0 pe: `while (slow != fast)` ek baar bhi chalta? kya lautta?
> 4. PHASE-2 me dono 0 pe rakh dete to while chalta? 0 kisi dabbe ki value hai bhi?
> 5. Kahan mile? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* seedha `while (slow != fast)` (pehla kadam nahi) · PHASE-2 me dono 0 pe

> [!IMPORTANT]
> values 1..n + n+1 slot -> koi value 2 baar point -> loop; cycle ki ENTRY = duplicate
> [1,3,4,2,2]: 0->1->3->2->4->2->4... (loop 2, 4; entry 2 = dup)
>
> PHASE-1: slow 1, 3, 2, 4 · fast 3, 4, 4, 4 -> 4 pe mile
> PHASE-2: slow 0 -> 1 -> 3 -> 2 · fast 4 -> 2 -> 4 -> 2 -> 2 pe mile = jawab 2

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

**Milte-julte (mann ho to):** LC-442 Find All Duplicates in an Array (yahan tareeka alag: index pe nishaan)



████████████████████████████████

### ▸ PALINDROME LL (LC-234)

**SAWAAL** Linked list ka head diya hai. Agar list aage se aur peeche se ek jaisi padhi jaati hai to true, warna false.

- **e.g.** `1->2->2->1 -> true · 1->2->3 -> false`
- **kyun:** 1,2,2,1 ulta bhi 1,2,2,1 · 1,2,3 ulta 3,2,1 alag
- **aur e.g.** `1->2 -> false` · `1->2->3->2->1 -> true`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MIDDLE ka bhai (aur neeche wale REVERSE ka).
- pehle aadhe ko doosre aadhe se milana hai: beech kaise pakdoge?
- doosra aadha peeche se kaise padhoge, bina extra jagah ke?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 1->2->2->1 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Dabbe bana. Middle chala: mid kis dabbe pe ruka, gol kar.
> 3. mid se reverse, har chakkar ek line; phir head aur rev ko saath chala ke milao:
>
> ```
> [1]->[2]->[2]->[1]->NULL
>
> REVERSE:  prev | curr | nextt
>           -----+------+------
>           NULL |      |
>                |      |
>
> MILAO:    head | rev | head->val == rev->val?
>           -----+-----+------------------------
>                |     |
>                |     |
> ```
>
> 4. Reverse ke baad pehle 2 ka teer kahan hai? Shart me `||` hota to rev NULL hone ke baad agla compare kya padhta?
> 5. Check ke baad asli list head se padh: kitne dabbe bache?
> 6. Kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* while me `||` · asli list pe reverse, list wapas nahi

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

**Milte-julte (mann ho to):** LC-143 Reorder List (wahi beech + ulta, neeche)



████████████████████████████████

### ▸ REMOVE NTH FROM END (LC-19)

**SAWAAL** Linked list ka head aur ek number n diya hai. List ke end se gina hua n-va node hatao aur naya head lautao.

- **e.g.** `1->2->3->4->5, n=2 -> 1->2->3->5`
- **kyun:** end se gino 5 (1st), 4 (2nd) -> 4 hata
- **aur e.g.** `1, n=1 -> khaali` · `1->2, n=1 -> 1`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MIDDLE ka bhai.
- Middle me fast slow se dugna tez tha. Yahan dono ki raftaar ek, bas fast ko pehle kitna aage bhejoge?
- fast aakhri pe ho tab slow kahan khada hona chahiye taaki hatana aasaan ho? copy pe 1->2->3->4->5, n=2 chala. aur 1, n=1 pe kya hua?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 1->2->3->4->5, n = 2 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Kise hatana hai? slow ko uske theek PEHLE rukna hai: fast ko pehle kitne teer aage bhejoge? Phir dono saath, har chakkar ek line:
>
> ```
> [1]->[2]->[3]->[4]->[5]->NULL      n = 2
>
> fast ke n kadam ke baad:  slow = ?   fast = ?
>
> slow | fast | fast->next != NULL?
> -----+------+---------------------
>      |      |
>      |      |
> ```
>
> 3. Shart `fast != NULL` hoti to ek chakkar aur: slow kahan rukta, kaunsa dabba hat-ta?
> 4. 1->2, n = 2: fast 2 teer aage kahan pahuncha? `fast == NULL` ka check na ho to `fast->next` kya padhta? Hatana kise tha?
> 5. slow ka teer jod ke head se padh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `fast == NULL` ka check nahi (ya while ke baad)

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

**Milte-julte (mann ho to):** LC-61 Rotate List · LC-1721 Swapping Nodes in a Linked List



████████████████████████████████

#### ── FAMILY: DUMMY node (nakli head + tail; naye node jodte jao; ans = dummy->next; head ka case apne aap) ──

### ▸ REMOVE ELEMENTS (LC-203)

**SAWAAL** Linked list ka head aur ek number val diya hai. Jitne bhi node ki value val hai, sab hatao (head bhi ho sakta hai). Naya head lautao.

- **e.g.** `1->2->6->3->4->5->6, val=6 -> 1->2->3->4->5`
- **kyun:** dono 6 wale node (beech wala aur aakhri) nikal gaye, baaki kram waisa hi
- **aur e.g.** `7->7->7->7, val=7 -> khaali` · `khaali, val=1 -> khaali`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar REMOVE NTH ka bhai.
- wahan ek node hataya tha (pichhle ka next aage). Yahan kai node, aur pehla (head) bhi hat sakta hai.
- head khud hat gaya to naya head kaun bachayega? copy pe 7->7->7 chala.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 6->1->6->6->2, val = 6 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. prev shuru me kahan? head ke peeche koi dabba hai? Har dabbe pe ek line:
>
> ```
> [6]->[1]->[6]->[6]->[2]->NULL      val = 6
>
> curr | == 6? | prev hai? | kya kiya (head aage / kaunsa teer badla / prev hila) | prev | head
> -----+-------+-----------+----------------------------------------------------+------+-----
>      |       |           |                                                    |      |
>      |       |           |                                                    |      |
> ```
>
> 3. Har case me `prev = curr` karte: doosre 6 ke baad prev kahan hota, teesre 6 pe kiska teer badalta? head se padh, list kya bachti?
> 4. head se padh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* har case me `prev = curr` (hata hua dabba prev ban jaata)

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

**Milte-julte (mann ho to):** LC-83 Remove Duplicates from Sorted List · LC-237 Delete Node in a Linked List



████████████████████████████████

### ▸ MERGE TWO SORTED (LC-21)

**SAWAAL** Do SORTED linked list di hain. Dono ko jod ke ek sorted list banao aur uska head lautao.

- **e.g.** `a: 1->2->4, b: 1->3->4 -> 1->1->2->3->4->4`
- **kyun:** har baar dono ke aage wale me se chhota uthao: 1,1,2,3,4,4
- **aur e.g.** `khaali + khaali -> khaali` · `khaali + 0 -> 0`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar REMOVE ELEMENTS ka bhai (nakli head wala).
- wahan nakli head ke peeche bache hue node jode the. Yahan do list me se chhota utha ke jodna hai: nakli head aur tail kahan?
- ek list khatam ho jaaye aur doosri me bache hon to unka kya? copy pe 1->2->4 aur 1->3->4.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · a: 1->2->4, b: 1->3->4 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Upar ek dummy dabba, tail us pe. While ki shart khud likh (`&&` ya `||`?). Har chakkar ek line:
>
> ```
> a: [1]->[2]->[4]->NULL
> b: [1]->[3]->[4]->NULL
> dummy: [0]
>
> a | b | chhota kaun? | tail->next | tail
> --+---+--------------+------------+-----
>   |   |              |            |
>   |   |              |            |
> ```
>
> 3. Kaun pehle NULL hua? Shart `||` hoti to agle chakkar me NULL ka `->val` padhte?
> 4. Bache dabbe jodo. dummy se padh: pehla number kaun, wo a ya b me tha? Kya lautaoge? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `while` me `||` · `return dummy`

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

**Milte-julte (mann ho to):** LC-88 Merge Sorted Array · LC-23 Merge k Sorted Lists (HEAP pattern me)



████████████████████████████████

### ▸ ADD TWO NUMBERS (LC-2)

**SAWAAL** Do linked list di hain, har node me ek digit hai aur number ulta rakha hai (ikai wala digit pehle). Dono numbers jodo aur jawab bhi isi ulte tareeke se list me lautao.

- **e.g.** `2->4->3 + 5->6->4 -> 7->0->8`
- **kyun:** 342 + 465 = 807 · 2+5=7, 4+6=10 (0, carry 1), 3+4+1=8
- **aur e.g.** `0 + 0 -> 0` · `9->9->9->9->9->9->9 + 9->9->9->9 -> 8->9->9->9->0->0->0->1`

```
   2 -> 4 -> 3      (padho ulta = 342)
 + 5 -> 6 -> 4      (padho ulta = 465)
 ---------------
   7 -> 0 -> 8      (padho ulta = 807)
       carry 1 agle node me
ikai pehle hai, isliye left se hi jodte chalo, carry daayi taraf jaata
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MERGE TWO ka bhai.
- Merge me nakli head + tail se naya list banaya tha. Yahan bhi wahi, bas har naye dabbe me kya daaloge?
- dono list khatam, par haath me abhi bhi kuch bacha ho to? copy pe 9->9 + 1 chala.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · a: 2->4->3, b: 5->6->4 (342 + 465) (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. dummy dabba, tail us pe, carry shuru me kya? While ki shart khud likh. Har chakkar ek line:
>
> ```
> a: [2]->[4]->[3]->NULL
> b: [5]->[6]->[4]->NULL
> dummy: [0]
>
> a->val | b->val | carry (pehle) | sum | naya dabba | carry (baad)
> -------+--------+---------------+-----+------------+-------------
>        |        |               |     |            |
>        |        |               |     |            |
> ```
>
> 3. a: 9, b: 1 pe bhi chala. Shart sirf `a || b` hoti to pehle chakkar ke baad loop chalta? carry kahan gaya?
> 4. dummy->next se padh, ulta padh ke 342 + 465 se milao. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* while me sirf `l1 || l2` (bacha carry gum)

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

**Milte-julte (mann ho to):** LC-445 Add Two Numbers II



████████████████████████████████

### ▸ SWAP NODES IN PAIRS (LC-24)

**SAWAAL** Linked list di hai. Har do paas-paas wale node ki jodi aapas me badal do. Value nahi badalni, node ki jagah badalni hai. Naya head lautao.

- **e.g.** `1->2->3->4->5 -> 2->1->4->3->5`
- **kyun:** (1,2) -> 2,1 · (3,4) -> 4,3 · 5 akela, waise hi
- **aur e.g.** `1->2->3->4 -> 2->1->4->3` · `1 -> 1` · `khaali -> khaali`

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MERGE TWO ka bhai (nakli head).
- yahan head khud badal jaata hai (2 aage aata): nakli head kaise madad karega?
- ek jodi palatne me kitne teer badalne padenge, kis kram me? copy pe 1->2->3->4.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 1->2->3->4 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. dummy aage laga, prev dummy pe, first 1 pe. While ki shart khud likh (kya NULL nahi hona chahiye, kis kram me). Har jodi ek line:
>
> ```
> [dummy]->[1]->[2]->[3]->[4]->NULL
>
> prev | first | second | temp | teen teer kaise badle | list ab (dummy se)
> -----+-------+--------+------+-----------------------+-------------------
>      |       |        |      |                       |
>      |       |        |      |                       |
> ```
>
> 3. Pehle `second->next = first` karte, temp baad me lete: temp kya aata, 3 tak kaise pahunchte?
> 4. Jodi 1 ke baad `prev = second` (2) rakhte: jodi 2 me `prev->next = second` kis teer ko badalta? dummy se padh, 1 kahan gaya?
> 5. dummy->next se padh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `second->next = first` pehle, `temp` baad me · advance me `prev = second`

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

**Milte-julte (mann ho to):** LC-25 Reverse Nodes in k-Group (k = 2 wala yahi)



████████████████████████████████

#### ── FAMILY: REVERSE (3-pointer: prev / curr / next se link ulta; reverse khud + palindrome ka 2nd half) ──

### ▸ REVERSE LINKED LIST (LC-206)

**SAWAAL** Linked list ka head diya hai. Poori list ulti karo aur naya head lautao.

- **e.g.** `1->2->3->4->5 -> 5->4->3->2->1`
- **kyun:** har node ka teer ulta, purana aakhri (5) naya head
- **aur e.g.** `1->2 -> 2->1` · `khaali -> khaali`

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 1->2->3 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. prev, curr, nextt shuru me kahan? Har chakkar ek line, har line ke baad tasveer dobara:
>
> ```
> NULL   [1]->[2]->[3]->NULL
>
> chakkar | nextt | curr->next ab | prev | curr
> --------+-------+---------------+------+-----
>    1    |       |               |      |
>    2    |       |               |      |
> ```
>
> 3. Pehle `curr->next = prev` karte, nextt baad me lete: nextt kya aata, 2 kahan gaya?
> 4. Loop khatam pe curr kahan, prev kahan? Kise lautaoge? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `curr->next = prev` pehle, `nextt` baad me · `return curr`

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

**Milte-julte (mann ho to):** LC-92 Reverse Linked List II



████████████████████████████████

### ▸ REVERSE NODES IN K-GROUP (LC-25)

**SAWAAL** Linked list aur ek number k diya hai. Har k node ke group ko ulta karo (node badalne hain, value nahi). Aakhir me k se kam node bachein to unhe waise hi chhod do.

- **e.g.** `1->2->3->4->5, k=3 -> 3->2->1->4->5`
- **kyun:** pehla group 1,2,3 -> 3,2,1 · bache 4,5 sirf 2 (\< 3) -> waise hi
- **aur e.g.** `1->2->3->4->5, k=2 -> 2->1->4->3->5` · `1->2, k=2 -> 2->1`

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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar REVERSE ka bhai (aur SWAP PAIRS = k 2 wala).
- Reverse me poori list ulti ki thi; yahan sirf k ka tukda. Kitne ulte karoge, aur ulte tukde ko agle tukde se kaun jodega?
- k se kam bache to? copy pe 1->2->3->4->5, k=3.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 1->2->3->4->5, k = 3 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Har call ek line: pehle gino, phir k ulte, phir jodo:
>
> ```
> [1]->[2]->[3]->[4]->[5]->NULL      k = 3
>
> call (head) | countNode | k se kam? | ulte ke baad prev / curr / nextt | head->next = ? | return
> ------------+-----------+-----------+----------------------------------+----------------+-------
>             |           |           |                                  |                |
>             |           |           |                                  |                |
> ```
>
> 3. Bina gine [4,5] pe 3-pointer chala dete to kya banta? Sawaal k se kam wale ke liye kya kehta?
> 4. Pehle call me ulte ke baad 1 ka teer kahan hai? Use agle call se na jodte to head se list kahan tak padhi jaati?
> 5. Poori list padh. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* bina gine ulta shuru · recurse / stitch galat jagah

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

**Milte-julte (mann ho to):** LC-24 Swap Nodes in Pairs · LC-92 Reverse Linked List II



████████████████████████████████

#### ── FAMILY: HASHMAP-AS-GLUE (map<old*, new*> = purane node ko naye se jodne wala gond; LRU me bhi) ──

### ▸ COPY LIST WITH RANDOM POINTER (LC-138)

**SAWAAL** Linked list ke har node me val, next aur ek random pointer hai (kisi bhi node pe ya NULL). Iski poori nayi copy (deep copy) banao. Copy ke random pointer copy wale node pe hi hone chahiye, purani list pe nahi.

- **e.g.** `vals=[7,13,11,10,1], random index=[-1,0,4,2,0] -> naye node, wahi structure`
- **kyun:** copy ke 13 ka random copy wale 7 pe (original 7 pe nahi) · 7 ka random NULL hi
- **aur e.g.** `[[1,1],[2,1]] -> nayi copy, wahi dhaancha` · `khaali -> khaali`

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

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 7->13->11, random: 7~>11, 13~>7, 11~>NULL (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Upar purani line, random teer alag rang se; bagal me mp ka dabba. Do pass, har dabbe pe ek line:
>
> ```
> [7]->[13]->[11]->NULL
> random:  7~>11   13~>7   11~>NULL
>
> PASS 1:  curr | naya dabba | mp me | newHead | prev
>          -----+------------+-------+---------+-----
>               |            |       |         |
>
> PASS 2:  curr | curr->random | mp[...] | currRand->random
>          -----+--------------+---------+-----------------
>               |              |         |
> ```
>
> 3. PASS 2 me random `currRand->random` se padhte (7' ka) to abhi kya milta?
> 4. Ek hi pass me 7' banate waqt random bhi lagate: 7 ka random 11, kya 11' tab tak bana tha?
> 5. Neeche ki line ke saare teer dekh: koi upar wali line pe gaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `mp[currRand->random]` · 1 pass me next aur random dono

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

**Milte-julte (mann ho to):** LC-133 Clone Graph (wahi purana -> naya ka map)





████████████████████████████████

### ▸ REORDER LIST (LC-143)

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

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar PALINDROME ka bhai.
- wahan bhi peeche se padhna tha. Yahan aage se ek, peeche se ek, baari-baari: peeche wale node kaise milenge?
- kitne node jodne ke baad rukoge? copy pe 1->2->3->4 aur 1->2->3->4->5 dono.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE DRY RUN** · 1->2->3->4->5 (sheet band, copy khol, pen utha)
> 1. Sawaal ek line me bol: kya lautana hai?
> 2. Bagal me stack, sab push kar: top kaun, size kitna? Kitne chakkar (K)? Har chakkar ek line:
>
> ```
> [1]->[2]->[3]->[4]->[5]->NULL      stack: |   |
>
> K bacha | curr | topNode (pop) | temp | teer badle | curr aage
> --------+------+---------------+------+------------+----------
>         |      |               |      |            |
>         |      |               |      |            |
> ```
>
> 3. K = (5 + 1) / 2 = 3 le lete to teesre chakkar me top kaun, curr kaun? list kya bachti?
> 4. K khatam: curr ka teer abhi kis pe hai? Head se padhte jao, kab rukte ho? Kya karna pada? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* loop ke baad `curr->next = NULL` bhool gaya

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

**Milte-julte (mann ho to):** LC-234 Palindrome Linked List
