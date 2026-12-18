// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// ============================================================
// COPY PE (code se PEHLE, chat me teen line):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
// ============================================================
// STRENGTH OF SOLDIERS   (asli OA: TELSTRA iMocha, 16-Dec — REDO_1, sheet BAND, khaali page)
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
// n <= 10^5,  1 <= strength[i] <= 10^6
//
// Example 1:  18 7 9 2    ->   2 18 18 0
// Example 2:  1 2 3 4 5   ->   3 5 5 1 1
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 10
//   10va = 1 lakh soldiers, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> replacements(vector<int> nums)
{
    vector<int> ans;
    vector<int> dummy = nums;
    sort(begin(dummy), end(dummy));
    for (int i = 0; i < nums.size(); i++)
    {
        int limit = 3 * nums[i];
        int low = 0, high = nums.size() - 1, j = -1;
        while (low <= high) // <= 2,7, 9, 18 ke liye chalao, apne aap pata chala lo; < high kyun? jab high 2 pe aayega
        {
            int mid = low + (high - low) / 2;
            if (dummy[mid] <= limit)
            {
                j = mid;
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }
        if (j == 0)
        {
            ans.push_back(0);
        }
        else
        {
            int diff = abs(nums[i] - dummy[j]);
            int diff2 = abs(nums[i] - dummy[0]);
            if (diff >= diff2)
            {
                ans.push_back(dummy[j]);
            }
            else
            {
                ans.push_back(dummy[0]);
            }
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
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
