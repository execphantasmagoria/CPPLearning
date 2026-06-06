#include <iostream>
#include <vector>

using namespace std;

class GameEngine
{
    private:
        GameEngine() {}
        GameEngine(const GameEngine&) = delete;
        GameEngine& operator=(const GameEngine&) = delete;
        static GameEngine* instance;
    public:
        static GameEngine* GetInstance()
        {
            if (instance == nullptr)
            {
                instance = new GameEngine();
            }
            return instance;
        }
};

class Character;
class Enemy;
class Weapon;

class BaseClass
{

};

class Weapon : public BaseClass
{
    friend class EntityFactory;
    private:
        string name;
        int damage;

    public:
        Weapon(const string& weaponName, int weaponDamage) : damage(weaponDamage)
        {
            name = weaponName;
        }

        int getDamage() const
        {
            return damage;
        }

        string& getName()
        {
            return name;
        }
};

class Character : private BaseClass
{
    protected:
        string name;
        int hp, mp;
        Weapon weapon;
    
        Character() : hp(10), mp(5), weapon({"Fists", 5}) {}

        string& getName()
        {
            return name;
        }

        void setName(const string& newName)
        {
            name = newName;
        }

        int getHP() const
        {
            return hp;
        }

        void setHP(int health)
        {
            hp = health;
        }

        int getMP() const
        {
            return mp;
        }

        void setMP(int mana)
        {
            mp = mana;
        }

        void addHP(int amount)
        {
            hp += amount;
        }

        void addMP(int amount)
        {
            mp += amount;
        }

        int rollDamage() const
        {
            return weapon.getDamage() + (rand() % 10);
        }

        bool isAlive() const
        {
            return hp > 0;
        }

        void takeDamage(int damage)
        {
            hp -= damage;
            if (hp < 0) hp = 0;
        }
};

template <typename T>
class Player : public Character
{
    friend class EntityFactory;
    private:
        vector<T> inventory;
        Player()
        {
            name = "Player";
            hp = 10;
            mp = 5;
            weapon = {"Fists", 5};
        }

    public:
        void addToInventory(const T& item)
        {
            inventory.push_back(item);
        }

        void displayInventory() const
        {
            cout << "Inventory of " << name << ":" << endl;
            for (const auto& item : inventory)
            {
                cout << "- " << item << endl;
            }
        }

        void equipWeapon(const Weapon& newWeapon)
        {
            weapon = newWeapon;
        }

};

class Enemy : public Character
{
    friend class EntityFactory;
    private:
        Enemy()
        {
            name = "Enemy";
            hp = 20;
            mp = 0;
            weapon = {"Claws", 8};
        }
        int multiplier = 1;
    public:
        int rollDamage() const
        {
            return (weapon.getDamage() + rand() % 10) * multiplier;
        }
};

class EntityFactory
{
    public:
        Character* createCharacter(const string& type)
        {
            if (type == "Player")
            {
                return new Player<string>();
            }
            else if (type == "Enemy")
            {
                return new Enemy();
            }
            return nullptr;
        }
};

int main()
{
    Player<string>* player = static_cast<Player<string>*>(EntityFactory().createCharacter("Player"));
    Enemy* enemy = static_cast<Enemy*>(EntityFactory().createCharacter("Enemy"));
    Weapon* sword = new Weapon("Sword", 15);
    player->equipWeapon(*sword);
    player->addToInventory("Health Potion");
    player->displayInventory();
    return 0;
}