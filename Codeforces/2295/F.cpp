#include <bits/stdc++.h>
using namespace std;

void solve(){
    long long n, m, s;
    cin >> n >> m >> s;
    vector<long long> heights(n+1);
    for(int i = 1; i < n+1; i++){
        cin >> heights[i];
    }
    vector<vector<long long>> adj(n+1);
    for(long long i = 0; i < m; i++){
        long long u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // use of lambda to sort for heights
    for(int i = 1; i < n + 1; i++){
        sort(adj[i].begin(), adj[i].end(), [&](long long a, long long b){
            return heights[a] < heights[b];
        });
    }

    // BFS to obtain all the different distances
    vector<int> dist(n+1, -1);
    // vector auxiliar para evitar revisar el mismo dos veces en los springs
    // cada elemento representa el número de vecinos ya visitado
    //porque ya está sorted
    vector<long long> checks(n+1, 0);
    //distance of the first is always 0
    dist[s] = 0;
    queue<long long> q;
    q.push(s);
    while(!q.empty()){
        long long u = q.front();
        q.pop();
        // Check all of the neighbors
        for(auto& v : adj[u]){
            if(heights[v] > heights[u]){
                // ya está sorted de ahí en adelante
                break;
            }
            //regular jump para los vecinos
            if(dist[v] == -1){
                dist[v] = dist[u] + 1;
                q.push(v);
            }
            // jump elástico
            // k sería el elemento de al lado al vecino
            while(checks[v] < adj[v].size() && heights[adj[v][checks[v]]] <= 2*heights[u] - heights[v]){
                long long k = adj[v][checks[v]];
                if(dist[k] == -1){
                    dist[k] = dist[u] + 1;
                    q.push(k);
                }
                checks[v]++;
            }

        }
    }

    // show the answer
    for(int i = 1; i < n+1; i++){
        cout << dist[i] << " ";
    }
    cout << endl;


}

int main(){
    int t;
    cin >> t;
    while(t--){
        solve();
    }

}