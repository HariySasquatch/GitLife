#include <iostream>
#include <string>
#include <vector>
/*
 --- GitLife Ver 0.7 ---
- Contains:
    - Character Creation (limited to name rn)
    - Event addition and randomization
    - main aging loop
    - LifePoint system
- Needs:
    - Jobs
    - More events
    - more stuff to do in general like maybe recreational stuff, or owning things to increase life points
    - make it so that certain events can only be encountered later in life
    - anything else tbh
*/
using namespace std;


// these are jobs I think
enum class Title {
    None,
    Student,
    Teacher,
    Police,
    Fire_Fighter,
    Nurse,
    Doctor,
    Streamer,
};


struct LifeChoice {
    string scenario;
    string outcome;
    int lifePoints=0;
    double wealth=0.0;
    int health=0;
};


struct LifeEvent {
    string title;
    vector<LifeChoice> choices;
};


class Person {
private:
    //Person has
    string name;
    int age;
    double wealth;
    int health;
    int lifePoints;
    bool alive;
    Title activetitle;
    vector<Title> earnedtitle;

public:
    Person(string startName, int startAge, double startWealth, int startLifePoints=25) :
    name(move(startName)), age(startAge), wealth(startWealth), health(100), lifePoints(startLifePoints),  alive(true),activetitle(Title::None) {}

    string getName() const {return name;}
    int getAge() const{return age;}
    double getWealth() const{return wealth;}
    int getHealth() const{return health;}
    int getLifePoints() const{return lifePoints;}
    bool isAlive() const{return alive;}

    void ChangeTitle(Title newtitle) {
        activetitle = newtitle;
    }

    void ageOneYear() {
        ++age;
        }

    void applyChoice(const LifeChoice& choice) {
        lifePoints += choice.lifePoints;
        wealth += choice.wealth;
        health += choice.health;

        if (health <= 0) {
            health = 0;
            alive = false;
        }
    }
};



// Here is where to add more events
vector<LifeEvent> createEvents() {
    vector<LifeEvent> pool;

    pool.push_back({
        "Got Punched",
        {
            {"Hit Back", "You throw a punch back.", 2, 0.0, -10},
            {"Forgive", "You walk away calmly.", 4, 0.0, 0},
            {"Call the Police", "Officers file a report, but nothing happens.", 1, 0.0, -3}
        }
    });

    pool.push_back({
        "Found an Old Wallet",
        {
            {"Return It", "You locate the person's wallet, he gives you 25 dollars!", 6, 25.0, 0},
            {"Keep the Cash", "You steal the wallet and recieve an 75 dollars!.", -4, 75.0, 0}
        }
    });

    pool.push_back( {
        "Found Sasquatch",
        {
            {"Punch it", "You punch the Sasquatch; You Die.", -100, 0.0, -100},
            {"Shoot it", "You shoot the Sasquatch in the chest and it runs away.", -4, 0.0, 0}
        }
    });

    return pool;
}


// randomization of event things
void runEvent(Person& person, const LifeEvent& event) {
    cout << "\n!!! " << event.title << "!!! \n";
    for (size_t i = 0; i < event.choices.size(); ++i) {
        cout << (i + 1) << ". " << event.choices[i].scenario << "\n";
    }

    int choiceIndex = 0;
    while (choiceIndex < 1 || static_cast<size_t>(choiceIndex) > event.choices.size()) {
        cout << "Choose an option: ";
        if (!(cin >> choiceIndex)) {
            cin.clear();
            choiceIndex = 0;
        }
    }

    const LifeChoice& selected = event.choices[choiceIndex - 1];
    person.applyChoice(selected);
    cout << selected.outcome << "\n";
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr))); // randomize seed at runtime
    string name;
    cout << "What is your Git's Name? \n";
    cin >> name;

    Person player(name, 0, 0.0, 25);
    vector<LifeEvent> eventPool = createEvents();

    int quota = 25;
    const int minLifePoints = -10;

    cout << "   Welcome to GitLife! Here you'll play as someone of your choosing and live a life as them! \n";

    while (player.isAlive() && player.getLifePoints() > minLifePoints) {
        cout << "\n   Press Enter to advance 1 year    ";
        cin.get();

        player.ageOneYear();
        cout << "Age: " << player.getAge() << " | Wealth: $" << player.getWealth() << " | Health: " << player.getHealth() << " | Life Points: " << player.getLifePoints() << "\n";

        if (!eventPool.empty()) {
            size_t idx = static_cast<size_t>(rand()) % eventPool.size();
            runEvent(player, eventPool[idx]);
        }

        if (!player.isAlive() || player.getLifePoints() <= minLifePoints) {
            break;
        }

        if (player.getAge() % 10 == 0) {
            cout << "\n[Decade Check] Target Life Points: " << quota
                 << " | Current: " << player.getLifePoints() << "\n";
            if (player.getLifePoints() < quota) {
                cout << "You fell short of the decade quota!\n";
                break;
            }
            quota += 25;
            cout << "Quota passed! Next decade quota: " << quota << "\n";
        }
    }

    cout << "\n    GAME OVER    \n"
         << player.getName() << " ended at age " << player.getAge()
         << " with " << player.getLifePoints() << " Life Points.\n";

    return 0;
}

