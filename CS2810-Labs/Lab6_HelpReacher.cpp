// https://www.hackerrank.com/contests/lab-6-ooaia/challenges/help-reacher
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define mod (ll)(1e9+7)


class CurrencySorter {
    public:

        ll partition(vector<ll> &v,ll l,ll r) {
            ll ind = l;
            for(ll i=l;i<r;i++) {
                if(v[i]<=v[r]) swap(v[i],v[ind++]);
            }
            swap(v[r],v[ind]);
            return ind;
        }
        void quicksort(vector<ll> &v,ll l,ll r) {
            if(l >= r) return;
            ll mid = partition(v,l,r);
            quicksort(v,l,mid-1);
            quicksort(v,mid+1,r);
        }
    
        void operator() (vector<ll> &v) {
            quicksort(v,0,(ll)v.size()-1);
            for(ll it:v) {
                cout<<it<<' ';
            }
            cout<<'\n';
        }
};


class sq2Mat {
    private:
        ll arr[2][2];
    public:
        sq2Mat() {
            arr[0][0] = 0;
            arr[0][1] = 0;
            arr[1][0] = 0;
            arr[1][1] = 0;
        }
        sq2Mat(ll a,ll b,ll c,ll d) {
            arr[0][0] = a;
            arr[0][1] = b;
            arr[1][0] = c;
            arr[1][1] = d;
        }
        sq2Mat(ll arr1[2][2]) {
            arr[0][0] = arr1[0][0];
            arr[0][1] = arr1[0][1];
            arr[1][0] = arr1[1][0];
            arr[1][1] = arr1[1][1];
        }
        sq2Mat operator*(sq2Mat &other) {
            ll res[2][2];
            res[0][0] = ((arr[0][0]*other.arr[0][0])%mod + (arr[0][1]*other.arr[1][0])%mod)%mod;
            res[0][1] = ((arr[0][0]*other.arr[0][1])%mod + (arr[0][1]*other.arr[1][1])%mod)%mod;
            res[1][0] = ((arr[1][0]*other.arr[0][0])%mod + (arr[1][1]*other.arr[1][0])%mod)%mod;
            res[1][1] = ((arr[1][0]*other.arr[0][1])%mod + (arr[1][1]*other.arr[1][1])%mod)%mod;
            return sq2Mat(res);
        }
        sq2Mat operator+(sq2Mat &other) {
            ll res[2][2];
            res[0][0] = (arr[0][0]+other.arr[0][0])%mod;
            res[1][0] = (arr[1][0]+other.arr[1][0])%mod;
            res[0][1] = (arr[0][1]+other.arr[0][1])%mod;
            res[1][1] = (arr[1][1]+other.arr[1][1])%mod;
            return res;
        }
        ll getVal() {
            return arr[0][1];
        }
};

class FibonacciGenerator {
    public:
        sq2Mat factor,ID,base;
        FibonacciGenerator() {
            factor = sq2Mat(1,1,1,0);
            base = sq2Mat(1,0,-1,1);
            ID = sq2Mat(1,0,0,1);
        }
        sq2Mat exp(sq2Mat mat,ll n) {
            if(n == 0) return ID;
            auto res = ID;
            while(n) {
                if(n&1) res = res*mat;
                mat = mat*mat;
                n>>=1;
            }
            return res;
        }
        ll operator()(ll n) {
            return (exp(factor,n)*base).getVal();
        }
};

