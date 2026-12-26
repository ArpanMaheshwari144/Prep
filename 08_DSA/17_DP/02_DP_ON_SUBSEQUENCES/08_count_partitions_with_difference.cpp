// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COUNT PARTITIONS WITH GIVEN DIFFERENCE   (GFG — NAYA, 494 target sum se pehle)
// ============================================================
// arr (0 ya usse bade number) aur d diya hai. arr ko do hisson S1 aur S2 me baanto (har number kisi ek me).
// Kitne tareeke hain jisme  sum(S1) - sum(S2) = d ?  Ginti lautao.
// (S1 me kaunse number gaye, wahi ek tareeka; same value wale do alag number = alag tareeke.)
//
//   arr = [5,2,6,4], d = 3 -> 1
//     kyun: S1 = {6,4} = 10, S2 = {5,2} = 7, 10 - 7 = 3. Aur koi nahi.
//   arr = [1,1,1,1], d = 0 -> 6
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
    if((totalSum + d) % 2){
        return 0;
    }
    return perfectSum(arr, (totalSum + d)/2);
    
}

// ---------- checker (ise mat chhed) ----------
int passed = 0, total = 0;
void check(vector<int> arr, int d, int expected)
{
    total++;
    int got = countPartitions(arr, d);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({5, 2, 6, 4}, 3, 1);
    check({1, 1, 1, 1}, 0, 6);
    check({1, 2, 3}, 0, 2);
    check({1}, 1, 1);
    check({1}, 2, 0);
    check({0, 0, 1}, 1, 4);
    check({3, 1, 1, 2, 1}, 0, 6);
    check({2, 2, 2}, 2, 3);
    check({4, 6, 3}, 1, 1);
    check({1, 1, 1}, 5, 0);
    check({0, 1}, 1, 2);
    check({1, 2, 3, 4, 5}, 3, 3);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
