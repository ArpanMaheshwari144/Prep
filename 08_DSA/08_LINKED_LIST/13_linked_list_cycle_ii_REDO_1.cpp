// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY PE (code se PEHLE):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
// LINKED LIST CYCLE II   (LC-142, Medium, REDO_1, 23-Dec)
// JOD: DETECT CYCLE ka bhai. Wahan bas haan / na, yahan cycle SHURU kahan hoti hai, wo node.
// ============================================================
// Linked list ka head diya hai.
// Cycle hai to wo NODE lautao jahan se cycle shuru hoti hai.
// Cycle nahi hai to NULL lautao. List ko badalna nahi hai.
//
// pos = aakhri node ka next kis index wale node se juda hai. pos = -1 matlab cycle nahi.
// (pos sirf test ke liye hai, function ko nahi milta)
//
// Example 1:  [3,2,0,-4],  pos = 1   ->  node 2 (index 1)
//   3 -> 2 -> 0 -> -4
//        ^          |
//        +----------+
// Example 2:  [1,2],       pos = 0   ->  node 1 (index 0)
//   aakhri node wapas head pe
// Example 3:  [1],         pos = -1  ->  NULL
//   cycle hai hi nahi
//
// 0 <= node <= 10^4,  -10^5 <= val <= 10^5.  Ek hi value kai node me ho sakti hai.
// Extra space bina (O(1)) karna hai.
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 12
//   jawab NODE se milta hai, value se nahi
//   program kisi test pe atak jaaye = tera loop ruk nahi raha, usi test ka number dikhega
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode(int v) : val(v), next(nullptr) {}
};

ListNode *detectCycle(ListNode *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    ListNode *slow = head;
    ListNode *fast = head;
    bool cycle = false;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)
        {
            cycle = true;
            break;
        }
    }

    if (!cycle)
        return NULL;

    slow = head;
    while (slow != fast)
    {
        slow = slow->next;
        fast = fast->next;
    }
    return slow;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> vals, int pos, string naam = "")
{
    total++;
    vector<ListNode *> nodes;
    for (int v : vals)
        nodes.push_back(new ListNode(v));
    for (int i = 0; i + 1 < (int)nodes.size(); i++)
        nodes[i]->next = nodes[i + 1];
    if (pos >= 0)
        nodes.back()->next = nodes[pos]; // cycle jodo

    cout << "test " << total << (naam.empty() ? "" : "  (" + naam + ")") << "  ...  " << flush;

    ListNode *got = detectCycle(nodes.empty() ? nullptr : nodes[0]);
    int gotIndex = -1; // -1 = NULL
    if (got != nullptr)
    {
        gotIndex = -2; // -2 = list ke bahar ka node
        for (int i = 0; i < (int)nodes.size(); i++)
            if (nodes[i] == got)
                gotIndex = i;
    }

    if (gotIndex == pos)
    {
        passed++;
        cout << "PASS\n";
    }
    else
        cout << "FAIL   got index: " << gotIndex << "   expected index: " << pos << "   (-1 = NULL)\n";
}

int main()
{
    check({3, 2, 0, -4}, 1);
    check({1, 2}, 0);
    check({1}, -1, "ek node, cycle nahi");
    check({}, -1, "khaali list");
    check({1}, 0, "ek node, khud pe");
    check({1, 2, 3}, -1);
    check({1, 2, 3, 4, 5}, 2);
    check({1, 2, 3, 4, 5}, 4, "aakhri node khud pe");
    check({1, 2, 3, 4, 5, 6}, 0, "poori list hi cycle");
    check({5, 5, 5, 5, 5}, 3, "sab value same");
    check({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 7, "cycle se pehle lamba raasta");

    vector<int> bada(10000);
    for (int i = 0; i < 10000; i++)
        bada[i] = i % 100;
    check(bada, 6543, "10000 node");

    cout << "\n"
         << passed << "/" << total << " pass\n";
    return 0;
}
