// ============================================================
// UPGRADES, SABSE ZYADA FAYDA   (OA ka sawaal, 28-Dec)
// ============================================================
// n upgrade hain. upgradeCosts[i] = i-th upgrade ki cost.
// i-th upgrade ka fayda = 2^i   (1, 2, 4, 8, 16 ...)
// Kuch upgrade chuno, har ek zyada se zyada EK baar:
//   total cost <= budget   aur   total fayda sabse zyada.
// Wo sabse zyada fayda lautao, % 1000000007.
//
// Example 1:  [10,20,14,40,50],  budget = 70   ->   20
// Example 2:  [5,5,5],           budget = 4    ->   0
//
// Tests: 12     (asli constraint yaad nahi; yahan n 100000 tak rakha hai)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int maxEnhancement(vector<int> &upgradeCosts, long long budget)
{
    int n = upgradeCosts.size();
    const int MOD = 1000000007;
    long long ans = 0;

    vector<long long> p(n, 1);
    for (int i = 1; i < n; i++)
    {
        p[i] = p[i - 1] * 2 % MOD;
    }

    for (int i = n - 1; i >= 0; i--)
    {
        if (upgradeCosts[i] <= budget)
        {
            budget -= upgradeCosts[i];
            ans = (ans + p[i] % MOD) % MOD;
        }
    }
    return (int)ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> upgradeCosts, long long budget, int expected)
{
    total++;
    int n = upgradeCosts.size();
    string in;
    for (int i = 0; i < n && i < 10; i++)
        in += (i ? "," : "") + to_string(upgradeCosts[i]);
    if (n > 10)
        in += ",... (" + to_string(n) + " upgrade)";
    int got = maxEnhancement(upgradeCosts, budget);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
        cout << "FAIL  test " << total << "\n  input:    [" << in << "]  budget = " << budget
             << "\n  got:      " << got << "\n  expected: " << expected << "\n";
}

int main()
{
    check({10, 20, 14, 40, 50}, 70, 20);
    check({5, 5, 5}, 4, 0);
    check({5}, 5, 1);
    check({1, 1, 1, 1}, 4, 15);
    check({1, 1, 1, 1, 5}, 5, 16);
    check({3, 2, 9, 4}, 7, 10);
    check({8, 1, 6, 7, 3}, 10, 24);
    check({2, 2, 2, 100}, 5, 6);
    check({1, 100, 1, 100, 1}, 3, 21);
    check(vector<int>(31, 1), 31, 147483633);
    check(vector<int>(100, 1), 60, 464751202);
    check(vector<int>(100000, 1000000000), 50000000000000LL, 589558069);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
