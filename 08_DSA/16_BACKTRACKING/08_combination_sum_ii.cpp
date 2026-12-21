// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COMBINATION SUM II   (LC-40 — NAYA)
// ============================================================
// candidates = numbers ki list (DOHRAAYE ho sakte hain), aur ek target.
// Saare ALAG combination lautao jinka jod = target.
// Har number (har index) ek combination me ZYADA SE ZYADA EK BAAR.
// Ek hi combination do baar nahi aana chahiye. Kram kuch bhi chalega.
//
//   candidates = [10,1,2,7,6,1,5], target = 8 -> [1,1,6], [1,2,5], [1,7], [2,6]
//     kyun: dono 1 alag index hain, isliye [1,1,6] chalega.
//           par [1,7] sirf EK baar (pehle 1 se ho ya doosre 1 se, combination wahi hai).
//   candidates = [2,5,2,1,2], target = 5 -> [1,2,2], [5]
//
// Tests: 12 (main() me)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

void solve(vector<int> &candidates, int target, vector<vector<int>> &ans, int index, vector<int> &temp)
{
    if (target < 0)
        return;

    if (target == 0)
    {
        ans.push_back(temp);
        return;
    }

    for (int i = index; i < candidates.size(); i++)
    {
        if (i != index && candidates[i] == candidates[i - 1])
            continue;
        temp.push_back(candidates[i]);                               // CHOOSE
        solve(candidates, target - candidates[i], ans, i + 1, temp); // EXPLORE (i -> reuse)
        temp.pop_back();                                             // UN-CHOOSE
    }
}

vector<vector<int>> combinationSum2(vector<int> &candidates, int target)
{
    // sort kar do, dupe skip aaju-baaju ke; warna 10, 1, 2, 7, 6, 1, 5 isme 1,2, 6 and 1,2,6 do baar aa jaayega
    sort(begin(candidates), end(candidates));
    vector<vector<int>> ans;
    vector<int> temp;
    solve(candidates, target, ans, 0, temp);
    return ans;
}

// ---------------- tests (jawab ke andar ka kram aur har combination ka kram, dono sort karke milate hain) ----------------
int passed = 0, total = 0;
vector<vector<int>> norm(vector<vector<int>> v)
{
    for (auto &x : v)
        sort(x.begin(), x.end());
    sort(v.begin(), v.end());
    return v;
}
void check(vector<int> candidates, int target, vector<vector<int>> expected)
{
    total++;
    vector<vector<int>> got = norm(combinationSum2(candidates, target));
    expected = norm(expected);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got.size() << " combination  expected=" << expected.size()
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({10, 1, 2, 7, 6, 1, 5}, 8, {{1, 1, 6}, {1, 2, 5}, {1, 7}, {2, 6}});
    check({2, 5, 2, 1, 2}, 5, {{1, 2, 2}, {5}});
    check({1, 1, 1, 1}, 2, {{1, 1}});
    check({2}, 1, {});
    check({1}, 1, {{1}});
    check({3, 3, 3}, 6, {{3, 3}});
    check({1, 2, 3, 4}, 10, {{1, 2, 3, 4}});
    check({5, 5, 5, 5}, 15, {{5, 5, 5}});
    check({4, 4, 2, 1, 4, 2, 2, 1, 3}, 6, {{1, 1, 2, 2}, {1, 1, 4}, {1, 2, 3}, {2, 2, 2}, {2, 4}});
    check({10, 20, 30}, 5, {});
    check({1, 1, 2, 2}, 3, {{1, 2}});
    check({2, 3, 5}, 8, {{3, 5}});
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
