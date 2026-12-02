#include <bits/stdc++.h>
using namespace std;

string base = "roygbv";
const int len = 6;

int main(){
    string s; cin>>s;
    map<char,int> ind;
    for(int i=0;i<base.size();i++){
        ind[base[i]] = i;
    }

    map<char,int> mp;
    for(char c: s) mp[c]++;

    int ans = 0;
    for(auto &[c, f]: mp) ans += (6*(f-1));

    sort(base.begin(), base.end());

    int extra = 0;
    
    do {
        int curr = 0, tmp = 0;
        for(char c: base){
            if(!mp.count(c)) continue;
            int idx = ind[c];
            if(curr < idx) tmp += idx - curr;
            else tmp += len - (curr - idx);
            curr = idx;
        }
        extra = max(extra, tmp);
    } while (std::next_permutation(base.begin(), base.end()));

    cout << ans + extra << "\n";
}
