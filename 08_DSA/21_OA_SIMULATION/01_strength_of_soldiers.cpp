// ============================================================
// PEHLE YE (motu bhai ka kram, README):
//   1. Sirf teen cheez: SHART, INPUT, OUTPUT. Poora padh ke darna nahi.
//   2. Pattern nahi aaya -> BRUTE (00_SHURUAAT/02_BRUTE.md):
//        a. ek cheez chunni ya poora order?
//        b. kaunsa khaana? (ek banda / ek jodi / ek tukda)
//        c. X kaun, Y kaun, X aur Y ke beech shart kya?
//   3. Chhote input pe copy pe dry run.
//   4. Brute ke BAAD constraints.
// ============================================================
// COPY PE (code se PEHLE, chat me):
//   a. ek cheez ya order :
//   b. khaana            :
//   c. X / Y / shart     :
// ============================================================
// STRENGTH OF SOLDIERS  REDO_1  (BRUTE, khud se; asli OA: TELSTRA iMocha, 16-Dec)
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
// Example 1:  18 7 9 2    ->   2 18 18 0
// Example 2:  1 2 3 4 5   ->   3 5 5 1 1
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
        int maxDiff = 0;
        int val = 0;
        for (int j = 0; j < strength.size(); j++)
        {
            if (strength[j] <= 3 * strength[i] && j != i)
            {
                int diff = abs(strength[i] - strength[j]);
                if (maxDiff < diff || diff == maxDiff && strength[j] > val)
                {
                    maxDiff = diff;
                    val = strength[j];
                }
            }
        }
        ans.push_back(val);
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
