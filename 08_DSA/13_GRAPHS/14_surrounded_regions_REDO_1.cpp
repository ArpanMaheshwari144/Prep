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
// SURROUNDED REGIONS   (LC-130 — REDO_1, khaali page)
// ============================================================
// n x m grid `mat` diya (n row, m column), har cell me 'X' ya 'O'.
// Jo 'O' (ya 'O' ka jhund, upar / neeche / left / right se juda) chaaron taraf se 'X' se
// GHIRA hai, use 'X' bana do. mat ko wahin badlo (in-place), kuch lautana nahi.
//
//   X X X X         X X X X
//   X O O X   ->    X X X X
//   X X O X         X X X X
//   X O X X         X O X X
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//    1. LC example (upar wala)
//    2. ["X"]                         -> ["X"]
//    3. ["O"]                         -> ["O"]
//    4. video wala 5 x 4
//    5. saare O, 3 x 3
//    6. andar ka gol chhalla
//    7. ek jhund, neeche wali row tak juda
//    8. ek hi row ["XOX"]
//    9. 4 x 5, do-teen jhund
//   10. 5 x 6, beech me aur right kinare pe O
// ============================================================
#include <bits/stdc++.h>
using namespace std;

void dfs(int row, int col, vector<vector<int>> &vis, vector<vector<char>> &mat, vector<vector<int>> &dirs)
{
    vis[row][col] = 1;
    int n = mat.size();
    int m = mat[0].size();

    for (auto &it : dirs)
    {
        int newRow = row + it[0];
        int newCol = col + it[1];
        if (newRow >= 0 && newRow < n && newCol >= 0 && newCol < m && !vis[newRow][newCol] && mat[newRow][newCol] == 'O')
        {
            dfs(newRow, newCol, vis, mat, dirs);
        }
    }
}

void surroundedRegions(vector<vector<char>> &mat)
{
    int n = mat.size();
    int m = mat[0].size();
    vector<vector<int>> dirs = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
    vector<vector<int>> vis(n, vector<int>(m, 0));

    for (int j = 0; j < m; j++)
    {
        if (!vis[0][j] && mat[0][j] == 'O')
        {
            dfs(0, j, vis, mat, dirs);
        }
        if (!vis[n - 1][j] && mat[n - 1][j] == 'O')
        {
            dfs(n - 1, j, vis, mat, dirs);
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (!vis[i][0] && mat[i][0] == 'O')
        {
            dfs(i, 0, vis, mat, dirs);
        }
        if (!vis[i][m - 1] && mat[i][m - 1] == 'O')
        {
            dfs(i, m - 1, vis, mat, dirs);
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (!vis[i][j] && mat[i][j] == 'O')
            {
                mat[i][j] = 'X';
            }
        }
    }
}

// test isse bulate hain (LeetCode ka naam solve hai), isme kuch nahi likhna
void solve(vector<vector<char>> &board)
{
    surroundedRegions(board);
}

int passed = 0, total = 0;
void check(vector<string> in, vector<string> expected)
{
    total++;
    vector<vector<char>> board;
    for (auto &row : in)
        board.push_back(vector<char>(row.begin(), row.end()));
    solve(board);
    vector<string> got;
    for (auto &row : board)
        got.push_back(string(row.begin(), row.end()));
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  got:      ";
        for (auto &r : got)
            cout << r << " ";
        cout << "\n  expected: ";
        for (auto &r : expected)
            cout << r << " ";
        cout << "\n";
    }
}

int main()
{
    check({"XXXX", "XOOX", "XXOX", "XOXX"}, {"XXXX", "XXXX", "XXXX", "XOXX"});
    check({"X"}, {"X"});
    check({"O"}, {"O"});
    check({"XXXX", "XOXX", "XOOX", "XOXX", "XXOO"}, {"XXXX", "XXXX", "XXXX", "XXXX", "XXOO"});
    check({"OOO", "OOO", "OOO"}, {"OOO", "OOO", "OOO"});
    check({"XXXXX", "XOOOX", "XOXOX", "XOOOX", "XXXXX"}, {"XXXXX", "XXXXX", "XXXXX", "XXXXX", "XXXXX"});
    check({"XXXX", "XOOX", "XXOX", "XXOX"}, {"XXXX", "XOOX", "XXOX", "XXOX"});
    check({"XOX"}, {"XOX"});
    check({"OXXOX", "XOOXX", "XXXOX", "OXOXO"}, {"OXXOX", "XXXXX", "XXXXX", "OXOXO"});
    check({"XXXXXX", "XOXXOX", "XXOOXX", "XOXXXO", "XXXXXX"}, {"XXXXXX", "XXXXXX", "XXXXXX", "XXXXXO", "XXXXXX"});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
