#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    freopen("input.txt", "r", stdin);
    string s; cin >> s;
    int n = s.size();
    int cnt=0;
    auto fun = [&](char c) -> int {
        if (c == 'r') return 0;
        if (c == 'o') return 1;
        if (c == 'y') return 2;
        if (c == 'g') return 3;
        if (c == 'b') return 4;
        if (c == 'v') return 5;
        return -1;
    };
    int ans = 0;
    vector<int> freq(6, 0LL);
    for (int i = 0; i < n; i++) freq[fun(s[i])]++;
    int curr = 0;
    for (int i = 0; i < n; i ++){
        int md = -1, best = -1;
        for (int j = 0; j < 6; j ++){
            int dist = (j-curr == 0 ? 6 : (j-curr+6)%6);
            if (freq[j] > 0 && dist > md){
                md = dist; best = j;
            }
        }
        ans += md; freq[best]--;
        curr = best;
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