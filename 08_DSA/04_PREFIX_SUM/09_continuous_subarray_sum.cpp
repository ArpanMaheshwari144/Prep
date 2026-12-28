// ============================================================
// CONTINUOUS SUBARRAY SUM   (LC-523 — NAYA)
// ============================================================
// nums diya hai (saare number 0 ya usse bade) aur ek number k.
//
// true lautao agar koi aisa subarray hai jisme:
//   1. kam se kam DO number hon
//   2. un sab ka jod k se poora divide ho jaaye
// Nahi hai to false.
//
// 0 bhi k se poora divide hota hai (0 = 0 * k).
//
// 1 <= n <= 10^5,   0 <= nums[i] <= 10^9
// poore array ka jod int me aa jaata hai,   1 <= k <= 2^31 - 1
//
// Example 1:  [23,2,4,6,7],  k = 6    ->  true     (2 + 4 = 6)
// Example 2:  [23,2,6,4,7],  k = 6    ->  true     (23 + 2 + 6 + 4 + 7 = 42 = 7 * 6)
// Example 3:  [23,2,6,4,7],  k = 13   ->  false
//
// Tests: 14  (14va = 1 lakh number)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

bool checkSubarraySum(vector<int> &nums, int k)
{
    unordered_map<int, int> mp;
    mp[0] = -1;
    int sum = 0;
    int ans = 0;
    for (int i = 0; i < nums.size(); i++)
    {
        sum += nums[i];
        int remainder = sum % k;
        if (mp.count(remainder))
        {
            if (i - mp[remainder] >= 2)
                return true;
        }
        if (!mp.count(remainder)) // override se bachao
            mp[remainder] = i;
    }
    return false;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> nums, int k, bool expected)
{
    total++;
    vector<int> in = nums;
    bool got = checkSubarraySum(nums, k);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  input:    [";
        for (int i = 0; i < (int)in.size() && i < 12; i++)
            cout << (i ? "," : "") << in[i];
        cout << (in.size() > 12 ? ",..." : "") << "]   k = " << k
             << "\n  got:      " << (got ? "true" : "false") << "\n  expected: " << (expected ? "true" : "false") << "\n";
    }
}

int main()
{
    check({23, 2, 4, 6, 7}, 6, true);
    check({23, 2, 6, 4, 7}, 6, true);
    check({23, 2, 6, 4, 7}, 13, false);
    check({6}, 6, false);
    check({1, 6}, 6, false);
    check({0, 0}, 5, true);
    check({5, 0, 0, 0}, 3, true);
    check({1, 0}, 2, false);
    check({2, 4, 3}, 6, true);
    check({1, 2, 12}, 6, false);
    check({5, 1}, 6, true);
    check({0}, 1, false);
    check({1000000000, 1000000000, 1}, 2000000000, true);
    check(vector<int>(100000, 1), 1000000000, false);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
