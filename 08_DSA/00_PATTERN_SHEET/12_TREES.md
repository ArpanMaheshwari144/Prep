# PATTERN 12: TREES

Har sawaal recursion hai: NULL pe ruko, left aur right se jawab mangao, apna jawab bana ke upar bhejo.
Har sawaal me do hi baat dekho: **node upar kya LAUTATA hai**, aur **jawab kahan rakha hai**.

## Sawaal dekh ke pehchaan

| Sawaal me ye dikha | Ye lagao | Sawaal |
|---|---|---|
| sabse gehra / height | neeche se height lao: `1 + max(left, right)` | Max Depth |
| har node pe left aur right ki height ka farak | height lao, toota to `-1` lautao | Balanced |
| do node ke beech sabse lamba raasta / sabse bada jod | height (ya jod) lautao, jawab alag `&` variable me | Diameter, Max Path Sum |
| do ped / do hisse ek jaise? | jodi-jodi milao, `&&` | Same Tree, Symmetric, Subtree |
| left aur right badal do | neeche jao, phir pointer swap | Invert |
| root se LEAF tak jod = target | target ghata ke NEECHE bhejo, leaf pe jaancho, `\|\|` | Path Sum |
| p aur q dono jiske neeche, sabse neeche wala | mila to upar bhejo, dono taraf se mila = wahi | LCA |
| level-level / right se kya dikhta / sabse paas leaf | recursion nahi, queue + `sz` | Level Order, Right View, Zigzag, Min Depth |
| BST + k-va chhota | inorder = sorted | Kth Smallest |
| BST hai ya nahi | range (mini, maxi) NEECHE bhejo | Validate BST |
| preorder + inorder se ped banao | pre ka agla = root, inorder me uska index = pivot | Build Tree |

Tree NAHI: node me `neighbors` list ho ya cycle ban sakti ho. Wo Graph hai, wahan `vis` chahiye.

---

# PARIVAAR 1: neeche se height lao (1 se 4)

## 1. MAXIMUM DEPTH OF BINARY TREE ([LC-104](https://leetcode.com/problems/maximum-depth-of-binary-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **LAUTANA:** root se sabse DOOR wale leaf tak kitne NODE (khaali ped pe 0)

```
Input:      3
           / \
          9   20
             /  \
            15   7
Output: 3        (3 -> 20 -> 15)
```

**Pehchaan:** "sabse gehra" = har node apni height upar bheje.
**Node lautata:** apni height. **Jawab:** root ka lautaya number hi jawab hai.

**TEMPLATE** (yahi aage Balanced, Diameter, Max Path Sum me copy hoga)

```
int maxDepth(TreeNode *root)
    if (!root) return 0;                     NULL ki height 0. Tabhi leaf = 1 + max(0, 0) = 1 banta
    int left = maxDepth(root->left);         root->left = asli bachcha.  left = uska LAUTAYA jawab
    int right = maxDepth(root->right);
    return 1 + max(left, right);             1 = main khud. Jo taraf gehri, wahi meri height
```

```
9 -> 1     15 -> 1     7 -> 1     20 -> 1 + max(1, 1) = 2     3 -> 1 + max(1, 2) = 3
```

[CODE](../12_TREES/01_max_depth.cpp)

---

## 2. BALANCED BINARY TREE ([LC-110](https://leetcode.com/problems/balanced-binary-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** HAR node pe left aur right subtree ki height ka farak 1 ya kam · **LAUTANA:** haan / na

```
Input:        1
             / \
            2   2
           /     \
          3       3
         /         \
        4           4
Output: false        (left wale 2 pe: left height 2, right height 0)
```

**Pehchaan:** height ka farak = Max Depth hi. Bas "toota" ki khabar bhi upar jaani hai.
**Node lautata:** apni height, ya `-1` (neeche kahin toota hai). **Jawab:** root ne `-1` nahi lautaya = balanced.

**Upar MAX DEPTH copy kar, bas `-1` = "toota hua":**

