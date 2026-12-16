// ============================================================
// SIMULATION SAWAAL: PEHLE YE (README.md ke kadam)
//   0. CONSTRAINTS sabse pehle: n kitna? 10^5 -> do loop (10^10) nahi chalega
//   1. Sawaal 2 baar padho, har SHART copy pe alag line me likho
//   2. Sample haath se copy pe chalao, jawab milao
//   3. Chhupe niyam likho: barabar (tie) pe kya? koi na mile to kya? khud ko gin sakte?
//   4. Pehle sahi, phir tez
//   5. Fail test ka input dekh ke wahi chhupa niyam pakdo
// ============================================================
// COPY PE (code se PEHLE, chat me teen line):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
// ============================================================
// STRENGTH OF SOLDIERS, n = 10^5 wala   (asli OA: TELSTRA iMocha, 16-Dec)
// ============================================================
// Sawaal BILKUL wahi jo 01 me (tera 01 wala code 9/9, wahi rahega):
//   1. Replacement baaki N-1 soldiers me se hi ho (khud nahi).
//   2. Replacement ki strength <= us soldier ki strength ka 3 guna.
//   3. In sab me se wo jiska difference (|strength farak|) SABSE BADA ho.
//   4. Do ka difference barabar ho to BADI strength wala.
//   5. Koi valid na mile to us soldier ke liye 0.
//
// BADLA sirf ye: n <= 10^5, strength 1 se 10^6 tak.
// Ab do loop = 10^10 kadam, time limit me nahi chalega.
//
// Example 1:  18 7 9 2    ->   2 18 18 0
// Example 2:  1 2 3 4 5   ->   3 5 5 1 1
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 10
//   1-9 wahi jo 01 me · 10 = 1 lakh soldiers, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> replacements(vector<int> strength)
{
    vector<int> ans;

    for (int i = 0; i < strength.size(); i++)
    {
        int bestVal = 0;
        int bestDiff = -1;
        for (int j = 0; j < strength.size(); j++)
        {
            if (j == i)
                continue;
            if (strength[j] <= 3 * strength[i])
            {
                int diff = abs(strength[j] - strength[i]);
                if (diff > bestDiff || (diff == bestDiff && strength[j] > bestVal))
                {
                    bestDiff = diff;
                    bestVal = strength[j];
                }
            }
        }
        ans.push_back(bestVal);
    }
    return ans;
}

int passed = 0, total = 0;
void check(vector<int> strength, vector<int> expected)
{
    total++;
    vector<int> got = replacements(strength);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  input:    ";
        for (int x : strength)
            cout << x << " ";
        cout << "\n  got:      ";
        for (int x : got)
            cout << x << " ";
        cout << "\n  expected: ";
        for (int x : expected)
            cout << x << " ";
        cout << "\n";
    }
}

// bada test: 1 lakh soldiers (har baar same number banenge)
vector<int> bigInput(int n)
{
    vector<int> a(n);
    unsigned long long x = 12345;
    for (int i = 0; i < n; i++)
    {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        a[i] = (int)((x >> 33) % 1000000) + 1;
    }
    return a;
}

void checkBig()
{
    total++;
    vector<int> a = bigInput(100000);
    auto start = chrono::steady_clock::now();
    vector<int> got = replacements(a);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();

    long long cs = 0;
    for (int x : got)
        cs = (cs * 31 + x) % 1000000007;

    bool ok = got.size() == a.size() && cs == 197439114LL;
    if (ok && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << "  (1 lakh, " << sec << " sec)\n";
    }
    else if (!ok)
    {
        cout << "FAIL  test " << total << "  (1 lakh) jawab galat\n";
        if (got.size() >= 5)
            cout << "  pehle 5 expected: 954783 2 2 2 862141   got: "
                 << got[0] << " " << got[1] << " " << got[2] << " " << got[3] << " " << got[4] << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "  (1 lakh) jawab sahi, par " << sec << " sec laga (1 se zyada)\n";
    }
}

int main()
{
    check({18, 7, 9, 2}, {2, 18, 18, 0});
    check({1, 2, 3, 4, 5}, {3, 5, 5, 1, 1});
    check({5}, {0});
    check({4, 4}, {4, 4});
    check({1, 10}, {0, 1});
    check({10, 30}, {30, 10});
    check({1, 100, 1000}, {0, 1, 1});
    check({6, 2, 10, 20}, {10, 6, 20, 2});
    check({3, 1, 9, 4, 7}, {9, 3, 1, 9, 1});
    checkBig();
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
