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
// CAR POOLING   (LC-1094 — REDO_1, 22-Dec; pehle ~5 min khud, phir sheet)
// ============================================================
// Ek gaadi hai jisme `capacity` khaali seatein hain. Gaadi sirf EK disha me
// chalti hai (peeche nahi mudti).
// trips[i] = [numPassengers, from, to]:
//   numPassengers log `from` km pe chadhte hain aur `to` km pe utar jaate hain.
// Kya saari trips ke saare log gaadi me baith sakte hain (kabhi bhi gaadi me
// capacity se zyada log na hon)? -> true / false
//
// Example 1:  trips = [[2,1,5],[3,3,7]], capacity = 4   ->   false
//             (3 se 5 km ke beech 2 + 3 = 5 log, seat 4)
// Example 2:  trips = [[2,1,5],[3,3,7]], capacity = 5   ->   true
//
// Constraints (LC): 1 <= trips.length <= 1000, 1 <= numPassengers <= 100,
//                   0 <= from < to <= 1000, 1 <= capacity <= 10^5
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 14
// ============================================================
#include <bits/stdc++.h>
using namespace std;

bool carPooling(vector<vector<int>> &trips, int capacity)
{
    map<int, int> mp;
    for (int i = 0; i < trips.size(); i++)
    {
        int count = trips[i][0];
        int start = trips[i][1];
        int end = trips[i][2];

        mp[start] += count;
        mp[end] -= count;
    }

    int overlap = 0;
    for (auto &it : mp)
    {
        overlap += it.second;
        if (overlap > capacity)
        {
            return false;
        }
    }
    return true;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<vector<int>> trips, int capacity, bool expected)
{
    total++;
    vector<vector<int>> expectedTrips = trips; // print ke liye copy
    bool got = carPooling(trips, capacity);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "   trips = [";
        for (int i = 0; i < expectedTrips.size(); i++)
            cout << (i ? "," : "") << "[" << expectedTrips[i][0] << "," << expectedTrips[i][1] << "," << expectedTrips[i][2] << "]";
        cout << "]  capacity = " << capacity << "   got: " << (got ? "true" : "false")
             << "   expected: " << (expected ? "true" : "false") << "\n";
    }
}

int main()
{
    check({{2, 1, 5}, {3, 3, 7}}, 4, false);
    check({{2, 1, 5}, {3, 3, 7}}, 5, true);
    check({{2, 1, 5}, {3, 5, 7}}, 3, true);
    check({{3, 2, 7}, {3, 7, 9}, {8, 3, 9}}, 11, true);
    check({{1, 0, 1}}, 1, true);
    check({{5, 0, 10}}, 4, false);
    check({{2, 1, 3}, {2, 3, 5}, {2, 5, 7}}, 2, true);
    check({{4, 5, 6}, {6, 4, 7}, {4, 3, 5}, {2, 3, 5}}, 13, true);
    check({{9, 0, 1}, {3, 3, 7}}, 4, false);
    check({{1, 0, 1000}, {1, 999, 1000}}, 1, false);
    check({{3, 2, 8}, {4, 4, 6}, {10, 8, 9}}, 11, true);
    check({{2, 4, 6}, {3, 1, 4}}, 3, true);
    check({{5, 0, 1}, {5, 1, 2}}, 5, true); // utarne wale = count, end nahi
    check({{4, 1, 9}, {5, 9, 12}, {4, 9, 12}}, 8, false);
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}
