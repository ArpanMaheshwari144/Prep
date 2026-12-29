// ============================================================
// SUCCESSFUL PAIRS OF SPELLS AND POTIONS   (LC-2300, NAYA)
// ============================================================
// Ek jaadugar ke paas kuch mantra (spells) hain aur kuch dawai (potions).
//     spells[i]  = i-th mantra ki taakat
//     potions[j] = j-th dawai ki taakat
//
// Mantra aur dawai ki jodi KAAMYAAB hai agar
//     spells[i] * potions[j] >= success
//
// Har mantra ke liye batao: kitni dawai ke saath uski jodi kaamyaab hogi?
// Jawab ek array, spells wale hi order me.
//
// 1 <= spells.size(), potions.size() <= 100000
// 1 <= spells[i], potions[j] <= 100000
// 1 <= success <= 10000000000   (10^10)
//
// Example 1:  spells = [5,1,3]   potions = [1,2,3,4,5]   success = 7
//             ->  [4,0,3]
//             5 ke saath:   5 10 15 20 25    7 ya zyada: 4
//             1 ke saath:   1  2  3  4  5    7 ya zyada: 0
//             3 ke saath:   3  6  9 12 15    7 ya zyada: 3
//
// Example 2:  spells = [3,1,2]   potions = [8,5,8]   success = 16
//             ->  [2,0,2]
//
// Tests: 12  (aakhri 50 hazaar x 50 hazaar, 1 second ke andar)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> successfulPairs(vector<int> &spells, vector<int> &potions, long long success)
{
    sort(potions.begin(), potions.end());
    vector<int> ans(spells.size());
    for (int i = 0; i < spells.size(); i++)
    {
        // upar wala divide (Koko jaisa), dono ek hi baat:
        // long long minPotion = (success + spells[i] - 1) / spells[i];
        long long minPotion = ceil((double)success / spells[i]);
        ans[i] = potions.size() - (lower_bound(begin(potions), end(potions), minPotion) - begin(potions));
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void show(string name, const vector<int> &a)
{
    cout << "  " << name;
    for (int x : a)
        cout << x << " ";
    cout << "\n";
}

void check(vector<int> spells, vector<int> potions, long long success, vector<int> expected)
{
    total++;
    vector<int> s = spells, p = potions;
    vector<int> got = successfulPairs(spells, potions, success);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n";
    show("spells:   ", s);
    show("potions:  ", p);
    cout << "  success:  " << success << "\n";
    show("got:      ", got);
    show("expected: ", expected);
}

void checkBig()
{
    total++;
    int n = 50000;
    vector<int> spells(n), potions(n);
    for (int i = 0; i < n; i++)
    {
        spells[i] = (i * 7919LL) % 100000 + 1;
        potions[i] = (i * 10473LL) % 100000 + 1;
    }
    auto start = chrono::steady_clock::now();
    vector<int> got = successfulPairs(spells, potions, 5000000000LL);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();

    long long cs = 0;
    for (int x : got)
        cs = (cs * 31 + x) % 1000000007;

    if ((int)got.size() != n || cs != 72546929LL)
        cout << "FAIL  test " << total << "  (50 hazaar) jawab galat\n";
    else if (sec > 1.0)
        cout << "FAIL  test " << total << "  (50 hazaar) jawab sahi, par " << sec << " sec laga (1 se zyada)\n";
    else
    {
        passed++;
        cout << "PASS  test " << total << "  (50 hazaar, " << sec << " sec)\n";
    }
}

int main()
{
    check({5, 1, 3}, {1, 2, 3, 4, 5}, 7, {4, 0, 3});
    check({3, 1, 2}, {8, 5, 8}, 16, {2, 0, 2});
    check({1}, {1}, 1, {1});
    check({1}, {1}, 2, {0});
    check({10}, {5, 5, 5}, 50, {3});
    check({2, 4}, {3, 3, 3}, 7, {0, 3});
    check({3}, {1, 2, 3, 4}, 10, {1});
    check({5, 5, 1}, {9, 1, 4}, 20, {2, 2, 0});
    check({1, 2, 3}, {6, 2, 3}, 6, {1, 2, 3});
    check({100000}, {100000}, 10000000000LL, {1});
    check({99999, 100000}, {100000, 99999}, 10000000000LL, {0, 1});
    checkBig();

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
