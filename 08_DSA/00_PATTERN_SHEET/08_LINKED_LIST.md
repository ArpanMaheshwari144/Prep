# PATTERN 08: LINKED LIST

Yahan pattern kam hain, teer zyada. Teen hi chaal hain: SLOW / FAST, REVERSE (prev / curr / nextt), aur DUMMY node.
Har sawaal me ye dekho: kaunsa pointer KAHAN rukta hai, aur teer kis KRAM me badalte hain.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| beech wala node | slow 1 kadam, fast 2 kadam | Middle |
| chakkar hai ya nahi | wahi slow / fast, mile to chakkar | Cycle |
| chakkar kahan se shuru | mile, phir slow wapas head pe, dono 1-1 kadam | Cycle II |
| array, n + 1 number, value 1 se n, ek dohraya | Cycle II hi, `nums[slow]` = `slow->next` | Find Duplicate |
| list ulti karo | prev / curr / nextt | Reverse |
| k-k ke tukde ulte | Reverse, sirf k baar + baaki pe recursion | Reverse K Group |
| aage se aur peeche se same? | Middle + Reverse, phir dono sire se milao | Palindrome |
| END se n-va node hatao | fast pehle n aage, phir dono 1-1 kadam | Remove Nth |
| ek value wale saare node hatao | prev = aakhri BACHA hua node | Remove Elements |
| do sorted list jodo / do number jodo | dummy + tail | Merge Two, Add Two Numbers |
| paas-paas ke do node badlo | dummy + prev / first / second / temp | Swap Pairs |
| deep copy, node me `next + random` | map: purana -> naya, do pass | Copy Random |
| aage se ek, peeche se ek, baari-baari | saare node stack me | Reorder |

Yahan NAHI: k sorted list jodni ho to wo 14 HEAP me hai (Merge K Lists).

---

## 1. MIDDLE OF THE LINKED LIST ([LC-876](https://leetcode.com/problems/middle-of-the-linked-list/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head · **LAUTANA:** beech wala NODE. Do beech wale hon (even length) to DOOSRA

```
Input:  1 -> 2 -> 3 -> 4 -> 5
Output: node 3
```

**Pehchaan:** length gine bina beech chahiye = fast dugna tez chale. Fast ant pe pahuncha, to slow beech me.

**TEMPLATE** (yahi aage Cycle, Cycle II, Find Duplicate me copy hoga)

```
Node *slow = head;
Node *fast = head;                               dono head se. Isi se even length me doosra beech wala milta
while (fast != NULL && fast->next != NULL)       fast PEHLE poochho, warna NULL ka next padh ke crash
    slow = slow->next;
    fast = fast->next->next;                     do kadam, isliye upar do jaanch: fast bhi, fast->next bhi
return slow;
```

**Fast kahan rukta hai**

```
1 -> 2 -> 3 -> 4 -> 5               slow  2   3            fast  3   5       fast->next NULL, ruka.  slow 3
1 -> 2 -> 3 -> 4 -> 5 -> 6          slow  2   3   4        fast  3   5   NULL        fast NULL, ruka.  slow 4
```

Odd length me fast aakhri node pe rukta, even me NULL pe. Isliye shart me dono jaanch.

[CODE](../08_LINKED_LIST/02_middle_of_linked_list.cpp)

---

## 2. LINKED LIST CYCLE ([LC-141](https://leetcode.com/problems/linked-list-cycle/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head · **LAUTANA:** haan / na (true / false): chakkar hai ya nahi (koi node wapas kisi pichhle node pe point karta)

```
Input:  3 -> 2 -> 0 -> -4 -> (wapas 2)
Output: true
```

**Pehchaan:** chakkar me NULL kabhi nahi aata. Fast tez hai, to ghoom ke slow ko peeche se pakad lega.

**Upar MIDDLE copy kar, bas:**

```
while ke andar, dono ke kadam ke BAAD:
    if (slow == fast) return true;               kadam ke BAAD poochho: shuru me to dono head pe hi hain
return false;                                    fast NULL tak pahunch gaya = list khatam = chakkar nahi
```

```
slow   2    0   -4
fast   0    2   -4          teesre kadam pe dono -4 pe mile
```

[CODE](../08_LINKED_LIST/03_detect_cycle.cpp)

---

## 3. LINKED LIST CYCLE II ([LC-142](https://leetcode.com/problems/linked-list-cycle-ii/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head · **LAUTANA:** wo NODE jahan se chakkar SHURU hota hai. Chakkar nahi to NULL

