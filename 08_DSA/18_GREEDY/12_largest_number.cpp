// ============================================================
// LARGEST NUMBER   (LC-179, NAYA)
// ============================================================
// Kuch number diye hain (0 ya usse bade). Inhe kisi bhi order me
// ek ke baad ek chipka do, taaki sabse BADA number bane.
//
// Har number poora ka poora chipkega, beech se toda nahi jaayega.
// Jawab bahut lamba ho sakta hai, isliye STRING me lautana hai.
//
// 1 <= nums.size() <= 100,   0 <= nums[i] <= 1000000000
//
// Example 1:  nums = [10, 2]              ->  "210"
//             10 pehle: 102      2 pehle: 210
//
// Example 2:  nums = [3, 30, 34, 5, 9]    ->  "9534330"
//
// Tests: 14  (aakhri 100 number)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

static bool cmp(int a, int b)
{
    string s1 = to_string(a);
    string s2 = to_string(b);

    return (s1 + s2) > (s2 + s1); // badewala pehle
}

string largestNumber(vector<int> &nums)
{
    sort(begin(nums), end(nums), cmp);

    if (nums[0] == 0)
    {
        return "0";
    }

    string ans = "";
    for (auto &it : nums)
    {
        ans += to_string(it);
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> nums, string expected)
{
    total++;
    vector<int> in = nums;
    string got = largestNumber(nums);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n  nums:     ";
    for (int x : in)
        cout << x << " ";
    cout << "\n  got:      " << got << "\n  expected: " << expected << "\n";
}

void checkBig()
{
    total++;
    vector<int> nums;
    for (int i = 0; i < 100; i++)
        nums.push_back((i * 7919LL + 13) % 1000);
    string got = largestNumber(nums);
    long long cs = 0;
    for (char c : got)
        cs = (cs * 31 + c) % 1000000007;
    if (cs == 217808832LL)
    {
        passed++;
        cout << "PASS  test " << total << "  (100 number)\n";
    }
    else
        cout << "FAIL  test " << total << "  (100 number) jawab galat\n";
}

int main()
{
    check({10, 2}, "210");
    check({3, 30, 34, 5, 9}, "9534330");
    check({1}, "1");
    check({10}, "10");
    check({0, 0}, "0");
    check({0, 1}, "10");
    check({12, 121}, "12121");
    check({432, 43243}, "43243432");
    check({8308, 8308, 830}, "83088308830");
    check({111311, 1113}, "1113111311");
    check({1000000000, 999999999, 1000000000}, "99999999910000000001000000000");
    check({7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7}, "77777777777777777777");
    check({34323, 3432, 34, 343, 5, 0}, "5343433432343230");
    checkBig();

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
