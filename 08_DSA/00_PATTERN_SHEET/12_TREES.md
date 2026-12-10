## PATTERN 12 — TREES (recursion)


> [!IMPORTANT]
> **BROAD IDEA:** har tree-Q = RECURSION on TreeNode(val, left, right).
> 3 cheez -> BASE (null pe return) · dono taraf RECURSE · COMBINE.
>
> **KAB:** TreeNode diya · depth / height / path / same / mirror · level-wise · BST
>
> **★ DHYAAN:** BST ka inorder = sorted

### Recurse PEHLE ya baad?

> [!IMPORTANT]
> **ORDER:** kaam recursion-RESULT pe depend kare -> recurse-PEHLE (post-order); independent -> free.

### CORE (har tree-Q bas yehi 4 line; sirf BASE + COMBINE badalte):

```
     solve(node) {
         if (node == NULL) return BASE;      // (1) base -> null pe ruko
         left  = solve(node->left);          // (2) node->left = NEECHE bhejo (call)
         right = solve(node->right);         // (3) left / right = jo VALUE wapas aayi (child ka jawab)
         return COMBINE(left, right);        // (4) apna jawab banao -> parent ko do (jawab neeche se upar)
     }
```

### Q1-Q4 FAISLE (kaunsa BASE / COMBINE / return)

```
     // Q1 root->left (asli bachcha: recurse · LEAF check · swap) vs left (return value: COMBINE me)
     // Q1b return type: bool -> seedha call ||/&& (variable nahi) · node -> LCA
     //     · int dobara chahiye -> variable
     // Q2 COMBINE: gehra/bada -> max · dono side match -> && · koi ek path -> || · node dhundo -> node return
     //    special condition kuch Q me: path-sum -> LEAF pe check · LCA -> root == p || q
     // Q3 answer seedha bane -> RETURN · parent ko height chahiye -> height RETURN + answer GLOBAL (diameter)
     // Q4 subtree se bane (height / sum) -> UPAR return · target path pe -> value NEECHE carry (path-sum)
```

### DEBUG (poora trace nahi)

```
     // DEBUG: poora trace mat karo. (1) maano left/right mil gaya, bas "is node pe kya" socho
     //   (2) base + 2-3 node ka chhota tree haath se check (3) print: enter-print null-check ke BAAD
     //   (warna null->val crash), result variable me lo -> print + return dono
```

### TASVEER (FLOW -- calls NEECHE jaati, JAWAB upar BUBBLE hota):

```
         [A]
        /   \
      [B]   [C]
      /  \
    [D]  [E]

    solve(A)
      line2:  left  = solve(B) ──► neeche gaya
                   solve(B):  left=solve(D), right=solve(E) ─► DONO ka COMBINE ═► B ka jawab ─► A ki 'left'
      line3:  right = solve(C) ──► neeche gaya
                   solve(C):  ... ─► COMBINE ═► C ka jawab ─► A ki 'right'
      line4:  return COMBINE(left, right) ═════════════════► FINAL ANSWER

    -> har node SIRF apne 2 bachchon ka jawab leta -> apna banata -> upar deta. poora tree ek saath NAHI.
    -> null pe BASE -> phir jawab neeche se upar chadhta -> root pe final.
```

### Ek edge



████████████████████████████████

### ▸ 3 DFS TRAVERSALS (LC-144 / 94 / 145)

**SAWAAL** Binary tree ka root diya hai. Tree ke nodes ki values teen kram me lautao: preorder (node, left, right), inorder (left, node, right) aur postorder (left, right, node).

- **e.g.** `[1,2,3,4,5] -> pre 1 2 4 5 3 · in 4 2 5 1 3 · post 4 5 2 3 1`
- **kyun:** pre = root pehle (1, phir 2 ka subtree 2 4 5, phir 3); in = left-root-right; post = root sabse baad
- **aur e.g.** `[1,null,2,3] -> pre 1 2 3 · in 1 3 2 · post 3 2 1` · `[] -> teeno []`

```
      1
     / \
    2   3
   / \
  4   5
sirf 1 (node) kab likha, wahi badalta: pehle (pre) · 2 ke subtree ke baad (in) · sabse aakhir (post)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>     1
>    / \
>   2   3
> ```
>
> 1. [1,2,3] ped bana (1 ke neeche 2, 3); teen khaali line pre, in, post
> 2. har call ka box: NULL ke box me kya karoge? warna box me teen kaam: left box chalana, right box chalana, apna val likhna
> 3. pre ka matlab "root pehle": preorder(1) ke box me teeno kaam kis kram me rakhoge? chala ke pre line bhar
> 4. in = "root beech me": inorder ke box me kram kya? chala ke in line bhar
> 5. post = "root aakhir me": kram kya? chala ke post line bhar
> 6. teeno me kya badla, ghoomna ya sirf val likhne ki jagah? dekh

**CODE**
```cpp
void preorder(TreeNode *root, vector<int> &res) {    // PRE = VISIT -> left -> right (root pehle)
    if (!root)
        return;
    res.push_back(root->val);               // VISIT
    preorder(root->left, res);
    preorder(root->right, res);
}

void inorder(TreeNode *root, vector<int> &res) {     // IN = left -> VISIT -> right (beech)
    if (!root)
        return;
    inorder(root->left, res);
    res.push_back(root->val);               // VISIT
    inorder(root->right, res);
}

void postorder(TreeNode *root, vector<int> &res) {   // POST = left -> right -> VISIT (baad)
    if (!root)
        return;
    postorder(root->left, res);
    postorder(root->right, res);
    res.push_back(root->val);               // VISIT
}                                           // ★ teeno SAME recursion, sirf VISIT ki JAGAH badalti
```

**Milte-julte (mann ho to):** LC-589 N-ary Tree Preorder Traversal · LC-590 N-ary Tree Postorder Traversal



████████████████████████████████

#### ── FAMILY: recurse + COMBINE (answer = return-value; jo combine karo wahi return) ──

### ▸ MAX DEPTH (LC-104)

**SAWAAL** Binary tree ka root diya hai. Root se sabse door wale leaf tak raste me kitne node aate hain, wo lautao. Khaali tree pe 0.

- **e.g.** `[3,9,20,null,null,15,7] -> 3`
- **kyun:** sabse lamba rasta 3 -> 20 -> 15 (ya 7) = 3 node
- **aur e.g.** `[1,null,2] -> 2` · `[] -> 0`

```
    3
   / \
  9   20
     /  \
   15    7
sabse lamba: 3 -> 20 -> 15 = 3 NODE (edge nahi gine)
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> 1. [3,9,20,null,null,15,7] ped bana; NULL ka box kya lautayega, likh
> 2. maxDepth(9) ka box: left box, right box ka jawab likh, khud kya lautaya?
> 3. maxDepth(15) aur maxDepth(7) ke box, phir maxDepth(20): dono bachchon ka jawab likh, khud kya lautaya?
> 4. maxDepth(3) ka box: left (9 se), right (20 se), khud kya lautaya? likh
> 5. root se sabse door leaf tak node gin ke milao, dekh

**CODE**
```cpp
int maxDepth(TreeNode *root) {
    if (!root)
        return 0;                           // base: null -> 0
    int left = maxDepth(root->left);
    int right = maxDepth(root->right);
    return 1 + max(left, right);            // ★ khud = 1 + gehri branch
}
```

**Milte-julte (mann ho to):** LC-559 Maximum Depth of N-ary Tree



████████████████████████████████

### ▸ INVERT TREE (LC-226)

**SAWAAL** Binary tree ka root diya hai. Har node ke left aur right bachche aapas me badal do (tree ka aaina), aur root lautao.

- **e.g.** `[4,2,7,1,3,6,9] -> [4,7,2,9,6,3,1]`
- **kyun:** 4 ke bachche 2,7 -> 7,2; 2 ke 1,3 -> 3,1; 7 ke 6,9 -> 9,6
- **aur e.g.** `[2,1,3] -> [2,3,1]` · `[] -> []`

```
     4                  4
   /   \              /   \
  2     7     ->     7     2
 / \   / \          / \   / \
