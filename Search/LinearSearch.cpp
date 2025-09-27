#include<iostream>
using namespace std;
int Ls(int a[], int n, int x)
{
    for(int i=0;i<n;i++)
        if(a[i]==x) return i;
    return -1;
}
int Ls_recursion(int a[], int n, int x, int i=0)
{   
    if(a[i]==x) return i;
    if(i>=n) return -1;
    return Ls_recursion(a,n,x,++i);

}
int main()
{
    int a[]={1,2,3,4,5,6,7,8,9,11,25,74,89};
    //cout<<"So can tim o vi tri "<<Ls(a,13,9);
    cout<<"So can tim o vi tri "<<Ls_recursion(a,13,9);
    return 0;
}