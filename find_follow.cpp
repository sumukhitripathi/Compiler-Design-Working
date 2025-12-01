#include <bits/stdc++.h>
using namespace std;
map<char, vector<string>> grammar;  
map<char, set<char>> firstSet;      
map<char, set<char>> followSet;      
set<char> visitedFirst;
void findFirst(char nonTerminal) {
   if (visitedFirst.count(nonTerminal))
       return;
   visitedFirst.insert(nonTerminal);
   for (string prod : grammar[nonTerminal]) {
       for (int i = 0; i < (int)prod.size(); i++) {
           char symbol = prod[i];
           if (!isupper(symbol)) {
               firstSet[nonTerminal].insert(symbol);
               break;
           } else {  
               findFirst(symbol);
               bool hasEps = false;
               for (char c : firstSet[symbol]) {
                   if (c != '#')
                       firstSet[nonTerminal].insert(c);
                   else
                       hasEps = true;
               }
               if (!hasEps)
                   break;
               if (i == prod.size() - 1)
                   firstSet[nonTerminal].insert('#');
           }
       }
   }
}
void computeFollow() {
   char startSymbol = grammar.begin()->first;
   followSet[startSymbol].insert('$');
   bool changed = true;
   while (changed) {
       changed = false;
       for (auto &rule : grammar) {
           char A = rule.first;
           for (string prod : rule.second) {
               for (int i = 0; i < (int)prod.size(); i++) {
                   char B = prod[i];
                   if (!isupper(B)) continue;
                   string beta = prod.substr(i + 1);
                   bool epsInBeta = false;
                   if (!beta.empty()) {
                       epsInBeta = true;
                       for (char c : beta) {
                           if (isupper(c)) {
                               for (char f : firstSet[c]) {
                                   if (f != '#')
                                       changed |= followSet[B].insert(f).second;
                               }
                               if (firstSet[c].count('#'))
                                   epsInBeta = true;
                               else {
                                   epsInBeta = false;
                                   break;
                               }
                           } else {
                               if (c != '#')
                                   changed |= followSet[B].insert(c).second;
                               epsInBeta = false;
                               break;
                           }
                       }
                   }
                   if (beta.empty() || epsInBeta)
                       for (char c : followSet[A])
                           changed |= followSet[B].insert(c).second;
               }
           }
       }
   }
}
int main() {
   int n;
   cout << "Enter number of productions: ";
   cin >> n;
   cin.ignore();
   cout << "Enter productions (e.g. E->TR or R->+TR|ε):\n";
   for (int i = 0; i < n; i++) {
       string input;
       getline(cin, input);
       if (input.empty()) {
           i--;
           continue;
       }
       input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());
       size_t pos = input.find("->");
       if (pos == string::npos) {
           cerr << "Invalid format! Use ->\n";
           return 1;
       }
       char lhs = input[0];
       string rhs = input.substr(pos + 2);
       string prod = "";
       for (size_t j = 0; j < rhs.size(); j++) {
           if (rhs[j] == '|') {
               grammar[lhs].push_back(prod);
               prod = "";
           } else {
               if (rhs[j] == 'e') prod += '#';
               else if ((unsigned char)rhs[j] == 0xCE && j + 1 < rhs.size() && (unsigned char)rhs[j + 1] == 0xB5) {
                   prod += '#';
                   j++;
               } else prod += rhs[j];
           }
       }
       grammar[lhs].push_back(prod);
   }
   for (auto &r : grammar)
       findFirst(r.first);
   computeFollow();
   cout << "\nFIRST sets:\n";
   for (auto &r : grammar) {
       cout << "FIRST(" << r.first << ") = { ";
       for (char c : firstSet[r.first])
           cout << (c == '#' ? "ε" : string(1, c)) << " ";
       cout << "}\n";
   }
   cout << "\nFOLLOW sets:\n";
   for (auto &r : grammar) {
       cout << "FOLLOW(" << r.first << ") = { ";
       for (char c : followSet[r.first]) {
           if (c == '$') cout << "$ ";
           else if (c == '#') cout << "ε ";
           else cout << c << " ";
       }
       cout << "}\n";
   }
   return 0;
}