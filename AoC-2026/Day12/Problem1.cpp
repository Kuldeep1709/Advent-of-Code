#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int R,C;
map<char,vector<string>> bases, grids;
map<char,vector<vector<int>>> minDist;

const int inf = 1e9;
const vector<pair<int,int>> dirs = {{1,0},{0,1},{-1,0},{0,-1}};
const map<string,int> dir2Int = {{"left", 0}, {"up", 1}, {"right", 2}, {"down", 3}};

const int ITERATIONS = 8;      // number of recursive expansions
const ll  INF = LLONG_MAX / 4; // distances at level 8 are ~1e15, so they need long long

// Gives the room name at (row, col) of the expanded name grid.
// Not needed by the hierarchical solution below (the full grid is 19^9 x 19^9 rooms),
// but handy for debugging / brute force on small iteration counts.
char findRoom(ll row, ll col, int iterations) {
    if (iterations == 0) {
        return bases['T'][row][col]; // Initial grid
    }

    ll prevRow = row / R;
    ll prevCol = col / C;

    ll insideRow = row % R;
    ll insideCol = col % C;

    char parent = findRoom(prevRow, prevCol, iterations - 1);

    return bases[parent][insideRow][insideCol];
}

// for each room we precalculate the
// shortest distance from each entrace and exit pair
// single source shortest path algorithm

int sssp(vector<string> &grid, pair<int,int> start, pair<int,int> target){
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
    pq.push({0, start.first, start.second});

    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> dist(m, vector<int> (n, inf));
    dist[start.first][start.second] = 0;

    auto in = [&](int x, int y) -> bool {
        return x >= 0 && y >= 0 && x < m && y < n;
    };

    while(!pq.empty()){
        auto curr = pq.top(); pq.pop();
        int d = curr[0], x = curr[1], y = curr[2];
        if(dist[x][y] < d) continue;

        if(make_pair(x, y) == target) return d;

        for(auto &[dx, dy]: dirs){
            int nx = x+dx, ny = y+dy;
            if(!in(nx, ny) || grid[nx][ny] == '#') continue;
            if(1 + d < dist[nx][ny]){
                dist[nx][ny] = 1+d;
                pq.push({1+d, nx, ny});
            }
        }
    }
    return inf; // default
}

void preCompute(){
    for(auto &[room, grid]: grids){
        map<string,pair<int,int>> mp;
        int m = grid.size(), n = grid[0].size();
        minDist[room].assign(4, vector<int> (4, inf));
        for(int i=0;i<4;i++) minDist[room][i][i] = 0;

        for(int j=0;j<n;j++) if(grid[0][j] == '.') mp["up"] = {0, j};
        for(int j=0;j<n;j++) if(grid[m-1][j] == '.') mp["down"] = {m-1, j};
        for(int i=0;i<m;i++) if(grid[i][0] == '.') mp["left"] = {i, 0};
        for(int i=0;i<m;i++) if(grid[i][n-1] == '.') mp["right"] = {i, n-1};

        for(auto &[enter, _]: mp){
            for(auto &[exit, _]: mp){
                int idx1 = dir2Int.at(enter), idx2 = dir2Int.at(exit);
                if(idx1 >= idx2) continue;
                minDist[room][idx1][idx2] = sssp(grid, mp[enter], mp[exit]);
                minDist[room][idx2][idx1] = minDist[room][idx1][idx2];
            }
        }
    }
}

void getInput(){
    string s;
    while(getline(cin, s)){
        if(s.empty()) continue;
        int idx = s.find(" ");
        char room = s[idx+2];

        getline(cin,s);
        vector<string> base;
        while(getline(cin,s) && (!s.empty())) base.push_back(s);
        vector<string> grid;
        while(getline(cin,s) && (!s.empty())) grid.push_back(s);

        bases[room] = base;
        grids[room] = grid;
    }

    R = grids['T'].size();
    C = grids['T'][0].size();
}


