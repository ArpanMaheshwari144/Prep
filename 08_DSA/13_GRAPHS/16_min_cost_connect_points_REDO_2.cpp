// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY PE (code se PEHLE, chat me teen line):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
// ============================================================
// MIN COST TO CONNECT ALL POINTS   (LC-1584 — REDO_2, 21-Dec; pehle ~5 min khud yaad, phir sheet)
// ============================================================
// 2D plane pe points diye hain: points[i] = [xi, yi].
// Do points [xi, yi] aur [xj, yj] ko jodne ki cost = Manhattan distance
//   = |xi - xj| + |yi - yj|
// Saare points ko jodne ki MINIMUM cost lautao.
// "Jude hue" = har do points ke beech EK hi raasta ho (beech me cycle nahi).
//
// Example 1:  points = [[0,0],[2,2],[3,10],[5,2],[7,0]]   ->   20
// Example 2:  points = [[3,12],[-2,5],[-4,1]]             ->   18
//
// Constraints (LC): 1 <= n <= 1000, -10^6 <= xi, yi <= 10^6, saare points alag
//   (test 8 me do points same rakhe hain, cost 0 se jude)
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 10
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int dijkstra(int n, vector<vector<pair<int, int>>> &adj)
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<bool> vis(n, false);
    pq.push({0, 0}); // {distance, node}
    int sum = 0;
    while (!pq.empty())
    {
        int wt = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if(vis[node])
        {
            continue;
        }

        vis[node] = true;
        sum += wt;

        for (auto &it : adj[node])
        {
            int ngbrNode = it.first;
            int ngbrWt = it.second;
            if (vis[ngbrNode] == false)
            {
                pq.push({ngbrWt, ngbrNode});
            }
        }
    }
    return sum;
}

int minCostConnectPoints(vector<vector<int>> &points)
{
    int n = points.size();
    vector<vector<pair<int, int>>> adj(n);

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            int x1 = points[i][0];
            int y1 = points[i][1];

            int x2 = points[j][0];
            int y2 = points[j][1];

            int d = abs(x1 - x2) + abs(y1 - y2);

            adj[i].push_back({j, d});
            adj[j].push_back({i, d});
        }
    }

    return dijkstra(n, adj);
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> points, int expected)
{
    total++;
    int got = minCostConnectPoints(points);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "   got: " << got << "   expected: " << expected << "\n";
    }
}

int main()
{
    check({{0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0}}, 20);
    check({{3, 12}, {-2, 5}, {-4, 1}}, 18);
    check({{0, 0}}, 0);
    check({{0, 0}, {1, 1}}, 2);
    check({{-1000000, -1000000}, {1000000, 1000000}}, 4000000);
    check({{0, 0}, {1, 0}, {2, 0}, {3, 0}}, 3);
    check({{0, 0}, {0, 1}, {1, 0}, {1, 1}}, 3);
    check({{2, 3}, {2, 3}, {5, 5}}, 5);
    check({{0, 0}, {10, 0}, {0, 10}, {10, 10}, {5, 5}}, 40);
    check({{1, 7}, {-3, 4}, {8, -2}, {0, 0}, {6, 6}, {-5, -5}}, 40);
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
