// ============================================================
// REDUNDANT CONNECTION   (LC-684, NAYA)
// ============================================================
// n gaon hain, naam 1 se n. Sadkein ek-ek karke banti gayi,
// edges me usi kram me likhi hain: [a, b] = a aur b ke beech sadak.
//
// Saare gaon jodne ko n - 1 sadkein kaafi thi, par n ban gayi.
// Yaani EK sadak faltu hai: use hata do tab bhi sab jude rahenge.
//
// Wo faltu sadak lautao. Ek se zyada ho sakti hon to wo jo
// list me sabse BAAD me aayi.
//
// 3 <= n <= 1000,  edges.size() == n
// ek hi sadak do baar nahi, gaon khud se juda nahi
//
// Example 1:  [1,2] [1,3] [2,3]                 ->  [2,3]
// Example 2:  [1,2] [2,3] [3,4] [1,4] [1,5]     ->  [1,4]
//
// Tests: 11  (aakhri do = 1000 gaon)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

class DSU
{
public:
    vector<int> parent, rnk;
    DSU(int n)
    {
        parent.resize(n + 1);
        rnk.assign(n + 1, 0);
        for (int i = 1; i <= n; i++)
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

vector<int> findRedundantConnection(vector<vector<int>> &edges)
{
    int n = edges.size();
    DSU dsu(n);
    for (auto &it : edges)
    {
        if (dsu.find(it[0]) == dsu.find(it[1]))
        {
            return it;
        }
        dsu.unite(it[0], it[1]);
    }
    return {};
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> edges, vector<int> expected)
{
    total++;
    vector<vector<int>> in = edges;
    vector<int> got = findRedundantConnection(edges);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n  edges:    ";
    if (in.size() <= 12)
        for (auto &e : in)
            cout << "[" << e[0] << "," << e[1] << "] ";
    else
        cout << in.size() << " sadkein";
    cout << "\n  got:      [";
    for (int i = 0; i < (int)got.size(); i++)
        cout << (i ? "," : "") << got[i];
    cout << "]\n  expected: [" << expected[0] << "," << expected[1] << "]\n";
}

int main()
{
    check({{1, 2}, {1, 3}, {2, 3}}, {2, 3});
    check({{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}}, {1, 4});
    check({{2, 3}, {1, 2}, {1, 3}}, {1, 3});
    check({{1, 2}, {3, 4}, {2, 3}, {1, 4}}, {1, 4});
    check({{1, 3}, {3, 4}, {1, 4}, {2, 4}}, {1, 4});
    check({{1, 2}, {3, 4}, {5, 6}, {2, 3}, {4, 5}, {1, 6}}, {1, 6});
    check({{1, 2}, {1, 3}, {1, 4}, {1, 5}, {3, 5}}, {3, 5});
    check({{4, 5}, {3, 4}, {3, 5}, {1, 2}, {2, 3}}, {3, 5});
    check({{3, 7}, {1, 4}, {2, 6}, {4, 7}, {1, 3}, {5, 6}, {5, 7}}, {1, 3});

    int n = 1000;
    vector<vector<int>> line;
    for (int i = 1; i < n; i++)
        line.push_back({i, i + 1});
    line.push_back({1, n});
    check(line, {1, n});

    vector<vector<int>> tara = {{1, 2}, {1, 3}, {2, 3}};
    for (int i = 4; i <= n; i++)
        tara.push_back({1, i});
    check(tara, {2, 3});

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
