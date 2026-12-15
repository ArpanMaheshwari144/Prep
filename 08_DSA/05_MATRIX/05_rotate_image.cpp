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
// ROTATE IMAGE   (LC-48 — NAYA MAAL, khaali page)
// ============================================================
// n x n matrix di hai. Use 90 degree CLOCKWISE (ghadi ki sui ki disha) ghuma do.
// Wahi matrix badlo (in-place), doosri matrix bana ke copy NAHI karna. Kuch lautana nahi.
//
//   1 2 3          7 4 1
//   4 5 6   ->     8 5 2
//   7 8 9          9 6 3
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//    1. LC example 1 (3 x 3, upar wala)
//    2. LC example 2 (4 x 4)
//    3. [[1]]
//    4. 2 x 2
//    5. 5 x 5 (1 se 25)
//    6. minus wale, 2 x 2
//    7. saare same, 3 x 3
//    8. plus ka nishaan, 3 x 3 (ghuma ke bhi wahi)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

void rotate(vector<vector<int>> &matrix)
{
    int n = matrix.size();
    for (int i = 0; i < n; i++)
    {
        // j = i se chalega, 0 se nahi: warna jo jodi pehle swap ho chuki, wo dobara swap ho jaayegi
        // aur matrix wapas waisi hi ban jaayegi (transpose hi nahi hoga)
        for (int j = i; j < n; j++)
        {
            swap(matrix[i][j], matrix[j][i]);
        }
    }

    for (int i = 0; i < n; i++)
    {
        reverse(matrix[i].begin(), matrix[i].end());
    }
}

int passed = 0, total = 0;
void check(vector<vector<int>> matrix, vector<vector<int>> expected)
{
    total++;
    rotate(matrix);
    if (matrix == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  got:      ";
        for (auto &r : matrix)
        {
            cout << "[";
            for (int x : r)
                cout << x << " ";
            cout << "] ";
        }
        cout << "\n  expected: ";
        for (auto &r : expected)
        {
            cout << "[";
            for (int x : r)
                cout << x << " ";
            cout << "] ";
        }
        cout << "\n";
    }
}

int main()
{
    check({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, {{7, 4, 1}, {8, 5, 2}, {9, 6, 3}});
    check({{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}},
          {{15, 13, 2, 5}, {14, 3, 4, 1}, {12, 6, 8, 9}, {16, 7, 10, 11}});
    check({{1}}, {{1}});
    check({{1, 2}, {3, 4}}, {{3, 1}, {4, 2}});
    check({{1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}, {11, 12, 13, 14, 15}, {16, 17, 18, 19, 20}, {21, 22, 23, 24, 25}},
          {{21, 16, 11, 6, 1}, {22, 17, 12, 7, 2}, {23, 18, 13, 8, 3}, {24, 19, 14, 9, 4}, {25, 20, 15, 10, 5}});
    check({{-1, -2}, {-3, -4}}, {{-3, -1}, {-4, -2}});
    check({{7, 7, 7}, {7, 7, 7}, {7, 7, 7}}, {{7, 7, 7}, {7, 7, 7}, {7, 7, 7}});
    check({{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, {{0, 1, 0}, {1, 1, 1}, {0, 1, 0}});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
