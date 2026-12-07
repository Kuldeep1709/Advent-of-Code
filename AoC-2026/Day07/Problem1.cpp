#include <bits/stdc++.h>
using namespace std;

const int inf = 1e9;
const string target = "SHOVEL";
map<string,pair<int,int>> coords;
map<string,vector<string>> connection; // key -> op, dx, dy
// op = 1 is shift else its mid point

pair<int,int> solve(string key){
    if(coords.count(key)) return coords[key];
    if(!connection.count(key)) return {inf , inf};
    vector<string> arr = connection[key];

    pair<int,int> ans;
    if(arr[0] == "1"){
        string target = arr[1], dx = arr[2], dy = arr[3];
        pair<int,int> nxt = solve(target);

        if(nxt.first == inf) return {inf, inf};

        int da = stoi(dx);
        int db = stoi(dy);

        ans.first = {nxt.first + da};
        ans.second = {nxt.second + db};
    }
    else{
        pair<int,int> one = solve(arr[1]);
        pair<int,int> two = solve(arr[2]);

        if(one.first == inf || two.first == inf) return {inf, inf};

        ans.first = (one.first+two.first)/2;
        ans.second = (one.second+two.second)/2;
    }
    return coords[key] = ans;
}

int main(){
    // input
    string s;
    while(getline(cin, s)){
        string key; int i = 0;
        while(s[i] != ' ') key.push_back(s[i++]);

        int idx = s.find("at");

        // exact coordinate given
        if(idx != std::string::npos){
            int comma = s.find(',');
            string sx = s.substr(idx+3, comma - idx - 3);
            string sy = s.substr(comma+1, s.size() - comma);
            coords[key] = {stoi(sx), stoi(sy)};

            continue;
        }

        idx = s.find("from");
        // shift coordinate given
        if(idx != std::string::npos){
            string target = s.substr(idx+5);

            int isidx = s.find("is");
            int comma = s.find(",");
            string dx = s.substr(isidx+3, comma - isidx -3);
            string dy = s.substr(comma+1, idx-comma - 2);

            connection[key] = {"1", target, dx, dy};
            continue;
        }

        // end point coordinates given
        idx = s.find("between");
        int mid = s.find("and");
        string left = s.substr(idx+8, mid - idx - 9);
        string right = s.substr(mid+4);

        connection[key] = {"2", left, right};
    }

    pair<int,int> ans = solve(target);
    if(ans.first == inf) cout << "can't solve with just DFS from target on this input\n";
    else cout << ans.first << "," << ans.second << "\n";
    
    return 0;
}
