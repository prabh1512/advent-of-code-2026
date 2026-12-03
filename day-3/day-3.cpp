#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    freopen("input.txt", "r", stdin);
    vector<string> v;
    string s;
    while (cin >> s){
        v.pb(s);
    }
    int n = v.size(), m = v[0].size();
    int ans = 0;
    vector<pair<int, int>> u;
    for (int i = 0; i < n; i ++){
        for (int j = 0; j < m; j ++){
            if (v[i][j] == '#') u.emplace_back(i,j);
        }
    }
    int z = u.size();
    cout << "z " << z << '\n';
    for (int i = 0; i < z; i ++){
        for (int j = 0; j < z; j ++){
            if (j == i) continue;
            pair<int, int> p1 = u[i], p2 = u[j];
            int d1 = p2.first-p1.first, d2 = p2.second-p1.second;
            // + + -> - +
            // - + -> - -
            // - - -> + -
            // + - -> + +
            // square-1:
            vector<pair<int, int>> ss = {{1,1}, {-1,1}, {-1,-1}, {1,-1}};
            if ((d1 < 0 || d2 < 0) || (d1 == 0 && d2 > 0)) continue;
            pair<int, int> p3 = {p2.first -d2, p2.second + d1};
            pair<int, int> p4 = {p3.first - d1, p3.second - d2};
            if (p3.first < 0 || p3.first >= n || p3.second < 0 || p3.second >= m) continue;
            if (p4.first < 0 || p4.first >= n || p4.second < 0 || p4.second >= m) continue;
            if (v[p3.first][p3.second] != '#' || v[p4.first][p4.second] != '#') continue;
            ++ans;
        }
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