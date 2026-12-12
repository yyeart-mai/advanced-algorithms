#include <vector>
#include <string>

// O(n)
std::vector<int> prefixFunction(const std::string& s) {
    int n = s.size();
    std::vector<int> pi(n, 0);

    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }

        if (s[i] == s[j]) {
            j++;
        }

        pi[i] = j;
    }

    return pi;
}

// O(n)+ O(m), O(m)
std::vector<int> kmp(
    const std::string& text,
    const std::string& pattern
) {
    auto pi = prefixFunction(pattern);
    std::vector<int> result;

    int n = text.size();
    int m = pattern.size();
    int j = 0;

    for(int i = 0; i < n; ++i) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }

        if (text[i] == pattern[j]) {
            j++;
        }

        if (j == m) {
            result.push_back(i - m + 1);
            j = pi[j - 1];
        }
    }

    return result;
}