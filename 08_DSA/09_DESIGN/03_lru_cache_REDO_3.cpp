// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// LRU CACHE   (LC-146)   REDO_3
// ============================================================
// class LRUCache, fixed CAPACITY.
//   LRUCache(capacity)
//   get(key)        -> value agar hai, warna -1. (get bhi "abhi use hua" maana jaata)
//   put(key, value) -> naya daalo ya purana update. Cache bhara ho to jo SABSE PEHLE use hua tha (least recently used) use nikaalo.
//   get aur put dono O(1).
//
// Boilerplate (Node, map, head, tail, constructor) bana hua hai. Tu sirf METHODS likh.
// Tests: 26 check (main() me)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int key, val;
    Node *prev, *next;
    Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
};

class LRUCache
{
    int cap;
    unordered_map<int, Node *> mp;
    Node *head, *tail;

public:
    LRUCache(int capacity)
    {
        cap = capacity;
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
    }

    void removeNode(Node *node)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void addFront(Node *node)
    {
        Node *nxt = head->next;

        head->next = node;
        node->prev = head;

        node->next = nxt;
        nxt->prev = node;
    }

    int get(int key)
    {
        if (mp.count(key) > 0)
        {
            Node *node = mp[key];
            removeNode(node);
            addFront(node);
            return node->val;
        }
        return -1;
    }

    void put(int key, int value)
    {
        if (mp.count(key) > 0)
        {
            Node *node = mp[key];
            node->val = value;
            removeNode(node);
            addFront(node);
        }
        else
        {
            if (mp.size() == cap)
            {
                Node *toBeRemoved = tail->prev;
                removeNode(toBeRemoved);
                mp.erase(toBeRemoved->key);
            }
            Node *newNode = new Node(key, value);
            addFront(newNode);
            mp[key] = newNode;
        }
    }
};

// ---------------- tests (inhe mat chhedna) ----------------
int passed = 0, total = 0;
void check(int got, int exp, const string &label)
{
    total++;
    if (got == exp)
        passed++;
    cout << label << " -> got " << got << " | exp " << exp
         << (got == exp ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    {
        LRUCache c(2);
        c.put(1, 1);
        c.put(2, 2);
        check(c.get(1), 1, "S1 get(1)");
        c.put(3, 3);
        check(c.get(2), -1, "S1 get(2)");
        c.put(4, 4);
        check(c.get(1), -1, "S1 get(1)");
        check(c.get(3), 3, "S1 get(3)");
        check(c.get(4), 4, "S1 get(4)");
    }
    {
        LRUCache c(2);
        c.put(1, 1);
        c.put(2, 2);
        c.put(1, 10);
        c.put(3, 3);
        check(c.get(1), 10, "S2 get(1)");
        check(c.get(2), -1, "S2 get(2)");
        check(c.get(3), 3, "S2 get(3)");
    }
    {
        LRUCache c(2);
        c.put(1, 1);
        c.put(2, 2);
        c.get(1);
        c.put(3, 3);
        check(c.get(2), -1, "S3 get(2)");
        check(c.get(1), 1, "S3 get(1)");
        check(c.get(3), 3, "S3 get(3)");
    }
    {
        LRUCache c(1);
        c.put(1, 1);
        c.put(2, 2);
        check(c.get(1), -1, "S4 get(1)");
        check(c.get(2), 2, "S4 get(2)");
        c.put(2, 5);
        check(c.get(2), 5, "S4 get(2) after update");
    }
    {
        LRUCache c(3);
        check(c.get(5), -1, "S5 get(5) empty");
    }
    {
        LRUCache c(3);
        c.put(1, 1);
        c.put(2, 2);
        c.put(3, 3);
        c.get(1);
        c.put(4, 4);
        check(c.get(2), -1, "S6 get(2)");
        c.put(5, 5);
        check(c.get(3), -1, "S6 get(3)");
        check(c.get(1), 1, "S6 get(1)");
        check(c.get(4), 4, "S6 get(4)");
        check(c.get(5), 5, "S6 get(5)");
    }
    {
        LRUCache c(2);
        c.put(1, 1);
        c.put(1, 2);
        c.put(1, 3);
        c.put(2, 2);
        check(c.get(1), 3, "S7 get(1)");
        check(c.get(2), 2, "S7 get(2)");
    }
    {
        LRUCache c(2);
        c.put(1, 1);
        c.put(2, 2);
        check(c.get(9), -1, "S8 get(9) missing");
        c.put(3, 3);
        check(c.get(1), -1, "S8 get(1)");
        check(c.get(2), 2, "S8 get(2)");
        check(c.get(3), 3, "S8 get(3)");
    }
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}
