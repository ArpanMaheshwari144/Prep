// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// TARGET SUM   (LC-494 — NAYA)
// ============================================================
// nums array aur ek target diya hai. Har number ke aage + ya - lagana hai (har number pe lagana zaroori).
// Kitne tareekon se aisa kar sakte ho ki kul jod = target ho jaaye? Ginti lautao.
//
//   nums = [1,1,1,1,1], target = 3 -> 5
//     kyun: -1+1+1+1+1 = 3, +1-1+1+1+1 = 3, +1+1-1+1+1 = 3, +1+1+1-1+1 = 3, +1+1+1+1-1 = 3
//   nums = [1], target = 1 -> 1
//
// Tests: 12 (main() me)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int solve(vector<int> &nums, int target, int index, vector<vector<int>> &dp)
{
    if (index == 0)
    {
        if (target == 0 && nums[0] == 0)
            return 2;
        if (target == 0 || target == nums[0])
            return 1;
        return 0;
    }

    if (dp[index][target] != -1)
    {
        return dp[index][target];
    }

    int notTake = solve(nums, target, index - 1, dp);
    int take = 0;
    if (nums[index] <= target)
    {
        take = solve(nums, target - nums[index], index - 1, dp);
    }
    return dp[index][target] = take + notTake;
}

int subsetSum(vector<int> &nums, int target)
{
    int n = nums.size();
    vector<vector<int>> dp(n + 1, vector<int>(target + 1, -1));
    return solve(nums, target, n - 1, dp);
}

int perfectSum(vector<int> &arr, int k)
{
    return subsetSum(arr, k);
}

int countPartitions(vector<int> &arr, int d)
{  
    int totalSum = 0;
    for(auto &it : arr){
        totalSum += it;
    }

    // S1 + S2 = totalSum,  S1 - S2 = d   ->  jodo: 2 * S1 = totalSum + d
    // d yahan minus bhi ho sakta hai, isliye < 0 wala check
    if(totalSum + d < 0 || (totalSum + d) % 2){
        return 0;
    }
    return perfectSum(arr, (totalSum + d)/2);
    
}

int findTargetSumWays(vector<int> &nums, int target)
{
    return countPartitions(nums, target);
}

// ---------- checker (ise mat chhed) ----------
int passed = 0, total = 0;
void check(vector<int> nums, int target, int expected)
{
    total++;
    int got = findTargetSumWays(nums, target);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({1, 1, 1, 1, 1}, 3, 5);
    check({1}, 1, 1);
    check({1}, 2, 0);
    check({1}, -1, 1);
    check({0, 0, 0, 0, 0, 0, 0, 0, 1}, 1, 256);
    check({1, 2, 3}, 0, 2);
    check({2, 3, 5}, 0, 2);
    check({1, 2, 1}, 0, 2);
    check({7, 9, 3, 8, 0, 2, 4, 8, 3, 9}, 0, 0);
    check({0}, 0, 2);
    check({100}, -200, 0);
    check({1, 1, 1, 1, 1}, 5, 1);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