/*-----------Algorithm--------------
Tile(X, k) = room X expanded k times, then deployed in mundane mode.
  Tile(X, 0) = the mundane maze of X                         (side 19)
  Tile(X, k) = 19x19 grid of Tile(child, k-1), child from bases[X]   (side 19^(k+1))

Every tile has 4 "doors": the middle cell of each side. The door of Tile(X,k)
on side s is the side-s door of the middle sub-tile on that side
(left -> sub-tile (mid,0), up -> (0,mid), right -> (mid,N-1), down -> (N-1,mid)).

tileDist(X, k)[a][b] = shortest distance between doors a and b of Tile(X, k).
  k == 0 : minDist from preCompute()
  k  > 0 : Dijkstra on a graph of 19*19*4 nodes (sub-tile, door):
             - inside a sub-tile: door a -> door b costs tileDist(child, k-1)[a][b]
             - between neighbours: my right door -> right neighbour's left door costs 1
                                   (same for up/down)
  Memoised on (X, k): 39 rooms * 9 levels * 4 sources * Dijkstra on 1444 nodes.

Answer: the same Dijkstra on bases['T'] with Tile(child, ITERATIONS) as sub-tiles,
multi-source from the left door of every tile in column 0 (dist 0), target = the
right door of any tile in the last column.
*/

using Mat = array<array<ll,4>,4>;
map<pair<char,int>, Mat> memo;

const Mat& tileDist(char room, int level);

// Dijkstra over the 19x19 template `tpl`, each cell being Tile(cell, childLevel).
// node id = (r * N + c) * 4 + door
vector<ll> gridDijkstra(const vector<string> &tpl, int childLevel, const vector<int> &sources){
    int N = tpl.size();
    vector<ll> dist(N * N * 4, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    for(int s: sources){ dist[s] = 0; pq.push({0, s}); }

    auto relax = [&](int v, ll nd){
        if(nd < dist[v]){ dist[v] = nd; pq.push({nd, v}); }
    };

    while(!pq.empty()){
        auto [d, u] = pq.top(); pq.pop();
        if(d > dist[u]) continue;
        int cell = u / 4, door = u % 4, r = cell / N, c = cell % N;

        // move through the sub-tile to another of its doors (recursion happens here)
        const Mat &inside = tileDist(tpl[r][c], childLevel);
        for(int b = 0; b < 4; b++)
            if(b != door && inside[door][b] < INF) relax(cell * 4 + b, d + inside[door][b]);

        // step out of the door into the neighbouring sub-tile (1 step)
        if(door == 0 && c > 0)     relax((r * N + c - 1) * 4 + 2, d + 1); // left  -> its right
        if(door == 1 && r > 0)     relax(((r - 1) * N + c) * 4 + 3, d + 1); // up    -> its down
        if(door == 2 && c < N - 1) relax((r * N + c + 1) * 4 + 0, d + 1); // right -> its left
        if(door == 3 && r < N - 1) relax(((r + 1) * N + c) * 4 + 1, d + 1); // down  -> its up
    }
    return dist;
}

const Mat& tileDist(char room, int level){
    auto key = make_pair(room, level);
    auto it = memo.find(key);
    if(it != memo.end()) return it->second;

    Mat res;
    if(level == 0){
        for(int a = 0; a < 4; a++)
            for(int b = 0; b < 4; b++)
                res[a][b] = (minDist[room][a][b] >= inf) ? INF : minDist[room][a][b];
    } else {
        const vector<string> &tpl = bases[room];
        int N = tpl.size(), mid = N / 2;
        int doorCell[4] = {mid * N + 0, 0 * N + mid, mid * N + N - 1, (N - 1) * N + mid};
        for(int a = 0; a < 4; a++){
            vector<ll> dist = gridDijkstra(tpl, level - 1, {doorCell[a] * 4 + a});
            for(int b = 0; b < 4; b++) res[a][b] = dist[doorCell[b] * 4 + b];
        }
    }
    return memo[key] = res;
}

void solve(){
    const vector<string> &top = bases['T'];
    int N = top.size();

    vector<int> sources;
    for(int r = 0; r < N; r++) sources.push_back((r * N + 0) * 4 + 0);     // left door, column 0

    vector<ll> dist = gridDijkstra(top, ITERATIONS, sources);

    ll ans = INF;
    for(int r = 0; r < N; r++) ans = min(ans, dist[(r * N + N - 1) * 4 + 2]); // right door, last column

    cout << ans << "\n";
}

int main(){
    getInput();
    preCompute();
    solve();
    return 0;
}
