#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    vector<int> dig = {0};
    auto val = [&]() -> int {
        int z = 0;
        for (auto &x : dig){
            z = z*10;
            z += x;
        }
        return z;
    };

    auto dt = [&](int vv) -> vector<int> {
        int uu = vv;
        vector<int> res;
        while (uu > 0){
            res.pb(uu%10);
            uu /= 10;
        }
        reverse(all(res));
        return res;
    };

    auto fun = [&](int num){
        if (num == 0) for (auto &x : dig) if (x == 1) x = 9;
        if (num == 1){
            int x = val();
            x *= 6;
            dig = dt(x);
            if (dig.empty()) dig.pb(0);
        }
        if (num == 2){
            dig.pb(6);
        }
        if (num == 3){
            int x = val();
            x *= 9;
            dig = dt(x);
            if (dig.empty()) dig.pb(0);
        }
        if (num == 4){
            vector<int> nd;
            int x = val();
            while (x > 0){
                nd.pb(x%8);
                x /= 8;
            }
            reverse(all(nd));
            dig = nd;
            if (dig.empty()) dig.pb(0);
        }
        if (num == 5) dig.pb(3);
        if (num == 6){
            if (dig.empty()) cout << "wtf\n";
            else{dig.pop_back();
            if (dig.empty()) dig.pb(0);}
        }
        if (num == 7){
            for (auto &x : dig) if (x == 0) x = 9;
        }
        if (num == 8){
            int x = val();
            x /= 2;
            dig = dt(x);
            if (dig.empty()) dig.pb(0);
        }
    };

    set<int> s;
    for (int i = 0; i < 9; i ++){
        for (int j = 0; j < 9; j ++){
            for (int k = 0; k < 9; k ++){
                fun(i); fun(j); fun(k);
                s.insert(val());
                dig.clear(); dig.pb(0);
            }
        }
    }
    int ans = 0;
    for (auto &x : s) ans += x;
    cout << ans << '\n';

    vector<vector<int>> adj(10000);
    for (int i = 0; i < 10000; i ++){
        dig = dt(i);
        if (dig.empty()) dig.pb(0);
        vector<int> oo = dig;
        for (int j = 0; j < 9; j ++){
            fun(j);
            if (val() < 10000) adj[i].pb(val());
            dig = oo;
        }
    }

    vector<bool> visited(10000, false);
    int ss = 0;
    auto dfs = [&](int node, auto &&dfs) -> void {
        if (visited[node]) return;
        visited[node] = true;
        ss += node;
        for (auto w : adj[node]){
            if (visited[w]) continue;
            dfs(w, dfs);
        }
    };

    dfs(0, dfs);

    cout << ss << '\n';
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