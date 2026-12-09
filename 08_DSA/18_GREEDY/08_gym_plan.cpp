// ============================================================
// PEHLE YE (har problem pe, 30 sec):
// 1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
// 2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
// 3. Kisi ka LABEL mat lo -> khud dekho: sach me aisa hai?
// 4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
// 5. "X jaisa hai, bas ye badla" laga -> X me jo THI HI NAHI, wo line kya hai? (edge wahin)
// 6. Code ke BAAD: us pattern block ki EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY GATE (code se PEHLE chat me teen line):
//   1. chhota example + haath ka jawab:
//   2. bada example + haath ka jawab:
//   3. ab tareeka:
// ============================================================
// GYM PLAN                     (Claude ka banaya, 8-Dec raat; asli OA nahi)
// ============================================================
// Gym me kai machine hain. Har machine ka ek fayda hai: gain[i].
// `days` din hain. Har din EK machine pe workout karna hai.
// Shart: kisi machine pe workout karne ke baad, AGLE k din WO machine nahi le sakte
//   (sirf wahi machine band, baaki sab khuli; k = 0 matlab koi rok nahi).
// Kul fayda MAX kitna ho sakta hai? Saare din bharna sambhav hi nahi, to 0.
//
//   gain = [5,1,4,2,3], days = 7, k = 2 -> 29
//
// Limits: 1 <= n <= 1e5, 1 <= gain[i] <= 1e5, 0 <= days <= 1e6, 0 <= k <= 1e5
//
// ---- TEST CASES (gain, days, k -> expected) ----  15 test
//   [1,2,3,1],        5, 1   -> 13
//   [5,1,4,2,3],      7, 2   -> 29
//   [5,1,4,2,3],      3, 2   -> 12
//   [5,1,4,2,3],      2, 2   -> 9
//   [6,6],            3, 2   -> 0
//   [6,6],            2, 2   -> 12
//   [9],              1, 5   -> 9
//   [9],              2, 0   -> 18
//   [3,8,2,7,1,9],   10, 3   -> 71
//   [3,8,2,7,1,9],    0, 3   -> 0
//   [4,4,4],          5, 2   -> 20
//   [10,1],           5, 1   -> 32
//   [100000,99999,99998], 1000000, 2 -> 99999000001
//   [2,7,5],          4, 5   -> 0
//   [2,7,5],          3, 5   -> 14
// ============================================================

#include <bits/stdc++.h>
using namespace std;

long long maxGain(vector<int> &gain, int days, int k)
{

    int n = gain.size();
    int g = k + 1;

    if( n < g && days > n) return 0;
    g = min(g, n); // machines g se kam hon to array ke bahar na padhe

    sort(gain.rbegin(), gain.rend());                // bada aage
    vector<int> top(gain.begin(), gain.begin() + g); // pehle g alag vector me

    long long poora = accumulate(gain.begin(), gain.begin() + g, 0LL);
    long long bacha = accumulate(gain.begin(), gain.begin() + days % g, 0LL);
    return poora * (days / g) + bacha;
}

// ---- test helper (ise mat chhed) ----
int passed = 0, total = 0;
void check(vector<int> gain, int days, int k, long long expected)
{
    total++;
    long long got = maxGain(gain, days, k);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({1, 2, 3, 1}, 5, 1, 13);
    check({5, 1, 4, 2, 3}, 7, 2, 29);
    check({5, 1, 4, 2, 3}, 3, 2, 12);
    check({5, 1, 4, 2, 3}, 2, 2, 9);
    check({6, 6}, 3, 2, 0);
    check({6, 6}, 2, 2, 12);
    check({9}, 1, 5, 9);
    check({9}, 2, 0, 18);
    check({3, 8, 2, 7, 1, 9}, 10, 3, 71);
    check({3, 8, 2, 7, 1, 9}, 0, 3, 0);
    check({4, 4, 4}, 5, 2, 20);
    check({10, 1}, 5, 1, 32);
    check({100000, 99999, 99998}, 1000000, 2, 99999000001LL);
    check({2, 7, 5}, 4, 5, 0);
    check({2, 7, 5}, 3, 5, 14);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
