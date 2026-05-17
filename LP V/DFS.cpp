#include<iostream>
#include<omp.h>
#include<vector>
#include<map>
using namespace std;

void DFS(map<int, vector<int>>m , int node, vector<bool> &visited)
{
	cout<<node<<" ";
	visited[node] = true;
	
	for(int i=0; i<m[node].size(); i++)
	{
		int nbr = m[node][i];
		if(!visited[nbr])
		{
			DFS(m,nbr,visited);
		}
	}
}

void DFSP(map<int, vector<int>>m , int node, vector<bool> &visited)
{
	#pragma omp critical
	{
		if(visited[node]){
			return;
		}
		
		visited[node] = true;
		cout<<node<<" ";
	}
	
	#pragma omp parallel for
	for(int i=0; i<m[node].size(); i++)
	{
		int nbr = m[node][i];
		
		if(!visited[nbr])
		{
			DFSP(m,nbr,visited);
		}
	}
}

int main()
{
	int n, e, start;
	
	cout<<"Enter no of node: ";
	cin>>n;
	
	map<int, vector<int>> m;
	
	cout<<"Enter no of edged: ";
	cin>>e;
	
	cout<<"Enter src and dest: ";
	for(int i=0; i<e; i++)
	{
		int u,v;
		cin>>u>>v;
		
		m[u].push_back(v);
		m[v].push_back(u);
	}
	
	vector<bool> visited1(n+1, false);
	vector<bool> visited2(n+1, false);
	double t1, t2;
	cout<<"Serial DFS: ";
	t1 = omp_get_wtime();
	DFS(m,start,visited1);
	t2= omp_get_wtime();
	cout<<"Time: "<<(t2-t1)<<" sec "<<endl;
	
	cout<<"Parallel DFS: ";
	t1 = omp_get_wtime();
	DFSP(m,start,visited2);
	t2= omp_get_wtime();
	cout<<"Time: "<<(t2-t1)<<" sec "<<endl;
	
	return 0;
	
	
}
