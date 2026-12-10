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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [1]->[2]->[3]->[4]->NULL
> ```
>
> 1. 1->2->3->4->NULL ke dabbe aur teer bana
> 2. slow aur fast kahan se shuru karoge? ek jagah chun ke naam likh (baad me dekhna kaunsa beech wala aaya)
> 3. fast ko har chakkar do teer chalna hai: fast->next->next padhne se pehle kya-kya NULL nahi hona chahiye? while ki shart khud likh, kis kram me padhoge?
> 4. shart sach to slow ek teer, fast do teer: purane naam kaat, nayi jagah likh, tasveer dobara
> 5. shart jhoothi tak dohra: slow kahan ruka? sawaal beech ke do me se kaunsa maangta, mila? na mila to shuru ki jagah badal ke dekh
> 6. 1->2->3->NULL pe bhi chala: fast kahan ruka, shart ka kaunsa hissa kaam aaya? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: while me sirf ek check (ya `fast->next` pehle)
>   **Copy pe:** sirf `fast->next != NULL` rakh ke 1->2->3->4 chalao: fast NULL pe pahuncha, agla check kya padhega? ab sirf `fast != NULL` rakh ke 1->2->3 chalao: fast 3 pe, fast->next->next kya hai? dono check kis kram me chahiye, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - while me sirf ek check (ya `fast->next` pehle)  ->  **Sahi:** `fast != NULL && fast->next != NULL`, isi kram me  **Kyun:** koi ek check hataya to `fast->next->next` NULL pe crash.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [1]->[2]->[3]
>       ^    |
>       +----+
> ```
>
> 1. 1->2->3 ke dabbe aur teer bana, 3 ka teer wapas 2 pe; "slow" aur "fast" naam 1 ke upar
> 2. middle wali shart padh; sach?
> 3. har chakkar do kaam: chalna (slow ek, fast do) aur "dono ek dabbe pe?" check. kaunsa pehle? dono kram me pehla chakkar likh: kis kram me bina chale hi "mil gaye" bolta?
> 4. sahi kram se dohra, har baar naam likh: kab ek dabbe pe aaye? fast kabhi NULL pahuncha?
> 5. 1->2->3->NULL pe bhi chala: loop kab ruka, aakhir me kya lautaya? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `slow == fast` check move se PEHLE
>   **Copy pe:** 1->2->NULL (cycle nahi) pe chalne se PEHLE check karo: slow aur fast kahan khade, kya bola? ab pehle chalo phir check: kya bola? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `slow == fast` check move se PEHLE  ->  **Sahi:** move ke BAAD check  **Kyun:** shuru me dono head pe hain, pehle check kiya to turant true.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [3]->[2]->[0]->[-4]
>       ^          |
>       +----------+
> ```
>
> 1. 3->2->0->-4 ke dabbe aur teer bana, -4 ka teer 2 pe; "slow", "fast" naam 3 pe; cycle flag likh (shuru me kya?)
> 2. detect cycle jaisa chala; mile to flag me kya likhoge, aur chalte raho ya ruko? fast ko aage kahan chahiye, soch
> 3. dohra jab tak mile ya shart jhoothi; milne ki jagah gol kar
> 4. cycle nahi mili, ye kaise jaanoge: flag se ya slow aur fast milake? akele dabbe 1->NULL pe dono tareeke chala ke dekh
> 5. entry dhoondhni: find duplicate ka PHASE-2 yaad kar. kaunsa naam kahan bhejoge, har chakkar kitne teer? har baar naam likh; kahan mile?
> 6. wo dabba gol ghere ka kaunsa hai? sheet ki tasveer se milao, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: loop ke baad `if (slow != fast) return NULL`
>   **Copy pe:** akela dabba 1->NULL pe chalao: while ek baar bhi chala? slow aur fast kahan khade, `slow != fast` kya kehta? kya lauta, aur cycle thi bhi? "mile" ka pata kis jagah chalna chahiye tha, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - loop ke baad `if (slow != fast) return NULL`  ->  **Sahi:** alag `cycle` flag, sirf loop ke andar `slow == fast` milne pe true  **Kyun:** 1 node bina cycle pe loop chalta hi nahi, slow == fast == head reh jaate, head return ho jaata (sahi NULL).
>
> </details>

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
                                            //   e.g. 3->2->0->-4->(wapas 2)  (sahi jawab 2):
                                            //     phase-1 (slow, fast): (2, 0) · (0, 2) · (-4, -4) -> mile -4 pe
                                            //     phase-2: slow = head (3), fast -4 pe hi
                                            //     ek-ek kadam: slow 2, fast 2 -> mile = entry 2
                                            //     phase-2 me fast 2 kadam: (2, 0) · (0, 2) · (-4, -4) -> jawab -4 (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> index: [0] [1] [2] [3] [4]
> nums :  1   3   4   2   2
> ```
>
> 1. nums = [1,3,4,2,2] (sheet ka input): index dabbe 0..4 bana. list banani hai: har dabbe se ek teer, kis dabbe pe? dabbe ki value kya bata sakti? teer kheench, duplicate 2 pe kya dikha?
> 2. "slow" aur "fast" naam dabbe 0 pe; while (slow != fast) abhi chalega? to loop se pehle kya karna pada?
> 3. wo pehla kadam kar: slow ek teer, fast do teer; naam nayi jagah
> 4. PHASE-1: jab tak alag, slow ek teer, fast do teer, har baar naam likh; kahan mile?
> 5. PHASE-2: entry dhoondhni hai. kis naam ko 0 pe bhejoge, doosra kahan rahe? ab fast kitne teer chale, 1 ya 2? dono tareeke chala ke dekh, kis tareeke se jis dabbe pe mile us pe do teer aate hain
> 6. jawab dabba likh; apni copy sheet ke PHASE-1 / PHASE-2 trace se milao, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: seedha `while (slow != fast)`
>   **Copy pe:** [2,2,1] pe slow = fast = 0 rakh ke seedha `while (slow != fast)` likho: loop ek baar bhi chala? dekh
> - Pehle likha tha: PHASE-2 me dono 0 pe
>   **Copy pe:** PHASE-1 ke baad slow aur fast dono 0 pe rakh do: PHASE-2 ka while chalega? kya lautega? 0 kisi ki value hai bhi? ek ko kahan se chalna chahiye tha, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - seedha `while (slow != fast)`  ->  **Sahi:** loop se PEHLE ek kadam (`slow = nums[slow], fast = nums[nums[fast]]`)  **Kyun:** dono 0 pe hain, while chalta hi nahi.
> - PHASE-2 me dono 0 pe  ->  **Sahi:** sirf `slow = 0`, fast meet point pe hi rahe  **Kyun:** entry tabhi milti jab ek shuru se aur ek meet point se chale.
>
> </details>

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
                                                  //   e.g. [1,3,4,2,2]  (sahi jawab 2):
                                                  //     pehla kadam: slow = nums[0] = 1, fast = nums[nums[0]] = nums[1] = 3
                                                  //     phase-1 (slow, fast): (3, 4) · (2, 4) · (4, 4) -> mile 4 pe
                                                  //     phase-2, slow = 0: (1, 2) · (3, 4) · (2, 2) -> jawab 2
                                                  //     pehla kadam na ho: slow = fast = 0 -> while chalta hi nahi -> jawab 0 (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [1]->[2]->[2]->[1]->NULL
