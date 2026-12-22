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
// PALINDROME PARTITIONING   (LC-131 — REDO_1, 22-Dec; pehle ~5 min khud, phir sheet ka fisla dabba)
// ============================================================
// Ek string s di hai. Use TUKDON me kaato, aise ki har tukda PALINDROME ho.
// Kaatne ke SAARE tareeke lautao (har tareeka = tukdon ki list). Kram se farak nahi padta.
//
// Example 1:  s = "aab"  ->  [["a","a","b"], ["aa","b"]]
//   "aab" khud palindrome nahi, "ab" bhi nahi, isliye bas ye do.
// Example 2:  s = "a"    ->  [["a"]]
// Example 3:  s = "efe"  ->  [["e","f","e"], ["efe"]]
//
// 1 <= s.length <= 16, sirf chhote English letters
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

bool isPalindrome(string &s, int l, int r)
{
    while (l <= r)
    {
        if (s[l] != s[r])
            return false;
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

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
string dikhao(vector<vector<string>> v)
{
    string r = "[";
    for (int i = 0; i < v.size(); i++)
    {
        r += (i ? ", [" : "[");
        for (int j = 0; j < v[i].size(); j++)
            r += (j ? "," : "") + v[i][j];
        r += "]";
    }
    return r + "]";
}

void check(string s, vector<vector<string>> expected)
{
    total++;
    vector<vector<string>> got = partition(s);
    sort(got.begin(), got.end());
    sort(expected.begin(), expected.end());
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
        cout << "FAIL  test " << total << "   s = \"" << s << "\"\n   got:      " << dikhao(got) << "\n   expected: " << dikhao(expected) << "\n";
}

int main()
{
    check("aab", {{"aa", "b"}, {"a", "a", "b"}});
    check("a", {{"a"}});
    check("efe", {{"efe"}, {"e", "f", "e"}});
    check("ab", {{"a", "b"}});
    check("aaa", {{"aaa"}, {"a", "aa"}, {"aa", "a"}, {"a", "a", "a"}});
    check("aba", {{"aba"}, {"a", "b", "a"}});
    check("abba", {{"abba"}, {"a", "bb", "a"}, {"a", "b", "b", "a"}});
    check("racecar", {{"racecar"}, {"r", "aceca", "r"}, {"r", "a", "cec", "a", "r"}, {"r", "a", "c", "e", "c", "a", "r"}});
    check("abc", {{"a", "b", "c"}});
    check("aaaa", {{"aaaa"}, {"a", "aaa"}, {"aa", "aa"}, {"a", "a", "aa"}, {"aaa", "a"}, {"a", "aa", "a"}, {"aa", "a", "a"}, {"a", "a", "a", "a"}});
    check("bb", {{"bb"}, {"b", "b"}});
    check("abbab", {{"a", "b", "bab"}, {"abba", "b"}, {"a", "bb", "a", "b"}, {"a", "b", "b", "a", "b"}});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
