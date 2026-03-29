// https://www.hackerrank.com/contests/ooaia-lab-7/challenges/data-manipulation-challenge
#include<bits/stdc++.h>
using namespace std;
#define ll long long

class Comparator {
    private:
        bool asc;
    public:
        Comparator(bool isAsc) {
            asc = isAsc;
        }
        bool operator()(ll a,ll b) {
            return asc?a<b:a>b;
        }
};


class Board {
    private:
        vector<vector<ll>> arr;
        ll n;
    public:
        void operator()(ll sz) {
            n = sz;
            arr = vector<vector<ll>>();
            arr.resize(n,vector<ll>(n));
            for(ll i=0;i<n;i++) {
                for(ll j=0;j<n;j++) {
                    cin>>arr[i][j];
                }
            }
        }
        void sortRows(Comparator comp) {
            for(vector<ll> &row:arr) sort(row.begin(),row.end(),comp);
        }
        ll countInversions() {
            vector<ll> v;
            for(auto &it:arr) {
                for(auto &val:it) v.push_back(val);
            }
            return countInversions(v,0,(int)v.size()-1);
        }   
        
        ll countInversions(vector<ll> &v,ll st,ll en) {
            if(st == en) return 0;
            ll mid = (st+en)/2;
            ll l = countInversions(v,st,mid);
            ll r = countInversions(v,mid+1,en);
            ll ii = st,jj = mid+1;
            vector<ll> temp;
            ll cnt = 0;
            while(ii <= mid && jj<=en) {
                if(v[ii]>v[jj]) cnt+=(mid-ii+1),temp.push_back(v[jj++]);
                else temp.push_back(v[ii++]);
            }
            while(jj<=en) temp.push_back(v[jj++]);
            while(ii<=mid) temp.push_back(v[ii++]);
            ii = st;
            for(auto &it:temp) {
                v[ii++] = it;
            }
            return l+r+cnt;
        }
        void display() {
            for(vector<ll> &row:arr) {
                for(ll &val:row) cout<<val<<' ';
                cout<<'\n';
            }
        }

};


class PollComparator {
    private:
        bool byX;
    public:
        void set(bool vl) {
            byX = vl;
        }
        bool operator()(pair<ll,ll>&a,pair<ll,ll>&b) {
            if(byX) {
                if(a.first != b.first) return a.first<b.first;
                else return a.second < b.second;
            }
            if(a.second != b.second) return a.second < b.second;
            return a.first < b.first;
        }
};

ostream& operator <<(ostream& out,const pair<ll,ll> &p) {
    return out<<p.first<<' '<<p.second;
}

bool operator ==(pair<int,int> &l,pair<int,int> &r) {
    return l.first == r.first && l.second == r.second;
}

class ClosestPair {
    private:
        vector<pair<ll,ll>> v;
        PollComparator xCmp;
        PollComparator yCmp;
    public:
        vector<pair<ll,ll>> v_cpy;
        ClosestPair() {
            xCmp.set(true);
            yCmp.set(false);
        }
        void operator()(ll n) {
            v = vector<pair<ll,ll>>();
            ll p,q;
            while(n--) {
                cin>>p>>q;
                v.emplace_back(p,q);
            }
            v_cpy = v;
        }

        void merge(vector<pair<ll,ll>>&arr,ll l,ll r,PollComparator &ptCmp) {
            vector<pair<ll,ll>> tmp;
            ll mid = (l+r)/2;
            ll i = l;
            ll j = mid+1;
            while(i<=mid && j<=r) {
                if(ptCmp(arr[i],arr[j])) {
                    tmp.push_back(arr[i++]);
                } else tmp.push_back(arr[j++]);
            }
            while(i<=mid) {
                tmp.push_back(arr[i++]);
            }
            while(j<=r) {
                tmp.push_back(arr[j++]);
            }

            for(ll ii=l;ii<=r;ii++) {
                arr[ii] = tmp[ii-l];
            }
        }

