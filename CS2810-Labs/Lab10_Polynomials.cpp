// https://www.hackerrank.com/contests/ooaia-lab-10-1/challenges/ramanujan-and-polynomials

#include<bits/stdc++.h>
using namespace std;
#define fout cout<<fixed<<setprecision(6)

// solving for the Complex with float is enough to solve for all!!!
class Complex {
    private:
        double a;
        double b;
    public:
        Complex(double new_a,double new_b) {
            a = new_a;
            b = new_b;
        }
        Complex() {
            a = 0;
            b = 0;
        }
        Complex(int aa) {
            a = aa;
            b = 0;
        } 
        Complex(float aa) {
            a = aa;
            b = 0;
        }
        Complex(const Complex &other) {
            a = other.a;
            b= other.b;
        }
        void debug() {
            fout<<"("<<a<<"+i*"<<b<<")\n";
        }
        void print() {
            fout<<a<<' '<<b<<' ';
        }
        Complex operator+(const Complex &other) {
            return Complex(a+other.a,b+other.b);
        }
        Complex operator-(const Complex &other) {
            return Complex(a-other.a,b-other.b);
        }
        Complex operator*(const Complex &other) {
            return Complex(a*other.a-b*other.b,a*other.b+b*other.a);
        }
        Complex operator/(const float val) {
            return Complex(a/val,b/val);
        }
        int getInt() {
            return (int)a;
        }
        float getFloat() {
            return (float)a;
        }
        friend istream& operator>>(istream &in, Complex &c);
        friend ostream& operator<<(ostream &out,const Complex &c);
        friend Complex operator-(Complex &cur);
};

istream& operator>>(istream &in, Complex &c) {
    return in>>c.a>>c.b;
}
ostream& operator<<(ostream &out,const Complex &c) {
    return out<<"["<<c.a<<','<<c.b<<"], ";
}

string operator*(string &s,int &x) {
    string res = "";
    for(int i=1;i<=x;i++) {
        res = res+s;
    }
    return res;
}

Complex operator-(Complex &cur) {
    return Complex(-cur.a,-cur.b);
}

template<typename intLike> 
class PolyEval {
public:
    intLike operator()(vector<intLike> &v,int &x,intLike res) {
        int n = (int)v.size();
        int f = 1;

        for(int i=1;i<n;i++) {
            f*=x;
        }
        for(int i=n-1;i>=0;i--) {
            res = res+v[i]*f;
            // cout<<"--------"<<v[i]*f<<'\n';
            f/=x;
        }
        return res;
    }
};

template<typename intLike>
class PolyDifferentiation {
    public:
        vector<intLike> operator()(vector<intLike> &v) {
            int n = (int)v.size();
            vector<intLike> res;
            for(intLike i=1;i<n;i++) {
                res.push_back(v[i]*i);
            }
            return res;
        }
};

template<typename intLike> 
class PolyMult {
    public:
        vector<Complex> rev_rec(vector<intLike> &v) {
            int n = (int)v.size();
            cout<<"--------------calling rec of size "<<n<<'\n';
            if(n == 1) {
                cout<<"--------------ending rec of size"<<n<<'\n';
                return {v[0]};
            }
            vector<intLike> ve,vo;
            for(int i=0;i<n;i+=2) ve.push_back(v[i]);
            for(int i=1;i<n;i+=2) vo.push_back(v[i]);
            vector<Complex> resE = rec(ve);
            vector<Complex> resO = rec(vo);
            vector<Complex> res(n);
            Complex w;
            float angle = 2*M_PI/(float)n;
            for(int i=0;i<n/2;i++) {
                w = Complex(cos(angle*i),sin(angle*i));
                res[i] = resE[i]+w*resO[i];
                res[i+n] = resE[i]-w*resO[i];
            }
            for(int i=0;i<n;i++) cout<<res[i];
            cout<<'\n';
            cout<<"--------------ending rec of size"<<n<<'\n';
            return res;
        }
        vector<Complex> rec(vector<intLike> &v) {
            int n = (int)v.size();
            cout<<"--------------calling rec of size "<<n<<'\n';
            if(n == 1) {
                vector<Complex> res;
                res.push_back(Complex(v[0]));
                v[0] = -v[0];
                res.push_back(Complex(v[0]));
                v[0] = -v[0];
                for(auto it:res) cout<<it;
                cout<<'\n';
                cout<<"--------------ending rec of size"<<n<<'\n';
                return res;
            }
            vector<intLike> ve,vo;
            for(int i=0;i<n;i+=2) ve.push_back(v[i]);
            for(int i=1;i<n;i+=2) vo.push_back(v[i]);
            vector<Complex> resE = rec(ve);
            vector<Complex> resO = rec(vo);
            vector<Complex> res(2*n);
            Complex w;
            float angle = 2*M_PI/(float)(2*n);
            for(int i=0;i<n;i++) {
                w = Complex(cos(angle*i),sin(angle*i));
                res[i] = resE[i]+w*resO[i];
                res[i+n] = resE[i]-w*resO[i];
            }
            for(int i=0;i<2*n;i++) cout<<res[i];
            cout<<'\n';
            cout<<"--------------ending rec of size"<<n<<'\n';
            return res;
        }

