// ============================================================
// SABSE ZYADA DATA DELETE   (OA ka sawaal, 31-Dec)
// ============================================================
// n dabbe hain, memory[i] = i-th dabbe ka data. Saare number alag-alag.
//
// Ek baari me: koi bhi do dabbe chuno, CHHOTE wala delete ho jaata hai.
// Shart: jo dabba is baari me chuna gaya, wo theek AGLI baari me nahi chuna ja sakta.
// Do dabbe na chun paao to khel khatam.
//
// Sabse zyada kitna data delete ho sakta hai?
//
// Example:  memory = [7,1,8,4,5]   ->   13
//   (7,8) -> 7 delete,  kul 7     bache [1,8,4,5]
//   (4,1) -> 1 delete,  kul 8     bache [8,4,5]
//   (5,8) -> 5 delete,  kul 13    bache [4,8]
//   8 abhi-abhi chuna gaya tha, isliye khatam.
//
// Tests: 12     (asli constraint yaad nahi; yahan n 100000 tak rakha hai)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

long long maximumData(vector<int> &memory)
{
    int n = memory.size();

    if (n < 2)
        return 0;

    sort(begin(memory), end(memory));

    if(n==2) return memory[0];
    if(n==3) return memory[1];

    long long sum = 0;
    for (auto &it : memory)
        sum += it;

    return sum - memory[n-1] - memory[1];
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> memory, long long expected)
{
    total++;
    int n = memory.size();
    string in;
    for (int i = 0; i < n && i < 10; i++)
        in += (i ? "," : "") + to_string(memory[i]);
    if (n > 10)
        in += ",... (" + to_string(n) + " dabbe)";
    long long got = maximumData(memory);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
        cout << "FAIL  test " << total << "\n  input:    [" << in << "]"
             << "\n  got:      " << got << "\n  expected: " << expected << "\n";
}

int main()
{
    check({7, 1, 8, 4, 5}, 13);
    check({4, 2, 9, 6}, 8);
    check({1, 5, 8, 19, 23, 36}, 51);
    check({37, 4, 26, 1, 33, 25, 23}, 108);
    check({10, 20, 30, 40, 50}, 80);
    check({50, 40, 30, 20, 10}, 80);
    check({6, 3}, 3);
    check({5, 9, 2}, 5);
    check({7}, 0);
    check({100, 1, 2, 3, 4, 5, 6}, 19);
    check({1000000000, 999999999, 999999998, 999999997, 999999996}, 2999999993);

    vector<int> bada(100000);
    for (int i = 0; i < 100000; i++)
        bada[i] = 1000000000 - i;
    check(bada, 99993000149998LL);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
