#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

#include "../lecture_14_11/ukkonen_tree.hpp"

// Позиции всех непустых суффиксов в лексикографическом порядке.
inline std::vector<std::size_t> suffixArrayNaive(const std::string& text) {
    std::vector<std::size_t> sa(text.size());
    std::iota(sa.begin(), sa.end(), 0);
    std::sort(sa.begin(), sa.end(), [&](std::size_t a, std::size_t b) {
        while (a < text.size() && b < text.size()) {
            unsigned char x = static_cast<unsigned char>(text[a]);
            unsigned char y = static_cast<unsigned char>(text[b]);
            if (x != y) return x < y;
            ++a;
            ++b;
        }
        return a == text.size() && b != text.size();
    });
    return sa;
}

template <class InputIt, class Compare = std::less<>>
std::vector<std::size_t> suffixArrayNaiveGeneric(
    InputIt first, InputIt last, Compare compare = {}) {
    using Symbol = typename std::iterator_traits<InputIt>::value_type;
    std::vector<Symbol> text(first, last);
    std::vector<std::size_t> sa(text.size());
    std::iota(sa.begin(), sa.end(), 0);
    std::sort(sa.begin(), sa.end(), [&](std::size_t a, std::size_t b) {
        return std::lexicographical_compare(text.begin() + a, text.end(),
                                            text.begin() + b, text.end(), compare);
    });
    return sa;
}

// Каждый различный символ получает ранг от 1. Ноль остаётся терминатору.
template <class Symbol, class Compare>
std::vector<int> orderedCodes(const std::vector<Symbol>& text, Compare compare) {
    std::vector<Symbol> alphabet = text;
    std::sort(alphabet.begin(), alphabet.end(), compare);
    alphabet.erase(std::unique(alphabet.begin(), alphabet.end(),
                               [&](const Symbol& a, const Symbol& b) {
                                   return !compare(a, b) && !compare(b, a);
                               }), alphabet.end());
    std::vector<int> codes;
    codes.reserve(text.size());
    for (const Symbol& symbol : text)
        codes.push_back(static_cast<int>(
            std::lower_bound(alphabet.begin(), alphabet.end(), symbol, compare)
            - alphabet.begin()) + 1);
    return codes;
}

// Удвоение сравниваемого префикса. Здесь пары рангов сортирует std::sort.
inline std::vector<std::size_t> suffixArrayDoubling(const std::string& text) {
    const std::size_t n = text.size();
    std::vector<std::size_t> sa(n);
    std::iota(sa.begin(), sa.end(), 0);
    std::vector<int> rank(n), next(n);
    for (std::size_t i = 0; i < n; ++i)
        rank[i] = static_cast<unsigned char>(text[i]);
    for (std::size_t length = 1; length < n; length *= 2) {
        auto key = [&](std::size_t i) {
            return std::pair<int, int>{
                rank[i], i + length < n ? rank[i + length] : -1};
        };
        std::sort(sa.begin(), sa.end(), [&](std::size_t a, std::size_t b) {
            return key(a) < key(b);
        });
        next[sa[0]] = 0;
        for (std::size_t i = 1; i < n; ++i)
            next[sa[i]] = next[sa[i - 1]] + (key(sa[i - 1]) != key(sa[i]));
        rank.swap(next);
        if (rank[sa.back()] == static_cast<int>(n - 1)) break;
        if (length > n / 2) break;
    }
    return sa;
}

template <class InputIt, class Compare = std::less<>>
std::vector<std::size_t> suffixArrayDoublingGeneric(
    InputIt first, InputIt last, Compare compare = {}) {
    using Symbol = typename std::iterator_traits<InputIt>::value_type;
    std::vector<Symbol> text(first, last);
    const std::size_t n = text.size();
    std::vector<std::size_t> sa(n);
    std::iota(sa.begin(), sa.end(), 0);
    std::vector<int> rank = orderedCodes(text, compare), next(n);
    for (std::size_t length = 1; length < n; length *= 2) {
        auto key = [&](std::size_t i) {
            return std::pair<int, int>{
                rank[i], i + length < n ? rank[i + length] : -1};
        };
        std::sort(sa.begin(), sa.end(), [&](std::size_t a, std::size_t b) {
            return key(a) < key(b);
        });
        next[sa[0]] = 0;
        for (std::size_t i = 1; i < n; ++i)
            next[sa[i]] = next[sa[i - 1]] + (key(sa[i - 1]) != key(sa[i]));
        rank.swap(next);
        if (rank[sa.back()] == static_cast<int>(n - 1)) break;
        if (length > n / 2) break;
    }
    return sa;
}

