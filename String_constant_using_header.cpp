#include<iostream>
#include "header.h"
using namespace std;

int main()
{
   cout<<"Enter string here : ";
   string s;
   cin>>s;
   
   constOrNot(s)?cout<<"Constant":cout<<"Not a constant";
}
