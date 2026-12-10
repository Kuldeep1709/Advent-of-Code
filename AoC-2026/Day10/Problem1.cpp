#include <bits/stdc++.h>
using namespace std;

int m,n;
long long ans = 1;
vector<string> grid;
const int inf = 1e9;

const vector<pair<int,int>> dirs = {{1,0},{0,1},{-1,0},{0,-1}};

void solve(){
    m = grid.size(); n = grid[0].size();
    vector<vector<int>> minDist(m, vector<int> (n, inf));
    queue<vector<int>> q;

    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            if(grid[i][j] == 'S'){
                minDist[i][j] = 0;
                q.push({i, j, 0});
            }
        }
    }

    auto in = [&](int x, int y) -> bool {
        return x >= 0 && y >= 0 && x < m && y < n;
    };

    while(!q.empty()){
        vector<int> curr = q.front(); q.pop();
        int x = curr[0], y = curr[1], t = curr[2];
        if(minDist[x][y] < t) continue;

        for(const auto&[dx, dy]: dirs){
            int nx = x+dx, ny = y+dy;
            if(!in(nx, ny) || grid[nx][ny] == '#') continue;
            if(minDist[nx][ny] > 1 + t){
                minDist[nx][ny] = 1 + t;
                q.push({nx, ny, 1+t});
            }
        }
    }

    long long sub = 0;
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            if(grid[i][j] == '@'){
                sub += minDist[i][j];
            }
        }
    }
    ans *= sub;
}

int main(){
    string s;
    while(getline(cin, s)){
        if(s.empty()){
            solve();
            grid.clear();
        }
        else grid.push_back(s);
    }
    solve();
    cout << ans << "\n";

    return 0;
}
