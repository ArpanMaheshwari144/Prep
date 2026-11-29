// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COUNT SUBSETS WITH SUM K   (GFG "Perfect Sum" — NAYA, count partitions with difference se pehle)
// ============================================================
// arr (0 ya usse bade number) aur k diya hai. Kitne subset hain jinka jod = k ? Ginti lautao.
// (Same value wale do alag number = alag subset.)
//
//   arr = [1,2,2,3], k = 3 -> 3
//     kyun: {1,2} (pehla 2), {1,2} (doosra 2), {3}
//   arr = [1,1,4,5], k = 5 -> 3      ({1,4}, {1,4}, {5})
//
// Tests: 12 (main() me)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int perfectSum(vector<int> &arr, int k)
{

}

// ---------- checker (ise mat chhed) ----------
int passed = 0, total = 0;
void check(vector<int> arr, int k, int expected)
{
    total++;
    int got = perfectSum(arr, k);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({1, 2, 2, 3}, 3, 3);
    check({1, 1, 4, 5}, 5, 3);
    check({2, 3, 5, 6, 8, 10}, 10, 3);
    check({1}, 1, 1);
    check({1}, 2, 0);
    check({0, 0, 1}, 1, 4);
    check({0}, 0, 2);
    check({5}, 0, 1);
    check({1, 2, 3}, 6, 1);
    check({2, 2, 2, 2}, 4, 6);
    check({1, 1, 1, 1}, 2, 6);
    check({3, 34, 4, 12, 5, 2}, 9, 2);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