1   3 6   9        9   6 3   1
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>     2
>    / \
>   1   3
> ```
>
> 1. [2,1,3] ped bana (2 ke neeche 1, 3), bagal me uska aaina bana
> 2. NULL ka box kya lautata? invertTree(1) ka box: dono bachche NULL, kya badla, kya lautaya?
> 3. invertTree(3) ka box: wahi
> 4. invertTree(2) ka box: aaine se milao, kya badalna pada, sirf likhe numbers ya poore bachche (unke neeche sab samet)? kar, naya ped bana; kya lautaya?
> 5. bachchon ke box pehle chalaye ya badalna pehle kiya, farak pada? dono kram se chala ke dekh
> 6. [4,2,7,1,3,6,9] pe 4 pe sirf numbers badal ke dekh: 7 likhe node ke neeche kaun bacha? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: values swap
>   **Copy pe:** [4,2,7,1,3,6,9] pe 4 pe sirf values 2 aur 7 badlo: 7 likhe node ke neeche ab kaun hain, 1,3 ya 6,9? aaina bana? aur leaf 1 pe bachchon ki value badalne jao to kya padhoge? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - values swap  ->  **Sahi:** POINTERS swap `swap(root->left, root->right)`  **Kyun:** value-swap me sirf 2 number badalte (poori branch nahi), aur leaf pe `null->val` crash.
>
> </details>

**CODE**
```cpp
TreeNode *invertTree(TreeNode *root) {
    if (!root)
        return nullptr;                     // base: null -> null
    invertTree(root->left);                 // recurse dono (order FREE)
    invertTree(root->right);
    swap(root->left, root->right);          // ★ TRAP: POINTERS swap (poori branch badalti), values NAHI
    return root;                            //   value-swap = sirf 2 number + leaf pe null->val CRASH
}
```

**Milte-julte (mann ho to):** LC-951 Flip Equivalent Binary Trees



████████████████████████████████

### ▸ SAME TREE (LC-100)

**SAWAAL** Do binary tree p aur q diye hain. Kya dono ka dhaancha aur har node ki value bilkul ek jaisi hai? true ya false lautao.

- **e.g.** `p=[1,2], q=[1,null,2] -> false`
- **kyun:** values same (1,2) par p me 2 LEFT child, q me RIGHT child; structure alag
- **aur e.g.** `p=[1,2,3], q=[1,2,3] -> true` · `p=[1,2,1], q=[1,1,2] -> false`

```
p:   1          q:   1
    /                 \
   2                   2
values same, par 2 ek me LEFT, doosre me RIGHT -> false
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> p:   1         q:   1
>     / \            /
>    2   3          2
> ```
>
> 1. p = [1,2,3], q = [1,2,null]: dono ped bagal-bagal bana
> 2. isSameTree(1, 1) ka box: dono NULL? ek NULL? val alag? har sawaal likh, kis kram me poochha?
> 3. left box isSameTree(2, 2): yahi sawaal, phir uske bachchon ke box (NULL, NULL) kya lautate?
> 4. right box isSameTree(3, NULL): kaunsa sawaal pakdega, val pehle poochte to kya padhte? kya lautaya?
> 5. root box me left aur right ka jawab kaise joda, kya lautaya? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `p->val` pehle compare
>   **Copy pe:** p=[1,2], q=[1,null,2] pe left jodi (2, NULL) pe pehle p->val == q->val poochho: q->val kya padhega? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `p->val` pehle compare  ->  **Sahi:** null checks PEHLE, phir `p->val`  **Kyun:** ek tree null ho to `null->val` crash.
>
> </details>

**CODE**
```cpp
bool isSameTree(TreeNode *p, TreeNode *q) {
    if (p == NULL && q == NULL)
        return true;                        // dono null -> true
    if (p == NULL && q != NULL)             // ★ null checks PEHLE: warna null->val crash
        return false;                       // ek null -> false
    if (p != NULL && q == NULL)             //   (clean base: if (!p || !q) return p == q;)
        return false;
    if (p->val != q->val)
        return false;                       // val alag -> yahin false, recurse nahi
    else if (p->val == q->val)
        return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);   // && : DONO side match
    return false;
}
```

**Milte-julte (mann ho to):** LC-572 Subtree of Another Tree



████████████████████████████████

### ▸ SYMMETRIC TREE (LC-101)

**SAWAAL** Binary tree ka root diya hai. Kya tree beech se aaine jaisa hai, matlab left hissa right hisse ka ulta roop hai? true ya false lautao.

- **e.g.** `[1,2,2,3,4,4,3] -> true`
- **kyun:** left 2 ke bachche 3,4 aur right 2 ke 4,3; bahar-bahar 3=3, andar-andar 4=4
- **aur e.g.** `[1,2,2,null,3,null,3] -> false` · `[1] -> true`

```
       1
     /   \
    2     2
   / \   / \
  3   4 4   3
bahar-bahar 3 = 3, andar-andar 4 = 4 -> true
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar SAME TREE ka bhai.
- Same Tree me do alag ped the aur left se left, right se right milaya. Yahan ped ek hi hai: milaan kin do hisson ka, aur kaunsa bachcha kisse milega?
- copy pe [1,2,2,3,4,4,3] bana: left 2 ka left (3) right 2 ke kis bachche se milna chahiye taaki aaina bane?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>        1
>      /   \
>     2     2
>    / \   / \
>   3   4 4   3
> ```
>
> 1. [1,2,2,3,4,4,3] ped bana, root ke beech khadi line khinch
> 2. isSymmetric(root) ka box: milaan kisse shuru, root khud ya uske do bachche? likh
> 3. isSameTree(left 2, right 2) ka box: null checks, val; phir kaunsi do jodiyan aage bhejoge taaki aaina bane? likh
> 4. un dono box ko chala (bahar wale, andar wale), har box ne kya lautaya?
> 5. upar jod ke jawab likh; same tree ke code se kaunsi line badli? dekh

**CODE**
```cpp
bool isSameTree(TreeNode *p, TreeNode *q) { // same tree ka hi base (dono null / ek null / val alag)
    if (p == NULL && q == NULL)
        return true;
    if (p == NULL && q != NULL)             // null checks PEHLE: warna null->val crash
        return false;
    if (p != NULL && q == NULL)
        return false;
    if (p->val != q->val)
        return false;
    else if (p->val == q->val)
        return isSameTree(p->left, q->right) && isSameTree(p->right, q->left);   // ★ CROSS = mirror
    return false;
}

bool isSymmetric(TreeNode *root) {
    if (!root)
        return true;
    return isSameTree(root->left, root->right);   // root khud nahi, uske dono bachche aapas me mirror
}
```



████████████████████████████████

#### ── FAMILY: return-ONE + track-ANOTHER (parent ko HEIGHT return, asli ANSWER global / ref me; post-order) ──

### ▸ DIAMETER (LC-543)

**SAWAAL** Binary tree diya hai. Kinhi bhi do node ke beech sabse lamba rasta kitna hai, wo edges ki ginti me lautao. Rasta root se guzre, ye zaroori nahi.

- **e.g.** `[1,2,3,4,5] -> 3`
- **kyun:** path 4 -> 2 -> 1 -> 3 = 3 edge; isse lamba koi rasta nahi
- **aur e.g.** `[1,2] -> 1` · `[1,2,null,3,4,5,null,null,6] -> 4` (rasta 5-3-2-4-6, root 1 se nahi guzarta)

```
      1
     / \
    2   3
   / \
  4   5
