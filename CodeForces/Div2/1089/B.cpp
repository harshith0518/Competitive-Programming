#include<bits/stdc++.h>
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


long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long long lcm(long long a, long long b) {
    return (a / gcd(a, b)) * b; // avoid overflow
}



void solve() {
    int n;
    cin>>n;
    int v;
    int ans = 0;
    for(int i=1;i<=n;i++) {
        cin>>v;
        if(i>=v) ans++; 
    }
    cout<<ans<<'\n';
}

int main()
{
    bool debug = false;
    #ifndef ONLINE_JUDGE
        // freopen("input.txt", "r", stdin);
        // freopen("output.txt", "w", stdout);
        debug = true;
    #endif
    
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll t = 1;
    cin >> t;
    while (t--)
    {
        if(debug) cout << "-->DEBUG<--\n";
        solve();
        if(debug) cout << "-->END<--\n";
    }
}