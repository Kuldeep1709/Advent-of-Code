#include <bits/stdc++.h>
using namespace std;

int getans(const string &s){
    int n = s.size();
    for(int len=1;len<=n;len++){
        bool can = true;
        string base = s.substr(0, len);
        for(int i=len;i<n;i++){
            if(s[i] == '?') continue;
            if(base[i%len] == '?'){
                base[i%len] = s[i];
                continue;
            }
            if(s[i] != base[i%len]){
                can = false;
                break;
            }
        }
        if(can) return len;
    }
    return n;
}

int main(){
    // Input
    string s, input;
    while(cin>>s) input += s;
    int ans = getans(input);
    cout << ans << "\n";
    return 0;
}
