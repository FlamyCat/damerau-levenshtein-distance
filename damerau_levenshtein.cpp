#include "damerau_levenshtein.hpp"

#include <algorithm>
#include <limits>
#include <vector>

int damerau_levenshtein(const char c1, const char c2) {
    return c1 != c2;
}

int damerau_levenshtein(const std::string &s1, const std::string &s2) {
    std::vector distance(s1.size() + 1, std::vector<int>(s2.size() + 1));

    for (auto i = 0uz; i <= s1.size(); ++i) {
        for (auto j = 0uz; j <= s2.size(); ++j) {
            if (i == 0) {
                distance[i][j] = j;
            } else if (j == 0) {
                distance[i][j] = i;
            } else {
                const auto insertion_cost = distance[i - 1][j] + 1;
                const auto deletion_cost = distance[i][j - 1] + 1;

                const auto cost = damerau_levenshtein(s1[i - 1], s2[j - 1]);
                const auto replacement_cost = distance[i - 1][j - 1] + cost;

                const auto transposition_cost = i > 1 && j > 1 &&
                        s1[i - 2] == s2[j - 1] && s1[i - 1] == s2[j - 2]
                    ? distance[i - 2][j - 2] +
                        damerau_levenshtein(s1[i - 2], s2[j - 2])
                    : std::numeric_limits<int>::max();

                distance[i][j] = std::min(
                    {insertion_cost,
                     deletion_cost,
                     replacement_cost,
                     transposition_cost});
            }
        }
    }

    return distance[s1.size()][s2.size()];
}

int lopatkin_damerau_levenshtein(const std::string &s1, const std::string &s2) {
    std::vector distance(s1.size() + 1, std::vector<int>(s2.size() + 1));

    for (auto i = 0uz; i <= s1.size(); ++i) {
        for (auto j = 0uz; j <= s2.size(); ++j) {
            if (i == 0) {
                distance[i][j] = j;
            } else if (j == 0) {
                distance[i][j] = i;
            } else {
                const auto insertion_cost = distance[i - 1][j] + 1;
                const auto deletion_cost = distance[i][j - 1] + 1;

                const auto cost = damerau_levenshtein(s1[i - 1], s2[j - 1]);
                const auto replacement_cost = distance[i - 1][j - 1] + cost;

                auto transposition_cost = i > 1 && j > 1 &&
                        s1[i - 2] == s2[j - 1] && s1[i - 1] == s2[j - 2]
                    ? distance[i - 2][j - 2] + 1
                    : std::numeric_limits<int>::max();

                for (auto k = 0uz; k < i - 1; ++k) {
                    for (auto l = 0uz; l < j - 1; ++l) {
                        if (s1[k] == s2[j - 1] && s1[i - 1] == s2[l]) {
                            transposition_cost = std::min(
                                transposition_cost, distance[k][l] + 1);
                        }
                    }
                }

                distance[i][j] = std::min(
                    {insertion_cost,
                     deletion_cost,
                     replacement_cost,
                     transposition_cost});
            }
        }
    }

    return distance[s1.size()][s2.size()];
}
