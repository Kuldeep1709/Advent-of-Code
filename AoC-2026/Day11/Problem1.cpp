#include <bits/stdc++.h>
using namespace std;

int main(){
    long long acc = 2026;
    string s;
    while(getline(cin, s)){
        int eq = s.find("=");

        if(s[eq+2] == 'a'){
            char op = s[eq+6];
            long long num = stoll(s.substr(eq+7));
            int idx = s.find("if");
            if(idx != std::string::npos){
                long long cmp = stoll(s.substr(idx+9));
                if(s[idx+7] == '<'){
                    if(acc < cmp){
                        if(op == '+') acc += num;
                        else acc -= num;
                    }
                }
                else{
                    if(acc > cmp){
                        if(op == '+') acc += num;
                        else acc -= num;
                    }
                }
            }
            else{
                if(op == '+') acc += num;
                else acc -= num;
            }
        }
        else{
            string tmp;
            int spc = s.substr(eq+2).find(' ');
            long long num = stoll(s.substr(eq+2, spc));
            char op = s[spc+1];

            int idx = s.find("if");
            
            if(idx != std::string::npos){
                long long cmp = stoll(s.substr(idx+9));
                if(s[idx+7] == '<'){
                    if(acc < cmp){
                        if(op == '+') acc = num + acc;
                        else acc = num - acc;
                    }
                }
                else{
                    if(acc > cmp){
                        if(op == '+') acc = num + acc;
                        else acc = num - acc;
                    }
                }
            }
            else{
                if(op == '+') acc = num + acc;
                else acc = num - acc;
            }
        }
    }

    cout << acc << "\n";

    return 0;
}
