#include <array>
#include <vector>
#include <string>
#include <queue>
#include <iostream>

// структура вершины
constexpr int K = 26;

struct Node {
    std::array<int, K> go;
    std::vector<int> ids;
    int link = 0;
    int output = -1;

    Node() {
        go.fill(-1);
    }
};

std::vector<Node> trie(1);

// добавление паттерна в trie, O(m)
void insert(const std::string& pattern, int id) {
    int v = 0;

    for (char c : pattern) {
        int x = c - 'a';

        if (trie[v].go[x] == -1) {
            trie[v].go[x] = trie.size();
            trie.emplace_back();
        }

        v = trie[v].go[x];
    }

    trie[v].ids.push_back(id);
}

// построение ссылок и переходов через bfs
void build() {
    std::queue<int> q;

    for (int c = 0; c < K; ++c) {
        int u = trie[0].go[c];
        if (u == -1) {
            trie[0].go[c] = 0;
        } else {
            q.push(u);
        }
    }

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int c = 0; c < K; ++c) {
            int u = trie[v].go[c];
            int next = trie[trie[v].link].go[c];

            if (u == -1) {
                trie[v].go[c] = next;
            } else {
                trie[u].link = next;

                trie[u].output = !trie[next].ids.empty()
                    ? next
                    : trie[next].output;

                q.push(u);
            }
        }
    }
}

// Поиск
void search(const std::string& text) {
    int v = 0;

    for (int i = 0; i < text.size(); ++i) {
        v = trie[v].go[text[i] - 'a'];

        for (int u = v; u != -1; u = trie[u].output) {
            for (int id : trie[u].ids) {
                std::cout << id << ' ' << i << '\n';
            }
        }
    }
}