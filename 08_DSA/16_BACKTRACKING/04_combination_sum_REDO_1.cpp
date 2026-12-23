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
// COMBINATION SUM   (LC-39, Medium, REDO_1, 23-Dec)
// JOD: SUBSETS ka bhai. Bas ab jod target banna chahiye, aur ek number kitni bhi baar le sakte.
// ============================================================
// candidates[] me saare number ALAG-ALAG hain (sab plus), aur ek target diya hai.
// Wo SAARE combinations lautao jinka jod == target.
// Ek hi number kitni bhi baar le sakte ho.
// Do combination alag tab, jab kisi number ki ginti alag ho: [2,2,3] aur [2,3,2] EK hi hain.
// Order kuch bhi chalega.
//
// Example 1:  candidates = [2,3,6,7],  target = 7   ->  [[2,2,3], [7]]
//   2 + 2 + 3 = 7 (2 do baar liya),  7 khud = 7
// Example 2:  candidates = [2,3,5],    target = 8   ->  [[2,2,2,2], [2,3,3], [3,5]]
// Example 3:  candidates = [2],        target = 1   ->  []
//
// 1 <= candidates.length <= 30,  2 <= candidates[i] <= 40,  1 <= target <= 40
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 11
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
        temp.push_back(candidates[i]);
        solve(candidates, target - candidates[i], ans, i, temp);
        temp.pop_back();
    }
}

vector<vector<int>> combinationSum(vector<int> &candidates, int target)
{
    vector<vector<int>> ans;
    vector<int> temp;
    solve(candidates, target, ans, 0, temp);
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
string likho(const vector<vector<int>> &v)
{
    string s = "[";
    for (auto &x : v)
    {
        s += " [";
        for (int n : x)
            s += " " + to_string(n);
        s += " ]";
    }
    return s + " ]";
}
void check(vector<int> cand, int target, vector<vector<int>> expected)
{
    total++;
    vector<int> in = cand;
    vector<vector<int>> got = combinationSum(cand, target);
    for (auto &v : got)
        sort(v.begin(), v.end());
    sort(got.begin(), got.end());
    sort(expected.begin(), expected.end());
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  candidates: ";
        for (int v : in)
            cout << v << " ";
        cout << "  target: " << target << "\n  got:      " << likho(got) << "\n  expected: " << likho(expected) << "\n";
    }
}

int main()
{
    check({2, 3, 6, 7}, 7, {{2, 2, 3}, {7}});
    check({2, 3, 5}, 8, {{2, 2, 2, 2}, {2, 3, 3}, {3, 5}});
    check({2}, 1, {});
    check({2}, 4, {{2, 2}});
    check({7, 3, 2}, 7, {{2, 2, 3}, {7}});
    check({3}, 9, {{3, 3, 3}});
    check({5, 10}, 3, {});
    check({2, 4, 6}, 7, {});
    check({8, 7, 4, 3}, 11, {{3, 4, 4}, {3, 8}, {4, 7}});
    check({2, 3, 4, 5}, 10, {{2, 2, 2, 2, 2}, {2, 2, 2, 4}, {2, 2, 3, 3}, {2, 3, 5}, {2, 4, 4}, {3, 3, 4}, {5, 5}});
    check({40, 2, 20}, 40, {{2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}, {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 20}, {20, 20}, {40}});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
