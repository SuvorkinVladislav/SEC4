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

TEST(Rewrite, ReplacesAddressAndReturnsStatistics) {
    const RewriteResult result = rewrite(declaration(original), rules);
    EXPECT_EQ(result.text, declaration(mirror));
    EXPECT_EQ(result.found, 1u);
    EXPECT_EQ(result.replaced, 1u);
    EXPECT_EQ(result.already_allowed, 0u);
    EXPECT_TRUE(result.warnings.empty());
}

TEST(Rewrite, PreservesMultilineFormattingAndTag) {
    const string input = "FetchContent_Declare(\n    lib\n    GIT_REPOSITORY "
        + original + "\n    GIT_TAG main\n)\n";
    const string expected = "FetchContent_Declare(\n    lib\n    GIT_REPOSITORY "
        + mirror + "\n    GIT_TAG main\n)\n";
    EXPECT_EQ(rewrite(input, rules).text, expected);
}

TEST(Rewrite, ReplacesTwoRepositories) {
    const string fmt = "https://github.com/fmtlib/fmt.git";
    const string fmtMirror = "https://gitlab.mai.ru/mirrors/fmt.git";
    const Rules twoRules = {{original, mirror}, {fmt, fmtMirror}};

    const RewriteResult result = rewrite(declaration(original) + declaration(fmt), twoRules);

    EXPECT_EQ(result.text, declaration(mirror) + declaration(fmtMirror));
    EXPECT_EQ(result.found, 2u);
    EXPECT_EQ(result.replaced, 2u);
}

TEST(Rewrite, RecognizesAlreadyAllowedAddress) {
    const RewriteResult result = rewrite(declaration(mirror), rules);
    EXPECT_EQ(result.text, declaration(mirror));
    EXPECT_EQ(result.found, 1u);
    EXPECT_EQ(result.replaced, 0u);
    EXPECT_EQ(result.already_allowed, 1u);
    EXPECT_TRUE(result.warnings.empty());
}

TEST(Rewrite, PreservesUnknownAddressAndReturnsWarning) {
    const string unknown = "https://github.com/nlohmann/json.git";
    const RewriteResult result = rewrite(declaration(unknown), rules);
    EXPECT_EQ(result.text, declaration(unknown));
    EXPECT_EQ(result.found, 1u);
    EXPECT_EQ(result.replaced, 0u);
    EXPECT_EQ(result.already_allowed, 0u);
    ASSERT_EQ(result.warnings.size(), 1u);
    EXPECT_EQ(result.warnings.front(), "Нет разрешённой замены для " + unknown);
}

TEST(Rewrite, IgnoresRepositoryTextInOtherCommands) {
    const string input = "set(REPO " + original + ")\nmessage(GIT_REPOSITORY " + original + ")\n";
    const RewriteResult result = rewrite(input, rules);
    EXPECT_EQ(result.text, input);
    EXPECT_EQ(result.found, 0u);
    EXPECT_TRUE(result.warnings.empty());
}