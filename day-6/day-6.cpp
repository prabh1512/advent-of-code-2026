#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    freopen("input.txt", "r", stdin);
    vector<vector<int>> adj(20000+5);
    string line;
    while (getline(cin, line)){
        for (auto &x : line) if (x == '-' || x == ',') x = ' ';
        stringstream ss(line);
        int x;
        ss >> x;
        int y;
        while (ss >> y){
            adj[x].pb(y);
            adj[y].pb(x);
        }
    }

    for (int i =0; i < 20000+5; i ++){
        sort(all(adj[i]), [&](int u, int v) {
            return adj[u].size() < adj[v].size();
        });
    }

    vector<int> cc; int cnt = 0;
    for (int i = 0; i < 20005; i++){
        if (adj[i].size() == 2) cc.pb(i);
        if (adj[i].size() > 0) ++cnt;
    }

    int n = sqrtl(cnt);
    vector<int> ch(20000+5, 0LL);
    for (auto w : cc){
        vector<bool> visited(20000+5, false);
        queue<int> q;
        q.push(w); visited[w] = true;
        vector<int> dist(20000+5, -1LL);
        dist[w] = 0;
        while (!q.empty()){
            int ff = q.front();
            q.pop();
            for (auto w : adj[ff]){
                if (visited[w]) continue;
                visited[w] = true;
                dist[w] = dist[ff]+1;
                q.push(w);
            }
            if (dist[w] > n-1) break;
        }

        for (int i = 0; i < 20000+5; i ++) if (dist[i] == n-1) ch[i]++;
    }
    int ans = -1;
    for (int i = 0; i < 20000+5; i ++) if (ch[i] == 4) ans=i;
    cout << ans << '\n';

    auto dist = [&](int x1, int y1, int x2, int y2) -> int {
        return abs(x1-x2)+abs(y1-y2);
    };

    vector<pair<int,int>> corners;
    map<pair<int,int>, int> sad;

    for (auto w : cc){
        queue<int> q;
        q.push(w);
        vector<pair<int, int>> dd(20000+5);
        vector<bool> visited(20000+5, false);
        dd[w] = {0,0}; visited[w]=true;
        vector<bool> ss(2*n+100, false);
        ss[0]=true;
        vector<int> dist(20000+5, -1LL);
        dist[w]=0;
        while (!q.empty()){
            int ff = q.front();
            q.pop();
            for (auto u : adj[ff]){
                if (visited[u]) continue;
                visited[u]=true;
                dist[u]=dist[ff]+1;
                if (!ss[dist[u]]){
                    ss[dist[u]]=true;
                    if (dist[u] < n) dd[u]={dd[ff].first+1, dd[ff].second};
                    else dd[u]={dd[ff].first, dd[ff].second+1};
                }
                else dd[u]={dd[ff].first,dd[ff].second+1};
                q.push(u);
            }
        }
        if (abs(dd[1].first-dd[2].first) != 18){
            for (int i =0; i < 20000+5; i++) swap(dd[i].first, dd[i].second);
        }
        int xs=1, ys=1;
        if (dd[1].first-dd[2].first < 0) xs=-1;
        if (dd[1].second-dd[2].second > 0) ys=-1;
        corners.push_back({47-dd[1].first*xs, 30-dd[1].second*ys});
        sad[corners.back()]=w;
    }
    sort(all(corners));
    int cx=corners[0].first, cy=corners[0].second;
    int dx=corners[0].first, dy=cy+n;

    vector<int> d2026(20000+5, -1LL);
    d2026[2026]=0;
    vector<bool> v2026(20000+5, false);
    v2026[2026]=true;
    queue<int> q2026; q2026.push(2026);
    while (!q2026.empty()){
        int ff = q2026.front();
        q2026.pop();
        for (auto w : adj[ff]){
            if (v2026[w]) continue;
            v2026[w]=true;
            d2026[w]=d2026[ff]+1;
            q2026.push(w);
        }
    }

    int d1=d2026[sad[corners[0]]];
    int d2=d2026[sad[corners[1]]];
    int xx = (d1+d2+2*corners[0].first-n+1)/2;
    int yy = (d1-d2+2*corners[0].second + n-1)/2;
    cout << xx << ' ' << yy << '\n';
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