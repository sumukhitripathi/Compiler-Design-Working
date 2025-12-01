#include <bits/stdc++.h>
using namespace std;
map<char, vector<string>> grammar;  
map<char, set<char>> firstSet;       
set<char> visited;                  
void findFirst(char nonTerminal) {
   if (visited.count(nonTerminal))
       return;
   visited.insert(nonTerminal);
   for (string prod : grammar[nonTerminal]) {
       for (int i = 0; i < (int)prod.size(); i++) {
           char symbol = prod[i];
           if (!isupper(symbol)) {
               firstSet[nonTerminal].insert(symbol);
               break;
           }
           else {
               findFirst(symbol);
               bool epsilonFound = false;
               for (char c : firstSet[symbol]) {
                   if (c != '#')  // '#' represents epsilon
                       firstSet[nonTerminal].insert(c);
                   else
                       epsilonFound = true;
               }
               if (!epsilonFound)
                   break;
               if (i == prod.size() - 1)
                   firstSet[nonTerminal].insert('#');
           }
       }
   }
}
int main() {
    system("chcp 65001 > nul");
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
           cerr << "Invalid production format! Use ->\n";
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
               if (rhs[j] == 'e') { //e for epsilon
                   prod += '#';
               }
               else if ((unsigned char)rhs[j] == 0xCE && j + 1 < rhs.size() && (unsigned char)rhs[j + 1] == 0xB5) {
                   prod += '#';
                   j++;
               } else {
                   prod += rhs[j];
               }
           }
       }
       grammar[lhs].push_back(prod);
   }
   for (auto &rule : grammar)
       findFirst(rule.first);
   cout << "\nFIRST sets:\n";
   for (auto &rule : grammar) {
       cout << "FIRST(" << rule.first << ") = { ";
       for (char c : firstSet[rule.first]) {
           if (c == '#')
               cout << "ε ";
           else
               cout << c << " ";
       }
       cout << "}\n";
   }
   return 0;
}