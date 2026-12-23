#pragma once
#include <cstddef>
#include <map>
#include <string>
#include <vector>

using namespace std;

using Rules = map<string, string>;

Rules rdRules(const string &text);

string rewrite(const string& text, const Rules &rules);