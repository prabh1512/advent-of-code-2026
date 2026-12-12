#include <bits/stdc++.h>

using namespace std;
#define int long long
#define pb push_back
#define all(v) begin(v), end(v)

void solve(){
    freopen("input.txt", "r", stdin);
    string line;
    int num = 2026;

    auto isnumber = [&](string& trash, int &res) -> bool {
        int ans = 0; int sign=1;
        if (trash.empty() || (trash.size() == 1 && trash[0] == '-')) return false;
        for (int i = 0; i < (int)trash.size(); i ++){
            if (i == 0 && (trash[i] == '-')) sign = -1;
            else if (i == 0 && (trash[i] < '0' || trash[i] > '9')) return false;
            else if (trash[i] < '0' || trash[i] > '9') return false;
            else ans = 10*ans + (trash[i] - '0');
        }
        res = ans*sign;
        return true;
    };

    vector<pair<int,int>> si; //slope, intercept
    class node{
        public:
            bool big=false;
            int num=0;
            bool empty=true;
    };
    vector<node> sn;
    int st=0;

    while (getline(cin, line)){
        stringstream ss(line);
        string trash;
        int slope = 0;
        ss >> trash >> trash;
        int num1; char op1; char op2 = '.'; int num2;
        ss >> trash >> op1;
        if (!isnumber(trash, num1)){
            ss >> trash; isnumber(trash, num1);
            slope = 1;
        }
        else{
            ss >> trash;
            slope = -1;
        }
        node nn;
        if (slope == 1){
            int bruh=(op1 == '+' ? 1 : -1);
            si.pb({1, num1*bruh});
        }
        else {
            int bruh=(op1 == '+' ? 1 : -1);
            si.pb({bruh, num1});
        }
        // cout << "trash " << trash << '\n';
        if (ss >> trash){
            nn.empty=false;
            ss >> trash >> op2 >> trash;
            isnumber(trash, num2);
        }
        else{
            sn.pb(nn);
        }
        if (op2 == '>'){
            st++;
            nn.big=true;
            nn.num = num2;
            sn.pb(nn);
            if (num <= num2) continue;
        }
        if (op2 == '<'){
            st++;
            nn.num = num2;
            sn.pb(nn);
            if (num >= num2) continue;
        }
        if (slope == 1){
            if (op1 == '+') num += num1;
            else num -= num1;
        }
        else{
            if (op1 == '+') num = num1 + num;
            else{
                num = num1 - num;
            }
        }
    }
    cout << num << '\n';
    // cout << st << '\n';
    set<int> nr;
    map<vector<int>, int> dp;

    auto dfs = [&](int lo, int hi, int ii, auto &&dfs) -> int {
        if (hi < lo) return 0;
        if (dp.find({lo,hi,ii}) != dp.end()) return dp[{lo,hi,ii}];
        if (ii == (int)sn.size()){
            int res=0;
            // si[ii].first*acc + si[ii].second = 2026
            if (2026 >= lo && 2026 <= hi) res=1;
            dp[{lo,hi,ii}] = res;
            return res;
        }

        if (sn[ii].empty){
            int nlo = lo, nhi = hi;
            if (si[ii].first == 1){
                if (lo != LLONG_MIN) nlo = lo*si[ii].first+si[ii].second;
                if (hi != LLONG_MAX) nhi = hi*si[ii].first + si[ii].second;
            }
            if (si[ii].first == -1){
                if (lo == LLONG_MIN) nhi=LLONG_MAX;
                if (lo != LLONG_MIN) nhi=lo*si[ii].first+si[ii].second;
                if (hi == LLONG_MAX) nlo=LLONG_MIN;
                if (hi != LLONG_MAX) nlo=hi*si[ii].first + si[ii].second;
            }
            int res = dfs(nlo, nhi, ii+1, dfs);
            dp[{lo,hi,ii}] = res;
            return res;
        }
        if (sn[ii].big){
            int res=0;
            //true
            int olo = lo, ohi = hi;
            lo = max(lo, sn[ii].num+1);
            int nlo = lo, nhi = hi;
            if (si[ii].first == 1){
                if (lo != LLONG_MIN) nlo = lo*si[ii].first+si[ii].second;
                if (hi != LLONG_MAX) nhi = hi*si[ii].first + si[ii].second;
            }
            if (si[ii].first == -1){
                if (lo == LLONG_MIN) nhi=LLONG_MAX;
                if (lo != LLONG_MIN) nhi=lo*si[ii].first+si[ii].second;
                if (hi == LLONG_MAX) nlo=LLONG_MIN;
                if (hi != LLONG_MAX) nlo=hi*si[ii].first + si[ii].second;
            }
            res += dfs(nlo, nhi, ii+1, dfs);
            lo=olo; hi=ohi;
            hi = min(hi, sn[ii].num);
            res += dfs(lo, hi, ii+1, dfs);
            lo = olo; hi = ohi;
            dp[{lo,hi,ii}] = res;
            return res;
        }
        if (!sn[ii].big){
            int res=0;
            //true
            int olo = lo, ohi = hi;
            hi = min(hi, sn[ii].num - 1);
            int nlo = lo, nhi = hi;
            if (si[ii].first == 1){
                if (lo != LLONG_MIN) nlo = lo*si[ii].first+si[ii].second;
                if (hi != LLONG_MAX) nhi = hi*si[ii].first + si[ii].second;
            }
            if (si[ii].first == -1){
                if (lo == LLONG_MIN) nhi=LLONG_MAX;
                if (lo != LLONG_MIN) nhi=lo*si[ii].first+si[ii].second;
                if (hi == LLONG_MAX) nlo=LLONG_MIN;
                if (hi != LLONG_MAX) nlo=hi*si[ii].first + si[ii].second;
            }
            res += dfs(nlo, nhi, ii+1, dfs);
            lo=olo; hi=ohi;
            lo = max(lo, sn[ii].num);
            res += dfs(lo, hi, ii+1, dfs);
            lo = olo; hi = ohi;
            dp[{lo,hi,ii}] = res;
            return res;
        }
        return 0;
    };

    int ans = dfs(LLONG_MIN, LLONG_MAX, 0, dfs);
    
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