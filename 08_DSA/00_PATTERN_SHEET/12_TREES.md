## PATTERN 12 — TREES (recursion)

> [!CAUTION]
> ## Arpan bhai, ye TREES hai.
>
> **BROAD IDEA:** har tree-Q = RECURSION on TreeNode(val, left, right).
> 3 cheez -> BASE (null pe return) · dono taraf RECURSE · COMBINE.
>
> **Aasaan shabdon me:** har sawaal = recursion. BASE (null pe ruko), dono taraf NEECHE bhejo, upar COMBINE karo. Baaki sirf base aur combine badalte.
>
> **Yaad hai?** 14-Dec ki jaanch me Diameter pe `2 - 1 - 3` ke dabbe gin ke 3 bola tha, jawab 2 tha. Isliye neeche hara RUK.

**Is file ke upar:** KAB · lakeer vs dabbe · recurse pehle ya baad · core 4 line · tasveer · faisle · debug

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** TreeNode diya · depth / height / path / same / mirror · level-wise · BST
>
> **★ DHYAAN:** BST ka inorder = sorted

<br>

---

<br>

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **★** $\color{orange}{\textbf{LENGTH = LAKEEREIN (edges), DABBE (nodes) NAHI}}$**:** `1 - 2` ki length 1 (beech me ek lakeer). `2 - 1 - 3` = 2. Diameter / path ki ginti pe pehle socho: lakeer gin raha ya dabbe? (14-Dec, sheet jaanch me "2 1 3" ke dabbe gine the)

<br>

---

<br>

### Recurse PEHLE ya baad?

> [!IMPORTANT]
> **ORDER:** kaam recursion-RESULT pe depend kare -> recurse-PEHLE (post-order); independent -> free.

<br>

---

<br>

### CORE (har tree-Q bas yehi 4 line; sirf BASE + COMBINE badalte):

```
     solve(node) {
         if (node == NULL) return BASE;      // (1) base -> null pe ruko
         left  = solve(node->left);          // (2) node->left = NEECHE bhejo (call)
         right = solve(node->right);         // (3) left / right = jo VALUE wapas aayi (child ka jawab)
         return COMBINE(left, right);        // (4) apna jawab banao -> parent ko do (jawab neeche se upar)
     }
```

<br>

---

<br>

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
```

- har node SIRF apne 2 bachchon ka jawab leta -> apna banata -> upar deta. poora tree ek saath NAHI.
- null pe BASE -> phir jawab neeche se upar chadhta -> root pe final.

<br>

---

<br>

### Q1-Q4 FAISLE (kaunsa BASE / COMBINE / return)

- **Q1** `root->left` (asli bachcha: recurse · LEAF check · swap) vs `left` (return value: COMBINE me)
- **Q1b return type:** bool -> seedha call `||` / `&&` (variable nahi) · node -> LCA · int dobara chahiye -> variable
- **Q2 COMBINE:** deep / bada -> **max** · dono side match -> **&&** · koi ek path -> **||** · node dhundo -> node return
  - special condition kuch Q me: path-sum -> LEAF pe check · LCA -> `root == p || q`
- **Q3** answer seedha bane -> **RETURN** · parent ko height chahiye -> **height RETURN + answer GLOBAL** (diameter)
- **Q4** subtree se bane (height / sum) -> **UPAR return** · target path pe -> **value NEECHE carry** (path-sum)

<br>

---

<br>

### DEBUG (poora trace mat karo)

1. maano left / right mil gaya, bas **"is node pe kya"** socho
2. base + 2-3 node ka chhota tree haath se check
3. print: enter-print null-check ke **BAAD** (warna `null->val` crash), result variable me lo -> print + return dono

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): pre / in / post, bas print ki jagah badli ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai: teeno ek hi recursion, sirf VISIT ki jagah badli.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ 3 DFS TRAVERSALS (LC-144 / 94 / 145)

**SAWAAL**

Binary tree ka root diya hai.
Tree ke nodes ki values teen order me lautao:
preorder (node, left, right), inorder (left, node, right) aur postorder (left, right, node).

**Example 1**
```
Input:  root = [1,2,3,4,5]
Output: pre 1 2 4 5 3 · in 4 2 5 1 3 · post 4 5 2 3 1
Kyun:          1
             /   \
            2     3
           / \
          4   5
        pre  = node pehle: 1, phir poora left (2 4 5), phir right (3).
        in   = pehle poora left (4 2 5), phir node 1, phir right (3).
        post = pehle left (4 5 2), phir right (3), node 1 sabse baad.
```

**Example 2**
```
Input:  root = [1,null,2,3]
Output: pre 1 2 3 · in 1 3 2 · post 3 2 1
Kyun:     1
           \
            2
           /
          3
        pre  = 1, phir right wala 2, phir 2 ka left 3.
        in   = 1 ka left khaali, to 1; phir 2 ka left 3; phir 2.
        post = sabse neeche 3, phir 2, root 1 aakhir me.
```

**Example 3**
```
Input:  root = []
Output: teeno []
Kyun:   tree khaali, koi node hi nahi.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
      1
     / \
    2   3
   / \
  4   5
sirf 1 (node) kab likha, wahi badalta: pehle (pre) · 2 ke subtree ke baad (in) · sabse aakhir (post)
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
>       1
>      / \
>     2   3                                        pre   1 2 4 5 3
>    / \                                           in    4 2 5 1 3
>   4   5                                          post  4 5 2 3 1
>
> if (!root)
>     return;
>
>                                                  PRE:   push yahan, left se PEHLE
> inorder(root->left, res);
> res.push_back(root->val);                        IN:    push BEECH me
> inorder(root->right, res);
>                                                  POST:  push yahan, right ke BAAD
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
>       1
>      / \
>     2   3
>    / \
>   4   5
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> pre 1 2 4 5 3  ·  in 4 2 5 1 3  ·  post 4 5 2 3 1
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> 1 ka box khula   -> left box kholo
> 2 ka box khula   -> left box kholo
> 4 ka box khula   -> left NULL, right NULL -> 4 band, wapas 2 pe
> 2 pe wapas       -> right box kholo (5) ...
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Box khulne-band hone ka safar teeno order me same hai ya alag? Phir 1 PRE me pehle, IN me beech, POST me aakhir kaise aaya?
> 2. NULL ka box khula to wahan kya karoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **teeno ek hi recursion:** left box, right box, apna val likhna. Sirf `res.push_back(root->val)` ki JAGAH badalti: pehle (pre), beech (in), baad (post).
> - **NULL pe:** kuch nahi, seedha `return;`.
>
> </details>
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (<code>res.push_back(root->val)</code> kahan) (khol)</summary>
>
> ```
> Preorder / Inorder / Postorder (LC-144 / 94 / 145)
> teeno me sabse upar:   if (!root)  return;
> pre     PEHLE   ->  push,  left,  right
> in      BEECH   ->  left,  push,  right
> post    BAAD    ->  left,  right, push
> ```
>
> </details>
>
> Copy pe likh: `1, 2, 3` (1 upar, 2 left, 3 right). Teeno order me kya chhapa?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - pre: `1 2 3`
> - in: `2 1 3`
> - post: `2 3 1`
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale KTH SMALLEST IN A BST (LC-230) me. INORDER copy kar, bas:
> ```
> BST ka inorder = SORTED,  to     return ans[k - 1];
> ```

**Milte-julte (mann ho to):** LC-589 N-ary Tree Preorder Traversal · LC-590 N-ary Tree Postorder Traversal



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): MAX DEPTH, dono taraf ki height, 1 + bada ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: left ki height, right ki height, apni = 1 + dono me bada.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega. Aage Diameter, Max Path Sum, Balanced isi code me EK line jod ke bante hain.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ MAXIMUM DEPTH OF BINARY TREE (LC-104)

**SAWAAL**

Binary tree ka root diya hai.
Root se sabse door wale leaf tak raste me kitne node aate hain, wo lautao.
Khaali tree pe 0.

**Example 1**
```
Input:  root = [3,9,20,null,null,15,7]
Output: 3
Kyun:       3
           / \
          9   20
             /  \
            15   7
        3 -> 9 sirf 2 node. 3 -> 20 -> 15 (ya 7) = 3 node, sabse lamba. Isliye 3.
```

**Example 2**
```
Input:  root = [1,null,2]
Output: 2
Kyun:   1 ka sirf right bachcha 2. Rasta 1 -> 2 = 2 node.
```

**Example 3**
```
Input:  root = []
Output: 0
Kyun:   khaali tree, koi node nahi.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
    3
   / \
  9   20
     /  \
   15    7
sabse lamba: 3 -> 20 -> 15 = 3 NODE (edge nahi gine)
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
>     3
>    / \
>   9   20                                         jawab 3
>      /  \
>    15    7
>
> if (!root)
>     return 0;                                    NULL ki height 0
>
> int left = maxDepth(root->left);                 20 pe:  left 1,  right 1
> int right = maxDepth(root->right);
>
> return 1 + max(left, right);                     20 se 2,   3 pe 1 + max(1, 2) = 3
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> sabse lamba rasta 3 -> 20 -> 15 = 3 node. Jawab 3.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> 9    left NULL, right NULL                 -> upar bheja 1
> 15   left NULL, right NULL                 -> upar bheja 1
> 7    wahi                                  -> upar bheja 1
> 20   left se 1, right se 1                 -> upar kya bhejega?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 20 pe left 1, right 1 aaya: in dono se aur khud se 20 upar kitna bheje? Phir 3 pe kya bana?
> 2. NULL kya lautaye, ki 9 jaise leaf pe bhi 1 hi bane?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har node:** `1 + max(left, right)`. 20 -> 2, 3 -> 1 + max(1, 2) = 3.
> - **NULL -> 0:** tab leaf = 1 + max(0, 0) = 1.
>
> </details>
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Maximum Depth of Binary Tree (LC-104)
> if (!root)
>     return 0;                                      (NULL ki height 0)
> int left = maxDepth(root->left);
> int right = maxDepth(root->right);
> return 1 + max(left, right);
> ```
>
> </details>
>
> test case: `3, 9, 20, null, null, 15, 7`   (sahi 3)
> ```
>     3
>    / \
>   9   20          9 ke dono bachche NULL, dono se 0 aaya
>      /  \         9 ki height = 1 + max(0, 0) = 1
>    15    7
> ```
>
> - 20 pe kya bana?
> - 3 pe kya bana?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 15 aur 7 dono se 1 aaya: 1 + max(1, 1) = 2.
> - 9 se 1, 20 se 2 aaya: 1 + max(1, 2) = 3.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int maxDepth(TreeNode *root) {
    if (!root)
        return 0;                           // base: null -> 0
    int left = maxDepth(root->left);
    int right = maxDepth(root->right);
    return 1 + max(left, right);            // ★ khud = 1 + deep branch
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Neeche wale DIAMETER (LC-543) me. Yahi code copy kar, bas return se pehle EK line:
> ```
> maxDia = max(maxDia, left + right);          maxDia & se jaata, return ab bhi height
> ```

**Milte-julte (mann ho to):** LC-559 Maximum Depth of N-ary Tree



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): INVERT TREE, har node pe left-right swap ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: dono taraf neeche jao, phir apne do bachche aapas me badlo (pointer swap).** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ INVERT BINARY TREE (LC-226)

**SAWAAL**

Binary tree ka root diya hai.
Har node ke left aur right bachche aapas me badal do (tree ka aaina).
Root lautao.

**Example 1**
```
Input:  root = [4,2,7,1,3,6,9]
Output: [4,7,2,9,6,3,1]
Kyun:        4                    4
           /   \                /   \
          2     7     ->       7     2
         / \   / \            / \   / \
        1   3 6   9          9   6 3   1
        4 ke bachche 2,7 -> 7,2.  2 ke 1,3 -> 3,1.  7 ke 6,9 -> 9,6.
```

**Example 2**
```
Input:  root = [2,1,3]
Output: [2,3,1]
Kyun:   2 ke bachche 1,3 badle -> 3,1.
```

