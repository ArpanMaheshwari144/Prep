// ============================================================
// NETWORK DELAY TIME   (LC-743, NAYA)
// ============================================================
// n computer hain, 1 se n. Unke beech taar EK TARFA hain.
//     times[i] = {u, v, w}  = u se v tak signal pahunchne me w second
//
// Computer k se ek signal chhoda. Signal ek saath har taar pe aage badhta hai.
//
// Kitne second me SAARE n computer tak signal pahunch jaayega?
// Koi ek bhi computer aisa ho jahan signal kabhi na pahunche -> -1.
//
// 1 <= k <= n <= 100
// 1 <= times.size() <= 6000
// 0 <= w <= 100
//
// Example 1:  times = [[2,1,1],[2,3,1],[3,4,1]]   n = 4   k = 2
//             ->  2
//             computer 1 pe 1 second me, 3 pe 1 second me, 4 pe 2 second me
//
// Example 2:  times = [[1,2,1]]   n = 2   k = 1   ->  1
// Example 3:  times = [[1,2,1]]   n = 2   k = 2   ->  -1
//
// Tests: 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int networkDelayTime(vector<vector<int>> &times, int n, int k)
{
    unordered_map<int, vector<pair<int, int>>> adj;
    for (auto &it : times)
    {
        int u = it[0];
        int v = it[1];
        int w = it[2];

        adj[u].push_back({v, w});
    }

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> dist(n + 1, 1e9); // n starts from 1
    dist[k] = 0;
    pq.push({0, k});

    while (!pq.empty())
    {
        int wt = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (wt > dist[node])
            continue;

        for (auto &it : adj[node])
        {
            if (wt + it.second < dist[it.first])
            {
                dist[it.first] = wt + it.second;
                pq.push({wt + it.second, it.first});
            }
        }
    }

    int ans = INT_MIN;
    for (int i = 1; i <= n; i++)
    {
        ans = max(ans, dist[i]);
    }
    return ans == 1e9 ? -1 : ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> times, int n, int k, int expected)
{
    total++;
    vector<vector<int>> in = times;
    int got = networkDelayTime(times, n, k);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "   n = " << n << "  k = " << k << "\n";
    if (in.size() <= 20)
    {
        for (auto &t : in)
            cout << "  " << t[0] << " -> " << t[1] << "   " << t[2] << " second\n";
    }
    cout << "  got: " << got << "   expected: " << expected << "\n";
}

int main()
{
    check({{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2, 2);
    check({{1, 2, 1}}, 2, 1, 1);
    check({{1, 2, 1}}, 2, 2, -1);
    check({{1, 2, 1}, {2, 3, 2}, {1, 3, 4}}, 3, 1, 3);
    check({{1, 2, 1}, {2, 3, 7}, {1, 3, 4}, {2, 1, 2}}, 3, 1, 4);
    check({{1, 2, 5}, {1, 3, 2}, {3, 2, 1}, {2, 4, 3}, {3, 4, 9}}, 4, 1, 6);
    check({{1, 2, 0}, {2, 3, 0}}, 3, 1, 0);
    check({{1, 2, 3}, {3, 4, 1}}, 4, 1, -1);
    check({{1, 2, 10}, {1, 2, 4}, {2, 1, 1}}, 2, 1, 4);
    check({{3, 1, 8}, {3, 2, 2}, {2, 1, 3}, {1, 4, 1}, {2, 4, 10}}, 4, 3, 6);
    check({{4, 1, 6}, {4, 2, 1}, {2, 3, 1}, {3, 1, 1}, {1, 5, 2}}, 5, 4, 5);

    vector<vector<int>> big;
    int n = 100;
    for (int i = 1; i < n; i++)
        big.push_back({i, i + 1, 1});
    for (int i = 1; i <= n; i++)
        for (int j = i + 2; j <= n && (int)big.size() < 6000; j++)
            big.push_back({i, j, 100});
    check(big, n, 1, 99);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
