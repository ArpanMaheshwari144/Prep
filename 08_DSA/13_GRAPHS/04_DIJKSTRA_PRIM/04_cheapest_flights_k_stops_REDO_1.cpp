// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// CHEAPEST FLIGHTS WITHIN K STOPS   (LC-787 — REDO_1, khaali page)
// ============================================================
// n shehar (0 se n-1). flights[i] = {from, to, price} = from se to tak ek seedhi flight, itne ki (ek taraf).
// src se dst jaana hai, beech me ZYADA SE ZYADA k stop (beech ke shehar) chalenge.
// Sabse SASTA kiraya lautao. Aisa koi raasta nahi -> -1.
//
//   n=4, flights = {0->1 100, 1->2 100, 2->0 100, 1->3 600, 2->3 200}, src=0, dst=3, k=1 -> 700
//     kyun: 0->1->3 = 100+600 = 700 (beech me 1 stop).
//           0->1->2->3 = 400 sasta hai, par beech me 2 stop (1, 2) > k=1, isliye nahi chalega.
//   n=3, flights = {0->1 100, 1->2 100, 0->2 500}, src=0, dst=2, k=0 -> 500   (k=0 = sirf seedhi flight)
//
//
// Tests: 11 (neeche main() me, khud PASS/FAIL batayega)
// ============================================================
// COPY GATE (code se PEHLE chat me teen line):
//   1. chhota example + haath ka jawab:
//   2. bada example + haath ka jawab:
//   3. ab tareeka:
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int findCheapestPrice(int n, vector<vector<int>> &flights, int src, int dst, int k)
{
    vector<pair<int, int>> adj[n];
    for (auto &it : flights)
    {
        adj[it[0]].push_back({it[1], it[2]});
    }

    queue<pair<int, pair<int, int>>> q;
    q.push({0, {src, 0}}); // {stops, node, dist}
    vector<int> dist(n, 1e9);
    dist[src] = 0;
    while (!q.empty())
    {
        auto &it = q.front();
        int stops = it.first;
        int node = it.second.first;
        int d = it.second.second;
        q.pop();

        if (stops > k)
        {
            continue;
        }

        for (auto &it : adj[node])
        {
            int v = it.first;
            int vWt = it.second;
            if (d + vWt < dist[v] && stops <= k)
            {
                dist[v] = d + vWt;
                q.push({stops + 1, {v, d + vWt}});
            }
        }
    }
    return dist[dst] == 1e9 ? -1 : dist[dst];
}

// ---------- checker (ise mat chhed) ----------
int passed = 0, total = 0;
void check(int n, vector<vector<int>> flights, int src, int dst, int k, int expected)
{
    total++;
    int got = findCheapestPrice(n, flights, src, dst, k);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check(4, {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}}, 0, 3, 1, 700);
    check(3, {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}}, 0, 2, 1, 200);
    check(3, {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}}, 0, 2, 0, 500);
    check(3, {{0, 1, 100}, {1, 2, 100}}, 0, 2, 0, -1);
    check(2, {{0, 1, 5}}, 0, 1, 0, 5);
    check(3, {}, 0, 2, 2, -1);
    check(5, {{0, 1, 5}, {1, 2, 5}, {0, 3, 2}, {3, 1, 2}, {1, 4, 1}, {4, 2, 1}}, 0, 2, 2, 7);
    check(4, {{0, 1, 1}, {0, 2, 5}, {1, 2, 1}, {2, 3, 1}}, 0, 3, 1, 6);
    check(4, {{0, 1, 1}, {0, 2, 5}, {1, 2, 1}, {2, 3, 1}}, 0, 3, 2, 3);
    check(5, {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {3, 4, 1}, {0, 4, 10}}, 0, 4, 3, 4);
    check(5, {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {3, 4, 1}, {0, 4, 10}}, 0, 4, 2, 10);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
