// Pattern nahi aa raha? Array likho. Kaun jawab me aaya, kaun nahi?
// ============================================================
// ALIEN DICTIONARY   (LC-269 Premium hai, GFG pe free; NAYA)
// https://www.geeksforgeeks.org/problems/alien-dictionary/1
// ============================================================
// Alien ki bhasha me wahi a se z wale akshar hain, par unka ORDER alag hai, aur hume pata nahi.
// words[] unki dictionary hai. Bola gaya hai ki ye unke order me SORTED hai.
//
// Batao, akshar kis order me hain. Words me jitne alag akshar aaye, sab ek-ek baar lautao.
// Ek se zyada sahi order ho sakte hain, koi bhi ek chalega.
// Aisa koi order ho hi nahi sakta to "" lautao.
//
// Dictionary ka niyam (hamari wali bhi aisi hi chalti hai):
//     do word pehli baar jahan alag hote hain, wahin ka akshar tay karta hai kaun pehle
//     ek word doosre ki shuruaat ho ("ab" aur "abc") to CHHOTA pehle aata hai
//
// 1 <= words.size() <= 3000
// 1 <= words[i].size() <= 100,  sirf chhote akshar a se z
//
// Example 1:  words = ["baa", "abcd", "abca", "cab", "cad"]   ->  "bdac"
//             baa  abcd    pehla farak b aur a     b pehle
//             abcd abca    pehla farak d aur a     d pehle
//             abca cab     pehla farak a aur c     a pehle
//             cab  cad     pehla farak b aur d     b pehle
//
// Example 2:  words = ["z", "x", "z"]   ->  ""
//             z pehle x se, phir x pehle z se. Dono ek saath nahi ho sakte
//
// Example 3:  words = ["abc", "ab"]   ->  ""
//             "ab" chhota hai, use pehle hona chahiye tha
//
// Tests: 13  (koi bhi sahi order chalega, test khud jaanchta hai)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

string findOrder(vector<string> &words)
{
    unordered_map<int, vector<int>> adj;
    vector<int> inDegree(26, 0);
    vector<bool> exists(26, false); // ye GFG me pehle k tha

    // jo words me hain unhi ke saath khelna hai, aur koi nahi
    for (auto &word : words)
    {
        for (char &ch : word)
        {
            exists[ch - 'a'] = true;
        }
    }

    for (int i = 0; i < words.size() - 1; i++)
    {
        string s1 = words[i];     // baa
        string s2 = words[i + 1]; // abcd
        int len = min(s1.size(), s2.size());

        int j = 0;
        while (j < len && s1[j] == s2[j]) // same hai, koi dikkat nahi, aage badho
            j++;

        if (j < len)
        {
            int u = s1[j] - 'a';
            int v = s2[j] - 'a';
            adj[u].push_back(v);
            inDegree[v]++;
        }
        else if (s1.size() > s2.size())
        {
            return "";
        }
    }

    queue<int> q;
    for (int i = 0; i < 26; i++)
    {
        // q me jaayega b
        if (inDegree[i] == 0 && exists[i])
        {
            q.push(i);
        }
    }

    string ans = "";
    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        ans += (char)(node + 'a');
        for (auto &it : adj[node])
        {
            inDegree[it]--;
            if (inDegree[it] == 0)
            {
                q.push(it);
            }
        }
    }

    for (int i = 0; i < 26; i++)
    {
        // koi indegree 0 nahi hui, matlab cycle
        if (inDegree[i] != 0)
        {
            return "";
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;

// order sahi hai? khaali string = sahi, warna galti ki wajah
string jaancho(vector<string> &words, string &order)
{
    set<char> chahiye;
    for (auto &w : words)
        for (char c : w)
            chahiye.insert(c);

    vector<int> pos(26, -1);
    for (int i = 0; i < (int)order.size(); i++)
    {
        char c = order[i];
        if (!chahiye.count(c))
            return string("'") + c + "' words me hai hi nahi";
        if (pos[c - 'a'] != -1)
            return string("'") + c + "' do baar aaya";
        pos[c - 'a'] = i;
    }
    for (char c : chahiye)
        if (pos[c - 'a'] == -1)
            return string("'") + c + "' chhoot gaya";

    for (int i = 0; i + 1 < (int)words.size(); i++)
    {
        string &a = words[i], &b = words[i + 1];
        int j = 0;
        while (j < (int)a.size() && j < (int)b.size() && a[j] == b[j])
            j++;
        if (j < (int)a.size() && j < (int)b.size() && pos[a[j] - 'a'] > pos[b[j] - 'a'])
            return "\"" + a + "\" aur \"" + b + "\" is order me ulte pad rahe";
    }
    return "";
}

void check(vector<string> words, bool possible, string misaal)
{
    total++;
    vector<string> in = words;
    string got = findOrder(words);
    string galti;
    if (!possible)
        galti = got.empty() ? "" : "koi order ho hi nahi sakta, \"\" chahiye tha";
    else
        galti = got.empty() ? "order ban sakta hai, khaali aaya" : jaancho(in, got);

    if (galti.empty())
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "   words = " << in.size() << "\n";
    if (in.size() <= 10)
    {
        cout << "  ";
        for (auto &w : in)
            cout << "\"" << w << "\" ";
        cout << "\n";
    }
    cout << "  got: \"" << got << "\"   expected: \"" << misaal << "\"" << (possible ? " (ya koi bhi sahi order)" : "") << "\n";
    cout << "  kyun: " << galti << "\n";
}

int main()
{
    check({"baa", "abcd", "abca", "cab", "cad"}, true, "bdac");
    check({"z", "x", "z"}, false, "");
    check({"abc", "ab"}, false, "");
    check({"caa", "aaa", "aab"}, true, "cab");
    check({"ab", "abc"}, true, "abc");
    check({"z"}, true, "z");
    check({"z", "x"}, true, "zx");
    check({"ab", "cd", "ef", "ad"}, false, "");
    check({"wrt", "wrf", "er", "ett", "rftt"}, true, "wertf");
    check({"aa", "aa"}, true, "a");
    check({"ab", "adc"}, true, "abdc");
    check({"ac", "ab", "zc", "zb"}, true, "aczb");

    // bada: asli order z se a, 3000 word usi order me sorted
    vector<string> big;
    unsigned int seed = 7;
    for (int i = 0; i < 3000; i++)
    {
        string w;
        int len = 1 + i % 12;
        for (int j = 0; j < len; j++)
        {
            seed = seed * 1103515245u + 12345u;
            w += char('a' + (seed >> 16) % 26);
        }
        big.push_back(w);
    }
    sort(big.begin(), big.end(), [](const string &a, const string &b)
         {
             int j = 0;
             while (j < (int)a.size() && j < (int)b.size() && a[j] == b[j])
                 j++;
             if (j == (int)a.size() || j == (int)b.size())
                 return a.size() < b.size();
             return a[j] > b[j]; });
    check(big, true, "zyxwvutsrqponmlkjihgfedcba");

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
