#include<iostream>
#include<omp.h>
#include<chrono>
using namespace std;
using namespace std::chrono;

void BubbleSort(int arr[], int n)
{
	for(int i=0; i<n-1; i++)
	{
		for(int j=0; j<n-1-i; j++)
		{
			if(arr[j]>arr[j+1])
			{
				int temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1]=temp;	
			}
		}
	}
}

void BuubleSortParallel(int arr[], int n)
{
	for(int i=0; i<n; i++)
	{
		#pragma omp parallel for
		for(int j=0; j<n-1; j++)
		{
			if(arr[j]>arr[j+1])
			{
				int temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
}

void display(int arr[], int n)
{
	for(int i=0; i<n ; i++)
	{
		cout<<arr[i]<<" ";
	}
}
int main()
{
	int n;
	cout<<"Enter no of elements: ";
	cin>>n;
	int arr1[100], arr2[100], arr3[100], arr4[100];
	
	cout<<endl<<"Enter elements: \n";
	for(int i=0; i<n; i++)
	{	
		cin>>arr1[i];
		
		arr2[i] = arr1[i];
		arr3[i] = arr1[i];
		arr4[i] = arr1[i];
	}
	
	cout<<endl<<"Serial Bubble Sort: ";
	auto start1 = high_resolution_clock::now();
	BubbleSort(arr1, n);
	auto end1 = high_resolution_clock::now();
	display(arr1,n);
	cout<<endl<<"Time Required: "
		<<duration_cast<microseconds>(end1-start1).count()
		<<" microseconds";
		
	cout<<endl<<"Parallel Bubble Sort: ";
	auto start2 = high_resolution_clock::now();
	BubbleSort(arr2, n);
	auto end2 = high_resolution_clock::now();
	display(arr2,n);
	cout<<endl<<"Time Required: "
		<<duration_cast<microseconds>(end2-start2).count()
		<<" microseconds";
		
	return 0;
}
