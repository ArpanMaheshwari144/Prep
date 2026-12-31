// ============================================================
// PATH WITH MINIMUM EFFORT   (LC-1631, NAYA)
// ============================================================
// Pahaadi ilaaka hai, ek grid. heights[r][c] = us jagah ki oonchai.
// Tu upar-left (0, 0) pe khada hai, neeche-right (n-1, m-1) pe jaana hai.
// Ek kadam me upar, neeche, left, right.
//
// Ek kadam ki MEHNAT  = dono jagah ki oonchai ka farak (abs).
// Poore raaste ki mehnat = us raaste ka SABSE BADA ek kadam. (jod nahi)
//
// Wo raasta chuno jiski mehnat sabse kam ho. Wo mehnat lautao.
//
// 1 <= n, m <= 100,   1 <= heights[r][c] <= 1000000
//
// Example 1:      1 2 2
//                 3 8 2
//                 5 3 5       ->  2      1, 3, 5, 3, 5  ke kadam: 2 2 2 2
//
// Example 2:      1 2 3
//                 3 8 4
//                 5 3 5       ->  1      1, 2, 3, 4, 5  ke kadam: 1 1 1 1
//
// Tests: 12  (aakhri 100 x 100)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int minimumEffortPath(vector<vector<int>> &heights)
{
    int n = heights.size();
    int m = heights[0].size();

    // {diff, row, col}
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    vector<vector<int>> dist(n, vector<int>(m, 1e9));
    dist[0][0] = 0;
    pq.push({0, {0, 0}}); // {distance, row, col}

    vector<vector<int>> dirs = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
    while (!pq.empty())
    {
        int diff = pq.top().first;
        int row = pq.top().second.first;
        int col = pq.top().second.second;
        pq.pop();

        if (row == n - 1 && col == m - 1)
            return diff;

        for (auto &it : dirs)
        {
            int newRow = row + it[0];
            int newCol = col + it[1];
            if (newRow >= 0 && newRow < n && newCol >= 0 && newCol < m)
            {
                int newEffort = max(abs(heights[newRow][newCol] - heights[row][col]), diff); // new
                if (newEffort < dist[newRow][newCol])
                {
                    dist[newRow][newCol] = newEffort;
                    pq.push({newEffort, {newRow, newCol}});
                }
            }
        }
    }
    return 0;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> heights, int expected)
{
    total++;
    vector<vector<int>> in = heights;
    int got = minimumEffortPath(heights);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n";
    if (in.size() <= 10)
        for (auto &row : in)
        {
            cout << "    ";
            for (int x : row)
                cout << x << " ";
            cout << "\n";
        }
    else
        cout << "    " << in.size() << " x " << in[0].size() << " grid\n";
    cout << "  got:      " << got << "\n  expected: " << expected << "\n";
}

int main()
{
    check({{1, 2, 2}, {3, 8, 2}, {5, 3, 5}}, 2);
    check({{1, 2, 3}, {3, 8, 4}, {5, 3, 5}}, 1);
    check({{1, 2, 1, 1, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 1, 1, 2, 1}}, 0);
    check({{7}}, 0);
    check({{1, 10}}, 9);
    check({{5}, {1}, {4}}, 4);
    check({{3, 3}, {3, 3}}, 0);
    check({{1, 9}, {5, 6}}, 4);
    check({{1, 3, 5, 7}, {9, 9, 9, 8}, {9, 9, 9, 9}}, 2);
    check({{10, 1, 1}, {10, 9, 1}, {10, 10, 1}}, 8);
    check({{1, 1000000, 1}, {1, 1000000, 1}, {1, 1, 1}}, 0);

    int n = 100;
    vector<vector<int>> big(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            big[i][j] = (i * 37 + j * 91 + i * j * 13) % 1000 + 1;
    check(big, 622);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
