#include <bits/stdc++.h>
using namespace std;

const int lines = 1560;
map<int, vector<int>> adj;

void solve(){
    set<int> vis;
    queue<int> q;
    for(auto &[id, vec]: adj){
        if(vec.size() == 2){
            q.push(id);
            vis.insert(id);
        }
    }

    q.push(-1); // partition

    while(!q.empty()){
        while(!q.empty() && q.front() != -1){
            int u = q.front(); q.pop();
            for(int v: adj[u]){
                if(vis.count(v)) continue;
                q.push(v); vis.insert(v);
            }
        }
        q.pop(); // -1
        if(q.size() == 1) break;
        q.push(-1);
    }

    cout << q.front() << "\n";
}

int main(){
    // input
    for(int i=0;i<lines;i++){
        string s; cin>>s;
        string t; s.push_back(',');
        int idx = s.find('-'), n = s.size();
        int u = stoi(s.substr(0, idx));

        idx++;
        while(idx <= n){
            if(s[idx] == ','){
                int v = stoi(t);
                adj[u].push_back(v);
                adj[v].push_back(u);
                t.clear();
            }
            else t.push_back(s[idx]);
            idx++;
        }
    }
    solve();
    return 0;
}
