// ============================================================
// PEHLE YE (har problem pe, 30 sec):
// 1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
// 2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
// 3. Kisi ka LABEL mat lo -> khud dekho: sach me aisa hai?
// 4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
// 5. "X jaisa hai, bas ye badla" laga -> X me jo THI HI NAHI, wo line kya hai? (edge wahin)
// 5b. Code se PEHLE: COPY PE CHALAO, sabse chhota example (2 min)
// 6. Code ke BAAD: us pattern block ki EDGE line + ek chhota dushman-example chalao
// ============================================================
// COURSE SCHEDULE                                          (LC-207) — REDO_2
// ============================================================
// numCourses courses hain (0 .. numCourses-1).
// prerequisites[i] = {a, b} matlab: course a lene se PEHLE course b karna zaroori.
// RETURN: kya SAARE courses poore kar sakte? (true / false)
//
// ---- TEST CASES ----  12 test
//   n=2  [[1,0]]                              -> true
//   n=2  [[1,0],[0,1]]                        -> false
//   n=1  []                                   -> true
//   n=3  [[1,0],[2,1]]                        -> true
//   n=3  [[0,1],[1,2],[2,0]]                  -> false
//   n=4  [[1,0],[2,0],[3,1],[3,2]]            -> true
//   n=2  []                                   -> true
//   n=5  [[1,0],[2,1],[3,2],[4,3]]            -> true
//   n=3  [[1,0],[1,2],[0,2]]                  -> true
//   n=4  [[0,1],[1,2],[2,3],[3,1]]            -> false
//   n=1  [[0,0]]                              -> false
//   n=6  [[1,0],[2,1],[4,3],[5,4],[3,5]]      -> false
// ============================================================
#include <bits/stdc++.h>
using namespace std;

bool canFinish(int numCourses, vector<vector<int>> &prerequisites)
{
    unordered_map<int, vector<int>> adj;
    vector<int> indegree(numCourses, 0);
    for (auto &it : prerequisites)
    {
        int u = it[1];
        int v = it[0];
        adj[u].push_back(v);
        indegree[v]++;
    }

    queue<int> q;
    for (int i = 0; i < numCourses; i++)
    {
        if (indegree[i] == 0)
        {
            q.push(i);
        }
    }

    vector<int> ans;
    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        ans.push_back(node);

        for (auto &it : adj[node])
        {
            indegree[it]--;
            if (indegree[it] == 0)
            {
                q.push(it);
            }
        }
    }
    return numCourses == ans.size();
}

// ---------------- TESTS (inhe mat chhedna) ----------------
int main()
{
    vector<tuple<int, vector<vector<int>>, bool>> tests = {
        {2, {{1, 0}}, true},
        {2, {{1, 0}, {0, 1}}, false},
        {1, {}, true},
        {3, {{1, 0}, {2, 1}}, true},
        {3, {{0, 1}, {1, 2}, {2, 0}}, false},
        {4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}, true},
        {2, {}, true},
        {5, {{1, 0}, {2, 1}, {3, 2}, {4, 3}}, true},
        {3, {{1, 0}, {1, 2}, {0, 2}}, true},
        {4, {{0, 1}, {1, 2}, {2, 3}, {3, 1}}, false},
        {1, {{0, 0}}, false},
        {6, {{1, 0}, {2, 1}, {4, 3}, {5, 4}, {3, 5}}, false},
    };
    int pass = 0, i = 1;
    for (auto &[n, pre, want] : tests)
    {
        bool got = canFinish(n, pre);
        bool ok = (got == want);
        pass += ok;
        cout << "Test " << i++ << ": " << (ok ? "PASS" : "FAIL") << "   (aaya " << got << ", chahiye " << want << ")\n";
    }
    cout << "\n"
         << pass << "/" << tests.size() << " pass\n";
}