```
int left = maxDepth(root->left);
if (left == -1) return -1;                   left me toota mila: turant upar, aage hisaab nahi
int right = maxDepth(root->right);
if (right == -1) return -1;
if (abs(left - right) > 1) return -1;        IS node pe toota. Ye jaanch HAR node pe hoti, sirf root pe nahi
int result = 1 + max(left, right);
return result;

isBalanced:
return maxDepth(root) != -1 ? true : false;
```

**`-1` kyun, asli height kyun nahi**

```
left wala 2 :   left = 2,  right = 0,  farak 2        yahin toota

asli height 3 upar bhejta   :  root pe left 3, right 3, farak 0.         true aata, GALAT
-1 bheja                    :  root ko left == -1 mila, usne bhi -1.     false, SAHI
"== -1" wali dono line na ho:  root pe left -1, right -1, farak 0,
                               1 + max(-1, -1) = 0 lautata, 0 != -1.     true aata, GALAT
```

Asli height kabhi -1 nahi hoti, isliye -1 ko khabar bana sakte hain.

[CODE](../12_TREES/12_balanced_tree.cpp)

---

## 3. DIAMETER OF BINARY TREE ([LC-543](https://leetcode.com/problems/diameter-of-binary-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** raasta kinhi bhi do node ke beech, root se guzre zaroori nahi · **LAUTANA:** sabse lamba raasta, kitne EDGE

```
Input:        1
             /
            2
           / \
          3   4
         /     \
        5       6
Output: 4        (5 - 3 - 2 - 4 - 6, ye root 1 se guzarta hi nahi)
```

**Pehchaan:** sabse lamba raasta kisi ek node pe MUDTA hai: us node ki left height + right height.
Seedha "raasta" upar nahi bhej sakte: parent ko meri ek hi taraf chahiye, dono nahi.
**Node lautata:** HEIGHT (Max Depth wali). **Jawab:** alag `maxDia` me, `&` se.

**Upar MAX DEPTH copy kar (naam `height`), bas ek `&` variable aur ek line:**

```
int height(TreeNode *root, int &maxDia)      & : saari calls ka EK hi maxDia
    int left = height(root->left, maxDia);
    int right = height(root->right, maxDia);
    maxDia = max(maxDia, left + right);      is node pe mudne wala raasta. + 1 nahi: edge gin rahe, node nahi
    return 1 + max(left, right);             upar ab bhi HEIGHT hi

diameterOfBinaryTree:
int maxDia = 0;
height(root, maxDia);
return maxDia;                               jawab maxDia. height() ka lautaya number jawab NAHI
```

**`max` kyun, seedha `maxDia = left + right` kyun nahi**

```
node      left   right   left + right   upar bheja
5, 6       0      0          0              1
3          1      0          1              2
4          0      1          1              2
2          2      2          4              3        sabse lamba yahin bana
1          3      0          3              4        seedha likhte to 4 mit ke 3 ho jaata
```

`+ 1` kyun nahi: `2 - 1 - 3` me left 1 + right 1 = 2 edge. 3 node hain, par edge 2.

[CODE](../12_TREES/03_diameter.cpp)

---

## 4. BINARY TREE MAXIMUM PATH SUM ([LC-124](https://leetcode.com/problems/binary-tree-maximum-path-sum/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped (value minus bhi) · **SHART:** koi bhi juda hua raasta, kam se kam ek node · **LAUTANA:** raaste ke nodes ka sabse bada JOD

```
Input:     -10
           /  \
          9    20
              /  \
             15   7
Output: 42        (15 + 20 + 7.  -10 jodne se jod ghatta, isliye chhoda)
```

**Pehchaan:** Diameter hi hai: raasta kisi node pe mudta hai. Bas edge ki jagah VALUE jodni hai.
**Node lautata:** node + EK daal ka jod. **Jawab:** alag `maxSum` me, node + DONO daal.

**Upar DIAMETER copy kar, height ki jagah jod** (function ka naam `maxDepth` hi hai, par ab ye height nahi, jod lautata)**:**

