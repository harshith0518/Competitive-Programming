// https://www.hackerrank.com/contests/cs2810-lab-11/challenges/cs2810-lab11
#include<bits/stdc++.h>
using namespace std;
#define ll long long

class node {
    private:
        string roomId;
    public:
        node(string inp) {
            roomId = inp;
        }
        string getId() {
            return roomId;
        }
        void setRoomId(string newRoomId) {
            roomId = newRoomId;
        }
};


class roomPQ {
    private:
        vector<pair<ll,ll>> v;
        ll size;
    public:
        roomPQ() {
            size = 0;
        }

        void minPush(ll wt,ll ind) {
            v.emplace_back(-wt,ind);
            percolateUp(size++);
        }
        void maxPush(ll wt,ll ind) {
            v.emplace_back(wt,ind);
            percolateUp(size++);
        }
        void pop() {
            swap(v[0],v[size-1]);
            v.pop_back();
            size--;
            percolateDown(0);
        }

        const pair<ll,ll>& top() {
            return v[0];
        }

        const bool empty() {
            return size==0;
        }

        void percolateUp(ll ind) {
            ll par = (ind-1)/2;
            while(ind>0 && v[ind].first > v[par].first) {
                swap(v[ind],v[par]);
                ind = par;
            }
        }

        void percolateDown(ll ind) {
            while(2*ind+1<size) {
                ll lChild = 2*ind+1,rChild = lChild+1;
                if(rChild < size) {
                    if(v[lChild].first > v[rChild].first) swap(v[ind],v[lChild]),ind = lChild;
                    else swap(v[ind],v[rChild]),ind = rChild;
                } else if(v[ind].first < v[lChild].first) {
                    swap(v[ind],v[lChild]),ind = lChild;
                } else return;
            }
        }

};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n,m;
    cin>>n>>m;
    unordered_map<string,ll> rooms;
    vector<vector<ll>> v(n);
    vector<vector<ll>> weights(n);
    for(ll i=0;i<n;i++) {
        string s;
        cin>>s;
        rooms[s] = i;
    }
    for(ll i=0;i<m;i++) {
        string a,b;
        ll w;
        cin>>a>>b>>w;
        ll ind1 = rooms[a];
        ll ind2 = rooms[b];
        v[ind1].push_back(ind2);
        v[ind2].push_back(ind1);
        weights[ind1].push_back(w);
        weights[ind2].push_back(w);
    }
    roomPQ evens,odds;
    string start,end;
    cin>>start>>end;
    ll st = rooms[start],en = rooms[end];
    vector<ll> evenDist(n,INT_MAX),oddDist(n,INT_MAX);

    evenDist[st] = 0;
    oddDist[st] = 0;
    evens.minPush(0,st);
    // odds.minPush(0,st);

    while(!evens.empty() || !odds.empty()) {
        if(!evens.empty()) {
            ll cur = evens.top().second;
            ll wt = -evens.top().first;
            evens.pop();
            for(ll i=0;i<(ll)(v[cur].size());i++) {
                if(oddDist[v[cur][i]] > wt+weights[cur][i]) {
                    oddDist[v[cur][i]] = wt+weights[cur][i];
                    odds.minPush(oddDist[v[cur][i]],v[cur][i]);
                }
            }
        }
        if(!odds.empty()) {
            ll cur = odds.top().second;
            ll wt = -odds.top().first;
            odds.pop();
            for(ll i=0;i<(ll)(v[cur].size());i++) {
                if(evenDist[v[cur][i]] > wt+weights[cur][i]) {
                    evenDist[v[cur][i]] = wt+weights[cur][i];
                    evens.minPush(evenDist[v[cur][i]],v[cur][i]);
                }
            }
        }
    }

    if(evenDist[en] == INT_MAX) cout<<"-1\n";
    else cout<<evenDist[en]<<'\n';
}