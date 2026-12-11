#include <bits/stdc++.h>
using namespace std;

set<long long> ans;
vector<string> ops;
set<pair<int,long long>> dp;

// After idx op we get val as output

void solve(int index, long long val){
    if(index < 0){
        ans.insert(val);
        return;
    }
    if(dp.count({index, val})) return;
    string s = ops[index];

    int eq = s.find("=");
    if(s[eq+2] == 'a'){
        long long num = stoll(s.substr(eq+7));
        int idx = s.find("if");
        if(idx != std::string::npos){
            long long cmp = stoll(s.substr(idx+9));
            long long nxt = val - num;
            if(s[idx+7] == '<'){
                if(nxt < cmp) solve(index-1, nxt);
                if(val >= cmp) solve(index-1, val);
            }
            else{
                if(nxt > cmp) solve(index-1, nxt);
                if(val <= cmp) solve(index-1, val);
            }
        }
        else solve(index-1, val - num);
    }
    else{
        string tmp;
        int idx = s.find("if");
        int spc = s.substr(eq+2).find(' ');
        long long num = stoll(s.substr(eq+2, spc));        
        
        if(idx != std::string::npos){
            long long cmp = stoll(s.substr(idx+9));
            long long nxt = num - val;
            if(s[idx+7] == '<'){
                if(nxt < cmp) solve(index-1, nxt);
                if(val >= cmp) solve(index-1, val);
            }
            else{
                if(nxt > cmp) solve(index-1, nxt);
                if(val <= cmp) solve(index-1, val);
            }
        }
        else solve(index-1, num - val);
    }
    dp.insert({index, val});
}

int main(){
    string op;
    while(getline(cin, op)) ops.push_back(op);

    solve(ops.size()-1, 2026);
    cout << ans.size() << "\n";

    return 0;
}
