#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

void solve() {
    ll n, m;
    cin >> n >> m;
    vector<ll> a(n);
    for (ll i = 0; i < n; i++) cin >> a[i];

    // If n < m, at most n < m distinct bad values  can't cover all m residues
    if (n < m) {
        cout << "YES\n";
        return;
    }

    // Compute bad W-values: (m - (a[i] + (i+1)) % m) % m
    vector<ll> bad(n);
    for (ll i = 0; i < n; i++) {
        bad[i] = (m - (a[i] + (i + 1)) % m) % m;
    }

    // Check if all m residues {0, ..., m-1} are covered
    sort(bad.begin(), bad.end());
    bad.erase(unique(bad.begin(), bad.end()), bad.end());

    cout << ((ll)bad.size() == m ? "NO" : "YES") << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) solve();
}