4 - 2 - 1 - 3 = 3 EDGE (node nahi gine)
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar / pichhle hisse ke MAX DEPTH ka bhai.

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>       1
>      / \
>     2   3
>    / \
>   4   5
> ```
>
> 1. [1,2,3,4,5] ped bana; alag dabba maxDia (shuru me kya?)
> 2. height(4) aur height(5) ke box: left, right, maxDia kaise update, kya lautaya?
> 3. height(2) ka box: left = ?, right = ?, maxDia me kya gaya, upar kya lautaya?
> 4. height(3) ka box, phir height(1) ka box: wahi
> 5. maxDia me kya bacha? 4 se 3 tak edge gin ke milao
> 6. har box ne upar kya bheja, jod ya height? parent ko kya chahiye tha, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `maxDia = left + right`
>   **Copy pe:** ped banao: 1 ka sirf left 2, 2 ke neeche 4 aur 5, 4 ke neeche 6, 5 ke neeche 7. har node pe left + right likho overwrite karte jao to aakhir me kya bacha? 6 se 7 tak rasta kitne edge ka, dekh
> - Pehle likha tha: diameter return
>   **Copy pe:** [1,2,3,4,5] pe 2 se upar uska jod (1 + 1 = 2) bhejo: 1 pe left + right kya bana? 4 se 3 tak edge gino, kitne? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `maxDia = left + right`  ->  **Sahi:** `maxDia = max(maxDia, left + right)`  **Kyun:** overwrite se pichhla bada diameter mit jaata; test pass ho sakta par galat.
> - diameter return  ->  **Sahi:** HEIGHT return `1 + max(left, right)`, diameter by-reference me  **Kyun:** parent ko arm ki lambai (height) chahiye, diameter nahi.
>
> </details>

**CODE**
```cpp
int height(TreeNode *root, int &maxDia) {   // max-depth ka height(), maxDia by-REFERENCE
    if (!root)
        return 0;                           // null ki height 0: uske neeche koi edge nahi
    int left = height(root->left, maxDia);  // recurse PEHLE: kaam peeche aate hue (post-order)
    int right = height(root->right, maxDia);
    maxDia = max(maxDia, left + right);     // ★ EXTRA line: is node se guzarti diameter = leftH + rightH
                                            //   MAX (overwrite NAHI: test pass != code sahi)
                                            //   e.g. 1 ke left 2 · 2 ke left 3, right 4 · 3 ke left 5 · 4 ke right 6  (sahi jawab 4):
                                            //     @5: left 0, right 0 -> return 1  ·  @6: same -> return 1
                                            //     @3: left 1, right 0 -> maxDia 1, return 2  ·  @4: left 0, right 1 -> return 2
                                            //     @2: left 2, right 2 -> maxDia = 2 + 2 = 4 (5-3-2-4-6), return 3
                                            //     @1: left 3, right 0 -> 3 < 4, maxDia 4 hi rehta -> jawab 4
                                            //     sirf root pe check: left 3 + right 0 = 3 (GALAT)
    return 1 + max(left, right);            // ★ HEIGHT return (parent ko yahi chahiye)
}

int diameterOfBinaryTree(TreeNode *root) {
    int maxDia = 0;                         // 0 se theek: diameter edge-ginti hai, kabhi minus nahi
    height(root, maxDia);
    return maxDia;                          // diameter = BYPRODUCT -> global maxDia (return nahi)
}
```

**Milte-julte (mann ho to):** LC-687 Longest Univalue Path



████████████████████████████████

### ▸ MAX PATH SUM (LC-124, Hard)

**SAWAAL** Binary tree diya hai (values minus bhi). Koi bhi juda hua rasta chuno (kam se kam ek node, root se guzarna zaroori nahi). Raste ke nodes ka sabse bada jod lautao.

- **e.g.** `[-10,9,20,null,null,15,7] -> 42`
- **kyun:** 15 + 20 + 7 = 42; root -10 jodne se sum ghatta, isliye chhoda
- **aur e.g.** `[1,2,3] -> 6` · `[-3] -> -3` · `[2,-1] -> 2`

### DIAMETER vs MAX PATH SUM (line-by-line)

```
DIAMETER (upar)                      MAX PATH SUM
-------------------------            -------------------------------------
left  = height(L, maxDia)            left  = max(0, maxDepth(L, maxSum))   <- neg arm -> 0
right = height(R, maxDia)            right = max(0, maxDepth(R, maxSum))
maxDia = max(maxDia, left+right)     maxSum = max(maxSum, left + root->val + right)  <- +root
return 1 + max(left,right)           return root->val + max(left,right)           <- val, 1 nahi
```

### VISUAL (junction)

```
         root
        /    \
    Lgain    Rgain      parent ko : root + max(L,R)   [EK sadak hi upar ja sakti]
                        answer me : L + root + R      [junction pe DONO sadak, upar nahi]
```

### DRY-RUN

```
           -10
          /   \
         9     20
              /  \
            15    7
    @15 -> return 15   |   @7 -> return 7
    @20 : maxSum = 15 + 20 + 7 = 42 ;   return 20 + max(15,7) = 35
    @9  -> return 9
    @-10: maxSum = max(42, 9 + (-10) + 35) = 42 ;   return -10 + max(9,35) = 25
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar DIAMETER ka bhai.
- Diameter me har node pe edge gine the aur upar height bheji thi. Yahan edge ki jagah kya jodna hai, aur upar kya bhejoge?
- copy pe 2 ke neeche -5 wala chhota ped bana: diameter jaisa hi joda to -5 wali baah se jod badha ya ghata?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>     -10
>     /  \
>    9    20
>        /  \
>      15    7
> ```
>
> 1. [-10,9,20,null,null,15,7] ped bana; alag dabba maxSum (shuru me kya? akela [-3] pe bhi chalna chahiye)
> 2. maxDepth(15), maxDepth(7) ke box: left, right (minus baah aaye to kya karoge?), maxSum me kya, upar kya bheja?
> 3. maxDepth(20) ka box: left, right, maxSum = ?, upar kitna bheja, dono baahein ya ek?
> 4. maxDepth(9) ka box, phir maxDepth(-10) ka box: wahi
> 5. maxSum me kya bacha? sheet ke DRY-RUN (@15, @7, @20, @9, @-10) se milao; diameter wale box se kya badla, height ki jagah kya, 1 ki jagah kya? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `maxSum = 0`
>   **Copy pe:** akela [-3] pe maxSum = 0 se chalao: kya nikla? 0 jod wala rasta ped me hai kya, dekh
> - Pehle likha tha: arm seedha `left` / `right`
>   **Copy pe:** 2 ke neeche -1 wala ped: -1 ki baah seedha jodo to 2 pe rasta kitna? -1 ki baah na lo to kitna? minus baah lene ka koi fayda hua? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `maxSum = 0`  ->  **Sahi:** `maxSum = INT_MIN`  **Kyun:** akela `-3` bhi valid path hai; saare minus ho to `0` galat jawab.
> - arm seedha `left` / `right`  ->  **Sahi:** `max(0, left)`, `max(0, right)`  **Kyun:** minus arm lene se sum ghat jaata; `0` = wo arm li hi nahi.
>
> </details>

**CODE**
```cpp
int maxDepth(TreeNode *root, int &maxSum) {
    if (!root)
        return 0;                           // base: null -> 0
    int left = max(0, maxDepth(root->left, maxSum));     // ★ (3) minus arm -> 0 (lene se sum ghatta)
                                                         //   e.g. [2,-1]  (sahi jawab 2):
                                                         //     tree: 2 ke left -1
                                                         //     @-1: left 0, right 0 -> maxSum -1, return -1
                                                         //     @2: left = max(0, -1) = 0, right 0 -> maxSum = 2 + 0 + 0 = 2
                                                         //     max(0) na ho: @2 left -1 -> maxSum = 2 + (-1) + 0 = 1 (GALAT)
    int right = max(0, maxDepth(root->right, maxSum));
    maxSum = max(maxSum, root->val + left + right);      // ★ (2) answer: junction pe DONO sadak + node
    return root->val + max(left, right);    // ★ (1) parent ko: node + EK sadak (upar ek hi ja sakti)
}

