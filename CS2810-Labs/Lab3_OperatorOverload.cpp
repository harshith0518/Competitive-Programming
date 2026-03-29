// https://www.hackerrank.com/contests/ooaia-lab-3/challenges/ooaia-lab-3

#include<bits/stdc++.h>
using namespace std;


class Graph {
    private:
        vector<vector<int>> adj;
    public:
        Graph() {}
        Graph(int n) {
            adj.resize(n);
        }
        bool find(int u,int v) const {
            for(auto &it:adj[u]) {
                if(it == v) return true;
            }
            return false;
        }
        void addEdge(int u,int v) {
            if(find(u,v)) return;
            adj[u].push_back(v);
            adj[v].push_back(u);
            return;
        }
        void copy(vector<vector<int>>&copy_adj) {
            adj = copy_adj;
        }

        void removeEdge(int u,int v) {
            int n = adj[u].size();
            for(int i=0;i<n;i++) {
                if(adj[u][i] == v) {
                    adj[u].erase(adj[u].begin()+i);
                    break;
                }
            }
            swap(u,v);
            n = adj[u].size();
            for(int i=0;i<n;i++) {
                if(adj[u][i] == v) {
                    adj[u].erase(adj[u].begin()+i);
                    break;
                }
            }
        }

        void isReachable(int u,int v) {
            if(u == v) {
                cout<<"Yes\n";
                return;
            }
            vector<bool> vis(adj.size(),false);
            queue<int> q;
            q.push(u);
            vis[u] = true;
            while(!q.empty()) {
                int cur = q.front();
                q.pop();
                for(auto &it:adj[cur]) {
                    if(it == v) {
                        cout<<"Yes\n";
                        return;
                    }
                    else if(!vis[it]) {
                        q.push(it);
                        vis[it] = true;
                    }
                }
            }
            cout<<"No\n";
            return;
        }

        Graph operator+(const Graph &other) {
            int n = max(adj.size(), other.adj.size());
            Graph res(n);
            for (int u = 0; u < (int)adj.size(); u++)
                for (int v : adj[u])
                    res.addEdge(u, v);
            for (int u = 0; u < (int)other.adj.size(); u++)
                for (int v : other.adj[u])
                    res.addEdge(u, v);
            return res;
        }

        Graph operator-(const Graph &other) {
            int n = max(adj.size(), other.adj.size());
            Graph res(n);

            int mn = min(adj.size(), other.adj.size());
            for (int u = 0; u < mn; u++)
                for (int v : adj[u])
                    if (v < mn && other.find(u, v))
                        res.addEdge(u, v);
            return res;
        }

        
        Graph operator!() {
            vector<vector<int>> new_adj(adj.size());
            for (int i = 0; i < (int)adj.size(); i++) {
                for (int j = i + 1; j < (int)adj.size(); j++) {
                    if (!find(i, j)) {
                        new_adj[i].push_back(j);
                        new_adj[j].push_back(i);
                    }
                }
            }
            Graph new_graph;
            new_graph.copy(new_adj);
            return new_graph;
        }

        ostream& print(ostream &out) {
            setRight();
            for(int i=0;i<(int)adj.size();i++) {
                out<<"Vertex "<<i<<':';
                for(auto it:adj[i]) {
                    out<<" "<<it;
                }
                out<<'\n';
            }
            return out;
        }
        void setRight() {
            for(int i=0;i<(int)adj.size();i++) {
                sort(adj[i].begin(),adj[i].end());
            }
        }
};

istream& operator >>(istream& in,Graph &graph) {
    int n,m;
    in>>n>>m;
    int u,v;
    vector<vector<int>> adj(n);
    for(int i=0;i<m;i++) {
        in>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    graph.copy(adj);
    graph.setRight();
    return in;
}

ostream& operator << (ostream &out,Graph &graph) {
    return graph.print(out);
}

int main() {
    string inp;
    Graph g1,g2;
    while(cin>>inp && inp !="end") {
        if(inp == "Graph") {
            cin>>g1;
        } else if (inp == "union") {
            cin>>inp;
            cin>>g2;
            g1 = g1+g2;
        } else if(inp == "intersection") {
            cin>>inp;
            cin>>g2;
            g1 = g1-g2;
        } else if(inp == "complement") {
            g1 = !g1;
        } else if(inp == "add_edge") {
            int u,v;
            cin>>u>>v;
            g1.addEdge(u,v);
        } else if(inp == "remove_edge") {
            int u,v;
            cin>>u>>v;
            g1.removeEdge  (u,v);
        } else if(inp == "isReachable") {
            int u,v;
            cin>>u>>v;
            g1.isReachable(u,v);
        } else cout<<g1;
    }
}