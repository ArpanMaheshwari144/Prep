// ============================================================
// PEHLE YE (har problem pe, 30 sec):
// 1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
// 2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
// 3. Kisi ka LABEL mat lo -> khud dekho: sach me aisa hai?
// 4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
// 5. "X jaisa hai, bas ye badla" laga -> X me jo THI HI NAHI, wo line kya hai? (edge wahin)
// 6. Code ke BAAD: us pattern block ki EDGE line + ek chhota dushman-example chalao
// ============================================================
// BUILD BINARY TREE from PREORDER + INORDER            (LC-105) — REDO_2
// ============================================================
// preorder[] aur inorder[] diye hain (saari values alag). Inse wahi tree
// wapas banao aur ROOT lautao.
//
// ---- TEST CASES (bane tree ka preorder + inorder input se milna chahiye) ----  8 test
//   pre=[3,9,20,15,7]        in=[9,3,15,20,7]
//   pre=[1]                  in=[1]
//   pre=[1,2]                in=[2,1]
//   pre=[1,2]                in=[1,2]
//   pre=[1,2,3,4]            in=[4,3,2,1]
//   pre=[1,2,3,4]            in=[1,2,3,4]
//   pre=[1,2,4,5,3,6,7]      in=[4,2,5,1,6,3,7]
//   pre=[5,3,1,4,8,7,9]      in=[1,3,4,5,7,8,9]
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

TreeNode *solve(int &rootIndex, vector<int> &preorder, vector<int> &inorder, int l, int r,
                unordered_map<int, int> &mp)
{
    if (l > r)
    {
        return NULL;
    }

    int pivot = mp[preorder[rootIndex]];
    rootIndex++;
    TreeNode *newNode = new TreeNode(inorder[pivot]);
    newNode->left = solve(rootIndex, preorder, inorder, l, pivot - 1, mp);
    newNode->right = solve(rootIndex, preorder, inorder, pivot + 1, r, mp);
    return newNode;
}

TreeNode *buildTree(vector<int> &preorder, vector<int> &inorder)
{
    int rootIndex = 0;
    unordered_map<int, int> mp;
    for (int i = 0; i < inorder.size(); i++)
    {
        mp[inorder[i]] = i;
    }

    return solve(rootIndex, preorder, inorder, 0, inorder.size() - 1, mp);
}

// --- verify helpers (mat chhED — tera kaam sirf buildTree) ---
void preT(TreeNode *r, vector<int> &out)
{
    if (!r)
        return;
    out.push_back(r->val);
    preT(r->left, out);
    preT(r->right, out);
}
void inT(TreeNode *r, vector<int> &out)
{
    if (!r)
        return;
    inT(r->left, out);
    out.push_back(r->val);
    inT(r->right, out);
}

void check(vector<int> preIn, vector<int> inIn)
{
    TreeNode *root = buildTree(preIn, inIn);
    vector<int> gotPre, gotIn;
    preT(root, gotPre);
    inT(root, gotIn);
    bool ok = (gotPre == preIn && gotIn == inIn);
    cout << (ok ? "PASS" : "FAIL") << "  pre=";
    for (int x : gotPre)
        cout << x << " ";
    cout << " in=";
    for (int x : gotIn)
        cout << x << " ";
    cout << "\n";
}

int main()
{
    check({3, 9, 20, 15, 7}, {9, 3, 15, 20, 7});
    check({1}, {1});
    check({1, 2}, {2, 1});
    check({1, 2}, {1, 2});
    check({1, 2, 3, 4}, {4, 3, 2, 1});
    check({1, 2, 3, 4}, {1, 2, 3, 4});
    check({1, 2, 4, 5, 3, 6, 7}, {4, 2, 5, 1, 6, 3, 7});
    check({5, 3, 1, 4, 8, 7, 9}, {1, 3, 4, 5, 7, 8, 9});
    return 0;
}