```
Input:  3 -> 2 -> 0 -> -4 -> (wapas 2)
Output: node 2
```

**Pehchaan:** Cycle wala milan hi pehla hissa hai. Par milne ki jagah (-4) jawab nahi, darwaza (2) chahiye.
Milne ki jagah se darwaza aur head se darwaza, dono ki doori barabar hoti hai (ya farak poore chakkar ka: tab fast ghoom ke wahin aa milta hai).

**Upar CYCLE copy kar, bas:**

```
bool cycle = false;
    if (slow == fast)
        cycle = true;
        break;                                   return true ki jagah. fast yahin khada rahe
if (!cycle) return NULL;                         faisla flag se, "slow != fast" dekh ke nahi (neeche dekho)

slow = head;                                     sirf slow wapas. fast wahin
while (slow != fast)
    slow = slow->next;
    fast = fast->next;                           ab fast bhi EK kadam, do nahi
return slow;
```

**Milne ke baad kya hua, aur flag kyun**

```
milan      :  slow  2   0  -4        fast  0   2  -4          -4 pe mile
slow = head:  slow  3 -> 2           fast  -4 -> 2            ek-ek kadam me dono 2 pe.  return 2

akela [1], chakkar nahi :  pehla while chala hi nahi, slow aur fast dono head pe.
                           "slow == fast hai to chakkar" maante to head lautata.  Sahi NULL.  Isliye flag
```

[CODE](../08_LINKED_LIST/13_linked_list_cycle_ii.cpp)

---

## 4. FIND THE DUPLICATE NUMBER ([LC-287](https://leetcode.com/problems/find-the-duplicate-number/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** n + 1 number, har value 1 se n, ek number dohraya · **SHART:** array badalna mana, extra jagah bhi nahi · **LAUTANA:** wo dohraya NUMBER

```
Input:  nums = [1, 3, 4, 2, 2]
Output: 2
```

**Pehchaan:** array ko list maano: index i ka `next` = `nums[i]`.
Do index ek hi value rakhte hain, to us value wale index pe DO teer aate hain = chakkar ka darwaza = dohraya number.

```
index:  0  1  2  3  4
nums :  1  3  4  2  2
teer :  0 -> 1 -> 3 -> 2 -> 4 -> 2 -> 4 ...          index 2 pe do teer aaye (3 se aur 4 se)
```

**Upar CYCLE II copy kar, node ki jagah index, `slow->next` ki jagah `nums[slow]`:**

```diff
  int slow = 0, fast = 0;                          head ki jagah index 0
- slow = nums[slow], fast = nums[nums[fast]];      while se PEHLE ek kadam
  while (slow != fast)                             Cycle II ka if + break nahi: shart hi "mile to ruko" hai
      slow = nums[slow];                           slow->next
      fast = nums[nums[fast]];                     fast->next->next
  slow = 0;                                        slow = head.  Flag nahi: yahan chakkar pakka hai
  while (slow != fast)
      slow = nums[slow];
      fast = nums[fast];                           ab EK kadam
  return slow;
```

**Ye laal kyun:** Cycle II me milne ki jaanch loop ke ANDAR thi, kadam ke baad. Yahan jaanch loop ki shart me hai,
aur shuru me dono 0 pe barabar hain. Ye line na ho to pehla while chalta hi nahi.

```
laal line ke bina :  slow 0, fast 0.  Dono while turant khatam.  return 0.   Sahi 2

laal line ke saath:
pehle ek kadam     slow 1     fast 3
pehla while        slow 3  2  4        fast 4  4  4          index 4 pe mile
slow = 0
doosra while       slow 1  3  2        fast 2  4  2          index 2 pe mile.  return 2
```

**Chaaron ek nazar me**

| | Middle | Cycle | Cycle II | Find Duplicate |
|---|---|---|---|---|
| shuru | dono head | dono head | dono head | dono 0, phir ek kadam pehle |
| pehla loop kab ruka | fast ya fast->next NULL | mile, ya NULL | mile (`break`), ya NULL | mile (shart me hi) |
| uske baad | - | - | slow = head, dono 1-1 | slow = 0, dono 1-1 |
| jawab | slow | true / false | jahan dobara mile | jahan dobara mile |

[CODE](../08_LINKED_LIST/12_find_duplicate_number.cpp)

---

## 5. REVERSE LINKED LIST ([LC-206](https://leetcode.com/problems/reverse-linked-list/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head · **SHART:** POORI list ulti · **LAUTANA:** naya head