class PrimeCalculator {
    private:
        vector<ll> primes;
    public:
        PrimeCalculator() {
            vector<bool> num(1e6+1,true);
            for(ll i=2;i<1e6+1;i++) {
                if(num[i]) {
                    primes.push_back(i);
                    ll ind = i*i;
                    while(ind<1e6+1) {
                        num[ind] = false;
                        ind+=i;
                    }
                }
            }
        }
        void primeCalc(ll l,ll r,bool sum = false) {
            vector<bool> num(r-l+1,true);
            ll sz = r-l+1;
            ll ind;
            num[0] = l!=1;
            for(ll prime:primes) {
                if(prime*prime > r) break;
                ind = (l + prime - 1) / prime * prime;
                if (ind == prime) ind = prime * 2;
                ind-=l;
                while(ind<sz) {
                    num[ind] = false;
                    ind+=prime;
                }
            }
            // cout<<"start ";
            if(sum) {
                ll ans = 0;
                for(ll i=0;i<sz;i++) {
                    if(num[i]) {
                        ans +=i+l;
                    }
                }
                cout<<ans<<'\n';
            } else {
                for(ll i=0;i<sz;i++) {
                    if(num[i]) {
                        cout<<i+l<<' ';
                    }
                }
                cout<<'\n';
            }
        }
};
class NumberAnalyzer {
    public:
        vector<ll> primesList;
        NumberAnalyzer() {
            vector<bool> nums(10005,true);
            nums[0] = false;
            nums[1] = false;
            for(ll i=2;i<10005;i++) {
                if(nums[i]) {
                    primesList.push_back(i);
                    ll ind = i;
                    ind*=i;
                    while(ind<10005) {
                        nums[ind] = false;
                        ind+=i;
                    }
                }
            }
        }
        bool isSquareFree(ll x) {
            for(ll prime:primesList) {
                if(x%prime == 0) {
                    ll cnt = 0;
                    while(x%prime == 0 && cnt<2) {
                        cnt++;
                        x/=prime;
                    }
                    if(cnt>=2) return false; 
                }
            }
            return true;
        }
        
        ll countDivisors(ll x) {
            ll prod = 1LL;
            ll cnt = 0;
            for(ll prime:primesList) {
                if(x%prime == 0) {
                    while(x%prime == 0) {
                        x/=prime;
                        cnt++;
                    }
                    prod = (prod*(1+cnt))%mod;
                    cnt = 0;
                }
            }
            if(x != 1) return (2*prod)%mod;
            return prod;
        }

        ll exp(ll x,ll n) {
            if(n == 0) return 1;
            ll res = 1;
            x%=mod;
            while(n) {
                if(n&1) res = (res*x)%mod;
                x = x*x%mod;
                n>>=1LL;
            }
            return res;
        }

        ll div(ll cnt,ll p) {
            return (cnt*(exp(p,mod-2)))%mod;
        }

        ll sumOfDivisors(ll x) {
            vector<pair<ll,ll>> primesPresent;
            ll cnt;
            for(ll prime:primesList) {
                if(x%prime == 0) {
                    cnt = 0;
                    while(x%prime == 0) {
                        x/=prime;
                        cnt++;
                    }
                    primesPresent.emplace_back(prime,cnt);
                }
            }

            ll sum = 1LL;
            if(x!=1) primesPresent.emplace_back(x,1);
            for(auto &it:primesPresent) {
                ll val = exp(it.first,it.second+1)-1;
                val = (val+mod)%mod;
                val = div(val,it.first-1);
                sum = (sum*val)%mod;
            }
            x = 1;
            for(auto it:primesPresent) {
                x = x*exp(it.first,it.second);
            }
            return sum;
        }
};


int main() {
    ll type;
    cin>>type;
    NumberAnalyzer numAn;
    CurrencySorter currSort;
    PrimeCalculator calc;
    FibonacciGenerator fibGen;
    switch(type) {
        case 4: {
            ll t;
            cin>>t;
            while(t--) {
                string inp;
                ll p;
                cin>>inp>>p;
                if(inp[0] == 'i') {
                    cout<<(numAn.isSquareFree(p)?"yes\n":"no\n");
                } else if (inp[0] == 'c') {
                    cout<<numAn.countDivisors(p)<<'\n';
                } else {
                    cout<<numAn.sumOfDivisors(p)<<'\n';
                }
            }
            break;
        } case 1: {
            ll t;
            cin>>t;
            while(t--) {
                ll n;
                cin>>n;
                vector<ll> v(n);
                for(ll i=0;i<n;i++) cin>>v[i];
                currSort(v);
            }
            break;
        } case 3: {
            ll t;
            cin>>t;
            while(t--) {
                string inp;
                ll l,r;
                cin>>inp>>l>>r;
                if(inp == "printPrimes") {
                    calc.primeCalc(l,r);
                } else {
                    calc.primeCalc(l,r,true);
                }
            }
            break;
        } default: {
            ll t;
            cin>>t;
            while(t--) {
                ll i;
                cin>>i;
                cout<<fibGen(i)<<'\n';
            }
        }
    }
}