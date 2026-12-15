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
// PACIFIC ATLANTIC WATER FLOW   (LC-417 — NAYA MAAL, khaali page)
// ============================================================
// m x n grid me har cell ki height di hai.
// PACIFIC samundar grid ke UPAR aur LEFT kinare se lagta hai,
// ATLANTIC samundar grid ke NEECHE aur RIGHT kinare se.
// Baarish ka paani ek cell se padosi cell (upar / neeche / left / right) me tabhi
// beh sakta hai jab padosi ki height <= is cell ki height ho.
// Wo saare cells lautao jahan se paani DONO samundar tak pahunch sake.
// (jawab kisi bhi order me chalega; tests khud sort karke milate hain)
//
//        Pacific ~   ~   ~   ~   ~
//             ~  1   2   2   3  (5) *
//             ~  3   2   3  (4) (4) *
//             ~  2   4  (5)  3   1  *
//             ~ (6) (7)  1   4   5  *
//             ~ (5)  1   1   2   4  *
//                *   *   *   *   *  Atlantic
//
//   jawab: [[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]   (bracket wale)
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//    1. LC example (upar wala)
//    2. [[1]]
//    3. 2 x 2
//    4. saari height same, 3 x 3
//    5. ek hi row
//    6. ek hi column
//    7. beech me gaddha (3 x 3)
//    8. neeche-right ki taraf badhti height
//    9. 9 aur 1 ka chessboard
//   10. bahar oonchi deewar, andar 1 ka talaab (4 x 4)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> dirs = {{1, 0}, {-1, 0}, {0, -1}, {0, 1}};
void DFS(vector<vector<int>> &heights, int row, int col, int prevCellVal, vector<vector<bool>> &vis)
{
    if (row < 0 || row >= heights.size() || col < 0 || col >= heights[0].size())
    {
        return;
    }

    if (prevCellVal > heights[row][col] || vis[row][col])
    {
        return;
    }

    vis[row][col] = true;
    for (auto &it : dirs)
    {
        int newRow = row + it[0];
        int newCol = col + it[1];

        DFS(heights, newRow, newCol, heights[row][col], vis);
    }
}

vector<vector<int>> pacificAtlantic(vector<vector<int>> &heights)
{
    int m = heights.size();
    int n = heights[0].size();

    vector<vector<int>> ans;

    vector<vector<bool>> pacificVisited(m, vector<bool>(n, false));
    vector<vector<bool>> atlanticVisited(m, vector<bool>(n, false));

    for (int j = 0; j < n; j++)
    {
        DFS(heights, 0, j, INT_MIN, pacificVisited);
        DFS(heights, m - 1, j, INT_MIN, atlanticVisited);
    }

    for (int i = 0; i < m; i++)
    {
        DFS(heights, i, 0, INT_MIN, pacificVisited);
        DFS(heights, i, n - 1, INT_MIN, atlanticVisited);
    }

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (pacificVisited[i][j] && atlanticVisited[i][j])
            {
                ans.push_back({i, j});
            }
        }
    }
    return ans;
}

int passed = 0, total = 0;
void check(vector<vector<int>> heights, vector<vector<int>> expected)
{
    total++;
    vector<vector<int>> got = pacificAtlantic(heights);
    sort(got.begin(), got.end());
    sort(expected.begin(), expected.end());
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  got:      ";
        for (auto &p : got)
            cout << "[" << p[0] << "," << p[1] << "] ";
        cout << "\n  expected: ";
        for (auto &p : expected)
            cout << "[" << p[0] << "," << p[1] << "] ";
        cout << "\n";
    }
}

int main()
{
    check({{1, 2, 2, 3, 5}, {3, 2, 3, 4, 4}, {2, 4, 5, 3, 1}, {6, 7, 1, 4, 5}, {5, 1, 1, 2, 4}},
          {{0, 4}, {1, 3}, {1, 4}, {2, 2}, {3, 0}, {3, 1}, {4, 0}});
    check({{1}}, {{0, 0}});
    check({{1, 2}, {4, 3}}, {{0, 1}, {1, 0}, {1, 1}});
    check({{5, 5, 5}, {5, 5, 5}, {5, 5, 5}},
          {{0, 0}, {0, 1}, {0, 2}, {1, 0}, {1, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}});
    check({{1, 2, 3}}, {{0, 0}, {0, 1}, {0, 2}});
    check({{3}, {2}, {1}}, {{0, 0}, {1, 0}, {2, 0}});
    check({{3, 3, 3}, {3, 1, 3}, {3, 3, 3}},
          {{0, 0}, {0, 1}, {0, 2}, {1, 0}, {1, 2}, {2, 0}, {2, 1}, {2, 2}});
    check({{1, 2, 3}, {2, 3, 4}, {3, 4, 5}}, {{0, 2}, {1, 2}, {2, 0}, {2, 1}, {2, 2}});
    check({{1, 9, 1}, {9, 1, 9}, {1, 9, 1}}, {{0, 1}, {0, 2}, {1, 0}, {1, 2}, {2, 0}, {2, 1}});
    check({{10, 10, 10, 10}, {10, 1, 1, 10}, {10, 1, 1, 10}, {10, 10, 10, 10}},
          {{0, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 0}, {1, 3}, {2, 0}, {2, 3}, {3, 0}, {3, 1}, {3, 2}, {3, 3}});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
