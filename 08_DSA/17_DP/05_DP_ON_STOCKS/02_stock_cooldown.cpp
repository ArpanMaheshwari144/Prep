// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// BEST TIME TO BUY AND SELL STOCK WITH COOLDOWN   (LC-309 — NAYA MAAL)
// ============================================================
// prices[i] = din i ka daam. Jitni baar chaho khareedo-becho, par:
//   - ek waqt me sirf EK share haath me (pehle becho, phir hi naya khareedo)
//   - BECHNE ke agle din khareed NAHI sakte (cooldown, ek din ruko)
// Sabse zyada MUNAFA lautao.
//
//   [1,2,3,0,2] -> 3   (din0 khareed, din1 bech, din2 cooldown, din3 khareed, din4 bech)
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//   [1,2,3,0,2]         -> 3
//   [1]                 -> 0
//   [1,2]               -> 1
//   [2,1]               -> 0
//   [1,2,4]             -> 3
//   [6,1,3,2,4,7]       -> 6
//   [1,4,2]             -> 3
//   [2,1,4]             -> 3
//   [3,3,5,0,0,3,1,4]   -> 6
//   [1,2,3,4,5]         -> 4
//   [7,6,4,3,1]         -> 0
//   [1,3,1,3,1,3]       -> 4
// ============================================================

#include <bits/stdc++.h>
using namespace std;

int solve(int index, int buy, vector<int> &prices, vector<vector<int>> &dp)
{
    if (index >= prices.size()) // >= : sell pe index + 2 hota, size se aage bhi ja sakta (122 me == tha)
    {
        return 0;
    }

    if (dp[index][buy] != -1)
    {
        return dp[index][buy];
    }

    // dono case me ek hi khel (Arpan): buy wale din = khareedo ya skip; sell wale din = becho ya skip; jo zyada de (max)
    int profit = 0;
    if (buy)
    {
        // buy = 1: haath khaali, khareed sakta hoon
        // -prices[index] KYUN: khareeda to paisa gaya. [7,1,5,3,6,4]: 7 pe liya, 5 pe becha = 5 - 7 = -2, minus profit.
        //   mehenga lena faltu, isliye neeche skip ka raasta bhi, dono me max (7 pe skip, 1 pe lo).
        int buyKaro = -prices[index] + solve(index + 1, 0, prices, dp); // take: ab haath me share (buy = 0)
        int skipKaro = 0 + solve(index + 1, 1, prices, dp); // not take: aaj mat khareedo, skip
        profit = max(buyKaro, skipKaro);
    }
    else
    {
        // buy = 0: haath me share, bech sakta hoon
        // +prices[index]: becha to paisa aaya. 5 pe liya, 6 pe becha = -5 + 6 = +1 profit.
        int sellKaro = prices[index] + solve(index + 2, 1, prices, dp); // take: becha; agle din COOLDOWN, isliye index + 2 (122 se bas yahi farak)
        int skipKaro = 0 + solve(index + 1, 0, prices, dp); // not take: aaj mat becho, share haath me rakho
        // bechna ya rukna, dono me jo zyada de wahi (max)
        profit = max(sellKaro, skipKaro);
    }
    return dp[index][buy] = profit;
}

int maxProfit1(vector<int> &prices)
{
    int n = prices.size();
    vector<vector<int>> dp(n + 1, vector<int>(2, -1));
    return solve(0, 1, prices, dp);
}

int maxProfit2(vector<int> &prices)
{
    return maxProfit1(prices);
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
        {{1, 2, 3, 0, 2}, 3},
        {{1}, 0},
        {{1, 2}, 1},
        {{2, 1}, 0},
        {{1, 2, 4}, 3},
        {{6, 1, 3, 2, 4, 7}, 6},
        {{1, 4, 2}, 3},
        {{2, 1, 4}, 3},
        {{3, 3, 5, 0, 0, 3, 1, 4}, 6},
        {{1, 2, 3, 4, 5}, 4},
        {{7, 6, 4, 3, 1}, 0},
        {{1, 3, 1, 3, 1, 3}, 4},
    };
    for (int i = 0; i < (int)t.size(); i++)
        check(maxProfit2(t[i].first), t[i].second, "case" + to_string(i + 1));
    return 0;
}
