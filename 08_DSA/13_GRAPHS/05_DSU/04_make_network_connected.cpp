// ============================================================
// NUMBER OF OPERATIONS TO MAKE NETWORK CONNECTED   (LC-1319, NAYA)
// ============================================================
// Office me n computer hain, naam 0 se n - 1.
// connections[i] = [a, b]  ->  a aur b ke beech ek taar.
//
// Ek baar me: koi ek laga hua taar nikaalo aur use kinhi do
// computer ke beech laga do jo jude nahi hain.
// Naya taar kharid nahi sakte.
//
// Saare computer jud jaayein, iske liye kam se kam kitni baar?
// Ho hi na sake to -1.
//
// 1 <= n <= 100000,   connections.size() <= 100000
// do computer ke beech zyada se zyada ek taar
//
// Example 1:  n = 4,  [0,1] [0,2] [1,2]                    ->   1
// Example 2:  n = 6,  [0,1] [0,2] [0,3] [1,2] [1,3]        ->   2
// Example 3:  n = 6,  [0,1] [0,2] [0,3] [1,2]              ->  -1
//
// Tests: 13  (aakhri do = 1 lakh computer)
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

int makeConnected(int n, vector<vector<int>> &connections)
{
    DSU dsu(n);
    int countExtra = 0, count = 0;
    for (auto &it : connections)
    {
        if (dsu.find(it[0]) == dsu.find(it[1]))
        {
            countExtra++;
        }
        dsu.unite(it[0], it[1]);
    }

    for (int i = 0; i < n; i++)
    {
        if (dsu.find(i) == i)
            count++;
    }

    int ans = count - 1; // leader-1
    if (countExtra >= ans)
    {
        return ans;
    }
    return -1;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(int n, vector<vector<int>> connections, int expected)
{
    total++;
    vector<vector<int>> in = connections;
    int got = makeConnected(n, connections);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n  n = " << n << ",  taar: ";
    if (in.size() <= 12)
        for (auto &e : in)
            cout << "[" << e[0] << "," << e[1] << "] ";
    else
        cout << in.size();
    cout << "\n  got:      " << got << "\n  expected: " << expected << "\n";
}

int main()
{
    check(4, {{0, 1}, {0, 2}, {1, 2}}, 1);
    check(6, {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}}, 2);
    check(6, {{0, 1}, {0, 2}, {0, 3}, {1, 2}}, -1);
    check(1, {}, 0);
    check(2, {}, -1);
    check(2, {{0, 1}}, 0);
    check(3, {{0, 1}, {1, 2}}, 0);
    check(3, {{0, 1}, {1, 2}, {0, 2}}, 0);
    check(5, {{0, 1}, {0, 2}, {3, 4}, {2, 3}}, 0);
    check(6, {{0, 1}, {1, 2}, {0, 2}, {3, 4}, {4, 5}, {3, 5}}, 1);
    check(7, {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}}, 3);

    int n = 100000;
    vector<vector<int>> line;
    for (int i = 0; i + 1 < n; i++)
        line.push_back({i, i + 1});
    check(n, line, 0);

    vector<vector<int>> teen;
    for (int i = 0; i + 2 < 99999; i += 3)
    {
        teen.push_back({i, i + 1});
        teen.push_back({i + 1, i + 2});
        teen.push_back({i, i + 2});
    }
    check(n, teen, 33333);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
