// https://www.hackerrank.com/contests/cs2810-lab-13/challenges/ashokas-sentinels-the-imperial-cover-protocol

#include <bits/stdc++.h>
using namespace std;
#define ll long long
class Sentinels
{
    protected:
        string name;
        ll id;
    public:
        virtual string getRole() = 0;
        ll getId() { 
            return id;
        }
};

class Senapati : public Sentinels {
    public:
        Senapati(string new_name,ll new_id) {
            name = new_name;
            id = new_id;
        }

        string getRole() {
            return "SENAPATI";
        }
};

class Dandanayaka : public Sentinels {
    public:
        Dandanayaka(string new_name,ll new_id) {
            name = new_name;
            id = new_id;
        }
        string getRole() {
            return "DANDANAYAKA";
        }
};

class Chaturangini : public Sentinels {
    public:
        Chaturangini(string new_name,ll new_id) {
            name = new_name;
            id = new_id;
        }
        string getRole() {
            return "CHATURANGINI";
        }
};


class Comp {
public:
    bool operator()(Sentinels* a,Sentinels *b) {
        if(b->getRole() != a->getRole()) return b->getRole() < a->getRole();
        else return b->getId() > a->getId();
    }
};


void dfs(ll u, ll parent,
         vector<ll> &taken,
         vector<ll> &notTaken,
         const vector<vector<ll>>& v) {

    for(ll ch:v[u]) {
        if(ch == parent) continue;
        dfs(ch,u,taken,notTaken,v);
        taken[u] += min(taken[ch],notTaken[ch]);
        notTaken[u] += taken[ch];
    }
}



int main() {
    ll n,q;
    cin>>n;
    vector<vector<ll>> v(n);
    vector<Sentinels*> details(n),sortedDetails;
    for(ll i=0;i<n-1;i++) {
        ll a,b;
        cin>>a>>b;
        v[a].push_back(b);
        v[b].push_back(a);
    }
    for(ll i=0;i<n;i++) {
        string a,b;
        cin>>a>>b;
        if(b[0] == 'S') details[i] = new Senapati(a,i);
        else if(b[0] == 'D') details[i] = new Dandanayaka(a,i);
        else details[i] = new Chaturangini(a,i);
    }
    sortedDetails = details;
    sort(sortedDetails.begin(),sortedDetails.end(),Comp());
    cin>>q;
    ll mid1 = 0;
    ll mid2 = 0;
    for(ll i=0;i<n;i++) {
        if(details[i]->getRole()[0] == 'S') mid1++,mid2++;
        else if(details[i]->getRole()[0] == 'D') mid2++;
    }
    ll type1 = -1;
    while(q--) {
        ll type;
        cin>>type;
        if(type == 2) {
            for(auto &it:sortedDetails) cout<<it->getId()<<' ';
            cout<<'\n';
        } else if(type == 1) {
            if(type1 == -1) {
                vector<ll> taken(n,1);
                vector<ll> notTaken(n,0);
                vector<bool> vis(n,false);
                dfs(0,-1,taken,notTaken,v);
                type1 = min(taken[0],notTaken[0]);
                cout<<type1<<'\n';
            } else cout<<type1<<'\n';
        } else {
            ll ind;
            cin>>ind;
            if(details[ind]->getRole()[0] == 'S') cout<<"0\n";
            else if(details[ind]->getRole()[0] == 'D') cout<<mid1<<'\n';
            else cout<<mid2<<'\n';
        }
    }
}