// Сортировка циклических сдвигов строки с единственным минимальным нулём.
inline std::vector<std::size_t> suffixArrayFromCycles(std::vector<int> codes) {
    codes.push_back(0);
    const std::size_t n = codes.size();
    int alphabet = *std::max_element(codes.begin(), codes.end()) + 1;
    std::vector<std::size_t> sa(n), shifted(n);
    std::vector<int> rank(n), next(n);
    std::vector<std::size_t> count(std::max<std::size_t>(n, alphabet), 0);

    for (int code : codes) ++count[code];
    for (std::size_t i = 1; i < count.size(); ++i) count[i] += count[i - 1];
    for (std::size_t i = n; i-- > 0;)
        sa[--count[codes[i]]] = i;
    int classes = 1;
    rank[sa[0]] = 0;
    for (std::size_t i = 1; i < n; ++i) {
        if (codes[sa[i]] != codes[sa[i - 1]]) ++classes;
        rank[sa[i]] = classes - 1;
    }

    for (std::size_t length = 1; length < n && classes < static_cast<int>(n);
         length *= 2) {
        for (std::size_t i = 0; i < n; ++i)
            shifted[i] = (sa[i] + n - length) % n;
        std::fill(count.begin(), count.begin() + classes, 0);
        for (std::size_t position : shifted) ++count[rank[position]];
        for (int i = 1; i < classes; ++i) count[i] += count[i - 1];
        for (std::size_t i = n; i-- > 0;) {
            std::size_t position = shifted[i];
            sa[--count[rank[position]]] = position;
        }
        next[sa[0]] = 0;
        int newClasses = 1;
        for (std::size_t i = 1; i < n; ++i) {
            auto pairAt = [&](std::size_t position) {
                return std::pair<int, int>{
                    rank[position], rank[(position + length) % n]};
            };
            if (pairAt(sa[i]) != pairAt(sa[i - 1])) ++newClasses;
            next[sa[i]] = newClasses - 1;
        }
        rank.swap(next);
        classes = newClasses;
        if (length > n / 2) break;
    }
    sa.erase(sa.begin());
    return sa;
}

inline std::vector<std::size_t> suffixArrayRadix(const std::string& text) {
    std::vector<int> codes;
    codes.reserve(text.size());
    for (unsigned char symbol : text) codes.push_back(symbol + 1);
    return suffixArrayFromCycles(std::move(codes));
}

template <class InputIt, class Compare = std::less<>>
std::vector<std::size_t> suffixArrayRadixGeneric(
    InputIt first, InputIt last, Compare compare = {}) {
    using Symbol = typename std::iterator_traits<InputIt>::value_type;
    std::vector<Symbol> text(first, last);
    return suffixArrayFromCycles(orderedCodes(text, compare));
}

// Обход листьев дерева слева направо. Терминатор должен быть меньше символов.
inline std::vector<std::size_t> suffixArrayFromTreeCodes(
    std::vector<int> codes) {
    const std::size_t textLength = codes.size();
    codes.push_back(0);
    UkkonenTree tree(std::move(codes));
    std::vector<std::size_t> sa;
    std::vector<int> stack{0};
    while (!stack.empty()) {
        int node = stack.back();
        stack.pop_back();
        const auto& current = tree.node(node);
        if (current.next.empty() && current.minSuffix < textLength)
            sa.push_back(current.minSuffix);
        for (auto it = current.next.rbegin(); it != current.next.rend(); ++it)
            stack.push_back(it->second);
    }
    return sa;
}

inline std::vector<std::size_t> suffixArrayFromTree(
    const std::string& text) {
    std::vector<int> codes;
    codes.reserve(text.size());
    for (unsigned char symbol : text) codes.push_back(symbol + 1);
    return suffixArrayFromTreeCodes(std::move(codes));
}

template <class InputIt, class Compare = std::less<>>
std::vector<std::size_t> suffixArrayFromTreeGeneric(
    InputIt first, InputIt last, Compare compare = {}) {
    using Symbol = typename std::iterator_traits<InputIt>::value_type;
    std::vector<Symbol> text(first, last);
    return suffixArrayFromTreeCodes(orderedCodes(text, compare));
}

