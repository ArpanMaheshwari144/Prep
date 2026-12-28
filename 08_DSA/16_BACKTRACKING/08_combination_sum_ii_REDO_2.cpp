// ============================================================
// COMBINATION SUM II   (LC-40 — REDO_2, 28-Dec)
// JOD: Combination Sum ka bhai
// ============================================================
// candidates = numbers ki list (dohraaye ho sakte hain), aur ek target.
// Saare ALAG combination lautao jinka jod theek target ho.
// Har number (har index) ek combination me zyada se zyada EK baar.
// Ek hi combination do baar nahi aana chahiye. Kram kuch bhi chalega.
//
// 1 <= candidates.size() <= 100,   1 <= candidates[i] <= 50,   1 <= target <= 30
//
// Example 1:  [10,1,2,7,6,1,5],  target = 8   ->   [1,1,6] [1,2,5] [1,7] [2,6]
// Example 2:  [2,5,2,1,2],       target = 5   ->   [1,2,2] [5]
//
// Tests: 14
// ============================================================
#include <bits/stdc++.h>
using namespace std;

void solve(int index, vector<int> &temp, vector<vector<int>> &ans, vector<int> &candidates, int target)
{
    if (target < 0)
        return;

    if (target == 0)
    {
        ans.push_back(temp);
        return;
    }
    
    for (int i = index; i < candidates.size(); i++)
    {
        if (i != index && candidates[i] == candidates[i - 1])
            continue;
        temp.push_back(candidates[i]);
        solve(i + 1, temp, ans, candidates, target - candidates[i]);
        temp.pop_back();
    }
}

vector<vector<int>> combinationSum2(vector<int> &candidates, int target)
{
    sort(begin(candidates), end(candidates));
    vector<vector<int>> ans;
    vector<int> temp;
    solve(0, temp, ans, candidates, target);
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
vector<vector<int>> norm(vector<vector<int>> v)
{
    for (auto &x : v)
        sort(x.begin(), x.end());
    sort(v.begin(), v.end());
    return v;
}
string show(const vector<vector<int>> &v)
{
    string s;
    for (int i = 0; i < (int)v.size() && i < 8; i++)
    {
        s += "[";
        for (int j = 0; j < (int)v[i].size(); j++)
            s += (j ? "," : "") + to_string(v[i][j]);
        s += "] ";
    }
    if (v.size() > 8)
        s += "...";
    return v.empty() ? "khaali" : s;
}
void check(vector<int> candidates, int target, vector<vector<int>> expected)
{
    total++;
    vector<int> in = candidates;
    vector<vector<int>> got = norm(combinationSum2(candidates, target));
    expected = norm(expected);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  input:    " << show({in}) << " target = " << target
             << "\n  got:      " << show(got) << "\n  expected: " << show(expected) << "\n";
    }
}

int main()
{
    check({10, 1, 2, 7, 6, 1, 5}, 8, {{1, 1, 6}, {1, 2, 5}, {1, 7}, {2, 6}});
    check({2, 5, 2, 1, 2}, 5, {{1, 2, 2}, {5}});
    check({1, 1, 6, 7}, 8, {{1, 1, 6}, {1, 7}});
    check({1, 1, 1, 1}, 2, {{1, 1}});
    check({2}, 1, {});
    check({1}, 1, {{1}});
    check({3, 3, 3}, 6, {{3, 3}});
    check({1, 2, 3, 4}, 10, {{1, 2, 3, 4}});
    check({5, 5, 5, 5}, 15, {{5, 5, 5}});
    check({4, 4, 2, 1, 4, 2, 2, 1, 3}, 6, {{1, 1, 2, 2}, {1, 1, 4}, {1, 2, 3}, {2, 2, 2}, {2, 4}});
    check({10, 20, 30}, 5, {});
    check({1, 1, 2, 2}, 3, {{1, 2}});
    check({2, 3, 5}, 8, {{3, 5}});
    check(vector<int>(100, 1), 30, {vector<int>(30, 1)});

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
