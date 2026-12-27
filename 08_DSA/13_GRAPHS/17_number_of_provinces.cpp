// ============================================================
// NUMBER OF PROVINCES   (LC-547 — NAYA)
// ============================================================
// n shehar hain (0 se n-1). isConnected ek n x n ka table hai:
//   isConnected[i][j] = 1   ->  shehar i aur j seedhe jude hain
//   isConnected[i][j] = 0   ->  seedhe nahi jude
//
// a, b se juda ho aur b, c se, to a, b, c teeno EK province.
// Kul kitne province hain?
//
// 1 <= n <= 200
// isConnected[i][i] = 1  (har shehar khud se juda)
// isConnected[i][j] = isConnected[j][i]
//
// Example 1:            Example 2:
//      0 1 2                 0 1 2
//   0  1 1 0              0  1 0 0
//   1  1 1 0              1  0 1 0
//   2  0 0 1              2  0 0 1
//   -> 2                  -> 3
//
// Tests: 12  (12va = 200 shehar)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

class DSU
{
public:
    vector<int> parent, rnk;
    DSU(int n)
    {
        parent.resize(n);
        rnk.assign(n, 0);
        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
        }
    }

    int find(int x)
    {
        if (x == parent[x])
        {
            return x;
        }
        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y)
    {
        int u_x = find(x);
        int u_y = find(y);

        if (rnk[u_x] < rnk[u_y])
        {
            parent[u_x] = u_y;
        }
        else if (rnk[u_y] < rnk[u_x])
        {
            parent[u_y] = u_x;
        }
        else
        {
            parent[u_y] = u_x;
            rnk[u_x]++;
        }
    }
};

int findCircleNum(vector<vector<int>> &isConnected)
{
    int n = isConnected.size();
    DSU dsu(n);
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (isConnected[i][j] == 1)
                dsu.unite(i, j);
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (dsu.find(i) == i)
            count++;
    }
    return count;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> isConnected, int expected)
{
    total++;
    vector<vector<int>> in = isConnected;
    int got = findCircleNum(isConnected);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n";
        for (int i = 0; i < (int)in.size() && in.size() <= 10; i++)
        {
            cout << "    ";
            for (int x : in[i])
                cout << x << " ";
            cout << "\n";
        }
        cout << "  got:      " << got << "\n  expected: " << expected << "\n";
    }
}

int main()
{
    check({{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}, 2);
    check({{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, 3);
    check({{1}}, 1);
    check({{1, 1}, {1, 1}}, 1);
    check({{1, 0}, {0, 1}}, 2);
    check({{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, 1);
    check({{1, 0, 0, 1}, {0, 1, 1, 0}, {0, 1, 1, 1}, {1, 0, 1, 1}}, 1);
    check({{1, 0, 1, 0}, {0, 1, 0, 1}, {1, 0, 1, 0}, {0, 1, 0, 1}}, 2);
    check({{1, 1, 0, 0, 0}, {1, 1, 1, 0, 0}, {0, 1, 1, 0, 0}, {0, 0, 0, 1, 1}, {0, 0, 0, 1, 1}}, 2);
    check({{1, 0, 0, 0, 1}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 0, 1, 0}, {1, 0, 0, 0, 1}}, 4);
    check({{1, 1, 0, 0, 0, 0}, {1, 1, 0, 1, 0, 0}, {0, 0, 1, 1, 0, 0}, {0, 1, 1, 1, 0, 0}, {0, 0, 0, 0, 1, 1}, {0, 0, 0, 0, 1, 1}}, 2);

    int n = 200;
    vector<vector<int>> big(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
    {
        big[i][i] = 1;
        if (i + 4 < n)
            big[i][i + 4] = big[i + 4][i] = 1;
    }
    check(big, 4);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
