// https://www.hackerrank.com/contests/cs2810-lab-14/challenges/fantastic-beasts-and-paths-to-find-them/problem

#include<bits/stdc++.h>
using namespace std;
#define ld long double


ld dist(pair<ld,ld> &a,pair<ld,ld> &b) {
    return sqrtl(pow(a.first-b.first,2)+pow(a.second-b.second,2));
}


class Shape {
    protected:
        string name;
        pair<ld,ld> center;
        ld radius;
    public:
        bool isShared(Shape* other) {
            dist(other->center,center) <= radius+other->radius;
        }
        string getName() {
            return name;
        }
        virtual istream& takeInp(istream& in) = 0;
};

class Rectangle: protected Shape{
    private:
        vector<pair<ld,ld>> pts;
    public:

        void setCircum() {
            for(int i=0;i<4;i++) {
                center.first+=pts[i].first;
                center.second+=pts[i].second;
            }
            center.first/=4;
            center.second/=4;
            radius = dist(center,pts[0]);
        }

        istream& takeInp(istream& in) {
            pts.resize(4);
            in>>name;
            for(int i=0;i<4;i++) in>>pts[i].first>>pts[i].second;
            setCircum();
            return in;
        }
};


class Triangle: protected Shape {
    private:
        vector<pair<ld,ld>> pts;
    public:

        void setCircum() {
            for(int i=0;i<3;i++) {
                center.first+=pts[i].first;
                center.second+=pts[i].second;
            }
            center.first/=3;
            center.second/=3;
            radius = dist(center,pts[0]);
        }

        istream& takeInp(istream& in) {
            pts.resize(3);
            in>>name;
            for(int i=0;i<3;i++) in>>pts[i].first>>pts[i].second;
            setCircum();
            return in;
        }
};


class Circle :protected Shape{
    public:

        istream& takeInp(istream& in) {
            in>>center.first>>center.second;
            in>>radius;
            return in;
        }
};


istream& operator>>(istream &in,Shape *shape) {
    return shape->takeInp(in);
}


int main() {
    int n;
    cin>>n;
    vector<Shape*> v(n,nullptr);

    for(int i=0;i<n;i++) cin>>v[i];

    vector<vector<bool>> mp(n);

    for(int i=0;i<n;i++) {
        for(int j=0;j<i;j++) {
            if(v[i]->isShared(v[j])) mp[i].push_back(j),mp[j].push_back(i); 
        }
    }

    
}