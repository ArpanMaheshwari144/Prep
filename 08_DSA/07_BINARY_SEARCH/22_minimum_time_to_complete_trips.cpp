// ============================================================
// MINIMUM TIME TO COMPLETE TRIPS   (LC-2187, NAYA)
// ============================================================
// Kuch bus hain. time[i] = i-th bus ko EK chakkar poora karne me lagne wala time.
//
// Har bus ek chakkar khatam karte hi turant agla shuru kar deti hai.
// Saari bus ek saath chalti hain, koi kisi ka intezaar nahi karti.
//
// Saari bus MILA KE kam se kam totalTrips chakkar poore karne hain.
// Kam se kam kitna time lagega?
//
// 1 <= time.size() <= 100000
// 1 <= time[i], totalTrips <= 10000000   (10^7)
//
// Example 1:  time = [1,2,3]   totalTrips = 5
//             ->  3
//             time 1:  1 + 0 + 0 = 1 chakkar
//             time 2:  2 + 1 + 0 = 3 chakkar
//             time 3:  3 + 1 + 1 = 5 chakkar
//
// Example 2:  time = [2]   totalTrips = 1   ->  2
//
// Tests: 12  (aakhri 1 lakh bus)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

long long minimumTime(vector<int> &time, int totalTrips)
{
    long long ans = 0;
    long long low = 1, high = 1e14; // ye hum time ki number line per chale
    while (low <= high)
    {
        long long mid = low + (high - low) / 2;
        long long currentTrips = 0;
        for (auto &it : time)
        {
            currentTrips += mid / it;
        }

        if (currentTrips >= totalTrips)
        {
            ans = mid;
            high = mid - 1; // kam se kam trips
        }
        else
        {
            low = mid + 1;
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> time, int totalTrips, long long expected)
{
    total++;
    vector<int> in = time;
    long long got = minimumTime(time, totalTrips);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
        return;
    }
    cout << "FAIL  test " << total << "\n";
    if (in.size() <= 20)
    {
        cout << "  time: ";
        for (int x : in)
            cout << x << " ";
        cout << "\n";
    }
    else
        cout << "  " << in.size() << " bus\n";
    cout << "  totalTrips: " << totalTrips << "\n";
    cout << "  got: " << got << "   expected: " << expected << "\n";
}

int main()
{
    check({1, 2, 3}, 5, 3);
    check({2}, 1, 2);
    check({5, 10, 10}, 9, 25);
    check({1}, 1, 1);
    check({3, 3, 3}, 3, 3);
    check({3, 3, 3}, 4, 6);
    check({7, 2, 9}, 1, 2);
    check({4, 6}, 5, 12);
    check({10, 1}, 11, 10);
    check({10000000}, 1, 10000000);
    check({10000000}, 10000000, 100000000000000LL);
    check(vector<int>(100000, 1), 10000000, 100);

    cout << "\n"
         << passed << " / " << total << " PASS\n";
    return 0;
}
