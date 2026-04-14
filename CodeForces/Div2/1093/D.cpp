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



void solve() {
    int n;
    cin>>n;
    int p1,p2,p3;

    int l = 1,r = 2*n+1;
    while(r>l) {
        int mid = (l+r)/2;
        cout<<"? "<<mid<<' ';
        for(int i=1;i<=mid;i++) cout<<i<<' ';
        cout<<'\n';
        cout.flush();
        int p;
        cin>>p;
        if((mid-p)%2 == 0) l = mid+1;
        else r = mid;
    }

    p3 = l;
    l = 1,r = p3-1;
    while(r>l) {
        int mid = (l+r)/2;
        cout<<"? "<<mid+1<<' ';
        for(int i=1;i<=mid;i++) cout<<i<<' ';
        cout<<p3<<'\n';
        cout.flush();
        int p;
        cin>>p;
        if((mid+1-p)%2 == 0) l = mid+1;
        else r = mid;
    }
    p2 = l;
    l=1,r = p2-1;
    while(r>l) {
        int mid = (l+r)/2;
        cout<<"? "<<mid+2<<' ';
        for(int i=1;i<=mid;i++) cout<<i<<' ';
        cout<<p2<<' '<<p3<<'\n';
        cout.flush();
        int p;
        cin>>p;
        if((mid-p+2)%2 == 0) l = mid+1;
        else r = mid;
    }
    p1=l;

    cout<<"! "<<p1<<' '<<p2<<' '<<p3<<'\n';
    cout.flush();

}

int main()
{
    bool debug = false;
    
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