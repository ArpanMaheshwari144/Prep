// Pattern nahi aa raha? Array likho. Kaun jawab me aaya, kaun nahi?
// ============================================================
// LONGEST PALINDROMIC SUBSEQUENCE   (LC-516, NAYA)
// ============================================================
// Ek string s di hai. Uski sabse LAMBI subsequence jo palindrome ho,
// uski LENGTH lautao.
//
// Subsequence = beech se kuch bhi chhod sakte ho, par order wahi rahega.
//
// 1 <= s.size() <= 1000
// s me sirf chhote letters
//
// Example 1:  s = "bbbab"
//             -> 4        "bbbb"   (beech ka a chhoda)
//
// Example 2:  s = "agbcba"
//             -> 5        "abcba"  (g chhoda)
//
// Tests: 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int solve(const string &s1, const string &s2, int i, int j, vector<vector<int>> &dp)
{
      if (i < 0 || j < 0)
      {
            return 0;
      }

      if (dp[i][j] != -1)
      {
            return dp[i][j];
      }

      if (s1[i] == s2[j])
      {
            return dp[i][j] = 1 + solve(s1, s2, i - 1, j - 1, dp);
      }
      return dp[i][j] = max(solve(s1, s2, i - 1, j, dp), solve(s1, s2, i, j - 1, dp));
}

int longestCommonSubsequence(string s1, string s2)
{
      int m = s1.size();
      int n = s2.size();
      vector<vector<int>> dp(m + 1, vector<int>(n + 1, -1));
      return solve(s1, s2, m - 1, n - 1, dp);
}

int longestPalindromeSubseq(string s)
{
      string p = s;
      reverse(begin(p), end(p));
      return longestCommonSubsequence(s, p);
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(string s, int expected)
{
      total++;
      int got = longestPalindromeSubseq(s);
      if (got == expected)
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
      cout << "  got      : " << got << "\n";
      cout << "  expected : " << expected << "\n";
}

int main()
{
      check("bbbab", 4);
      check("agbcba", 5);
      check("cbbd", 2);
      check("a", 1);
      check("ab", 1);
      check("aa", 2);
      check("racecar", 7);
      check("abcdef", 1);
      check("character", 5);
      check("abcda", 3);
      check("euazbipzncptldueeuechubrcourfpftcebikrxhybkymimgvldiwqvkszfycvqyvtiwfckexmowcxztkfyzqovbtmzpxojfofbvwnncajvrvdbvjhcrameamcfmcoxryjukhpljwszknhiypvyskmsujkuggpztltpgoctknpvyhqzwbxvjwhzzhjxvbmehfvllurfqmyxvhtvhlmuyqtxbmiwnfvphvx", 69);

      string big = "";
      for (int i = 0; i < 500; i++)
            big += "ab";
      check(big, 999);

      cout << "\n"
           << passed << " / " << total << " PASS\n";
      return 0;
}
