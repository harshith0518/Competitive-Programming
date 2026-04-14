#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
#define mod 1000000007
#define bb begin()
#define ee end()
#define rb rbegin()
#define re rend()
#define ff first
#define ss second
#define yes cout << "Yes\n"
#define no cout << "No\n"
// #define nodeptr node *
#define line cout << '\n'

ll cnt = 0;

void solve() {
    ll p,q;
    cin>>p>>q;
    // cout<<++cnt<<" -----START----\n";
    ll m;
    ll c = 2*q+p;
    for(ll n=1;n<=1e5;n++) {
        m = (c-n)/(2*n+1);
        if((c-n)%(2*n+1) == 0 && (n*(m+1) >= q && p>=(m-n))&& m>=n && (2*q+p) == (m+n+2*m*n)) {
            cout<<n<<' '<<m<<'\n';
            return;
        }
    }
    cout<<"-1\n";
    return;
}

int main()
{
    bool debug = false;
    // #ifndef ONLINE_JUDGE
    //     freopen("input.txt", "r", stdin);
    //     freopen("output.txt", "w", stdout);
    //     debug = true;
    // #endif
    
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll t = 1;
    cin >> t;
    while (t--)
    {
        if(debug) cout << "--------------DEBUG-------------\n";
        solve();
        if(debug) cout << "-------------END-------------\n";
    }
}