#include <vector>
#include <string>
#include <algorithm>

// O(nm) худший случай, память O(1)
std::vector<int> naiveSearch(const std::string& s, const std::string& p) {
    std::vector<int> result;
    int n = s.size();
    int m = p.size();

    for (int i = 0; i < n - m; ++i) {
        int j = 0;
        while (j < m && s[i + j] == p[j]) {
            ++j;
        }

        if (j == m) {
            result.push_back(i);
        }
    }

    return result;
}

// O(n), O(n)
std::vector<int> zFunction(const std::string& s) {
    int n = s.size();
    std::vector<int> z(n, 0);

    int l = 0, r = 0;

    for (int i = 1; i < n; ++i) {
        if (i < r) {
            z[i] = std::min(z[i - l], r - i);
        }

        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            ++z[i];
        }

        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    return z;
}

// O(n + m), O(n + m)
std::vector<int> search(const std::string& text,
                        const std::string& pattern) {
    std::string s = pattern + "#" + text;
    std::vector<int> z = zFunction(s);
    std::vector<int> result;

    int m = pattern.size();

    for (int i = m + 1; i < text.size(); ++i) {
        if (z[i] == m) {
            result.push_back(i - m + 1); 
        }
    }

    return result;
}