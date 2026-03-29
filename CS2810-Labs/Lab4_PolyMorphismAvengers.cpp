// https://www.hackerrank.com/contests/ooaia-lab4/challenges/avengers-battle-simulation

#include<bits/stdc++.h>
using namespace std;

class QNS {
    private:
        int powerLevel;
        int durability;
        int energyStorage;
        int heatLevel;
    public:
        QNS(int pl,int d,int es,int hl) {
            powerLevel = pl;
            balancePower();
            durability = d;
            energyStorage = es;
            heatLevel = hl;
        }
        QNS(const QNS &other) {
            powerLevel = other.powerLevel;
            balancePower();
            durability = other.durability;
            energyStorage = other.energyStorage;
            heatLevel = other.heatLevel;
        }
        QNS() {
            powerLevel = 1000;
            durability = 500;
            energyStorage = 300;
            heatLevel = 0;
        }
        istream& takeInput(istream &in) {
            in>>powerLevel>>durability>>energyStorage>>heatLevel;
            return in;
        }
        bool isDestroyed() {
            return durability<=0;
        }
        bool isOverheat() {
            return heatLevel>500;
        }
        void balancePower() {
            powerLevel = min(5000,powerLevel);
        }
        QNS operator +(const QNS &other) {
            powerLevel += other.energyStorage;
            balancePower();
            durability += other.durability;
            energyStorage += other.powerLevel;
            return *this;
        }
        QNS operator -(int n) {
            durability-=n;
            energyStorage+=n;
            heatLevel+=n;
            return *this;
        }

        QNS operator *(int n) {
            powerLevel+=((powerLevel*n)/100);
            balancePower();
            energyStorage+=5*n;
            heatLevel+=n;
            return *this;
        }

        QNS operator /(int n) {
            durability+=n;
            heatLevel = max(0,heatLevel-n);
            return *this;
        }
        bool operator ==(const QNS &other) {
            return (powerLevel == other.powerLevel) && (durability == other.durability);
        }
        bool operator <(const QNS &other) {
            return (powerLevel+durability < other.powerLevel+other.durability);
        }

        void boostPower(int n) {
            *this*n;
        }
        void boostPower(QNS other) {
            *this+other;
        }

        int getPowerLevel() {
            return powerLevel;
        }
        int getDurability() {
            return durability;
        }
        void setDurability(int new_durability) {
            durability = new_durability;
        }
        void repairSuit(int x) {
            *this/x;
        }
        void printData() {
            cout<<powerLevel<<' '<<durability<<' '<<energyStorage<<' '<<heatLevel<<'\n';
        }
        void getAttack(int x) {
            *this-x;
        }
};

istream& operator >>(istream& in,QNS &suit) {
    return suit.takeInput(in);
}

class Avenger {
    private:
        string name;
        QNS suit;
        int attackStrength;
    public:
        Avenger(string new_name,QNS new_suit,int strength) {
            name = new_name;
            suit = new_suit;
            attackStrength = strength;
        }
        Avenger() { }
        istream& takeInput(istream &in) {
            in>>name>>attackStrength;
            return in;
        }
        void assignSuit(QNS &new_suit) {
            suit = new_suit;
        }
        void attack(Avenger &enemy) {
            enemy.suit-attackStrength;
        }
        void upgradeSuit(QNS &other_suit) {
            suit = suit+other_suit;
            other_suit.setDurability(0);
        }
        void repair(int x) {
            suit.repairSuit(x);
        }
        void printStatus() {
            cout<<name<<' ';
            suit.printData();
        }
        int getScore() {
            return suit.getDurability()+suit.getPowerLevel();
        }
        string getName() {
            return name;
        }
        void boostPower(int x) {
            suit.boostPower(x);
        }
        void boostPower(QNS& other) {
            suit.boostPower(other);
        }
        bool isOverheat() {
            return suit.isOverheat();
        }
        bool isDestroyed() {
            return suit.isDestroyed();
        }
        bool inBattle() {
            return !suit.isDestroyed();
        }
};

istream& operator >>(istream& in,Avenger& person) {
    return person.takeInput(in);
}

