#include <bits/stdc++.h>
using namespace std;

using pii = pair<int,int>;

const int lines = 1560;
const int target = 2026;
map<int, vector<int>> adj;

int dist(int src){
    queue<int> q;
    q.push(src); 
    q.push(-1); // partition
    int ans = 0;
    set<int> vis;
    while(!q.empty()){
        ans++;
        while(!q.empty() && q.front() != -1){
            int curr = q.front(); q.pop();
            for(int nxt: adj[curr]){
                if(vis.count(nxt)) continue;
                if(nxt == target) return ans;
                q.push(nxt);
                vis.insert(nxt);
            }
        }
        q.pop(); // -1;
        if(q.empty()) break;
        q.push(-1);
    }
    return -1;
}

const int sx1 = 47, sy1 = 30;
const int sx2 = 29, sy2 = 59;
const int sx3 = 56, sy3 = 35;
const int sx4 = 49, sy4 = 58;

void solve(){
    int dist1 = dist(1), dist2 = dist(2);
    int dist3 = dist(3), dist4 = dist(1074);

    set<pii> s1;
    for(int x=0; x <= dist1; x++){
        int y = dist1 - x;
        s1.insert({sx1+x, sy1+y});
        s1.insert({sx1-x, sy1+y});
        s1.insert({sx1+x, sy1-y});
        s1.insert({sx1-x, sy1-y});
    }
    set<pii> s2;
    for(int x=0; x <= dist2; x++){
        int y = dist2 - x;
        s2.insert({sx2+x, sy2+y});
        s2.insert({sx2-x, sy2+y});
        s2.insert({sx2+x, sy2-y});
        s2.insert({sx2-x, sy2-y});
    }
    set<pii> s3;
    for(int x=0; x <= dist3; x++){
        int y = dist3 - x;
        s3.insert({sx3+x, sy3+y});
        s3.insert({sx3-x, sy3+y});
        s3.insert({sx3+x, sy3-y});
        s3.insert({sx3-x, sy3-y});
    }

    set<pii> s4;
    for(int x=0; x <= dist4; x++){
        int y = dist4 - x;
        s4.insert({sx4+x, sy4+y});
        s4.insert({sx4-x, sy4+y});
        s4.insert({sx4+x, sy4-y});
        s4.insert({sx4-x, sy4-y});
    }
    for(auto &[x,y]: s1){
        if(s2.count({x,y}) && s3.count({x,y}) && s4.count({x,y})){
            cout << x << "," << y << "\n";
        }
    }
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

/* Algorithm-----------------------------
1. using 3 given fixed vertices we can find the ranges of x,y of target via mod equations
that is |x - a| + |y - b| = d  then  0 <= x <= d and 0 <= x <= d

2. Found point with ID 1074 having (49,58) unique coords
3. use these 4 points to estimate range of point with ID 2026
--------------------------------------*/