```
Input:  1 -> 2 -> 3 -> 4 -> 5
Output: 5 -> 4 -> 3 -> 2 -> 1
```

**Pehchaan:** har node ka teer peeche ghumana hai. Teer ghumate hi aage ka raasta kho jaata, isliye 3 pointer.

**TEMPLATE** (yahi aage Reverse K Group aur Palindrome me copy hoga)

```
Node *prev = NULL;                           purana head naya aakhri banega, uska teer NULL pe
Node *curr = head;
Node *nextt = head;
while (curr != NULL)
    nextt = curr->next;                      1. PEHLE aage wala pakdo, warna agli line ke baad wo kho jaata
    curr->next = prev;                       2. teer ulta
    prev = curr;                             3. prev aage
    curr = nextt;                            4. curr aage
return prev;                                 curr NULL pe ruka. prev aakhri node pe = naya head
```

**Chaar line isi kram me kyun**

```
                 prev    curr    nextt
shuru            NULL     1                  NULL    1 -> 2 -> 3 -> NULL
round 1           1       2       2          NULL <- 1    2 -> 3 -> NULL
round 2           2       3       3          NULL <- 1 <- 2    3 -> NULL
round 3           3      NULL    NULL        NULL <- 1 <- 2 <- 3
                                             return prev = 3

round 1 me line 2 pehle likhte: 1 ka teer NULL pe chala gaya, ab 2 tak pahunchne ka koi raasta nahi.
```

[CODE](../08_LINKED_LIST/01_reverse_linked_list.cpp)

---

## 6. REVERSE NODES IN K-GROUP ([LC-25](https://leetcode.com/problems/reverse-nodes-in-k-group/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head + k · **SHART:** har k node ka tukda ulta, aakhir me k se kam bachein to waise hi · **LAUTANA:** naya head

```
Input:  1 -> 2 -> 3 -> 4 -> 5,  k = 2
Output: 2 -> 1 -> 4 -> 3 -> 5
```

**Pehchaan:** Reverse hi hai, bas ek baar me sirf k node. Baaki list ke liye wahi function dobara (recursion).

**Upar REVERSE copy kar, bas:**

```
pehle GINO (alag pointer currNode se):
while (currNode && countNode < k)
    currNode = currNode->next;
    countNode++;
if (countNode != k) return head;                 k se kam bache: waise hi lautao

while (curr && count < k)                        while (curr != NULL) ki jagah: sirf k baar
    ... REVERSE ki chaaron line ...
    count++;

if (nextt != NULL)
    head->next = reverseKGroup(nextt, k);        head ab is tukde ka AAKHRI. nextt = agle ka pehla
return prev;                                     is tukde ka naya head
```

**`head->next` hi kyun**

```
call 1  (head 1)    gina 2       2 -> 1       nextt = 3       1 ab tukde ka aakhri:  1 -> call 2 ka jawab
call 2  (head 3)    gina 2       4 -> 3       nextt = 5       3 -> call 3 ka jawab
call 3  (head 5)    gina 1, 1 != 2            return 5, waise hi

jud ke:  2 -> 1 -> 4 -> 3 -> 5
```

[CODE](../08_LINKED_LIST/11_reverse_nodes_k_group.cpp)

---

## 7. PALINDROME LINKED LIST ([LC-234](https://leetcode.com/problems/palindrome-linked-list/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head · **LAUTANA:** haan / na (true / false): aage se aur peeche se ek jaisi padhi jaati hai?

```
Input:  1 -> 2 -> 3 -> 2 -> 1
Output: true
```

**Pehchaan:** peeche se padh nahi sakte. To beech pakdo (MIDDLE), doosra aadha ulta karo (REVERSE), phir dono sire se milao.

**Upar MIDDLE aur REVERSE dono copy kar, bas:**

```
Node *mid = middleNode(head);                    3
Node *rev = reverseList(mid);                    rev  : 1 -> 2 -> 3 -> NULL
                                                 head : 1 -> 2 -> 3 -> NULL        dono usi ek 3 pe khatam
while (head != NULL && rev != NULL)              && : jo pehle NULL ho wahin ruko. || pe NULL ka val, crash
    if (head->val == rev->val)
        head = head->next;
        rev = rev->next;
    else
        return false;
return true;
```

Reverse ke baad 3 ka teer NULL pe hai, par pehle wale 2 ka teer abhi bhi 3 pe. Isliye head wali chain bhi 3 pe rukti hai.
Even length (1 -> 2 -> 2 -> 1) me rev wali chain chhoti hoti hai (1 -> 2), wo pehle NULL hoti hai.

