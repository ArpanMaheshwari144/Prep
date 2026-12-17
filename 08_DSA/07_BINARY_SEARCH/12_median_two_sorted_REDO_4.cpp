// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY PE (code se PEHLE, chat me teen line):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
// ============================================================
// MEDIAN OF TWO SORTED ARRAYS   (LC-4)   [REDO_4 — sheet BAND, khaali page]
// ============================================================
// Do sorted array diye: nums1 (size m) aur nums2 (size n).
// Dono ko milake jo sorted list banti, uska MEDIAN lautao.
// Dono ko jod ke naya array banana NAHI: O(log(m + n)) chahiye.
// (median: kul ginti odd -> beech wala; even -> beech ke do ka average)
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//    1. [1,3]       + [2]              -> 2.0
//    2. [1,2]       + [3,4]            -> 2.5
//    3. []          + [1]              -> 1.0
//    4. [2]         + []               -> 2.0
//    5. [1,2,3,4]   + [5,6,7,8]        -> 4.5
//    6. [1,3,5]     + [2,4]            -> 3.0
//    7. [2,4,9]     + [8,10,12]        -> 8.5
//    8. [2,4,9]     + [8,12,19,20]     -> 9.0
//    9. [1,1,1]     + [1,1]            -> 1.0
//   10. [-5,-3,-1]  + [-2,0]           -> -2.0
//   11. [10]        + [1,2,3,4,5,6]    -> 4.0
//   12. [1,2]       + [1,2]            -> 1.5
// ============================================================
#include <bits/stdc++.h>
using namespace std;


double findMedianSortedArrays(vector<int> &nums1, vector<int> &nums2)
{
    // yahan likh
    return 0.0;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> a, vector<int> b, double exp)
{
    total++;
    double got = findMedianSortedArrays(a, b);
    bool ok = fabs(got - exp) < 1e-6;
    if (ok)
        passed++;
    cout << (ok ? "PASS" : "FAIL") << "  test " << total
         << "  got=" << got << "  exp=" << exp << "\n";
}

int main()
{
    check({1, 3}, {2}, 2.0);
    check({1, 2}, {3, 4}, 2.5);
    check({}, {1}, 1.0);
    check({2}, {}, 2.0);
    check({1, 2, 3, 4}, {5, 6, 7, 8}, 4.5);
    check({1, 3, 5}, {2, 4}, 3.0);
    check({2, 4, 9}, {8, 10, 12}, 8.5);
    check({2, 4, 9}, {8, 12, 19, 20}, 9.0);
    check({1, 1, 1}, {1, 1}, 1.0);
    check({-5, -3, -1}, {-2, 0}, -2.0);
    check({10}, {1, 2, 3, 4, 5, 6}, 4.0);
    check({1, 2}, {1, 2}, 1.5);
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
