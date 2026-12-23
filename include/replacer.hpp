#pragma once
#include <cstddef>
#include <map>
#include <string>
#include <vector>

using namespace std;

using Rules = map<string, string>;

struct RewriteResult {
    string text;
    size_t found = 0;
    size_t replaced = 0;
    size_t already_allowed = 0;
    vector<string> warnings;
};

Rules rdRules(const string &text);

RewriteResult rewrite(const string& text, const Rules &rules);