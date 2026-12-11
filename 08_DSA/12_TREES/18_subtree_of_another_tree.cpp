// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// SUBTREE OF ANOTHER TREE   (LC-572, Easy — NAYA MAAL, khaali page)
// ============================================================
// Do binary tree diye: root aur subRoot. Kya root ke andar koi node aisa hai jahan se
// neeche ka POORA ped (us node ke saare bachche, aakhri leaf tak) subRoot jaisa ho?
// Same = structure bhi same, values bhi same. Sirf upar ka hissa milna kaafi nahi,
// neeche tak sab milna chahiye. true / false.
//
// Ped level-order me likhe hain (null = khaali jagah):
//
//   root = [3,4,5,1,2]                    subRoot = [4,1,2]  -> true
//          3
//         / \          4 wala hissa: 4 -> (1, 2), subRoot bhi wahi
//        4   5
//       / \
//      1   2
//
//   root = [3,4,5,1,2,null,null,null,null,0]   subRoot = [4,1,2]  -> false
//          (ab 2 ke neeche 0 bhi hai, to 4 wala hissa poora same nahi)
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//   root [3,4,5,1,2]                       sub [4,1,2]        -> true
//   root [3,4,5,1,2,null,null,null,null,0] sub [4,1,2]        -> false
//   root [1,1]                             sub [1]            -> true
//   root [1]                               sub [1]            -> true
//   root [1,2,3]                           sub [2]            -> true
//   root [1,2,3]                           sub [2,3]          -> false
//   root [1,2,3]                           sub [1,2]          -> false
//   root [3,4,5,1,null,2]                  sub [3,1,2]        -> false
//   root [12]                              sub [2]            -> false
//   root [1,null,2,null,3]                 sub [2,null,3]     -> true
//   root [4,1,null,1]                      sub [1]            -> true
//   root [2,2,2,2]                         sub [2,2]          -> true
// ============================================================

#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

bool isIdentical(TreeNode *root, TreeNode *subRoot)
{
    if (root == NULL && subRoot == NULL)
        return true;

    if (root == NULL || subRoot == NULL)
        return false;

    if (root->val == subRoot->val)
    {
        return isIdentical(root->left, subRoot->left) && isIdentical(root->right, subRoot->right);
    }
    return false;
}

bool isSubtree(TreeNode *root, TreeNode *subRoot)
{
    if (subRoot == NULL)
        return true;

    if (root == NULL)
        return false;

    if (isIdentical(root, subRoot))
        return true;

    return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
}

// ---- test helper (ise mat chhed) ----
const int N = INT_MIN; // null
TreeNode *build(vector<int> v)
{
    if (v.empty() || v[0] == N)
        return nullptr;
    TreeNode *root = new TreeNode(v[0]);
    queue<TreeNode *> q;
    q.push(root);
    int i = 1;
    while (!q.empty() && i < (int)v.size())
    {
        TreeNode *cur = q.front();
        q.pop();
        if (i < (int)v.size() && v[i] != N)
        {
            cur->left = new TreeNode(v[i]);
            q.push(cur->left);
        }
        i++;
        if (i < (int)v.size() && v[i] != N)
        {
            cur->right = new TreeNode(v[i]);
            q.push(cur->right);
        }
        i++;
    }
    return root;
}
void check(vector<int> r, vector<int> s, bool exp, const string &label)
{
    bool got = isSubtree(build(r), build(s));
    cout << label << " -> got " << (got ? "true" : "false") << " | exp " << (exp ? "true" : "false")
         << (got == exp ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({3, 4, 5, 1, 2}, {4, 1, 2}, true, "case1");
    check({3, 4, 5, 1, 2, N, N, N, N, 0}, {4, 1, 2}, false, "case2");
    check({1, 1}, {1}, true, "case3");
    check({1}, {1}, true, "case4");
    check({1, 2, 3}, {2}, true, "case5");
    check({1, 2, 3}, {2, 3}, false, "case6");
    check({1, 2, 3}, {1, 2}, false, "case7");
    check({3, 4, 5, 1, N, 2}, {3, 1, 2}, false, "case8");
    check({12}, {2}, false, "case9");
    check({1, N, 2, N, 3}, {2, N, 3}, true, "case10");
    check({4, 1, N, 1}, {1}, true, "case11");
    check({2, 2, 2, 2}, {2, 2}, true, "case12");
    return 0;
}
