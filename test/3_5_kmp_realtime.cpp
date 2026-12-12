#include <string>
#include <vector>

constexpr int ALPHABET_SIZE = 256;

// O(m)
std::vector<int> prefixFunction(const std::string& s) {
    int n = s.size();
    std::vector<int> pi(n, 0);

    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }

        if (s[i] == s[j]) {
            ++j;
        }

        pi[i] = j;
    }

    return pi;
}

// O(mk)
std::vector<std::vector<int>> buildAutomaton(
    const std::string& pattern
) {
    int m = pattern.size();
    auto pi = prefixFunction(pattern);
    std::vector<std::vector<int>> dfa(m + 1, std::vector<int>(ALPHABET_SIZE, 0));

    for (int state = 0; state <= m; state++) {
        for (int c = 0; c < ALPHABET_SIZE; ++c) {
            if (state < m && c == pattern[state]) {
                dfa[state][c] = state + 1;
            }
            else if (state > 0) {
                dfa[state][c] = dfa[pi[state - 1]][c];
            }
        }
    }

    return dfa;
}

// O(n) + O(mk), O(mk)
std::vector<int> kmpRealTime(
    const std::string& text,
    const std::string& pattern
) {
    auto dfa = buildAutomaton(pattern);
    std::vector<int> result;

    int state = 0;
    int n = text.size();
    int m = pattern.size();

    for (int i = 0; i < n; ++i) {
        state = dfa[state][text[i]];
        if (state == m) {
            result.push_back(i - m + 1);
        }
    }

    return result;
}