**Example 3**
```
Input:  root = []
Output: []
Kyun:   khaali tree, badalne ko kuch nahi.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
     4                  4
   /   \              /   \
  2     7     ->     7     2
 / \   / \          / \   / \
1   3 6   9        9   6 3   1
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
>       4                      4
>      / \                    / \
>     2   7         ->       7   2
>    / \                        / \
>   1   3                      3   1
>
> if (!root)
>     return nullptr;
>
> invertTree(root->left);                          2 ke neeche:  1, 3  ->  3, 1
> invertTree(root->right);                         7: kuch nahi
>
> swap(root->left, root->right);                   4 pe: poori branch badli (POINTER, value nahi)
> return root;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (bagal me uska aaina bhi khud bana ke rakh)
>
> ```
>       4
>      / \
>     2   7
>    / \
>   1   3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 4 ke left 7, right 2;  aur 2 ke left 3, right 1
> ```
>
> **▸ CODE KI TARAH CHAL** (neeche se upar)
>
> ```
> 1, 3   leaf, dono bachche NULL          -> aaine me bhi waise hi
> 2      left 1, right 3                  -> aaine me left 3, right 1
> 7      leaf                             -> kuch nahi badla
> 4      left poora 2 wala hissa, right 7 -> 7 left aaye, poora 2 wala hissa right. Kya badloge?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 4 pe sirf 2 aur 7 ki VALUE badli to 1 aur 3 kiske neeche reh jaate? Badalna kya hai, number ya poori branch?
> 2. Leaf 1 pe value badalne jaate to NULL bachche ki value kaun padhta?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har node pe ek hi kaam:** apne dono bachche aapas me badalna, `swap(root->left, root->right)`.
> - **POINTER swap, value nahi:** pointer badla to poori branch (1, 3 ke saath) saath chalti. Value-swap = sirf 2 number badle, aur leaf pe NULL->val CRASH.
> - **NULL pe:** `return nullptr;`. Recurse dono taraf, order free.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `values swap` (pointer swap chahiye, poori branch)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Invert Binary Tree (LC-226)
> if (!root)
>     return nullptr;
> invertTree(root->left);
> invertTree(root->right);
> swap(root->left, root->right);                     (POINTER badlo, value nahi)
> return root;
> ```
>
> </details>
>
> **SWAP KA JAAL (Invert Tree, LC-226):** bachchon ki VALUE badal di to?
>
> test case: `4, 2, 7, 1, 3`
> ```
>       4                   4                      4
>      / \                 / \                    / \
>     2   7               7   2                  7   2
>    / \                 / \                        / \
>   1   3               3   1                      3   1
>
>    shuru              VALUE badli (GALAT)       sahi
> ```
>
> - Value badli to 3 aur 1 kiske neeche reh gaye?
> - Leaf 1 pe `root->left->val` kya padhega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 7 ke neeche. 2 ke neeche hone the.
> - NULL ka val = crash.
> - POINTER badlo to poori branch saath chalti: `swap(root->left, root->right);`
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-951 Flip Equivalent Binary Trees



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: RECURSE + COMBINE  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Same Tree (LC-100) -> Subtree of Another Tree (LC-572) -> Symmetric Tree (LC-101).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ SAME TREE (LC-100)

**SAWAAL**

Do binary tree p aur q diye hain.
Kya dono ka dhaancha aur har node ki value bilkul ek jaisi hai?
true ya false lautao.

**Example 1**
```
Input:  p = [1,2], q = [1,null,2]
Output: false
Kyun:   p:   1        q:   1
            /               \
           2                 2
        values same (1, 2), par p me 2 LEFT bachcha, q me RIGHT. Dhaancha alag.
```

**Example 2**
```
Input:  p = [1,2,3], q = [1,2,3]
Output: true
Kyun:   dono me 1 ke left 2, right 3. Dhaancha bhi same, values bhi same.
```

**Example 3**
```
Input:  p = [1,2,1], q = [1,1,2]
Output: false
Kyun:   dhaancha same (1 ke do bachche), par p ka left 2 hai aur q ka left 1. Value alag.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
p:   1          q:   1
    /                 \
   2                   2
values same, par 2 ek me LEFT, doosre me RIGHT -> false
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> p:   1          q:   1                           jawab false
>     /                 \
>    2                   2
>
> if (p == NULL && q == NULL)
>     return true;
> if (p == NULL && q != NULL)                      NULL wali jaanch PEHLE, val baad me
>     return false;
> if (p != NULL && q == NULL)                      left jodi (2, NULL): yahin false
>     return false;
> if (p->val != q->val)
>     return false;
> else if (p->val == q->val)                       dono taraf match chahiye, isliye &&
>     return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (do ped bagal-bagal)
>
> ```
> p:   1          q:   1
>     /                 \
>    2                   2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> false: values same, par 2 ek me left, doosre me right
> ```
>
> **▸ CODE KI TARAH CHAL** (har box me ek JODI: p ka node + q me usi jagah wala)
>
> ```
> jodi (1, 1)      dono hain, 1 = 1          -> ab left jodi, right jodi se poochho
> jodi (2, NULL)   p ka left 2, q ka NULL    -> pehle val milaaoge to q ka val kahan se?
> jodi (NULL, 2)   right jodi, ulti kahani
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. (2, NULL) pe teen jaanch (dono NULL, ek NULL, val) kis order me, ki crash na ho?
> 2. Left jodi se false aa gaya: right jodi kholna bhi zaroori hai? Dono jodi ka jawab kaise jodoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har jodi pe ek hi sawaal:** ye do node same hain?
> - **null checks PEHLE:** dono NULL -> true, ek NULL -> false, phir val. Warna null->val crash.
> - **`&&`:** `isSameTree(p->left, q->left) && isSameTree(p->right, q->right)`, dono side match chahiye.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `p->val` pehle compare (null check se pehle) · ek taraf NULL wala case chhoot gaya (21-Jun)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Dhaancha = Same Tree (tera hi code) (khol)</summary>
>
> ```
> if (p == NULL && q == NULL)
>     return true;
> if (p == NULL && q != NULL)                        (ek khaali, ek nahi)
>     return false;
> if (p != NULL && q == NULL)
>     return false;
> if (p->val != q->val)
>     return false;
> else if (p->val == q->val)
>     return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
> ```
>
> </details>
>
> **NULL KA JAAL (Same Tree, LC-100):** ek taraf NULL wala case chhoot gaya, ya `p->val` pehle mila diya, to?
>
> **Raasta:** p = `1, 2` aur q = `1, null, 2`. Ek ungli p ke left pe, ek q ke left pe.
>
> ```
> p ka left      2
> q ka left      NULL
> ```
>
> - Pehle val milaya to `q->val` kahan se aayega?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Kahin se nahi. NULL ka val = crash.
> - Isliye teeno NULL wali jaanch PEHLE, val sabse baad.
>
> </details>
>
> <details><summary>Ab har sawaal me sirf "kya badla" (khol)</summary>
>
> ```
> Subtree of Another Tree (LC-572)                   <- har node pe upar wala Same Tree chalao
>     if (subRoot == NULL)
>         return true;
>     if (root == NULL)                              (root khatam, kahin nahi mila)
>         return false;
>     if (isIdentical(root, subRoot))                (isIdentical = Same Tree ka hi code)
>         return true;
>     return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
>                                                    (sirf ROOT neeche jaata, subRoot poora wahi)
>
>
> Symmetric Tree (LC-101)                            <- Same Tree hi, bas TEDHA milao
>     return isSameTree(p->left, q->right) && isSameTree(p->right, q->left);
>     shuru:  root NULL  ->  return true;
>             return isSameTree(root->left, root->right);
> ```
>
> </details>
>
> **Symmetric Tree (LC-101):** copy pe likh: `1, 2, 2, 3, 4, 4, 3`.
>
> - Same Tree jaisa (seedha) milaya to kahan toota?
> - Tedha milaya to?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> SEEDHA
> left 2 ka left   3       right 2 ka left    4       alag, yahin toota
>
> TEDHA
> left 2 ka left   3       right 2 ka right   3       same
> left 2 ka right  4       right 2 ka left    4       same   ->   true
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal SUBTREE OF ANOTHER TREE (LC-572) me. Yahi function copy kar, bas use har root pe chalao:
> ```
> if (subRoot == NULL) return true;
> if (root == NULL) return false;                     root khatam, warna root->left pe crash
> if (isIdentical(root, subRoot)) return true;
> return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);       sirf ROOT neeche jaata
> ```

**Milte-julte (mann ho to):** LC-572 Subtree of Another Tree



<br>

<p align="center">████████████████</p>

<br>

### ▸ SUBTREE OF ANOTHER TREE (LC-572)

**SAWAAL**

Do binary tree diye hain: root aur subRoot.
Kya root ke andar koi node aisa hai jahan se neeche ka POORA ped (us node ke saare bachche, aakhri leaf tak) subRoot jaisa ho?
Dhaancha bhi same, values bhi same. true ya false lautao.

**Example 1**
```
Input:  root = [3,4,5,1,2], subRoot = [4,1,2]
Output: true
Kyun:   root:     3          subRoot:   4
                 / \                   / \
                4   5                 1   2
               / \
              1   2
        root ka 4 wala hissa 4 -> (1, 2) hai, aur 1, 2 ke neeche kuch nahi. subRoot bilkul wahi.
```

**Example 2**
```
Input:  root = [3,4,5,1,2,null,null,null,null,0], subRoot = [4,1,2]
Output: false
Kyun:   root:     3
                 / \
                4   5
               / \
              1   2
                 /
                0
        4 wala hissa upar se same dikhta hai, par 2 ke neeche 0 bhi hai. subRoot me 2 leaf hai.
        poora ped same nahi, aur koi aur node 4 wala nahi. Isliye false.
```

**Example 3**
```
Input:  root = [12], subRoot = [2]
Output: false
Kyun:   root me sirf 12 hai, 2 kahin nahi.
```

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SAME TREE ka bhai.
- Same tree me do ped ko jodi-jodi milaaya tha. Yahan wo milaana kis-kis node se shuru karna padega?
- Milaan fail hua to aage kahan dhoondhoge: root ke bachchon me, ya subRoot ke bachchon me?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = `isIdentical` upar wala SAME TREE hi hai, use har root node pe chalao
>
> ```diff
> root:      3              subRoot:   4           jawab true
>           / \                       / \
>          4   5                     1   2
>         / \
>        1   2
>
> if (subRoot == NULL)
>     return true;
> if (root == NULL)                                root khatam, kahin nahi mila
>     return false;
>
> if (isIdentical(root, subRoot))                  3 pe nahi,  4 pe poora mila
>     return true;
>
> return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);     sirf ROOT neeche jaata
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> root:      3              subRoot:   4
>           / \                       / \
>          4   5                     1   2
>         / \
>        1   2
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true: root ka 4 wala hissa
> ```
>
> **▸ CODE KI TARAH CHAL** (har root node pe khade hoke: yahan se neeche ka ped subRoot jaisa?)
>
> ```
> node 3   3 vs subRoot ka 4, value alag      -> yahan se nahi mila. Ab kahan dhoondhoge?
> node 4   4 = 4, neeche jodi-jodi (1,1) (2,2), sabke neeche NULL-NULL  -> poora mila: true
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 3 pe nahi mila: aage root ke left / right me dhoondhoge, ya subRoot ke left / right me? 4 pe wala "poora milaana" upar kis sawaal me kiya tha?
> 2. Root khatam ho gaya (NULL) aur kahin nahi mila to kya lautaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har root node pe ek hi sawaal:** yahan se poora ped same? = `isIdentical` (SAME TREE ka hi code).
> - **nahi mila to:** `isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot)`. subRoot wahi ka wahi poora rehta.
> - **root NULL:** `return false;` (kahin nahi mila).
>
> </details>
>
> </details>
>
> <details><summary>Arpan ka nikala (11-Dec, pehli baar)</summary>
>
> Neeche wale recursion me sirf ROOT ka left / right jaata hai, subRoot ka nahi. Kyun? Agar subRoot ka bhi left / right kar diya to wo (4 ki jagah) 1 aur 2 pe chala jaayega, aur poora subRoot kabhi milega hi nahi. Main tree pe left / right chal sakte hain, subRoot pe nahi; subRoot ke left / right tabhi jab milaan shuru ho chuka ho (isIdentical ke andar). Same tree ka hi bhai hai, almost identical.
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool isIdentical(TreeNode *root, TreeNode *subRoot) {   // = SAME TREE
    if (root == NULL && subRoot == NULL)
        return true;
    if (root == NULL || subRoot == NULL)
        return false;
    if (root->val == subRoot->val)
        return isIdentical(root->left, subRoot->left) && isIdentical(root->right, subRoot->right);
    return false;
}

