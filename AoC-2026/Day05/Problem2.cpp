#include <bits/stdc++.h>
using namespace std;

string base8(string num){
    if(num == "") return "0";
    int n = stoi(num);
    if(n == 0) return "0";
    string ans;
    while(n){
        ans.push_back(char('0' + n%8));
        n /= 8;
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

int str2int(string str){
    if(str.empty()) return 0;
    return stoi(str);
}

set<int> final;
vector<string> ops;

void rec(string curr){
    int val = str2int(curr);
    if(final.count(val)) return;
    final.insert(str2int(curr));

    for(const string &op: ops){
        string nxt = "0";
        if(op == "bksp"){
            nxt = curr;
            if(curr.size() <= 1) nxt = "0";
            else nxt.pop_back();
        }
        else if(op == "oct"){
            nxt = base8(curr);
        }
        else if(op[0] == '*'){
            int d = str2int(op.substr(1));
            int p = str2int(curr);
            nxt = to_string(p*d);
        }
        else if(op[0] == '/'){
            int d = str2int(op.substr(1));
            int p = str2int(curr);
            nxt = to_string(p/d);
        }
        else{
            int idx = op.find('>');
            nxt = curr + op;
            if(idx != std::string::npos){
                nxt = curr;
                for(char &c: nxt){
                    if(c == op[0]){
                        c = op.back();
                    }
                }
            }
        }
        if(str2int(nxt) > 9999) nxt = curr;
        rec(nxt);
    }
}

int main(){
    ops.clear(); final.clear();
    string s; getline(cin, s);
    int idx = 0, n = s.size();
    while(idx < n){
        while(s[idx] != '[') idx++;
        string t; idx++;
        while(s[idx] != ']') t.push_back(s[idx]), idx++;
        idx++;
        ops.push_back(t);
    }

    rec("0");
    int ans = 0;
    for(int x: final) ans += x;
    cout << ans << "\n";
    
    return 0;
}
