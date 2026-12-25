/*
approach:
is problem mein modified Dijkstra algorithm use kiya hai
agar shorter path milta hai toh distance, ways, minimum
flights aur maximum flights update kar dete hai
agar same cost ka path milta hai toh ways add karte hai
aur minimum aur maximum flights accordingly update karte hai
finally destination node ki chaaro values print kar dete hai
time complexity:O((n + m)*log(n))
space complexity: O(n + m)
*/

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int MOD = 1e9 + 7;
const ll INF = 1e18;

int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<pair<int,int>>> adj(n+1);
    for (int i=0;i<m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back({v,w});
    }
    vector<ll> dist(n+1,INF);
    vector<int> ways(n+1,0);
    vector<int> mini(n+1,INT_MAX);
    vector<int> maxi(n+1,0);
    priority_queue<pair<ll, int>,
                   vector<pair<ll,int>>,
                   greater<pair<ll,int>>> pq;

    dist[1]=0;
    ways[1]=1;
    mini[1]=0;
    maxi[1]=0;
    pq.push({0,1});
    while(!pq.empty()){
        ll d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if(d != dist[u]){
            continue;
        }
        for(auto it:adj[u]){
            int v = it.first;
            int w = it.second;
            ll newDist = d+w;
            if (newDist<dist[v]){
                dist[v] = newDist;
                ways[v] = ways[u];
                mini[v] = mini[u]+1;
                maxi[v] = maxi[u]+1;

                pq.push({dist[v],v});
            }
            else if(newDist == dist[v]){
                ways[v] =(ways[v] + ways[u])%MOD;
                mini[v] =min(mini[v], mini[u]+1);
                maxi[v] =max(maxi[v], maxi[u]+1);
            }
        }
    }
    cout<<dist[n]<<" "<<ways[n]<<" "<<mini[n]<<" "<<maxi[n]<<endl;
}