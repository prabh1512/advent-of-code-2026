#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    vector<string> v;
    freopen("input.txt", "r", stdin);
    string line;
    while (cin >> line){
        v.pb(line);
    }
    int n = v.size(), m = line.size();
    queue<pair<int,int>> q;
    for (int i =0; i < n; i ++){
        for (int j = 0; j < m; j ++){
            if (v[i][j] == '.') q.push({i,j});
        }
    }

    vector<pair<int,int>> dir = {{-1,0}, {1,0}, {0,-1}, {0,1}};

    auto connect=[&](int aa, int bb, int cc, int dd, auto &&connect) -> int {
        if (v[aa][bb] == '#' || v[cc][dd] == '#') return 2;
        if (v[aa][bb] == '.' && v[cc][dd] == '.') return 3;
        if (aa != cc && bb != dd) return 2;
        if (v[aa][bb] == '-'){
            if (aa == cc) return 1;
            return 2;
        }
        if (v[aa][bb] == '|'){
            if (bb==dd) return 1;
            return 2;
        }
        if (v[aa][bb] == 'F'){
            if (cc == aa+1|| dd == bb+1) return 1;
            return 2;
        }
        if (v[aa][bb] == '7'){
            if (cc == aa+1 || dd == bb-1) return 1;
            return 2;
        }
        if (v[aa][bb] == 'L'){
            if (cc == aa-1 || dd == bb+1) return 1;
            return 2;
        }
        if (v[aa][bb] == 'J'){
            if (cc == aa-1 || dd == bb-1) return 1;
            return 2;
        }
        return connect(cc, dd, aa, bb, connect);
    };

    vector<char> sym = {'-', '|', 'F', '7', 'L', 'J'};
    vector<vector<int>> chad(n, vector<int>(m, 0LL));


    while (!q.empty()){
        pair<int, int> ff = q.front();
        q.pop();
        if (v[ff.first][ff.second] != '.') continue;
        int s=0, nn=0, t=0;
        vector<pair<int, int>> dd;
        map<char,int> tot;
        map<char,int> stot;
        // -, |, F, 7, L, J
        for (auto w : dir){
            if (ff.first+w.first < 0 || ff.first+w.first >= n || ff.second+w.second<0 || ff.second+w.second >= m) continue;
            int z = (connect(ff.first, ff.second, w.first+ff.first, w.second+ff.second, connect));
            if (z == 1) {s++; dd.pb(w);}
            else if (z == 2) nn++;
            else dd.pb(w);

            if (z != 2){
                if (w == make_pair(-1LL,0LL)){
                    tot['L']++; tot['J']++; tot['|']++;
                }
                if (w == make_pair(1LL,0LL)){
                    tot['|']++; tot['F']++; tot['7']++;
                }
                if (w == make_pair(0LL,-1LL)){
                    tot['7']++; tot['J']++; tot['-']++;
                }
                if (w == make_pair(0LL,1LL)){
                    tot['F']++; tot['L']++; tot['-']++;
                }
            }

            if (z == 1){
                if (w == make_pair(-1LL,0LL)){
                    stot['L']++; stot['J']++; stot['|']++;
                }
                if (w == make_pair(1LL,0LL)){
                    stot['|']++; stot['F']++; stot['7']++;
                }
                if (w == make_pair(0LL,-1LL)){
                    stot['7']++; stot['J']++; stot['-']++;
                }
                if (w == make_pair(0LL,1LL)){
                    stot['F']++; stot['L']++; stot['-']++;
                }
            }
            t++;
        }
        chad[ff.first][ff.second] = t-nn-s; 
        int r = t-nn;
        if (r == 2 || s == 2){
            if (r == 2) for (auto u : sym) if (tot[u] == 2) v[ff.first][ff.second] = u;
            if (s == 2) for (auto u : sym) if (stot[u] == 2) v[ff.first][ff.second] = u;
            for (auto w : dir){
                if (ff.first+w.first < 0 || ff.first+w.first >= n || ff.second+w.second<0 || ff.second+w.second >= m) continue;
                if (v[ff.first+w.first][ff.second+w.second] != '.') continue;
                q.push({ff.first+w.first, ff.second+w.second});
            }
        }
    }

    for (int i = 0; i < n; i ++){
        for (int j = 0; j < m; j ++){
            cout << v[i][j];
        }
        cout << '\n';
    }

    int ans = 0;
    for (int i = 0; i < n; i ++){
        for (int j = 0; j < m; j ++){
            int score = i+1000*j+1;
            if (v[i][j] == '|') ans += 2*score;
            else if (v[i][j] == '-') ans += 3*score;
            else if (v[i][j] == 'F') ans += 5*score;
            else if (v[i][j] == '7') ans += 7*score;
            else if (v[i][j] == 'L') ans += 11*score;
            else if (v[i][j] == 'J') ans += 13*score;
        }
    }

    cout << ans << '\n';

    vector<vector<pair<int, int>>> cc;
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    for (int i =0; i < n; i ++){
        for (int j =0; j < m; j ++){
            if (visited[i][j]) continue;
            if (v[i][j] != '.') continue;
            queue<pair<int, int>> q;
            vector<pair<int,int>> w;
            visited[i][j]=true;
            q.push({i,j}); w.pb({i,j});
            while (!q.empty()){
                auto ff = q.front();
                q.pop();
                for (auto ww : dir){
                    if (ww.first+ff.first < 0 || ww.first+ff.first >= n) continue;
                    if (ww.second+ff.second < 0 || ww.second+ff.second >= m) continue;
                    if (v[ww.first+ff.first][ww.second+ff.second] != '.') continue;
                    if (visited[ww.first+ff.first][ww.second+ff.second]) continue;
                    visited[ww.first+ff.first][ww.second+ff.second]=true;
                    w.pb({ww.first+ff.first, ww.second+ff.second});
                    q.push({ww.first+ff.first, ww.second+ff.second});
                }
            }
            cc.pb(w);
        }
    }

    int mx=-1; int ud=0;
    for (auto ww: cc) {mx = max(mx, (int)ww.size()); ud += (int)(ww.size());}
    // cout << mx << '\n';
    // cout << ud << '\n';

    vector<vector<string>> poss(500);

    map<char, vector<pair<int,int>>> opens = {
        {'|', {{-1,0},{1,0}}}, {'-', {{0,-1},{0,1}}},
        {'F', {{1,0},{0,1}}},  {'7', {{1,0},{0,-1}}}, {'L', {{-1,0},{0,1}}}, {'J', {{-1,0},{0,-1}}}
    };

    auto check = [&](int x, int y, char c) -> bool {
        v[x][y] = c;
        for (auto w : dir){
            int newx = w.first+x, newy = w.second+y;
            if (newx < 0 || newx >= n || newy < 0 || newy >= m || v[newx][newy] == '#'){
                bool pts = find(all(opens[c]), w) != opens[c].end();
                if (pts){
                    v[x][y] = '.'; return false;
                }
                continue;
            }
            if (connect(x,y,newx,newy, connect) != connect(newx,newy,x,y,connect)) {v[x][y] = '.'; return false;}
        }
        v[x][y] = '.';
        return true;
    };

    auto koshish = [&](int ii, int idx, string &res, auto &&koshish) -> void {
        if (idx == (int)cc[ii].size()){
            poss[ii].pb(res);
            return;
        }
        for (auto ww : sym){
            if (!check(cc[ii][idx].first, cc[ii][idx].second, ww)) continue;
            v[cc[ii][idx].first][cc[ii][idx].second] = ww;
            res += ww;
            koshish(ii, idx+1, res, koshish);
            res.pop_back();
            v[cc[ii][idx].first][cc[ii][idx].second] = '.';
        }
    };

    for (int i = 0; i < (int)cc.size(); i ++){
        vector<pair<int,int>> &tt = cc[i];
        int best = 0;
        for (int j = 0; j < (int)(tt.size()); j ++){
            if (chad[tt[j].first][tt[j].second] < chad[tt[best].first][tt[best].second]){
                best = j;
            }
        }
        vector<pair<int,int>> ord;
        set<pair<int,int>> seen;
        queue<pair<int,int>> bq;
        bq.push(tt[best]); seen.insert(tt[best]);
        while (!bq.empty()){
            auto [x, y] = bq.front(); bq.pop();
            ord.pb({x, y});
            for (auto w : dir){
                int nx = x + w.first, ny = y + w.second;
                if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                if (v[nx][ny] != '.' || seen.count({nx, ny})) continue;
                seen.insert({nx, ny}); bq.push({nx, ny});
            }
        }
        tt = ord;
        string res = "";
        koshish(i, 0, res, koshish);
    }

    vector<vector<string>> good(500);

    for (int i = 0; i < 500; i ++){
        if (poss[i].size() == 0){
            assert(i >= 227);
            break;
        }
        for (auto &ww : poss[i]){
            for (int k = 0; k < (int)cc[i].size(); k ++) v[cc[i][k].first][cc[i][k].second] = ww[k];
            bool cyc = false;
            set<pair<int,int>> done;
            for (auto [sx, sy] : cc[i]){
                if (cyc) break;
                if (done.count({sx, sy})) continue;
                done.insert({sx, sy});
                auto d = opens[v[sx][sy]][0];
                int px = sx, py = sy, x = sx + d.first, y = sy + d.second;
                while (true){
                    if (x == sx && y == sy) { cyc = true; break; }
                    if (v[x][y] == '.') break;
                    done.insert({x, y});
                    pair<int,int> nxt;
                    for (auto e : opens[v[x][y]]){
                        int nx = x + e.first, ny = y + e.second;
                        if (nx == px && ny == py) continue;
                        nxt = {nx, ny};
                    }
                    px = x; py = y; x = nxt.first; y = nxt.second;
                }
            }
            for (auto [x, y] : cc[i]) v[x][y] = '.';
            if (!cyc) good[i].pb(ww);
        }
    }

    int pp=1;
    for (int i =0; i < 227;i++) pp *= (int)(good[i].size());
    cout << pp << '\n';

        int R = cc.size();
    int total = 0;
    for (int i = 0; i < n; i ++) for (int j = 0; j < m; j ++) if (v[i][j] != '#') total++;

    // length of a closed loop through region i's cells, or 0 if there isn't one
    auto loopLen = [&](int i) -> int {
        set<pair<int,int>> done;
        for (auto [sx, sy] : cc[i]){
            if (done.count({sx, sy})) continue;
            done.insert({sx, sy});
            auto d = opens[v[sx][sy]][0];
            int px = sx, py = sy, x = sx + d.first, y = sy + d.second, len = 1;
            while (true){
                if (x == sx && y == sy) return len;
                if (v[x][y] == '.') break;
                done.insert({x, y}); len++;
                pair<int,int> nxt;
                for (auto e : opens[v[x][y]]){
                    int nx = x + e.first, ny = y + e.second;
                    if (nx == px && ny == py) continue;
                    nxt = {nx, ny};
                }
                px = x; py = y; x = nxt.first; y = nxt.second;
            }
        }
        return 0;
    };

    bool found = false;
    auto rec = [&](int r, auto &&rec) -> void {
        if (r == R){ found = true; return; }
        for (auto &ww : good[r]){
            for (int k = 0; k < (int)cc[r].size(); k ++) v[cc[r][k].first][cc[r][k].second] = ww[k];
            int L = loopLen(r);
            if (L == 0 || (r == R-1 && L == total)) rec(r+1, rec);
            if (found) return;
            for (auto [x, y] : cc[r]) v[x][y] = '.';
        }
    };
    rec(0, rec);

    ans = 0;
    for (int i = 0; i < n; i ++){
        for (int j = 0; j < m; j ++){
            int score = i+1000*j+1;
            if (v[i][j] == '|') ans += 2*score;
            else if (v[i][j] == '-') ans += 3*score;
            else if (v[i][j] == 'F') ans += 5*score;
            else if (v[i][j] == '7') ans += 7*score;
            else if (v[i][j] == 'L') ans += 11*score;
            else if (v[i][j] == 'J') ans += 13*score;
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