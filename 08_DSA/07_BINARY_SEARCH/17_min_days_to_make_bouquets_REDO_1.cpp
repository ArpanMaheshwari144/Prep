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
// MINIMUM NUMBER OF DAYS TO MAKE m BOUQUETS   (LC-1482 — REDO_1, 23-Dec)
// JOD: KOKO EATING BANANAS ka bhai. Wahan speed pe khoj thi, yahan DIN pe.
// ============================================================
// Ek line me paudhe lage hain. bloomDay[i] = i-th paudha kis DIN khilega.
// Ek guldasta banane ke liye k phool chahiye jo LAGAATAAR (paas-paas) paudhon pe khile hon.
// Ek phool sirf ek guldaste me ja sakta hai.
// m guldaste banane ke liye kam se kam kitne din rukna padega? Na ban sakein to -1.
//
// Example 1:  bloomDay = [1,10,3,10,2],     m = 3, k = 1  ->  3
//   din 3 tak khile: [x, _, x, _, x]  -> 3 alag phool, 3 guldaste
// Example 2:  bloomDay = [1,10,3,10,2],     m = 3, k = 2  ->  -1
//   3 x 2 = 6 phool chahiye, paudhe sirf 5
// Example 3:  bloomDay = [7,7,7,7,12,7,7],  m = 2, k = 3  ->  12
//   din 7:  [x, x, x, x, _, x, x]  -> pehle 3 = 1 guldasta, bache [x] aur [x, x] lagaataar 3 nahi  -> 1
//   din 12: sab khile               -> [x x x][x x x] x  -> 2
//
// 1 <= bloomDay.length <= 10^5,  1 <= bloomDay[i] <= 10^9,  1 <= m <= 10^6,  1 <= k <= n
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 9
//   aakhri 2 = 1 lakh paudhe, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int solve(vector<int> &bloomDay, int mid, int k)
{
    int bouquetsCount = 0;
    int consecutiveCount = 0;

    for (int i = 0; i < bloomDay.size(); i++)
    {
        if (bloomDay[i] <= mid)
        {
            consecutiveCount++;
        }
        else
        {
            consecutiveCount = 0;
        }

        if (consecutiveCount == k)
        {
            bouquetsCount++;
            consecutiveCount = 0;
        }
    }
    return bouquetsCount;
}

int minDays(vector<int> &bloomDay, int m, int k)
{
    int ans = -1;
    int low = 0, high = *max_element(begin(bloomDay), end(bloomDay));
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (solve(bloomDay, mid, k) >= m)
        {
            ans = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> bloomDay, int m, int k, int expected, string naam = "")
{
    total++;
    auto start = chrono::steady_clock::now();
    int got = minDays(bloomDay, m, k);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    if (got == expected && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << (naam.empty() ? "" : "  (" + naam + ")") << "\n";
    }
    else if (got != expected)
        cout << "FAIL  test " << total << "  m = " << m << ", k = " << k << "  got: " << got << "   expected: " << expected << "\n";
    else
        cout << "FAIL  test " << total << "  jawab sahi, par " << sec << " sec laga (1 se zyada)\n";
}

// bada test: har baar same number banenge
vector<int> bigInput(int n)
{
    vector<int> a(n);
    unsigned long long x = 777;
    for (int i = 0; i < n; i++)
    {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        a[i] = (int)((x >> 33) % 1000000000) + 1;
    }
    return a;
}

int main()
{
    check({1, 10, 3, 10, 2}, 3, 1, 3);
    check({1, 10, 3, 10, 2}, 3, 2, -1);
    check({7, 7, 7, 7, 12, 7, 7}, 2, 3, 12);
    check({1000000000, 1000000000}, 1, 1, 1000000000);
    check({1, 10, 2, 9, 3, 8, 4, 7, 5, 6}, 4, 2, 9);
    check({5}, 1, 1, 5);
    check({5}, 2, 1, -1);
    check(bigInput(100000), 100, 500, 997374049, "1 lakh random");
    check(vector<int>(100000, 1), 1000000, 1000, -1, "m * k int se bada");
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