```diff
  int maxSum = INT_MIN;                                    Diameter me 0 tha. Yahan akela [-3] ho to jawab -3
  int left = max(0, maxDepth(root->left, maxSum));         minus wali daal mat lo: [2, -1] pe 2, warna 1
  int right = max(0, maxDepth(root->right, maxSum));
  maxSum = max(maxSum, root->val + left + right);          jawab me: node + DONO daal
- return root->val + max(left, right);                     upar: node + EK daal
```

**Ye laal kyun:** jawab me dono daal jodi, to haath upar bhi `left + right` likh deta hai. Upar ek hi daal jaati hai.

```
15 -> 15        7 -> 7        9 -> 9
20  :  maxSum = 20 + 15 + 7 = 42          upar 20 + max(15, 7) = 35
-10 :  maxSum = max(42, -10 + 9 + 35) = 42        upar -10 + 35 = 25

20 upar 42 bhejta to -10 pe 9 + -10 + 42 = 41 banta. Wo raasta 9, -10, 20, 15, 7 hota,
jo 20 pe do taraf phat-ta hai. Raasta ek lakeer hai, to upar sirf ek daal ja sakti.
```

**Chaaron ek nazar me**

| | Max Depth | Balanced | Diameter | Max Path Sum |
|---|---|---|---|---|
| node lautata | height | height, ya `-1` | height | node + ek daal |
| jawab kahan | wahi return | return `!= -1` | `maxDia` (`&`) | `maxSum` (`&`) |
| jawab wali line | - | `abs(left - right) > 1` | `left + right` | `root->val + left + right` |
| shuru | - | - | `0` | `INT_MIN` |

[CODE](../12_TREES/16_max_path_sum.cpp)

---

# PARIVAAR 2: do ped jodi-jodi milao (5 se 7)

## 5. SAME TREE ([LC-100](https://leetcode.com/problems/same-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** do ped p, q · **SHART:** dhaancha aur har node ki value, dono bilkul same · **LAUTANA:** haan / na

```
Input:  p:   1        q:   1
            /               \
           2                 2
Output: false        (value same, par 2 ek me left, doosre me right)
```

**Pehchaan:** do ped ek saath chalao, har baar ek JODI: p ka node aur q me usi jagah wala.
**Node lautata:** ye jodi aur iske neeche sab same hai ya nahi (bool). **Jawab:** wahi return.

**TEMPLATE** (yahi aage Symmetric aur Subtree me copy hoga)

```
bool isSameTree(TreeNode *p, TreeNode *q)
    if (p == NULL && q == NULL) return true;         dono khatam = same
    if (p == NULL && q != NULL) return false;        NULL wali teeno jaanch PEHLE,
    if (p != NULL && q == NULL) return false;        warna neeche NULL ka val padh ke crash
    if (p->val != q->val) return false;
    else if (p->val == q->val)
        return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
                                                     && : DONO taraf match chahiye
    return false;
```

```
jodi (1, 1)      :  dono hain, 1 == 1, neeche jao
jodi (2, NULL)   :  p ka left 2, q ka left NULL.  Teesri line pe false, val tak pahunche hi nahi
```

[CODE](../12_TREES/04_same_tree.cpp)

---

## 6. SYMMETRIC TREE ([LC-101](https://leetcode.com/problems/symmetric-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** EK ped · **SHART:** beech se aaine jaisa, left hissa right hisse ka ulta roop · **LAUTANA:** haan / na

```
Input:         1
             /   \
            2     2
           / \   / \
          3   4 4   3
Output: true
```

**Pehchaan:** Same Tree hi hai, bas ped ek hai aur uske do hisse aapas me milane hain, TEDHA.

**Upar SAME TREE copy kar, bas:**

```diff
  isSymmetric:
  if (!root) return true;
  return isSameTree(root->left, root->right);          pehli jodi = root ke do bachche, root khud nahi

  isSameTree ki aakhri line:
- return isSameTree(p->left, q->right) && isSameTree(p->right, q->left);
```

**Ye laal kyun:** Same Tree copy karne pe ye line `(p->left, q->left)` hi reh jaati hai. Yahan TEDHA milana hai.