int maxPathSum(TreeNode *root) {
    int maxSum = INT_MIN;                   // ★ INT_MIN (0 NAHI): akela -3 bhi valid path
    maxDepth(root, maxSum);
    return maxSum;                          // [-10,9,20,_,_,15,7]: @20 -> 15+20+7 = 42 (answer), upar 35
}
```

**Milte-julte (mann ho to):** LC-2246 Longest Path With Different Adjacent Characters



████████████████████████████████

### ▸ BALANCED TREE (LC-110)

**SAWAAL** Binary tree diya hai. Kya har node pe uske left aur right subtree ki unchai ka farak 1 ya usse kam hai? true ya false lautao.

- **e.g.** `[1,2,2,3,3,null,null,4,4] -> false`
- **kyun:** root pe left height 3 (2 -> 3 -> 4), right height 1; farak 2 > 1
- **aur e.g.** `[3,9,20,null,null,15,7] -> true` · `[] -> true` · `[1,null,2,null,3] -> false`

```
        1
       / \
      2   2
     / \
    3   3
   / \
  4   4
root pe: left height 3, right height 1 -> farak 2 > 1 -> false
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar MAX DEPTH ka bhai.
- Max Depth me har node apni height upar bhejta tha. Yahan "ped toota" ki khabar bhi upar jaani hai: ek hi lautaye number me dono kaise jaayenge?
- copy pe [1,null,2,null,3] bana: har node pe left aur right height likh, kis node pe farak 1 se zyada hua?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>         1
>        / \
>       2   2
>      / \
>     3   3
>    / \
>   4   4
> ```
>
> 1. [1,2,2,3,3,null,null,4,4] ped bana; NULL ka box kya lautata, likh
> 2. sabse neeche se box chala: maxDepth(4), maxDepth(4): left, right, farak, height kya lautayi?
> 3. maxDepth(3) (4, 4 wala), maxDepth(3) leaf, maxDepth(2) (left wala): har box me left, right, farak likh
> 4. kahin farak 1 se zyada nikle to ped toota. par box upar ek hi number lautata hai: "toota" ki khabar kaunse number me bhejoge jo kabhi asli height na ho sake?
> 5. kisi box ko bachche se wo "toota" number mile to aage hisaab karoge ya turant kya karoge? hisaab karke dekh, kya ban jaata?
> 6. maxDepth(2) (right wala), maxDepth(1): farak nikaal, kya lautaya? isBalanced kis number ko dekh ke kya bolega? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: left se `-1` aaya phir bhi aage hisaab
>   **Copy pe:** maano kisi node ko left se -1 aaye aur right 0 ho: abs(-1 - 0) kya aaya? 1 + max(-1, 0) kya bana? upar wale ko ye toota hua dikha ya ek height jaisa? dekh
> - Pehle likha tha: sirf root pe `abs(left - right) > 1` check
>   **Copy pe:** ped banao: root 1, left 2, right 3; 2 ka left 4, 4 ka left 5; 3 ka right 6, 6 ka right 7 root pe farak kitna? 2 pe farak kitna? sirf root dekhte to kya bolte, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - left se `-1` aaya phir bhi aage hisaab  ->  **Sahi:** `if (left == -1) return -1;` turant upar bhejo  **Kyun:** `-1` sentinel hai, height nahi; aage `abs` / `max` me height jaisa gin jaata.
> - sirf root pe `abs(left - right) > 1` check  ->  **Sahi:** HAR node pe check  **Kyun:** root balanced ho sakta par andar koi node imbalanced.
>
> </details>

**CODE**
```cpp
int maxDepth(TreeNode *root) {              // return = HEIGHT, ya -1 (neeche kahin imbalance)
    if (!root)
        return 0;                           // null ki height 0 (balanced hai, -1 nahi)
    int left = maxDepth(root->left);
    if (left == -1)
        return -1;                          // ★ left me imbalance -> -1 UPAR bhejo, aage mat dekho
                                            //   e.g. seedhi line: 1 ke left 2, 2 ke left 3, 3 ke left 4  (sahi jawab false):
                                            //     @4: left 0, right 0 -> return 1  ·  @3: left 1, right 0 -> return 2
                                            //     @2: left 2, right 0 -> abs(2 - 0) = 2 > 1 -> return -1
                                            //     @1: left = -1 -> ye if -> return -1 -> isBalanced false
                                            //     if na ho: @1 right 0, abs(-1 - 0) = 1 pass -> return 1 + max(-1, 0) = 1 -> true (GALAT)
    int right = maxDepth(root->right);
    if (right == -1)
        return -1;                          // right me imbalance -> turant -1 upar
    if (abs(left - right) > 1)
        return -1;                          // IS node pe imbalance (har node pe check, sirf root nahi:
                                            //   root balanced par andar imbalanced ho sakta)
    int result = 1 + max(left, right);      // balanced -> asli HEIGHT
    return result;
}

bool isBalanced(TreeNode *root) {
    if (!root)
        return true;                        // redundant (maxDepth(null)=0 != -1), saaf padhne ko
    return maxDepth(root) != -1 ? true : false;   // -1 nahi aaya = kahin imbalance nahi. O(n) ek pass
}
```



████████████████████████████████

### ▸ BUILD TREE from PREORDER + INORDER (LC-105)

**SAWAAL** Ek binary tree ka preorder aur inorder kram diya hai (saari values alag). Inse wapas wahi tree banao aur root lautao.

- **e.g.** `pre=[3,9,20,15,7], in=[9,3,15,20,7] -> [3,9,20,null,null,15,7]`
- **kyun:** pre[0]=3 root; inorder me 3 ke baaye [9] = left, daaye [15,20,7] = right; right ka root 20 (agla pre)
- **aur e.g.** `pre=[-1], in=[-1] -> [-1]` · `pre=[1,2], in=[2,1] -> [1,2]`

**SAAR**
```
VISUAL:   preorder  [3] 9 20 15 7        inorder  9 | 3 | 15 20 7
                   ^root                           L  root   R
        -> tree:       3
                      / \
                     9   20
                        /  \
                      15    7
```

### DRY-RUN

```
DRY-RUN (rootIndex aage badhta, pivot = inorder me root):
  solve(0,4): rootIndex=0 -> root=3,  pivot=1 | L=solve(0,0)   R=solve(2,4)
    solve(0,0): rootIndex=1 -> root=9,  pivot=0 | NULL, NULL   (leaf 9)
    solve(2,4): rootIndex=2 -> root=20, pivot=3 | L=solve(2,2)   R=solve(4,4)
      solve(2,2): rootIndex=3 -> root=15, pivot=2 | leaf 15
      solve(4,4): rootIndex=4 -> root=7,  pivot=4 | leaf 7
```

### BF (linear scan) vs OPTIMIZE (map)

```
BF (linear scan)  O(n^2)                    OPTIMIZE (map)  O(n) -- sirf jaha badla
-----------------------------------------   -----------------------------------------
solve(int& rootIndex, l, r):
  int pivot = l;                            int pivot = mp[preorder[rootIndex]];
  while (inorder[pivot]                       // while-scan HATA -> map O(1)
        != preorder[rootIndex]) pivot++;