// -1: суффикс меньше образца, 0: образец является префиксом, 1: больше.
inline int compareSuffixPattern(const std::string& text, std::size_t position,
                                const std::string& pattern) {
    for (unsigned char symbol : pattern) {
        if (position == text.size()) return -1;
        unsigned char actual = static_cast<unsigned char>(text[position++]);
        if (actual < symbol) return -1;
        if (symbol < actual) return 1;
    }
    return 0;
}

inline std::vector<std::size_t> findWithSuffixArray(
    const std::string& text, const std::vector<std::size_t>& sa,
    const std::string& pattern) {
    if (pattern.empty()) return {};
    auto bound = [&](bool strict) {
        std::size_t left = 0, right = sa.size();
        while (left < right) {
            std::size_t mid = left + (right - left) / 2;
            int relation = compareSuffixPattern(text, sa[mid], pattern);
            if (relation < 0 || (strict && relation == 0)) left = mid + 1;
            else right = mid;
        }
        return left;
    };
    std::size_t first = bound(false), last = bound(true);
    std::vector<std::size_t> result(sa.begin() + first, sa.begin() + last);
    std::sort(result.begin(), result.end());
    return result;
}

template <class TextIt, class PatternIt, class Compare = std::less<>>
std::vector<std::size_t> findWithSuffixArrayGeneric(
    TextIt textFirst, TextIt textLast, const std::vector<std::size_t>& sa,
    PatternIt patternFirst, PatternIt patternLast, Compare compare = {}) {
    using TextSymbol = typename std::iterator_traits<TextIt>::value_type;
    using PatternSymbol = typename std::iterator_traits<PatternIt>::value_type;
    std::vector<TextSymbol> text(textFirst, textLast);
    std::vector<PatternSymbol> pattern(patternFirst, patternLast);
    if (pattern.empty()) return {};
    auto relation = [&](std::size_t position) {
        for (const auto& symbol : pattern) {
            if (position == text.size()) return -1;
            if (compare(text[position], symbol)) return -1;
            if (compare(symbol, text[position])) return 1;
            ++position;
        }
        return 0;
    };
    auto bound = [&](bool strict) {
        std::size_t left = 0, right = sa.size();
        while (left < right) {
            std::size_t mid = left + (right - left) / 2;
            int value = relation(sa[mid]);
            if (value < 0 || (strict && value == 0)) left = mid + 1;
            else right = mid;
        }
        return left;
    };
    std::size_t first = bound(false), last = bound(true);
    std::vector<std::size_t> result(sa.begin() + first, sa.begin() + last);
    std::sort(result.begin(), result.end());
    return result;
}

// LCP соседних суффиксов и RMQ позволяют не сравнивать общий префикс заново.
template <class Symbol, class Compare = std::less<>>
class SuffixArrayLcpIndex {
    std::vector<Symbol> text;
    std::vector<std::size_t> sa;
    Compare compare;
    std::vector<int> logarithm;
    std::vector<std::vector<std::size_t>> minimum;

    bool equal(const Symbol& a, const Symbol& b) const {
        return !compare(a, b) && !compare(b, a);
    }

    std::size_t lcp(std::size_t a, std::size_t b) const {
        if (a == b) return text.size() - sa[a];
        if (a > b) std::swap(a, b);
        std::size_t left = a + 1, right = b;
        int level = logarithm[right - left + 1];
        return std::min(minimum[level][left],
                        minimum[level][right - (std::size_t{1} << level) + 1]);
    }

    std::pair<int, std::size_t> compareAt(
        std::size_t suffixRank, const std::vector<Symbol>& pattern,
        std::size_t matched) const {
        std::size_t position = sa[suffixRank] + matched;
        while (matched < pattern.size() && position < text.size() &&
               equal(text[position], pattern[matched])) {
            ++matched;
            ++position;
        }
        if (matched == pattern.size()) return {0, matched};
        if (position == text.size() || compare(text[position], pattern[matched]))
            return {-1, matched};
        return {1, matched};
    }

