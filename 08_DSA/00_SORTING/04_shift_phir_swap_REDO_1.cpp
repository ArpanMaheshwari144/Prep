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
// SHIFT PHIR SWAP SE SORT   (asli OA: PAYPAL HackerRank, REDO_1)
// JOD: CYCLIC SORT ka bhai. Wahan sirf swap the, yahan pehle shift bhi kar sakte.
// ============================================================
// Array 1 se n tak ke numbers ka mix hai (har number ek baar). Ise sorted [1, 2, ..., n] banana hai,
// KAM SE KAM operations me.
//
// Do operation:
//   1. SHIFT: poora array ek jagah LEFT ghumao (pehla element sabse peeche).  [5,3,2,1,4] -> [3,2,1,4,5]
//   2. SWAP : koi bhi 2 element aapas me badlo.
//
// SHART: ek baar swap kiya, uske baad shift NAHI. Pehle saare shift, phir swap.
//
// Example 1:  [5, 3, 2, 1, 4]   ->  2
//   1 shift -> [3,2,1,4,5], phir 3 aur 1 swap -> [1,2,3,4,5].  (bina shift ke 3 swap lagte)
// Example 2:  [1, 2, 3, 4, 5]   ->  0
// Example 3:  [2, 1]            ->  1
//
// (OA ke constraints yaad nahi; yahan n <= 2000, bada test 1 second ke andar)
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 12
//   12va = 2000 elements
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int cyclicSort(vector<int> arr)
{
    int n = arr.size();
    int swaps = 0, i = 0;
    while (i < n)
    {
        if (i + 1 != arr[i])
        {
            int index = arr[i] - 1;
            swap(arr[i], arr[index]);
            swaps++;
        }
        else
        {
            i++;
        }
    }
    return swaps++;
}

int countMinimumOperations(vector<int> arr)
{
    int n = arr.size();
    int shifts = 0;
    int ans = INT_MAX;
    for (int i = 0; i < n; i++)
    {
        ans = min(ans, shifts + cyclicSort(arr));
        arr.push_back(arr[0]);
        arr.erase(arr.begin());
        shifts++;
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> arr, int expected)
{
    total++;
    int got = countMinimumOperations(arr);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  input:    ";
        for (int v : arr)
            cout << v << " ";
        cout << "\n  got:      " << got << "\n  expected: " << expected << "\n";
    }
}

// bada test: 1..n ka mix (har baar same banega)
vector<int> bigInput(int n)
{
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    unsigned long long seed = 99;
    for (int i = n - 1; i > 0; i--)
    {
        seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
        int j = (int)((seed >> 33) % (i + 1));
        swap(a[i], a[j]);
    }
    return a;
}

void checkBig()
{
    total++;
    vector<int> a = bigInput(2000);
    auto start = chrono::steady_clock::now();
    int got = countMinimumOperations(a);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    if (got == 1991 && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << "  (2000, " << sec << " sec)\n";
    }
    else if (got != 1991)
    {
        cout << "FAIL  test " << total << "  (2000) got: " << got << "   expected: 1991\n";
    }
    else
    {
        cout << "FAIL  test " << total << "  (2000) jawab sahi, par " << sec << " sec laga (1 se zyada)\n";
    }
}

int main()
{
    check({5, 3, 2, 1, 4}, 2);
    check({1, 2, 3, 4, 5}, 0);
    check({1}, 0);
    check({2, 1}, 1);
    check({2, 3, 4, 5, 1}, 4);
    check({3, 4, 5, 1, 2}, 3);
    check({5, 4, 3, 2, 1}, 2);
    check({2, 1, 4, 3}, 2);
    check({4, 1, 2, 3}, 1);
    check({3, 1, 2, 6, 4, 5}, 2);
    check({2, 3, 1, 5, 6, 4}, 4);
    checkBig();
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
