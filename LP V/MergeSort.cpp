#include<iostream>
#include<omp.h>
#include<chrono>
using namespace std;
using namespace std::chrono;

void merge(int arr[], int low, int mid, int high)
{
	int i=low;
	int j = mid+1;
	int k =0;
	
	int temp[100];
	
	while(i<=mid && j<=high)
	{
		if(arr[i] < arr[j])
		{
			temp[k++] = arr[i++];
		}
		else
		{
			temp[k++] = arr[j++];
		}
	}
	
	while(i<=mid)
	{
		temp[k++] = arr[i++];
	}
	
	while(j<=high)
	{
		temp[k++] = arr[j++];
	}
	
	for(int i =low, k=0; i<=high; i++,k++)
	{
		arr[i] = temp[k];
	}
}

void MergeSortSerial(int arr[], int low, int high)
{
	if(low<high)
	{
		int mid = (low + high)/2;
		
		MergeSortSerial(arr,low,mid);
		MergeSortSerial(arr, mid+1, high);
		
		merge(arr,low,mid,high);
	}
}

void MergeSortParallel(int arr[], int low, int high)
{
	if(low < high)
	{
		int mid = (low + high)/2;
		
		#pragma omp parallel sections
		{
			#pragma omp section
			{
				MergeSortParallel(arr,mid,low);				
			}
			
			#pragma omp section
			{
				MergeSortParallel(arr, mid+1, high);
			}	
		}
		merge(arr,low,mid,high);
	}
}

int display(int arr[], int n)
{
	for(int i=0; i<n; i++)
	{
		cout<<arr[i]<<" ";
	}
}
int main()
{
	int n;
	cout<<"Enter no od elements: ";
	cin>>n;
	int arr1[100], arr2[100], arr3[100], arr4[100];
	
	cout<<endl<<"Enter elements: ";
	for(int i =0; i<n; i++)
	{
		cin>>arr1[i];
		
		arr2[i] = arr1[i];
		arr3[i] = arr1[i];
		arr4[i] = arr1[i];
	}
	
	cout<<endl<<"Serial Merge Sort: ";
	auto start1 = high_resolution_clock::now();
	MergeSortSerial(arr3,0, n-1);
	auto end1 = high_resolution_clock::now();
	
	display(arr3,n);
	cout<<endl<<"Time required: "
		<<duration_cast<microseconds>(end1-start1).count()
		<<" microseconds";
		
	
	cout<<endl<<"Merge Sort Parallel: ";
	auto start2 = high_resolution_clock::now();
	MergeSortParallel(arr4,0,n-1);
	auto end2 = high_resolution_clock::now();
	
	display(arr4, n);
	cout<<endl<<"Time Required: "
		<<duration_cast<microseconds>(end2-start2).count()
		<<" microseconds";
		
	return 0;
}
