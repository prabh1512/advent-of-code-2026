#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    freopen("input.txt", "r", stdin);
    vector<map<string, vector<string>>> m(2);
    vector<string> ms(36);
    string line;
    string tt;
    int lvl=0;
    int cnt=-1;
    while (getline(cin, line)){
        if (line.empty()){
            lvl = (lvl+1)%2;
        }
        else if (line.back() == ':'){
            ++cnt;
            stringstream ss(line);
            string token;
            ss >> token >> token;
            token.pop_back(); token.pop_back();
            token.erase(token.begin());
            tt = token;
            ms[cnt]=tt;
        }
        else if (line[0] != ' '){
            m[lvl][tt].pb(line);
        }
    }

    map<string,int> mi;
    for (int i = 0; i < 36; i ++){
        mi[ms[i]] = i;
    }

    vector<vector<vector<int>>> dist(36, vector<vector<int>>(4, vector<int>(4, -1LL)));
    vector<pair<int,int>> dir = {{-1LL,0LL}, {1LL,0LL}, {0LL, -1LL}, {0LL, 1LL}};
    vector<pair<int,int>> edge = {{9LL,0LL}, {9LL,18LL}, {0LL, 9LL}, {18LL, 9LL}};
    for (int i = 0; i < 36; i ++){
        for (int j = 0; j < 4; j ++){
            vector<vector<int>> d(19, vector<int>(19, -1LL));
            queue<pair<int,int>> q;
            q.push(edge[j]);
            d[edge[j].first][edge[j].second] = 0;
            while (!q.empty()){
                auto ff = q.front();
                q.pop();
                for (auto dd : dir){
                    int newx = ff.first+dd.first, newy = ff.second+dd.second;
                    if (newx < 0 || newx >= 19 || newy < 0 || newy >= 19) continue;
                    if (m[0][ms[i]][newx][newy] =='#') continue;
                    if (d[newx][newy] != -1) continue;
                    d[newx][newy] = d[ff.first][ff.second]+1;
                    q.push({newx, newy});
                }
            }
            for (int k = 0; k < 4; k ++){
                dist[i][j][k] = d[edge[k].first][edge[k].second];
            }
        }
    }

    for (int ll = 1; ll <= 9; ll ++){
        vector<vector<vector<int>>> ndist(36, vector<vector<int>>(4, vector<int>(4, -1LL)));
        for (int i = 0; i < 36; i ++){
            vector<vector<pair<int,int>>> adj(1444);
            auto &g = m[1][ms[i]];
            for (int r = 0; r < 19; r ++){
                for (int c = 0; c < 19; c ++){
                    int t = mi[string(1, g[r][c])];
                    int base = (r*19+c)*4;
                    for (int d1 = 0; d1 < 4; d1 ++){
                        for (int d2 = 0; d2 < 4; d2 ++){
                            if (d1 == d2 || dist[t][d1][d2] == -1) continue;
                            adj[base+d1].pb({base+d2, dist[t][d1][d2]});
                        }
                    }
                    if (c+1 < 19){
                        int nb = (r*19+c+1)*4;
                        adj[base+1].pb({nb+0, 1LL});
                        adj[nb+0].pb({base+1, 1LL});
                    }
                    if (r+1 < 19){
                        int nb = ((r+1)*19+c)*4;
                        adj[base+3].pb({nb+2, 1LL});
                        adj[nb+2].pb({base+3, 1LL});
                    }
                }
            }
            vector<int> outer = {(9*19+0)*4+0, (9*19+18)*4+1, (0*19+9)*4+2, (18*19+9)*4+3};
            for (int j = 0; j < 4; j ++){
                vector<int> d(1444, LLONG_MAX);
                priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
                d[outer[j]] = 0;
                pq.push({0LL, outer[j]});
                while (!pq.empty()){
                    auto [du, u] = pq.top();
                    pq.pop();
                    if (du != d[u]) continue;
                    for (auto [v, w] : adj[u]){
                        if (d[u]+w < d[v]){
                            d[v] = d[u]+w;
                            pq.push({d[v], v});
                        }
                    }
                }
                for (int k = 0; k < 4; k ++){
                    ndist[i][j][k] = (d[outer[k]] == LLONG_MAX ? -1LL : d[outer[k]]);
                }
            }
        }
        dist = ndist;
    }

    cout << dist[mi["T"]][0][1] << '\n';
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