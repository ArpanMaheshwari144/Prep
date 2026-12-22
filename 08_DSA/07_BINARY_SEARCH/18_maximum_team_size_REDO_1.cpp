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
// MAXIMUM TEAM SIZE   (Walmart OA, 5-Dec — REDO_1, 22-Dec; pehle ~5 min khud, phir sheet ka fisla dabba)
// ============================================================
// n employees. i-th employee startTime[i] se endTime[i] tak kaam karta hai.
// Do employee tabhi baat kar sakte jab unke working hours OVERLAP karein.
// Team tabhi banti hai jab team ka KAM SE KAM EK employee baaki SAB team members se baat kar sake.
// RETURN: aisi team ka maximum size.
//
// Example 1:  start = [1,6,4,3,1], end = [2,7,5,8,2]  ->  3
//   [3,8] wala [6,7] aur [4,5] dono se baat kar sakta -> team 3 ki. Isse badi nahi banti.
// Example 2:  start = [1,2,3], end = [10,4,5]         ->  3
//   [1,10] wala dono se baat kar sakta.
// Example 3:  start = [1,4], end = [2,6]              ->  1
//   koi overlap nahi, akela bhi team hai.
//
// Kisi test me ek ka end == doosre ka start NAHI hai.
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int maxTeamSize(vector<int> &startTime, vector<int> &endTime)
{
    int n = startTime.size();
    vector<int> s = startTime, e = endTime;
    sort(begin(s), end(s));
    sort(begin(e), end(e));

    int maxi = INT_MIN;

    for (int i = 0; i < n; i++)
    {
        int lb = lower_bound(begin(e), end(e), startTime[i]) - e.begin();
        int ub = n - (upper_bound(begin(s), end(s), endTime[i]) - s.begin());
        maxi = max(maxi, n - ub - lb);
    }
    return maxi;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> s, vector<int> e, int expected)
{
    total++;
    vector<int> s1 = s, e1 = e;
    int got = maxTeamSize(s1, e1);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "   start = [";
        for (int i = 0; i < s.size(); i++)
            cout << s[i] << (i + 1 < s.size() ? "," : "");
        cout << "]  end = [";
        for (int i = 0; i < e.size(); i++)
            cout << e[i] << (i + 1 < e.size() ? "," : "");
        cout << "]   got: " << got << "   expected: " << expected << "\n";
    }
}

int main()
{
    check({1, 6, 4, 3, 1}, {2, 7, 5, 8, 2}, 3);
    check({5}, {9}, 1);
    check({1, 4}, {2, 6}, 1);
    check({1, 2}, {3, 4}, 2);
    check({1, 2, 3}, {10, 4, 5}, 3);
    check({1, 4, 7, 10}, {2, 5, 8, 11}, 1);
    check({1, 3, 6, 9, 2}, {12, 4, 7, 10, 5}, 5);
    check({3, 1, 6, 8}, {5, 10, 7, 9}, 4);
    check({1, 1, 1, 1}, {5, 5, 5, 5}, 4);
    check({1, 4, 6, 11, 13}, {3, 5, 12, 12, 14}, 2);
    check({10, 1, 20, 5}, {15, 30, 25, 6}, 4);
    check({2, 7, 1, 5, 11}, {3, 9, 10, 6, 12}, 4);
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