[CODE](../08_LINKED_LIST/04_palindrome_linked_list.cpp)

---

## 8. REMOVE NTH NODE FROM END OF LIST ([LC-19](https://leetcode.com/problems/remove-nth-node-from-end-of-list/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head + n · **SHART:** END se gina hua n-va node hatao, sirf EK · **LAUTANA:** head (head hi hata to naya head)

```
Input:  1 -> 2 -> 3 -> 4 -> 5,  n = 2
Output: 1 -> 2 -> 3 -> 5
```

**Pehchaan:** end se ginna hai par peeche nahi chal sakte. Fast ko pehle n aage bhejo, phir dono saath.
Yahan fast do kadam NAHI chalta (Middle jaisa nahi): dono ek-ek kadam, bas beech me n ka faasla.

**TEMPLATE**

```
Node *slow = head;
Node *fast = head;
for (int i = 1; i <= n; i++)
    fast = fast->next;                           fast n aage
if (fast == NULL) return head->next;             while se PEHLE: fast list ke bahar = head hi hatana tha
while (fast->next != NULL)                       fast AAKHRI node pe ruke. Middle me NULL tak jaata tha
    slow = slow->next;
    fast = fast->next;
slow->next = slow->next->next;                   while ke BAHAR, ek hi baar
return head;
```

**Slow kahan rukta hai**

```
n = 2          fast 2 aage:  slow 1,  fast 3
kadam 1        slow 2,  fast 4
kadam 2        slow 3,  fast 5          fast->next NULL, ruka
                                        slow 3 pe = hatne wale 4 se EK PEHLE.  3 ka teer 5 pe

"fast != NULL" likhte to ek kadam aur: slow 4 pe pahunchta, 4 ki jagah 5 hat-ta.

1 -> 2,  n = 2 :  fast 2 aage = NULL.  Hatana 1 (head) tha.  if na ho to while me fast->next pe crash.
```

[CODE](../08_LINKED_LIST/06_remove_nth_from_end.cpp)

---

## 9. REMOVE LINKED LIST ELEMENTS ([LC-203](https://leetcode.com/problems/remove-linked-list-elements/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head + val · **SHART:** jitne bhi node ki value val hai, SAB hatao (head bhi ho sakta) · **LAUTANA:** naya head

```
Input:  1 -> 2 -> 6 -> 3 -> 4 -> 5 -> 6,  val = 6
Output: 1 -> 2 -> 3 -> 4 -> 5
```

**Pehchaan:** node hatana = uske PEHLE wale ka teer aage karna. To pehle wala (prev) yaad rakhna hai.
Yahan dummy nahi liya, isliye head hatne ka alag `if` hai.

**TEMPLATE**

```
Node *prev = NULL;                               prev = aakhri BACHA hua node. Shuru me koi nahi
Node *curr = head;
while (curr != NULL && head != NULL)
    if (curr->val == val && prev == NULL)
        head = head->next;                       ab tak koi bacha hi nahi: head hi aage karo
    else if (curr->val == val && prev != NULL)
        prev->next = curr->next;                 beech wala hata. prev WAHIN khada rahe
    else
        prev = curr;                             SIRF tab, jab curr bach gaya
    curr = curr->next;                           teeno case ke baad
return head;
```

**`prev = curr` sirf else me kyun**

```
1 -> 6 -> 6 -> 2,  val = 6

sahi          :  pehla 6 hata, prev 1 pe hi.  Doosra 6 hata, 1 ka teer 2 pe.         1 -> 2
har baar prev :  pehla 6 hata, par prev us hate hue 6 pe chala gaya.
                 Doosre 6 pe teer us hate hue 6 ka badla, 1 ka nahi.                 1 -> 6 -> 2
```

[CODE](../08_LINKED_LIST/09_remove_elements.cpp)

---

## 10. MERGE TWO SORTED LISTS ([LC-21](https://leetcode.com/problems/merge-two-sorted-lists/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** do SORTED list · **SHART:** dono ke node jod ke ek sorted list · **LAUTANA:** us ek list ka head

```
Input:  a = 1 -> 2 -> 4,   b = 1 -> 3 -> 4
Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4
```

**Pehchaan:** dono ke aage wale me se chhota uthao, peeche jodte jao.
Pehla node kaun banega pata nahi. Uske liye alag `if` na likhna pade, isliye aage ek nakli node (dummy).

**TEMPLATE** (yahi dummy + tail aage Add Two Numbers me copy hoga)

