#include<iostream>
#include<stdlib.h>
#include<vector>
using namespace std;

class Player{
    private:
        int score;
        string name;
    public:
        const string& getName() const
        {
            return name;
        }
        int getScore() const
        {
            return score;
        }
        Player(){
            score = 0;
            name = "Player" + to_string(rand() % 100);
        }
};

template <typename T>
class List{
    private:
        vector<T> players;
    public:
        void addPlayer(const T& player){
            players.push_back(player);
        }
        void operator+=(const T& player){
            addPlayer(player);
        }
        friend std::ostream& operator<<(std::ostream& os, const List<T>& list){
            for(const auto& player : list.players){
                os << "Name: " << player.getName() << ", Score: " << player.getScore() << endl;
            }
            return os;
        }
        void displayPlayers(){
            for(const auto& player : players){
                cout << "Name: " << player.getName() << ", Score: " << player.getScore() << endl;
            }
        }
};

template <typename T>
T Add(T a, T b){
    return a + b;
}

int main() {
    List<Player> playerlist;
    for(int i = 0; i < 5; i++){
        Player player;
        playerlist += player;
    }
    cout << playerlist << endl;
    return 0;
}