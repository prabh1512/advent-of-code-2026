#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    string s = "cdnbhrvq";

    auto fun = [&](int x, auto &&fun) -> int {
        if (x >= 0 && x < (int)(s.size())) return x;
        int left = 0, right = 100000000+5;
        int ii = -1;
        while (right >= left){
            int mid = left + (right-left)/2;
            if (mid*(mid+1)/2 <= x - (int)s.size()){
                ii = mid;
                left = mid+1;
            }
            else{
                right=mid-1;
            }
        }
        // assert((x >= s.size() + ii*(ii+1)/2) );
        int d1 = (int)(s.size()) + (ii+1)*(ii+2)/2 - x;
        int xy = ii+d1-1;
        return fun(xy, fun);
    };

    int st = 1290+100000000000000;
    st--;
    int len = 16;
    string res = "";
    for (int i = 0; i < len; i ++){
        res += s[fun(st+i, fun)];
        // cout << s[fun(st+i,fun)] << '\n';
    }
    
    cout << res << '\n';
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t = 1;
    // cin >> t;
    while (t--){
        solve();
    }
    return 0;
}