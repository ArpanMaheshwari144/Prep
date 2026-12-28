// ============================================================
// SMALLEST STRING WITH A GIVEN NUMERIC VALUE   (LC-1663, 29-Dec)
// ============================================================
// Password banana hai: theek n chhote akshar.
// Daam:  a = 1,  b = 2,  c = 3 ... z = 26
// Saare akshar ka daam jod ke THEEK k aana chahiye.
// Aise saare password me se wo lautao jo dictionary me sabse PEHLE aaye.
//
// 1 <= n <= 100000,   n <= k <= 26 * n     (yaani hamesha ban sakta hai)
//
// Example 1:  n = 4,  k = 32   ->   "aadz"      1 + 1 + 4 + 26
// Example 2:  n = 3,  k = 27   ->   "aay"       1 + 1 + 25
//
// Tests: 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

string getSmallestString(int n, int k)
{
    string ans(n, '#');

    for (int i = n - 1; i >= 0; i--)
    {
        for (int daam = 26; daam >= 1; daam--)
        {
            if (k - daam > i - 1)
            {
                ans[i] = 'a' + daam - 1;
                k -= daam;
                break;
            }
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
string chhota(const string &s)
{
    return s.size() <= 40 ? s : s.substr(0, 15) + "..." + s.substr(s.size() - 15) + " (" + to_string(s.size()) + " akshar)";
}
void check(int n, int k, string expected)
{
    total++;
    string got = getSmallestString(n, k);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
        cout << "FAIL  test " << total << "\n  input:    n = " << n << ", k = " << k
             << "\n  got:      \"" << chhota(got) << "\"\n  expected: \"" << chhota(expected) << "\"\n";
}

int main()
{
    check(4, 32, "aadz");
    check(3, 27, "aay");
    check(5, 60, "aafzz");
    check(5, 73, "aaszz");
    check(1, 1, "a");
    check(1, 26, "z");
    check(4, 4, "aaaa");
    check(3, 78, "zzz");
    check(2, 28, "bz");
    check(3, 4, "aab");
    check(100000, 100000, string(100000, 'a'));
    check(100000, 1300000, string(52000, 'a') + string(48000, 'z'));

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