```
Node *dummy = new Node(0);                       nakli head. Remove Elements me head ka alag if tha
Node *tail = dummy;                              tail = nayi list ka aakhri node, jodna hamesha iske peeche
while (a != NULL && b != NULL)                   && : ek khatam hote hi ruko. || likha to NULL ka val, crash
    if (a->val <= b->val)                        barabar bhi yahin
        tail->next = a;
        a = a->next;
        tail = tail->next;
    else if (b->val < a->val)
        tail->next = b;
        b = b->next;
        tail = tail->next;
while (a != NULL)                                jo bacha wo peeche jodo
    tail->next = a;  a = a->next;  tail = tail->next;
while (b != NULL)
    tail->next = b;  b = b->next;  tail = tail->next;
return dummy->next;                              dummy nakli tha, asli head uske aage
```

**`<=` kyun**

```
a ka 1,  b ka 1 :   "a < b" aur "b < a" likhte to dono jhooth.  Na a hilta, na b.  Loop atak jaata.
                    <= se barabar wala a ki taraf gaya, a aage badha.
```

[CODE](../08_LINKED_LIST/05_merge_two_sorted_lists.cpp)

---

## 11. ADD TWO NUMBERS ([LC-2](https://leetcode.com/problems/add-two-numbers/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** do list, har node me ek digit, number ULTA rakha (ikai pehle) · **LAUTANA:** dono number ka sum, wo bhi ulti list me: NAYI list ka head

```
Input:  a = 2 -> 4 -> 3,   b = 5 -> 6 -> 4          (342 + 465)
Output: 7 -> 0 -> 8                                 (807)
```

**Pehchaan:** ikai pehle rakhi hai, to head se hi jodte chalo, haath ka carry aage le jao. Nayi list = dummy + tail.

**Upar MERGE TWO ka dummy + tail copy kar, bas:**

```
int carry = 0;
while (a != NULL || b != NULL || carry > 0)      Merge me && tha. Yahan || : ek list lambi ho to bhi chalo,
    int sum = 0;                                 aur dono khatam par carry bacha ho to bhi (99 + 1 ka 1)
    if (a != nullptr)                            || ki wajah se a ya b NULL ho sakta, isliye har ek ki jaanch
        sum += a->val;
        a = a->next;
    if (b != nullptr)
        sum += b->val;
        b = b->next;
    sum += carry;
    tail->next = new Node(sum % 10);             Merge me purane node jode the. Yahan NAYA node banta hai
    tail = tail->next;
    carry = sum / 10;
return dummy->next;
```

```
round    a   b   carry    sum     node    naya carry
  1      2   5     0       7       7         0
  2      4   6     0      10       0         1
  3      3   4     1       8       8         0
```

[CODE](../08_LINKED_LIST/07_add_two_numbers.cpp)

---

## 12. SWAP NODES IN PAIRS ([LC-24](https://leetcode.com/problems/swap-nodes-in-pairs/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list ka head · **SHART:** har do paas-paas wale node ki jodi badlo, NODE badalne hain, value nahi · **LAUTANA:** naya head

```
Input:  1 -> 2 -> 3 -> 4
Output: 2 -> 1 -> 4 -> 3
```

**Pehchaan:** head khud badlega (2 aage aayega), isliye dummy.
Ek jodi badalne me teen teer badalte hain, aur jodi se PEHLE wala node bhi chahiye (prev).

**TEMPLATE**

```diff
  Node *dummy = new Node(0);
  Node *prev = dummy;                              prev = jodi se PEHLE wala
  prev->next = head;
  Node *first = head;
  while (prev->next != nullptr && first->next != nullptr)      poori jodi (do node) bachi ho tabhi
                                                   prev->next PEHLE: jodi khatam to first NULL, first->next crash
      Node *second = first->next;
      Node *temp = second->next;                   agli jodi ka pehla. PEHLE pakdo, warna kho jaata
      second->next = first;                        2 -> 1
      first->next = temp;                          1 -> 3
      prev->next = second;                         dummy -> 2
-     prev = first;
      first = temp;
  return dummy->next;
```

**Ye laal kyun:** jodi badalne ke baad `first` peeche chala gaya hai. Agli jodi se PEHLE wala ab `first` hai, `second` nahi.

