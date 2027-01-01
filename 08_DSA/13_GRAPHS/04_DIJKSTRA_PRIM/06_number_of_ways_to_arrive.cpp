// Pattern nahi aa raha? Array likho. Kaun jawab me aaya, kaun nahi?
// ============================================================
// NUMBER OF WAYS TO ARRIVE AT DESTINATION   (LC-1976, NAYA)
// ============================================================
// Sheher me n chauraahe hain, 0 se n - 1. Sadak DONO TARAF chalti hai.
//     roads[i] = {u, v, time}  = u aur v ke beech ki sadak, itne minute
//
// Tujhe 0 se n - 1 tak KAM SE KAM time me pahunchna hai.
// Batao, us sabse kam time me pahunchne ke KITNE alag raaste hain.
// Jawab bada ho sakta hai, % 1000000007 karke lautao.
//
// 1 <= n <= 200
// 1 <= time <= 1000000000
// Do chauraahon ke beech zyada se zyada ek sadak. Har jagah se har jagah pahuncha ja sakta hai.
//
// Example 1:  n = 7
//             roads = [[0,6,7],[0,1,2],[1,2,3],[1,3,3],[6,3,3],
//                      [3,5,1],[6,5,1],[2,5,1],[0,4,5],[4,6,2]]
//             ->  4
//             sabse kam time 7 minute, itne me chaar raaste:
//             0 6   |   0 4 6   |   0 1 2 5 6   |   0 1 3 5 6
//
// Example 2:  n = 2   roads = [[1,0,10]]   ->  1
//
// Tests: 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int countPaths(int n, vector<vector<int>> &roads)
{
    long long mod = (int)1e9 + 7;
    unordered_map<int, vector<pair<int, int>>> adj;
    for (auto &it : roads)
    {
        int u = it[0];
        int v = it[1];
        int w = it[2];

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
    vector<long long> dist(n, LLONG_MAX);
    vector<long long> ways(n, 0);
    dist[0] = 0;
    ways[0] = 1;
    pq.push({0, 0}); // {distance, node}

    while (!pq.empty())
    {
        long long wt = pq.top().first;
        long long node = pq.top().second;
        pq.pop();

        for (auto &it : adj[node])
        {
            if (wt + it.second < dist[it.first])
            {
                dist[it.first] = wt + it.second;
                ways[it.first] = ways[node];
                pq.push({wt + it.second, it.first});
            }
            else if (wt + it.second == dist[it.first])
            {
                ways[it.first] = (ways[it.first] + ways[node]) % mod;
            }
        }
    }
    return ways[n - 1];
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(int n, vector<vector<int>> roads, int expected)
{
    total++;
    vector<vector<int>> in = roads;
    int got = countPaths(n, roads);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "   n = " << n << "\n";
    if (in.size() <= 20)
    {
        for (auto &r : in)
            cout << "  " << r[0] << " - " << r[1] << "   " << r[2] << " minute\n";
    }
    cout << "  got: " << got << "   expected: " << expected << "\n";
}

int main()
{
    check(7, {{0, 6, 7}, {0, 1, 2}, {1, 2, 3}, {1, 3, 3}, {6, 3, 3}, {3, 5, 1}, {6, 5, 1}, {2, 5, 1}, {0, 4, 5}, {4, 6, 2}}, 4);
    check(2, {{1, 0, 10}}, 1);
    check(1, {}, 1);
    check(3, {{0, 1, 1}, {1, 2, 1}, {0, 2, 2}}, 2);
    check(3, {{0, 1, 1}, {1, 2, 1}, {0, 2, 1}}, 1);
    check(4, {{0, 1, 1}, {0, 2, 1}, {1, 3, 1}, {2, 3, 1}}, 2);
    check(4, {{0, 1, 5}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}}, 1);
    check(5, {{0, 1, 1}, {0, 2, 1}, {1, 3, 1}, {2, 3, 1}, {3, 4, 7}}, 2);
    check(6, {{0, 1, 1000000000}, {1, 2, 1000000000}, {2, 3, 1000000000}, {3, 4, 1000000000}, {4, 5, 1000000000}}, 1);
    check(5, {{0, 1, 2}, {0, 2, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 3}, {3, 4, 1}, {2, 4, 4}}, 5);
    check(6, {{0, 1, 1000000000}, {0, 2, 1000000000}, {1, 3, 1000000000}, {2, 3, 1000000000}, {3, 4, 1000000000}, {3, 5, 1000000000}, {4, 5, 1000000000}}, 2);

    vector<vector<int>> big;
    int m = 0;
    for (int i = 0; i < 33; i++)
    {
        big.push_back({m, m + 1, 1});
        big.push_back({m, m + 2, 1});
        big.push_back({m + 1, m + 3, 1});
        big.push_back({m + 2, m + 3, 1});
        m += 3;
    }
    check(m + 1, big, 589934536);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
