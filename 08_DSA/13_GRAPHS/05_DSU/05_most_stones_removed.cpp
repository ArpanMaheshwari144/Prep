// Pattern nahi aa raha? Array likho. Kaun jawab me aaya, kaun nahi?
// ============================================================
// MOST STONES REMOVED   (LC-947, NAYA)
// ============================================================
// Zameen pe n patthar rakhe hain, ek jagah pe ek hi patthar.
//     stones[i] = {row, col}
//
// Ek patthar tabhi hata sakte ho jab USI ROW ya USI COLUMN me koi aur patthar abhi bacha ho.
//
// Zyada se zyada kitne patthar hata sakte ho?
//
// 1 <= stones.size() <= 1000
// 0 <= row, col <= 10000
//
// Example 1:  stones = [[0,0],[0,1],[1,0],[1,2],[2,1],[2,2]]   ->  5
//             sahi order me hatao to aakhir me ek hi bachta hai
//
// Example 2:  stones = [[0,0],[0,2],[1,1],[2,0],[2,2]]   ->  3
//             [1,1] ki row aur column me koi aur nahi, wo kabhi nahi hatega
//
// Example 3:  stones = [[0,0]]   ->  0
//
// Tests: 12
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

int removeStones(vector<vector<int>> &stones)
{
    int n = stones.size();

    int maxRow = 0;
    int maxCol = 0;
    for (auto &it : stones)
    {
        maxRow = max(maxRow, it[0]);
        maxCol = max(maxCol, it[1]);
    }

    DSU ds(maxRow + maxCol + 1);
    unordered_map<int, int> mp;
    for (auto &it : stones)
    {
        int nodeRow = it[0];
        int nodeCol = it[1] + maxRow + 1;

        ds.unite(nodeRow, nodeCol);
        mp[nodeRow] = 1;
        mp[nodeCol] = 1;
    }

    int count = 0;
    for (auto &it : mp)
    {
        if (ds.find(it.first) == it.first)
        {
            count++;
        }
    }
    return n - count;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> stones, int expected)
{
    total++;
    vector<vector<int>> in = stones;
    int got = removeStones(stones);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "   patthar = " << in.size() << "\n";
    if (in.size() <= 20)
    {
        cout << "  ";
        for (auto &s : in)
            cout << "[" << s[0] << "," << s[1] << "] ";
        cout << "\n";
    }
    cout << "  got: " << got << "   expected: " << expected << "\n";
}

int main()
{
    check({{0, 0}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 2}}, 5);
    check({{0, 0}, {0, 2}, {1, 1}, {2, 0}, {2, 2}}, 3);
    check({{0, 0}}, 0);
    check({{0, 0}, {1, 1}, {2, 2}}, 0);
    check({{0, 0}, {0, 5}}, 1);
    check({{3, 4}, {9, 4}, {9, 7}}, 2);
    check({{0, 1}, {1, 0}}, 0);
    check({{0, 1}, {1, 0}, {1, 1}}, 2);
    check({{5, 5}, {5, 9}, {2, 2}, {2, 7}, {8, 8}}, 2);
    check({{10000, 10000}, {10000, 0}, {0, 10000}}, 2);
    check({{1, 2}, {3, 4}, {1, 4}, {6, 6}, {7, 6}, {9, 9}}, 3);

    vector<vector<int>> big;
    for (int i = 0; i < 500; i++)
    {
        big.push_back({i, i});
        big.push_back({i, i + 1});
    }
    check(big, 999);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