bool isSubtree(TreeNode *root, TreeNode *subRoot) {
    if (subRoot == NULL)
        return true;
    if (root == NULL)
        return false;                       // root khatam, kahin nahi mila
    if (isIdentical(root, subRoot))
        return true;                        // yahan se poora ped same
    return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
                                            // ★ sirf ROOT ka left / right; subRoot POORA wahi rehta (uska left / right
                                            //   kiya to 1, 2 pe chala jaata, poora kabhi milta hi nahi)
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal SYMMETRIC TREE (LC-101) me ye nahi, SAME TREE ka code copy kar, bas:
> ```
> pehli call         isSameTree(root->left, root->right)
> aakhri line        TEDHI:  (p->left, q->right)  &&  (p->right, q->left)
> ```

**Milte-julte (mann ho to):** LC-1367 Linked List in Binary Tree



<br>

<p align="center">████████████████</p>

<br>

### ▸ SYMMETRIC TREE (LC-101)

**SAWAAL**

Binary tree ka root diya hai.
Kya tree beech se aaine jaisa hai, matlab left hissa right hisse ka ulta roop hai?
true ya false lautao.

**Example 1**
```
Input:  root = [1,2,2,3,4,4,3]
Output: true
Kyun:          1
             /   \
            2     2
           / \   / \
          3   4 4   3
        left 2 ke bachche 3,4 aur right 2 ke 4,3.
        bahar-bahar 3 = 3, andar-andar 4 = 4. Aaina hai.
```

**Example 2**
```
Input:  root = [1,2,2,null,3,null,3]
Output: false
Kyun:          1
             /   \
            2     2
             \     \
              3     3
        dono 3 RIGHT me hain. Aaine me left wale ka 3 right ki taraf, to right wale ka 3 LEFT me hona chahiye tha.
```

**Example 3**
```
Input:  root = [1]
Output: true
Kyun:   sirf ek node, dono taraf khaali. Khaali ka aaina khaali.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
       1
     /   \
    2     2
   / \   / \
  3   4 4   3
bahar-bahar 3 = 3, andar-andar 4 = 4 -> true
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar SAME TREE ka bhai.
- Same Tree me do alag ped the aur left se left, right se right milaya. Yahan ped ek hi hai: milaan kin do hisson ka, aur kaunsa bachcha kisse milega?
- copy pe [1,2,2,3,4,4,3] bana: left 2 ka left (3) right 2 ke kis bachche se milna chahiye taaki aaina bane?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala SAME TREE copy kar, bas aakhri line TEDHI
>
> ```diff
>        1
>      /   \
>     2     2                                      jawab true
>    / \   / \
>   3   4 4   3
>
> shuru:
>     if (!root)
>         return true;
>     return isSameTree(root->left, root->right);          pehli jodi = root ke do bachche
>
> isSameTree ki aakhri line:
>     return isSameTree(p->left, q->right) && isSameTree(p->right, q->left);       3 vs 3,   4 vs 4
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (beech me ek khadi line khinch)
>
> ```
>        1
>      /   \
>     2     2
>    / \   / \
>   3   4 4   3
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true: khadi line ke left wala hissa, right wale ka ulta roop
> ```
>
> **▸ CODE KI TARAH CHAL** (Same Tree wali jodi-jaanch, ek hi ped ke do hisse)
>
> ```
> jodi 1   left 2             vs   right 2             root ke dono bachche: dono hain, val same
> jodi 2   left 2 ka left 3   vs   right 2 ka right 3  bahar-bahar: 3 = 3
> jodi 3   left 2 ka right 4  vs   right 2 ka left 4   andar-andar: 4 = 4
> neeche   3 aur 4 ke bachche dono taraf khaali: (NULL, NULL)  ->  ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Same Tree jaisa left se left milaya hota (left 2 ka left 3 vs right 2 ka left 4) to kya aata? To Same Tree ke code me kaunsi ek cheez badlegi?
> 2. Pehli jodi kaun si, root khud, ya uske dono bachche?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Same Tree wali hi jodi-jaanch,** sirf ek badlaav: CROSS. `isSameTree(p->left, q->right) && isSameTree(p->right, q->left)`.
> - **pehli jodi:** root ke dono bachche, `isSameTree(root->left, root->right)`.
>
> </details>
>
> </details>
>
> <details open><summary>$\color{#3FB950}{\large\pmb{\mathbf{ARPAN\ BHAI,\ YE\ TUNE\ NIKAALA\ THA}}}$</summary>
>
> Tera nikala: "beech me se cut karo to dono taraf same hona chahiye", bas Same Tree ka cross (left ka left vs right ka right).
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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
        // ★ CROSS: left ka left vs right ka RIGHT (bahar-bahar), left ka right vs right ka LEFT (andar-andar)
        //   seedha (left vs left) hota to [1,2,2,3,4,4,3] me 3 vs 4 = false, sahi true
        return isSameTree(p->left, q->right) && isSameTree(p->right, q->left);   // ★ CROSS = mirror
    return false;
}

bool isSymmetric(TreeNode *root) {
    if (!root)
        return true;
    return isSameTree(root->left, root->right);   // root khud nahi, uske dono bachche aapas me mirror
}
```

</details>

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: RECURSE + COMBINE  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: RETURN ONE + TRACK ANOTHER  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 3 sawaal EK HI PARIVAAR ke: Diameter of Binary Tree (LC-543) -> Binary Tree Maximum Path Sum (LC-124) -> Balanced Binary Tree (LC-110).** Teeno = upar MAX DEPTH ka code + ek line.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ DIAMETER OF BINARY TREE (LC-543)

**SAWAAL**

Binary tree diya hai.
Kinhi bhi do node ke beech sabse lamba rasta kitna hai, wo edges ki ginti me lautao.
Rasta root se guzre, ye zaroori nahi.

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.}}}$ **Yahan tu phisla tha (14-Dec).**
>
> ```
>       1
>      / \
>     2   3          2 - 1 - 3  ka diameter?
> ```
>
> Tune bola **3**. Tune DABBE gine (2, 1, 3).
> Ye sawaal **LAKEEREIN** ginta hai: `2 - 1` ek, `1 - 3` do. Jawab **2**.
>
> Isiliye code me `left + right` (1 + 1), `+ 1` nahi.
> Ginti shuru karne se pehle khud se poochh: **"lakeer gin raha hoon ya dabbe?"**

**Example 1**
```
Input:  root = [1,2,3,4,5]
Output: 3
Kyun:          1
             /   \
            2     3
           / \
          4   5
        4 -> 2 -> 1 -> 3 = 3 edge (ya 5 -> 2 -> 1 -> 3). 4 -> 2 -> 5 sirf 2 edge. Isse lamba koi nahi.
```

**Example 2**
```
Input:  root = [1,2]
Output: 1
Kyun:   sirf do node, 1 -> 2 = 1 edge.
```

**Example 3**
```
Input:  root = [1,2,null,3,4,5,null,null,6]
Output: 4
Kyun:          1
              /
             2
            / \
           3   4
          /     \
         5       6
        5 -> 3 -> 2 -> 4 -> 6 = 4 edge. Ye root 1 se guzarta hi nahi.
        root se sabse lamba (1 -> 2 -> 3 -> 5) sirf 3 edge.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
      1
     / \
    2   3
   / \
  4   5
4 - 2 - 1 - 3 = 3 EDGE (node nahi gine)
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MAX DEPTH se milta-julta (neeche se height upar laana).
- Max depth me har node ne apni height upar bheji. Yahan node 2 pe khade ho: 3 se 4 tak ka raasta kitna lamba, aur use kahan ginoge?
- Node 2 upar kya bhejega: wo raasta, ya apni height?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala MAX DEPTH copy kar, bas beech me EK line
>
> ```diff
>         1
>        /
>       2                                          jawab 4   (5 - 3 - 2 - 4 - 6)
>      / \
>     3   4
>    /     \
>   5       6
>
> int maxDia = 0;                                  height(root, maxDia) me & se jaata
>
>     int left = height(root->left, maxDia);
>     int right = height(root->right, maxDia);
>
> -   "2 - 1 - 3" ka diameter 3 bola tha           FISLA: dabbe gine. Lakeerein 2 hain, isliye + 1 nahi (14-Dec)
>     maxDia = max(maxDia, left + right);          2 pe 2 + 2 = 4,   1 pe 3 + 0 = 3, max se 4 bacha
>
>     return 1 + max(left, right);                 upar ab bhi HEIGHT
>
> return maxDia;                                   return wali height nahi
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
>         1
>        /
>       2
>      / \
>     3   4
>    /     \
>   5       6
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 4 edge: 5 - 3 - 2 - 4 - 6, aur ye root 1 se guzarta hi nahi
> ```
>
> **▸ CODE KI TARAH CHAL** (har node pe Max Depth wali height dono taraf se, NULL ki 0)
>
> ```
> 5, 6   leaf, dono taraf 0      -> guzarta rasta 0 edge, upar height 1
> 3, 4   ek taraf 1, doosri 0    -> guzarta rasta 1 edge, upar height 2
> 2      left 2, right 2         -> guzarta rasta 4 edge. Upar kya bheje?
> 1      left 3, right 0         -> guzarta rasta sirf 3 edge
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 2 pe 4 edge, left ke 2 aur right ke 2 se kaise bana? Aur 2 upar parent ko kya bheje, height ya ye rasta?
> 2. 1 pe sirf 3 bana: sabse lamba 4 kahan rakhoge, ki 1 pe aake mit na jaaye?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har node pe do alag cheez:** parent ko HEIGHT jaati (`return 1 + max(left, right)`), aur rasta yaad rakhna hai.
> - **rasta = `left + right`,** ek alag `maxDia` (by-reference) me: `maxDia = max(maxDia, left + right)`, overwrite nahi.
> - **jawab = `maxDia`,** return wali height nahi.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `maxDia = left + right` (max nahi, overwrite) · diameter return (height bhejni thi)
>
> (14-Dec, sheet jaanch) `2 - 1 - 3` ka diameter 3 bola: dabbe gine, lakeerein (edges) nahi. 2 lakeer = 2 = `left + right` (1 + 1), `+ 1` nahi.
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Dhaancha = Max Depth (upar wala), aur Diameter me kya badla (khol)</summary>
>
> ```
> if (!root)
>     return 0;
> int left = height(root->left);
> int right = height(root->right);
>                                                    <- yahan ek line
> return 1 + max(left, right);                       (upar ko HEIGHT bhejo)
> ```
>
> Ab har sawaal me sirf "kya badla":
> ```
> Diameter of Binary Tree (LC-543)                   int height(TreeNode *root, int &maxDia)
>     maxDia = max(maxDia, left + right);            (left + right = lakeerein, + 1 NAHI)
>     shuru maxDia = 0,   jawab = maxDia             (return wali height nahi)
> ```
>
> </details>
>
> **OVERWRITE KA JAAL (Diameter, LC-543):** seedha `maxDia = left + right` likha to?
>
> test case: `1, 2, null, 3, 4, 5, null, null, 6`   (sahi 4)
> ```
>         1
>        /
>       2            node 2:   left 2 + right 2 = 4      maxDia = 4
>      / \           node 1:   left 3 + right 0 = 3      maxDia = 3, 4 mit gaya   (GALAT)
>     3   4
>    /     \
>   5       6
> ```
>
> - Sahi wali line node 1 pe maxDia kitna rakhti?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `max(maxDia, left + right)` = max(4, 3) = 4. 4 bacha raha.
>
> </details>
>
> **DABBE ya LAKEER (Diameter, LC-543):** `2 - 1 - 3` ka diameter kitna?
>
> **Raasta:** `2 - 1 - 3` me dabbon pe nahi, beech ki lakeeron pe ungli rakh ke gin.
>
> - Kitni lakeerein?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2: `2 - 1` ek, `1 - 3` do.
> - Yahi left 1 + right 1 hai. Isliye `+ 1` nahi.
>
> </details>
>
> <details><summary>Maximum Path Sum me kya badla (khol)</summary>
>
> ```
> Binary Tree Maximum Path Sum (LC-124)              <- Diameter hi, height ki jagah SUM
>     int left = max(0, maxDepth(root->left, maxSum));      (minus wali daal mat lo)
>     int right = max(0, maxDepth(root->right, maxSum));
>     maxSum = max(maxSum, root->val + left + right);
>     return root->val + max(left, right);           (upar sirf EK taraf jaa sakta)
>     shuru maxSum = INT_MIN,   jawab = maxSum
> ```
>
> </details>
>
> **MINUS KA JAAL (Maximum Path Sum, LC-124):** `max(0, ...)` nahi lagaya to? Aur `maxSum = 0` se shuru kiya to?
> ```
> [2, -1]   (sahi 2)      bina max(0, ...):   2 + (-1) = 1              (GALAT)
> [-3]      (sahi -3)     maxSum = 0 se:      max(0, -3) = 0            (GALAT)
> ```
>
> - `[2, -1]` pe `max(0, -1)` lagaya to 2 pe kitna bana?
> - `[-3]` pe `maxSum = INT_MIN` se shuru kiya to kya aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 2 + 0 = 2, sahi. Minus wali daal li hi nahi.
> - max(INT_MIN, -3) = -3, sahi.
>
> </details>
>
> **Copy pe likh:** `-10, 9, 20, null, null, 15, 7` pe Max Path Sum. 20 wale node pe khada ho.
>
> - maxSum kya bana?
> - Upar kya gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 15 + 20 + 7 = 42, dono taraf.
> - 20 + max(15, 7) = 35, sirf EK taraf.
>
> </details>
>
> <details><summary>Balanced me kya badla (khol)</summary>
>
> ```
> Balanced Binary Tree (LC-110)                      <- -1 = "toota hua"
>     int left = maxDepth(root->left);
>     if (left == -1)                                (left aate hi, right pe jaane se pehle)
>         return -1;
>     int right = maxDepth(root->right);
>     if (right == -1)
>         return -1;
>     if (abs(left - right) > 1)
>         return -1;
>     jawab = maxDepth(root) != -1
> ```
>
> </details>
>
> **HAR NODE KA JAAL (Balanced Binary Tree, LC-110):** farak sirf root pe dekha to? Aur left se -1 aaya phir bhi aage hisaab kiya to?
>
> test case: `1, 2, 2, 3, null, null, 3, 4, null, null, 4`   (sahi false)
> ```
>         1
>        / \
>       2   2
>      /     \
>     3       3
>    /         \
>   4           4
> ```
>
> **Raasta:** root pe height gin: left 3, right 3, farak 0. Root theek lagta hai.
>
> - Ab ungli left wale 2 pe rakh: uska left kitna, right kitna?
> - Dono 2 se -1 aaye par jaancha nahi: root pe -1 aur -1 ka farak kitna?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Left 2, right 0. Farak 2 = toota. Isliye farak HAR node pe dekho.
> - Farak 0, sab "theek" lagega = galat true. Isliye -1 aate hi turant `return -1`.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
int height(TreeNode *root, int &maxDia) {   // max-depth ka height(), maxDia by-REFERENCE
    if (!root)
        return 0;                           // null ki height 0: uske neeche koi edge nahi
    int left = height(root->left, maxDia);  // recurse PEHLE: kaam peeche aate hue (post-order)
    int right = height(root->right, maxDia);
    maxDia = max(maxDia, left + right);     // ★ EXTRA line: is node se guzarti diameter = leftH + rightH
                                            //   MAX (overwrite NAHI: test pass != code sahi)
                                            //   overwrite: copy wale ped me 2 pe 4 bana, phir root 1 pe 3 + 0 = 3 ne mita diya, sahi 4
                                            // ★ + 1 NAHI: edges ginni hain, node nahi. 2 - 1 - 3 me left 1 + right 1 = 2 (sahi), + 1 = 3
    return 1 + max(left, right);            // ★ HEIGHT return (parent ko yahi chahiye)
}

