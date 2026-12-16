// ============================================================
// BRUTE SE PATTERN (motu bhai 16-Dec: "pehle brute, phir brute ko dekh ke pattern")
//   1. Sirf teen cheez: SHART, INPUT, OUTPUT
//   2. 02_BRUTE ke teen sawaal: ek cheez ya order? kaunsa khaana? X / Y / shart
//   3. Brute khud likho, chhote example pe chalao
//   4. Ab constraints dekho. Brute kaafi nahi? -> brute ko dekho: baar-baar SAME kya ho raha?
//   5. Us SAME ko store karo -> wahi pattern
// ============================================================
// COPY PE (chat me):
//   a. ek cheez ya order :
//   b. khaana            :
//   c. X / Y / shart     :
//   d. brute me baar-baar SAME kya :
// ============================================================
// SAME JANAMDIN   (sawaal ki shakal badli hui, Claude ka diya)
// ============================================================
// Ek school me N bachche line me khade hain. Har bachche ka janamdin
// saal ke kis din aata hai (1 se 365), wo diya hai: day[0], day[1], ...
//
// Principal ko JODIYAN ginni hain: do alag bachche jinka janamdin
// ek hi din ho. Ek jodi sirf ek baar gino ((A, B) aur (B, A) ek hi jodi).
//
// Kitni jodiyan banti hain, wo lautao.
//
// Example 1:  day = [1, 2, 3, 1, 1, 3]   ->   4
//   din 1 wale: index 0, 3, 4 -> jodiyan (0,3) (0,4) (3,4) = 3
//   din 3 wale: index 2, 5    -> jodi (2,5)               = 1
//   kul 4
//
// Example 2:  day = [1, 1, 1, 1]   ->   6
// Example 3:  day = [1, 2, 3]      ->   0
//
// N <= 10^5   (aakhri test me 1 lakh bachche, 1 second ke andar)
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 8
// ============================================================
#include <bits/stdc++.h>
using namespace std;

long long countPairs(vector<int> day)
{
    // yahan likh
    return -1;
}

int passed = 0, total = 0;
void check(vector<int> day, long long expected)
{
    total++;
    long long got = countPairs(day);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "   got: " << got << "   expected: " << expected << "\n";
    }
}

void checkBig()
{
    total++;
    vector<int> a(100000);
    unsigned long long x = 777;
    for (auto &v : a)
    {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        v = (int)((x >> 33) % 365) + 1;
    }
    auto start = chrono::steady_clock::now();
    long long got = countPairs(a);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    if (got == 13700227LL && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << "  (1 lakh, " << sec << " sec)\n";
    }
    else if (got != 13700227LL)
        cout << "FAIL  test " << total << "  (1 lakh) jawab galat   got: " << got << "   expected: 13700227\n";
    else
        cout << "FAIL  test " << total << "  (1 lakh) jawab sahi, par " << sec << " sec laga (1 se zyada)\n";
}

int main()
{
    check({1, 2, 3, 1, 1, 3}, 4);
    check({1, 1, 1, 1}, 6);
    check({1, 2, 3}, 0);
    check({5}, 0);
    check({7, 7}, 1);
    check({2, 1, 2, 1, 2}, 4);
    check({4, 4, 4, 9, 9}, 4);
    checkBig();
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
