#include "replacer.hpp"
#include <sstream>
#include <stdexcept>
#include <vector>
#include <cstddef>

using namespace std;

enum class FragmentType {
    Text,
    Open = '(',
    Close = ')'
};

struct Fragment {
    FragmentType type;
    size_t begin;
    size_t length;
};

bool space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

string lower(string value) {
    for (char& c: value) {
        if (c >= 'A' && c <= 'Z') {
            c = c - 'A' + 'a';
        }
    }
    return value;
}

// FetchContent_Declare(lib GIT_REPOSITORY repo.git)
vector<Fragment> splitFrag(const string& text) {
    vector<Fragment> fragments;
    size_t x = 0;

    while (x < text.size()) {
        if (space(text[x])) {
            x++;
            continue;
        }

        if (text[x] == '(') {
            fragments.push_back({FragmentType::Open, x, 1});
            x++;
            continue;
        }

        if (text[x] == ')') {
            fragments.push_back({FragmentType::Close, x, 1});
            x++;
            continue;
        }

        const size_t begin = x;

        while (x < text.size() && !space(text[x]) && text[x] != '(' && text[x] != ')') {
            x++;
        }
        fragments.push_back({FragmentType::Text, begin, x - begin});
    }
    return fragments;
}

Rules rdRules(const string& text) {
    Rules rules;
    istringstream input(text);
    string line;

    while (getline(input, line)) {
        istringstream stream(line);
        string key, value;

        stream >> key >> value;

        if (rules.count(key) != 0) {
            throw runtime_error("Повторяется исходный адрес: " + key);
        }
        rules[key] = value;
    }
    return rules;
}

string rewrite(const string& text, const Rules& rules) {
    string result = text;

    const vector<Fragment> fragments = splitFrag(text);
    vector<size_t> changes;
    size_t i = 0;

    while (i < fragments.size()) {
        const Fragment& first = fragments[i];

        string command = lower(text.substr(first.begin, first.length));

        size_t end = i + 2;

        while (end < fragments.size() && fragments[end].type != FragmentType::Close) {
            end++;
        }

        end++;

        if (command == "fetchcontent_declare") {
            for (size_t a = i + 3; a < end - 1; a++) {
                const Fragment& parameter = fragments[a];

                string name = text.substr(parameter.begin, parameter.length);

                if (name != "GIT_REPOSITORY") {
                    continue;
                }

                a++;
                const Fragment& repository = fragments[a];

                string address = text.substr(repository.begin, repository.length);

                bool allowed = false;

                for (const auto& rule: rules) {
                    if (rule.second == address) {
                        allowed = true;
                        break;
                    }
                }
                if (!allowed && rules.count(address) != 0) {
                    changes.push_back(a);
                }
            }
        }

        i = end;
    }

    for (size_t n = changes.size(); n > 0; n--) {
        size_t index = changes[n - 1];
        const Fragment& fragment = fragments[index];

        string address = text.substr(fragment.begin, fragment.length);

        result.replace(fragment.begin, fragment.length, rules.at(address));
    }

    return result;
}