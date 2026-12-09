// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// SUBSETS II — REDO_1   (LC-90, 9-Dec)
// ============================================================
// nums = numbers ki list (DOHRAAYE ho sakte hain).
// Iske saare ALAG subsets lautao (khaali bhi). Ek hi subset do baar nahi aana chahiye.
// Kram kuch bhi chalega.
//
//   nums = [1,2,2] -> [], [1], [1,2], [1,2,2], [2], [2,2]
//     kyun: dono 2 alag index hain, isliye [2,2] chalega.
//           par [1,2] sirf EK baar (pehle 2 se ho ya doosre 2 se, subset wahi hai).
//   nums = [0]     -> [], [0]
//
// Tests: 12 (main() me)
// ============================================================
// COPY GATE (code se PEHLE chat me teen line):
//   1. chhota example + haath ka jawab:
//   2. bada example + haath ka jawab:
//   3. ab tareeka:
// ============================================================
#include <bits/stdc++.h>
using namespace std;

void solve(int index, vector<int> &temp, vector<vector<int>> &ans, vector<int> &nums)
{
    ans.push_back(temp);
    for (int i = index; i < nums.size(); i++)
    {
        if (i != index && nums[i] == nums[i - 1])
            continue;
        temp.push_back(nums[i]);
        solve(i + 1, temp, ans, nums);
        temp.pop_back();
    }
}

vector<vector<int>> subsetsWithDup(vector<int> &nums)
{
    sort(begin(nums), end(nums));
    vector<vector<int>> ans;
    vector<int> temp;
    solve(0, temp, ans, nums);
    return ans;
}

// ---------------- tests (jawab ke andar ka kram aur har subset ka kram, dono sort karke milate hain) ----------------
int passed = 0, total = 0;
vector<vector<int>> norm(vector<vector<int>> v)
{
    for (auto &x : v)
        sort(x.begin(), x.end());
    sort(v.begin(), v.end());
    return v;
}
void check(vector<int> nums, vector<vector<int>> expected)
{
    total++;
    vector<vector<int>> got = norm(subsetsWithDup(nums));
    expected = norm(expected);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got.size() << " subset  expected=" << expected.size()
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
    if (!ok)
    {
        auto show = [](const char *label, vector<vector<int>> &v)
        {
            cout << "     " << label;
            for (auto &s : v)
            {
                cout << "[";
                for (int k = 0; k < (int)s.size(); k++)
                    cout << (k ? "," : "") << s[k];
                cout << "] ";
            }
            cout << "\n";
        };
        show("got      = ", got);
        show("expected = ", expected);
    }
}

int main()
{
    check({1, 2, 2}, {{}, {1}, {1, 2}, {1, 2, 2}, {2}, {2, 2}});
    check({0}, {{}, {0}});
    check({1, 1}, {{}, {1}, {1, 1}});
    check({4, 4, 4, 1, 4}, {{}, {1}, {1, 4}, {1, 4, 4}, {1, 4, 4, 4}, {1, 4, 4, 4, 4}, {4}, {4, 4}, {4, 4, 4}, {4, 4, 4, 4}});
    check({1, 2, 3}, {{}, {1}, {1, 2}, {1, 2, 3}, {1, 3}, {2}, {2, 3}, {3}});
    check({2, 1, 2}, {{}, {1}, {1, 2}, {1, 2, 2}, {2}, {2, 2}});
    check({5, 5, 5}, {{}, {5}, {5, 5}, {5, 5, 5}});
    check({1, 2, 2, 3}, {{}, {1}, {1, 2}, {1, 2, 2}, {1, 2, 2, 3}, {1, 2, 3}, {1, 3}, {2}, {2, 2}, {2, 2, 3}, {2, 3}, {3}});
    check({-1, 0, -1}, {{}, {-1}, {-1, -1}, {-1, -1, 0}, {-1, 0}, {0}});
    check({3, 1, 3, 1}, {{}, {1}, {1, 1}, {1, 1, 3}, {1, 1, 3, 3}, {1, 3}, {1, 3, 3}, {3}, {3, 3}});
    check({7}, {{}, {7}});
    check({1, 2, 3, 4}, {{}, {1}, {1, 2}, {1, 2, 3}, {1, 2, 3, 4}, {1, 2, 4}, {1, 3}, {1, 3, 4}, {1, 4}, {2}, {2, 3}, {2, 3, 4}, {2, 4}, {3}, {3, 4}, {4}});
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
