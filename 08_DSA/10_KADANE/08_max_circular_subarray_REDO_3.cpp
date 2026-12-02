// ============================================================
// MAXIMUM SUM CIRCULAR SUBARRAY — (LeetCode 918)  [REDO_3]
// ============================================================
// PEHLE YE (30 sec):
//  1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//  2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//  3. Kisi ka LABEL mat lo -> khud dekho: sach me aisa hai?
//  4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//  5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//  6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// Ek circular array di hai — matlab aakhri element ke baad pehla element aa jaata hai.
// NON-EMPTY contiguous subarray ka MAXIMUM sum nikalo. Subarray wrap kar sakta hai
// (end se shuru ho ke start pe khatam). Har element at most EK baar.
//
//   nums = [5,-3,5]          -> 10
//   nums = [1,-2,3,-2]       -> 3
//   nums = [-3,-2,-3]        -> -2
//
// ============================================================

#include <bits/stdc++.h>
using namespace std;

int maxKadane(vector<int> &nums)
{
    int maxSum = nums[0];
    int sum = nums[0];
    for (int i = 1; i < nums.size(); i++)
    {
        sum = max(sum + nums[i], nums[i]);
        maxSum = max(sum, maxSum);
    }
    return maxSum;
}

int minKadane(vector<int> &nums)
{
    int minSum = nums[0];
    int sum = nums[0];
    for (int i = 1; i < nums.size(); i++)
    {
        sum = min(sum + nums[i], nums[i]);
        minSum = min(sum, minSum);
    }
    return minSum;
}

int maxSubarraySumCircular(vector<int> &nums)
{
    int totalSum = 0;
    for (auto &it : nums)
    {
        totalSum += it;
    }

    int maxSum = maxKadane(nums);
    int minSum = minKadane(nums);

    int circularSum = totalSum - minSum;
    if (maxSum > 0)
    {
        return max(circularSum, maxSum);
    }
    return maxSum;
}

// ─── TESTS (haath mat lagana) ──────────────────────────
void check(vector<int> in, int exp, int t)
{
    int got = maxSubarraySumCircular(in);
    cout << "T" << t << ": " << (got == exp ? "PASS" : "FAIL")
         << "  got=" << got << " exp=" << exp << "\n";
}

int main()
{
    check({5, -3, 5}, 10, 1);
    check({1, -2, 3, -2}, 3, 2);
    check({3, -1, 2, -1}, 4, 3);
    check({5, -2, 5, 3, -6, 4}, 15, 4);
    check({-3, -2, -3}, -2, 5);
    check({-2}, -2, 6);
    check({3, -2, 2, -3}, 3, 7);
    check({2, -2, 2, -2}, 2, 8);
    check({-5, 3, 5, -2, 5, -3}, 11, 9);
    check({8, -1, -3, 8}, 16, 10);
    check({-1, 3, -1}, 3, 11);
    return 0;
}
