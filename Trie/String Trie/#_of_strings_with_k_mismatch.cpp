#include <vector>
#include <string>
#include <map>

using namespace std;

struct TrieNode {
    map<char, TrieNode*> children;
    bool isEnd = false;
};

class Trie {
private:
    TrieNode* root;

    void dfs(TrieNode* node, int pos, string& S, int remaining, string& current, vector<string>& results) {
        if (pos == S.length()) {
            if (node->isEnd) {
                results.push_back(current);
            }
            return;
        }

        for (auto& pair : node->children) {
            char c = pair.first;
            TrieNode* child = pair.second;
            int newRemaining = remaining;
            
            if (c != S[pos]) {
                if (newRemaining == 0) {
                    continue; // Skip if no mismatches allowed
                }
                newRemaining--;
            }

            current.push_back(c);
            dfs(child, pos + 1, S, newRemaining, current, results);
            current.pop_back();
        }
    }

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(string word) {
        TrieNode* current = root;
        for (char c : word) {
            if (current->children.find(c) == current->children.end()) {
                current->children[c] = new TrieNode();
            }
            current = current->children[c];
        }
        current->isEnd = true;
    }

    vector<string> findStrings(string S, int K) {
        vector<string> results;
        string current;
        dfs(root, 0, S, K, current, results);
        return results;
    }
};
