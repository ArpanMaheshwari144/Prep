// ============================================================
// TWO CITY SCHEDULING   (LC-1029, NAYA)
// ============================================================
// Company ne 2n logon ko interview ke liye bulaya hai.
// costs[i] = [aCost, bCost]
//     aCost = i-th aadmi ko sheher A bhejne ka kiraya
//     bCost = i-th aadmi ko sheher B bhejne ka kiraya
//
// Theek n log A jaayenge, theek n log B. Har aadmi ek hi jagah.
// Kul kiraya kam se kam kitna?
//
// 2 <= costs.size() <= 100, hamesha even,   1 <= kiraya <= 1000
//
// Example 1:  [10,20] [30,200] [400,50] [30,20]    ->  110
//             pehle do A (10 + 30),  baaki do B (50 + 20)
//
// Example 2:  [10,20] [10,100]                     ->  30
//             pehla B (20),  doosra A (10)
//
// Tests: 12  (aakhri 100 log)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int twoCitySchedCost(vector<vector<int>> &costs)
{
    int n = costs.size();

    // IMP
    sort(begin(costs), end(costs), [](vector<int> &a, vector<int> &b)
         { return a[0] - a[1] < b[0] - b[1]; });

    int sum = 0;

    // A
    for (int i = 0; i < n / 2; i++)
        sum += costs[i][0];

    // B
    for (int i = n / 2; i < n; i++)
        sum += costs[i][1];

    return sum;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> costs, int expected)
{
    total++;
    vector<vector<int>> in = costs;
    int got = twoCitySchedCost(costs);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n  costs:    ";
    if (in.size() <= 12)
        for (auto &c : in)
            cout << "[" << c[0] << "," << c[1] << "] ";
    else
        cout << in.size() << " log";
    cout << "\n  got:      " << got << "\n  expected: " << expected << "\n";
}

int main()
{
    check({{10, 20}, {30, 200}, {400, 50}, {30, 20}}, 110);
    check({{10, 20}, {10, 100}}, 30);
    check({{5, 5}, {5, 5}}, 10);
    check({{1, 1000}, {1000, 1}}, 2);
    check({{1, 2}, {1, 3}, {1, 4}, {1, 5}}, 7);
    check({{100, 1}, {200, 1}, {300, 1}, {400, 1}}, 302);
    check({{1, 10}, {500, 600}}, 510);
    check({{259, 770}, {448, 54}, {926, 667}, {184, 139}, {840, 118}, {577, 469}}, 1859);
    check({{515, 563}, {451, 713}, {537, 709}, {343, 819}, {855, 779}, {457, 60}, {650, 359}, {631, 42}}, 3086);
    check({{20, 10}, {30, 20}, {40, 30}, {50, 40}}, 120);
    check({{50, 60}, {50, 45}, {10, 15}, {90, 80}, {7, 30}, {33, 33}}, 225);

    vector<vector<int>> big;
    for (int i = 0; i < 100; i++)
        big.push_back({(i * 37) % 1000 + 1, (i * 91 + 13) % 1000 + 1});
    check(big, 31626);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
