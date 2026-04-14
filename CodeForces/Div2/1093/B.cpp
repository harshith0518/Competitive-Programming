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

ll m,t;

ll get(ll v) {
    return (v+t)%m;
}



void solve() {
    ll n;
    cin>>n>>m;

    vector<ll> a(n);
    for(int i=0;i<n;i++) cin>>a[i];

    int same = 1;
    for(int i=1;i<n;i++) {
        if(a[i] == a[i-1]) same++;
        else same = 1;
        if(same>=m) {cout<<"NO\n";return;}
    }
    cout<<"YES\n";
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