#include<iostream>
#include<omp.h>
#include<vector>
#include<chrono>
using namespace std;
using namespace std::chrono;

void sum(vector<int> arr)
{
	long long sum =0;
	int n= arr.size();
	
	for(int i=0; i<n; i++)
	{
		sum+=arr[i];
	}
	
	cout<<endl<<"Sum: "<<sum;
}

void sum_parallel(vector<int> arr)
{
	long long sum=0;
	int n = arr.size();
	
	#pragma omp parallel for reduction(+:sum)
	for(int i=0; i<n; i++)
	{
		sum+=arr[i];
	}
	
	cout<<endl<<"Sum: "<<sum;
}
void avg(vector<int> arr)
{
	long long avg;
	int sum = 0;
	int n = arr.size();
	
	for(int i=0; i<n; i++)
	{
		sum+=arr[i];
	}
	
	cout<<endl<<"Avg: "<<(double)sum/n;
}

void avg_parallel(vector<int> arr)
{
	long long avg;
	long sum=0;
	int n = arr.size();
	
	#pragma omp parallel for reduction(+:sum)
	for(int i=0; i<n; i++)
	{
		sum+=arr[i];
	}
	
	cout<<endl<<"Avg: "<<(double)sum/n;
}

void min(vector<int> arr)
{
	int min = arr[0];
	int n = arr.size();
	for(int i=0; i<n; i++)
	{
		if(arr[i]<min)
		{
			min=arr[i];
		}
	}
	
	cout<<endl<<"Min: "<<min;
}

void min_parallel(vector<int> arr)
{
	int min = arr[0];
	int n = arr.size();
	
	#pragma omp parallel for reduction(min:min)
	for(int i=0; i<n; i++)
	{
		if(arr[i]<min)
		{
			min=arr[i];
		}
	}
	
	cout<<endl<<"Min: "<<min;
}

void max(vector<int> arr)
{
	int max=arr[0];
	int n = arr.size();
	for(int i=0; i<n; i++)
	{
		if(arr[i]>max)
		{
			max=arr[i];
		}
	}
	
	cout<<endl<<"Max: "<<max;
}

void max_parallel(vector<int> arr)
{
	int max=arr[0];
	int n = arr.size();
	#pragma omp parallel for reduction(max:max)
	for(int i=0; i<n; i++)
	{
		if(arr[i]>max)
		{
			max=arr[i];
		}
	}
	
	cout<<endl<<"Max: "<<max;
}


int main()
{
	int n =1000;
	vector<int> arr(n);
	
	for(int i=0; i<n; i++)
	{
		arr[i]=i;
	}

//	int n;
//	cout<<"Enter no of elements: ";
//	cin>>n;
//	vector<int> arr(n);
//	cout<<endl<<"Enter elements: ";
//	for(int i=0; i<n; i++)
//	{
//		cin>>arr[i];
//	}
	
	cout<<"Serial Execution "<<endl;
	auto start_serial = high_resolution_clock::now();
	sum(arr);
	min(arr);
	max(arr);
	avg(arr);
	auto end_serial = high_resolution_clock::now();
	
	cout<<endl<<"Time Required: "
		<<duration_cast<microseconds>(end_serial-start_serial).count()
		<<" microseconds "<<endl;
				
	cout<<endl;
	
	cout<<"Parallel Execution ";
	auto start_par = high_resolution_clock::now();
	sum_parallel(arr);
	min_parallel(arr);
	max_parallel(arr);
	avg_parallel(arr);
	auto end_par = high_resolution_clock::now();
	
	cout<<endl<<"Time required: "
		<<duration_cast<microseconds>(end_par-start_par).count()
		<<" microseconds"<<endl<<endl;
		
	return 0;
}