int diameterOfBinaryTree(TreeNode *root) {
    int maxDia = 0;                         // 0 se theek: diameter edge-ginti hai, kabhi minus nahi
    height(root, maxDia);
    return maxDia;                          // diameter = BYPRODUCT -> global maxDia (return nahi)
}
```

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal MAXIMUM PATH SUM (LC-124) me. Yahi code copy kar, height ki jagah SUM, bas:
> ```
> maxDia = 0          ki jagah     maxSum = INT_MIN
> left, right         ki jagah     max(0, ...)                    minus wali daal lo hi mat
> left + right        ki jagah     root->val + left + right
> return 1 + max      ki jagah     root->val + max(left, right)
> ```

**Milte-julte (mann ho to):** LC-687 Longest Univalue Path



<br>

<p align="center">████████████████</p>

<br>

### ▸ BINARY TREE MAXIMUM PATH SUM (LC-124, Hard)

**SAWAAL**

Binary tree diya hai (values minus bhi).
Koi bhi juda hua rasta chuno (kam se kam ek node, root se guzarna zaroori nahi).
Raste ke nodes ka sabse bada jod lautao.

**Example 1**
```
Input:  root = [-10,9,20,null,null,15,7]
Output: 42
Kyun:       -10
            /  \
           9    20
               /  \
              15   7
        rasta 15 -> 20 -> 7 = 42.
        root -10 jodna pade (jaise 9 -> -10 -> 20 -> 15 = 34) to jod ghatta hai, isliye chhoda.
```

**Example 2**
```
Input:  root = [1,2,3]
Output: 6
Kyun:   rasta 2 -> 1 -> 3 = 6. Sab plus hain, to teeno lena hi sabse bada.
```

**Example 3**
```
Input:  root = [-3]
Output: -3
Kyun:   sirf ek node, kam se kam ek lena hi hai. Isliye -3.
```

**Example 4**
```
Input:  root = [2,-1]
Output: 2
Kyun:   2 ka left bachcha -1. [2] akela = 2, [2,-1] = 1. -1 lena ghaata, isliye 2.
```

**DIAMETER vs MAX PATH SUM (line-by-line):**

```
DIAMETER (upar)                      MAX PATH SUM
-------------------------            -------------------------------------
left  = height(L, maxDia)            left  = max(0, maxDepth(L, maxSum))   <- neg arm -> 0
right = height(R, maxDia)            right = max(0, maxDepth(R, maxSum))
maxDia = max(maxDia, left+right)     maxSum = max(maxSum, left + root->val + right)  <- +root
return 1 + max(left,right)           return root->val + max(left,right)           <- val, 1 nahi
```

**Chauraha (junction):**

```
         root
        /    \
    Lgain    Rgain      parent ko : root + max(L,R)   [EK sadak hi upar ja sakti]
                        answer me : L + root + R      [junction pe DONO sadak, upar nahi]
```

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar DIAMETER ka bhai.
- Diameter me har node pe edge gine the aur upar height bheji thi. Yahan edge ki jagah kya jodna hai, aur upar kya bhejoge?
- copy pe 2 ke neeche -5 wala chhota ped bana: diameter jaisa hi joda to -5 wali baah se jod badha ya ghata?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala DIAMETER copy kar, height ki jagah SUM
>
> ```diff
>      -10
>     /   \
>    9     20                                      jawab 42   (15 + 20 + 7)
>         /  \
>       15    7
>
> int maxSum = INT_MIN;                            0 se nahi: akela [-3] ho to jawab -3
>
> -   max(0, ...) yaad nahi aaya, sheet dekhi      FISLA: [2, -1] pe 2 + (-1) = 1 aata, sahi 2 (17-Sep)
>     int left = max(0, maxDepth(root->left, maxSum));           minus wali daal = 0, lo hi mat
>     int right = max(0, maxDepth(root->right, maxSum));
>
>     maxSum = max(maxSum, root->val + left + right);            20 pe:  20 + 15 + 7 = 42, dono taraf
>     return root->val + max(left, right);                       upar:   20 + 15 = 35, sirf EK taraf
>
> return maxSum;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
>      -10
>     /   \
>    9     20
>         /  \
>       15    7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 15 + 20 + 7 = 42. -10 jodne se jod ghatta, isliye chhoda. Jawab 42.
> ```
>
> **▸ CODE KI TARAH CHAL**
>
> ```
> 15   leaf   -> upar baah 15
> 7    leaf   -> upar baah 7
> 20   left baah 15, right baah 7   -> 20 se guzarta rasta 15 + 20 + 7 = 42, yaad rakh
>             -> upar -10 ko kya bheje?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 20 upar -10 ko 42 bhejega ya 35? -10 se guzarte raste me 20 ki dono baah ek saath aa sakti?
> 2. -10 pe 9 + (-10) + 35 = 34 bana. Jawab 42 kahan se aaya, aur -10 upar kya lautayega?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Diameter wale hi do kaam:** upar EK baah: `root->val + max(left, right)` (20 -> 35). Yaad rakho dono baah: `maxSum = max(maxSum, left + root->val + right)` (20 pe 42).
> - **minus baah -> 0:** `max(0, ...)`, lene se jod ghatta.
> - **`maxSum = INT_MIN`:** akela [-3] pe jawab -3 hona chahiye, 0 nahi.
> - Arpan (30-Aug): "bahut easy, ye question kuch bhi nahi, LC hard bas ek tag hai."
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `maxSum = 0` ([-3] pe galat) · arm seedha `left` / `right` (minus baah bhi li)
>
> 0 se clamp (`max(0, ...)`) dry run nahi kiya isliye nahi nikla, sheet se dekhna pada. Ye sochne se nahi, dry run se nikalta hai.
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal BALANCED BINARY TREE (LC-110) me ye nahi, MAX DEPTH ka code copy kar, bas `-1` = "toota hua":
> ```
> left ya right -1 aaya           return -1;
> abs(left - right) > 1           return -1;
> jawab                           maxDepth(root) != -1
> ```

**Milte-julte (mann ho to):** LC-2246 Longest Path With Different Adjacent Characters



<br>

<p align="center">████████████████</p>

<br>

### ▸ BALANCED BINARY TREE (LC-110)

**SAWAAL**

Binary tree diya hai.
Kya har node pe uske left aur right subtree ki height ka farak 1 ya usse kam hai?
true ya false lautao.

**Example 1**
```
Input:  root = [1,2,2,3,3,null,null,4,4]
Output: false
Kyun:            1
                / \
               2   2
              / \
             3   3
            / \
           4   4
        root pe left height 3 (2 -> 3 -> 4), right height 1 (sirf 2). Farak 2 > 1.
```

**Example 2**
```
Input:  root = [3,9,20,null,null,15,7]
Output: true
Kyun:   root pe left height 1 (9), right 2 (20 -> 15). Farak 1, chalega.
        9, 20, 15, 7 sab pe bhi farak 1 ya 0. Har node theek.
```

**Example 3**
```
Input:  root = []
Output: true
Kyun:   khaali tree, koi node hi nahi jahan farak bigde.
```

**Example 4**
```
Input:  root = [1,null,2,null,3]
Output: false
Kyun:   1 -> right 2 -> right 3, ek seedhi line.
        root 1 pe left height 0, right height 2. Farak 2 > 1.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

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

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar MAX DEPTH ka bhai.
- Max Depth me har node apni height upar bhejta tha. Yahan "ped toota" ki khabar bhi upar jaani hai: ek hi lautaye number me dono kaise jaayenge?
- copy pe [1,null,2,null,3] bana: har node pe left aur right height likh, kis node pe farak 1 se zyada hua?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala MAX DEPTH copy kar, `-1` = "toota hua"
>
> ```diff
>         1
>        / \
>       2   2                                      jawab false
>      /     \
>     3       3
>    /         \
>   4           4
>
> int left = maxDepth(root->left);
> if (left == -1)                                  left toota, turant upar bhejo
>     return -1;
>
> int right = maxDepth(root->right);
> if (right == -1)
>     return -1;
>
> if (abs(left - right) > 1)                       left wale 2 pe:  2 - 0 = 2, toota (root pe 3 - 3 = 0 dikhta)
>     return -1;
>
> int result = 1 + max(left, right);
> return result;
>
> jawab:  maxDepth(root) != -1
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
>         1
>        / \
>       2   2
>      /     \
>     3       3
>    /         \
>   4           4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> root pe left 3, right 3, theek dikhta. Par left wale 2 pe: left 2, right 0, farak 2. Jawab false.
> ```
>
> **▸ CODE KI TARAH CHAL** (har node pe Max Depth wali height, NULL ki 0)
>
> ```
> 4 (left)   leaf                    -> height 1
> 3 (left)   left 1, right 0         -> farak 1, theek, height 2
> 2 (left)   left 2, right 0         -> farak 2, yahin TOOTA. Upar kya bheje?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Left wala 2 asli height 3 hi upar bhej de, to root pe left 3, right 3: jawab kya aata? "Toota" ki khabar ek hi lautaye number me kaise jaaye?
> 2. Root ko left se wo "toota" wala number mila, to right wala hissa khologe ya turant upar bhej doge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Max Depth + `-1`:** toota to `-1` lautao (asli height kabhi -1 nahi hoti). Warna `1 + max(left, right)`.
> - **left / right `-1` aaya -> turant `-1` upar,** aage hisaab nahi.
> - **har node pe `abs(left - right) > 1` check,** sirf root pe nahi: isi ped me root balanced dikhta hai.
> - Arpan (25-Jul): "aisi trick turant dimaag me aani mushkil, isliye hum problem kar rahe. 20 din baad karunga to trick recall nahi hogi, isliye revision important."
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> left se `-1` aaya phir bhi aage hisaab · sirf root pe `abs(left - right) > 1` check (andar ka node chhoota)
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: RETURN ONE + TRACK ANOTHER  ────────────</b></p>

<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): BUILD TREE, preorder se root, inorder me pivot ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: preorder ka agla = root, inorder me uska index (map) = pivot, pivot ke left wale left subtree, right wale right.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ CONSTRUCT BINARY TREE FROM PREORDER AND INORDER TRAVERSAL (LC-105)

**SAWAAL**

Ek binary tree ka preorder aur inorder order diya hai (saari values alag).
Inse wapas wahi tree banao aur root lautao.

**Example 1**
```
Input:  preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
Output: [3,9,20,null,null,15,7]
Kyun:   preorder me node sabse pehle aata hai, to pehla 3 = root.
        inorder me 3 ke left [9] = left subtree, 3 ke right [15,20,7] = right subtree.
        right hisse me preorder ka agla 20 = uska root, 15 uske left, 7 right.
                3
               / \
              9   20
                 /  \
                15   7
```

**Example 2**
```
Input:  preorder = [-1], inorder = [-1]
Output: [-1]
Kyun:   ek hi node, wahi root.
```

**Example 3**
```
Input:  preorder = [1,2], inorder = [2,1]
Output: [1,2]
Kyun:   preorder ka pehla 1 = root. Inorder me 2, 1 se pehle hai, to 2 = 1 ka LEFT bachcha.
```

<details><summary>SAAR (dry run ke baad khol)</summary>

```
VISUAL:   preorder  [3] 9 20 15 7        inorder  9 | 3 | 15 20 7
                   ^root                           L  root   R
        -> tree:       3
                      / \
                     9   20
                        /  \
                      15    7
```

</details>

<details><summary>DRY-RUN (dry run ke baad khol)</summary>

```
DRY-RUN (rootIndex aage badhta, pivot = inorder me root):
  solve(0,4): rootIndex=0 -> root=3,  pivot=1 | L=solve(0,0)   R=solve(2,4)
    solve(0,0): rootIndex=1 -> root=9,  pivot=0 | NULL, NULL   (leaf 9)
    solve(2,4): rootIndex=2 -> root=20, pivot=3 | L=solve(2,2)   R=solve(4,4)
      solve(2,2): rootIndex=3 -> root=15, pivot=2 | leaf 15
      solve(4,4): rootIndex=4 -> root=7,  pivot=4 | leaf 7
```

