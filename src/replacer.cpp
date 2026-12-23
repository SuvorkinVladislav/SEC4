#include "replacer.hpp"
#include <sstream>
#include <stdexcept>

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

void syntaxError(const string& message) {
    throw runtime_error(message);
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
        const size_t first = line.find_first_not_of(" \t\r");

        if (first == string::npos) {
            continue;
        }

        istringstream row(line);
        string source, target;

        row >> source >> target;

        if (source.empty() || target.empty()) {
            syntaxError("В строке правил должны быть два адреса.");
        }

        if (rules.count(source) != 0) {
            syntaxError("Повторяется исходный адрес: " + source);
        }
        rules[source] = target;
    }
    return rules;
}

RewriteResult rewrite(const string& text, const Rules& rules) {
    RewriteResult result;
    result.text = text;

    const vector<Fragment> fragments = splitFrag(text);
    vector<size_t> changes;
    size_t x = 0;

    while (x < fragments.size()) {
        const Fragment& first = fragments[x];

        string command = lower(text.substr(first.begin, first.length));

        size_t end = x + 2;

        while (end < fragments.size() && fragments[end].type != FragmentType::Close) {
            end++;
        }

        end++;

        if (command == "fetchcontent_declare") {
            for (size_t a = x + 3; a < end - 1; a++) {
                const Fragment& parameter = fragments[a];

                string name = text.substr(parameter.begin, parameter.length);

                if (name != "GIT_REPOSITORY") {
                    continue;
                }

                a++;
                const Fragment& repository = fragments[a];

                string address = text.substr(repository.begin, repository.length);

                result.found++;

                bool allowed = false;

                for (const auto& rule: rules) {
                    if (rule.second == address) {
                        allowed = true;
                        break;
                    }
                }

                if (allowed) {
                    result.already_allowed++;
                } else if (rules.count(address) != 0) {
                    changes.push_back(a);
                    result.replaced++;
                } else {
                    result.warnings.push_back("Нет разрешённой замены для " + address);
                }
            }
        }

        x = end;
    }

    for (size_t n = changes.size(); n > 0; n--) {
        size_t index = changes[n - 1];
        const Fragment &fragment = fragments[index];

        string address = text.substr(fragment.begin, fragment.length);

        result.text.replace(fragment.begin, fragment.length, rules.at(address));
    }

    return result;
}
