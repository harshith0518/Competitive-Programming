// https://www.hackerrank.com/contests/cs2810-midsem/challenges/cs2810-midsem/problem
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define Debug if(debug)
#define DEBUG cout<<"---------------DEBUG--------------\n";
#define END cout<<"---------------END--------------\n";

class Employee {
    private:
        ll id;
        ll ind;
        ll age;
        ll experience;
        ll bossInd;
        ll depth = -1;
    public:
        Employee(ll new_id,ll new_ind,ll new_age,ll new_experience,ll new_bossInd) {
            id =  new_id;
            ind = new_ind;
            age = new_age;
            experience = new_experience;
            bossInd = new_bossInd;
        }
        Employee(ll new_ind) {
            ind = new_ind;
        }
        void debug() {
            cout<<"Employee-("<<ind<<") [id = "<<id<<"] ,"<<age<<" years old with\n";
            cout<<"---------depth = "<<depth<<" "<<experience<<" years of experience\n , [boss = "<<bossInd<<"]\n";
        }
        ll getId() { return id; }
        ll getInd() { return ind; }
        ll getBossInd() { return bossInd; }
        ll getAge() { return age; }
        ll getExperience() { return experience; }
        ll getDepth() { return depth; }
        void setDepth(ll new_depth) { depth = new_depth; }
        void setBossInd(ll new_bossInd) { bossInd = new_bossInd; }
};


void BFSforDepth(vector<vector<ll>> &v,vector<Employee> &employees,ll root) {
    queue<ll> q;
    q.push(root);
    employees[root].setDepth(0);
    ll curDepth = 0;
    while(!q.empty()) {
        curDepth++;
        ll sz = (ll)q.size();
        while(sz--) {
            ll cur = q.front();
            q.pop();
            for(ll &ch:v[cur]) {
                if(employees[ch].getDepth() == -1) {
                    employees[ch].setDepth(curDepth);
                    q.push(ch);
                }
            }
        }
    }
}


ll getT1Q1(vector<Employee> &employees) {
    ll n = (ll)employees.size();
    vector<pair<ll,ll>> v;
    for(ll i=0;i<n;i++) {
        v.emplace_back(employees[i].getDepth(),employees[i].getExperience());
    }
    sort(v.begin(),v.end());
    ll dpExp = 0,ans = 1,localExp = 0;
    localExp = v[0].second;
    for(ll i=1;i<n;i++) {
        if(v[i].first != v[i-1].first) {
            dpExp = max(dpExp,localExp);
            if(dpExp <= v[i].second) ans++;
            localExp = v[i].second;
        } else {
            localExp = max(localExp,v[i].second);
            if(dpExp <= v[i].second) ans++;
        }
    }
    return ans;
}

ll getT1Q2(vector<Employee> &employees) {
    ll n = (ll)employees.size();
    vector<pair<ll,ll>> v;
    for(ll i=0;i<n;i++) {
        v.emplace_back(employees[i].getDepth(),employees[i].getAge());
    }
    sort(v.begin(),v.end());
    ll dpAge = 0,ans = 1,localAge = 0;
    localAge = v[0].second;
    for(ll i=1;i<n;i++) {
        if(v[i].first != v[i-1].first) {
            dpAge = max(dpAge,localAge);
            if(dpAge <= v[i].second) ans++;
            localAge = v[i].second;
        } else {
            localAge = max(localAge,v[i].second);
            if(dpAge <= v[i].second) ans++;
        }
    }
    return ans;
}

ll getT1Q3(vector<Employee> &employees) {
    ll n = (ll)employees.size();
    vector<pair<ll,ll>> v;
    for(ll i=0;i<n;i++) {
        v.emplace_back(employees[i].getAge(),employees[i].getExperience());
    }
    sort(v.begin(),v.end());
    ll dpExp = 0,ans = 1,localExp = v[0].second;
    for(ll i=1;i<n;i++) {
        if(v[i].first != v[i-1].first) {
            dpExp = max(dpExp,localExp);
            if(dpExp <= v[i].second) ans++;
            localExp = v[i].second;
        } else {
            localExp = max(localExp,v[i].second);
            if(dpExp <= v[i].second) ans++;
        }
    }
    return ans;
}

ll getQ2(vector<vector<ll>>&v,vector<Employee> &employees,ll &cnt,ll ind) {
    cnt++;
    ll sum = 0;
    for(ll &ch:v[ind]) {
        sum+=getQ2(v,employees,cnt,ch);
    }
    return sum+employees[ind].getExperience();
}

