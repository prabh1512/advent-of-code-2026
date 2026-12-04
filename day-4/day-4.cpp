#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    freopen("input.txt", "r", stdin);
    string s;
    int ans = 0;
    string tmp;
    while (cin >> tmp) s += tmp;
    int cnt = 1;
    while (cnt--){
        int n = s.size();
        for (int len = 1; len <= n; len ++){
            bool sme = true;
            for (int i = 0; i < len; i ++){
                char sm = '?';
                for (int j = i; j < n; j += len){
                    if (sm == '?' && s[j] != '?') sm = s[j];
                    else if (sm != '?' && s[j] != '?' && s[j] != sm) sme=false;
                }
            }
            if (sme){
                ans += len;
                goto next;
            }
        }
        next:
    }
    cout << ans << '\n';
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