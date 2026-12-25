// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// COPY PE (code se PEHLE):
//   DIYA    :
//   SHART   :
//   LAUTANA :
// ============================================================
// WORD BREAK   (LC-139 — REDO_2)
// JOD: Decode Ways ka bhai, bas tukde ki length ab fix nahi
// ============================================================
// Ek string s aur shabdon ki list wordDict di hai.
// Kya s ko tukdon me kaat sakte ho, aise ki HAR tukda wordDict ka koi shabd ho? true / false lautao.
// Ek shabd kitni bhi baar use kar sakte ho.
//
//   s = "leetcode", wordDict = ["leet","code"] -> true
//     kyun: "leet" | "code", dono list me
//   s = "applepenapple", wordDict = ["apple","pen"] -> true
//     kyun: "apple" | "pen" | "apple" (apple do baar chalega)
//   s = "catsandog", wordDict = ["cats","dog","sand","and","cat"] -> false
//     kyun: "cats" | "and" | "og" ya "cat" | "sand" | "og", dono me "og" list me nahi
//
// Tests: 12 (main() me)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

bool solve(int index, string s, unordered_set<string> &st, vector<int> &dp)
{
    if(index >= s.size()){
        return true;
    }

    if(dp[index] != -1){
        return dp[index];
    }

    for (int i = 1; i <= s.size(); i++)
    {
        string temp = s.substr(index, i);
        if (st.find(temp) != st.end() && solve(index + i, s, st, dp))
        {
            return dp[index] = true;
        }
    }
    return dp[index] = false;
}

bool wordBreak(string s, vector<string> &wordDict)
{
    int n = s.size();
    unordered_set<string> st;
    for (auto &it : wordDict)
    {
        st.insert(it);
    }
    vector<int> dp(n + 1, -1);
    return solve(0, s, st, dp);
}

// ---------- checker (ise mat chhed) ----------
int passed = 0, total = 0;
void check(string s, vector<string> wordDict, bool expected)
{
    total++;
    bool got = wordBreak(s, wordDict);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << (got ? "true" : "false") << "  expected=" << (expected ? "true" : "false")
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check("leetcode", {"leet", "code"}, true);
    check("applepenapple", {"apple", "pen"}, true);
    check("catsandog", {"cats", "dog", "sand", "and", "cat"}, false);
    check("a", {"a"}, true);
    check("a", {"b"}, false);
    check("aaaaaaa", {"aaaa", "aaa"}, true);
    check("cars", {"car", "ca", "rs"}, true);
    check("goalspecial", {"go", "goal", "goals", "special"}, true);
    check("bb", {"a", "b", "bbb", "bbbb"}, true);
    check("abcd", {"a", "abc", "b", "cd"}, true);
    check("catsanddog", {"cat", "cats", "and", "sand", "dog"}, true);
    check("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaab",
          {"a", "aa", "aaa", "aaaa", "aaaaa", "aaaaaa", "aaaaaaa", "aaaaaaaa", "aaaaaaaaa", "aaaaaaaaaa"}, false);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