        vector<Complex> operator()(vector<intLike> &v1,vector<intLike> &v2) {
            vector<Complex> A = rec(v1);
            vector<Complex> B = rec(v2);
            int n = (int)v1.size();
            vector<Complex> C;
            cout<<"the final C's : ";
            for(int i=0;i<n;i++) {
                C.push_back(A[i]*B[i]);
                cout<<C.back();
            }
            cout<<'\n';
            vector<Complex> c = PolyMult<Complex>().rev_rec(C);
            while(c.size()>C.size()) c.pop_back();
            for(int i=0;i<2*n;i++) c[i] = c[i]/(float)(2*n);
            return c;
        } 
};


int main() {
    #ifndef ONLINE_JUDGE
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    int q;
    cin>>q;
    while(q--) {
        int type;
        cin>>type;
        if(type == 1) {
            string dtype;
            cin>>dtype;
            if(dtype == "integer") {
                int n1,n2;
                cin>>n1;
                vector<int> v1(n1);
                for(int i=0;i<n1;i++) cin>>v1[i];
                cin>>n2;
                vector<int> v2(n2);
                int n11 = n1,n22 = n2;
                for(int i=0;i<n2;i++) cin>>v2[i];
                while(n1>n2) v2.push_back(0),n2++;
                while(n1<n2) v1.push_back(0),n1++;
                PolyMult<int> pMult;
                vector<Complex> res = pMult(v1,v2);
                for(int i=0;i<n11+n22-1;i++) {
                    cout<<res[i].getInt()<<' ';
                }
                cout<<'\n';
            } else if(dtype == "float") {
                int n1,n2;
                cin>>n1;
                vector<float> v1(n1);
                for(int i=0;i<n1;i++) cin>>v1[i];
                cin>>n2;
                vector<float> v2(n2);
                int n11 = n1,n22 = n2;
                for(int i=0;i<n2;i++) cin>>v2[i];
                while(n1>n2) v2.push_back(0),n2++;
                while(n1<n2) v1.push_back(0),n1++;
                PolyMult<float> pMult;
                vector<Complex> res = pMult(v1,v2);
                for(int i=0;i<n11+n22-1;i++) {
                    cout<<res[i].getFloat()<<' ';
                }
                cout<<'\n';
            } else if(dtype == "complex") {
                int n1,n2;
                cin>>n1;
                vector<Complex> v1(n1);
                for(int i=0;i<n1;i++) cin>>v1[i];
                cin>>n2;
                vector<Complex> v2(n2);
                int n11 = n1,n22 = n2;
                for(int i=0;i<n2;i++) cin>>v2[i];
                while(n1>n2) v2.push_back(0),n2++;
                while(n1<n2) v1.push_back(0),n1++;
                PolyMult<Complex> pMult;
                vector<Complex> res = pMult(v1,v2);
                for(int i=0;i<n11+n22-1;i++) {
                    res[i].print();
                }
                cout<<'\n';
            }
        } else if(type == 2) {
            string dtype;
            cin>>dtype;
            if(dtype == "integer") {
                int n,x;
                cin>>n;
                vector<int> v(n);
                for(int i=0;i<n;i++) {
                    cin>>v[i];
                }
                cin>>x;
                PolyEval<int> polyEval;
                cout<<polyEval(v,x,0);
            } else if(dtype == "float") {
                int n,x;
                cin>>n;
                vector<float> v(n);
                for(int i=0;i<n;i++) {
                    cin>>v[i];
                }
                cin>>x;
                PolyEval<float> polyEval;
                fout<<polyEval(v,x,0.0)<<'\n';
            } else if(dtype == "string") {
                int n,x;
                cin>>n;
                vector<string> v(n);
                for(int i=0;i<n;i++) {
                    cin>>v[i];
                }
                cin>>x;
                PolyEval<string> polyEval;
                cout<<polyEval(v,x,"")<<'\n';
            }
        } else if(type == 3) {
            string dtype;
            cin>>dtype;
            if(dtype == "integer") {
                int n;
                cin>>n;
                vector<int> v(n);
                for(int i=0;i<n;i++) {
                    cin>>v[i];
                }
                PolyDifferentiation<int> pMult;
                vector<int> res = pMult(v);
                for(int &val:res) cout<<val<<' ';
                cout<<'\n';
            } else if(dtype == "float") {
                int n;
                cin>>n;
                vector<float> v(n);
                for(int i=0;i<n;i++) {
                    cin>>v[i];
                } 
                PolyDifferentiation<float> pMult;
                vector<float> res = pMult(v);
                for(float &val:res) fout<<val<<' ';
                cout<<'\n';
            }
        }
    }
}