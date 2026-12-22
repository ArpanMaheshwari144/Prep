// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY PE (code se PEHLE):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
// BEST TIME TO BUY AND SELL STOCK WITH COOLDOWN   (LC-309 — REDO_1, 22-Dec)
// JOD: Stock II ka sagga bhai (REDO_1 wali file abhi likhi). Bas bechne ke baad ek din AARAM.
// ============================================================
// prices[i] = din i ka daam. Jitni baar chaho khareedo-becho, par:
//   - ek waqt me sirf EK share haath me (pehle becho, phir hi naya khareedo)
//   - BECHNE ke agle din khareed NAHI sakte (cooldown, ek din ruko)
// Return: sabse zyada munafa.
//
// Example 1:  prices = [1,2,3,0,2]     ->  3
//   din 0 khareed, din 1 bech (1).  din 2 aaram.  din 3 khareed, din 4 bech (2).  Kul 3.
// Example 2:  prices = [1]             ->  0
//   ek hi din, bechne ka mauka nahi.
// Example 3:  prices = [6,1,3,2,4,7]   ->  6
//   1 pe khareed, 7 pe bech.
//
// 1 <= prices.length <= 5000,  0 <= prices[i] <= 1000
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 13
//   aakhri = 5000 din, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int solve(int index, int buy, vector<int> &prices, vector<vector<int>> &dp)
{
    if (index >= prices.size())
    {
        return 0;
    }

    if (dp[index][buy] != -1)
    {
        return dp[index][buy];
    }

    int profit = 0;
    if (buy)
    {
        int buyKaro = -prices[index] + solve(index + 1, 0, prices, dp);
        int skipKaro = 0 + solve(index + 1, 1, prices, dp);
        profit = max(buyKaro, skipKaro);
    }
    else
    {
        int sellKaro = prices[index] + solve(index + 2, 1, prices, dp);
        int skipKaro = 0 + solve(index + 1, 0, prices, dp);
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

int maxProfit(vector<int> &prices)
{
    return maxProfit1(prices);
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> prices, int expected)
{
    total++;
    string naam = "[";
    for (int i = 0; i < (int)prices.size() && prices.size() <= 20; i++)
        naam += (i ? "," : "") + to_string(prices[i]);
    naam = prices.size() > 20 ? "5000 din wala" : naam + "]";
    auto start = chrono::steady_clock::now();
    int got = maxProfit(prices);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    if (got == expected && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else if (got == expected)
        cout << "FAIL  test " << total << "   " << naam << "   sahi, par " << sec << " sec laga (1 se zyada)\n";
    else
        cout << "FAIL  test " << total << "   " << naam << "   got: " << got << "   expected: " << expected << "\n";
}

// bada test: har baar same daam banenge
vector<int> bigInput()
{
    vector<int> v;
    unsigned long long x = 7;
    for (int i = 0; i < 5000; i++)
    {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        v.push_back((x >> 33) % 1001);
    }
    return v;
}

int main()
{
    check({1, 2, 3, 0, 2}, 3);
    check({1}, 0);
    check({1, 2}, 1);
    check({2, 1}, 0);
    check({1, 2, 4}, 3);
    check({6, 1, 3, 2, 4, 7}, 6);
    check({1, 4, 2}, 3);
    check({2, 1, 4}, 3);
    check({3, 3, 5, 0, 0, 3, 1, 4}, 6);
    check({1, 2, 3, 4, 5}, 4);
    check({7, 6, 4, 3, 1}, 0);
    check({1, 3, 1, 3, 1, 3}, 4);
    check(bigInput(), 665720);
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
