// ============================================================
// SLIDING WINDOW MAXIMUM   (LC-239 — REDO_2)
// ============================================================
// PEHLE YE: copy-pen uthao. Sheet kholne se pehle thodi der khud yaad karo,
// na aaye to sheet (02_SLIDING_WINDOW.md, fisla dabba khula hai).
//
// nums[] + window-size k. har size-k window ka MAXIMUM nikaalo -> answer array.
// window ek-ek step slide karti (left->right). n-k+1 windows banti.
//
//   nums=[1,3,-1,-3,5,3,6,7], k=3 -> [3,3,5,5,6,7]
//     [1 3 -1]      -> 3
//       [3 -1 -3]   -> 3
//         [-1 -3 5] -> 5   ... aise aage.
//
// COPY GATE (code se pehle teen line):
//   (1) chhota example + haath ka jawab:
//   (2) bada example + jawab:
//   (3) pattern / DS:
//
// 12 test neeche main() me hain.
// ============================================================

#include <bits/stdc++.h>
using namespace std;

vector<int> maxSlidingWindow(vector<int> &nums, int k)
{
    vector<int> ans;
    deque<int> dq;
    for (int i = 0; i < nums.size(); i++)
    {
        if (!dq.empty() && dq.front() == i - k)
        {
            dq.pop_front();
        }
        while (!dq.empty() && nums[dq.back()] <= nums[i])
        {
            dq.pop_back();
        }
        dq.push_back(i);
        if (i >= k - 1)
        {
            ans.push_back(nums[dq.front()]);
        }
    }
    return ans;
}

// ---- test helper (ise mat chhed) ----
int passed = 0, total = 0;
void check(vector<int> got, vector<int> exp, const string &label)
{
    total++;
    bool ok = (got == exp);
    if (ok)
        passed++;
    cout << label << " -> got [";
    for (int i = 0; i < (int)got.size(); i++)
        cout << got[i] << (i + 1 < (int)got.size() ? "," : "");
    cout << "] | exp [";
    for (int i = 0; i < (int)exp.size(); i++)
        cout << exp[i] << (i + 1 < (int)exp.size() ? "," : "");
    cout << "]" << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    vector<int> a1 = {1, 3, -1, -3, 5, 3, 6, 7};
    check(maxSlidingWindow(a1, 3), {3, 3, 5, 5, 6, 7}, "test 1");
    vector<int> a2 = {1};
    check(maxSlidingWindow(a2, 1), {1}, "test 2");
    vector<int> a3 = {1, -1};
    check(maxSlidingWindow(a3, 1), {1, -1}, "test 3");
    vector<int> a4 = {9, 11};
    check(maxSlidingWindow(a4, 2), {11}, "test 4");
    vector<int> a5 = {4, -2};
    check(maxSlidingWindow(a5, 2), {4}, "test 5");
    vector<int> a6 = {5, 2, 3, 1, 1};
    check(maxSlidingWindow(a6, 3), {5, 3, 3}, "test 6");
    vector<int> a7 = {1, 1, 1, 1};
    check(maxSlidingWindow(a7, 2), {1, 1, 1}, "test 7");
    vector<int> a8 = {7, 2, 4};
    check(maxSlidingWindow(a8, 2), {7, 4}, "test 8");
    vector<int> a9 = {1, 3, 1, 2, 0, 5};
    check(maxSlidingWindow(a9, 3), {3, 3, 2, 5}, "test 9");
    vector<int> a10 = {9, 8, 7, 6, 5};
    check(maxSlidingWindow(a10, 3), {9, 8, 7}, "test 10");
    vector<int> a11 = {1, 2, 3, 4, 5};
    check(maxSlidingWindow(a11, 5), {5}, "test 11");
    vector<int> a12 = {-7, -8, 7, 5, 7, 1, 6, 0};
    check(maxSlidingWindow(a12, 4), {7, 7, 7, 7, 7}, "test 12");

    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
