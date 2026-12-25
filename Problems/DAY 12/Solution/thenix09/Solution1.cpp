//approach: topological sorting using Kahn's algorithm
//and dynamic programming to count paths in a DAG
//time complexity: O(n+m)
//space complexity: O(n+m)
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9+7;

int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>> adj(n+1);
    vector<int> indegree(n+1,0);
    vector<int> dp(n+1,0);
    for (int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        indegree[v]++;
    }
    queue<int> q;
    for (int i=1;i<=n;i++){
        if(indegree[i]==0){
            q.push(i);
        }
    }
    dp[1]=1;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v:adj[u]){
            dp[v]=(dp[v]+dp[u])%MOD;
            indegree[v]--;
            if(indegree[v]==0){
                q.push(v);
            }
        }
    }
    cout<<dp[n]<<endl;
}