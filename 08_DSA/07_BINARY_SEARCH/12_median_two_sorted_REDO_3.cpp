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
// MEDIAN OF TWO SORTED ARRAYS   (LC-4)   [REDO_3]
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
    int m = nums1.size();
    int n = nums2.size();

    if (m > n)
    {
        return findMedianSortedArrays(nums2, nums1);
    }

    int low = 0, high = m;
    while (low <= high)
    {
        int Px = low + (high - low) / 2;
        int Py = ((m + n + 1) / 2) - Px;
        int x1 = (Px == 0) ? INT_MIN : nums1[Px - 1];
        int x2 = (Py == 0) ? INT_MIN : nums2[Py - 1];
        int x3 = (Px == m) ? INT_MAX : nums1[Px];
        int x4 = (Py == n) ? INT_MAX : nums2[Py];
        if (x1 <= x4 && x2 <= x3)
        {
            if ((m + n) % 2 == 0)
            {
                return (max(x1, x2) + min(x3, x4)) / 2.0;
            }
            else
            {
                return max(x1, x2);
            }
        }

        if (x1 > x4)
        {
            high = Px - 1;
        }
        else
        {
            low = Px + 1;
        }
    }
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
