#include<bits/stdc++.h>
using namespace std;


class Artiste {
    private:
        int id;
        string fname;
        string lname;
        int salary;
    public:
        Artiste(int new_id,string new_fname,string new_lname,int new_salary) {
            id = new_id;
            fname = new_fname;
            lname = new_lname;
            salary = new_salary;
        }
        string getFname() {
            return fname;
        }
        string getLname() {
            return lname;
        }
        int getId() {
            return id;
        }
        int getSalary() {
            return salary;
        }
        void setSalary(int new_salary) {
            salary = new_salary;
        }
        virtual void display() = 0; // why ?
};


class Actor:public Artiste {
    private:
        int filmsActed;
        int hitFilms;
    public:
        Actor(int id,string new_fname,string new_lname,int new_salary,int new_filmsActed,int new_hitFilms):Artiste(id,new_fname,new_lname,new_salary) {
            filmsActed = new_filmsActed;
            hitFilms = new_hitFilms;
        }
        
        void display() {
            cout<<"Actor : "<<getFname()<<' '<<getLname()<<'\n';
        }
};

class Director:public Artiste {
    private:
        int filmsDirected;
    public:
        Director(int id,string new_fname,string new_lname,int new_salary,int new_filmsDirected):Artiste(id,new_fname,new_lname,new_salary) {
            filmsDirected = new_filmsDirected;
        }
        void display() {
            cout<<"Director : "<<getFname()<<' '<<getLname()<<'\n';
        }
};

class Movie {
    private:
        int movieId;
        string name;
        Director *director;
        vector<Actor*> actorsList;
        int collection;
        int cost = -1;
        int profit = -1;
    public:
        Movie(Director *new_dir,vector<Actor*> new_actorsList,int new_id,string new_name,int new_collection) {
            director = new_dir;
            actorsList = new_actorsList;
            movieId = new_id;
            name = new_name;
            collection = new_collection;
        }
        int getProfit() {
            return profit;
        }
        void printProfit() {
            cout<<name<<" has profit "<<profit<<'\n';
        }
        void display() {
            cout<<"Movie: "<<name<<'\n';
            cout<<"  budget : "<<cost<<'\n';
            cout<<"  collection : "<<collection<<'\n';            
            cout<<"  directed by "<<director->getFname()<<'\n';
            cout<<"  starring :\n";
            for(auto &it:actorsList) {
                cout<<"    "<<it->getFname()<<'\n';
            }
        }
};

int main() {
    vector<Artiste*> allActors;
    vector<Artiste*> allDirectors;
    vector<Movie*> allMovies;

    string inp;
    int actor_count = 0;
    int director_count = 0;
    int movie_count = 0;
    while(cin>>inp && inp!="END") {
        int salary;
        string fname,lname;
        cin>>fname>>lname>>salary;
        if(inp == "actor") {
            int n_acted,n_hits;
            cin>>n_acted>>n_hits;
            allActors.push_back(new Actor(actor_count,fname,lname,salary,n_acted,n_hits));
            actor_count++;
        } else if (inp == "director"){
            int n_dir;
            cin>>n_dir;
            allDirectors.push_back(new Director(director_count,fname,lname,salary,n_dir));
            director_count++;
        }
    }

    while(cin>>inp && inp!="END") {
        // string name;
        int dir_id,collection,n_actors;
        cin>>dir_id>>collection>>n_actors;
        vector<Actor*> actors;
        while(n_actors--) {
            int actor_id;
            cin>>actor_id;
            actors.push_back(dynamic_cast<Actor*>(allActors[actor_id]));
        }
        allMovies.push_back(new Movie(dynamic_cast<Director*>(allDirectors[dir_id]),actors,movie_count,inp,collection));
        movie_count++;
    }

    for(auto it:allActors) {
        it->display();
    }
    for(auto it:allDirectors) {
        it->display();
    }
    for(auto it:allMovies) {
        it->display();
    }
}