> ```
>
> 1. 1->2->2->1->NULL ke dabbe aur teer bana; middle wale slow, fast naam chala, mid kahan ruka, gol kar
> 2. reverseList(mid): mid wale hisse pe "prev" naam NULL pe, "curr" mid pe, "nextt" naam ke liye jagah
> 3. har chakkar: nextt naam curr ke aage wale pe, phir curr ka teer kaat ke prev ki taraf bana, prev aur curr naam aage; har line ke baad tasveer dobara
> 4. rev = naya head likh; ab poori tasveer: pehle 2 ka teer kahan hai? head se chalo to kahan tak, rev se kahan tak?
> 5. "head" aur "rev" naam: val milao, dono ek teer aage; kaun pehle NULL? tab rukna ya chalna? while ki shart kya likhoge?
> 6. jawab likh; ab asli list head se padh, kya bachi? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: while me `||`
>   **Copy pe:** 1->2->2->1 pe `||` se chalao: rev NULL ho gaya par head abhi kahan hai? agla compare kya padhega? dekh
> - Pehle likha tha: asli list pe reverse, list wapas nahi
>   **Copy pe:** check ke baad asli list head se padho: 1 -> 2 -> ? kahan ruki? shuru me 4 dabbe the na, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - while me `||`  ->  **Sahi:** `head != NULL && rev != NULL`  **Kyun:** jo pehle NULL ho wahin rukna hai, warna NULL ka `->val` crash.
> - asli list pe reverse, list wapas nahi  ->  **Sahi:** list na todni ho to copy pe chalao  **Kyun:** 2nd half ulta ho jaata, list badal jaati.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [1]->[2]->[3]->NULL      n = 1
> ```
>
> 1. 1->2->3->NULL bana, n = 1; "slow", "fast" naam 1 pe
> 2. hatana end se n-va dabba (3) hai, slow ko uske theek pehle wale dabbe pe rukna hai. slow aur fast me kitne teer ka fasla chahiye? utne teer fast pehle aage chala
> 3. ab dono saath chalenge: kab rukna, fast NULL pe pahunche tab ya fast aakhri dabbe pe ho tab? dono se chala ke dekh slow kahan rukta
> 4. slow ka teer kaat ke kahan jodoge? naya teer bana
> 5. 1->2, n=2 pe fasla wala kadam chala: fast kahan pahuncha? ab dono saath chalne ki shart padh paoge? hatana kise tha, kya lautaoge?
> 6. head se padh, jawab likh; sahi dabba gaya? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `fast == NULL` ka check nahi (ya while ke baad)
>   **Copy pe:** 1->2, n=2 pe fast 2 kadam aage: fast kahan pahuncha? ab `while (fast->next != NULL)` kya padhega? aur end se 2nd dabba kaun hai, kise hatana tha? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `fast == NULL` ka check nahi (ya while ke baad)  ->  **Sahi:** n kadam ke baad, while se PEHLE `if (fast == NULL) return head->next`  **Kyun:** `fast == NULL` = head hi hatana hai, aur `fast->next` NULL pe crash.
>
> </details>

