#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    freopen("input.txt", "r", stdin);
    vector<pair<int, int>> dir = {{-1,0}, {1,0}, {0,-1}, {0,1}};
    string line;
    vector<string> v;
    int ans = 1;
    while (getline(cin, line)){
        if (!line.empty() && (line[0] != ' ')){
            v.pb(line); continue;
        }

        int tmp = 0;
        int n = v.size(), m = v[0].size();
        cout << "n " << n << " m " << m << '\n';
        vector<vector<int>> dist(n, vector<int>(m, -1LL));
        queue<pair<int,int>> q;
        for (int i = 0; i < n; i ++){
            for (int j = 0; j < m; j ++){
                if (v[i][j] == '@') {q.push({i,j}); dist[i][j] = 0;}
            }
        }

        // cout << v[1] << '\n';
        cout << q.size() << '\n';

        while (!q.empty()){
            auto ff = q.front();
            q.pop();
            for (auto dd : dir){
                int newx = ff.first + dd.first;
                int newy = ff.second + dd.second;
                if (newx < 0 || newx >= n || newy < 0 || newy >= m) continue;
                if (dist[newx][newy] != -1) continue;
                if (v[newx][newy] == '#') continue;
                dist[newx][newy] = dist[ff.first][ff.second] + 1;
                if (v[newx][newy] == 'S') tmp += dist[newx][newy];
                q.push({newx, newy});
            }
        }

        cout << "tmp " << tmp << '\n';

        ans *= tmp;
        v.clear();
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