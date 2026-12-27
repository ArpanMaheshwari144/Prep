// ============================================================
// ENCODE AND DECODE STRINGS   (LC-271 — REDO_1)
// JOD: kisi ka bhai nahi, apna hi tareeka
// ============================================================
// Strings ki ek list di hai. Do function likho:
//   encode(list)  -> sabko jod ke EK string banao
//   decode(str)   -> us ek string se wahi list wapas banao, bilkul waisi
//
// String me KOI BHI character ho sakta hai: '#', ',', number, space, khaali string bhi.
// Dekha bas ye jaata hai: decode(encode(list)) == list
//
// Example:  ["Hello","World"]   ->   ["Hello","World"]
//
// Tests: 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

string encode(vector<string> &strs)
{
    string encoded;
    for (auto &it : strs)
    {
        encoded += to_string(it.size());
        encoded += '#';
        encoded += it;
    }
    return encoded;
}

vector<string> decode(string s)
{
    vector<string> ans;
    int i = 0;
    while (i < s.size())
    {
        int len = 0;
        while (s[i] != '#')
        {
            len = len * 10 + (s[i] - '0');
            i++; // 55
        }
        i++;

        string temp = s.substr(i, len);
        ans.push_back(temp);
        i += len;
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
string show(const vector<string> &v)
{
    string out = "[";
    for (int i = 0; i < (int)v.size(); i++)
        out += (i ? ", " : "") + ("\"" + v[i] + "\"");
    return out + "]";
}
void check(vector<string> in)
{
    total++;
    string enc = encode(in);
    vector<string> got = decode(enc);
    if (got == in)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  list:     " << show(in)
             << "\n  encoded:  " << enc << "\n  got:      " << show(got) << "\n";
    }
}

int main()
{
    check({"Hello", "World"});
    check({"lint", "code", "love", "you"});
    check({"we", "say", ":", "yes"});
    check({});
    check({""});
    check({"", ""});
    check({"a#b", "#", "##"});
    check({"12#ab", "3"});
    check({"hello world", " "});
    check({"a,b", "c,,d"});
    check({string(100, 'x')});
    check({"Claude", "loves", "Arpan", "#motu_bhai#"});

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
