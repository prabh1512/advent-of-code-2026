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
    vector<char> sym = {'U', 'R', 'D', 'L'};
    map<char, pair<int, int>> delta;
    delta['U'] = {-1,0};
    delta['D'] = {1,0};
    delta['L'] = {0, -1};
    delta['R'] = {0, 1};
    int ans = 1;
    while (getline(cin, line)){
        if (!line.empty() && (line[0] != ' ')){
            v.pb(line); continue;
        }
        if (v.empty()) continue;
        int tmp = 1;
        int n = v.size(), m = v[0].size();
        cout << "n " << n << " m " << m << '\n';
        vector<vector<pair<int, int>>> comp;
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        vector<string> rr;
        vector<pair<int, int>> pt;
        vector<pair<int,int>> fi;
        for (int i = 0; i < n; i ++){
            for (int j = 0; j < m; j ++){
                if (v[i][j] != '@') continue;
                queue<pair<int, int>> q;
                map<pair<int,int>, string> ms;
                q.push({i, j}); visited[i][j] = true;
                pt.pb({i,j});
                vector<pair<int,int>> tt; tt.pb({i,j});
                pair<int,int> pp;
                while (!q.empty()){
                    auto ff = q.front();
                    q.pop();
                    for (auto dd : dir){
                        int newx = dd.first+ff.first, newy = dd.second+ff.second;
                        if (newx < 0 || newx >= n || newy < 0 || newy >= m) continue;
                        if (v[newx][newy] == '#') continue;
                        if (visited[newx][newy]) continue;
                        if (v[newx][newy] == 'S') {pp = {newx,newy}; fi.pb(pp);}
                        char cc;
                        if (dd == make_pair(-1LL,0LL)) cc='U';
                        else if (dd == make_pair(1LL, 0LL)) cc='D';
                        else if (dd == make_pair(0LL, -1LL)) cc='L';
                        else cc='R';
                        ms[{newx,newy}] = ms[ff]+cc;
                        visited[newx][newy] = true;
                        q.push({newx, newy});
                        tt.pb({newx, newy});
                    }
                }
                rr.pb(ms[pp]);
            }
        }
        int k = rr.size();

        vector<vector<int>> dist(n, vector<int>(m, -1LL));
        for (int i = 0; i < n; i++){
            for (int j =0; j < m; j++){
                if (v[i][j] != 'S') continue;
                queue<pair<int, int>> qt;
                qt.push({i,j});
                dist[i][j]=0;
                while (!qt.empty()){
                    auto ff = qt.front();
                    qt.pop();
                    for (auto dd : dir){
                        int newx=dd.first+ff.first, newy=dd.second+ff.second;
                        if (newx < 0 || newx >= n || newy < 0 || newy >= m) continue;
                        if (dist[newx][newy] != -1) continue;
                        if (v[newx][newy] == '#') continue;
                        dist[newx][newy] = dist[ff.first][ff.second]+1;
                        qt.push({newx,newy});
                    }
                }
            }
        }


        auto h = [&](vector<pair<int,int>> &a1) -> int {
            int res=0;
            for (int i = 0; i < k; i ++){
                res += abs(dist[a1[i].first][a1[i].second]);
            }
            return res;
        };

        auto move = [&](vector<pair<int,int>> &ps, pair<int,int> dr) -> void {
            for (int f = 0; f < k; f ++){
                int newx = ps[f].first+dr.first, newy = ps[f].second+dr.second;
                if (v[newx][newy] != '#') ps[f] = {newx,newy};
            }
        };

        vector<pair<int,int>> ini = pt;
        map<vector<pair<int,int>>, int> dy;
        priority_queue<tuple<int,int,vector<pair<int,int>>>, vector<tuple<int,int,vector<pair<int,int>>>>,
               greater<>> pq;
        dy[ini] = 0;
        pq.push({h(ini), 0, ini});  
        while (!pq.empty()){
            auto [aa, bb, cc] = pq.top();
            pq.pop();
            if (bb != dy[cc]) continue;
            dy[cc] = bb;
            for (auto dd : dir){
                auto ll = cc;
                move(ll,dd);
                int newdist = bb+1;
                int hh = h(ll);
                if (dy.find(ll) != dy.end() && newdist >= dy[ll]) continue;
                hh = hh + k*newdist;
                dy[ll] = newdist;
                if (ll == fi) goto itsover;
                pq.push({hh, newdist, ll});
            }
        }
        itsover:
        tmp = dy[fi];
        cout << tmp << '\n';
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