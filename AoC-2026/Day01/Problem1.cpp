#include <bits/stdc++.h>
using namespace std;

const int lines = 2017; // change it according to no of lines in your input
// or better use while(cin>> number) ;

int main(){
    map<int,int> mp;
    for(int i=0;i<lines;i++){
        string s; cin>>s;
        int x = stoi(s);
        mp[x]++;
    }
    vector<pair<int,int>> arr;
    for(auto &[val, f]: mp) arr.push_back({f, val});

    sort(arr.rbegin(), arr.rend());
    
    assert (arr.size() >= 3);

    int x = arr[0].second;
    int y = arr[1].second;
    int z = arr[2].second;

    cout << x*y*z << "\n";

    return 0;
}
