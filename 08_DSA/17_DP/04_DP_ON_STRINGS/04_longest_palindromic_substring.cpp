// Pattern nahi aa raha? Array likho. Kaun jawab me aaya, kaun nahi?
// ============================================================
// LONGEST PALINDROMIC SUBSTRING   (LC-5, NAYA)
// ============================================================
// Ek string s di hai. Uska sabse LAMBA substring lautao jo palindrome ho
// (seedha padho ya ulta, same).
//
// Substring = lagataar tukda, beech se kuch chhod nahi sakte.
// Same length ke kai ho to koi bhi ek lautao.
//
// 1 <= s.size() <= 1000
// s me sirf letters aur digits
//
// Example 1:  s = "babad"
//             -> "bab"        ("aba" bhi sahi, dono 3 lambe)
//
// Example 2:  s = "cbbd"
//             -> "bb"         "cbbd" ulta "dbbc", same nahi. 3 wala bhi koi nahi
//
// Tests: 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int solve(string &s, int i, int j, vector<vector<int>> &dp)
{
      if (i >= j)
      {
            return 1;
      }

      if (dp[i][j] != -1)
      {
            return dp[i][j];
      }

      if (s[i] == s[j])
      {
            return dp[i][j] = solve(s, i + 1, j - 1, dp);
      }
      return 0;
}

string longestPalindrome(string s)
{
      int n = s.size();
      vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));
      int startingIndex = 0;
      int maxLen = INT_MIN;
      for (int i = 0; i < n; i++)
      {
            for (int j = i; j < n; j++)
            {
                  if (solve(s, i, j, dp))
                  {
                        if (j - i + 1 > maxLen)
                        {
                              maxLen = j - i + 1;
                              startingIndex = i;
                        }
                  }
            }
      }
      return s.substr(startingIndex, maxLen);
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(string s, int expectedLen, string misaal)
{
      total++;
      string got = longestPalindrome(s);
      string ulta(got.rbegin(), got.rend());

      bool ok = (int)got.size() == expectedLen && got == ulta && s.find(got) != string::npos;
      if (ok)
      {
            passed++;
            cout << "PASS  test " << total << "\n";
            return;
      }
      cout << "FAIL  test " << total << "\n";
      if (s.size() <= 40)
            cout << "  s        : \"" << s << "\"\n";
      else
            cout << "  s        : (bada hai, length " << s.size() << ")\n";
      if (got.size() <= 40)
            cout << "  got      : \"" << got << "\"  length " << got.size() << "\n";
      else
            cout << "  got      : (bada hai, length " << got.size() << ")\n";
      cout << "  expected : " << misaal << "  length " << expectedLen << "\n";
}

int main()
{
      check("babad", 3, "\"bab\" ya \"aba\"");
      check("cbbd", 2, "\"bb\"");
      check("a", 1, "\"a\"");
      check("ac", 1, "\"a\" ya \"c\"");
      check("aa", 2, "\"aa\"");
      check("racecar", 7, "\"racecar\"");
      check("aaaa", 4, "\"aaaa\"");
      check("forgeeksskeegfor", 10, "\"geeksskeeg\"");
      check("xyzabccba", 6, "\"abccba\"");
      check("abacdfgdcaba", 3, "\"aba\"");
      check("noonabcdedcb", 7, "\"bcdedcb\"");

      string big = string(499, 'a') + "b" + string(500, 'a');
      check(big, 999, "499 a, phir b, phir 499 a");

      cout << "\n"
           << passed << " / " << total << " PASS\n";
      return 0;
}
