// ============================================================
// LONGEST SUBSEQUENCE WITH LIMITED SUM   (LC-2389, NAYA)
// ============================================================
// nums = n number,   queries = m sawaal.
//
// Har queries[i] ke liye batao: nums me se zyada se zyada KITNE
// number chun sakte ho, jinka jod queries[i] ya usse kam rahe?
//
// Subsequence = kuch number hata do, bache hue apne hi order me.
// Jawab ek array, queries wale hi order me.
//
// 1 <= nums.size(), queries.size() <= 1000
// 1 <= nums[i], queries[i] <= 1000000
//
// Example 1:  nums = [4,5,2,1]   queries = [3,10,21]   ->  [2,3,4]
//             3  :  2 + 1 = 3             2 number
//             10 :  4 + 5 + 1 = 10        3 number
//             21 :  4 + 5 + 2 + 1 = 12    chaaron
//
// Example 2:  nums = [2,3,4,5]   queries = [1]         ->  [0]
//             sabse chhota 2 bhi 1 se bada
//
// Tests: 12  (aakhri 1000 x 1000)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> answerQueries(vector<int> &nums, vector<int> &queries)
{
    sort(begin(nums), end(nums));
    for (int i = 1; i < nums.size(); i++)
    {
        nums[i] += nums[i - 1];
    }

    vector<int> ans;
    for (auto &it : queries)
    {
        int index = upper_bound(begin(nums), end(nums), it) - begin(nums);
        ans.push_back(index);
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void show(string name, const vector<int> &a)
{
    cout << "  " << name;
    for (int x : a)
        cout << x << " ";
    cout << "\n";
}

void check(vector<int> nums, vector<int> queries, vector<int> expected)
{
    total++;
    vector<int> n = nums, q = queries;
    vector<int> got = answerQueries(nums, queries);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n";
    show("nums:     ", n);
    show("queries:  ", q);
    show("got:      ", got);
    show("expected: ", expected);
}

void checkBig()
{
    total++;
    int n = 1000;
    vector<int> nums(n), queries(n);
    for (int i = 0; i < n; i++)
    {
        nums[i] = (i * 7919LL) % 5000 + 1;
        queries[i] = (i * 104729LL) % 1000000 + 1;
    }
    vector<int> got = answerQueries(nums, queries);
    long long cs = 0;
    for (int x : got)
        cs = (cs * 31 + x) % 1000000007;
    if ((int)got.size() == n && cs == 339282927LL)
    {
        passed++;
        cout << "PASS  test " << total << "  (1000 x 1000)\n";
    }
    else
        cout << "FAIL  test " << total << "  (1000 x 1000) jawab galat\n";
}

int main()
{
    check({4, 5, 2, 1}, {3, 10, 21}, {2, 3, 4});
    check({2, 3, 4, 5}, {1}, {0});
    check({1}, {1}, {1});
    check({5}, {4, 5, 6}, {0, 1, 1});
    check({3, 3, 3}, {3, 6, 8, 9, 10}, {1, 2, 2, 3, 3});
    check({10, 1, 1, 1}, {2, 3, 12, 13}, {2, 3, 3, 4});
    check({7, 2, 9, 4}, {22, 21, 13, 12, 6, 5, 2, 1}, {4, 3, 3, 2, 2, 1, 1, 0});
    check({1000000}, {999999, 1000000}, {0, 1});
    check({1, 1, 1, 1, 1}, {5, 1, 3}, {5, 1, 3});
    check({6, 1, 8, 3}, {4, 4, 10}, {2, 2, 3});
    check({1000000, 1000000, 500000}, {500000, 1000000, 499999}, {1, 1, 0});
    checkBig();

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
