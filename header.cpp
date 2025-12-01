
#include "header.h"
#include<iostream>
#include<cctype>
using namespace std;
bool constOrNot(string str){
   bool flag=true;
   for(char ch:str){
       if(isdigit(ch)==false){
           flag=false;
           break;
       }
   }
   return flag;
}
