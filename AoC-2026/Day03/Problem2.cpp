#include <bits/stdc++.h>
using namespace std;

const int lines = 141;
vector<string> grid;

bool in(int x, int y){
    return x>=0 && y >= 0 && x < lines && y < lines;
}

int count_sqr(int x, int y, int len){
    if(grid[x][y] != '#') return 0;

    int dx = x + len, dy = y; // down cordinatess
    int rx = x, ry = y + len; // right cordinates
    int rdx = x+ len, rdy = y+len; // right-down coordinates

    int cnt = 0;
    while(in(dx, dy) && in(rx, ry) && in(rdx, rdy)){
        if(grid[dx][dy] == '#' && grid[rx][ry] == '#' && grid[rdx][rdy] == '#') cnt++;
        rx++; dy--; rdx++; rdy--; // clockwise
    }

    return cnt;
}

void solve(){
    int ans = 0;
    for(int i=0;i<lines;i++){
        for(int j=0;j<lines;j++){
            if(grid[i][j] == '.') continue;
            int len = 1;
            while((i+len < lines && j+len < lines)){
                ans += count_sqr(i,j, len);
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
