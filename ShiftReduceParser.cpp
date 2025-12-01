/*
Grammar:
S->ABC, A->a, B->b, C->c
*/

#include<iostream>
#include<vector>
#include<cstring>
using namespace std;
int z = 0, i = 0, j = 0, c = 0;
char a[15], ac[15], stk[15], act[15];

void check(){
   strcpy(ac, "Reduced to ");
   for (z = 0; z < c; z++)
   {
       if (stk[z] == 'a')
       {
           printf("%sA -> a", ac);
           stk[z] = 'A';
           stk[z + 1] = '\0';
           printf("\n$%s\t%s$\t", stk, a);
       }

       else if (stk[z] == 'b')
       {
           printf("%sB -> b", ac);
           stk[z] = 'B';
           stk[z + 1] = '\0';
           printf("\n$%s\t%s$\t", stk, a);
       }

       else if (stk[z] == 'c')
       {
           printf("%sC -> c", ac);
           stk[z] = 'C';
           stk[z + 1] = '\0';
           printf("\n$%s\t%s$\t", stk, a);
       }
   }
   
   for (z = 0; z < c - 2; z++)
   {
       if (stk[z] == 'A' && stk[z + 1] == 'B' && stk[z + 2] == 'C')
       {
           printf("%sS -> ABC", ac);
           stk[z] = 'S';
           stk[z + 1] = '\0';
           stk[z + 2] = '\0';

           printf("\n$%s\t%s$\t", stk, a);

           i = i - 2;
       }
   }
   return;
}

int main(){
   printf("GRAMMAR is -\nS -> ABC\nA -> a\nB -> b\nC -> c\n");

   cout<<"Enter string: ";
   char str[15];
   cin >> str;
   strcpy(a, str);

   c = strlen(a);
   strcpy(act, "SHIFT");

   printf("\nstack \t input \t action");
   printf("\n$\t%s$\t", a);

   for (i = 0, j = 0; j < c; i++, j++)
   {
       printf("%s", act);

       stk[i] = a[j];
       stk[i + 1] = '\0';

       a[j] = ' ';

       printf("\n$%s\t%s$\t", stk, a);

       check();
   }
   check();

   if (stk[0] == 'S' && stk[1] == '\0') 
       printf("Accept\n");
   else
       printf("Reject\n");

   return 0;
}