</details>

**BF (linear scan) vs OPTIMIZE (map):**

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
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
> index:  0  1   2   3  4
> pre  :  3  9  20  15  7                          pre ka agla = root
> in   :  9  3  15  20  7                          mp:  value -> inorder ka index
>
> int rootIndex = 0,  l = 0,  r = n - 1            &rootIndex: saari calls me EK hi ginti
>
> if (l > r)                                       l == r pe ek node bacha hai, wo banega
>     return NULL;
>
> int pivot = mp[preorder[rootIndex]];             3 ka pivot 1
> rootIndex++;
> TreeNode *newNode = new TreeNode(inorder[pivot]);
>
> -pivot - 1 / pivot + 1 kahan, yaad nahi aaya     FISLA: pivot khud root ban chuka, dono range se BAHAR (4-Dec)
> newNode->left = solve(rootIndex, preorder, inorder, l, pivot - 1, mp);       (0, 0) = 9,  LEFT pehle
> newNode->right = solve(rootIndex, preorder, inorder, pivot + 1, r, mp);      (2, 4) = 15 20 7
>
> return newNode;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
> index:  0  1   2   3  4
> pre  :  3  9  20  15  7
> in   :  9  3  15  20  7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> pre ka pehla 3 = root. Inorder me 3 ke left [9], right [15, 20, 7]. Right ka root 20, uske left 15, right 7.
>
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> **▸ CODE KI TARAH CHAL** (har call ko inorder ki range l se r milti, pre pe counter "agla root kaun")
>
> ```
> call (0, 4)   pre se 3 = root    inorder me 3 index 1 pe   -> left range ?, right range ?
> call (0, 0)   pre se 9 = root    akela 9                    -> leaf
> right call    pre se agla kaun?  20
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 3 index 1 pe mila: left range 0 se kahan tak, right range kahan se 4 tak? call (0, 0) khaali hai ya ek node?
> 2. Right call pe pre ka counter 20 pe kaise pahuncha? Counter har call ka apna copy hota to yahan kya dikhta?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **range:** left `(l, pivot - 1)`, right `(pivot + 1, r)`. Khaali sirf `l > r` pe; `l == r` = ek node.
> - **`int &rootIndex`:** ek hi counter saari calls me (left hisse me badha, right ko wahi dikhe). Root uthate hi `++`.
> - **map {inorder value -> index}:** root dhoondhna O(1).
> - Arpan (1-Sep): "preorder se root, wo inorder me do, bas left root - 1 tak aur root + 1 se right, recursion. Bas ye tha isme, aur kuch nahi."
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `int rootIndex` (value-pass, `&` nahi) · base `l >= r` · `pivot - 1` / `pivot + 1` kahan lagana, yaad nahi aaya
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Construct Binary Tree from Preorder and Inorder Traversal (LC-105)
> buildTree:   mp[inorder[i]] = i;                   (value -> index, ek baar)
>              int rootIndex = 0;                    (preorder me agla root kaun)
>              return solve(rootIndex, preorder, inorder, 0, inorder.size() - 1, mp);
>
> solve(int &rootIndex, preorder, inorder, int l, int r, mp):      (& = sab calls me EK hi ginti)
>     if (l > r)
>         return NULL;
>     int pivot = mp[preorder[rootIndex]];           (inorder me root kahan)
>     rootIndex++;
>     TreeNode *newNode = new TreeNode(inorder[pivot]);
>     newNode->left = solve(rootIndex, preorder, inorder, l, pivot - 1, mp);        (LEFT pehle)
>     newNode->right = solve(rootIndex, preorder, inorder, pivot + 1, r, mp);
>     return newNode;
> ```
>
> </details>
>
> **PIVOT (Build Tree, LC-105):** `pivot - 1` aur `pivot + 1` kahan lagana? Pivot khud root ban chuka, isliye dono range se BAHAR.
>
> **Copy pe likh:** preorder `3, 9, 20, 15, 7`, inorder `9, 3, 15, 20, 7`.
>
> - 3 ka pivot kahan?
> - Left me kaun gaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Inorder ke index 1 pe.
> - Sirf 9.
>
> </details>
>
> **JAAL 1 (Build Tree, LC-105):** `l >= r` likha to?
>
> test case wahi: 3 ka pivot 1, to left ki range l = 0, r = 0.
>
> - Is range me kitne node hain?
> - `>=` likha to 9 ka kya hua?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Ek node: 9.
> - `0 >= 0` sach, NULL laut gaya, 9 bana hi nahi. Isliye `if (l > r)`.
>
> </details>
>
> **JAAL 2 (Build Tree, LC-105):** `&` bina `int rootIndex` likha to har call ko apni alag copy milti
> ```
> root 3 bana         rootIndex 1
> left  (0, 0)        9 bana, left ne apni copy 2 ki
>                     bahar wale ko pata hi nahi
> right (2, 4)        iske paas abhi bhi 1
>                     phir 9 bana   (GALAT, sahi 20)
> ```
>
> - `int &rootIndex` hota to right wali call ko kitna milta?
> - To right me kaunsa number banta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - rootIndex = 2 milta. Saari calls me EK hi ginti chalti.
> - preorder[2] = 20, sahi. Isliye `&`.
>
> </details>
>
> <details><summary><b>BOARD PE DRY RUN: preorder 3, 9, 20, 15, 7</b> (l, r, pivot har call ke apne, rootIndex sabka EK)</summary>
>
> ```
> KADAM 1    nayi call: solve(l = 0, r = 4)
>            preorder    3     9     20     15     7
>                        ^
>                     rootIndex
>            inorder     9     3     15     20     7
>                        ^     ^                   ^
>                        l   pivot                 r
>            pivot = mp[preorder[0]] = mp[3] = 1
>            3 bana,  rootIndex++  0 se 1
>            ab left:  solve(l, pivot - 1) = solve(0, 0)
>
> KADAM 2    nayi call: solve(l = 0, r = 0)
>            preorder    3     9     20     15     7
>                              ^
>                          rootIndex
>            inorder     9     3     15     20     7
>                        ^
>                        l
>                        r
>                      pivot
>            pivot = mp[preorder[1]] = mp[9] = 0
>            9 bana,  rootIndex++  1 se 2
>            ab left:  solve(l, pivot - 1) = solve(0, -1)
>
> KADAM 3    nayi call: solve(l = 0, r = -1)
>            0 > -1, return NULL
>            rootIndex 2 pe hi KHADA
>
> KADAM 4    wapas 9 wali call me (kadam 2 wali)
>            yahan chhoda tha:   l = 0, r = 0, pivot = 0
>            9 ka left = NULL
>            rootIndex = 2       (sabka EK hi, isliye aage badha hua mila)
>            ab right: solve(pivot + 1, r) = solve(1, 0)
>
> KADAM 5    nayi call: solve(l = 1, r = 0)
>            1 > 0, return NULL
>            rootIndex 2 pe hi KHADA
>
> KADAM 6    wapas 9 wali call me (kadam 2 wali)
>            yahan chhoda tha:   l = 0, r = 0, pivot = 0
>            9 ka right = NULL
>            9 poora ho gaya, ye call bhi wapas
>
> KADAM 7    wapas 3 wali call me (kadam 1 wali)
>            yahan chhoda tha:   l = 0, r = 4, pivot = 1
>            3 ka left = 9
>            rootIndex = 2       (sabka EK hi, isliye aage badha hua mila)
>            ab right: solve(pivot + 1, r) = solve(2, 4)
>
> KADAM 8    nayi call: solve(l = 2, r = 4)
>            preorder    3     9     20     15     7
>                                    ^
>                                rootIndex
>            inorder     9     3     15     20     7
>                                    ^      ^      ^
>                                    l    pivot    r
>            pivot = mp[preorder[2]] = mp[20] = 3
>            20 bana,  rootIndex++  2 se 3
>            ab left:  solve(l, pivot - 1) = solve(2, 2)
> ```
>
> Aage 15 aur 7 bhi isi tarah. Poora ped:
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
TreeNode *solve(int &rootIndex, vector<int> &preorder, vector<int> &inorder, int l, int r,
                unordered_map<int, int> &mp) {   // &rootIndex: ek pointer SAB calls me shared (neeche)
    if (l > r)
        return NULL;                        // > (>= nahi): l==r pe ek node bacha, wo banana hai
    int pivot = mp[preorder[rootIndex]];    // inorder me root kahan (map = O(1))
    rootIndex++;                            // ★ ++ turant: agla preorder element = agla root
    TreeNode *newNode = new TreeNode(inorder[pivot]);
    // ★ pivot - 1 / pivot + 1: pivot khud root ban chuka, dono range se BAHAR. 3 inorder index 1 pe ->
    //   left (0, 0) = [9], right (2, 4) = [15, 20, 7]; pivot rakha to 3 dobara range me aata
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

</details>

**Milte-julte (mann ho to):** LC-106 Construct Binary Tree from Inorder and Postorder Traversal · LC-889 Construct Binary Tree from Preorder and Postorder Traversal



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): search + BUBBLE-UP (jise dhundh rahe wo mila -> UPAR return; DONO taraf se mila = answer) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: mila to UPAR bhejo; dono taraf se mila = wahi jawab.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ LOWEST COMMON ANCESTOR OF A BINARY TREE (LC-236)

**SAWAAL**

Binary tree ka root aur do node p, q diye hain.
Wo sabse neeche wala node lautao jiske neeche p aur q dono aate hain.
Node khud bhi p ya q ho sakta hai.

**Example 1**
```
Input:  root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 4
Output: 5
Kyun:            3
              /     \
             5       1
            / \     / \
           6   2   0   8
              / \
             7   4
        4 to 5 ke neeche hai (5 -> 2 -> 4). 5 khud p hai, to 5 ke neeche dono aa gaye.
        5 se neeche koi node 5 ko apne neeche nahi rakhta. Isliye 5.
```

**Example 2**
```
Input:  same tree, p = 5, q = 1
Output: 3
Kyun:   5 left taraf, 1 right taraf. Dono ko neeche rakhne wala sabse neeche node sirf root 3.
```

**Example 3**
```
Input:  root = [1,2], p = 1, q = 2
Output: 1
Kyun:   2, 1 ka bachcha hai, aur 1 khud p hai. Isliye 1.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
>         3
>       /   \
>      5     1                                     p = 5,  q = 4      jawab 5
>     / \   / \
>    6   2 0   8
>       / \
>      7   4
>
> if (!root)
>     return NULL;
> if (root == p || root == q)                      5 mila: khud ko upar bheja, neeche gaya hi nahi
>     return root;
>
> TreeNode *left = lowestCommonAncestor(root->left, p, q);         3 pe:  left 5
> TreeNode *right = lowestCommonAncestor(root->right, p, q);              right NULL
>
> if (left == NULL)                                dono khaali ho to bhi NULL hi jaata (0, 8, 1)
>     return right;
> else if (right == NULL)                          3 pe yahi:  5 upar
>     return left;
>
> return root;                                     dono taraf se mila = yahi LCA  (p = 5, q = 1 me 3)
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (p = 5 aur q = 4 gol kar)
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
> **▸ AANKH SE DEKH**
>
> ```
> 5 (4 to 5 ke neeche hi hai, aur 5 khud p)
> ```
>
> **▸ CODE KI TARAH CHAL** (har node neeche dhoondhta, jo mila wo upar bhejta)
>
> ```
> 3        na p, na q                     -> left me dhoondhne gaya
> 5        khud p hai                     -> khud ko upar bheja, neeche gaya hi nahi
> 1        0, 8 ke dono taraf NULL        -> kuch nahi mila. Upar kya bheje?
> 3 wapas  left se 5, right se kuch nahi  -> jawab 5
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 5 ne 4 to dekha hi nahi, phir bhi jawab sahi kaise? Aur 1 jise kuch nahi mila, upar kya bheje ki 0 jaisa khaali node galti se jawab na bane?
> 2. Agar q = 1 hota, to 3 ko dono taraf se kuch milta. Tab jawab kaun?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har node pe ek hi sawaal:** neeche se kya mila? `root == p || root == q` -> khud ko upar bhejo.
> - **kuch nahi mila -> `NULL`.** Ek taraf mila -> wahi upar (`if (left == NULL) return right;` dono-khaali pe bhi NULL hi jaata).
> - **dono taraf mila -> `root`** = split point = LCA.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `if (left == NULL && right != NULL) return right;` (dono khaali pe root gaya)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Lowest Common Ancestor of a Binary Tree (LC-236)
> if (!root)
>     return NULL;
> if (root == p || root == q)
>     return root;                                   (mila, upar bhejo)
> TreeNode *left = lowestCommonAncestor(root->left, p, q);
> TreeNode *right = lowestCommonAncestor(root->right, p, q);
> if (left == NULL)
>     return right;
> else if (right == NULL)
>     return left;
> return root;                                       (dono taraf se aaya = ye LCA)
> ```
>
> </details>
>
> **DONO KHAALI KA JAAL (LCA, LC-236):** if me `left == NULL && right != NULL` likha to dono khaali pe root chala jaata
>
> test case: `3, 5, 1, 6, 2, 0, 8, null, null, 7, 4`,  p = 5, q = 4   (sahi 5).
>
> Dono if me aisa `&&` laga ho to:
> ```
>         3
>       /   \
>      5     1            0:   dono taraf NULL, dono if chhoot gaye   ->   0 khud upar chala gaya
>     / \   / \           8:   wahi   ->   8 upar
>    6   2 0   8          1:   left 0, right 8   ->   1 upar
>       / \               3:   left 5, right 1   ->   3   (GALAT)
>      7   4
> ```
>
> - Sirf `left == NULL` likha ho to 0 upar kya bhejta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - `return right`, aur right bhi NULL. To NULL upar gaya.
> - 0 jaisa khaali node jawab me ghusta hi nahi.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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
    return root;                            // ★ DONO non-null -> yahi split point = LCA
}
```

