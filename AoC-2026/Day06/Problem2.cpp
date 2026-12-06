
#include <bits/stdc++.h>
using namespace std;

using pii = pair<int,int>;

const int lines = 1560;
const int target = 2026;

const int sx1 = 47, sy1 = 30;
const int sx2 = 29, sy2 = 59;
const int sx3 = 56, sy3 = 35;

map<int, vector<int>> adj;
map<int, map<int,int>> minDist;

void dist(int src){
    queue<int> q;
    q.push(src);
    q.push(-1);

    int ans = 0;
    set<int> vis;
    vis.insert(src);
    minDist[src][src] = 0;

    while(!q.empty()){
        ans++;

        while(!q.empty() && q.front() != -1){
            int curr = q.front(); q.pop();

            for(int nxt: adj[curr]){
                if(vis.count(nxt)) continue;
                q.push(nxt);
                vis.insert(nxt);
                minDist[src][nxt] = ans;
            }
        }

        q.pop();
        if(q.empty()) break;
        q.push(-1);
    }
}

void solve(){
    for(auto &[u, edges]: adj) dist(u); // ASSP
    map<int,pii> pos;
    pos[1] = {sx1, sy1};
    pos[2] = {sx2, sy2};
    pos[3] = {sx3, sy3};

    while(!pos.count(target)){
        bool found = false;
        for(auto &[v, edges]: adj){
            if(pos.count(v)) continue;

            set<pii> candidates;

            auto [sx, sy] = pos.begin()->second;
            int d1 = minDist[pos.begin()->first][v];

            for(int x=0; x <= d1; x++){
                int y = d1 - x;
                candidates.insert({sx+x, sy+y});
                candidates.insert({sx-x, sy+y});
                candidates.insert({sx+x, sy-y});
                candidates.insert({sx-x, sy-y});
            }

            set<pii> valid;
            for(auto &[x,y]: candidates){
                bool ok = true;
                for(auto &[u, p]: pos){
                    if(abs(x-p.first) + abs(y-p.second) != minDist[u][v]){
                        ok = false;
                        break;
                    }
                }
                if(ok) valid.insert({x,y});
            }

            if(valid.size() == 1){
                pos[v] = *valid.begin();
                found = true;
                break;
            }
        }
        if(!found){
            cout << "Could not determine any more vertices uniquely\n";
            return;
        }
    }

    cout << pos[target].first << "," << pos[target].second << "\n";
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

/*
Algorithm-----------------------------

1. Build the graph using the given wire connections.

2. Precompute All-Pairs Shortest Paths (ASSP) using BFS
   from every vertex. Store the distances in minDist[u][v].

3. Initially, we know the coordinates of vertices 1, 2 and 3.

4. For every vertex whose coordinates are not yet known:
   - Use its distance from the first known vertex to generate
     all possible coordinates.
   - Filter these candidates using Manhattan distances from
     all other known vertices.
   - If exactly one candidate remains, its coordinates are
     uniquely determined.

5. Add the newly determined vertex and its coordinates to
   the set of known vertices.

6. Repeat steps 4-5 until the coordinates of vertex 2026
   are uniquely determined.

---------------------------------------*/
