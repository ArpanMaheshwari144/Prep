// ============================================================
// FIND EVENTUAL SAFE STATES   (LC-802, NAYA)
// ============================================================
// n jagah hain, 0 se n-1. Raaste EK TARFA hain.
// graph[i] = i se seedha kahan-kahan ja sakte ho.
//
// AAKHRI jagah  = jahan se aage koi raasta nahi.
// SAFE jagah    = wahan se koi bhi raasta pakdo, har baar kisi
//                 aakhri jagah pe hi jaake rukoge.
// (aakhri jagah khud bhi safe hai)
//
// Saari safe jagah lautao, chhote se bade order me.
//
// 1 <= n <= 10000,   kul raaste <= 40000
// graph[i] me i khud bhi ho sakta hai
//
// Example 1:  graph = [[1,2],[2,3],[5],[0],[5],[],[]]
//             0 -> 1, 2
//             1 -> 2, 3
//             2 -> 5
//             3 -> 0
//             4 -> 5
//             5 ->
//             6 ->
//             ->  [2,4,5,6]
//
// Example 2:  graph = [[1,2,3,4],[1,2],[3,4],[0,4],[]]
//             ->  [4]
//
// Tests: 13  (aakhri 10 hazaar jagah)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> eventualSafeNodes(vector<vector<int>> &graph)
{
    int n = graph.size();
    unordered_map<int, vector<int>> adj;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < graph[i].size(); j++)
        {
            adj[i].push_back(graph[i][j]);
        }
    }

    unordered_map<int, vector<int>> adjRev;
    vector<int> indegree(n, 0);
    for (int i = 0; i < n; i++)
    {
        for (auto &it : adj[i])
        {
            adjRev[it].push_back(i);
            indegree[i]++;
        }
    }

    queue<int> q;
    vector<int> ans;
    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
        {
            q.push(i);
        }
    }

    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        ans.push_back(node);
        for (auto &it : adjRev[node])
        {
            indegree[it]--;
            if (indegree[it] == 0)
            {
                q.push(it);
            }
        }
    }
    sort(begin(ans), end(ans));
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void show(string name, const vector<int> &a)
{
    cout << "  " << name;
    for (int x : a)
        cout << x << " ";
    cout << "\n";
}

void check(vector<vector<int>> graph, vector<int> expected)
{
    total++;
    vector<vector<int>> in = graph;
    vector<int> got = eventualSafeNodes(graph);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n";
    if (in.size() > 20)
    {
        cout << "  " << in.size() << " jagah,  got " << got.size() << " safe,  expected " << expected.size() << " safe\n";
        return;
    }
    for (int i = 0; i < (int)in.size(); i++)
        show("  " + to_string(i) + " -> ", in[i]);
    show("got:      ", got);
    show("expected: ", expected);
}

int main()
{
    check({{1, 2}, {2, 3}, {5}, {0}, {5}, {}, {}}, {2, 4, 5, 6});
    check({{1, 2, 3, 4}, {1, 2}, {3, 4}, {0, 4}, {}}, {4});
    check({{}}, {0});
    check({{0}}, {});
    check({{1}, {2}, {}}, {0, 1, 2});
    check({{1}, {0}}, {});
    check({{1}, {2}, {1}, {}}, {3});
    check({{}, {0}, {0, 1}, {2}}, {0, 1, 2, 3});
    check({{1, 2}, {}, {2}}, {1});
    check({{1}, {2}, {3}, {1}, {5}, {}}, {4, 5});
    check({{2}, {2}, {3}, {}, {0, 1}, {4, 5}}, {0, 1, 2, 3, 4});
    check({{}, {}, {}}, {0, 1, 2});

    int n = 10000;
    vector<vector<int>> big(n);
    for (int i = 0; i < n - 1; i++)
        big[i].push_back(i + 1);
    big[4999] = {0};
    big[7000].insert(big[7000].begin(), 0);
    vector<int> safe;
    for (int i = 7001; i < n; i++)
        safe.push_back(i);
    check(big, safe);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
