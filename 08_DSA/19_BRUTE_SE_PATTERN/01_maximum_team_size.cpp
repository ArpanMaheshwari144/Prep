// ============================================================
// PEHLE YE (har problem pe, 30 sec):
// 1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
// 2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
// 3. Kisi ka LABEL mat lo -> khud dekho: sach me aisa hai?
// 4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
// 5. "X jaisa hai, bas ye badla" laga -> X me jo THI HI NAHI, wo line kya hai? (edge wahin)
// 5b. Code se PEHLE: COPY PE CHALAO, sabse chhota example (2 min)
// 6. Code ke BAAD: us pattern block ki EDGE line + ek chhota dushman-example chalao
// ============================================================
// MAXIMUM TEAM SIZE                    (HackerRank, WALMART OA 5-Dec me aaya; Expedia OA me bhi)
// ============================================================
// n employees. i-th employee startTime[i] se endTime[i] tak kaam karta hai.
// Do employee tabhi baat kar sakte jab unke working hours OVERLAP karein.
// Team tabhi banti hai jab team ka KAM SE KAM EK employee baaki SAB team members se baat kar sake.
// RETURN: aisi team ka maximum size.
//
//   start = [1,6,4,3,1], end = [2,7,5,8,2]  -> 3
//   (employee 3 [3,8] baat karta hai [4,5] aur [6,7] se -> team {3, 2, 1} = 3.
//    3 se bada team nahi ban sakta.)
//
// ---- TEST CASES ----  12 test   (kisi test me ek ka end == doosre ka start NAHI hai)
//   [1,6,4,3,1]   [2,7,5,8,2]      -> 3
//   [5]           [9]              -> 1
//   [1,4]         [2,6]            -> 1
//   [1,2]         [3,4]            -> 2
//   [1,2,3]       [10,4,5]         -> 3
//   [1,4,7,10]    [2,5,8,11]       -> 1
//   [1,3,6,9,2]   [12,4,7,10,5]    -> 5
//   [3,1,6,8]     [5,10,7,9]       -> 4
//   [1,1,1,1]     [5,5,5,5]        -> 4
//   [1,4,6,11,13] [3,5,12,12,14]   -> 2
//   [10,1,20,5]   [15,30,25,6]     -> 4
//   [2,7,1,5,11]  [3,9,10,6,12]    -> 4
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int maxTeamSize(vector<int> &startTime, vector<int> &endTime)
{
    int n = startTime.size();
    vector<int> s = startTime, e = endTime;
    sort(s.begin(), s.end());
    sort(e.begin(), e.end());

    int ans = INT_MIN;
    for (int i = 0; i < n; i++)
    {
        // starttime ko dekhna hai, end me kitne khatam ho rahe hain
        int lb = lower_bound(begin(e), end(e), startTime[i]) - e.begin();

        // endtime ko dekhna hai, start me
        int up = n - (upper_bound(begin(s), end(s), endTime[i]) - s.begin());
        ans = max(ans, n - up - lb);
    }
    return ans;
}

// ---------------- TESTS (inhe mat chhedna) ----------------
int main()
{
    vector<tuple<vector<int>, vector<int>, int>> tests = {
        {{1, 6, 4, 3, 1}, {2, 7, 5, 8, 2}, 3},
        {{5}, {9}, 1},
        {{1, 4}, {2, 6}, 1},
        {{1, 2}, {3, 4}, 2},
        {{1, 2, 3}, {10, 4, 5}, 3},
        {{1, 4, 7, 10}, {2, 5, 8, 11}, 1},
        {{1, 3, 6, 9, 2}, {12, 4, 7, 10, 5}, 5},
        {{3, 1, 6, 8}, {5, 10, 7, 9}, 4},
        {{1, 1, 1, 1}, {5, 5, 5, 5}, 4},
        {{1, 4, 6, 11, 13}, {3, 5, 12, 12, 14}, 2},
        {{10, 1, 20, 5}, {15, 30, 25, 6}, 4},
        {{2, 7, 1, 5, 11}, {3, 9, 10, 6, 12}, 4},
    };
    int pass = 0, i = 1;
    for (auto &[s, e, want] : tests)
    {
        int got = maxTeamSize(s, e);
        bool ok = (got == want);
        pass += ok;
        cout << "Test " << i++ << ": " << (ok ? "PASS" : "FAIL") << "   (aaya " << got << ", chahiye " << want << ")\n";
    }
    cout << "\n"
         << pass << "/" << tests.size() << " pass\n";
}