class Battle {
    private:
        vector<Avenger> heroes;
        vector<Avenger> villains;
        vector<string> battleLog;
    public:
        void startBattle() {
        }
        void printBattleLog() {
            for(string &it:battleLog) {
                cout<<it<<'\n';
            }
        }
        int Result() {
            int heroVal = 0,villainVal = 0;
            for(auto &it:heroes) {
                if(it.inBattle()) heroVal+=it.getScore();
            }
            for(auto &it:villains) {
                if(it.inBattle()) villainVal+=it.getScore();
            }
            if(heroVal>villainVal) return 1;
            else if(heroVal == villainVal) return 0;
            return -1;
        }
        void pushLog(string str) {
            battleLog.push_back(str);
        }
        void pushHero(Avenger &some) {
            heroes.push_back(some);
        }
        void pushVillain(Avenger &some) {
            villains.push_back(some);
        }

        Avenger& findAvenger(string name) {
            for(Avenger &it:heroes) {
                if(it.getName() == name) return it;
            }
            for(Avenger &it:villains) {
                if(it.getName() == name) return it;
            }
            return heroes[0];
        }

        void attack(string name1,string name2) {
            Avenger &hero = findAvenger(name1);
            Avenger &villain = findAvenger(name2);
            if(hero.isDestroyed() || hero.isOverheat() || villain.isDestroyed()) return;
            hero.attack(villain);
            pushLog(name1+" attacks "+name2);
            if(villain.isDestroyed()) {
                pushLog(name2+" suit destroyed");
            } else if(villain.isOverheat()) {
                pushLog(name2+" suit overheated");
            }
        }
};


int main() {

    int n,m,k;
    cin>>k>>n>>m;
    vector<QNS> suits;
    QNS suit;
    Battle battle;
    size_t cnt = 0;
    while(k--) {
        cin>>suit;
        suits.push_back(suit);
    }
    Avenger some;
    while(n--) {
        cin>>some;
        if(cnt != suits.size()) {
            some.assignSuit(suits[cnt++]);
            battle.pushHero(some);
        } else {
            cout<<some.getName()<<" is out of fight\n";
        }
    }
    while(m-- ) {
        cin>>some;
        if(cnt != suits.size()) {
            some.assignSuit(suits[cnt++]);
            battle.pushVillain(some);
        } else {
            cout<<some.getName()<<" is out of fight\n";
        }
    }

    string inp;
    while(cin>>inp && inp !="End") {
        if(inp == "BattleBegin") {
            battle.startBattle();
        } else if (inp == "Attack") {
            string n1,n2;
            cin>>n1>>n2;
            battle.attack(n1,n2);
        } else if (inp == "Repair") {
            string name;
            int x;
            cin>>name>>x;
            battle.findAvenger(name).repair(x);
            battle.pushLog(name+" repaired");
        } else if (inp == "BoostPowerByFactor") {
            string name;
            int x;
            cin>>name>>x;
            battle.findAvenger(name).boostPower(x);
            battle.pushLog(name+" boosted");
            if(battle.findAvenger(name).isOverheat()) {
                battle.pushLog(name + " suit overheated");
            }
        } else if(inp == "BoostPower") {
            string name;
            cin>>name>>suit;
            battle.findAvenger(name).boostPower(suit);
            battle.pushLog(name+" boosted");
            if(battle.findAvenger(name).isOverheat()) {
                battle.pushLog(name + " suit overheated");
            }
        } else if(inp == "AvengerStatus") {
            string name;
            cin>>name;
            battle.findAvenger(name).printStatus();
        } else if(inp == "Upgrade") {
            string name;
            cin>>name;
            if(cnt != suits.size()) {
                battle.findAvenger(name).upgradeSuit(suits[cnt++]);battle.pushLog(name+" upgraded");
            } else battle.pushLog(name+" upgrade Fail");
        } else if (inp == "PrintBattleLog") {
            battle.printBattleLog();
        } else if(inp == "BattleStatus") {
            switch(battle.Result()) {
                case 1: { cout<<"heroes are winning\n";break; }
                case 0: { cout<<"tie\n";break;}
                default: {cout<<"enemies are winning\n";break; }
            }
        }
    }
}