buildTree: rootIndex=0; solve(0,n-1);       buildTree: + mp{inorder-val->idx} ek baar
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
> idx :  0   1   2   3   4
> pre :  3   9  20  15   7
> in  :  9   3  15  20   7
> ```
>
> 1. pre = [3,9,20,15,7], in = [9,3,15,20,7] ki line bana, index likh. inorder me root dhoondhne ke liye har baar poori line padhoge ya ek baar kuch bana loge? bana
> 2. preorder pe ek ungli (rootIndex), shuru kahan? solve(0,4) ka box: ungli wala root kaun? inorder me pivot nikaal; ungli kab aage badhaoge? naya node bana
> 3. left box ki range nikaal (l se kahan tak?) aur right box ki (kahan se r tak?); pivot khud kis taraf?
> 4. pehle kaunsa box chalaoge, left ya right? preorder ka kram dekh ke chun. left box solve(0,0): is range me kitne value, node banna chahiye? range khaali kab maanoge, base ki shart khud likh
> 5. doosra box chala: ungli (rootIndex) ab kahan hai, root kaun mila? ungli har box ki apni copy hoti to kya milta?
> 6. saare box ke lautaye node jod ke ped bana; har box ka (rootIndex, root, pivot, range) sheet ke DRY-RUN se milao, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `int rootIndex` (value-pass)
>   **Copy pe:** rootIndex copy me jaata maan ke chalao: left call ne 9 liya, right call ko rootIndex kitna mila, preorder me wahan kaun? right ka root 20 aaya? dekh
> - Pehle likha tha: base `l >= r`
>   **Copy pe:** leaf 9 ki call solve(0,0) pe base `l >= r` lagao: 9 bana? ped me 9 dikha, dekh
> - Pehle likha tha: `pivot - 1` / `pivot + 1` kahan lagana, yaad nahi aaya
>   **Copy pe:** pre = [3,9,20], in = [9,3,20] pe pivot = 1: left 0 .. pivot aur right pivot .. 2 likh ke dekho kaunsa index dono me aaya, aur wo kaun hai? wo pehle hi ban chuka tha kya, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `int rootIndex` (value-pass)  ->  **Sahi:** `int &rootIndex` (by-reference)  **Kyun:** copy jaati, LEFT ka `rootIndex++` RIGHT tak nahi pahunchta, RIGHT ko galat root milta.
> - base `l >= r`  ->  **Sahi:** base `l > r`  **Kyun:** `l == r` pe ek node banana hai.
> - `pivot - 1` / `pivot + 1` kahan lagana, yaad nahi aaya  ->  **Sahi:** LEFT = `l .. pivot-1`, RIGHT = `pivot+1 .. r`  **Kyun:** `pivot` = root khud hai, wo `newNode` ban chuka. Isliye dono taraf se use chhod do: left uske pehle tak, right uske baad se.
>
> </details>

**CODE**
```cpp
TreeNode *solve(int &rootIndex, vector<int> &preorder, vector<int> &inorder, int l, int r,
                unordered_map<int, int> &mp) {   // &rootIndex: ek pointer SAB calls me shared (neeche)
    if (l > r)
        return NULL;                        // > (>= nahi): l==r pe ek node bacha, wo banana hai
    int pivot = mp[preorder[rootIndex]];    // inorder me root kahan (map = O(1))
    rootIndex++;                            // ★ ++ turant: agla preorder element = agla root
    TreeNode *newNode = new TreeNode(inorder[pivot]);
    newNode->left = solve(rootIndex, preorder, inorder, l, pivot - 1, mp);    // ★ LEFT pehle: preorder
    newNode->right = solve(rootIndex, preorder, inorder, pivot + 1, r, mp);   //   = Root, Left, Right
    return newNode;
}

TreeNode *buildTree(vector<int> &preorder, vector<int> &inorder) {
    int rootIndex = 0;                      // 0: preorder ka pehla = root
    unordered_map<int, int> mp;
    for (int i = 0; i < inorder.size(); i++)
        mp[inorder[i]] = i;                 // value -> inorder index (ek baar)
    return solve(rootIndex, preorder, inorder, 0, inorder.size() - 1, mp);   // 0..n-1 = poora inorder
}
// rootIndex by-REFERENCE (&): LEFT poora consume hone ke BAAD hi RIGHT ko sahi agla root milta.
//   value-pass -> copy -> galat tree. pre [3,9,20,15,7] in [9,3,15,20,7] -> 3 (9) (20 (15) (7))
```

**Milte-julte (mann ho to):** LC-106 Construct Binary Tree from Inorder and Postorder Traversal · LC-889 Construct Binary Tree from Preorder and Postorder Traversal



████████████████████████████████

#### ── FAMILY: search + BUBBLE-UP (jise dhundh rahe wo mila -> UPAR return; DONO taraf se mila = answer) ──

### ▸ LCA -- Lowest Common Ancestor (LC-236)

**SAWAAL** Binary tree ka root aur do node p, q diye hain. Wo sabse neeche wala node lautao jiske neeche p aur q dono aate hain. Node khud bhi p ya q ho sakta hai.

- **e.g.** `[3,5,1,6,2,0,8,null,null,7,4], p=5, q=4 -> 5`
- **kyun:** 4 to 5 ke subtree me hai (5 -> 2 -> 4); 5 khud p hai, to 5 hi sabse gehra common
- **aur e.g.** `same tree, p=5, q=1 -> 3` · `[1,2], p=1, q=2 -> 1`

```
        3
      /   \
     5     1
    / \   / \
   6   2 0   8
      / \
     7   4
p=5, q=4: 4 to 5 ke neeche hi hai -> sabse neeche wala common = 5 khud
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>         3
>       /   \
>      5     1
>     / \   / \
>    6   2 0   8
>       / \
>      7   4
> ```
>
> 1. [3,5,1,6,2,0,8,null,null,7,4] ped bana, p = 5, q = 1 gol kar
> 2. lca(3) ka box: root p ya q hai? nahi to left box lca(5)
> 3. lca(5) ka box: root == p, to neeche jaoge ya kya lautaoge? likh
> 4. right box lca(1): wahi; kya lautaya?
> 5. lca(3) me left aur right dono me kya aaya? kya lautaoge?
> 6. ab p = 5, q = 4 pe lca(3) dobara chala: lca(1) ke bachche (0, 8) kya lautate, lca(1) kya lautata, lca(3) kya? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `if (left == NULL && right != NULL) return right;`
>   **Copy pe:** node 6 (dono bachche NULL) pe galti wala `if` aur neeche `return root;` rakh ke chalao: 6 ne upar kya bheja? 6 na p hai na q, upar wale ko kya milna chahiye tha? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `if (left == NULL && right != NULL) return right;`  ->  **Sahi:** `if (left == NULL) return right;`  **Kyun:** dono khali pe neeche root return ho jaata = GALAT; `return right` dono-khali pe `NULL` apne aap deta.
>
> </details>

**CODE**
```cpp
TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q) {   // p, q ALAG side split
    if (!root)
        return NULL;                        // khaali subtree -> p/q yahan nahi
    if (root == p || root == q)
        return root;                        // ★ mil gaya -> UPAR bhejo
    TreeNode *left = lowestCommonAncestor(root->left, p, q);
    TreeNode *right = lowestCommonAncestor(root->right, p, q);
    if (left == NULL)                       // ek side khali -> doosri return. DO case ek saath:
        return right;                       //   left khali + right mila · dono khali -> NULL (sahi)
                                            //   "&& right != NULL" jodo to dono-khali pe root = GALAT
    else if (right == NULL)
        return left;                        // right khali -> dono left me, left wala hi jawab
    else if (left == p && right == q)
        return root;
    else if (left == q && right == p)
        return root;
    return root;                            // ★ DONO non-null -> yahi split point = LCA
}
```

**Milte-julte (mann ho to):** LC-235 Lowest Common Ancestor of a Binary Search Tree · LC-865 Smallest Subtree with all the Deepest Nodes



████████████████████████████████

#### ── FAMILY: carry-value DOWN + root-to-LEAF (target ghatao, LEAF pe check, combine = OR) ──

### ▸ PATH SUM (LC-112)

**SAWAAL** Binary tree ka root aur ek targetSum diya hai. Kya root se kisi leaf tak aisa rasta hai jiske nodes ka jod targetSum ke barabar ho? true ya false lautao.

- **e.g.** `[5,4,8,11,null,13,4], target=20 -> true`
- **kyun:** 5 + 4 + 11 = 20 aur 11 leaf hai; baaki paths 26 (5,8,13) aur 17 (5,8,4)
- **aur e.g.** `[1,2,3], target=5 -> false` · `[1,2,3], target=4 -> true` · `[], target=0 -> false`

```
      5
     / \
    4   8
   /   / \
  11  13  4
