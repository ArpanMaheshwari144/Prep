// ============================================================
// FIND ALL DUPLICATES IN AN ARRAY   (LC-442 — NAYA)
// JOD: Numbers Disappeared (LC-448) ka bhai
// ============================================================
// n size ka array hai, har value 1 se n ke beech.
// Har value ya to EK baar aayi hai, ya DO baar.
// Jo do baar aayi hain, un sabki list lautao.
//
// Shart: O(n) time, extra jagah O(1) (jawab wali list ginti me nahi).
// List ka order koi bhi chalega.
//
// Example 1:  [4,3,2,7,8,2,3,1]   ->   [2,3]
// Example 2:  [1,1,2]             ->   [1]
// Example 3:  [1]                 ->   []
//
// Tests: 10  (10va = 1 lakh number)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> findDuplicates(vector<int> &nums)
{
    vector<int> ans;
    for (int i = 0; i < nums.size(); i++)
    {
        int index = abs(nums[i]) - 1;
        if (nums[index] < 0)
        {
            ans.push_back(abs(nums[i]));
        }
        else
        {
            nums[index] = -nums[index];
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
string show(const vector<int> &v)
{
    string s = "[";
    for (int i = 0; i < (int)v.size() && i < 20; i++)
        s += (i ? "," : "") + to_string(v[i]);
    return s + (v.size() > 20 ? ",...]" : "]");
}
void check(vector<int> nums, vector<int> expected)
{
    total++;
    vector<int> in = nums;
    vector<int> got = findDuplicates(nums);
    sort(got.begin(), got.end());
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  input:    " << show(in)
             << "\n  got:      " << show(got)
             << "\n  expected: " << show(expected) << "\n";
    }
}

int main()
{
    check({4, 3, 2, 7, 8, 2, 3, 1}, {2, 3});
    check({1, 1, 2}, {1});
    check({1}, {});
    check({2, 2}, {2});
    check({1, 2, 3, 4, 5}, {});
    check({5, 4, 3, 2, 1}, {});
    check({3, 3, 1, 1}, {1, 3});
    check({5, 1, 5, 2, 1}, {1, 5});
    check({2, 2, 4, 4, 6, 6}, {2, 4, 6});

    vector<int> big, exp;
    for (int v = 1; v <= 50000; v++)
    {
        big.push_back(v);
        exp.push_back(v);
    }
    for (int v = 50000; v >= 1; v--)
        big.push_back(v);
    check(big, exp);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
