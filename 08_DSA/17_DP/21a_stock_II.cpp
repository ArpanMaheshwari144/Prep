// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// BEST TIME TO BUY AND SELL STOCK II   (LC-122 — 309 cooldown se PEHLE ki seedhi)
// ============================================================
// prices[i] = din i ka daam. Jitni baar chaho khareedo-becho, par
// ek waqt me sirf EK share haath me (pehle becho, phir hi naya khareedo).
// Koi cooldown NAHI (bechne ke agle din bhi khareed sakte ho).
// Sabse zyada MUNAFA lautao.
//
//   [7,1,5,3,6,4] -> 7   (1 pe le 5 pe bech = 4, 3 pe le 6 pe bech = 3)
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//   [7,1,5,3,6,4]       -> 7
//   [1,2,3,4,5]         -> 4
//   [7,6,4,3,1]         -> 0
//   [1]                 -> 0
//   [2,1,2,0,1]         -> 2
//   [1,2]               -> 1
//   [3,3,5,0,0,3,1,4]   -> 8
//   [6,1,3,2,4,7]       -> 7
//   [1,4,2]             -> 3
//   [2,4,1,7]           -> 8
//   [5,5,5]             -> 0
//   [1,3,1,3,1,3]       -> 6
// ============================================================

#include <bits/stdc++.h>
using namespace std;

int maxProfit(vector<int> &prices)
{
    // yahan likh
    return 0;
}

// ---- test helper (ise mat chhed) ----
void check(int got, int exp, const string &label)
{
    cout << label << " -> got " << got << " | exp " << exp
         << (got == exp ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    vector<pair<vector<int>, int>> t = {
        {{7, 1, 5, 3, 6, 4}, 7},
        {{1, 2, 3, 4, 5}, 4},
        {{7, 6, 4, 3, 1}, 0},
        {{1}, 0},
        {{2, 1, 2, 0, 1}, 2},
        {{1, 2}, 1},
        {{3, 3, 5, 0, 0, 3, 1, 4}, 8},
        {{6, 1, 3, 2, 4, 7}, 7},
        {{1, 4, 2}, 3},
        {{2, 4, 1, 7}, 8},
        {{5, 5, 5}, 0},
        {{1, 3, 1, 3, 1, 3}, 6},
    };
    for (int i = 0; i < (int)t.size(); i++)
        check(maxProfit(t[i].first), t[i].second, "case" + to_string(i + 1));
    return 0;
}
