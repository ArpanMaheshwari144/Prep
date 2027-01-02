// Pattern nahi aa raha? Array likho. Kaun jawab me aaya, kaun nahi?
// ============================================================
// ACCOUNTS MERGE   (LC-721, NAYA)
// ============================================================
// Har account me pehle NAAM, phir uski email:
//     accounts[i] = {naam, email1, email2, ...}
//
// Do account me EK BHI email same ho to dono ek hi insaan ke hain.
// Naam same hona kaafi nahi: do alag insaan ka naam ek ho sakta hai.
// Ek insaan ke saare account ka naam hamesha same hoga.
//
// Ek insaan ke saare account jod do aur lautao:
//     {naam, uski saari email SORTED order me, har email ek hi baar}
// Account kis order me aate hain, farak nahi padta.
//
// 1 <= accounts.size() <= 1000
// Ek account me 1 se 9 email
//
// Example:  accounts = [["Ravi","ravi@a","ravi@b"],
//                       ["Ravi","ravi@a","ravi@c"],
//                       ["Meena","meena@a"],
//                       ["Ravi","ravi@z"]]
//
//           ->  [["Ravi","ravi@a","ravi@b","ravi@c"],
//                ["Meena","meena@a"],
//                ["Ravi","ravi@z"]]
//           pehle do me ravi@a same hai. Aakhri Ravi koi aur hai
//
// Tests: 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

class DSU
{
public:
      vector<int> parent, rnk;
      DSU(int n)
      {
            parent.resize(n + 1);
            rnk.assign(n + 1, 0);
            for (int i = 0; i <= n; i++)
                  parent[i] = i;
      }

      int find(int x)
      {
            if (x == parent[x])
            {
                  return x;
            }
            return parent[x] = find(parent[x]);
      }

      void unite(int x, int y)
      {
            int u_x = find(x);
            int u_y = find(y);

            if (u_x == u_y)
                  return;

            if (rnk[u_x] < rnk[u_y])
            {
                  parent[u_x] = u_y;
            }
            else if (rnk[u_y] < rnk[u_x])
            {
                  parent[u_y] = u_x;
            }
            else
            {
                  parent[u_y] = u_x;
                  rnk[u_x]++;
            }
      }
};

vector<vector<string>> accountsMerge(vector<vector<string>> &accounts)
{
      /*
      Input: accounts = [["John","johnsmith@mail.com","john_newyork@mail.com"],
      ["John","johnsmith@mail.com","john00@mail.com"],
      ["Mary","mary@mail.com"],
      ["John","johnnybravo@mail.com"]]

      Output: [["John","john00@mail.com","john_newyork@mail.com","johnsmith@mail.com"],
      ["Mary","mary@mail.com"],
      ["John","johnnybravo@mail.com"]]
      */
      int n = accounts.size();
      DSU ds(n);

      // STEP 1: map (mail -> index) banaya, same mail wale account unite kiye
      unordered_map<string, int> mp;
      for (int i = 0; i < accounts.size(); i++)
      {
            for (int j = 1; j < accounts[i].size(); j++)
            {
                  string account = accounts[i][j];
                  if (mp.count(account) == 0)
                  {
                        mp[account] = i;
                  }
                  else
                  {
                        ds.unite(i, mp[account]);
                  }
            }
      }

      // STEP 2: har leader ki apni list, John ki saari mail ek hi list me
      vector<string> mergeMail[n];
      for (auto &it : mp)
      {
            string mail = it.first;
            int node = ds.find(it.second);
            mergeMail[node].push_back(mail);
      }

      // STEP 3: ans taiyar, sort karke aage naam lagaya
      vector<vector<string>> ans;
      for (int i = 0; i < n; i++)
      {
            if (mergeMail[i].size() == 0)
                  continue;

            sort(begin(mergeMail[i]), end(mergeMail[i]));
            vector<string> temp;
            temp.push_back(accounts[i][0]);
            for (auto &it : mergeMail[i])
            {
                  temp.push_back(it);
            }
            ans.push_back(temp);
      }
      return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void dikhao(string naam, vector<vector<string>> &v)
{
      cout << "  " << naam << "\n";
      if (v.size() > 10 || (!v.empty() && v[0].size() > 20))
      {
            cout << "    (bada hai, " << v.size() << " account)\n";
            return;
      }
      for (auto &a : v)
      {
            cout << "    ";
            for (auto &s : a)
                  cout << s << "  ";
            cout << "\n";
      }
}

void check(vector<vector<string>> accounts, vector<vector<string>> expected)
{
      total++;
      vector<vector<string>> in = accounts;
      vector<vector<string>> got = accountsMerge(accounts);
      sort(got.begin(), got.end());
      sort(expected.begin(), expected.end());
      if (got == expected)
      {
            passed++;
            cout << "PASS  test " << total << "\n";
            return;
      }
      cout << "FAIL  test " << total << "\n";
      dikhao("input:", in);
      dikhao("got:", got);
      dikhao("expected:", expected);
}

int main()
{
      check({{"Ravi", "ravi@a", "ravi@b"}, {"Ravi", "ravi@a", "ravi@c"}, {"Meena", "meena@a"}, {"Ravi", "ravi@z"}},
            {{"Meena", "meena@a"}, {"Ravi", "ravi@a", "ravi@b", "ravi@c"}, {"Ravi", "ravi@z"}});
      check({{"Amit", "a1", "a2"}, {"Amit", "a3"}},
            {{"Amit", "a1", "a2"}, {"Amit", "a3"}});
      check({{"Amit", "a1"}},
            {{"Amit", "a1"}});
      check({{"Amit", "a1", "a2"}, {"Amit", "a2", "a3"}, {"Amit", "a3", "a4"}},
            {{"Amit", "a1", "a2", "a3", "a4"}});
      check({{"Amit", "a1", "a2"}, {"Amit", "a3", "a4"}, {"Amit", "a2", "a3"}},
            {{"Amit", "a1", "a2", "a3", "a4"}});
      check({{"Amit", "a1", "a1"}},
            {{"Amit", "a1"}});
      check({{"Amit", "x"}, {"Amit", "x"}},
            {{"Amit", "x"}});
      check({{"Gopal", "g3", "g1", "g2"}, {"Kiran", "k1"}, {"Gopal", "g9", "g3"}},
            {{"Gopal", "g1", "g2", "g3", "g9"}, {"Kiran", "k1"}});
      check({{"Sita", "s5", "s1"}, {"Gita", "g1", "g2"}, {"Sita", "s2", "s5"}, {"Gita", "g4"}, {"Gita", "g2", "g3"}},
            {{"Gita", "g1", "g2", "g3"}, {"Gita", "g4"}, {"Sita", "s1", "s2", "s5"}});
      check({{"Om", "o1"}, {"Om", "o2"}, {"Om", "o3"}, {"Om", "o1", "o2", "o3"}},
            {{"Om", "o1", "o2", "o3"}});
      check({{"Dev", "d1", "d2"}, {"Dev", "d3", "d4"}, {"Dev", "d5", "d6"}, {"Dev", "d6", "d1"}},
            {{"Dev", "d1", "d2", "d5", "d6"}, {"Dev", "d3", "d4"}});

      vector<vector<string>> big;
      vector<string> sab = {"Raju"};
      for (int i = 0; i < 1000; i++)
            big.push_back({"Raju", "r" + to_string(1000 + i), "r" + to_string(1001 + i)});
      for (int i = 0; i <= 1000; i++)
            sab.push_back("r" + to_string(1000 + i));
      check(big, {sab});

      cout << "\n"
           << passed << " / " << total << " PASS\n";
      return 0;
}
