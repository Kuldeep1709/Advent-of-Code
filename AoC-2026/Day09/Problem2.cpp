#include <bits/stdc++.h>
using namespace std;

int m,n;
vector<string> grid;

void print_grid(){
    for(auto &row: grid) cout << row << "\n";
}

void connectGrid(){
    m = grid.size(), n = grid[0].size();

    auto in = [&](int x, int y) -> bool {
        return x >= 0 && y >= 0 && x < m && y < n;
    };

    queue<pair<int,int>> valid;
    vector<vector<int>> degree(m, vector<int> (n, 0));

    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            if(grid[i][j] != '.') continue;
            int deg = 0;
            if(!in(i,j-1) || (grid[i][j-1] == '#' || grid[i][j-1] == '|' || grid[i][j-1] == '7' || grid[i][j-1] == 'J')) deg++; // left
            if(!in(i,j+1) || (grid[i][j+1] == '#' || grid[i][j+1] == '|' || grid[i][j+1] == 'L' || grid[i][j+1] == 'F')) deg++; // right
            if(!in(i-1,j) || (grid[i-1][j] == '#' || grid[i-1][j] == '-' || grid[i-1][j] == 'L' || grid[i-1][j] == 'J')) deg++; // up
            if(!in(i+1,j) || (grid[i+1][j] == '#' || grid[i+1][j] == '-' || grid[i+1][j] == '7' || grid[i+1][j] == 'F')) deg++; // down

            degree[i][j] = deg;
            if(deg >= 2) valid.push({i, j});
        }
    }

    auto addDegree = [&](int x, int y) -> void {
        if(!in(x,y)) return;
        degree[x][y]++;
        if(grid[x][y] == '.' && degree[x][y] >= 2) valid.push({x,y});
    };

    while(!valid.empty()){
        auto [i, j] = valid.front(); valid.pop();
        if(grid[i][j] != '.') continue;

        bool left = (!in(i,j-1) || (grid[i][j-1] == '#' || grid[i][j-1] == '|' || grid[i][j-1] == '7' || grid[i][j-1] == 'J'));
        bool right = (!in(i,j+1) || (grid[i][j+1] == '#' || grid[i][j+1] == '|' || grid[i][j+1] == 'L' || grid[i][j+1] == 'F'));
        bool up = (!in(i-1,j) || (grid[i-1][j] == '#' || grid[i-1][j] == '-' || grid[i-1][j] == 'L' || grid[i-1][j] == 'J'));
        bool down = (!in(i+1,j) || (grid[i+1][j] == '#' || grid[i+1][j] == '-' || grid[i+1][j] == '7' || grid[i+1][j] == 'F'));

        if(degree[i][j] == 2){
            if(left && right){
                addDegree(i, j+1);
                addDegree(i, j-1);
                grid[i][j] = '|';
            }
            else if(up && down){
                addDegree(i+1, j);
                addDegree(i-1, j);
                grid[i][j] = '-';
            }
            else if(left && up){
                addDegree(i-1, j);
                addDegree(i, j-1);
                grid[i][j] = 'F';
            }
            else if(right && up){
                addDegree(i-1, j);
                addDegree(i, j+1);
                grid[i][j] = '7';
            }
            else if(left && down){
                addDegree(i+1, j);
                addDegree(i, j-1);
                grid[i][j] = 'L';
            }
            else if(right && down){
                addDegree(i+1, j);
                addDegree(i, j+1);
                grid[i][j] = 'J';
            }
        }
        while(true){
            bool done = true;
            for(int x=0;x<m;x++){
                for(int y=0;y<n;y++){
                    if(grid[x][y] != '.') continue;

                    // |
                    if(in(x-1,y) && in(x+1,y)){
                        if(grid[x-1][y] == '|' || grid[x-1][y] == '7' || grid[x-1][y] == 'F'){
                            if(grid[x+1][y] == '|' || grid[x+1][y] == 'J' || grid[x+1][y] == 'L'){
                                grid[x][y] = '|';
                                addDegree(x,y+1);
                                addDegree(x,y-1);
                                done = false;
                            }
                        }
                    }

                    // -
                    if(in(x,y+1) && in(x,y-1)){
                        if(grid[x][y-1] == '-' || grid[x][y-1] == 'L' || grid[x][y-1] == 'F'){
                            if(grid[x][y+1] == '-' || grid[x][y+1] == '7' || grid[x][y+1] == 'J'){
                                grid[x][y] = '-';
                                addDegree(x+1,y);
                                addDegree(x-1,y);
                                done = false;
                            }
                        }
                    }

                    // 7
                    if(in(x+1,y) && in(x,y-1)){
                        if(grid[x][y-1] == '-' || grid[x][y-1] == 'L' || grid[x][y-1] == 'F'){
                            if(grid[x+1][y] == '|' || grid[x+1][y] == 'L' || grid[x+1][y] == 'J'){
                                grid[x][y] = '7';
                                addDegree(x-1,y);
                                addDegree(x,y+1);
                                done = false;
                            }
                        }
                    }

                    // F
                    if(in(x+1,y) && in(x,y+1)){
                        if(grid[x][y+1] == '-' || grid[x][y+1] == 'J' || grid[x][y+1] == '7'){
                            if(grid[x+1][y] == '|' || grid[x+1][y] == 'L' || grid[x+1][y] == 'J'){
                                grid[x][y] = 'F';
                                addDegree(x-1,y);
                                addDegree(x,y-1);
                                done = false;
                            }
                        }
                    }

                    // L
                    if(in(x-1,y) && in(x,y+1)){
                        if(grid[x][y+1] == '-' || grid[x][y+1] == 'J' || grid[x][y+1] == '7'){
                            if(grid[x-1][y] == '|' || grid[x-1][y] == '7' || grid[x-1][y] == 'F'){
                                grid[x][y] = 'L';
                                addDegree(x+1,y);
                                addDegree(x,y-1);
                                done = false;
                            }
                        }
                    }

                    // J
                    if(in(x-1,y) && in(x,y-1)){
                        if(grid[x][y-1] == '-' || grid[x][y-1] == 'L' || grid[x][y-1] == 'F'){
                            if(grid[x-1][y] == '|' || grid[x-1][y] == '7' || grid[x-1][y] == 'F'){
                                grid[x][y] = 'J';
                                addDegree(x+1,y);
                                addDegree(x,y+1);
                                done = false;
                            }
                        }
                    }
                }
            }
            if(done) break;
        }
    }
}