void getQ3(vector<vector<ll>>&v,vector<Employee> &employees,priority_queue<pair<ll,ll>>&cur,ll &k,ll ind) {
    cur.emplace(employees[ind].getAge(),employees[ind].getId());
    if((ll)cur.size()>k) cur.pop();
    for(ll &ch:v[ind]) {
        getQ3(v,employees,cur,k,ch);
    }
}

void q3Dfs(vector<vector<ll>> &v,vector<Employee> &employees,vector<vector<pair<ll,ll>>>&q3,int ind) {
    q3[ind].emplace_back(employees[ind].getAge(),employees[ind].getId());
    for(ll &ch:v[ind]) {
        q3Dfs(v,employees,q3,ch);
        q3[ind].insert(q3[ind].end(),q3[ch].begin(),q3[ch].end());
    }
    sort(q3[ind].begin(),q3[ind].end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    bool debug = false;
    // #ifndef ONLINE_JUDGE
    //     freopen("input.txt", "r", stdin);
    //     freopen("output.txt", "w", stdout);
    //     debug = true;
    // #endif
    debug = false;
    ll n;
    cin >> n;
    vector<Employee> employees;
    vector<vector<ll>> v(n);
    vector<ll> q2(n,-1);
    map<ll,ll> idToInd;
    ll cnt = -1;
    ll root = 0;
    ll q1t1 = -1,q1t2 = -1,q1t3 = -1;
    Debug { DEBUG };
    for(ll i=0; i<n; i++) {
        ll id, boss_id;
        ll age,exp;
        cin>>id>>age>>exp>>boss_id;
        ll ind = -1;
        ll par = -1;
        if(idToInd.find(id) == idToInd.end()) {
            cnt++;
            ind = cnt;
            idToInd[id] = cnt;
            employees.push_back(Employee(id,cnt,age,exp,boss_id));
        }
        else ind = idToInd[id],employees[ind] = Employee(id,ind,age,exp,boss_id);
        if(idToInd.find(boss_id) == idToInd.end()) {
            cnt++;
            par = cnt;
            idToInd[boss_id] = cnt;
            employees.push_back(Employee(cnt));
        }
        else par = idToInd[boss_id];
        employees[ind].setBossInd(par);
        // cout<<par<<" has "<<ind<<'\n';
        if(boss_id == id) root = ind;
        else v[par].push_back(ind);
    }
    ll q;
    cin >> q;
    bool vis3 = false;
    vector<vector<ll>> q3(n); 
    BFSforDepth(v,employees,root);
    Debug {
        for(auto &it:employees) it.debug();
        for(ll i=0;i<n;i++) {
            cout<<i<<" is boss of : ";
            for(ll &ch:v[i]) cout<<ch<<" ";
            cout<<'\n';
        }
    }
    for(ll i=0; i<q; i++) {
        ll queryType;
        cin >> queryType;
        if (queryType == 1){
            ll num;
            cin>>num;
            if(num == 1) {
                if(q1t1 == -1) q1t1 = getT1Q1(employees);
                cout<<q1t1<<'\n';
            } else if(num == 2) {
                if(q1t2 == -1) q1t2 = getT1Q2(employees);
                cout<<q1t2<<'\n';
            } else {
                if(q1t3 == -1) q1t3 = getT1Q3(employees);
                cout<<q1t3<<'\n';
            }
        } else if (queryType == 2) {
            ll ind;
            cin>>ind;
            ind = idToInd[ind];
            ll cnt = 0;
            if(q2[ind] == -1) q2[ind] = getQ2(v,employees,cnt,ind)/cnt;
            cout<<q2[ind]<<'\n';
        } else {
            pair<ll,ll> p;
            cin>>p.first>>p.second;
            if(!vis3) {
                vector<pair<ll,ll>> ans;
                for(int i=0;i<n;i++) ans.emplace_back(employees[i].getAge(),employees[i].getId());
                stable_sort(ans.begin(),ans.end());
                for(auto &it:ans) {
                    int ind = idToInd[it.second];
                    while(ind!=root) {
                        q3[ind].push_back(it.second);
                        ind = employees[ind].getBossInd();
                    }
                    q3[ind].push_back(it.second);
                }
                vis3 = true;
            }
            p.first = idToInd[p.first];
            p.second--;
            if(p.second < (ll)q3[p.first].size()) cout<<q3[p.first][p.second]<<'\n';
            else cout<<"-1\n";
        }
    }
    Debug { END };
    return 0;
}