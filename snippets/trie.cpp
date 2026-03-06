#include <array>
#include <string>
#include <vector>
using namespace std;

struct Trie {
    struct Node {
        array<int, 26> next{};
        int pass = 0;
        int end = 0;

        Node() { next.fill(-1); }
    };

    vector<Node> nodes = {Node()};

    void insert(const string& s) {
        int u = 0;
        nodes[u].pass++;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[u].next[c] == -1) {
                nodes[u].next[c] = (int)nodes.size();
                nodes.push_back(Node());
            }
            u = nodes[u].next[c];
            nodes[u].pass++;
        }
        nodes[u].end++;
    }

    bool contains(const string& s) const {
        int u = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[u].next[c] == -1) return false;
            u = nodes[u].next[c];
        }
        return nodes[u].end > 0;
    }

    bool starts_with(const string& s) const {
        int u = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[u].next[c] == -1) return false;
            u = nodes[u].next[c];
        }
        return true;
    }

    int count_prefix(const string& s) const {
        int u = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (nodes[u].next[c] == -1) return 0;
            u = nodes[u].next[c];
        }
        return nodes[u].pass;
    }
};
