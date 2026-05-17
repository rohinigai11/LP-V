#include<iostream>
#include<omp.h>
using namespace std;

int main()
{
	int a[100], n, i;
	int min, max, sum=0;
	float avg;
	
	cout<<"Enter no. of elements: ";
	cin>>n;
	
	cout<<endl<<"Enter elements: ";
	for(i=0; i<n; i++)
	{
		cin>>a[i];
	}
	
	#pragma omp parallel for reduction(+:sum)
	for(i=0; i<n; i++)
	{
		sum+=a[i];
	}
	
	max=a[0];
	min=a[0];
	#pragma omp parallel for reduction(max:max)
	for(i=0; i<n; i++)
	{
		if(a[i]>max)
		{
			max=a[i];
		}
	}
	
	#pragma omp parallel for reduction(min:min)
	for(i=0; i<n; i++)
	{
		if(a[i]<min)
		{
			min=a[i];
		}
	}
	
	avg = (float)sum/n;
	
	cout<<endl<<"Sum: "<<sum;
	cout<<endl<<"Max: "<<max;
	cout<<endl<<"Min: "<<min;
	cout<<endl<<"Avg: "<<avg;
	
	return 0;
}
