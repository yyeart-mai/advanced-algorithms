#include <string>
#include <vector>
#include <algorithm>

// Только правило плохого символа
// O(m + k) + O(nm)/O(n/m) (худший/лучший случай)
std::vector<int> boyerMoore(
    const std::string& text,
    const std::string& pattern
) {
    int n = text.size();
    int m = pattern.size();
    std::vector<int> result;
    std::vector<int> last(256, -1);

    for (int i = 0; i < m; ++i) {
        last[pattern[i]] = i;
    }

    int shift = 0;

    while (shift <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[shift + j]) {
            --j;
        }

        if (j < 0) {
            result.push_back(shift);
            ++shift;
        } else {
            char c = text[shift + j];
            shift += std::max(1, j - last[c]);
        }
    }

    return result;
}