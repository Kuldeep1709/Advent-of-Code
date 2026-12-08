#include <bits/stdc++.h>
using namespace std;

const string seed = "kjfvqbtp";
const long long startIndex = 1506 + 1e14;
const long long ans_length = 16;

string getPassword(int start, int length){
    long long len = 1, idx = 0;
    string curr = seed;
    while(curr.size() < start + length){
        string nxt = curr.substr(idx, len);
        idx++; len++;
        reverse(nxt.begin(), nxt.end());
        curr += nxt;
    }
    return curr.substr(start-1, length);
}

void solve(){
    long long base = seed.size(), extra = 0;
    long long len = 0, idx = 0;
    while(base + extra < startIndex){
        extra = ((len*(len+1))>>1);
        len++; idx++;
    }
    extra = ((len-2)*(len-1)>>1);
    long long req_length = startIndex - extra - base;
    string prev = getPassword(idx-1, len-1);
    string curr = getPassword(idx, len);
    reverse(prev.begin(), prev.end());
    reverse(curr.begin(), curr.end());

    string str = prev + curr;
    cout << str.substr(req_length-1, ans_length) << "\n";
}

int main(){
    solve();
    return 0;
}