```
jodi (1, 2) ke baad :   dummy -> 2 -> 1 -> 3 -> 4            agli jodi (3, 4) se pehle 1 khada hai

prev = first  (1)   :   agle round me 1 -> 4.        dummy -> 2 -> 1 -> 4 -> 3        sahi
prev = second (2)   :   agle round me 2 -> 4.        dummy -> 2 -> 4 -> 3             1 list se bahar
```

[CODE](../08_LINKED_LIST/08_swap_nodes_in_pairs.cpp)

---

## 13. COPY LIST WITH RANDOM POINTER ([LC-138](https://leetcode.com/problems/copy-list-with-random-pointer/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list, node me val, next, random (kisi bhi node pe, ya NULL) · **SHART:** saare node naye, copy ka random bhi copy wale node pe, purani list pe nahi · **LAUTANA:** nayi copy ka head

```
Input:  7 -> 13 -> 11 -> 10 -> 1
        random:  7 ka NULL,  13 ka 7,  11 ka 1,  10 ka 11,  1 ka 7
Output: wahi shakal, par saare node naye
```

**Pehchaan:** "deep copy" + `next + random`. Purane node se uska naya node dhoondhna padega = map.
(Node me `neighbors` list ho to wo 13 GRAPHS ka Clone Graph hai. Wahi map, wahan BFS.)

**TEMPLATE**

```
unordered_map<Node *, Node *> mp;                purana -> uska naya

PASS 1: saare naye node banao, next jodo
curr = head,  newHead = NULL,  prev = NULL
while (curr)
    Node *temp = new Node(curr->val);
    mp[curr] = temp;
    if (newHead == NULL)                         pehla naya node: peeche jodne ko koi nahi
        newHead = temp;
        prev = newHead;
    else
        prev->next = temp;
        prev = temp;
    curr = curr->next;

PASS 2: random lagao
curr = head;                                     dono pointer wapas shuru pe: curr purani list pe,
Node *currRand = newHead;                        currRand nayi list pe. Dono saath chalenge
while (curr)
    if (curr->random == NULL)
        currRand->random = NULL;
    else
        currRand->random = mp[curr->random];     PURANE ka random padho, mp se uska naya uthao
    curr = curr->next;
    currRand = currRand->next;
return newHead;
```

**Random ke liye alag pass kyun**

```
11 ka random 1 hai, aur 1 list me 11 ke AAGE hai.
ek hi pass me 11 pe pahunche   :  1' abhi bana hi nahi, mp[1] khaali
pass 1 ke baad                 :  saare naye ban chuke.  mp[1] = 1',  11' ka random 1'

naye ka random padhte (currRand->random) to wo abhi khaali hai.  Isliye PURANE (curr) ka padhna hai.
```

[CODE](../08_LINKED_LIST/10_copy_list_random_pointer.cpp)

---

## 14. REORDER LIST ([LC-143](https://leetcode.com/problems/reorder-list/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** list L0 -> L1 -> ... -> Ln · **SHART:** order banao L0 -> Ln -> L1 -> Ln-1 -> ... · **LAUTANA:** kuch nahi, USI list ko badlo

```
Input:  1 -> 2 -> 3 -> 4
Output: 1 -> 4 -> 2 -> 3
```

**Pehchaan:** aage se ek, peeche se ek. Peeche wala node chahiye = saare node stack me, top hi peeche wala.

**TEMPLATE**

```diff
  if (head == NULL) return;
  while (curr != NULL)                             saare node stack me, saath me size gino
      st.push(curr);
      size++;
      curr = curr->next;

  int K = size / 2;                                sirf aadhe round: har round me ek peeche wala ghusta hai
  curr = head;
  while (K--)
      Node *topNode = st.top();
      st.pop();
      Node *temp = curr->next;                     curr ka purana agla bacha lo
      curr->next = topNode;                        1 -> 4
      topNode->next = temp;                        4 -> 2
      curr = temp;
- curr->next = NULL;
```

**Ye laal kyun:** loop ke baad `curr` naya aakhri node hai, par uska teer abhi bhi purani jagah pe hai. List gol ghoomti rehti.

```
stack (top se): 4 3 2 1       size 4,  K = 2

round 1   curr 1   top 4   temp 2      1 -> 4,  4 -> 2       1 -> 4 -> 2 -> 3 -> (3 ka teer abhi bhi 4 pe)
round 2   curr 2   top 3   temp 3      2 -> 3,  3 -> 3       1 -> 4 -> 2 -> 3 -> 3 -> 3 ...
curr = 3
curr->next = NULL                                            1 -> 4 -> 2 -> 3 -> NULL
```

[CODE](../08_LINKED_LIST/14_reorder_list.cpp)
