#include<iostream>
#include<omp.h>
using namespace std;

//BubbleSortSerial
void BubbleSortSerial(int arr[], int n)
{
	for(int i=0; i<n-1; i++)
	{
		for(int j=0; j<n-1-i; j++)
		{
			if(arr[j] > arr[j+1])
			{
				int temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
}

//Bubble Sort Parallel
void BubbleSortParallel(int arr[], int n)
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

//merge function
void merge(int arr[], int low, int mid, int high)
{
	int i=low;
	int j=mid+1;
	int k=0;
	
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
	
	for(int i=low, k=0; i<=high; i++, k++)
	{
		arr[i] = temp[k];
	}
}

//Merge Sort Serial
void MergeSortSerial(int arr[], int low, int high)
{
	if(low<high)
	{
		int mid = (low+high)/2;
		
		MergeSortSerial(arr,low,mid);
		MergeSortSerial(arr,mid+1,high);
		
		merge(arr,low,mid,high);
	}
}

//Merge Sort Parallel
void MergeSortParallel(int arr[], int low, int high)
{
	if(low<high)
	{
		int mid = (low+high)/2;
		
		#pragma omp parallel sections
		{
			#pragma omp section
			{
				MergeSortParallel(arr,mid,low);
			}
			
			#pragma omp section
			{
				MergeSortParallel(arr,mid+1,high);
			}
		}
		
		merge(arr,low,mid,high);
	}
}

//display array
void display(int arr[], int n)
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
	for(int i=0; i<n; i++)
	{
		cin>>arr1[i];
		
		arr2[i] = arr1[i];
		arr3[i] = arr1[i];
		arr4[i] = arr1[i];
	}
	
	double start, end;
	
	cout<<endl<<"Serial Bubble: ";
	start = omp_get_wtime();
	BubbleSortSerial(arr1,n);
	end = omp_get_wtime();
	display(arr1,n);
	cout<<endl<<"Time: "<<end-start<<" seconds";
	
	cout<<endl<<"Parallel Bubble: ";
	start = omp_get_wtime();
	BubbleSortParallel(arr2,n);
	end = omp_get_wtime();
	display(arr2,n);
	cout<<endl<<"Time: "<<end-start<<" seconds";
	
	cout<<endl<<"Serial Merge: ";
	start = omp_get_wtime();
	MergeSortSerial(arr3,0,n-1);
	end = omp_get_wtime();
	display(arr3,n);
	cout<<endl<<"Time: "<<end-start<<" seconds";
	
	cout<<endl<<"Parallel Merge: ";
	start = omp_get_wtime();
	MergeSortParallel(arr4,0,n-1);
	end = omp_get_wtime();
	display(arr4,n);
	cout<<endl<<"Time: "<<end-start<<" seconds";
}
