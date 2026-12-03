#include <bits/stdc++.h>
using namespace std;

const int lines = 141;
vector<string> grid;

void solve(){
    int ans = 0;
    for(int i=0;i<lines;i++){
        for(int j=0;j<lines;j++){
            if(grid[i][j] == '.') continue;
            int len = 1;
            while((i+len < lines && j+len < lines)){
                if(grid[i+len][j] == '#' && 
                    grid[i][j+len] == '#' && 
                    grid[i+len][j+len] == '#') ans++;

                len++;
            }
        }
    }

    cout << ans << "\n";
}

int main(){
    grid.resize(lines);
    for(string &row: grid) cin>>row;
    solve();
    return 0;
}
