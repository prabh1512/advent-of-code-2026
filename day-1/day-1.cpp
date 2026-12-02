#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)
#ifndef ONLINE_JUDGE
    #include "debug.h"
#else
    #define dbg(...) 0
#endif

void solve(){
    freopen("input.txt", "r", stdin);
    vector<int> v;
    int x;
    while (cin >> x){
        v.pb(x);
    }
    sort(all(v));
    int n = v.size();
    int m1 = -1, m2 = -1, m3 = -1;
    int num1 = -1, num2 = -1, num3 = -1;
    auto fun = [&](int cnt, int num) -> void {
        if (m3 >= cnt) return;
        if (m2 >= cnt){
            m3 = cnt; num3 = num; return;
        }
        if (m1 >= cnt){
            m3 = m2; m2 = cnt; num3 = num2; num2 = num; return;
        }
        m3 = m2; m2 = m1; m1 = cnt; num3 = num2; num2 = num1; num1 = num; return;
    };
    int cnt = 0;
    for (int i = 0; i < n+1; i++){
        if (i == n){
            fun(cnt, v[i-1]); break;
        }
        if (i > 0 && v[i] == v[i-1]) ++cnt;
        else{
            if (i > 0) fun(cnt, v[i-1]);
            cnt = 1;
        }
    }

    cout << num1*num2*num3 << '\n';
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