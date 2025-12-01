#include <iostream>
#include <map>
#include <vector>
#include <sstream>
#include <set>
#include <algorithm>
using namespace std;
vector<string> split(const string& str, char delimiter) {
    vector<string> result;
    stringstream ss(str);
    string token;
    while (getline(ss, token, delimiter)) {
        result.push_back(token);
    }
    return result;
}
string longestCommonPrefix(const vector<string>& strs) {
    if (strs.empty()) return "";
    string prefix = strs[0];
    for (size_t i = 1; i < strs.size(); i++) {
        size_t j = 0;
        while (j < prefix.size() && j < strs[i].size() && prefix[j] == strs[i][j])
            j++;
        prefix = prefix.substr(0, j);
        if (prefix.empty()) break;
    }
    return prefix;
}
void leftFactor(map<string, vector<string>>& grammar) {
    bool changed = true;
    while (changed) {
        changed = false;
        map<string, vector<string>> newRules;
        for (auto& rule : grammar) {
            string lhs = rule.first;
            vector<string> prods = rule.second;
            sort(prods.begin(), prods.end());
            bool factored = false;
            for (size_t i = 0; i < prods.size();) {
                vector<string> group = { prods[i] };
                size_t j = i + 1;
                while (j < prods.size() && prods[j][0] == prods[i][0]) {
                    group.push_back(prods[j]);
                    j++;
                }
                string prefix = longestCommonPrefix(group);
                if (prefix.size() > 0 && group.size() > 1) {
                    string newNonTerminal = lhs + "'";
                    while (grammar.count(newNonTerminal) || newRules.count(newNonTerminal))
                        newNonTerminal += "'";
                    vector<string> newProds;
                    for (auto& g : group) {
                        string suffix = g.substr(prefix.size());
                        newProds.push_back(suffix.empty() ? "ε" : suffix);
                    }
                    newRules[lhs].push_back(prefix + newNonTerminal);
                    newRules[newNonTerminal] = newProds;
                    factored = true;
                    changed = true;
                } else {
                    newRules[lhs].push_back(prods[i]);
                }
                i = j;
            }
            if (!factored && !newRules.count(lhs))
                newRules[lhs] = prods;
        }
        grammar = newRules;
    }
}
int main() {
    system("chcp 65001 > nul");
    int n;
    cout << "Enter number of productions: ";
    cin >> n;
    cin.ignore();
    map<string, vector<string>> grammar;
    cout << "Enter productions (e.g., E->E+T|T):\n";
    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);
        auto parts = split(line, '-');
        string lhs = parts[0];
        string rhs = parts[1].substr(1);  // Skip '>'
        grammar[lhs] = split(rhs, '|');
    }
    leftFactor(grammar);
    cout << "\nLeft Factored Grammar:\n";
    for (auto& rule : grammar) {
        cout << rule.first << " -> ";
        for (size_t i = 0; i < rule.second.size(); i++) {
            cout << rule.second[i];
            if (i != rule.second.size() - 1) cout << " | ";
        }
        cout << endl;
    }
    return 0;
}