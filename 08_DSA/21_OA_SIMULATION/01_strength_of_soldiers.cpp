// ============================================================
// SIMULATION SAWAAL: PEHLE YE (README.md ke kadam)
//   1. Sawaal 2 baar padho, har SHART copy pe alag line me likho
//   2. Sample haath se copy pe chalao, jawab milao
//   3. Chhupe niyam likho: barabar (tie) pe kya? koi na mile to kya? khud ko gin sakte?
//   4. Seedha loop / simulation likho, chalaak tareeka nahi
//   5. Fail test ka input dekh ke wahi chhupa niyam pakdo
// ============================================================
// STRENGTH OF SOLDIERS   (asli OA: TELSTRA iMocha, 16-Dec)
// ============================================================
// N soldiers hain, har ek ki strength di hai.
// Har soldier ke liye ek REPLACEMENT chunna hai:
//   1. Replacement baaki N-1 soldiers me se hi ho (khud nahi).
//   2. Replacement ki strength <= us soldier ki strength ka 3 guna.
//   3. In sab me se wo jiska difference (|strength farak|) SABSE BADA ho.
//   4. Do ka difference barabar ho to BADI strength wala.
//   5. Koi valid na mile to us soldier ke liye 0.
// Har soldier ke replacement ki strength lautao, original order me.
//
// Example 1:  18 7 9 2   ->   2 18 18 0
//   18: limit 54, sab chalenge, sabse bada farak 2 se (16)    -> 2
//    7: limit 21, 18 se farak 11 sabse bada                   -> 18
//    9: limit 27, 18 se farak 9                               -> 18
//    2: limit 6, 7 / 9 / 18 sab bade, koi nahi                -> 0
//
// Example 2:  1 2 3 4 5   ->   3 5 5 1 1
//    3: limit 9, 1 se farak 2, 5 se farak 2, barabar -> bada  -> 5
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 9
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
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
