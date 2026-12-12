// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// PALINDROME PARTITIONING   (LC-131 — NAYA MAAL)
// ============================================================
// string s ko TUKDON me kaato, har tukda PALINDROME ho.
// Aise SAARE tareeke lautao (har tareeka = tukdon ki list).
//
//   "aab" -> [["a","a","b"], ["aa","b"]]
//
// Tests (neeche main() me, kram se farak nahi padta, khud PASS/FAIL batayega):
//   "aab"     -> 2 tareeke
//   "a"       -> 1
//   "ab"      -> 1
//   "aaa"     -> 4
//   "aba"     -> 2
//   "abba"    -> 3
//   "racecar" -> 4
//   "abc"     -> 1
//   "aaaa"    -> 8
//   "efe"     -> 2
//   "bb"      -> 2
//   "abbab"   -> 4
// ============================================================

#include <bits/stdc++.h>
using namespace std;

bool isPalindrome(string &s, int l, int r)
{
    while (l <= r)
    {
        if (s[l] != s[r])
        {
            return false;
        }
        l++;
        r--;
    }
    return true;
}

void solve(string &s, int index, vector<string> curr, vector<vector<string>> &ans)
{
    if (index >= s.size())
    {
        ans.push_back(curr);
        return;
    }

    for (int i = index; i < s.size(); i++)
    {
        if (isPalindrome(s, index, i))
        {
            curr.push_back(s.substr(index, i - index + 1));
            solve(s, i + 1, curr, ans);
            curr.pop_back();
        }
    }
}

vector<vector<string>> partition(string s)
{
    vector<vector<string>> ans;
    vector<string> curr;
    solve(s, 0, curr, ans);
    return ans;
}

// ---- test helper (ise mat chhed) ----
vector<vector<string>> brute(const string &s)
{
    vector<vector<string>> res;
    int n = s.size();
    for (int mask = 0; mask < (1 << (n - 1)); mask++)
    {
        vector<string> parts;
        string cur = "";
        bool ok = true;
        for (int i = 0; i < n; i++)
        {
            cur += s[i];
            if (i == n - 1 || (mask >> i & 1))
            {
                string r = cur;
                reverse(r.begin(), r.end());
                if (r != cur)
                {
                    ok = false;
                    break;
                }
                parts.push_back(cur);
                cur = "";
            }
        }
        if (ok)
            res.push_back(parts);
    }
    return res;
}

int main()
{
    vector<string> t = {"aab", "a", "ab", "aaa", "aba", "abba", "racecar", "abc", "aaaa", "efe", "bb", "abbab"};
    for (int i = 0; i < (int)t.size(); i++)
    {
        auto got = partition(t[i]);
        auto exp = brute(t[i]);
        sort(got.begin(), got.end());
        sort(exp.begin(), exp.end());
        cout << "case" << i + 1 << " (\"" << t[i] << "\") -> got " << got.size() << " | exp " << exp.size()
             << (got == exp ? "   PASS" : "   *** FAIL ***") << "\n";
    }
    return 0;
}