</details>

**Milte-julte (mann ho to):** LC-235 Lowest Common Ancestor of a Binary Search Tree · LC-865 Smallest Subtree with all the Deepest Nodes



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): carry-value DOWN + root-to-LEAF (target ghatao, LEAF pe check, combine = OR) ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: target NEECHE le jao (ghata ke), LEAF pe check.**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ PATH SUM (LC-112)

**SAWAAL**

Binary tree ka root aur ek targetSum diya hai.
Kya root se kisi leaf tak aisa rasta hai jiske nodes ka jod targetSum ke barabar ho?
true ya false lautao.

**Example 1**
```
Input:  root = [5,4,8,11,null,13,4], targetSum = 20
Output: true
Kyun:          5
              / \
             4   8
            /   / \
          11   13  4
        5 + 4 + 11 = 20, aur 11 leaf hai. Mil gaya.
        baaki raste: 5 + 8 + 13 = 26, 5 + 8 + 4 = 17.
```

**Example 2**
```
Input:  root = [1,2,3], targetSum = 5
Output: false
Kyun:   do hi raste: 1 + 2 = 3, 1 + 3 = 4. Koi 5 nahi.
```

**Example 3**
```
Input:  root = [1,2,3], targetSum = 4
Output: true
Kyun:   1 + 3 = 4, aur 3 leaf hai.
```

**Example 4**
```
Input:  root = [], targetSum = 0
Output: false
Kyun:   khaali tree me koi rasta hi nahi, to 0 ka jod bhi nahi bana.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
      5
     / \
    4   8
   /   / \
  11  13  4
root se LEAF tak poora rasta: 5+4+11 = 20 -> true
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
>       5
>      / \
>     4   8                                        targetSum = 20      jawab true   (5 + 4 + 11)
>    /   / \
>   11  13  4
>
> if (!root)
>     return false;
>
> if (!root->left && !root->right)                 LEAF = asli dono bachche NULL
>     return root->val == targetSum;               11 pe:  11 == 11, true
>
> return hasPathSum(root->left, targetSum - root->val) ||        neeche ghata ke:  20,  15,  11
>        hasPathSum(root->right, targetSum - root->val);
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (targetSum = 20)
>
> ```
>       5
>      / \
>     4   8
>    /   / \
>   11  13  4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> true: 5 + 4 + 11 = 20, aur 11 leaf hai
> ```
>
> **▸ CODE KI TARAH CHAL** (upar se neeche, har node pe: abhi aur kitna chahiye)
>
> ```
> 5    20 chahiye, 5 mila        -> neeche 15
> 4    15 chahiye, 4 mila        -> neeche 11. 4 ka right NULL, wahan se false aata. 4 leaf hai?
> 11   11 chahiye, 11 hi hai     -> dono bachche NULL, asli leaf: true
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Leaf kis cheez se pehchanoge, 4 ke asli bachche dekh ke ya NULL wale box ka jawab dekh ke?
> 2. Har node neeche kya bhejega? Aur 4 wali taraf se true aa chuka, 8 wali taraf kholni padi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **target NEECHE le jao:** `targetSum - root->val` bachche ko bhejo.
> - **leaf = asli bachche:** `!root->left && !root->right`, tab `root->val == targetSum`. Beech me mile to rasta adhoora.
> - **`||`:** koi ek rasta bana de to kaafi. NULL -> `false`.
> - **jaal:** [1, 2] (1 upar, 2 left), targetSum 1: 1 ke khaali right (NULL) pe hi check kar liya to galat true aata.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> beech ke node pe / recursion-result se leaf maan ke check
>
> Leaf ko recursion ke jawab se pehchaana, asli leaf check (`!root->left && !root->right`) nahi kiya: `5 -> 3`, target 5 pe galat true.
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Path Sum (LC-112)
> if (!root)
>     return false;
> if (!root->left && !root->right)                   (LEAF = dono bachche NULL)
>     return root->val == targetSum;                 (sirf LEAF pe)
> return hasPathSum(root->left, targetSum - root->val)
>     || hasPathSum(root->right, targetSum - root->val);
> ```
>
> </details>
>
> **LEAF KA JAAL (Path Sum, LC-112):** leaf ko neeche se aaye jawab se pehchana, asli bachche dekh ke nahi, to?
>
> test case: root = [1, 2], targetSum = 1   (sahi false).
>
> "NULL pe pahuncha aur 0 bacha to true" likha to:
> ```
>     1          1 mila, 1 - 1 = 0 bacha
>    /           right NULL hai, 0 bacha   ->   true   (GALAT)
>   2
> ```
>
> - 1 leaf hai kya?
> - Leaf kaise pehchanoge, NULL pe pahunch ke ya node pe khade hoke?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, uske left me 2 hai.
> - Node pe khade hoke dono bachche dekho: `if (!root->left && !root->right)`
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool hasPathSum(TreeNode *root, int targetSum) {   // root se LEAF tak sum == target?
    if (!root)
        return false;                       // base: null -> false
    if (!root->left && !root->right)        // ★ LEAF = ACTUAL bachche (root->left), recursion-result nahi
                                            //   NULL wale box pe check kiya hota to [1, 2], target 1 me 1 ke khaali
                                            //   right pe hi true = galat (1 leaf nahi, uska left 2 hai), sahi false
        return root->val == targetSum;      // leaf pe hi check: beech me mile to path adhoora
    return hasPathSum(root->left, targetSum - root->val) ||    // value NEECHE carry (target ghatao)
           hasPathSum(root->right, targetSum - root->val);     // || : koi ek path bana de to kaafi
}
```

</details>

**Milte-julte (mann ho to):** LC-113 Path Sum II · LC-129 Sum Root to Leaf Numbers



<br>
<br>
<br>
<br>

<h2 align="center" style="color:#ff7b72">════════  PARIVAAR: BFS / LEVEL ORDER  ════════</h2>

> [!CAUTION]
> **Arpan bhai, neeche 4 sawaal EK HI PARIVAAR ke: Binary Tree Level Order Traversal (LC-102) -> Binary Tree Right Side View (LC-199) -> Binary Tree Zigzag Level Order Traversal (LC-103) -> Minimum Depth of Binary Tree (LC-111).**
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ BINARY TREE LEVEL ORDER TRAVERSAL (LC-102)

**SAWAAL**

Binary tree ka root diya hai.
Har level ke nodes ko left se right, alag-alag list me lautao (list of lists).

**Example 1**
```
Input:  root = [3,9,20,null,null,15,7]
Output: [[3],[9,20],[15,7]]
Kyun:       3            level 0 : 3
           / \
          9   20         level 1 : 9, 20
             /  \
            15   7       level 2 : 15, 7
```

**Example 2**
```
Input:  root = [1]
Output: [[1]]
Kyun:   sirf ek level, usme sirf 1.
```

**Example 3**
```
Input:  root = []
Output: []
Kyun:   khaali tree, koi level nahi.
```

**Example 4**
```
Input:  root = [1,2,3,4,null,null,5]
Output: [[1],[2,3],[4,5]]
Kyun:       1            level 0 : 1
           / \
          2   3          level 1 : 2, 3
         /     \
        4       5        level 2 : 4, 5  (alag parent ke hain, par level ek hi)
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
  3          level 0: [3]
 / \
9   20       level 1: [9,20]
   /  \
 15    7     level 2: [15,7]
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** (yahi BFS neeche ke teeno me)
>
> ```diff
>     3
>    / \
>   9   20                                         jawab [[3], [9, 20], [15, 7]]
>      /  \
>    15    7
>
> if (!root)
>     return ans;
> q.push(root);
>
> while (!q.empty())
>     int sz = q.size();                           for se PEHLE:  1,  2,  2
>     vector<int> temp;                            while ke ANDAR, har level pe naya
>
>     for (int i = 0; i < sz; i++)
>         TreeNode *curr = q.front();
>         q.pop();
>         temp.push_back(curr->val);               9, 20
>         if (curr->left != NULL)
>             q.push(curr->left);
>         if (curr->right != NULL)                 20 ke 15, 7 peeche, agle level ke
>             q.push(curr->right);
>
>     ans.push_back(temp);                         level poora hone pe
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (bagal me ek queue: aage se nikalta, peeche daalte)
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [[3], [9, 20], [15, 7]]
> ```
>
> **▸ CODE KI TARAH CHAL** (queue me 3 daal ke shuru)
>
> ```
> level 0   queue [3]      3 nikla, temp [3]       -> 9, 20 peeche: queue [9, 20]
>           level 0 me sirf 3 tha, par queue me ab 2. Loop "queue me abhi kitne?" poochhe to kab rukta?
> level 1   queue [9, 20]  9 nikla, 20 nikla       -> 15, 7 peeche. temp [9, 20]
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Level ke kitne node hain, wo ginti kab pakdoge?
> 2. Khaali ped ([]) pe shuru me queue me kya daloge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har level pe ek hi kaam:** is level ke node nikaalo, unke bachche agle level ke liye peeche daalo.
> - **`int sz = q.size();` for se PEHLE:** loop me push se size badalta, warna agle level ke node is level me ghus jaate.
> - **`if (!root) return ans;`:** warna NULL push, phir node->val crash.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> loop me `i < q.size()` (sz pehle nahi pakda) · `if (!root) return ans;` nahi likha (NULL push)
>
> - 22-Jun: level ki list (v) har level pe naye se nahi banayi, purani values agle level me judti gayi. {1,2,3} pe [[1],[2,3]] chahiye tha. v while ke ANDAR banao (har level fresh).
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>BFS dhaancha (chaaron me same, tera hi code) (khol)</summary>
>
> ```
> root NULL  ->  khaali jawab lautao                 (Minimum Depth me 0)
> queue<TreeNode *> q;
> q.push(root);
> while (!q.empty()) {
>     int sz = q.size();                             (is level me kitne)
>     for (int i = 0; i < sz; i++) {
>         TreeNode *curr = q.front();
>         q.pop();
>                                                    <- (A) yahan
>         if (curr->left != NULL)
>             q.push(curr->left);
>         if (curr->right != NULL)
>             q.push(curr->right);
>     }
>                                                    <- (B) yahan
> }
> ```
>
> </details>
>
> **SZ KA JAAL (Level Order, LC-102):** sz pehle nahi pakda, loop me `i < q.size()` likha to?
>
> test case: `3, 9, 20, null, null, 15, 7`
> ```
> i < sz           ->   [[3], [9, 20], [15, 7]]
> i < q.size()     ->   [[3, 9], [20, 15], [7]]      (GALAT, loop me push hua to agla level isi me ghus gaya)
> ```
>
> <details><summary>Level Order: kya badla, aur kahan baithta (khol)</summary>
>
> ```
> Binary Tree Level Order Traversal (LC-102)
>     sz ke saath:  vector<int> temp;                (while ke ANDAR, har level pe naya)
>     (A)  temp.push_back(curr->val);
>     (B)  ans.push_back(temp);
> ```
>
> </details>
>
> **TEMP KA JAAL (Level Order, LC-102):** `vector<int> temp;` while ke BAHAR banaya to?
>
> test case: `1, 2, 3`   (sahi [[1], [2, 3]])
> ```
> [[1], [1, 2, 3]]   (GALAT, purana 1 agle level me bhi chala aaya)
> ```
>
> - Doosra level shuru hua to temp me pehle se kya pada tha?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Pehle level ka 1.
> - Isliye temp while ke ANDAR, `sz` ke saath. Har level pe naya, khaali.
>
> </details>
>
> <details><summary>Right Side View me kya badla (khol)</summary>
>
> ```
> Binary Tree Right Side View (LC-199)
>     (A)  if (i == sz - 1)
>              ans.push_back(curr->val);             (level ka AAKHRI)
> ```
>
> </details>
>
> **AAKHRI i KA JAAL (Right Side View, LC-199):** `i == sz` likha to?
>
> **Raasta:** copy pe likh: `3, 9, 20, null, null, 15, 7` ka ped.
>
> - Har level pe sz kitna?
> - Right view me kaun aaya?
> - 9, 20 wale level pe i ungli pe gin: 0, 1. `i == 2` kabhi aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - 1, 2, 2.
> - 3, 20, 7.
> - Kabhi nahi. Aakhri i `sz - 1` hota hai: `if (i == sz - 1)`
>
> </details>
>
> <details><summary>Zigzag me kya badla (khol)</summary>
>
> ```
> Binary Tree Zigzag Level Order Traversal (LC-103)  <- Level Order hi, shuru levelCounter = 0, bas (B) pe
>     (B)  if (levelCounter % 2 != 0)
>              reverse(begin(temp), end(temp));
>          levelCounter++;
>          ans.push_back(temp);                      (ulta karne ke BAAD)
> ```
>
> </details>
>
> **COUNTER KA JAAL (Zigzag, LC-103):** `levelCounter++` reverse ki jaanch se PEHLE likha to?
>
> wahi ped, sahi [[3], [20, 9], [15, 7]]
> ```
> counter pehle badhaya:
> level 0      counter 1      ulta        [3]
> level 1      counter 2      seedha      [9, 20]      (GALAT, sahi [20, 9])
> level 2      counter 3      ulta        [7, 15]      (GALAT, sahi [15, 7])
> ```
> Jo level seedha rehna tha wo ulta ho gaya. Isliye `levelCounter++` jaanch ke BAAD.
>
> <details><summary>Minimum Depth me kya badla (khol)</summary>
>
> ```
> Minimum Depth of Binary Tree (LC-111)              shuru depth = 0
>     (A)  if (!curr->left && !curr->right)
>              return depth + 1;                     (pehla LEAF = sabse paas)
>     (B)  depth++;                                  (for ke BAHAR, level poora hone pe)
> ```
>
> </details>
>
> **DEPTH KA JAAL (Minimum Depth, LC-111):** DFS se `1 + min(left, right)` kiya to? Aur BFS me `depth++` for ke ANDAR likha to?
> ```
> depth++ andar     1, 2, 3, 4, null, null, 5       4 aaya   (sahi 3)
>                   depth har node pe badh gaya
>
> DFS               2 -> 3 -> 4  (sab right me)     1 aaya   (sahi 3)
> ```
>
> **Raasta:** DFS wale me 2 pe ungli rakh. 2 ka left NULL hai, usne 0 diya.
>
> - Kya 2 leaf hai?
> - min me kaun jeeta?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Nahi, uske right me 3 hai.
> - NULL ka 0 jeet gaya: 1 + min(0, 1) = 1.
> - Isliye BFS: pehla asli leaf (dono bachche NULL) hi jawab.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal RIGHT SIDE VIEW (LC-199) me. Yahi code copy kar, temp hata do, bas:
> ```
> q.pop() ke baad     if (i == sz - 1) ans.push_back(curr->val);      level ka AAKHRI
> ```