**CODE**
```cpp
Node *removeNthFromEnd(Node *head, int n) { // FAST/SLOW GAP: pehle fast n kadam aage, phir dono saath
    Node *slow = head;                      // dummy nahi, dono head se
    Node *fast = head;
    for (int i = 1; i <= n; i++)
        fast = fast->next;                  // fast n kadam aage -> dono me n ka gap
    if (fast == NULL)
        return head->next;                  // ★ fast list se bahar = head hi hatana hai
                                            //   e.g. [1,2], n 2  (sahi jawab [2]):
                                            //     fast 2 kadam: 1 -> 2 -> NULL
                                            //     fast == NULL -> hatana head (1) hai -> return head->next = [2]
                                            //     ye check na ho: neeche fast->next = NULL->next -> CRASH (GALAT)
    while (fast->next != NULL) {            // ★ fast AAKHRI node pe ruke -> slow hatane wale ke PEHLE
                                            //   e.g. [1,2,3,4,5], n 2  (sahi jawab [1,2,3,5]):
                                            //     fast 2 kadam: fast 3 pe, slow 1 pe
                                            //     fast->next != NULL: (slow 2, fast 4) · (slow 3, fast 5) -> 5->next NULL, ruko
                                            //     slow 3 -> 3->next = 5 -> 4 hata -> [1,2,3,5]
                                            //     fast != NULL likha: ek kadam aur -> slow 4 pe -> 5 hata -> [1,2,3,4] (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [6]->[1]->[6]->[2]->NULL      val = 6
> ```
>
> 1. 6->1->6->2->NULL bana, val = 6; "curr" aur "head" naam pehle 6 pe. "prev" shuru me kahan, head ke peeche koi dabba hai?
> 2. curr 6 = val aur prev ke paas koi dabba nahi: kise hilaoge, head naam ya koi teer? kar, phir curr naam aage; tasveer dobara
> 3. curr 1 != val: prev naam hilega? kahan? curr aage
> 4. curr 6 = val aur prev hai: kaunsa teer kaat ke kahan jodoge? naya teer bana; prev hilega ya wahin rahe? curr aage
> 5. curr 2: wahi faisla; curr NULL tak (saare dabbe hat jaayein, head NULL ho jaaye, to?)
> 6. head naam se padh, jawab likh; har case me prev hilaate to [1,6,6,2] pe kya bachta? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: har case me `prev = curr`
>   **Copy pe:** [1,6,6,2], val=6 pe har case me prev = curr karke chalao: doosre 6 pe prev kis dabbe pe tha, teer kiska badla? ab 1 se padho, list kya bani? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - har case me `prev = curr`  ->  **Sahi:** `prev = curr` SIRF no-match pe  **Kyun:** match pe curr hata hua node hai, prev wahi rahe; warna `[1,6,6,2]`, val=6 fail.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> a: [1]->[4]->NULL
> b: [2]->[3]->NULL
> dummy: [0]
> ```
>
> 1. a: 1->4->NULL, b: 2->3->NULL bana; upar ek dummy dabba, "tail" naam dummy pe; "a", "b" naam pehle dabbon pe
> 2. while ki shart: a aur b dono NULL nahi, `&&` ya `||`? kyun?
> 3. a ka val aur b ka val milao: tail se chhote wale tak naya teer, us list ka naam aage, tail naam aage; tasveer dobara
> 4. dohra jab tak shart sach; kaun pehle NULL hua?
> 5. bache hue dabbe tail ke aage jodo, har baar teer + tail aage
> 6. dummy se padh: pehla kaun? asli list kahan se, kya lautaoge? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `while` me `||`
>   **Copy pe:** a: 1->3, b: 2 pe `||` se chalao: 2 judne ke baad b = NULL, agla compare b->val padhta hai? dekh
> - Pehle likha tha: `return dummy`
>   **Copy pe:** dummy se list padho: pehla number kya aaya? wo a ya b me tha kya, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `while` me `||`  ->  **Sahi:** `&&`, baaki bachi list loop ke baad seedha jodo  **Kyun:** ek list khatam hote hi NULL ka `->val` crash.
> - `return dummy`  ->  **Sahi:** `return dummy->next`  **Kyun:** dummy nakli node hai, asli head uske aage.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> a: [5]->[6]->NULL      (65)
> b: [7]->NULL           (7)
> dummy: [0]
> ```
>
> 1. a: 5->6->NULL, b: 7->NULL bana (ulta padho = 65 + 7); dummy dabba, "tail" naam us pe; carry likh (shuru me kya?)
> 2. while ki shart: a, b ke alawa kis cheez ke bache rehne pe bhi chalna chahiye?
> 3. sum = 0 likh; a hai to sum me a ka val, a naam aage; b hai to b ka val, b aage; carry jodo
> 4. naya dabba bana, usme sum ka aakhri digit; tail se teer naye dabbe pe, tail aage; carry me kya bacha, likh
> 5. dohra: b NULL hone ke baad kya hua? sab khatam par carry bacha to?
> 6. dummy->next se padh, ulta padh ke 65 + 7 se aur sheet ki tasveer se milao; [9] + [1] pe bhi chala, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: while me sirf `l1 || l2`
>   **Copy pe:** a: 9, b: 1 pe `a || b` se chalao: pehle chakkar ke baad loop chala? list kya bani? kaagaz pe 9 + 1 kitna, carry kahan gaya? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - while me sirf `l1 || l2`  ->  **Sahi:** `|| carry > 0` bhi  **Kyun:** 999 + 1 me dono list khatam, carry 1 bacha, ek aur node (leading 1) chahiye.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [dummy]->[1]->[2]->[3]->[4]->NULL
> ```
>
> 1. dummy->1->2->3->4->NULL bana; "prev" naam dummy pe, "first" naam 1 pe
> 2. jodi tabhi badal sakte jab do dabbe hon: kya-kya NULL nahi hona chahiye, kis kram me padhoge ki NULL->next na ho? while ki shart khud likh
> 3. "second" naam first ke aage likh. second ka teer modte hi aage wala dabba (3) kaise milega? pehle use kaun pakdega? naam likh
> 4. jawab ki tasveer (dummy->2->1->3...) dekh: second, first, prev ke teer kis pe jaane chahiye? teeno teer khud bana, har teer ke baad tasveer dobara, koi dabba latka?
> 5. agli jodi se pehle: is jodi ka aakhri dabba ab kaun hai? prev naam kahan, first naam kahan?
> 6. agli jodi pe yahi dohra; dummy->next se padh, jawab likh, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `second->next = first` pehle, `temp` baad me
>   **Copy pe:** pehle 2 ka teer 1 pe modo, phir temp = second->next lo: temp kya aaya? 3 tak ab kaise pahunchoge, dekh
> - Pehle likha tha: advance me `prev = second`
>   **Copy pe:** pehli jodi ke baad prev = 2 rakho, agli jodi (3,4) swap karke prev->next = 4: ab dummy se padho 1 kahan gaya? swap ke baad pehli jodi ka aakhri dabba kaun tha, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `second->next = first` pehle, `temp` baad me  ->  **Sahi:** `temp = second->next` PEHLE bachao  **Kyun:** link badalte hi aage ki list gum.
> - advance me `prev = second`  ->  **Sahi:** `prev = first`  **Kyun:** swap ke baad purana first is jodi ka tail hai.
>
> </details>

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
                                            //   e.g. 1->2->3->4  (sahi jawab 2,1,4,3):
                                            //     shuru: prev = dummy, first = 1
                                            //     round 1: second 2, temp 3 · 2->1, 1->3, dummy->2 => 2,1,3,4 · prev = 1, first = 3
                                            //     round 2: second 4, temp NULL · 4->3, 3->NULL, 1->4 => 2,1,4,3
                                            //     prev = second (2) likha: round 2 me 2->4 juda, 1 bahar -> 2,4,3 (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> NULL   [1]->[2]->[3]->NULL
> ```
>
> 1. 1->2->3->NULL bana; "prev" naam NULL pe, "curr" naam 1 pe, "nextt" ke liye jagah
> 2. curr ka teer kaatne se pehle aage wala dabba kaun pakdega? nextt naam wahan likh
> 3. curr ka teer kaat ke prev ki taraf bana. ab prev aur curr dono aage: kaun pehle hile? ulta kram karke bhi dekh, kis kram me prev galat jagah gaya?
> 4. curr NULL hone tak dohra, har chakkar ki tasveer
> 5. curr kahan, prev kahan? naya head kaun, kya lautaoge? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `curr->next = prev` pehle, `nextt` baad me
>   **Copy pe:** pehle 1 ka teer NULL pe modo, phir nextt = curr->next lo: nextt kya aaya? 2 kahan gaya, dekh
> - Pehle likha tha: `return curr`
>   **Copy pe:** loop khatam hone pe curr kahan hai aur prev kahan? curr lautaya to kya mila, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `curr->next = prev` pehle, `nextt` baad me  ->  **Sahi:** `nextt = curr->next` PEHLE bachao  **Kyun:** link ulatte hi aage ka raasta gum.
> - `return curr`  ->  **Sahi:** `return prev`  **Kyun:** curr NULL pe ruka, prev = aakhri node = naya head.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [1]->[2]->[3]->[4]->[5]->NULL      k = 2
> ```
>
> 1. 1->2->3->4->5->NULL bana, k = 2 (sheet ke VISUAL wala input); box bana reverseKGroup(1)
> 2. gino: "currNode" naam head se k dabbe tak chala, countNode kitna? k se kam hota to kya lautate?
> 3. 3-pointer: prev NULL, curr head, nextt; sirf k chakkar: nextt pehle, curr ka teer prev pe, prev aur curr aage; har chakkar tasveer
> 4. head (1) ka naam dekh: wo ghere me kahan hai, uska teer kahan khula? nextt kise pakde hai? baaki list ka kaam kaun karega, aur wahan se jo lautega use kis dabbe ke teer pe jodoge, 1 ka ya 2 ka? tasveer pe dekh
> 5. naya box: wahi gino-ulta-jodo; teesra box [5] me gino, kya lautaya?
> 6. har box ne kya lautaya? poori list padh, sheet ke VISUAL (JODO) se milao, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: bina gine ulta shuru
>   **Copy pe:** [4,5] pe bina gine 3-pointer chalao: kya bana? sawaal k se kam wale ke liye kya kehta, dekh
> - Pehle likha tha: recurse / stitch galat jagah
>   **Copy pe:** pehla ghera ulta hone ke baad dabbe 1, 3 aur nextt (4) pe ungli rakho: abhi kaunsa dabba ghere ka aakhri hai, uska teer kahan khula hai? aur agle ghere ka pehla kaun pakde hai? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - bina gine ulta shuru  ->  **Sahi:** pehle k node GINO, kam ho to `return head`  **Kyun:** warna leftover (k se kam) bhi ulta ho jaata.
> - recurse / stitch galat jagah  ->  **Sahi:** `head->next = reverseKGroup(nextt, k)`  **Kyun:** `nextt` = agle group ka head, aur `head` ab is group ka TAIL hai.
>
> </details>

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
                                                //   e.g. [1,2,3,4,5], k 2  (sahi jawab 2,1,4,3,5):
                                                //     group 1: 1,2 ulta -> 2->1, prev = 2, nextt = 3
                                                //     head (1) ab tail -> 1->next = reverseKGroup(3) = 4,3,5
                                                //     return prev = 2 -> 2,1,4,3,5
                                                //     stitch na ho: 1->next NULL hi -> 2,1, baaki gum (GALAT)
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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [7]->[13]->[11]->NULL
> random:  7~>NULL   13~>7   11~>13
> ```
>
> 1. upar purani line 7->13->11->NULL bana, random teer alag rang se: 7~>NULL, 13~>7, 11~>13; bagal me mp ka dabba
> 2. PASS 1, "curr" naam 7 pe: naya 7' bana, mp me 7 => 7'; newHead abhi NULL tha to kya karoge? "prev" naam kahan?
> 3. curr 13, phir 11: naya dabba, mp me likh, prev ka teer naye dabbe pe, prev aage; neeche ki line har baar dobara bana
> 4. PASS 2: curr naam 7 pe, "currRand" 7' pe. 7' ka random: kiska random padhoge, 7 ka ya 7' ka? mp me kya mila? teer bana
> 5. curr, currRand dono aage; 13', 11' ke liye wahi
> 6. neeche ki line ke saare teer dekh: koi upar ki line pe gaya? sheet ke SAAR (PASS 1, PASS 2) se milao, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `mp[currRand->random]`
>   **Copy pe:** PASS 2 me 7' (currRand) ka random abhi kya hai? mp me usse kya milega? dekh
> - Pehle likha tha: 1 pass me next aur random dono
>   **Copy pe:** ek hi pass me 7' banate waqt random bhi lagao: 7 ka random 13, kya 13' ab tak bana? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `mp[currRand->random]`  ->  **Sahi:** `mp[curr->random]` (ORIGINAL se padho)  **Kyun:** copy ka random abhi NULL hota.
> - 1 pass me next aur random dono  ->  **Sahi:** 2 PASS (pehle saare clone, phir random)  **Kyun:** random aage ke node pe bhi ho sakta, 1 pass me wo clone bana hi na ho.
>
> </details>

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
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> 0. Sabse pehle sawaal ek baar aur padh aur ek line me bol: kya maang raha hai? (koi node lautana? list badal ke naya head? true / false?)
>
> pehle copy pe ye bana:
>
> ```
> [1]->[2]->[3]->[4]->NULL      stack: |   |
> ```
>
> 1. 1->2->3->4->NULL bana (sheet ke DRY RUN wala input); bagal me stack ka dabba, sab push kar, top kaun? size gin
> 2. kitne chakkar lagenge, size se kya rishta? K likh; "curr" naam 1 pe
> 3. chakkar 1: top (4) ko curr ke baad lagana hai. "topNode" naam top pe (pop). curr ka teer kaatne se pehle kya pakadna padega? naam likh
> 4. ab teer bana taaki 1 ke baad 4 aaye aur 4 ke baad 1 ka purana agla; curr naam kahan jaaye? har teer ke baad tasveer dobara
> 5. chakkar 2: wahi; ab kis dabbe ka teer kis pe hai, koi gol chakkar bana?
> 6. K khatam: curr ka teer kahan? head se padh, kab rukte ho? kya karna pada, kar
> 7. sheet ke DRY RUN (CHAKKAR 1, CHAKKAR 2, AAKHIR) se milao, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: loop ke baad `curr->next = NULL` bhool gaya
>   **Copy pe:** 1->2->3 pe chalao (K = 1): chakkar ke baad 2 ka teer kahan hai? 1 se padhte jao, kab rukte ho? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - loop ke baad `curr->next = NULL` bhool gaya  ->  **Sahi:** `while (K--)` ke baad `curr->next = NULL;`  **Kyun:** beech wala aakhri node abhi bhi purane agle ko point karta, list gol ghoomti rehti.
>
> </details>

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
    //   e.g. 1->2->3->4->5  (sahi jawab 1,5,2,4,3):
    //     K = 5 / 2 = 2 · stack top 5, phir 4
    //     K 1: curr 1: 1->5->2, curr = 2
    //     K 2: curr 2: 2->4->3, curr = 3 -> 3->next = NULL -> 1,5,2,4,3
    //     K = (5 + 1) / 2 = 3 likha: teesre round 3 ka top 3 khud -> 1,5,2,4 (3 gum, GALAT)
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
