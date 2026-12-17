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
// SUM OF SUBARRAY MINIMUMS   (LC-907 — NAYA KONA, khaali page)
// ============================================================
// Array arr diya hai. Uske HAR continuous subarray ka minimum nikalo,
// aur saare minimums ka sum return karo.
// Answer bada ho sakta hai, isliye answer % (10^9 + 7) return karo.
//
// Example 1:  arr = [3, 1, 2, 4]         ->  17
//   subarrays: [3] [1] [2] [4] [3,1] [1,2] [2,4] [3,1,2] [1,2,4] [3,1,2,4]
//   minimums :  3   1   2   4    1     1     2      1       1        1     -> sum 17
// Example 2:  arr = [11, 81, 94, 43, 3]  ->  444
//
// 1 <= arr.length <= 3 * 10^4,  1 <= arr[i] <= 3 * 10^4
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 11
//   aakhri 2 = 30,000 elements, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> nextSmaller(vector<int> &heights)
{
    int n = heights.size();
    stack<int> st;
    vector<int> ans(n, n); // ★ default n (-1 NAHI): right ki bahar deewar
    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && heights[st.top()] >= heights[i])
        {
            int tp = st.top();
            st.pop();
            ans[tp] = i; // INDEX store, value nahi: width index se banti
        }
        st.push(i);
    }
    return ans;
}

vector<int> prevSmaller(vector<int> &heights)
{
    int n = heights.size();
    stack<int> st;
    vector<int> ans(n, -1); // default -1: left ki bahar deewar (index 0 se pehle)
    for (int i = n - 1; i >= 0; i--)
    {
        while (!st.empty() && heights[st.top()] > heights[i])
        {
            int tp = st.top();
            st.pop();
            ans[tp] = i;
        }
        st.push(i);
    }
    return ans;
}

int sumSubarrayMins(vector<int> &arr)
{
    int n = arr.size();
    vector<int> ns = nextSmaller(arr);
    vector<int> ps = prevSmaller(arr);

    // for (int i = 0; i < n; i++)
    // {
    //     cout << ns[i] << " " << ps[i] << " " << endl;
    // }

    long long sum = 0;
    int M = 1e9 + 7;
    for (int i = 0; i < n; i++)
    {
        long long l = i - ps[i];
        long long r = ns[i] - i;

        long long totalWays = l * r;
        long long totalSum = arr[i] * totalWays;
        sum = (sum + totalSum) % M;
    }
    return sum;
}

int passed = 0, total = 0;
void check(vector<int> arr, int expected)
{
    total++;
    int got = sumSubarrayMins(arr);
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

// bada test: 30,000 elements (har baar same number banenge)
vector<int> bigInput(int n)
{
    vector<int> a(n);
    unsigned long long x = 777;
    for (int i = 0; i < n; i++)
    {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        a[i] = (int)((x >> 33) % 30000) + 1;
    }
    return a;
}

void checkBig(vector<int> a, int expected, string naam)
{
    total++;
    auto start = chrono::steady_clock::now();
    int got = sumSubarrayMins(a);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    if (got == expected && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << "  (" << naam << ", " << sec << " sec)\n";
    }
    else if (got != expected)
    {
        cout << "FAIL  test " << total << "  (" << naam << ") got: " << got << "   expected: " << expected << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "  (" << naam << ") jawab sahi, par " << sec << " sec laga (1 se zyada)\n";
    }
}

int main()
{
    check({3, 1, 2, 4}, 17);
    check({11, 81, 94, 43, 3}, 444);
    check({1}, 1);
    check({2, 2}, 6);
    check({3, 3, 3}, 18);
    check({1, 2, 3}, 10);
    check({3, 2, 1}, 10);
    check({2, 9, 7, 8, 3, 4, 6, 1}, 117);
    check({5, 1, 5, 1, 5}, 27);
    checkBig(bigInput(30000), 325551758, "30,000 random");
    checkBig(vector<int>(30000, 30000), 449905500, "30,000 sab 30000");
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