```
Same Tree   :  left  se left,   right se right
Symmetric   :  left  se RIGHT,  right se LEFT          aaine me left ka left, right ke right ke saamne hota

tedha  :  bahar se bahar (3, 3),  andar se andar (4, 4)        true, sahi
seedha :  left 2 ka left 3  vs  right 2 ka left 4              false, galat
```

[CODE](../12_TREES/05_symmetric_tree.cpp)

---

## 7. SUBTREE OF ANOTHER TREE ([LC-572](https://leetcode.com/problems/subtree-of-another-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** do ped, root aur subRoot · **SHART:** root ke kisi node se neeche ka POORA ped = subRoot · **LAUTANA:** aisa node hai? haan / na

```
Input:  root:     3          subRoot:   4
                 / \                   / \
                4   5                 1   2
               / \
              1   2
Output: true
```

**Pehchaan:** "poora ped same" = Same Tree. Bas wo milaan root ke HAR node se shuru karke dekhna hai.
**Node lautata:** mere yahan se, ya mere neeche kahin, mila ya nahi. Koi ek jagah kaafi, isliye `||`.

**TEMPLATE** (`isIdentical` ki soch SAME TREE wali, use har root pe chalao)

```
bool isIdentical(TreeNode *root, TreeNode *subRoot)
    if (root == NULL && subRoot == NULL) return true;        dono khatam = same
    if (root == NULL || subRoot == NULL) return false;       sirf EK khatam
    if (root->val == subRoot->val)
        return isIdentical(root->left, subRoot->left) && isIdentical(root->right, subRoot->right);
    return false;                                            val alag

bool isSubtree(TreeNode *root, TreeNode *subRoot)
    if (subRoot == NULL) return true;
    if (root == NULL) return false;                  root khatam, nahi mila. Ye na ho to root->left pe crash
    if (isIdentical(root, subRoot)) return true;     3 pe nahi mila, 4 pe poora mila
    return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
                                                     sirf ROOT neeche jaata. subRoot poora wahi rehta
```

subRoot ka bhi left / right karte to wo 4 ki jagah 1 aur 2 ban jaata, poora subRoot kabhi milta hi nahi.
subRoot ke left / right sirf `isIdentical` ke andar chalte hain, jab milaan shuru ho chuka ho.

**Teeno ek nazar me**

| | Same Tree | Symmetric | Subtree |
|---|---|---|---|
| pehli jodi | (p, q) | (root->left, root->right) | har root node ke saath subRoot |
| neeche kaise | left-left, right-right | left-right, right-left | Same Tree jaisa |
| jodne wala | `&&` | `&&` | bahar `\|\|`, andar `&&` |

[CODE](../12_TREES/18_subtree_of_another_tree.cpp)

---

# AKELE (8 se 10)

## 8. INVERT BINARY TREE ([LC-226](https://leetcode.com/problems/invert-binary-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** HAR node ke left aur right bachche aapas me badlo · **LAUTANA:** badle hue ped ka root

```
Input:       4                Output:      4
            / \                           / \
           2   7                         7   2
          / \                               / \
         1   3                             3   1
```

**Pehchaan:** har node pe ek hi kaam: apne do bachche badlo.
**Node lautata:** apna hi pointer (root). **Jawab:** ped wahin badal gaya, upar wala root lautao.

**TEMPLATE**

```
TreeNode *invertTree(TreeNode *root)
    if (!root) return nullptr;
    invertTree(root->left);
    invertTree(root->right);
    swap(root->left, root->right);           POINTER badlo, value nahi: poori daal saath chalti hai
    return root;
```

Value badalte to 4 pe sirf 2 aur 7 ke number badalte, 1 aur 3 purani jagah latke rehte.
Aur leaf pe NULL bachche ki value padhne se crash.

[CODE](../12_TREES/02_invert_tree.cpp)

---

## 9. PATH SUM ([LC-112](https://leetcode.com/problems/path-sum/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped + targetSum · **SHART:** raasta root se LEAF tak, nodes ka jod theek targetSum · **LAUTANA:** aisa raasta hai? haan / na

