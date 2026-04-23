#include <catch2/catch_test_macros.hpp>
#include "damerau_levenshtein.hpp"

TEST_CASE(
    "Function works on the example from the presentation", "[presentation]") {
    REQUIRE(damerau_levenshtein("bkaoc", "kaco") == 2);
}

TEST_CASE("Empty strings", "[custom]") {
    REQUIRE(damerau_levenshtein("", "") == 0);
    REQUIRE(damerau_levenshtein("", "a") == 1);
    REQUIRE(damerau_levenshtein("a", "") == 1);
}

TEST_CASE("Identical strings", "[custom]") {
    REQUIRE(damerau_levenshtein("abc", "abc") == 0);
    REQUIRE(damerau_levenshtein("", "") == 0);
}

TEST_CASE("Single character strings", "[custom]") {
    REQUIRE(damerau_levenshtein("a", "b") == 1);
    REQUIRE(damerau_levenshtein("a", "a") == 0);
}

TEST_CASE("Adjacent transposition", "[custom]") {
    REQUIRE(damerau_levenshtein("ab", "ba") == 1);
    REQUIRE(damerau_levenshtein("ca", "ac") == 1);
    REQUIRE(damerau_levenshtein("abc", "bac") == 1);
}

TEST_CASE("Insert operations only", "[custom]") {
    REQUIRE(damerau_levenshtein("abc", "abcd") == 1);
    REQUIRE(damerau_levenshtein("ab", "abc") == 1);
}

TEST_CASE("Delete operations only", "[custom]") {
    REQUIRE(damerau_levenshtein("abcd", "abc") == 1);
    REQUIRE(damerau_levenshtein("abc", "ab") == 1);
}

TEST_CASE("Substitution operations only", "[custom]") {
    REQUIRE(damerau_levenshtein("abc", "abd") == 1);
    REQUIRE(damerau_levenshtein("abc", "xyz") == 3);
}

TEST_CASE("Multiple operations", "[custom]") {
    REQUIRE(damerau_levenshtein("abc", "bcd") == 2);
    REQUIRE(damerau_levenshtein(" kitten", "sitting") == 4);
}

TEST_CASE("LDL: identical strings", "[ldl]") {
    REQUIRE(lopatkin_damerau_levenshtein("abc", "abc") == 0);
    REQUIRE(lopatkin_damerau_levenshtein("", "") == 0);
}

TEST_CASE("LDL: adjacent transposition", "[ldl]") {
    REQUIRE(lopatkin_damerau_levenshtein("ab", "ba") == 1);
    REQUIRE(lopatkin_damerau_levenshtein("abc", "bac") == 1);
}

TEST_CASE("LDL: non-adjacent transposition", "[ldl]") {
    REQUIRE(lopatkin_damerau_levenshtein("acb", "bca") == 1);
    REQUIRE(lopatkin_damerau_levenshtein("abcdef", "afcdeb") == 1);
}
