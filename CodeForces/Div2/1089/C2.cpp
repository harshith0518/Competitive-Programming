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

vector<ll> primes;


void solve() {
    int n;
    cin>>n;
    vector<ll> a(n),b(n);
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<n;i++) cin>>b[i];

    vector<ll> vals(n);
    vals[0] = lcm(a[0],gcd(a[0],a[1]));
    vals[n-1] = lcm(a[n-1],gcd(a[n-1],a[n-2]));

    for(int i=1;i<n-1;i++) vals[i] = lcm(a[i],lcm(gcd(a[i],a[i-1]),gcd(a[i],a[i+1])));

    vector<vector<int>> dp(n,vector<int>(21,0));
    vector<bool> done(n,false);

    int cnt = 0;
    for(int i=0;i<n;i++) {
        if(vals[i]>a[i]) done[i] = true;
        else if(vals[i] == a[i] && b[i] <= vals[i]) done[i] = true;
        else if(a[i]>vals[i] && b[i]<vals[i]) done[i] = true;
    }

    for(int i=0;i<n;i++) {
        int best = 0;
        if(i) {
            for(int ind=0;ind<21;ind++) {
                if(gcd(a[i],a[i-1]) == gcd(a[i],primes[ind]*a[i-1])) best = max(best,dp[i-1][ind]);
            }
        }

        if(done[i]) {
            dp[i][0] =best;
            continue;
        } else if(a[i]>vals[i] && b[i]>=vals[i]) {
            dp[i][0] = best+1;
            continue;
        }

        for(int bef=0;bef<21;bef++) {
            for(int aft=0;aft<21;aft++) {
                if(primes[aft]*a[i] >b[i]) break;
                else if(i>0 && gcd(a[i],a[i-1]) != gcd(primes[aft]*a[i],a[i-1])) break;
                int val = 0;
                if(i>0 && gcd(a[i],a[i-1]) == gcd(primes[aft]*a[i],primes[bef]*a[i-1])) val = max(val,dp[i-1][bef]);
                dp[i][aft] = max(dp[i][aft],val+(aft>0));
            }
        }
    }

    cout<<*max_element(dp[n-1].bb,dp[n-1].ee)<<'\n';
}

signed main()
{
    primes = {1,2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59,61,67,71 };
    bool debug = false;
    #ifndef ONLINE_JUDGE
        // freopen("input.txt", "r", stdin);
        // freopen("output.txt", "w", stdout);
        // debug = true;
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