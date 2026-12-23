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
// ASTEROID COLLISION   (LC-735, Medium, REDO_1, 23-Dec)
// JOD: akela sawaal, iska koi bhai nahi.
// ============================================================
// Ek line me asteroids, array asteroids[].
//   value ka size  = asteroid ka size
//   value ka sign  = direction: + matlab RIGHT ja raha, - matlab LEFT ja raha
// Sab ek hi speed se chalte hain.
// Do asteroid takraayein to:
//   chhota phat jaata hai · dono same size = dono phat jaate hain
// Same direction wale kabhi nahi takraate.
// Saari takkar ke baad jo bache, wo lautao (line ke order me).
//
// Example 1:  [5, 10, -5]      ->  [5, 10]
// Example 2:  [8, -8]          ->  []
// Example 3:  [10, 2, -5]      ->  [10]
//
// 2 <= asteroids.length <= 10^4,  -1000 <= asteroids[i] <= 1000,  asteroids[i] != 0
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 13
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> asteroidCollision(vector<int> &asteroids)
{
    stack<int> st;
    for (int i = 0; i < asteroids.size(); i++)
    {
        if (asteroids[i] > 0)
        {
            st.push(asteroids[i]);
        }
        else
        {
            while (!st.empty() && st.top() > 0 && st.top() < abs(asteroids[i]))
            {
                st.pop();
            }

            if (!st.empty() && st.top() == abs(asteroids[i]))
            {
                st.pop();
            }
            else if (st.empty() || st.top() < 0)
            {
                st.push(asteroids[i]);
            }
        }
    }

    vector<int> ans;
    while (!st.empty())
    {
        ans.push_back(st.top());
        st.pop();
    }
    reverse(begin(ans), end(ans));
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> a, vector<int> expected)
{
    total++;
    vector<int> in = a;
    vector<int> got = asteroidCollision(a);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  input:    ";
        for (int v : in)
            cout << v << " ";
        cout << "\n  got:      ";
        for (int v : got)
            cout << v << " ";
        cout << "\n  expected: ";
        for (int v : expected)
            cout << v << " ";
        cout << "\n";
    }
}

int main()
{
    check({5, 10, -5}, {5, 10});
    check({8, -8}, {});
    check({10, 2, -5}, {10});
    check({-2, -1, 1, 2}, {-2, -1, 1, 2});
    check({1, -2, -2, -2}, {-2, -2, -2});
    check({-2, 1, -1, -2}, {-2, -2});
    check({-5, 5}, {-5, 5});
    check({2, 1, -3}, {-3});
    check({10, -10, 5, -6}, {-6});
    check({3, 5, -6, 2, -1, 4}, {-6, 2, 4});
    check({1, 1, -1, -2}, {-2});
    check({10, 5}, {10, 5});
    check({-3, -7}, {-3, -7});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
