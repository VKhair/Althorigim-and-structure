#include<iostream>
using namespace std;
int BS(int a[], int n, int x)
{   
    int l=0, r=n-1;
    do {
    int mid=(l+r)/2;
    if(a[mid]==x) return mid;
    if(a[mid]<x) l=mid+1;
    if(a[mid]>x) r=mid-1;
    } while(l<=r);
    return -1;
}
int BS_recursion(int a[], int l, int r, int x)
{
    if(l>r) return -1;
    int mid=(l+r)/2;
    if(a[mid]==x) return mid;
    if(a[mid]<x) return BS_recursion(a,mid+1,r,x);
    return BS_recursion(a,l,mid-1,x);
}
int main()
{
    int a[]={1,2,3,4,5,6,7,8,9,11,25,74,89};
    
    cout<<"So can tim o vi tri "<<BS(a,13,9);
    cout<<"so can tim o vi tri "<<BS_recursion(a,0,12,9);
    return 0;
}