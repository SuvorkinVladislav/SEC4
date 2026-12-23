#include "replacer.hpp"
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

using namespace std;

const string original = "https://github.com/google/googletest.git";
const string mirror = "https://gitlab.mai.ru/mirrors/googletest.git";
const Rules rules = {{original, mirror}};

string declaration(const string& address) {
    return "FetchContent_Declare(lib GIT_REPOSITORY " + address + " GIT_TAG main)\n";
}

TEST(RdRules, ReadsTwoPairs) {
    const Rules result = rdRules("a.git mirror-a.git\nb.git mirror-b.git\n");
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result.at("a.git"), "mirror-a.git");
    EXPECT_EQ(result.at("b.git"), "mirror-b.git");
}

TEST(RdRules, AcceptsEmptyText) {
    EXPECT_TRUE(rdRules("").empty());
}

TEST(RdRules, RejectsMissingTarget) {
    EXPECT_THROW(rdRules("a.git\n"), runtime_error);
}

TEST(RdRules, RejectsRepeatedSource) {
    EXPECT_THROW(rdRules("a.git mirror-a.git\na.git mirror-b.git\n"), runtime_error);
}

TEST(Rewrite, ReplacesAddress) {
    const string result = rewrite(declaration(original), rules);
    EXPECT_EQ(result, declaration(mirror));
}

TEST(Rewrite, PreservesMultilineFormattingAndTag) {
    const string input = "FetchContent_Declare(\n    lib\n    GIT_REPOSITORY "
        + original + "\n    GIT_TAG main\n)\n";
    const string expected = "FetchContent_Declare(\n    lib\n    GIT_REPOSITORY "
        + mirror + "\n    GIT_TAG main\n)\n";
    EXPECT_EQ(rewrite(input, rules), expected);
}

TEST(Rewrite, ReplacesTwoRepositories) {
    const string fmt = "https://github.com/fmtlib/fmt.git";
    const string fmtMirror = "https://gitlab.mai.ru/mirrors/fmt.git";
    const Rules twoRules = {{original, mirror}, {fmt, fmtMirror}};
    const string input = declaration(original) + declaration(fmt);
    const string expected = declaration(mirror) + declaration(fmtMirror);
    EXPECT_EQ(rewrite(input, twoRules), expected);
}

TEST(Rewrite, KeepsAllowedAddress) {
    const string input = declaration(mirror);
    EXPECT_EQ(rewrite(input, rules), input);
}

TEST(Rewrite, KeepsUnknownAddress) {
    const string input = declaration("https://github.com/nlohmann/json.git");
    EXPECT_EQ(rewrite(input, rules), input);
}

TEST(Rewrite, IgnoresOtherCommands) {
    const string input = "set(REPO " + original + ")\nmessage(GIT_REPOSITORY " + original + ")\n";
    EXPECT_EQ(rewrite(input, rules), input);
}