bool inGrid(int x, int y){
    return x >= 0 && y >= 0 && x < m && y < n;
}

bool closeGrid(int row, int col, int prow, int pcol, int left){
    if(row == 0 && col == 0 && left == 0) return true; // base case
    if(!inGrid(row, col)) return false;

	// cout << row << " " << col << "\n";

    if(grid[row][col] == '-'){
        if(pcol == col-1){
            if(!inGrid(row, col+1)) return false;
            if(grid[row][col+1] != '.') return closeGrid(row, col+1, row, col, left);
            else{
                grid[row][col+1] = '-';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
                grid[row][col+1] = '7';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
                grid[row][col+1] = 'J';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
            }
        }
        else{
            if(!inGrid(row, col-1)) return false;
            if(grid[row][col-1] != '.') return closeGrid(row, col-1, row, col, left);
            else{
                grid[row][col-1] = '-';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
                grid[row][col-1] = 'F';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
                grid[row][col-1] = 'L';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
            }
        }
    }
    else if(grid[row][col] == '|'){
        if(prow == row-1){
            if(!inGrid(row+1, col)) return false;
            if(grid[row+1][col] != '.') return closeGrid(row+1, col, row, col, left);
            else{
                grid[row+1][col] = '|';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
                grid[row+1][col] = 'J';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
                grid[row+1][col] = 'L';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
            }
        }
        else{
            if(!inGrid(row-1, col)) return false;
            if(grid[row-1][col] != '.') return closeGrid(row-1, col, row, col, left);
            else{
                grid[row-1][col] = '|';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
                grid[row-1][col] = '7';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
                grid[row-1][col] = 'F';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
            }
        }
    }
    else if(grid[row][col] == 'F'){
        if(pcol == col+1){
            if(!inGrid(row+1, col)) return false;
            if(grid[row+1][col] != '.') return closeGrid(row+1, col, row, col, left);
            else{
                grid[row+1][col] = '|';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
                grid[row+1][col] = 'J';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
                grid[row+1][col] = 'L';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
            }
        }
        else{
            if(!inGrid(row, col+1)) return false;
            if(grid[row][col+1] != '.') return closeGrid(row, col+1, row, col, left);
            else{
                grid[row][col+1] = '-';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
                grid[row][col+1] = 'J';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
                grid[row][col+1] = '7';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
            }
        }
    }
    else if(grid[row][col] == '7'){
        if(col == pcol+1){
            if(!inGrid(row+1, col)) return false;
            if(grid[row+1][col] != '.') return closeGrid(row+1, col, row, col, left);
            else{
                grid[row+1][col] = '|';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
                grid[row+1][col] = 'J';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
                grid[row+1][col] = 'L';
                if(closeGrid(row+1, col, row, col, left-1)) return true;
            }
        }
        else{
            if(!inGrid(row, col-1)) return false;
            if(grid[row][col-1] != '.') return closeGrid(row, col-1, row, col, left);
            else{
                grid[row][col-1] = '-';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
                grid[row][col-1] = 'F';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
                grid[row][col-1] = 'L';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
            }
        }
    }
    else if(grid[row][col] == 'L'){
        if(prow == row-1){
            if(!inGrid(row, col+1)) return false;
            if(grid[row][col+1] != '.') return closeGrid(row, col+1, row, col, left);
            else{
                grid[row][col+1] = '-';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
                grid[row][col+1] = 'J';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
                grid[row][col+1] = '7';
                if(closeGrid(row, col+1, row, col, left-1)) return true;
            }
        }
        else{
            if(!inGrid(row-1, col)) return false;
            if(grid[row-1][col] != '.') return closeGrid(row-1, col, row, col, left);
            else{
                grid[row-1][col] = '|';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
                grid[row-1][col] = 'F';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
                grid[row-1][col] = '7';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
            }
        }
    }
    else if(grid[row][col] == 'J'){
        if(prow == row-1){
            if(!inGrid(row, col-1)) return false;
            if(grid[row][col-1] != '.') return closeGrid(row, col-1, row, col, left);
            else{
                grid[row][col-1] = '-';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
                grid[row][col-1] = 'F';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
                grid[row][col-1] = 'L';
                if(closeGrid(row, col-1, row, col, left-1)) return true;
            }
        }
        else{
            if(!inGrid(row-1, col)) return false;
            if(grid[row-1][col] != '.') return closeGrid(row-1, col, row, col, left);
            else{
                grid[row-1][col] = '|';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
                grid[row-1][col] = 'F';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
                grid[row-1][col] = '7';
                if(closeGrid(row-1, col, row, col, left-1)) return true;
            }
        }
    }
    return false;
}

const map<char,long long> value = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};

void solve(){
    long long ans = 0;
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            if(grid[i][j] == '.' || grid[i][j] == '#') continue;
            ans += (1LL + (1000*j) + i)*value.at(grid[i][j]);
        }
    }
    cout << ans << "\n";
}

int main(){
    string row;
    while(getline(cin, row)) grid.push_back(row);
    connectGrid();

    int dots = 0;
    for(auto &row: grid) for(char c:row) if(c == '.') dots++;

	closeGrid(0, 1, 0, 0, dots);
    solve();
    return 0;
}

