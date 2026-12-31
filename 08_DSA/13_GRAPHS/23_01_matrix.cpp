// ============================================================
// 01 MATRIX   (LC-542, NAYA)
// ============================================================
// Ek grid hai, har khaane me 0 ya 1.
//
// Har khaane ke liye batao: sabse PAAS wala 0 kitne kadam door hai?
// Ek kadam = upar, neeche, left ya right (tircha nahi).
// Jo khaana khud 0 hai, uska jawab 0.
//
// Utni hi badi grid lautao, har khaane me uska distance.
//
// 1 <= m, n,   m * n <= 10000
// grid me kam se kam ek 0 zaroor hai
//
// Example 1:  0 0 0          0 0 0
//             0 1 0    ->    0 1 0
//             0 0 0          0 0 0
//
// Example 2:  0 0 0          0 0 0
//             0 1 0    ->    0 1 0
//             1 1 1          1 2 1
//             neeche beech wala 1: sabse paas ka 0 do kadam door
//
// Tests: 12  (aakhri 100 x 100)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> updateMatrix(vector<vector<int>> &mat)
{
    int n = mat.size();
    int m = mat[0].size();

    vector<vector<int>> dist(n, vector<int>(m, 0));
    vector<vector<int>> vis(n, vector<int>(m, 0));
    queue<pair<pair<int, int>, int>> q;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (mat[i][j] == 0)
            {
                q.push({{i, j}, 0});
                vis[i][j] = 1;
            }
        }
    }

    vector<vector<int>> dirs = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
    while (!q.empty())
    {
        auto &it = q.front();
        int row = it.first.first;
        int col = it.first.second;
        int steps = it.second;
        q.pop();

        dist[row][col] = steps;

        for (auto &it : dirs)
        {
            int newRow = row + it[0];
            int newCol = col + it[1];
            if (newRow >= 0 && newRow < n && newCol >= 0 && newCol < m && vis[newRow][newCol] == 0)
            {
                q.push({{newRow, newCol}, steps + 1});
                vis[newRow][newCol] = 1;
            }
        }
    }
    return dist;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void show(string name, const vector<vector<int>> &a)
{
    cout << "  " << name << "\n";
    for (auto &row : a)
    {
        cout << "    ";
        for (int x : row)
            cout << x << " ";
        cout << "\n";
    }
}

void check(vector<vector<int>> mat, vector<vector<int>> expected)
{
    total++;
    vector<vector<int>> in = mat;
    vector<vector<int>> got = updateMatrix(mat);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n";
    if (in.size() > 10)
    {
        cout << "  " << in.size() << " x " << in[0].size() << " grid\n";
        return;
    }
    show("grid:", in);
    show("got:", got);
    show("expected:", expected);
}

int main()
{
    check({{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}, {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}});
    check({{0, 0, 0}, {0, 1, 0}, {1, 1, 1}}, {{0, 0, 0}, {0, 1, 0}, {1, 2, 1}});
    check({{0}}, {{0}});
    check({{0, 1}}, {{0, 1}});
    check({{1, 1, 1, 0}}, {{3, 2, 1, 0}});
    check({{0}, {1}, {1}}, {{0}, {1}, {2}});
    check({{0, 1, 1}, {1, 1, 1}, {1, 1, 1}}, {{0, 1, 2}, {1, 2, 3}, {2, 3, 4}});
    check({{1, 1, 1}, {1, 0, 1}, {1, 1, 1}}, {{2, 1, 2}, {1, 0, 1}, {2, 1, 2}});
    check({{0, 1, 1, 1, 0}}, {{0, 1, 2, 1, 0}});
    check({{0, 1, 1}, {1, 1, 1}, {1, 1, 0}}, {{0, 1, 2}, {1, 2, 1}, {2, 1, 0}});
    check({{0, 0}, {0, 0}}, {{0, 0}, {0, 0}});

    int n = 100;
    vector<vector<int>> big(n, vector<int>(n, 1)), ans(n, vector<int>(n));
    big[0][0] = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            ans[i][j] = i + j;
    check(big, ans);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