root se LEAF tak poora rasta: 5+4+11 = 20 -> true
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>       5
>      / \
>     4   8
>    /   / \
>   11  13  4
> ```
>
> 1. [5,4,8,11,null,13,4], target = 20 ped bana; hasPathSum(5, 20) ka box
> 2. 5 leaf hai (dono bachche NULL)? nahi to left box ko target kitna bhejoge? nikaal
> 3. hasPathSum(4, ?) ka box: leaf? left box ko kitna?
> 4. hasPathSum(11, ?) ka box: leaf? to kya check karoge, kya lautaya?
> 5. upar jaate hue har box me left aur right ka jawab kaise joda? 8 wale box chalane pade? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: beech ke node pe / recursion-result se leaf maan ke check
>   **Copy pe:** [1,2], target=1 (1 ka left 2): 1 pe hi check karo: bacha 1 == val 1, true bola? par 1 se leaf tak rasta kaunsa aur uska jod kitna? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - beech ke node pe / recursion-result se leaf maan ke check  ->  **Sahi:** LEAF = asli bachche `!root->left && !root->right`, wahin check  **Kyun:** beech ke node pe match = path adhoora.
>
> </details>

**CODE**
```cpp
bool hasPathSum(TreeNode *root, int targetSum) {   // root se LEAF tak sum == target?
    if (!root)
        return false;                       // base: null -> false
    if (!root->left && !root->right)        // ★ LEAF = ACTUAL bachche (root->left), recursion-result nahi
        return root->val == targetSum;      // leaf pe hi check: beech me mile to path adhoora
                                            //   e.g. [1,2], targetSum 1  (sahi jawab false):
                                            //     tree: 1 ke left 2, right khaali
                                            //     @1: leaf nahi -> left (2, targetSum 1-1 = 0) · right (null, targetSum 0)
                                            //     @2: leaf -> 2 == 0? false  ·  null -> false  -> jawab false
                                            //     null pe check (if (!root) return targetSum == 0): right null pe 0 == 0 -> true (GALAT, 1 leaf hi nahi)
    return hasPathSum(root->left, targetSum - root->val) ||    // value NEECHE carry (target ghatao)
           hasPathSum(root->right, targetSum - root->val);     // || : koi ek path bana de to kaafi
}
```

**Milte-julte (mann ho to):** LC-113 Path Sum II · LC-129 Sum Root to Leaf Numbers



████████████████████████████████

#### ── FAMILY: BFS / LEVEL-ORDER (QUEUE FIFO, recursion nahi; while ka ek chakkar = ek LEVEL) ──

### ▸ LEVEL ORDER (LC-102)

**SAWAAL** Binary tree ka root diya hai. Har level ke nodes ko left se right, alag-alag list me lautao (list of lists).

- **e.g.** `[3,9,20,null,null,15,7] -> [[3],[9,20],[15,7]]`
- **kyun:** level 0 = 3, level 1 = 9,20, level 2 = 15,7
- **aur e.g.** `[1] -> [[1]]` · `[] -> []` · `[1,2,3,4,null,null,5] -> [[1],[2,3],[4,5]]`

```
  3          level 0: [3]
 / \
9   20       level 1: [9,20]
   /  \
 15    7     level 2: [15,7]
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> 1. [3,9,20,null,null,15,7] ped bana; ans khaali; root NULL ho to kya karoge? queue ki line bana, root daal
> 2. level shuru: is level me kitne node hain, ye kab gin ke likhoge, pop-push se pehle ya beech me? likh
> 3. utni baar: front nikaal (pop), temp me likh, uske bachche queue ke peeche daal
> 4. temp ko ans me kab daaloge? daal
> 5. queue khaali hone tak dohra, har level ki ginti likh
> 6. ginti ki jagah har baar queue ka abhi ka size padhte to level 0 me kya aata? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: loop me `i < q.size()`
>   **Copy pe:** level 0 pe for me har baar q.size() dobara padho: 3 nikala, 9 aur 20 daale, ab i = 1 < q.size() = ? 9 kis level ke dabbe me gaya? dekh
> - Pehle likha tha: `if (!root) return ans;` nahi likha
>   **Copy pe:** khaali ped (root NULL) pe seedha q.push(root) karo: pop karke curr->val kya padhoge? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - loop me `i < q.size()`  ->  **Sahi:** `sz = q.size()` for se PEHLE pakdo  **Kyun:** loop me push se size badhta, agle level ke node is level me ghus jaate.
> - `if (!root) return ans;` nahi likha  ->  **Sahi:** shuru me `if (!root) return ans;`  **Kyun:** warna `NULL` push hota, `->val` pe crash.
>
> </details>

**CODE**
```cpp
vector<vector<int>> levelOrder(TreeNode *root) {   // har level ki alag list. FIFO -> L-to-R apne aap
    vector<vector<int>> ans;
    if (!root)
        return ans;                         // warna NULL push hota, phir node->val crash
    queue<TreeNode *> q;
    q.push(root);                           // level-0 (root) se BFS shuru
    while (!q.empty()) {
        int sz = q.size();                  // ★ SNAPSHOT for se PEHLE: loop me push se size badalta,
        vector<int> temp;                   //   warna agle level ke node is level me ghus jaate
                                            //   e.g. [1,2,3]  (sahi jawab [[1],[2,3]]):
                                            //     q {1}, sz 1: pop 1, push 2, 3 -> temp [1]
                                            //     q {2,3}, sz 2: pop 2, pop 3 -> temp [2,3]
                                            //     sz na ho (i < q.size()): pop 1 -> size 2, i=1 < 2 -> 2 bhi pop -> i=2, size 1 -> ruka
                                            //       -> [[1,2],[3]] (GALAT)
        for (int i = 0; i < sz; i++) {      // sirf sz baar: isi level ke node
            TreeNode *curr = q.front();
            q.pop();
            temp.push_back(curr->val);
            if (curr->left != NULL)
                q.push(curr->left);         // bachche -> AGLE level me
            if (curr->right != NULL)
                q.push(curr->right);
        }
        ans.push_back(temp);                // level poora tab push (for ke bahar)
    }
    return ans;
}
// TEMPLATE: right view · level average · zigzag · min depth -> isi skeleton pe, bas "level me kya"
```

**Milte-julte (mann ho to):** LC-107 Binary Tree Level Order Traversal II · LC-637 Average of Levels in Binary Tree



████████████████████████████████

### ▸ RIGHT SIDE VIEW (LC-199)

**SAWAAL** Binary tree ke daayi taraf khade ho ke upar se neeche dekho. Jo nodes dikhte hain wo lautao, matlab har level ka sabse daayi wala node.

- **e.g.** `[1,2,3,null,5,null,4] -> [1,3,4]`
- **kyun:** level 0 = 1; level 1 = 2,3 me right 3; level 2 = 5,4 me right 4
- **aur e.g.** `[1,null,3] -> [1,3]` · `[] -> []` · `[1,2,3,4] -> [1,3,4]`

```
  1       <- dikhta 1
 / \
2   3     <- dikhta 3
 \   \
  5   4   <- dikhta 4 (5 uske peeche chhup gaya)
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar LEVEL ORDER ka bhai.
- Level Order me har level ke saare node list me daale the. Yahan har level se kitne node chahiye, aur kaunsa?
- copy pe [1,2,3,4] bana: har level ki list likh, phir daayein khade hoke dekh, har list se kaun dikha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>   1
>  / \
> 2   3
>  \   \
>   5   4
> ```
>
> 1. [1,2,3,null,5,null,4] ped bana; queue me root, ans khaali
> 2. level: sz likh, sz baar pop; har pop pe soch, ye node daayein khade aadmi ko dikhega ya kisi ke peeche chhupa hai?
> 3. har pop pe dekh: ye level ka aakhri hai? i aur sz se kaise pata chalega? aakhri ho to ans me
> 4. bachche queue me daal; agle level pe dohra
> 5. ans likh, daayein khade hoke dekhe se milao; baayein se dekhte to kaunsa i? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `i == sz`
>   **Copy pe:** [1,2,3,null,5,null,4] ka level 1 [2,3], sz = 2: i kaunse-kaunse value leta? `i == sz` kabhi sach hua? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `i == sz`  ->  **Sahi:** `i == sz - 1`  **Kyun:** `i` 0-based hai, `sz` tak pahunchta hi nahi.
>
> </details>

