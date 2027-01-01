// Pattern nahi aa raha? Array likho. Kaun jawab me aaya, kaun nahi?
// ============================================================
// MINIMUM ARROWS TO BURST BALLOONS   (LC-452, NAYA)
// ============================================================
// Deewar pe gubbaare chipke hain.
//     points[i] = {start, end}  = gubbaara x = start se x = end tak faila hai
//
// Kisi x pe khade hoke seedha upar teer chalao: jo bhi gubbaara us x ko dhakta hai
// (start <= x <= end), wo phoot jaata hai. Teer rukta nahi, upar jaata rehta hai.
//
// Saare gubbaare phodne ke liye KAM SE KAM kitne teer chahiye?
//
// 1 <= points.size() <= 100000
// start aur end poore int ki had tak ja sakte hain (INT_MIN se INT_MAX)
//
// Example 1:  points = [[10,16],[2,8],[1,6],[7,12]]   ->  2
//             x = 6 pe ek teer  ->  [2,8] aur [1,6]
//             x = 11 pe ek teer ->  [10,16] aur [7,12]
//
// Example 2:  points = [[1,2],[3,4],[5,6],[7,8]]   ->  4
// Example 3:  points = [[1,2],[2,3],[3,4],[4,5]]   ->  2
//
// Tests: 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int findMinArrowShots(vector<vector<int>> &points)
{
    int n = points.size();
    sort(begin(points), end(points));

    int count = 1;

    vector<int> prev = points[0];

    for (int i = 1; i < n; i++)
    {
        int currStart = points[i][0];
        int currEnd = points[i][1];

        int prevStart = prev[0];
        int prevEnd = prev[1];

        if (currStart > prevEnd)
        {
            count++;
            prev = points[i];
        }
        else
        {
            prev[0] = max(prevStart, currStart);
            prev[1] = min(prevEnd, currEnd);
        }
    }
    return count;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> points, int expected)
{
    total++;
    vector<vector<int>> in = points;
    int got = findMinArrowShots(points);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "   gubbaare = " << in.size() << "\n";
    if (in.size() <= 20)
    {
        cout << "  ";
        for (auto &p : in)
            cout << "[" << p[0] << "," << p[1] << "] ";
        cout << "\n";
    }
    cout << "  got: " << got << "   expected: " << expected << "\n";
}

int main()
{
    check({{10, 16}, {2, 8}, {1, 6}, {7, 12}}, 2);
    check({{1, 2}, {3, 4}, {5, 6}, {7, 8}}, 4);
    check({{1, 2}, {2, 3}, {3, 4}, {4, 5}}, 2);
    check({{5, 9}}, 1);
    check({{1, 10}, {2, 3}, {4, 5}, {6, 7}}, 3);
    check({{1, 2}, {1, 2}, {1, 2}}, 1);
    check({{-5, -1}, {-3, 2}, {0, 4}}, 2);
    check({{3, 9}, {7, 12}, {3, 8}, {6, 8}, {9, 10}, {2, 9}, {0, 9}, {3, 9}, {0, 6}, {2, 8}}, 2);
    check({{-2147483646, -2147483645}, {2147483646, 2147483647}}, 2);
    check({{INT_MIN, 2147483647}, {0, 1}, {5, 6}}, 2);
    check({{9, 12}, {1, 10}, {4, 11}, {8, 12}, {3, 9}, {6, 9}, {6, 7}}, 2);

    vector<vector<int>> big;
    for (int i = 100000; i >= 1; i--)
        big.push_back({i * 3, i * 3 + 3});
    check(big, 50000);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
