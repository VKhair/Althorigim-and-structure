#include<iostream>
using namespace std;
void Swap(int &a, int &b)
{
    int temp=a;
    a=b;
    b=temp;
}
int Partition(int a[],int low,int high)
{
    int i=low;
    int j=high-1;
    while(true)
    {
        while(i<=j&&a[i]<a[high]) i++;
        while(j>=i&&a[j]>a[high]) j--;
        if(i>=j) break;
        Swap(a[i++],a[j--]);
    }    
    Swap(a[high],a[i]);
    return i;
}
void QuickSort(int a[],int l, int h)
{
    if(l<h)
    {
        int pi=Partition(a,l,h);
        QuickSort(a,l,pi-1);
        QuickSort(a,pi+1,h);
    }
    
}
int main() 
{ 	
    int Arr[]={10,9,8,7,6,5,4,3,2,1};
    QuickSort(Arr,0,9);
    for(int i=0;i<10;i++)
    cout<<Arr[i]<<" ";
	return 0; 
}