**CODE**
```cpp
vector<int> rightSideView(TreeNode *root) { // daaye se har level ka SIRF right-most dikhta
    if (!root)
        return {};
    queue<TreeNode *> q;
    q.push(root);
    vector<int> ans;
    while (!q.empty()) {
        int sz = q.size();                  // snapshot (level-order jaisa)
        for (int i = 0; i < sz; i++) {
            TreeNode *curr = q.front();
            q.pop();
            if (i == sz - 1)                // ★ level ka LAST: FIFO me L-to-R -> aakhri = sabse RIGHT
                ans.push_back(curr->val);   //   (1-based "position sz" = 0-based i == sz-1)
                                            //   left side view: i == 0
                                            //   e.g. [1,2,3,_,5]  (sahi jawab [1,3,5]):
                                            //     tree: 1 ke left 2, right 3 · 2 ke right 5
                                            //     level 0: {1} -> i 0 == sz-1 0 -> 1  ·  level 1: {2,3} -> aakhri 3
                                            //     level 2: {5} akela -> i 0 == sz-1 0 -> 5 (left subtree ka, phir bhi dikhta)
                                            //     sirf right child pakdo: 1 -> 3 -> 3 ka right khaali -> [1,3] (GALAT)
            if (curr->left != NULL)
                q.push(curr->left);
            if (curr->right != NULL)
                q.push(curr->right);
        }
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-515 Find Largest Value in Each Tree Row · LC-513 Find Bottom Left Tree Value



████████████████████████████████

### ▸ ZIGZAG LEVEL ORDER (LC-103)

**SAWAAL** Level order jaisa hi, par disha har level pe badalti hai: level 0 left se right, level 1 right se left, level 2 phir left se right, aise hi.

- **e.g.** `[3,9,20,null,null,15,7] -> [[3],[20,9],[15,7]]`
- **kyun:** level 1 ka [9,20] ulta = [20,9]; level 2 seedha [15,7]
- **aur e.g.** `[1] -> [[1]]` · `[] -> []` · `[1,2,3,4,5,6,7] -> [[1],[3,2],[4,5,6,7]]`

```
  3          level 0: 3            -> [3]
 / \
9   20       level 1: 9 20 ulta    -> [20,9]
   /  \
 15    7     level 2: 15 7 seedha  -> [15,7]
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar LEVEL ORDER ka bhai.
- Level Order me har level left se right likha tha. Yahan kaunse level pe kram badalna hai?
- copy pe [1,2,3,4,5,6,7] bana: har level ki list likh, kaunsi list ulti karni padi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> 1. [3,9,20,null,null,15,7] ped bana; queue me root; levelCounter shuru me kya, ki root wala level seedha rahe? likh
> 2. level order jaisa: is level ki ginti, utni baar pop, temp me seedha likh, bachche daal
> 3. level khatam: levelCounter dekh ke kaise pata chalega ulta karna hai? kar
> 4. levelCounter++ kab, ulta wale check se pehle ya baad? likh, phir temp ans me
> 5. har level pe dohra, ans likh, e.g. se milao; ++ pehle karte to kya aata? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `levelCounter++` reverse check se PEHLE
>   **Copy pe:** levelCounter = 0 se, ++ check se PEHLE karke [3,9,20,null,null,15,7] chalao: level 1 ([9,20]) pe check ke waqt counter kitna? wo level ulta hua? jawab [20,9] maangta, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `levelCounter++` reverse check se PEHLE  ->  **Sahi:** reverse check ke BAAD `levelCounter++` (`levelCounter = 0` se shuru)  **Kyun:** pehle badhaya to root level hi ulta ho jaata.
>
> </details>

**CODE**
```cpp
vector<vector<int>> zigzagLevelOrder(TreeNode *root) {   // 0: L->R · 1: R->L · 2: L->R ...
    vector<vector<int>> ans;
    if (!root)
        return ans;
    queue<TreeNode *> q;
    q.push(root);
    int levelCounter = 0;                   // 0 se: root level seedha
    while (!q.empty()) {
        int sz = q.size();
        vector<int> temp;                   // level HAMESHA normal L->R banao
        for (int i = 0; i < sz; i++) {
            TreeNode *curr = q.front();
            q.pop();
            temp.push_back(curr->val);
            if (curr->left != NULL)
                q.push(curr->left);
            if (curr->right != NULL)
                q.push(curr->right);
        }
        if (levelCounter % 2 != 0)          // ★ DELTA (inner loop ke BAAD): ODD level -> ulta
            reverse(begin(temp), end(temp));    // (alt: deque / front insert, reverse simplest)
        levelCounter++;                     // reverse check ke BAAD ++: warna root level ulta
        ans.push_back(temp);
    }
    return ans;
}
```

**Milte-julte (mann ho to):** LC-2415 Reverse Odd Levels of Binary Tree



████████████████████████████████

### ▸ MINIMUM DEPTH (LC-111)

**SAWAAL** Binary tree ka root diya hai. Root se sabse paas wale leaf tak raste me kitne node hain, wo lautao. Leaf = jiske dono bachche null. Khaali tree pe 0.

- **e.g.** `[3,9,20,null,null,15,7] -> 2`
- **kyun:** 3 -> 9, aur 9 leaf hai = 2 node; 20 wali taraf 3 node lagte
- **aur e.g.** `[2,null,3,null,4,null,5,null,6] -> 5` · `[1,2] -> 2`

```
    3
   / \
  9   20       9 ke dono bachche null = leaf
     /  \
   15    7
sabse PAAS wala leaf maanga: 3 -> 9 = 2 node
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar LEVEL ORDER ka bhai.
- Level Order me saare level poore ghoome the. Yahan sabse paas wala leaf chahiye: poora ped ghoomna zaroori, ya kahin pehle ruk sakte?
- copy pe [1,2,3,4] bana: level-level chal, pehla leaf kis level pe mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> 1. [3,9,20,null,null,15,7] ped bana; queue me root, depth = 0 likh
> 2. level: sz likh, sz baar pop
> 3. har pop pe dekh: dono bachche NULL (leaf)? ho to kya lautaoge, depth ya depth + 1? kyun?
> 4. leaf nahi to bachche queue me daal
> 5. level poora: depth++ kab, kisi pop ke andar ya level ke baad? phir agla level
> 6. jawab likh, root se us leaf tak node gin ke milao; 2 -> 3 -> 4 seedhi line pe bhi chala, dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: DFS `1 + min(leftD, rightD)`
>   **Copy pe:** 2 -> 3 -> 4 (seedhi line, sab right child) pe 1 + min(leftD, rightD) chalao: 2 pe leftD kitna, jawab kya aaya? 2 leaf hai kya? dekh
> - Pehle likha tha: `depth++` for ke andar
>   **Copy pe:** ped: 1 ke neeche 2, 3; 2 ka left 4, 3 ka right 5. depth++ for ke andar rakh ke chalao level 2 pe 4 milne tak depth kitni baar badhi, kya lautaya? root se 4 tak kitne node, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - DFS `1 + min(leftD, rightD)`  ->  **Sahi:** BFS, pehla leaf mile to `return depth + 1`  **Kyun:** NULL child ko depth 0 maan leta, skew tree (2->3->4) pe galat jawab.
> - `depth++` for ke andar  ->  **Sahi:** `depth++` for ke BAHAR  **Kyun:** level POORA hone pe hi ek depth badhti.
>
> </details>

**CODE**
```cpp
int minDepth(TreeNode *root) {              // root se sabse PAAS wale LEAF tak
    if (!root)
        return 0;                           // khaali tree -> 0 (warna NULL push)
    queue<TreeNode *> q;
    q.push(root);
    int depth = 0;                          // ab tak POORE hue level (current = depth+1)
    while (!q.empty()) {
        int sz = q.size();                  // for se PEHLE pakdo
        for (int i = 0; i < sz; i++) {
            TreeNode *curr = q.front();
            q.pop();
            if (!curr->left && !curr->right)
                return depth + 1;           // ★ PEHLA leaf = sabse paas -> turant return
            if (curr->left != NULL)
                q.push(curr->left);
            if (curr->right != NULL)
                q.push(curr->right);
        }
        depth++;                            // level POORA -> depth++ (for ke BAHAR)
    }
    return -1;                              // yahan pahunchte nahi (root hai to leaf milega)
}
// DFS TRAP (isliye BFS): "1 + min(leftD, rightD)" GALAT -> NULL child ko depth 0 maan ke
//   skew tree (2->3->4) pe galat deta
```



████████████████████████████████

#### ── FAMILY: BST (left < node < right; INORDER = SORTED -> "sorted / kth chahiye? -> INORDER") ──

### ▸ KTH SMALLEST IN BST (LC-230)

**SAWAAL** Ek BST aur ek number k diya hai. Tree ki values me k-va sabse chhota number lautao (k 1 se gina jaata hai).

- **e.g.** `[5,3,6,2,4,null,null,1], k=3 -> 3`
- **kyun:** inorder (sorted) = 1,2,3,4,5,6; teesra = 3
- **aur e.g.** `[3,1,4,null,2], k=1 -> 1` · `[5,3,6,2,4,null,null,1], k=6 -> 6`

```
        5
       / \
      3   6
     / \
    2   4
   /
  1
