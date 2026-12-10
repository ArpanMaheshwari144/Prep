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
> **COPY PE DRY RUN** · [1,2,3,4,5] (sheet band, copy khol, pen utha)
> 1. Ped bana. Har call ek box: NULL ke box me kya karoge, khud soch.
> 2. Box me teen kaam: left box, right box, apna val likhna. Teeno traversal me ye kis kram me? Res ki line bhar, jab tak root ka box band na ho:
>
> ```
>         1
>        / \
>       2   3
>      / \
>     4   5
>
>            | 1st | 2nd | 3rd | 4th | 5th
> -----------+-----+-----+-----+-----+-----
> pre  res   |     |     |     |     |
> in   res   |     |     |     |     |
> post res   |     |     |     |     |
> ```
>
> 3. Teeno me box khulne-band hone ka kram (1 -> 2 -> 4 ...) badla, ya sirf val likhne ki jagah?
> 4. Teeno line me kya bana? Ab neeche code se mila.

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
> **COPY PE DRY RUN** · [3,9,20,null,null,15,7] (sheet band, copy khol, pen utha)
> 1. NULL ka box kya lautayega, khud soch.
> 2. Har box ki ek line bhar, jis kram me box BAND hota hai (sabse neeche wala pehle):
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
>
> node | left | right | return
> -----+------+-------+-------
>      |      |       |
>      |      |       |
>      |      |       |
> ```
>
> 3. 20 ki line dekh: return me `1 +` na hota to 3 tak kya pahunchta?
> 4. maxDepth(3) ne kya lautaya? Ab neeche code se mila.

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
> **COPY PE DRY RUN** · [4,2,7,1,3,6,9] (sheet band, copy khol, pen utha)
> 1. NULL ka box kya lautata, khud soch. Bagal me ped ka aaina bana ke rakh.
> 2. Har box ki ek line bhar, jis kram me box band hota hai:
>
> ```
>      4
>    /   \
>   2     7
>  / \   / \
> 1   3 6   9
>
> node | swap se pehle (left, right) | swap ke baad (left, right) | return
> -----+-----------------------------+----------------------------+-------
>      |                             |                            |
>      |                             |                            |
>      |                             |                            |
> ```
>
> 3. 4 ki line pe: sirf values 2 aur 7 badalte (pointer nahi), to 7 likhe node ke neeche kaun bachta, 1,3 ya 6,9?
> 4. Sab box band hone pe naya ped bana, aaine se mila. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `values swap` (pointer swap chahiye, poori branch)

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
> **COPY PE DRY RUN** · p = [1,2], q = [1,null,2] (sheet band, copy khol, pen utha)
> 1. Dono ped bagal-bagal bana. Har box me teen sawaal (dono NULL? ek NULL? val alag?) kis kram me poochhoge, khud tay kar.
> 2. Har jodi ki ek line bhar, jab tak root jodi ka box band na ho:
>
> ```
> p:   1          q:   1
>     /                 \
>    2                   2
>
> (p, q)  | dono NULL? | ek NULL? | val alag? | return
> --------+------------+----------+-----------+-------
>         |            |          |           |
>         |            |          |           |
>         |            |          |           |
> ```
>
> 3. Jodi (2, NULL) pe: val pehle poochhte to `q->val` kya padhta?
> 4. Left jodi ne false diya: right jodi ka box khula bhi? `&&` dekh. Root ne kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `p->val` pehle compare (null check se pehle)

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
> **COPY PE DRY RUN** · [1,2,2,3,4,4,3] (sheet band, copy khol, pen utha)
> 1. Milaan kisse shuru, root khud ya uske do bachche? Khud tay kar.
> 2. Har jodi ki ek line bhar, jab tak pehli jodi ka box band na ho:
>
> ```
>        1
>      /   \
>     2     2
>    / \   / \
>   3   4 4   3
>
> (p, q)  | null? | val same? | aage kaunsi do jodi | return
> --------+-------+-----------+---------------------+-------
>         |       |           |                     |
>         |       |           |                     |
>         |       |           |                     |
> ```
>
> 3. Jodi (2, 2) pe: Same Tree jaisa left se left milate to jodi (3, 4) banti ya (3, 3)? Jawab kya ho jaata?
> 4. Saari jodiyon ka jawab jod ke kya bacha? Ab neeche code se mila.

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
> **COPY PE DRY RUN** · [1,2,null,3,4,5,null,null,6] (sheet band, copy khol, pen utha)
> 1. maxDia shuru me kya, aur NULL ki height kya? Khud soch.
> 2. Har box ki ek line bhar, jis kram me box band hota hai:
>
> ```
>         1
>        /
>       2
>      / \
>     3   4
>    /     \
>   5       6
>
> node | left | right | left + right | maxDia | return
> -----+------+-------+--------------+--------+-------
>      |      |       |              |        |
>      |      |       |              |        |
>      |      |       |              |        |
> ```
>
> 3. 1 ki line pe: `max` ke bina `maxDia = left + right` hota to maxDia kya bachta? 5 se 6 tak edge gin.
> 4. 2 ki line pe: upar height ki jagah left + right bhejte to 1 pe left kya aata?
> 5. Sab box band hone pe maxDia me kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `maxDia = left + right` (max nahi, overwrite) · diameter return (height bhejni thi)

**CODE**
```cpp
int height(TreeNode *root, int &maxDia) {   // max-depth ka height(), maxDia by-REFERENCE
    if (!root)
        return 0;                           // null ki height 0: uske neeche koi edge nahi
    int left = height(root->left, maxDia);  // recurse PEHLE: kaam peeche aate hue (post-order)
    int right = height(root->right, maxDia);
    maxDia = max(maxDia, left + right);     // ★ EXTRA line: is node se guzarti diameter = leftH + rightH
                                            //   MAX (overwrite NAHI: test pass != code sahi)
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
> **COPY PE DRY RUN** · [-10,9,20,null,null,15,7] (sheet band, copy khol, pen utha)
> 1. maxSum shuru me kya, ki akela [-3] bhi chale? Khud soch.
> 2. Har box ki ek line bhar, jis kram me box band hota hai:
>
> ```
>     -10
>     /  \
>    9    20
>        /  \
>      15    7
>
> node | left (max 0 se) | right (max 0 se) | val + left + right | maxSum | return
> -----+-----------------+------------------+--------------------+--------+-------
>      |                 |                  |                    |        |
>      |                 |                  |                    |        |
>      |                 |                  |                    |        |
> ```
>
> 3. [2,-1] pe 2 ki line bhar: -1 wali baah `max(0, ...)` ke bina seedha lete to maxSum kitna banta? Sahi kitna?
> 4. maxSum me kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `maxSum = 0` ([-3] pe galat) · arm seedha `left` / `right` (minus baah bhi li)

**CODE**
```cpp
int maxDepth(TreeNode *root, int &maxSum) {
    if (!root)
        return 0;                           // base: null -> 0
    int left = max(0, maxDepth(root->left, maxSum));     // ★ (3) minus arm -> 0 (lene se sum ghatta)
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
> **COPY PE DRY RUN** · [1,2,2,3,3,null,null,4,4] (sheet band, copy khol, pen utha)
> 1. NULL ka box kya lautata? "Ped toota" ki khabar upar kis number me bhejoge jo kabhi asli height na ho? Khud tay kar.
> 2. Har box ki ek line bhar, jis kram me box band hota hai:
>
> ```
>         1
>        / \
>       2   2
>      / \
>     3   3
>    / \
>   4   4
>
> node | left | right | abs(left - right) | return
> -----+------+-------+-------------------+-------
>      |      |       |                   |
>      |      |       |                   |
>      |      |       |                   |
> ```
>
> 3. Seedhi line 1 -> 2 -> 3 -> 4 (sab left) pe chala: 1 ko left se -1 mila. `if (left == -1) return -1;` na hota to abs(-1 - 0) aur 1 + max(-1, 0) kya bante, isBalanced kya bolta?
> 4. maxDepth(1) ne kya lautaya, isBalanced kya bola? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* left se `-1` aaya phir bhi aage hisaab · sirf root pe `abs(left - right) > 1` check (andar ka node chhoota)

**CODE**
```cpp
int maxDepth(TreeNode *root) {              // return = HEIGHT, ya -1 (neeche kahin imbalance)
    if (!root)
        return 0;                           // null ki height 0 (balanced hai, -1 nahi)
    int left = maxDepth(root->left);
    if (left == -1)
        return -1;                          // ★ left me imbalance -> -1 UPAR bhejo, aage mat dekho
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
> **COPY PE DRY RUN** · pre = [3,9,20,15,7], in = [9,3,15,20,7] (sheet band, copy khol, pen utha)
> 1. mp (inorder value -> index) khud bana. rootIndex shuru me kahan?
> 2. Har solve box ki ek line bhar, jis kram me box KHULTA hai:
>
> ```
> idx :  0   1   2   3   4
> pre :  3   9  20  15   7
> in  :  9   3  15  20   7
>
> solve(l, r) | rootIndex | root | pivot | left range | right range
> ------------+-----------+------+-------+------------+------------
>             |           |      |       |            |
>             |           |      |       |            |
>             |           |      |       |            |
> ```
>
> 3. solve(0, 0) pe base `l >= r` hota to 9 banta?
> 4. rootIndex `&` ke bina (copy) jaata to solve(2, 4) ko rootIndex kitna milta, root kaun banta?
> 5. Saare box ke node jod ke ped bana. Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `int rootIndex` (value-pass, `&` nahi) · base `l >= r` · `pivot - 1` / `pivot + 1` kahan lagana, yaad nahi aaya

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
> **COPY PE DRY RUN** · [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 4 (sheet band, copy khol, pen utha)
> 1. p aur q ko ped pe gol kar. NULL ka box kya lautata?
> 2. Har box ki ek line bhar, jis kram me box band hota hai:
>
> ```
>         3
>       /   \
>      5     1
>     / \   / \
>    6   2 0   8
>       / \
>      7   4
>
> node | root p ya q? | left | right | return
> -----+--------------+------+-------+-------
>      |              |      |       |
>      |              |      |       |
>      |              |      |       |
> ```
>
> 3. 5 pe hi ruk gaye, 4 tak gaye hi nahi. Phir bhi jawab sahi kaise?
> 4. Node 0 pe dono NULL: sirf `if (left == NULL && right != NULL) return right;` aur phir `return root;` hota to 0 upar kya bhejta, aur 3 pe jawab kya banta?
> 5. lca(3) ne kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `if (left == NULL && right != NULL) return right;` (dono khaali pe root gaya)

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
> **COPY PE DRY RUN** · [5,4,8,11,null,13,4], targetSum = 20 (sheet band, copy khol, pen utha)
> 1. Leaf ki pehchaan kya: asli bachche NULL, ya recursion ka jawab? Khud tay kar.
> 2. Har box ki ek line bhar, jis kram me box khulta hai:
>
> ```
>       5
>      / \
>     4   8
>    /   / \
>   11  13  4
>
> node | targetSum aaya | leaf? | neeche kitna bheja | return
> -----+----------------+-------+--------------------+-------
>      |                |       |                    |
>      |                |       |                    |
>      |                |       |                    |
> ```
>
> 3. 4 wali taraf se true aaya: 8 ka box khula bhi? `||` dekh.
> 4. [1,2], targetSum 1 pe: check NULL pe hota (`if (!root) return targetSum == 0;`) to 1 ke khaali right pe kya aata? Jawab sahi hota?
> 5. hasPathSum(5, 20) ne kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* beech ke node pe / recursion-result se leaf maan ke check

**CODE**
```cpp
bool hasPathSum(TreeNode *root, int targetSum) {   // root se LEAF tak sum == target?
    if (!root)
        return false;                       // base: null -> false
    if (!root->left && !root->right)        // ★ LEAF = ACTUAL bachche (root->left), recursion-result nahi
        return root->val == targetSum;      // leaf pe hi check: beech me mile to path adhoora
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
> **COPY PE DRY RUN** · [3,9,20,null,null,15,7] (sheet band, copy khol, pen utha)
> 1. root NULL ho to kya? Queue me root daal, ans khaali.
> 2. Har pop ki ek line bhar, jab tak queue khaali na ho:
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
>
> sz | pop | push (bachche) | queue (aage se) | temp
> ---+-----+----------------+-----------------+------
>    |     |                |                 |
>    |     |                |                 |
>    |     |                |                 |
> ```
>
> 3. Level 0 pe `sz` ki jagah har baar `i < q.size()` padhte: 3 pop hua, 9 aur 20 aaye. Loop kab rukta, temp me kaun-kaun aata?
> 4. Loop khatam pe ans kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* loop me `i < q.size()` (sz pehle nahi pakda) · `if (!root) return ans;` nahi likha (NULL push)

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
> **COPY PE DRY RUN** · [1,2,3,null,5,null,4] (sheet band, copy khol, pen utha)
> 1. Queue me root, ans khaali. Level ka aakhri kaise pehchanoge, i aur sz se? Khud soch.
> 2. Har pop ki ek line bhar, jab tak queue khaali na ho:
>
> ```
>   1
>  / \
> 2   3
>  \   \
>   5   4
>
> sz | i | pop | i == sz - 1? | queue (aage se) | ans
> ---+---+-----+--------------+-----------------+-----
>    |   |     |              |                 |
>    |   |     |              |                 |
>    |   |     |              |                 |
> ```
>
> 3. Level 1 (sz 2) pe: `i == sz` likhte to i kabhi 2 banta? ans me 3 jaata?
> 4. Loop khatam pe ans kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `i == sz` (0-based, `sz - 1` chahiye)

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
> **COPY PE DRY RUN** · [3,9,20,null,null,15,7] (sheet band, copy khol, pen utha)
> 1. levelCounter shuru me kya, ki root wala level seedha rahe? Khud tay kar.
> 2. Har level ki ek line bhar, jab tak queue khaali na ho:
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
>
> levelCounter | temp (seedha) | odd? ulta kiya? | ans me gaya | ++ ke baad
> -------------+---------------+-----------------+-------------+-----------
>              |               |                 |             |
>              |               |                 |             |
>              |               |                 |             |
> ```
>
> 3. `levelCounter++` check se PEHLE karte to level 0 ([3]) aur level 1 ([9,20]) pe check ke waqt counter kitna, kaun ulta hota?
> 4. Loop khatam pe ans kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `levelCounter++` reverse check se PEHLE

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
> **COPY PE DRY RUN** · [3,9,20,null,null,15,7] (sheet band, copy khol, pen utha)
> 1. Queue me root, depth = 0. Pehla leaf mile to depth lautaoge ya depth + 1? Khud soch.
> 2. Har pop ki ek line bhar, jab tak return na ho:
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
>
> depth | sz | pop | leaf? | push (bachche) | return?
> ------+----+-----+-------+----------------+--------
>       |    |     |       |                |
>       |    |     |       |                |
>       |    |     |       |                |
> ```
>
> 3. Ped 1 -> (2, 3), 2 ka left 4, 3 ka right 5 pe `depth++` for ke ANDAR rakh ke chala: kya lautta? Sahi kitna?
> 4. Seedhi line 2 -> 3 -> 4 (sab right) pe DFS `1 + min(leftD, rightD)` chala: 2 pe leftD kitna, jawab kya? 2 leaf hai kya?
> 5. Upar wale ped pe kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* DFS `1 + min(leftD, rightD)` (NULL ko depth 0) · `depth++` for ke andar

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
> **COPY PE DRY RUN** · [5,3,6,2,4,null,null,1], k = 3 (sheet band, copy khol, pen utha)
> 1. BST pe inorder ka kram kaisa niklega, khud soch.
> 2. Har push ki ek line bhar, jab tak inorder(5) ka box band na ho:
>
> ```
>         5
>        / \
>       3   6
>      / \
>     2   4
>    /
>   1
>
> push kaun | res ab tak | uska index
> ----------+------------+-----------
>           |            |
>           |            |
>           |            |
> ```
>
> 3. res ke neeche index 0, 1, 2 ... likh. `ans[k]` likhte to k = 3 pe kaun milta?
> 4. ans[k - 1] kya bacha? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* `ans[k]` (k 1-based)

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
> **COPY PE DRY RUN** · [5,4,6,null,null,3,7] (sheet band, copy khol, pen utha)
> 1. Shuru ki mini, maxi kya, ki koi bhi int (INT_MAX bhi) fit ho? Khud soch.
> 2. Har box ki ek line bhar, jis kram me box khulta hai:
>
> ```
>      5
>     / \
>    4   6
>       / \
>      3   7
>
> node | mini | maxi | val <= mini ya >= maxi? | return
> -----+------+------+-------------------------+-------
>      |      |      |                         |
>      |      |      |                         |
>      |      |      |                         |
> ```
>
> 3. 3 ki line pe: sirf parent 6 se milate (3 < 6) to pass hota? 5 ke hisaab se 3 kis taraf baitha hai?
> 4. solve(5) ne kya lautaya? Ab neeche code se mila.
>
> *Pehle yahan fisla tha:* sirf turant child se compare · `< mini || > maxi` (barabar bhi galat) · `solve(root, INT_MIN, INT_MAX)` ([2147483647] pe)

**CODE**
```cpp
bool solve(TreeNode *root, long long mini, long long maxi) {
    if (root == NULL)
        return true;                        // khaali subtree valid
    if (root->val <= mini || root->val >= maxi)
        return false;                       // <= aur >= : barabar bhi galat (BST me duplicate nahi)
    bool left = solve(root->left, mini, root->val);    // ★ LEFT jao -> maxi = val (chhota hona)
    bool right = solve(root->right, root->val, maxi);  // RIGHT jao -> mini = val (bada hona)
    return left && right;                   // && : dono subtree valid tabhi valid
}

bool isValidBST(TreeNode *root) {
    return solve(root, LLONG_MIN, LLONG_MAX);   // ★ long long: INT_MIN / INT_MAX se shuru kiya to node
}                                           //   khud INT_MAX ho ([2147483647]) -> strict = galat false
// alt: inorder strictly increasing? -> BST (kth smallest ka near-transfer)
```

**Milte-julte (mann ho to):** LC-99 Recover Binary Search Tree


