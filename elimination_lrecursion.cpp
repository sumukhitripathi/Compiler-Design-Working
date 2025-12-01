// Removing Direct + Indirect Left Recursion from Grammar
#include <iostream>
#include <string>
#include <vector>
using namespace std;
class nonTerminal {
    string head;
    vector<string> productionRules;
public:
    nonTerminal(string head) { this->head = head; }
    string getName() { return head; }
    vector<string> getRules() { return productionRules; }
    void addRule(string rule) { productionRules.push_back(rule); }
    void setRules(vector<string> rules) {
        productionRules.clear();
        for (auto &r : rules) productionRules.push_back(r);
    }
    void printRule() {
        cout << head << " -> ";
        for (int i = 0; i < productionRules.size(); i++) {
            cout << productionRules[i];
            if (i != productionRules.size() - 1) cout << " | ";
        }
        cout << endl;
    }
};
class Grammar {
    vector<nonTerminal> nonTerminals;
public:
    void addRule(string rule) {
        bool nt = 0;
        string parse = "";
        for (char c : rule) {
            if (c == ' ') {
                if (!nt) {
                    nonTerminal newNT(parse);
                    nonTerminals.push_back(newNT);
                    nt = 1;
                    parse = "";
                } else if (parse.size()) {
                    nonTerminals.back().addRule(parse);
                    parse = "";
                }
            } else if (c != '|' && c != '-' && c != '>') {
                parse += c;
            }
        }
        if (nonTerminals.size() && parse.size()) {
            nonTerminals.back().addRule(parse);
        }
    }
    void inputdata() {
        int n;
        cout << "Enter number of productions: ";
        cin >> n;
        cin.ignore();
        for (int i = 0; i < n; i++) {
            string data;
            cout << "Enter Production " << i + 1 << ": ";
            getline(cin, data);
            addRule(data);
        }
    }
    void eliminateLeftRecursion() {
        int n = nonTerminals.size();
        for (int i = 0; i < n; i++) {
            // Step 1: eliminate indirect left recursion
            for (int j = 0; j < i; j++) {
                vector<string> newRules;
                for (auto rule : nonTerminals[i].getRules()) {
                    if (rule[0] == nonTerminals[j].getName()[0]) {
                        // Replace Ai -> Aj γ
                        for (auto ruleJ : nonTerminals[j].getRules()) {
                            newRules.push_back(ruleJ + rule.substr(1));
                        }
                    } else {
                        newRules.push_back(rule);
                    }
                }
                nonTerminals[i].setRules(newRules);
            }
            // Step 2: eliminate direct left recursion on Ai
            vector<string> alpha, beta;
            for (auto rule : nonTerminals[i].getRules()) {
                if (rule[0] == nonTerminals[i].getName()[0]) {
                    alpha.push_back(rule.substr(1)); // Ai -> Ai α
                } else {
                    beta.push_back(rule);
                }
            }
            if (!alpha.empty()) {
                string A = nonTerminals[i].getName();
                string Aprime = A + "'";
                nonTerminal newA(A);
                nonTerminal newAprime(Aprime);
                for (auto b : beta) newA.addRule(b + Aprime);
                for (auto a : alpha) newAprime.addRule(a + Aprime);
                newAprime.addRule("ε");
                // Replace Ai with newA and add Aprime
                nonTerminals[i] = newA;
                nonTerminals.insert(nonTerminals.begin() + i + 1, newAprime);
                n++;
                i++; // skip Aprime
            }
        }
    }
    void printGrammar() {
        for (auto nt : nonTerminals) {
            nt.printRule();
        }
    }
};
int main() {
    Grammar G;
    G.inputdata();
    cout << "\nOriginal Grammar:\n";
    G.printGrammar();
    G.eliminateLeftRecursion();
    cout << "\nGrammar after Removing Left Recursion:\n";
    G.printGrammar();
    return 0;
}