chhote se bade: 1 2 3 4 5 6 -> teesra = 3
```

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>         5
>        / \
>       3   6
>      / \
>     2   4
>    /
>   1
> ```
>
> 1. [5,3,6,2,4,null,null,1] ped bana, k = 3
> 2. inorder ke box chala: left box poora, push, right box; res line bharti ja
> 3. res line poori likh, neeche index 0, 1, 2 ...
> 4. teesra chhota kaun, kis index pe? ans[?] me k se kya likhoge? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: `ans[k]`
>   **Copy pe:** [2,1,3], k=1 pe inorder line likho aur ans[k] padho: kya mila? sabse chhota kaun tha, dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - `ans[k]`  ->  **Sahi:** `ans[k - 1]`  **Kyun:** k 1-based hai, vector 0-based.
>
> </details>

**CODE**
```cpp
void inorder(TreeNode *root, vector<int> &res) {   // BST pe inorder = SORTED (ascending)
    if (!root)
        return;
    inorder(root->left, res);               // pehle poora LEFT (chhote)
    res.push_back(root->val);               // phir NODE
    inorder(root->right, res);              // phir RIGHT (bade)
}

int kthSmallest(TreeNode *root, int k) {
    vector<int> ans;
    inorder(root, ans);                     // saari values SORTED
    return ans[k - 1];                      // ★ k-1 TRAP: k 1-based, vector 0-based
}                                           // optimize: counter, k-va node pe EARLY-STOP
```

**Milte-julte (mann ho to):** LC-530 Minimum Absolute Difference in BST · LC-783 Minimum Distance Between BST Nodes



████████████████████████████████

### ▸ VALIDATE BST (LC-98)

**SAWAAL** Binary tree diya hai. Kya ye sahi BST hai? Har node pe uske poore left subtree ki saari values usse chhoti aur poore right subtree ki saari values usse badi honi chahiye (barabar nahi chalega).

- **e.g.** `[5,4,6,null,null,3,7] -> false`
- **kyun:** 3 node 6 ke left me (3 \< 6 theek), par 6 to 5 ke right me, to 3 > 5 hona chahiye tha
- **aur e.g.** `[2,1,3] -> true` · `[5,1,4,null,null,3,6] -> false` · `[2,2,2] -> false`

```
     5
    / \
   4   6
      / \
     3   7
3 < 6 theek, par 3 bhi 5 ke RIGHT hisse me hai -> 5 se bada chahiye tha -> false
```

**JOD ↑** Arpan bhai, upar abhi kuch padh ke aaya hai. Sawaal ek baar aur padh: ye kya maang raha hai, aur upar ke kis sawaal se juda lagta hai? Pehle mann me soch, phir khol.

<details><summary>Jod dekh (pehle khud soch)</summary>

upar KTH SMALLEST ka bhai.
- Kth Smallest me BST ka inorder sorted mila tha. Yahan ped BST hai ya nahi, ye kaise pakka karoge, sirf parent-bachche dekh ke kaafi?
- copy pe [5,4,6,null,null,3,7] bana: inorder line likh, kya wo sorted hai? 3 kis node ke hisaab se galat baitha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **COPY PE CHALAO** (sheet band, copy khol, pen utha)
> pehle copy pe ye bana:
>
> ```
>      5
>     / \
>    4   6
>       / \
>      3   7
> ```
>
> 1. [5,4,6,null,null,3,7] ped bana; solve(5, mini, maxi) ka box: shuru ki mini, maxi kya, ki koi bhi int (INT_MAX bhi) fit ho?
> 2. 5 seema me hai? phir left box solve(4, ?, ?): kaunsi seema badli, kis value se?
> 3. 4 ke bachche NULL: kya lautate? 4 ka box kya lautaya?
> 4. right box solve(6, ?, ?), uske left solve(3, ?, ?): 3 ki seema likh, 3 usme hai? barabar hota to?
> 5. boxes ke jawab upar kaise jode, root ne kya lautaya? dekh
>
> **Yahan tu pehle FISLA tha** (jawab mat dekh, pehle copy pe chala):
> - Pehle likha tha: sirf turant child se compare
>   **Copy pe:** 3 ko sirf parent 6 se milao: theek laga? ab 5 se milao: 3 5 ke kis taraf baitha hai? dekh
> - Pehle likha tha: `< mini || > maxi`
>   **Copy pe:** [2,2] (2 ka left 2) pe `< mini || > maxi` chalao: neeche wala 2, seema (-inf, 2) me pass hua? BST me barabar value chalegi? dekh
> - Pehle likha tha: `solve(root, INT_MIN, INT_MAX)`
>   **Copy pe:** [2147483647] pe solve(root, INT_MIN, INT_MAX): root->val >= maxi sach hua? akela node wala ped galat ho sakta hai kya? dekh
>
> <details><summary>Copy pe nikaal liya? Ab milao (Sahi + Kyun)</summary>
>
> - sirf turant child se compare  ->  **Sahi:** `(mini, maxi)` window neeche carry  **Kyun:** [5,4,6,null,null,3,7]: 3 < 6 theek, par 3 node 5 ke right me hai aur 3 < 5 -> galat.
> - `< mini || > maxi`  ->  **Sahi:** `<= mini || >= maxi`  **Kyun:** barabar bhi galat, BST me duplicate nahi.
> - `solve(root, INT_MIN, INT_MAX)`  ->  **Sahi:** `solve(root, LLONG_MIN, LLONG_MAX)` (long long)  **Kyun:** `[2147483647]` me node khud `INT_MAX`, strict `>=` se false aata, sahi true.
>
> </details>

**CODE**
```cpp
bool solve(TreeNode *root, long long mini, long long maxi) {
    if (root == NULL)
        return true;                        // khaali subtree valid
    if (root->val <= mini || root->val >= maxi)
        return false;                       // <= aur >= : barabar bhi galat (BST me duplicate nahi)
    bool left = solve(root->left, mini, root->val);    // ★ LEFT jao -> maxi = val (chhota hona)
                                                       //   e.g. [5,4,6,_,_,3,7]  (sahi jawab false):
                                                       //     tree: 5 ke left 4, right 6 · 6 ke left 3, right 7
                                                       //     solve(5, mini -INF, maxi +INF) ok -> right: solve(6, mini 5, maxi +INF) ok
                                                       //     6 ka left: solve(3, mini 5, maxi 6): 3 <= mini 5 -> false
                                                       //     sirf parent se check: 3 < parent 6 (left me chhota) -> true (GALAT)
    bool right = solve(root->right, root->val, maxi);  // RIGHT jao -> mini = val (bada hona)
    return left && right;                   // && : dono subtree valid tabhi valid
}

bool isValidBST(TreeNode *root) {
    return solve(root, LLONG_MIN, LLONG_MAX);   // ★ long long: INT_MIN / INT_MAX se shuru kiya to node
}                                           //   khud INT_MAX ho ([2147483647]) -> strict = galat false
// alt: inorder strictly increasing? -> BST (kth smallest ka near-transfer)
```

**Milte-julte (mann ho to):** LC-99 Recover Binary Search Tree


