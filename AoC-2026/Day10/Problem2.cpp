#include <bits/stdc++.h>
using namespace std;

int m,n;
long long ans = 1;
vector<string> grid;

const int inf = 1e9;
const vector<pair<int,int>> dirs = {{1,0},{0,1},{-1,0},{0,-1}};

void solve(){
    m = grid.size(); n = grid[0].size();
    vector<pair<int,int>> curr;
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            if(grid[i][j] == '@'){
                curr.push_back({i,j});
            }
        }
    }

    map<vector<pair<int,int>>, long long> dp;
    queue<pair<vector<pair<int,int>>, long long>> q;
    q.push({curr, 0});
    dp[curr] = 0;

    auto in = [&](int x, int y) -> bool {
        return x >= 0 && y >= 0 && x < m && y < n;
    };

    long long sub = inf;
    while(!q.empty()){
        auto [pos, steps] = q.front(); q.pop();
        if(dp.count(pos) && dp.at(pos) < steps) continue;

        bool done = true;
        for(auto &[x, y]: pos){
            if(grid[x][y] != 'S'){
                done = false;
                break;
            }
        }

        if(done){
            sub = steps;
            break;
        }

        for(const auto &[dx, dy]: dirs){
            bool can = false;
            vector<pair<int,int>> newPos;

            for(const auto&[x, y]: pos){
                int nx = x+dx, ny = y+dy;
                if(!in(nx, ny) || grid[nx][ny] == '#') newPos.push_back({x,y});
                else{
                    newPos.push_back({nx, ny});
                    can = true;
                }
            }

            if(!can) continue;
            if(!dp.count(newPos) || dp[newPos] > 1 + steps){
                dp[newPos] = 1 + steps;
                q.push({newPos, 1 + steps});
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
