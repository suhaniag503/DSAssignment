#include<iostream>
#include <ctime> //for clock()
using namespace std;

//number of rows in A = number of columns in B
 int main()
 {
   int A[10][10], B[10][10], C[10][10], r1, c1, r2, c2;
   cout<<"Enter number of rows and columns for first matrix:";
   cin>>r1>>c1;
   cout<<"Enter number of rows and columns for second matrix:";
   cin>>r2>>c2;
   //number of rows in A = number of columns in B
   if(c1!=r2)
   {
       cout<<"Incompatible matrix sizes";
       return 0;
   }
   
   cout<<"Enter elements of first matrix:"<<endl;
   for(int i=0;i<r1;i++)
       for(int j=0;j<c1;j++)
           cin>>A[i][j];
   cout<<"Enter elements of second matrix:"<<endl;
   for(int i=0;i<r2;i++)
       for(int j=0;j<c2;j++)
           cin>>B[i][j];
   
   //Multiplying by row major order
   clock_t start = clock();
   for(int i=0;i<r1;i++)
       for(int j=0;j<c2;j++)
       {
           C[i][j]=0;
           for(int k=0;k<c1;k++)
               C[i][j]+=A[i][k]*B[k][j];
       }
   cout<<"--------------------------------"<<endl;
   cout<<"Row Major Matrix:"<<endl;
   for(int i=0;i<r1;i++)
   {
       for(int j=0;j<c2;j++)
           cout<<C[i][j]<<" ";
       cout<<endl;
   }
   clock_t end = clock();
   double time_taken = double(end - start) / CLOCKS_PER_SEC;
   cout<<"Time taken for multiplication (Row Major Order): "<<time_taken<<" seconds"<<endl;

   //Multiplying by column major order
   start = clock();  
   for(int j=0;j<c2;j++)
       for(int i=0;i<r1;i++)
       {
           C[i][j]=0;
           for(int k=0;k<c1;k++)
               C[i][j]+=A[i][k]*B[k][j];
       }
   
   cout<<"--------------------------------"<<endl;
   cout<<"Column Major Matrix:"<<endl;
   for(int i=0;i<r1;i++)   
   {
       for(int j=0;j<c2;j++)
           cout<<C[i][j]<<" ";
       cout<<endl;
   }
   end = clock();
   time_taken = double(end - start) / CLOCKS_PER_SEC;
   cout<<"Time taken for multiplication (Column Major Order): "<<time_taken<<" seconds"<<endl;

   return 0;
 }