```
Input:       5              targetSum = 20
            / \
           4   8
          /   / \
        11   13  4
Output: true        (5 + 4 + 11, aur 11 leaf hai)
```

**Pehchaan:** "root se leaf tak" = value NEECHE le jao (parameter me), neeche se upar nahi.
**Node lautata:** mere neeche koi raasta bana ya nahi (bool). **Jawab:** wahi return, `||` se.

**TEMPLATE**

```
bool hasPathSum(TreeNode *root, int targetSum)
    if (!root) return false;
    if (!root->left && !root->right)                 LEAF = asli dono bachche NULL
        return root->val == targetSum;               11 pe: bacha 11, val 11, true
    return hasPathSum(root->left, targetSum - root->val) || hasPathSum(root->right, targetSum - root->val);
                                                     ghata ke neeche: 20, 15, 11.   || : koi ek raasta kaafi
```

**Leaf ki jaanch `root->left` se kyun, NULL pe pahunch ke kyun nahi**

```
    1          targetSum = 1
   /
  2

1 leaf nahi hai (uska left 2 hai). Sahi jawab false.
"NULL pe pahunche aur bacha 0 = true" likhte to 1 ke khaali RIGHT pe: 1 - 1 = 0, true. GALAT.
```

[CODE](../12_TREES/08_path_sum.cpp)

---

## 10. LOWEST COMMON ANCESTOR ([LC-236](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped + do node p, q · **SHART:** p aur q dono uske neeche aayein, wo khud bhi p ya q ho sakta · **LAUTANA:** aisa sabse NEECHE wala node

```
Input:        3             p = 5, q = 4
            /   \
           5     1
          / \   / \
         6   2 0   8
            / \
           7   4
Output: 5        (4 to 5 ke neeche hi hai, aur 5 khud p)
```

**Pehchaan:** har node neeche dhoondhta hai, jo mila wo upar bhejta hai.
**Node lautata:** p ya q mila to wahi node, dono taraf se mila to khud, kuch nahi to NULL. **Jawab:** root ka return.

**TEMPLATE**

```
TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q)
    if (!root) return NULL;
    if (root == p || root == q) return root;         mil gaya: khud ko upar bhejo, neeche jao hi mat

    TreeNode *left = lowestCommonAncestor(root->left, p, q);
    TreeNode *right = lowestCommonAncestor(root->right, p, q);

    if (left == NULL) return right;                  left khaali. Right me mila ho ya wo bhi NULL, wahi upar
    else if (right == NULL) return left;
    return root;                                     DONO taraf se mila = yahin se alag hue = LCA
```

**5 ne 4 ko dekha hi nahi, phir bhi sahi kaise**

```
p = 5, q = 4 :   5 khud p, upar 5 bheja.   1 ki taraf kuch nahi, NULL.
                 3 pe left = 5, right = NULL, 5 upar.     4 kahin bhi ho, 5 ke neeche hi hoga

p = 5, q = 1 :   3 pe left = 5, right = 1, dono mile.     return root = 3
```

`if (left == NULL) return right;` do kaam karti hai: right me mila to wo upar, dono khaali to NULL upar.
Isliye 0 aur 8 jaise node, jinke neeche kuch nahi mila, galti se jawab nahi bante.

[CODE](../12_TREES/07_lca.cpp)

---

# PARIVAAR 3: level-level, queue (11 se 14)

## 11. BINARY TREE LEVEL ORDER TRAVERSAL ([LC-102](https://leetcode.com/problems/binary-tree-level-order-traversal/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** har level ki alag list, left se right · **LAUTANA:** saare level ki LIST

```
Input:      3
           / \
          9   20
             /  \
            15   7
Output: [[3], [9, 20], [15, 7]]
```

**Pehchaan:** "level-level" = recursion nahi, queue. Yahan node kuch lautata nahi: jawab `ans` me bharta jaata.

**TEMPLATE** (yahi aage Right View, Zigzag, Min Depth me copy hoga)

