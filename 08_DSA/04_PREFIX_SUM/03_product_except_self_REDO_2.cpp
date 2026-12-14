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
// PRODUCT OF ARRAY EXCEPT SELF   (LC-238 — REDO_2, khaali page)
// ============================================================
// nums[] diya. output[] lautao jahan output[i] = nums ke SAARE elements ka
// product, SIWAAY nums[i] ke.
// DIVISION use nahi karna. O(n) chahiye.
//
//   nums = [1,2,3,4]  ->  [24,12,8,6]
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//   [1,2,3,4]         -> [24,12,8,6]
//   [-1,1,0,-3,3]     -> [0,0,9,0,0]
//   [2,3]             -> [3,2]
//   [0,0]             -> [0,0]
//   [0,4,5]           -> [20,0,0]
//   [-2,-3,4]         -> [-12,-8,6]
//   [1,1,1,1,1]       -> [1,1,1,1,1]
//   [2,0,3,0]         -> [0,0,0,0]
//   [3,0,2]           -> [0,6,0]
//   [1,-1]            -> [-1,1]
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> productExceptSelf(vector<int> &nums)
{
    int n = nums.size();
    vector<int> left(n, 1);
    vector<int> right(n, 1);
    vector<int> ans(n, 1);

    int prod = 1;
    for (int i = 0; i < n; i++)
    {
        left[i] = prod;
        prod *= nums[i];
    }

    prod = 1;
    for (int i = n - 1; i >= 0; i--)
    {
        right[i] = prod;
        prod *= nums[i];
    }

    for (int i = 0; i < n; i++)
    {
        ans[i] = left[i] * right[i];
    }
    return ans;
}

// ---- test helper (ise mat chhed) ----
int passed = 0, total = 0;
string show(const vector<int> &v)
{
    string s = "[";
    for (int i = 0; i < (int)v.size(); i++)
        s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}
void check(vector<int> nums, vector<int> exp)
{
    total++;
    vector<int> in = nums;
    vector<int> got = productExceptSelf(nums);
    bool ok = (got == exp);
    if (ok)
        passed++;
    cout << show(in) << " -> got " << show(got) << " | exp " << show(exp)
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({1, 2, 3, 4}, {24, 12, 8, 6});
    check({-1, 1, 0, -3, 3}, {0, 0, 9, 0, 0});
    check({2, 3}, {3, 2});
    check({0, 0}, {0, 0});
    check({0, 4, 5}, {20, 0, 0});
    check({-2, -3, 4}, {-12, -8, 6});
    check({1, 1, 1, 1, 1}, {1, 1, 1, 1, 1});
    check({2, 0, 3, 0}, {0, 0, 0, 0});
    check({3, 0, 2}, {0, 6, 0});
    check({1, -1}, {-1, 1});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