    std::size_t bound(const std::vector<Symbol>& pattern, bool strict) const {
        std::ptrdiff_t left = -1;
        std::ptrdiff_t right = static_cast<std::ptrdiff_t>(sa.size());
        std::size_t leftMatched = 0, rightMatched = 0;
        while (right - left > 1) {
            std::ptrdiff_t middle = left + (right - left) / 2;
            std::size_t mid = static_cast<std::size_t>(middle);
            std::pair<int, std::size_t> result;
            if (left < 0 || right == static_cast<std::ptrdiff_t>(sa.size()) ||
                leftMatched == rightMatched) {
                result = compareAt(mid, pattern,
                                   std::min(leftMatched, rightMatched));
            } else if (leftMatched < rightMatched) {
                std::size_t common = lcp(mid, static_cast<std::size_t>(right));
                if (common < rightMatched) result = {-1, common};
                else if (common > rightMatched) result = {1, rightMatched};
                else result = compareAt(mid, pattern, rightMatched);
            } else {
                std::size_t common = lcp(static_cast<std::size_t>(left), mid);
                if (common < leftMatched) result = {1, common};
                else if (common > leftMatched) result = {-1, leftMatched};
                else result = compareAt(mid, pattern, leftMatched);
            }
            if (result.first < 0 || (strict && result.first == 0)) {
                left = middle;
                leftMatched = result.second;
            } else {
                right = middle;
                rightMatched = result.second;
            }
        }
        return static_cast<std::size_t>(right);
    }

public:
    SuffixArrayLcpIndex(std::vector<Symbol> symbols,
                        std::vector<std::size_t> suffixArray,
                        Compare ordering = {})
        : text(std::move(symbols)), sa(std::move(suffixArray)),
          compare(std::move(ordering)) {
        const std::size_t n = sa.size();
        if (n == 0) return;
        std::vector<std::size_t> inverse(n), adjacent(n);
        for (std::size_t i = 0; i < n; ++i) inverse[sa[i]] = i;
        std::size_t matched = 0;
        for (std::size_t position = 0; position < n; ++position) {
            std::size_t order = inverse[position];
            if (order == 0) {
                matched = 0;
                continue;
            }
            std::size_t other = sa[order - 1];
            while (position + matched < n && other + matched < n &&
                   equal(text[position + matched], text[other + matched]))
                ++matched;
            adjacent[order] = matched;
            if (matched > 0) --matched;
        }
        logarithm.resize(n + 1);
        for (std::size_t i = 2; i <= n; ++i)
            logarithm[i] = logarithm[i / 2] + 1;
        minimum.push_back(std::move(adjacent));
        for (int level = 1; (std::size_t{1} << level) <= n; ++level) {
            std::size_t length = std::size_t{1} << level;
            minimum.emplace_back(n - length + 1);
            for (std::size_t i = 0; i + length <= n; ++i)
                minimum[level][i] = std::min(
                    minimum[level - 1][i],
                    minimum[level - 1][i + length / 2]);
        }
    }

    std::vector<std::size_t> find(const std::vector<Symbol>& pattern) const {
        if (pattern.empty()) return {};
        std::size_t first = bound(pattern, false);
        std::size_t last = bound(pattern, true);
        std::vector<std::size_t> result(sa.begin() + first, sa.begin() + last);
        std::sort(result.begin(), result.end());
        return result;
    }
};

inline std::vector<std::size_t> findWithSuffixArrayAccelerated(
    const std::string& text, const std::vector<std::size_t>& sa,
    const std::string& pattern) {
    std::vector<unsigned char> symbols(text.begin(), text.end());
    std::vector<unsigned char> query(pattern.begin(), pattern.end());
    return SuffixArrayLcpIndex<unsigned char>(std::move(symbols), sa).find(query);
}

template <class TextIt, class PatternIt, class Compare = std::less<>>
std::vector<std::size_t> findWithSuffixArrayAcceleratedGeneric(
    TextIt textFirst, TextIt textLast, const std::vector<std::size_t>& sa,
    PatternIt patternFirst, PatternIt patternLast, Compare compare = {}) {
    using Symbol = typename std::iterator_traits<TextIt>::value_type;
    std::vector<Symbol> text(textFirst, textLast);
    std::vector<Symbol> pattern(patternFirst, patternLast);
    return SuffixArrayLcpIndex<Symbol, Compare>(
        std::move(text), sa, std::move(compare)).find(pattern);
}