        void mergeSort(vector<pair<ll,ll>>&arr,PollComparator &ptCmp) {
            mergeSort(arr,0,(ll)arr.size()-1,ptCmp);
        }

        void mergeSort(vector<pair<ll,ll>>&arr,ll l,ll r,PollComparator &ptCmp) {
            if(l >= r) return;
            ll mid = (l+r)/2;
            mergeSort(arr,l,mid,ptCmp);
            mergeSort(arr,mid+1,r,ptCmp);
            merge(arr,l,r,ptCmp);
        }

        ll square(ll val) {
            return val*val;
        }
        ll sqDistance(pair<ll,ll> &a,pair<ll,ll> &b) {
            return (square(a.first-b.first)+square(a.second-b.second));
        }

        vector<pair<ll,ll>> findPair() {
            mergeSort(v,xCmp);
            return findPair(0,(ll)v.size()-1);
        }
        vector<pair<ll,ll>> findPair(ll l,ll r) {
            if(r-l == 1) {
                return {v[l],v[l+1]};
            } else if(r-l == 2) {
                ll d02 = sqDistance(v[l],v[2+l]);
                ll d12 = sqDistance(v[2+l],v[1+l]);
                if(sqDistance(v[l],v[1+l]) < min(d02,d12)) {
                    return {v[l],v[l+1]};
                }
                else if(d12 < d02) {
                    return {v[l+1],v[l+2]};
                }
                return {v[l],v[l+2]};
            }
            ll mid = (l+r)/2;
            vector<pair<ll,ll>> left = findPair(l,mid);
            vector<pair<ll,ll>> right = findPair(mid+1,r);
            ll left_d = sqDistance(left[0],left[1]);
            ll right_d = sqDistance(right[0],right[1]);
            ll delta = left_d;
            vector<pair<ll,ll>> res = left;
            if(delta > right_d) delta = right_d,res = right;
            vector<pair<ll,ll>> filter;

            for(ll i=l;i<=r;i++) {
                if(square(v[i].first-v[mid].first)<=(delta)) filter.push_back(v[i]);
            }
            ll sz = (ll)filter.size();
            mergeSort(filter,yCmp);
            for(ll i=0;i<sz;i++) {
                for(ll ind = i+1;ind<=min(sz-1,i+15);ind++) {
                    ll dist = sqDistance(filter[i],filter[ind]);
                    if(delta > dist) {
                        delta = dist;
                        if(xCmp(filter[i],filter[ind])) {
                            res[0] = filter[i];
                            res[1] = filter[ind];
                        } else {
                            res[0] = filter[ind];
                            res[1] = filter[i];
                        }
                    } 
                }
            }
            return res;
        }

        void print() {
            for(pair<ll,ll> &it:v) {
                cout<<"("<<it.first<<','<<it.second<<") ,";
            } cout<<'\n';
        }

};



int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    string inp;
    ClosestPair clPair;
    Board board;
    while(cin>>inp && inp!="END") {
        if(inp == "CLOSEST_2D") {
            ll n;
            cin>>n;
            clPair(n);
            vector<pair<ll,ll>> res = clPair.findPair();
            for(auto &it:clPair.v_cpy) {
                if(it == res[0]) {cout<<res[0]<<' '<<res[1]<<'\n';break;}
                else if(it == res[1]) {cout<<res[1]<<' '<<res[0]<<'\n';break;}
            }
        } else if(inp == "CREATE_2D"){
            ll n;
            cin>>n;
            board(n);
        } else if(inp == "INVERSION_2D") {
            cout<<board.countInversions()<<'\n';
            // cout<<"---> Inversion incomplete\n";
        } else if(inp == "DISPLAY_2D") {
            board.display();
        } else {
            cin>>inp;
            Comparator cmp(inp[0] == 'a');
            board.sortRows(cmp);
        }
    }
}