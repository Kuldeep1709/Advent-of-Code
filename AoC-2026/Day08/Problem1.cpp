#include <bits/stdc++.h>
using namespace std;

const string seed = "kjfvqbtp";
const int startIndex = 1506;
const int length = 16;

int main(){
    int len = 1, idx = 0;
    string curr = seed;
    while(curr.size() < startIndex + length){
        string nxt = curr.substr(idx, len);
        idx++; len++;
        reverse(nxt.begin(), nxt.end());
        curr += nxt;
    }

    cout << curr.substr(startIndex-1, length);
    return 0;
}