**Milte-julte (mann ho to):** LC-107 Binary Tree Level Order Traversal II · LC-637 Average of Levels in Binary Tree



<br>

<p align="center">████████████████</p>

<br>

### ▸ BINARY TREE RIGHT SIDE VIEW (LC-199)

**SAWAAL**

Binary tree ke right side khade ho ke upar se neeche dekho.
Jo nodes dikhte hain wo lautao, matlab har level ka sabse right wala node.

**Example 1**
```
Input:  root = [1,2,3,null,5,null,4]
Output: [1,3,4]
Kyun:       1            level 0 : 1           -> 1
           / \
          2   3          level 1 : 2, 3        -> 3
           \   \
            5   4        level 2 : 5, 4        -> 4
```

**Example 2**
```
Input:  root = [1,null,3]
Output: [1,3]
Kyun:   level 0 me 1, level 1 me sirf 3. Dono dikhte hain.
```

**Example 3**
```
Input:  root = []
Output: []
Kyun:   khaali tree, kuch nahi dikhta.
```

**Example 4**
```
Input:  root = [1,2,3,4]
Output: [1,3,4]
Kyun:       1            level 0 : 1           -> 1
           / \
          2   3          level 1 : 2, 3        -> 3
         /
        4                level 2 : sirf 4      -> 4
        4 left taraf hai, par us level pe akela hai, to right se bhi wahi dikhta hai.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
  1       <- dikhta 1
 / \
2   3     <- dikhta 3
 \   \
  5   4   <- dikhta 4 (5 uske peeche chhup gaya)
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar LEVEL ORDER ka bhai.
- Level Order me har level ke saare node list me daale the. Yahan har level se kitne node chahiye, aur kaunsa?
- copy pe [1,2,3,4] bana: har level ki list likh, phir right khade hoke dekh, har list se kaun dikha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala LEVEL ORDER copy kar, temp hata do, bas ye badla
>
> ```diff
>   1
>  / \
> 2   3                                            jawab [1, 3, 4]
>  \   \
>   5   4
>
>         q.pop() ke baad:
>         if (i == sz - 1)                         level ka AAKHRI:  2, 3 me i = 1 pe 3
>             ans.push_back(curr->val);
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (uske RIGHT taraf khade hoke dekh)
>
> ```
>   1
>  / \
> 2   3
>  \   \
>   5   4
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [1, 3, 4]   (5, 4 ke peeche chhup gaya)
> ```
>
> **▸ CODE KI TARAH CHAL** (LEVEL ORDER wala BFS, level-level)
>
> ```
> level 0   1 node    i = 0 pe 1 nikla             -> akela, wahi dikhta
> level 1   2 node    i = 0 pe 2, i = 1 pe 3 nikla -> right se 3 dikhta. Aakhri kis i pe aaya?
> level 2   5 aur 4                                -> kaun dikha?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Level me kitne node hain, us ginti se i ki shart kaise likhoge (i 0 se gina)?
> 2. Left side view hota to shart kya hoti?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Level Order wala hi BFS,** har pop pe ek sawaal: ye is level ka aakhri hai?
> - **`if (i == sz - 1)`:** FIFO me left se right, aakhri = sabse right. 0-based, isliye `sz - 1`.
> - **left side view:** `i == 0`.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `i == sz` (0-based, `sz - 1` chahiye)
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
vector<int> rightSideView(TreeNode *root) { // right se har level ka SIRF right-most dikhta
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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal ZIGZAG (LC-103) me ye nahi, LEVEL ORDER ka code copy kar (temp ke saath), bas:
> ```
> ans me daalne se pehle     if (levelCounter % 2 != 0) reverse(begin(temp), end(temp));
> uske baad                  levelCounter++;
> ```

**Milte-julte (mann ho to):** LC-515 Find Largest Value in Each Tree Row · LC-513 Find Bottom Left Tree Value



<br>

<p align="center">████████████████</p>

<br>

### ▸ BINARY TREE ZIGZAG LEVEL ORDER TRAVERSAL (LC-103)

**SAWAAL**

Level order jaisa hi, par disha har level pe badalti hai.
level 0 left se right, level 1 right se left, level 2 phir left se right, aise hi.

**Example 1**
```
Input:  root = [3,9,20,null,null,15,7]
Output: [[3],[20,9],[15,7]]
Kyun:       3            level 0 : 3        left se right  -> [3]
           / \
          9   20         level 1 : 9, 20    right se left  -> [20,9]
             /  \
            15   7       level 2 : 15, 7    left se right  -> [15,7]
```

**Example 2**
```
Input:  root = [1]
Output: [[1]]
Kyun:   sirf level 0, usme 1.
```

**Example 3**
```
Input:  root = []
Output: []
Kyun:   khaali tree, koi level nahi.
```

**Example 4**
```
Input:  root = [1,2,3,4,5,6,7]
Output: [[1],[3,2],[4,5,6,7]]
Kyun:   level 0 : 1           -> [1]
        level 1 : 2, 3        right se left  -> [3,2]
        level 2 : 4, 5, 6, 7  phir left se right -> [4,5,6,7]
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
  3          level 0: 3            -> [3]
 / \
9   20       level 1: 9 20 ulta    -> [20,9]
   /  \
 15    7     level 2: 15 7 seedha  -> [15,7]
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar LEVEL ORDER ka bhai.
- Level Order me har level left se right likha tha. Yahan kaunse level pe order badalna hai?
- copy pe [1,2,3,4,5,6,7] bana: har level ki list likh, kaunsi list ulti karni padi?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala LEVEL ORDER copy kar, bas ye badla
>
> ```diff
>     3
>    / \
>   9   20                                         jawab [[3], [20, 9], [15, 7]]
>      /  \
>    15    7
>
> int levelCounter = 0;                            root wala level seedha
>
>     for ke BAAD, ans me daalne se pehle:
>     if (levelCounter % 2 != 0)                   level 1:  [9, 20]  ->  [20, 9]
>         reverse(begin(temp), end(temp));
>     levelCounter++;                              jaanch ke BAAD, warna root wala level ulta
>     ans.push_back(temp);
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> [[3], [20, 9], [15, 7]]
> ```
>
> **▸ CODE KI TARAH CHAL** (Level Order wala BFS, temp hamesha left se right hi banta)
>
> ```
> level 0   temp [3]        -> seedha rakha
> level 1   temp [9, 20]    -> jawab me [20, 9]: ulta kiya
> level 2   temp [15, 7]    -> seedha rakha
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Kaunse level ulte hue? Ek counter rakha to ulte ka faisla lete waqt wo kis level pe kitna hona chahiye?
> 2. Counter faisle se PEHLE badha diya to level 0 pe kya hota?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **Level Order wala hi BFS,** har level pe ek hi sawaal: ye level ulta karna hai?
> - **`if (levelCounter % 2 != 0) reverse(...)`** inner loop ke BAAD: odd level ulta.
> - **`levelCounter++` reverse check ke BAAD,** warna root level ulta.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `levelCounter++` reverse check se PEHLE
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

> [!NOTE]
> **YE TEMPLATE AUR KAHAN?** Agle sawaal MINIMUM DEPTH (LC-111) me ye nahi, LEVEL ORDER ka code copy kar, temp hata do, bas:
> ```
> q.pop() ke baad     if (!curr->left && !curr->right) return depth + 1;      pehla LEAF
> for ke BAHAR        depth++;
> ```

**Milte-julte (mann ho to):** LC-2415 Reverse Odd Levels of Binary Tree



<br>

<p align="center">████████████████</p>

<br>

### ▸ MINIMUM DEPTH OF BINARY TREE (LC-111)

**SAWAAL**

Binary tree ka root diya hai.
Root se sabse paas wale leaf tak raste me kitne node hain, wo lautao.
Leaf = jiske dono bachche null. Khaali tree pe 0.

**Example 1**
```
Input:  root = [3,9,20,null,null,15,7]
Output: 2
Kyun:       3
           / \
          9   20
             /  \
            15   7
        3 -> 9, aur 9 leaf hai = 2 node. 20 wali taraf leaf tak 3 node lagte. Isliye 2.
```

**Example 2**
```
Input:  root = [2,null,3,null,4,null,5,null,6]
Output: 5
Kyun:   2 -> 3 -> 4 -> 5 -> 6, sab right me, ek seedhi line.
        leaf sirf 6 hai. Root ka left khaali hai par khaali leaf nahi hota. Isliye 5.
```

**Example 3**
```
Input:  root = [1,2]
Output: 2
Kyun:   1 ka left bachcha 2 hai, to 1 leaf nahi. Leaf 2 tak: 1 -> 2 = 2 node.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
    3
   / \
  9   20       9 ke dono bachche null = leaf
     /  \
   15    7
sabse PAAS wala leaf maanga: 3 -> 9 = 2 node
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar LEVEL ORDER ka bhai.
- Level Order me saare level poore ghoome the. Yahan sabse paas wala leaf chahiye: poora ped ghoomna zaroori, ya kahin pehle ruk sakte?
- copy pe [1,2,3,4] bana: level-level chal, pehla leaf kis level pe mila?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = upar wala LEVEL ORDER copy kar, temp hata do, bas ye badla
>
> ```diff
>     3
>    / \
>   9   20                                         jawab 2   (3 -> 9)
>      /  \
>    15    7
>
> if (!root)
>     return 0;
> int depth = 0;                                   ab tak kitne level POORE hue
>
>         q.pop() ke baad:
>         if (!curr->left && !curr->right)         9 = pehla LEAF, wahi sabse paas
>             return depth + 1;                    1 + 1 = 2
>
>     depth++;                                     for ke BAHAR, level poora hone pe
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
>     3
>    / \
>   9   20
>      /  \
>    15    7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 2: 3 -> 9  (9 ke DONO bachche NULL = leaf)
> ```
>
> **▸ CODE KI TARAH CHAL** (Level Order wala BFS, level-level)
>
> ```
> level 1   3 nikla    leaf nahi (9, 20 hain)     -> 9, 20 peeche
> level 2   9 nikla    dono bachche NULL, leaf!   -> pehla leaf mila. Ab?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 9 pe pehla leaf mila: ab 20 aur uske neeche dekhne ki zaroorat hai?
> 2. Us waqt kitne level poore ho chuke the, aur ye kaunsa level? Jawab kya lautaoge?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **BFS me jo pehla leaf mile, wahi sabse paas:** `if (!curr->left && !curr->right) return depth + 1;` turant.
> - **`depth++` level poora hone pe** (for ke BAHAR). Ped 1 ke left 2, right 3; 2 ka left 4, 3 ka right 5: depth har pop pe badha ke chala to galat aata. Sahi 3.
> - **DFS trap (isliye BFS):** Max Depth jaisa bas min leke, seedhi line 2 -> 3 -> 4 (sab right) pe 2 ka left NULL 0 deta. 2 leaf nahi hai, phir bhi jawab galat.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> DFS `1 + min(leftD, rightD)` (NULL ko depth 0) · `depth++` for ke andar
>
> Leaf mila to `return curr->val` (leaf ki VALUE) lautayi, depth nahi (`return depth + 1`). Test bhi galat expected se "pass" dikh raha tha (26-Jul).
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

<p align="center" style="color:#ff7b72"><b>────────────  PARIVAAR KHATAM: BFS / LEVEL ORDER  ────────────</b></p>

<br>
<br>
<br>
<br>

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): KTH SMALLEST IN BST, inorder = sorted ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: BST ka inorder (left, root, right) apne aap sorted aata hai, usme se k-va number (index k - 1).** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ KTH SMALLEST ELEMENT IN A BST (LC-230)

**SAWAAL**

Ek BST aur ek number k diya hai.
Tree ki values me k-va sabse chhota number lautao (k 1 se gina jaata hai).

**Example 1**
```
Input:  root = [5,3,6,2,4,null,null,1], k = 3
Output: 3
Kyun:            5
                / \
               3   6
              / \
             2   4
            /
           1
        values chhote se bade: 1, 2, 3, 4, 5, 6. Teesra = 3.
