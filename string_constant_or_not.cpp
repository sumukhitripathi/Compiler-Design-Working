//Check string is costant or not
#include <iostream>
#include<string>
#include<cctype>

using namespace std;
int main() {
   string word;
   cout<<"Enter word: ";
   getline(cin,word);
   
   for (int i=0; i<word.length(); ++i){
       if (!isdigit(word[i])){
           cout<<"Not a constant";
           return 0;
       }
   } 
   cout<<"Is a constant";
          
   return 0;
}