// ============================================================
// REORGANIZE STRING   (LC-767 — REDO_2, 29-Dec)
// JOD: Last Stone Weight ka bhai
// ============================================================
// Ek string s. Uske character aage-peeche karke aisi string lautao
// jisme koi do SAME character saath-saath na hon.
// Koi bhi ek sahi jawab chalega. Ho hi na sake to "" lautao.
//
// 1 <= s.size() <= 500,   s me sirf chhote akshar (a-z)
//
// Example 1:  "aab"    ->   "aba"
// Example 2:  "aaab"   ->   ""
//
// Tests: 14
// ============================================================
#include <bits/stdc++.h>
using namespace std;

string reorganizeString(string s)
{
    unordered_map<char, int> mp;
    for (auto &it : s)
    {
        mp[it]++;
    }

    priority_queue<pair<int, char>> pq;
    for (auto &it : mp)
    {
        pq.push({it.second, it.first});
    }

    string ans = "";
    while (pq.size() > 1)
    {
        auto it1 = pq.top();
        pq.pop();

        auto it2 = pq.top();
        pq.pop();

        ans += it1.second;
        ans += it2.second;

        it1.first -= 1;
        it2.first -= 1;

        if (it1.first >= 1)
        {
            pq.push(it1);
        }
        if (it2.first >= 1)
        {
            pq.push(it2);
        }
    }

    if (!pq.empty())
    {
        if (pq.top().first > 1)
        {
            return "";
        }
        else
        {
            ans += pq.top().second;
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(string s, bool possible)
{
    total++;
    string got = reorganizeString(s), why = "";
    if (!possible)
    {
        if (got != "")
            why = "ho nahi sakta tha, \"\" chahiye";
    }
    else
    {
        string a = s, b = got;
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        if (a != b)
            why = "character ya unki ginti s jaisi nahi";
        for (int i = 1; why.empty() && i < (int)got.size(); i++)
            if (got[i] == got[i - 1])
                why = "index " + to_string(i - 1) + " aur " + to_string(i) + " same hain";
    }
    if (why.empty())
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
        cout << "FAIL  test " << total << "\n  input:  \"" << s.substr(0, 40) << "\"\n  got:    \"" << got.substr(0, 40)
             << "\"\n  wajah:  " << why << "\n";
}

int main()
{
    check("aab", true);
    check("aaab", false);
    check("a", true);
    check("aa", false);
    check("ab", true);
    check("aaabc", true);
    check("vvvlo", true);
    check("aaabbb", true);
    check("aabbcc", true);
    check("aaaabc", false);
    check("aaaabbc", true);
    check("abbabbaaab", true);
    check(string(250, 'a') + string(250, 'b'), true);
    check(string(251, 'a') + string(249, 'b'), false);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