```
if (!root) return ans;                       warna NULL queue me jaata, phir curr->val pe crash
q.push(root);

while (!q.empty())
    int sz = q.size();                       for se PEHLE pakdo: 1, 2, 2.  Andar push se size badalta
    vector<int> temp;                        while ke ANDAR: har level ki nayi list
    for (int i = 0; i < sz; i++)             sirf IS level ke sz node
        TreeNode *curr = q.front();
        q.pop();
        temp.push_back(curr->val);
        if (curr->left != NULL) q.push(curr->left);          bachche peeche lage, wo AGLE level ke hain
        if (curr->right != NULL) q.push(curr->right);
    ans.push_back(temp);                     for ke BAHAR: level poora hone pe

return ans;
```

**`sz` pehle kyun pakda**

```
queue [3]        sz = 1     3 nikla, 9 aur 20 daale        temp [3]
queue [9, 20]    sz = 2     9, 20 nikle, 15 aur 7 daale    temp [9, 20]
queue [15, 7]    sz = 2     15, 7 nikle                    temp [15, 7]

"i < q.size()" likhte to size beech me badalta rehta, level mil jaate:  [3, 9] [20, 15] [7]
```

[CODE](../12_TREES/09_level_order.cpp)

---

## 12. BINARY TREE RIGHT SIDE VIEW ([LC-199](https://leetcode.com/problems/binary-tree-right-side-view/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** right taraf khade hoke jo node dikhein, upar se neeche · **LAUTANA:** un node ki ek LIST

```
Input:      1
           / \
          2   3
           \   \
            5   4
Output: [1, 3, 4]        (5, 4 ke peeche chhup gaya)
```

**Pehchaan:** right se dikhta = har level ka AAKHRI node.

**Upar LEVEL ORDER copy kar, `temp` hata do, bas:**

```
q.pop();
if (i == sz - 1)                             level ka aakhri. i 0 se chalta, isliye sz - 1
    ans.push_back(curr->val);                queue left se right nikaalti, to aakhri = sabse right
```

Left side view hota to `i == 0`.

[CODE](../12_TREES/10_right_side_view.cpp)

---

## 13. BINARY TREE ZIGZAG LEVEL ORDER TRAVERSAL ([LC-103](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** har level ki alag list, disha badalti: level 0 left se right, level 1 right se left, phir wapas · **LAUTANA:** saare level ki LIST

```
Input:      3
           / \
          9   20
             /  \
            15   7
Output: [[3], [20, 9], [15, 7]]
```

**Pehchaan:** Level Order hi, bas har doosri list ulti.

**Upar LEVEL ORDER copy kar, bas:**

```
int levelCounter = 0;                        while se pehle. 0 = root wala level, wo seedha

for ke BAAD, ans me daalne se pehle:
if (levelCounter % 2 != 0)                   level 1, 3, 5 ...
    reverse(begin(temp), end(temp));         temp hamesha left se right bana, yahan ulta:  [9, 20] -> [20, 9]
levelCounter++;                              jaanch ke BAAD. Pehle badhaya to root wala level hi ulta ho jaata
ans.push_back(temp);
```

[CODE](../12_TREES/11_zigzag_level_order.cpp)

---

## 14. MINIMUM DEPTH OF BINARY TREE ([LC-111](https://leetcode.com/problems/minimum-depth-of-binary-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** leaf = jiske dono bachche NULL · **LAUTANA:** root se sabse PAAS wale leaf tak kitne NODE (khaali ped pe 0)

```
Input:      3
           / \
          9   20
             /  \
            15   7
Output: 2        (3 -> 9)
```

**Pehchaan:** "sabse paas" = level-level chalo, jo PEHLA leaf mila wahi sabse paas. Poora ped ghoomna nahi.
Max Depth jaisa `1 + min(left, right)` kyun nahi: neeche dekho.

**Upar LEVEL ORDER copy kar, `temp` hata do, bas:**

