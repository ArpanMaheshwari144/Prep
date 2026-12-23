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
// 0/1 KNAPSACK   (classic, REDO_1, 23-Dec)
// JOD: COIN CHANGE ka bhai. Wahan sikka kitni bhi baar, yahan har item EK hi baar.
// ============================================================
// n items hain. Item i ka wazan wt[i], keemat val[i]. Bag me zyada se zyada W wazan aata hai.
// Har item ya to poora lo (sirf EK baar), ya chhodo.
// Return: bag me kul sabse zyada kitni keemat aa sakti hai.
//
// Example 1:  wt = [1,2,3],   val = [6,10,12],  W = 5   ->  22
//   item 1 aur 2: wazan 2 + 3 = 5, keemat 10 + 12 = 22
// Example 2:  wt = [4,5,1],   val = [1,2,3],    W = 4   ->  3
//   item 2 akela: wazan 1, keemat 3
// Example 3:  wt = [3],       val = [4],        W = 2   ->  0
//   fit hi nahi hota
//
// 1 <= n <= 100,  1 <= wt[i], val[i] <= 1000,  0 <= W <= 10000
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 11
//   aakhri = 100 item, W = 10000, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int solve(vector<int> &wt, vector<int> &val, int W, int i, vector<vector<int>> &dp)
{
    if (i < 0)
    {
        return 0;
    }

    if (dp[i][W] != -1)
    {
        return dp[i][W];
    }
    int notTake = 0 + solve(wt, val, W, i - 1, dp);

    int take = 0;
    if (wt[i] <= W)
    {
        take = val[i] + solve(wt, val, W - wt[i], i - 1, dp);
    }

    return dp[i][W] = max(take, notTake);
}

int knapsack(vector<int> &wt, vector<int> &val, int W)
{
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, -1));
    return solve(wt, val, W, n - 1, dp);
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> wt, vector<int> val, int W, int expected, string naam = "")
{
    total++;
    auto start = chrono::steady_clock::now();
    int got = knapsack(wt, val, W);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    if (got == expected && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << (naam.empty() ? "" : "  (" + naam + ")") << "\n";
    }
    else if (got == expected)
        cout << "FAIL  test " << total << "   sahi, par " << sec << " sec laga (1 se zyada)\n";
    else
        cout << "FAIL  test " << total << "   W = " << W << "   got: " << got << "   expected: " << expected << "\n";
}

// bada test: har baar same number banenge
vector<int> bigInput(unsigned long long x)
{
    vector<int> v;
    for (int i = 0; i < 100; i++)
    {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        v.push_back((x >> 33) % 1000 + 1);
    }
    return v;
}

int main()
{
    check({1, 2, 3}, {6, 10, 12}, 5, 22);
    check({4, 5, 1}, {1, 2, 3}, 4, 3);
    check({3}, {4}, 2, 0);
    check({1, 3, 4, 5}, {1, 4, 5, 7}, 7, 9);
    check({1, 2, 3}, {10, 15, 40}, 6, 65);
    check({2, 3, 4, 5}, {3, 4, 5, 6}, 5, 7);
    check({1}, {5}, 0, 0);
    check({5}, {50}, 5, 50);
    check({10, 20, 30}, {60, 100, 120}, 50, 220);
    check({2, 2, 2}, {7, 9, 8}, 4, 17);
    check(bigInput(7), bigInput(99), 10000, 24276, "100 item");
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
