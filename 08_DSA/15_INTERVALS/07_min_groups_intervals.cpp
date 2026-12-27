// ============================================================
// DIVIDE INTERVALS INTO MINIMUM NUMBER OF GROUPS   (LC-2406 — NAYA)
// JOD: Meeting Rooms II ka bhai
// ============================================================
// intervals[i] = [left, right]. Dono sire interval me SHAAMIL hain.
// Saare intervals ko group me baanto, har interval ek hi group me jaaye.
// Shart: ek group ke do interval aapas me takraayein nahi.
// Do interval takraate hain agar unme ek bhi number common ho
//   (jaise [1,5] aur [5,8] me 5 common hai, to takraate hain).
//
// KAM SE KAM kitne group chahiye?
//
// 1 <= n <= 10^5,   1 <= left <= right <= 10^6
//
// Example 1:  [[5,10],[6,8],[1,5],[2,3],[1,10]]   ->   3
// Example 2:  [[1,3],[5,6],[8,10],[11,13]]        ->   1
//
// Tests: 12  (12va = 1 lakh interval)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int minGroups(vector<vector<int>> &intervals)
{
    map<int, int> mp;
    int n = intervals.size();
    for (auto &it : intervals)
    {
        int start = it[0];
        int end = it[1];

        mp[start]++;
        mp[end + 1]--;
    }

    int overlap = 0, maxOverlap = 0;
    for (auto &it : mp)
    {
        overlap += it.second;
        if (overlap > maxOverlap)
        {
            maxOverlap = overlap;
        }
    }
    return maxOverlap;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> intervals, int expected)
{
    total++;
    vector<vector<int>> in = intervals;
    int got = minGroups(intervals);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  input:    ";
        for (int i = 0; i < (int)in.size() && i < 10; i++)
            cout << "[" << in[i][0] << "," << in[i][1] << "] ";
        cout << (in.size() > 10 ? "..." : "")
             << "\n  got:      " << got << "\n  expected: " << expected << "\n";
    }
}

int main()
{
    check({{5, 10}, {6, 8}, {1, 5}, {2, 3}, {1, 10}}, 3);
    check({{1, 3}, {5, 6}, {8, 10}, {11, 13}}, 1);
    check({{1, 1}}, 1);
    check({{1, 5}, {5, 8}}, 2);
    check({{1, 4}, {5, 8}}, 1);
    check({{2, 2}, {2, 2}, {2, 2}}, 3);
    check({{1, 10}, {2, 9}, {3, 8}, {4, 7}}, 4);
    check({{1, 2}, {2, 3}, {3, 4}, {4, 5}}, 2);
    check({{8, 9}, {1, 3}, {3, 6}, {6, 8}}, 2);
    check({{1, 1000000}, {1000000, 1000000}, {1, 1}}, 2);
    check({{1, 3}, {4, 6}, {2, 5}, {7, 9}, {6, 7}}, 2);

    vector<vector<int>> big;
    for (int i = 1; i <= 100000; i++)
        big.push_back({i, min(1000000, i + 499)});
    check(big, 500);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