```
if (!root) return 0;
int depth = 0;                               ab tak kitne level POORE hue

q.pop();
if (!curr->left && !curr->right)             pehla leaf. 9 pe: depth 1 (sirf 3 wala level poora)
    return depth + 1;                        + 1 = ye level jisme abhi khade hain

depth++;                                     for ke BAHAR: level poora hone pe, har pop pe nahi

return -1;                                   return ans ki jagah. Yahan tak aate hi nahi, leaf pehle mil jaata
```

**`1 + min(left, right)` kyun nahi**

```
2
 \
  3          sahi jawab 3 (leaf sirf 4 hai)
   \
    4

2 pe: left NULL = 0, right = 1 (3 pe bhi yahi galti hui).   1 + min(0, 1) = 1.   GALAT: 2 leaf nahi hai, khaali taraf koi raasta nahi
```

**Chaaron ek nazar me**

| | Level Order | Right View | Zigzag | Min Depth |
|---|---|---|---|---|
| `temp` | hai | nahi | hai | nahi |
| pop ke baad | `temp` me daalo | `i == sz - 1` to `ans` me | `temp` me daalo | leaf to `return depth + 1` |
| for ke baad | `ans` me `temp` | - | odd level pe reverse, phir `ans` | `depth++` |

[CODE](../12_TREES/15_minimum_depth.cpp)

---

# PARIVAAR 4: traversal aur BST (15 se 18)

## 15. 3 DFS TRAVERSALS ([LC-144](https://leetcode.com/problems/binary-tree-preorder-traversal/) / [94](https://leetcode.com/problems/binary-tree-inorder-traversal/) / [145](https://leetcode.com/problems/binary-tree-postorder-traversal/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** pre = node, left, right / in = left, node, right / post = left, right, node · **LAUTANA:** us order me values ki LIST

```
Input:        1
             / \
            2   3
           / \
          4   5
Output: pre 1 2 4 5 3     in 4 2 5 1 3     post 4 5 2 3 1
```

**Pehchaan:** teeno ek hi recursion hain. Sirf `push_back` ki JAGAH badalti hai.
Node kuch lautata nahi (void): jawab `res` me bharta jaata, isliye `res` `&` se.

**TEMPLATE** (inorder. Yahi aage Kth Smallest me copy hoga)

```
void inorder(TreeNode *root, vector<int> &res)
    if (!root) return;
                                             PRE  : push yahan, left se PEHLE
    inorder(root->left, res);
    res.push_back(root->val);                IN   : push BEECH me
    inorder(root->right, res);
                                             POST : push yahan, right ke BAAD
```

[CODE](../12_TREES/06_traversals.cpp)

---

## 16. KTH SMALLEST ELEMENT IN A BST ([LC-230](https://leetcode.com/problems/kth-smallest-element-in-a-bst/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** BST + k (k 1 se gina jaata) · **LAUTANA:** k-va sabse chhota value

```
Input:        5             k = 3
             / \
            3   6
           / \
          2   4
         /
        1
Output: 3
```

**Pehchaan:** BST ka inorder apne aap SORTED aata hai: 1 2 3 4 5 6.

**Upar INORDER copy kar, bas:**

```
vector<int> ans;
inorder(root, ans);                          1 2 3 4 5 6
return ans[k - 1];                           k 1 se, index 0 se.  k = 3 -> ans[2] = 3
```

[CODE](../12_TREES/13_kth_smallest_bst.cpp)

---

## 17. VALIDATE BINARY SEARCH TREE ([LC-98](https://leetcode.com/problems/validate-binary-search-tree/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ped · **SHART:** har node ke POORE left me sab chhote, POORE right me sab bade, barabar nahi chalega · **LAUTANA:** sahi BST hai? haan / na

```
Input:       5
            / \
           4   6
              / \
             3   7
Output: false        (3, 6 se chhota hai, par wo 5 ke right me baitha hai)
```

**Pehchaan:** sirf parent se milana kaafi nahi (3 < 6 theek dikhta). Upar walon ki seema bhi neeche pahunchni chahiye.
**Node lautata:** mera poora subtree theek hai ya nahi (bool). **Neeche jaata:** range (mini, maxi).

**TEMPLATE**

