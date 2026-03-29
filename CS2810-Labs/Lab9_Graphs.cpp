// https://www.hackerrank.com/contests/ooaia-lab9/challenges/ooaia-lab9
#include<bits/stdc++.h>
using namespace std;
#define ll long long

class event {
    private:
        ll hype;
        ll ind;
        char color;
        ll sccGroup = -1;
    public:
        event(ll i,ll h) {
            hype = h;
            ind = i;
            color = 'w';
        }
        
        void prll() {
            cout<<"Event "<<ind<<" : "<<hype<<'\n';
            cout<<"----------------sccGroup = "<<sccGroup<<'\n';
        } 
        char getColor() {
            return color;
        }
        ll getHype() {
            return hype;
        }
        ll getInd() {
            return ind;
        }
        ll getSccGroup() {
            return sccGroup;
        }
        void setSccGroup(ll new_grp) {
            sccGroup = new_grp;
        }
        void setColor(char c) {
            color = c;
        }
};


bool t1dfs(vector<vector<ll>>&v,vector<event> &events,ll &cur) {
    if(events[cur].getColor() == 'b') return false;
    events[cur].setColor('g');
    for(auto &it:v[cur]) {
        if(events[it].getColor() == 'g'||(events[it].getColor() == 'w' && t1dfs(v,events,it))) return true;
    }
    events[cur].setColor('b');
    return false;
}

void dfs(vector<vector<ll>>&v,vector<event>&events,stack<ll>&endTime,ll &cur) {
    events[cur].setColor('b');
    for(ll &ch:v[cur]) {
        if(events[ch].getColor() == 'w') dfs(v,events,endTime,ch);
    }
    endTime.push(cur);
}

ll sumDfs(vector<vector<ll>>&v,vector<event> &events,ll &cur,ll &sccCnt) {
    ll sum = 0;
    events[cur].setColor('b');
    events[cur].setSccGroup(sccCnt);
    for(auto &it:v[cur]) {
        if(events[it].getColor() == 'w') sum+=sumDfs(v,events,it,sccCnt);
    }
    return sum+events[cur].getHype();
}


void sccDfs(vector<vector<ll>>&v,vector<event> &events,ll &cur,vector<unordered_set<ll>> &mp,vector<ll> &sccHypes) {
    if(events[cur].getColor() != 'w') return;
    for(ll &ch:v[cur]) {
        if(events[cur].getSccGroup() != events[ch].getSccGroup()) mp[events[cur].getSccGroup()].insert(events[ch].getSccGroup()),sccDfs(v,events,ch,mp,sccHypes);
    }
    events[cur].setColor('b');
}


ll longestPathDAG(vector<vector<ll>>& v,vector<vector<ll>>& wt) {
    ll n = v.size();
    ll src = n-1;
    vector<ll> indeg(n, 0);

    for (ll u = 0; u < n; u++) {
        for (ll vv : v[u])
            indeg[vv]++;
    }
    queue<ll> q;
    for (ll i = 0; i < n; i++)
        if (indeg[i] == 0)
            q.push(i);
    vector<ll> topo;
    while (!q.empty()) {
        ll u = q.front(); q.pop();
        topo.push_back(u);
        for (ll vv : v[u]) {
            if (--indeg[vv] == 0)
                q.push(vv);
        }
    }
    vector<ll> dp(n, LLONG_MIN);
    dp[src] = 0;
    for (ll u : topo) {
        if (dp[u] == LLONG_MIN) continue;
        for (ll i = 0; i < (ll)v[u].size(); i++) {
            ll vv = v[u][i];
            ll w  = wt[u][i];
            dp[vv] = max(dp[vv], dp[u] + w);
        }
    }
    ll ans = 0;
    for (ll i = 0; i < n; i++) {
        if (dp[i] != LLONG_MIN)
            ans = max(ans, dp[i]);
    }
    return ans;
}



