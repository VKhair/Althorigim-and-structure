#include<iostream>
using namespace std;
void SelectionSort(int Arr[], int n)
{
    for(int i=0;i<n-1;i++)
    {
        int vtmin = i;
        for(int j=i+1;j<n;j++)
        {
            if(Arr[j]<Arr[vtmin])
                vtmin=j;
        }        
        if(i!=vtmin)      
        {  
            int temp=0;
            temp=Arr[i];
            Arr[i]=Arr[vtmin];
            Arr[vtmin]=temp;
        }
    }

}

int main()
{
    srand(time(0));
    int Arr[50]={0};
    for(int i=0;i<50;i++)
    {
        Arr[i]=rand()%1000 +1;
        cout<<Arr[i]<<" ";
    }    
    SelectionSort(Arr,50);
    cout<<endl;
    for(int i=0;i<50;i++)
    {
        
        cout<<Arr[i]<<" ";
    }    
    return 0;
}