```diff
  isValidBST:
  return solve(root, LLONG_MIN, LLONG_MAX);                long long: INT_MAX se shuru karte to akela
                                                           [2147483647] apni hi seema se takra ke false deta
  bool solve(TreeNode *root, long long mini, long long maxi)
      if (root == NULL) return true;
-     if (root->val <= mini || root->val >= maxi)          ek bhi seema tooti = galat, isliye ||
          return false;                                    <= aur >= : barabar bhi galat, [2, 2, 2] false
      bool left = solve(root->left, mini, root->val);      LEFT jaate: maxi = main (mujhse chhota raho)
      bool right = solve(root->right, root->val, maxi);    RIGHT jaate: mini = main (mujhse bada raho)
      return left && right;
```

**Ye laal kyun:** "range ke andar ho" sochte hi haath `&&` likhta hai. Par ye line BAHAR hone ki jaanch hai, aur bahar hone ko ek seema kaafi.

```
node    range (mini, maxi)        jaanch
5       (-inf, +inf)              theek
4       (-inf, 5)                 theek
6       (5, +inf)                 theek
3       (5, 6)                    3 <= 5 haan.  3 >= 6 nahi.
                                  ||  :  ek haan kaafi, false lautaya.     SAHI
                                  &&  :  dono chahiye the, 3 nikal jaata.  true aata, GALAT
```

[CODE](../12_TREES/14_validate_bst.cpp)

---

## 18. CONSTRUCT BINARY TREE FROM PREORDER AND INORDER ([LC-105](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/))

> $\color{orange}{\textbf{MAANGTA}}$ · **DIYA:** ek hi ped ka preorder + inorder (values sab alag) · **LAUTANA:** wahi ped bana ke uska root

```
Input:  preorder = [3, 9, 20, 15, 7]        Output:     3
        inorder  = [9, 3, 15, 20, 7]                   / \
                                                      9   20
                                                         /  \
                                                        15   7
```

**Pehchaan:** preorder me node sabse pehle aata, to pre ka agla = root.
Inorder me us root ke left wale = left subtree, right wale = right subtree.
**Node lautata:** apna bana hua node (neeche ka poora ped juda hua). **Jawab:** sabse upar wali call ka node.

**TEMPLATE**

```
buildTree:
int rootIndex = 0;                                       preorder pe ungli: agla root kaun
for i:  mp[inorder[i]] = i;                              value -> inorder ka index, ek baar
return solve(rootIndex, preorder, inorder, 0, inorder.size() - 1, mp);

TreeNode *solve(int &rootIndex, preorder, inorder, int l, int r, mp)         l, r = inorder ki range
    if (l > r) return NULL;                              l == r pe ek node bacha hai, wo banega. Isliye >
    int pivot = mp[preorder[rootIndex]];                 3 inorder me index 1 pe
    rootIndex++;                                         agli call ko agla root mile
    TreeNode *newNode = new TreeNode(inorder[pivot]);
    newNode->left = solve(rootIndex, preorder, inorder, l, pivot - 1, mp);       LEFT pehle: pre = node, left
    newNode->right = solve(rootIndex, preorder, inorder, pivot + 1, r, mp);      pivot dono range se BAHAR
    return newNode;
```

**`int &rootIndex` me `&` kyun**

```
solve(0, 4)   rootIndex 0   root 3    pivot 1     left (0, 0)    right (2, 4)
solve(0, 0)   rootIndex 1   root 9    pivot 0     left (0, -1)   right (1, 0)    dono khaali
solve(2, 4)   rootIndex 2   root 20   pivot 3     left (2, 2)    right (4, 4)
solve(2, 2)   rootIndex 3   root 15
solve(4, 4)   rootIndex 4   root 7

Left wali call ne ungli 1 se 2 ki. & hai, isliye 3 wali call ko wapas aake 2 hi dikha, right me 20 bana.
& na ho to 3 wali call ke paas ungli abhi bhi 1 hoti, right me 9 dobara root ban jaata.
```

[CODE](../12_TREES/17_build_tree_pre_in.cpp)