ll execQ2(ll &n,vector<vector<ll>>&v,vector<event>&events,pair<ll,ll> &q2) {
    vector<ll> sccHypes;
    vector<unordered_set<ll>>sccMap;
    ll sccCnt = 0;
    stack<ll> endTime;
    vector<vector<ll>> inv(n);
    for(int i=0;i<n;i++) {
        for(ll &ch:v[i]) {
            inv[ch].push_back(i);
        }
    }
    for(ll i=0;i<n;i++) events[i].setColor('w');
    for(ll i=0;i<n;i++) {
        if(events[i].getColor() == 'w') dfs(v,events,endTime,i);
    }
    for(ll i=0;i<n;i++) events[i].setColor('w');
    while(!endTime.empty()) {
        ll cur = endTime.top();
        endTime.pop();
        if(events[cur].getColor() == 'w') sccHypes.push_back(sumDfs(inv,events,cur,sccCnt)),sccCnt++;
    }
    vector<int> cnt(sccCnt,0);
    q2.first = sccCnt;
    sccMap.resize(sccCnt);
    for(ll i=0;i<n;i++) events[i].setColor('w');
    for(ll i=0;i<n;i++) sccDfs(v,events,i,sccMap,sccHypes);
    // for(int i=0;i<n;i++) {
    //     events[i].prll();
    // }
    for(int i=0;i<n;i++) cnt[events[i].getSccGroup()]++;
    q2.second = *max_element(cnt.begin(),cnt.end());
    vector<vector<ll>> scc(sccCnt+1);
    vector<vector<ll>> sccWt(sccCnt+1);
    for(ll i=0;i<sccCnt;i++) {
        for(ll ch:sccMap[i]) scc[i].push_back(ch),sccWt[i].push_back(sccHypes[ch]);
        scc[sccCnt].push_back(i);
        sccWt[sccCnt].push_back(sccHypes[i]);
    }
    // cout<<"Scc map :\n";
    // for(int i=0;i<=sccCnt;i++) {
    //     cout<<"for scc = "<<i<<" : ";
    //     for(int j=0;j<(int)scc[i].size();j++) {
    //         cout<<"{"<<scc[i][j]<<','<<sccWt[i][j]<<"} ";
    //     }
    //     cout<<'\n';
    // }
    return longestPathDAG(scc,sccWt);
}


int main() {
    ll n,m;
    cin>>n>>m;
    vector<event> events;
    ll h;
    for(ll i=0;i<n;i++) {
        cin>>h;
        events.push_back(event(i,h));
    }
    vector<vector<ll>> v(n);
    vector<vector<ll>> inv(n);
    while(m--) {
        ll u,w;
        cin>>u>>w;
        u--,w--;
        v[u].push_back(w);
        inv[w].push_back(u);
    }
    ll q;
    cin>>q;
    bool isCycle = false;
    for(ll i=0;i<n;i++) {
        if(events[i].getColor() == 'w' && !isCycle) isCycle = t1dfs(v,events,i); 
    }
    vector<unordered_set<ll>> sccMap;
    vector<ll> sccHypes;
    vector<ll> q3;
    pair<ll,ll> q2 = {-1,-1};
    ll q4 = -1;
    while(q--) {
        ll type;
        cin>>type;
        if(type == 1) {
            // check cycles
            if(isCycle) cout<<"YES\n";
            else cout<<"NO\n";
        } else if(type == 2) {
            if(q4 == -1) {
                q4 = execQ2(n,v,events,q2);
            }
            cout<<q2.first<<' '<<q2.second<<'\n';
        } else if(type == 3) {
            if(isCycle) {cout<<"NO\n";continue;}
            else if(q3.empty()) {
                vector<int> score(n,-1),indeg(n,0);
                priority_queue<int> q;
                for(int i=0;i<n;i++) {
                    for(ll &j:v[i]) indeg[j]++;
                }
                for(int i=0;i<n;i++) if(indeg[i] == 0) q.push(-i);
                while(!q.empty()) {
                    int cur = -q.top();
                    q.pop();
                    q3.push_back(cur);
                    for(ll &ch:v[cur]) {
                        if(--indeg[ch] == 0) q.push(-ch);
                    }
                }
            }
            for(auto &it:q3) cout<<it+1<<' ';
            cout<<'\n';
        } else {
            if(q4 == -1) q4 = execQ2(n,v,events,q2);
            cout<<q4<<'\n';
        }
    }
}