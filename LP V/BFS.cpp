#include<iostream>
#include<omp.h>
#include<chrono>
#include<vector>
#include<queue>
#include<map>
using namespace std;
using namespace std::chrono;

void BFS_Serial(map<int, vector<int>>m, int start, int n)
{
	vector<int> visited(n+1, false);
	queue<int> q;
	
	q.push(start);
	visited[start] = true;
	
	while(!q.empty())
	{
		int node = q.front();
		q.pop();
		
		cout<<node<<" ";
		
		for(auto nbr: m[node])
		{
			if(!visited[nbr])
			{
				q.push(nbr);
				visited[nbr] = true;
			}
		}
	}
}

void BFS_Parallel(map<int, vector<int>> m, int start, int n)
{
	vector<int> visited(n+1, false);
	queue<int> q;
	
	q.push(start);
	visited[start] = true;
	
	while(!q.empty())
	{
		int node = q.front();
		q.pop();
		
		cout<<node<<" ";
		
		#pragma omp parallel for
		
		for(int i=0; i<m[node].size(); i++)
		{
			int nbr = m[node][i];
			
			if(!visited[nbr])
			{
				#pragma omp critical
				{
					if(!visited[nbr])
					{
						q.push(nbr);
						visited[nbr] = true;
					}
				}
			}
		}
	}
}

int main()
{
	int n, e, start;
	
	cout<<"Enter no of nodes: ";
	cin>>n;
	
	map<int, vector<int>> m;
	
	cout<<"Enter no of edeges: ";
	cin>>e;
	
	cout<<"Enter src and dest: ";
	for(int i=0; i<e; i++)
	{
		int u,v;
		cin>>u>>v;
		
		m[u].push_back(v);
		m[v].push_back(u);
	}
	
	cout<<"Enter start node: ";
	cin>>start;
	
	double t1, t2;
	cout<<"Serial BFS: ";
	t1 = omp_get_wtime();
	BFS_Serial(m, start, n);
	t2 = omp_get_wtime();
	
	cout<<"Time: "<<(t2-t1)<<" seconds ";
	
	cout<<"Parallel BFS: ";
	t1 = omp_get_wtime();
	BFS_Parallel(m, start, n);
	t2 = omp_get_wtime();
	
	cout<<"Time: "<<(t2-t1)<<" seconds ";
	
	return 0;
	
}
