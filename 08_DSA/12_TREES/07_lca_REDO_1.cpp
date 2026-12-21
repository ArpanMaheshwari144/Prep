// ============================================================
// LOWEST COMMON ANCESTOR (Binary Tree)   (LC-236 — REDO_1, 21-Dec; pehle ~5 min khud, phir sheet)
// ============================================================
// root aur do node p, q diye. Unka LCA lautao = wo SABSE NEECHE (deepest) node
// jiske neeche p aur q DONO aate hain. Node khud bhi apna ancestor maana jaata hai.
// p aur q dono tree me hain, saare value alag.
//
//            3
//          /   \
//         5     1
//        / \   / \
//       6   2 0   8
//          / \
//         7   4
//
//   LCA(5, 1) -> 3
//   LCA(5, 4) -> 5   (5 khud 4 ka ancestor)
//
// COPY PE (code se PEHLE, chat me teen line):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 11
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

TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q)
{
    if (!root)
    {
        return NULL;
    }

    if (root == p || root == q)
        return root;

    TreeNode *left = lowestCommonAncestor(root->left, p, q);
    TreeNode *right = lowestCommonAncestor(root->right, p, q);

    if (left == NULL)
    {
        return right;
    }
    else if (right == NULL)
    {
        return left;
    }
    return root;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(TreeNode *root, TreeNode *p, TreeNode *q, int expected)
{
    total++;
    TreeNode *got = lowestCommonAncestor(root, p, q);
    if (got && got->val == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "   p = " << p->val << "  q = " << q->val << "   got: "
             << (got ? to_string(got->val) : string("NULL")) << "   expected: " << expected << "\n";
    }
}

int main()
{
    TreeNode *n3 = new TreeNode(3), *n5 = new TreeNode(5), *n1 = new TreeNode(1);
    TreeNode *n6 = new TreeNode(6), *n2 = new TreeNode(2), *n0 = new TreeNode(0);
    TreeNode *n8 = new TreeNode(8), *n7 = new TreeNode(7), *n4 = new TreeNode(4);
    n3->left = n5;
    n3->right = n1;
    n5->left = n6;
    n5->right = n2;
    n1->left = n0;
    n1->right = n8;
    n2->left = n7;
    n2->right = n4;

    check(n3, n5, n1, 3);
    check(n3, n5, n4, 5);
    check(n3, n6, n4, 5);
    check(n3, n7, n8, 3);
    check(n3, n7, n4, 2);
    check(n3, n0, n8, 1);
    check(n3, n2, n7, 2);
    check(n3, n3, n8, 3);
    check(n3, n6, n7, 5);

    // chhota ped: a(1) -> left b(2)
    TreeNode *a = new TreeNode(1), *b = new TreeNode(2);
    a->left = b;
    check(a, a, b, 1);
    check(a, b, a, 1);

    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
