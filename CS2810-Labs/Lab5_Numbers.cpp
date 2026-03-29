// https://www.hackerrank.com/contests/inheritance-1580620337/challenges/numbers-12

#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
#define mod (ll)1000000007
vector<ll> dp;

class Complex {
    private:
        ld p;
        ld q;
    public:
        Complex(ld new_p,ld new_q) {
            p = new_p;
            q = new_q;
        }
        Complex add(Complex &other) {
            return Complex(p+other.p,q+other.q);
        }
        Complex sub(Complex &other) {
            return Complex(p-other.p,q-other.q);
        }
        Complex mul(Complex &other) {
            return Complex(p*other.p-q*other.q,p*other.q+q*other.p);
        }
        void print() {
            cout<<fixed<<setprecision(3)<<p<<' '<<q<<'\n';
        }
};

class Rational {
    private:
        ll p;
        ll q;
        bool neg = false;
    public:
        Rational(ll new_p,ll new_q) {
            p = abs(new_p);
            q = abs(new_q);
            if(new_p*new_q < 0) neg = true;
        }

        ll gcd(ll a,ll b) {
            if(a%b == 0) return b;
            else if(b%a == 0) return a;
            if(a>b) return gcd(b,a%b);
            else return gcd(b,b%a);
        }
        void reduce() {
            ll gcd_val = gcd(p,q);
            p/=gcd_val;
            q/=gcd_val;
        }
        ll lcm(ll q1,ll q2) {
            return (q1*q2)/gcd(q1,q2);
        }
        Rational add(Rational& other) {
            if(neg ^ other.neg) return sub(other);
            reduce();
            other.reduce();
            ll lcm_den = lcm(q,other.q);
            Rational addition(p*lcm_den/q+other.p*lcm_den/other.q,lcm_den);
            addition.reduce();
            if(neg && other.neg) {
                addition.revNeg();
            }
            return addition;
        }
        Rational sub(Rational &other) {
            if(neg ^ other.neg) return add(other);
            reduce();
            other.reduce();
            ll lcm_den = lcm(q,other.q);
            Rational subtraction(p*lcm_den/q-other.p*lcm_den/other.q,lcm_den);
            subtraction.reduce();
            if(neg && other.neg) {
                subtraction.revNeg();
            }
            return subtraction;
        }
        Rational mult(Rational &other) {
            reduce();
            other.reduce();
            Rational val(p*other.p,q*other.q);
            val.reduce();
            if(neg^other.neg) {
                val.revNeg();
            }
            return val;
        }
        ld getVal() {
            return (ld)(neg?-p:p)/(ld)q;
        }
        void print() {
            cout<<fixed<<setprecision(3)<<getVal()<<'\n';
        }
        void print2() {
            cout<<(neg?-p:p)<<' '<<q<<'\n';
        }
        void revNeg() {
            neg = !neg;
        }
};

void sieveOfEratosthenes(ll n) {
    dp.resize(n+1,true);
    for(ll p = 2;p<=sqrt(n);p++) {
        if(dp[p]) {
            ll val = p*p;
            while(val<=n) {
                dp[val] = false;
                val+=p;
            }
        }
    }
}

class Number {
    public:
        ll getExp(ll x,ll n) {
            if(n == 0) return 1;
            else if(n%2 == 0) return getExp((x*x)%mod,n/2)%mod;
            return (x*getExp((x*x)%mod,n/2))%mod; 
        }

        bool checkPrime(int n) {
            return dp[n];
        }
        ll inverse(ll val) {
            return getExp(val,mod-2);
        }
};




int main() {
    sieveOfEratosthenes(1e6+5);
    int q;
    cin>>q;
    while(q--) {
        string type,func;
        cin>>type>>func;
        if(type == "complex") {
            ld p1,p2,q1,q2;
            cin>>p1>>q1>>p2>>q2;
            Complex c1(p1,q1),c2(p2,q2);
            if(func == "add") {
                c1.add(c2).print();
            } else if(func == "sub") {
                c1.sub(c2).print();
            } else { c1.mul(c2).print(); }
            // c1.print();
        } else if(type == "rational") {
            if(func == "reduce") {
                ll p,q;
                cin>>p>>q;
                Rational r(p,q);
                r.reduce();
                r.print2();
                continue;
            }
            ll p1,p2,q1,q2;
            cin>>p1>>q1>>p2>>q2;
            Rational r1(p1,q1),r2(p2,q2);
            if(func == "add") {
                r1.add(r2).print();
            } else if(func == "sub") {
                r1.sub(r2).print();
            } else {
                r1.mult(r2).print();
            }
        } else {
            Number num;
            ll p;
            cin>>p;
            if(func == "isprime") {
                cout<<(int)num.checkPrime(p)<<'\n';
            } else {
                cout<<num.inverse(p)<<'\n';
            }
        }
    }
}