```

**Example 2**
```
Input:  root = [3,1,4,null,2], k = 1
Output: 1
Kyun:   values chhote se bade: 1, 2, 3, 4. Pehla = 1.
```

**Example 3**
```
Input:  root = [5,3,6,2,4,null,null,1], k = 6
Output: 6
Kyun:   wahi tree: 1, 2, 3, 4, 5, 6. Chhatha = 6 (sabse bada).
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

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

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE** = sabse upar wala INORDER copy kar, bas aakhri line
>
> ```diff
>         5
>        / \
>       3   6                                      k = 3      jawab 3
>      / \
>     2   4
>    /
>   1
>
> vector<int> ans;
> inorder(root, ans);                              BST ka inorder = SORTED:  1 2 3 4 5 6
>
> return ans[k - 1];                               k 1 se, index 0 se:  ans[2] = 3
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH** (BST, k = 3)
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
> **▸ AANKH SE DEKH**
>
> ```
> chhote se bade: 1 2 3 4 5 6  ->  teesra = 3
> ```
>
> **▸ CODE KI TARAH CHAL** (INORDER: left, node, right; har val list me likhta ja)
>
> ```
> 5 -> 3 -> 2 -> 1   left-left chalta gaya, 1 ka left NULL  -> 1 likha: [1]
> 2                  left poora hua                         -> 2 likha: [1, 2]
> 3, phir 4, 5, 6                                           -> [1, 2, 3, 4, 5, 6]
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. List kis order me bani? BST pe inorder apne aap kaunsa order deta hai?
> 2. k 1 se gina, list 0 se: teesra number list ke kis index pe baitha hai?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **BST pe inorder = SORTED** (chhote se bade).
> - **`return ans[k - 1];`:** k 1-based, vector 0-based.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> `ans[k]` (k 1-based)
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Kth Smallest Element in a BST (LC-230)
> inorder(root, res):
>     if (!root)
>         return;
>     inorder(root->left, res);
>     res.push_back(root->val);                      (BEECH me = sorted)
>     inorder(root->right, res);
>
> kthSmallest:
>     vector<int> ans;
>     inorder(root, ans);
>     return ans[k - 1];                             (k 1 se, index 0 se)
> ```
>
> </details>
>
> **INDEX KA JAAL (Kth Smallest, LC-230):** `ans[k]` likha to?
>
> test case: `5, 3, 6, 2, 4, null, null, 1`,  k = 3   (sahi 3)
> ```
> ans   = [1, 2, 3, 4, 5, 6]
> ans[k] = ans[3] = 4   (GALAT)
> ```
>
> - k kahan se gina jaata hai, aur index kahan se?
> - `ans[k - 1]` kitna aaya?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - k 1 se, index 0 se.
> - ans[2] = 3, sahi.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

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

</details>

**Milte-julte (mann ho to):** LC-530 Minimum Absolute Difference in BST · LC-783 Minimum Distance Between BST Nodes



<br>
<br>
<br>
<br>

#### ── AKELA SAWAAL (koi parivaar nahi): VALIDATE BST, min / max ki range neeche bhejo ──

> [!CAUTION]
> **Arpan bhai, ye bhi AKELA hai, iski apni trick: har node ko ek range (mini, maxi) milti, left me jaate maxi = root, right me jaate mini = root.** Yaad aa gaya to badhiya; nahi to neeche apna code dekh le, ya copy pe dry run kar, pata lag jaayega.
>
> **Pehle sawaal padh.** Template sawaal ke neeche hai.

### ▸ VALIDATE BINARY SEARCH TREE (LC-98)

**SAWAAL**

Binary tree diya hai. Kya ye sahi BST hai?
Har node pe uske poore left subtree ki saari values usse chhoti aur poore right subtree ki saari values usse badi honi chahiye.
Barabar nahi chalega.

**Example 1**
```
Input:  root = [5,4,6,null,null,3,7]
Output: false
Kyun:         5
             / \
            4   6
               / \
              3   7
        3, 6 ke left me hai (3 < 6, wahan theek).
        par 6 to 5 ke right me hai, to uske neeche sab 5 se bade hone chahiye. 3 < 5, galat.
```

**Example 2**
```
Input:  root = [2,1,3]
Output: true
Kyun:   2 ke left 1 (chhota), right 3 (bada). Sahi BST.
```

**Example 3**
```
Input:  root = [5,1,4,null,null,3,6]
Output: false
Kyun:   4, 5 ke right me hai par 4 < 5. Right me sab 5 se bade chahiye, galat.
```

**Example 4**
```
Input:  root = [2,2,2]
Output: false
Kyun:   left me 2 aur right me 2, dono root 2 ke barabar. Barabar nahi chalega.
```

<details><summary>TASVEER (e.g.) (dry run ke baad khol)</summary>

```
     5
    / \
   4   6
      / \
     3   7
3 < 6 theek, par 3 bhi 5 ke RIGHT hisse me hai -> 5 se bada chahiye tha -> false
```

</details>

**JOD ↑**

<details open><summary>Jod dekh</summary>

upar KTH SMALLEST ka bhai.
- Kth Smallest me BST ka inorder sorted mila tha. Yahan ped BST hai ya nahi, ye kaise pakka karoge, sirf parent-bachche dekh ke kaafi?
- copy pe [5,4,6,null,null,3,7] bana: inorder line likh, kya wo sorted hai? 3 kis node ke hisaab se galat baitha?

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY + TEMPLATE**
>
> ```diff
>      5
>     / \
>    4   6                                         jawab false   (3 poore 5 ke right me hai)
>       / \
>      3   7
>
> solve(root, LLONG_MIN, LLONG_MAX);               INT_MAX se: akela [2147483647] pe galat false
>
> if (root == NULL)
>     return true;
>
> -if (root->val <= mini && root->val >= maxi)     FISLA: 3 ki range (5, 6), 3 >= 6 nahi, 3 nikal jaata (11-Oct)
> if (root->val <= mini || root->val >= maxi)      ek bhi tooti = galat:  3 <= 5
>     return false;
>
> bool left = solve(root->left, mini, root->val);              left jaate:   maxi = root
> bool right = solve(root->right, root->val, maxi);            right jaate:  mini = root
>
> return left && right;
> ```
>
> <details><summary>Copy pe dry run, kadam-kadam (khol)</summary>
>
> **▸ COPY PE LIKH**
>
> ```
>      5
>     / \
>    4   6
>       / \
>      3   7
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> false: 3 poore 5 ke right hisse me baitha hai
> ```
>
> **▸ CODE KI TARAH CHAL** (upar se neeche, node by node)
>
> ```
> 5      upar koi nahi                 -> koi seema nahi
> 4, 6   5 ke left 4 < 5, right 6 > 5  -> theek
> 3      6 ke left: 3 < 6              -> parent ke hisaab se theek. Par 5 ke hisaab se?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. 3 poore 5 ke RIGHT hisse me hai: 5 ke hisaab se 3 ko kya hona chahiye tha? 3 tak upar se kaunsi do seema pahunchni chahiye thi?
> 2. Left jaate waqt kaunsi seema badli, right jaate kaunsi?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **har node pe ek hi sawaal:** meri value upar se aayi seemaon (mini, maxi) ke beech hai?
> - **LEFT jao -> `maxi = root->val`, RIGHT jao -> `mini = root->val`.** `return left && right`.
> - **barabar bhi galat:** `root->val <= mini || root->val >= maxi` ([2, 2, 2] -> false).
> - **shuru `LLONG_MIN, LLONG_MAX`:** INT_MAX se shuru kiya to akela [2147483647] pe galat false.
>
> </details>
>
> </details>
>
> <details><summary>Yahan kya ulta ho sakta? (khol)</summary>
>
> sirf turant child se compare · `< mini || > maxi` (barabar bhi galat) · `solve(root, INT_MIN, INT_MAX)` ([2147483647] pe)
>
> Bahar-ki-window wali shart me `&&` / `||` me phisla (`[5,4,6,N,N,3,7]` pe: 3 right subtree me hai, par 5 se chhota -> false).
>
> </details>

> [!CAUTION]
> <details><summary><b>JAAL AUR KHAAS LINES</b> (template ke baad khol)</summary>
>
> <details><summary>Khaas lines (khol)</summary>
>
> ```
> Validate Binary Search Tree (LC-98)
> shuru:  solve(root, LLONG_MIN, LLONG_MAX);         (INT_MAX se shuru kiya to akela [2147483647] pe galat false)
>
> solve(root, long long mini, long long maxi):
>     if (root == NULL)
>         return true;
>     if (root->val <= mini || root->val >= maxi)    (ek bhi tooti = galat, barabar bhi galat)
>         return false;
>     bool left = solve(root->left, mini, root->val);    (left me jaate: maxi = root)
>     bool right = solve(root->right, root->val, maxi);  (right me jaate: mini = root)
>     return left && right;
> ```
>
> </details>
>
> **RANGE KA JAAL (Validate BST, LC-98):** sirf turant wale bachche se milaya, upar ki range nahi dekhi, to?
>
> **Raasta:** copy pe likh: `5, 4, 6, null, null, 3, 7` (sahi false). 6 ke saamne 3 theek lagta (3 < 6). Ab 5 se right, phir 6 se left chal.
>
> - 3 ko kya range mili?
> - 3 us range me hai?
>
> <details><summary>Atak gaya? Khol</summary>
>
> ```
> 5 se right gaye      mini = 5
> 6 se left gaye       maxi = 6
> 3 ki range           (5, 6)
> ```
>
> - Nahi, 3 bahar hai. Isliye upar ki range saath le jaao.
>
> </details>
>
> **`&&` KA JAAL (Validate BST, LC-98):** `||` ki jagah `&&` likha to?
>
> test case wahi: 3 ki range (5, 6). Dono shart jaanch.
>
> - `3 <= 5` sach hai?
> - `3 >= 6` sach hai?
> - `&&` likha to 3 pakda jaata?
>
> <details><summary>Atak gaya? Khol</summary>
>
> - Sach, ye tooti.
> - Nahi.
> - Nahi, 3 nikal jaata, galat true. Ek bhi tooti to galat, isliye `||`.
>
> </details>
>
> </details>

<details><summary><b>CODE</b> (poora)</summary>

```cpp
bool solve(TreeNode *root, long long mini, long long maxi) {
    if (root == NULL)
        return true;                        // khaali subtree valid
    if (root->val <= mini || root->val >= maxi)   // ★ || (&& nahi): ek bhi seema tooti = galat
        return false;                       // <= aur >= : barabar bhi galat (BST me duplicate nahi)
                                            // ★ [5,4,6,N,N,3,7] me 3 ki seema (5, 6): 3 <= 5 haan, 3 >= 6 nahi.
                                            //   && hota to 3 pass ho jaata = galat true, sahi false
    bool left = solve(root->left, mini, root->val);    // ★ LEFT jao -> maxi = val (chhota hona)
    bool right = solve(root->right, root->val, maxi);  // RIGHT jao -> mini = val (bada hona)
    return left && right;                   // && : dono subtree valid tabhi valid
}

bool isValidBST(TreeNode *root) {
    return solve(root, LLONG_MIN, LLONG_MAX);   // ★ long long: INT_MIN / INT_MAX se shuru kiya to node
}                                           //   khud INT_MAX ho ([2147483647]) -> strict = galat false
// alt: inorder strictly increasing? -> BST (kth smallest ka near-transfer)
```

</details>

**Milte-julte (mann ho to):** LC-99 Recover Binary Search Tree
