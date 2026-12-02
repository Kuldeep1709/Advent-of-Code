#include <bits/stdc++.h>
using namespace std;

const string base = "roygbv";
const int len = 6;

int main(){
    string s; cin>>s;
    map<char,int> mp;
    for(int i=0;i<base.size();i++) mp[base[i]] = i;

    int curr = 0, ans = 0;
    for(char c: s){
        int idx = mp[c];
        if(curr < idx) ans += idx - curr;
        else ans += len - (curr - idx);
        curr = idx;
    }
    cout << ans << "\n";
}
