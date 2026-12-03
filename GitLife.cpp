#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>

/*
 --- GitLife Ver 0.76 ---
- Contains:
    - Character Creation (limited to name)
    - Event addition and randomization
    - main aging loop
    - LifePoint system
    - Job (scary)
    - bug fixes
- Needs:
    - Jobs
    - More events
    - more stuff to do in general like maybe recreational stuff, or owning things to increase life points
    - make it so that certain events can only be encountered later in life
    - anything else tbh
*/
using namespace std;
using namespace chrono_literals;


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

struct Job {
    string name;
    int lifePoints=10;
    double salary=10.0;
    int ageRequirement=18;
    int lifePointRequirement=50;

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
    int minAge=0;
    int maxAge=101;
};


class Person {
private:
    //Person has
    string name;
    int age;
    double wealth;
    int health;
    int lifePoints;
    Job* currentJob;
    int lifeQuota;
    int quotaRaise;
    string jobHistory[5];
    int historyCount = 0;
    int* healthPtr = &health;
    bool alive;
    Title activetitle;
    vector<Title> earnedtitle;

public:
    Person(string startName, int startAge, double startWealth, int startLifePoints=25, int startingLifeQuota=25, int quotaR=25) :
    name(move(startName)), age(startAge), wealth(startWealth), health(100), lifePoints(startLifePoints), lifeQuota(startingLifeQuota), quotaRaise(quotaR), currentJob(nullptr),  alive(true),activetitle(Title::None) {}

    string getName() const {return name;}
    int getAge() const{return age;}
    double getWealth() const{return wealth;}
    int getHealth() const{return health;}
    int getLifePoints() const{return lifePoints;}
    int getLifeQuota() const{return lifeQuota;}
    bool isAlive() const{return alive;}

    // Added a method to modify/increase the quota safely from main
    void raiseQuota() {
        lifeQuota += quotaRaise;
    }

    void ChangeTitle(Title newtitle) {
        activetitle = newtitle;
    }

    void ageOneYear() {
        ++age;
        if (currentJob != nullptr){
            wealth += currentJob->salary;
        }
    }

    bool applyJob( Job* newjob) {
        if (newjob != nullptr && lifePoints >= newjob->lifePointRequirement && this->age >= newjob->ageRequirement ) {
            currentJob = newjob;
            return true;
        }
        return false;
    }
    void applyChoice(const LifeChoice& choice) {
        lifePoints += choice.lifePoints;
        wealth += choice.wealth;
        *healthPtr += choice.health;

        if (*healthPtr <= 0) {
            *healthPtr = 0;
            alive = false;
        }
    }

    void applyGreeting() {
        this_thread::sleep_for(1s);
        cout << "   Welcome to GitLife! \n", this_thread::sleep_for(1s),
        cout << "   Here you'll play as someone of your choosing, \n", this_thread::sleep_for(2.5s);
        cout << "   and live a life as them! \n", this_thread::sleep_for(1.5s);
        printf("   you have a quota of %d,it goes up by %d every decade\n", lifeQuota, quotaRaise), this_thread::sleep_for(4s);
        cout << "   Goodluck!", this_thread::sleep_for(2s);
    }
};

//1.


// Here is where to add more events
vector<LifeEvent> createEvents() {
    vector<LifeEvent> pool;

    pool.push_back({
        "Got Punched",
        {
            {"Hit Back", "You throw a punch back.", 2, 0.0, -10},
            {"Forgive", "You walk away calmly.", 4, 0.0, 0},
            {"Call the Police", "Officers file a report, but nothing happens.", 1, 0.0, -3}
        },
        15,
        101
    });

    pool.push_back({
        "Found an Old Wallet",
        {
            {"Return It", "You locate the person's wallet, he gives you 25 dollars!", 6, 25.0, 0},
            {"Keep the Cash", "You steal the wallet and recieve an 75 dollars!.", -4, 75.0, 0}
        },
        10,
        60
    });

    pool.push_back( {
        "Found Sasquatch",
        {
            {"Punch it", "You punch the Sasquatch; You Die.", -100, 0.0, -100},
            {"Shoot it", "You shoot the Sasquatch in the chest and it runs away.", -4, 0.0, 0}
        },
        10,
        30
    });

    pool.push_back({
        "Stray Cat Appears",
        {
            {"Adopt It", "You take the cat home. It scratches your couch but makes you happy.", 5, -50.0, 0},
            {"Ignore It", "You walk past. The cat meows sadly at you.", -1, 0.0, 0},
            {"Feed It", "You buy a can of tuna and feed it on the sidewalk.", 3, -5.0, 2}
        },
        5,
        15
    });

    pool.push_back({
        "School Science Fair",
        {
            {"Build a Volcano", "Classic choice. It erupts cleanly and wins third place.", 4, 0.0, 0},
            {"Cheat", "You copy a project from the internet. You get caught and suspended.", -8, 0.0, -5},
            {"Procrastinate", "You build nothing and bring an empty box. Everyone laughs.", -2, 0.0, 0}
        },
        10,
        18
    });

    pool.push_back({
        "Crypto Craze",
        {
            {"Buy the Dip", "The coin crashes completely. You lose your savings.", -2, -250.0, 0},
            {"HODL", "You ignore the market completely and maintain your sanity.", 3, 0.0, 0},
            {"Sell Everything", "You cash out at the perfect time and make a profit.", 5, 500.0, 0}
        },
        18,
        35
    });

    pool.push_back({
        "Gym Membership Dilemma",
        {
            {"Sign Up", "You pay for a full year but only go twice.", -2, -150.0, 5},
            {"Work Out at Home", "You do pushups in your room for free.", 4, 0.0, 10},
            {"Eat Chips Instead", "You sit on the couch and watch movies.", 2, -10.0, -10}
        },
        16,
        50
    });

    pool.push_back({
        "Identity Theft",
        {
            {"Hire a Lawyer", "The legal battle is expensive but clears your name.", 5, -400.0, -5},
            {"Do Nothing", "Scammers ruin your credit score and drain some cash.", -10, -200.0, -10},
            {"Track Them Yourself", "You find the scammer online and threaten them.", 2, 0.0, -2}
        },
        22,
        65
    });

    pool.push_back({
        "Midlife Crisis",
        {
            {"Buy a Sports Car", "It looks cool but insurance costs a fortune.", 6, -1000.0, 0},
            {"Get a Tattoo", "You get a small tribal band. It hurts a bit.", 3, -100.0, -2},
            {"Start Gardening", "You spend weekends growing tomatoes. Very peaceful.", 8, -30.0, 5}
        },
        40,
        60
    });

    pool.push_back({
        "Bad Investment Deal",
        {
            {"Trust Your Friend", "Your friend runs a pyramid scheme. You lose cash.", -6, -500.0, 0},
            {"Say No", "Your friend gets mad at you, but your money is safe.", 2, 0.0, 0}
        },
        25,
        55
    });

    pool.push_back({
        "Joint Pain Begins",
        {
            {"Go to Doctor", "The doctor tells you that you are just getting old.", 2, -75.0, 5},
            {"Ignore It", "Your knee makes a loud popping sound whenever you walk.", -3, 0.0, -5},
            {"Stretch Daily", "You take up morning yoga and feel slightly younger.", 6, 0.0, 8}
        },
        50,
        80
    });

    pool.push_back({
        "Inheritance Windfall",
        {
            {"Invest Wisely", "You put the money into a safe index fund.", 4, 1000.0, 0},
            {"Spend on Vacation", "You fly first class to a tropical island.", 12, -200.0, 5},
            {"Donate It", "You give it all to charity and feel fulfilled.", 20, 0.0, 0}
        },
        60,
        90
    });

    pool.push_back({
        "Senior Discount",
        {
            {"Use It Proudly", "You save money on your morning coffee and meals.", 3, 50.0, 0},
            {"Deny Your Age", "You pay full price to protect your ego.", -2, -20.0, 0}
        },
        65,
        101
    });

    return pool;
}

vector<Job> createJobs() {
    vector<Job> jobs;

    jobs.push_back({
        "Fast Food Worker",
        5,
        15.0,
        14,
        10
    });

    jobs.push_back({
        "Retail Associate",
        8,
        18.0,
        16,
        15
    });

    jobs.push_back({
        "Barista",
        10,
        22.0,
        16,
        20
    });

    jobs.push_back({
        "Streamer",
        12,
        35.0,
        15,
        25
    });

    jobs.push_back({
        "Blogger",
        15,
        40.0,
        18,
        30
    });

    jobs.push_back({
        "Office worker",
        18,
        50.0,
        18,
        35
    });

    jobs.push_back({
        "Teacher",
        22,
        55.0,
        22,
        40
    });

    jobs.push_back({
        "Police",
        25,
        65.0,
        21,
        45
    });

    jobs.push_back({
        "Fire Fighter",
        28,
        70.0,
        21,
        50
    });

    jobs.push_back({
        "Nurse",
        30,
        75.0,
        20,
        55
    });

    jobs.push_back({
        "Manager",
        35,
        85.0,
        24,
        60
    });

    jobs.push_back({
        "Software Engineer",
        40,
        110.0,
        18,
        65
    });

    jobs.push_back({
        "Doctor",
        60,
        180.0,
        26,
        80
    });

    jobs.push_back({
        "CEO",
        100,
        350.0,
        30,
        95
    });

    return jobs;
}
// randomization of event things
void runEvent(Person& person, const LifeEvent& event) {
    cout << "\n!!! " << event.title << " !!! \n";
    for (size_t i = 0; i < event.choices.size(); ++i) {
        cout << (i + 1) << ". " << event.choices[i].scenario << "\n";
    }

    int choiceIndex = 0;
    while (choiceIndex < 1 || static_cast<size_t>(choiceIndex) > event.choices.size()) {
        cout << "Choose an option: ";
        if (!(cin >> choiceIndex)) {
            cin.clear();
            cin.ignore(10000, '\n'); // Clear input stream properly on error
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
    vector<Job> jobPool = createJobs(); // Maintained tracking of your job list

    const int minLifePoints = -10;

    player.applyGreeting();

    // Clear buffer once after entering name so cin.get() doesn't immediately skip age 0
    cin.ignore(10000, '\n');

    while (player.isAlive() && player.getLifePoints() > minLifePoints) {
        // Balanced: Added automatic job application check once you hit 18 to give player a career
        if (player.getAge() == 18) {
            cout << "\n--- You turned 18! Automatically applying for an Office Worker job ---\n";
            if (player.applyJob(&jobPool[2])) {
                cout << "Success! You are now an Office Worker earning a salary.\n";
            } else {
                cout << "Rejected! You did not meet the requirements.\n";
            }
        }

        cout << "\n   Press Enter to advance 1 year    ";
        cin.get();

        player.ageOneYear();
        cout << "Age: " << player.getAge() << " | Wealth: $" << player.getWealth() << " | Health: " << player.getHealth() << " | Life Points: " << player.getLifePoints() << "\n";

        // Balanced: End state condition check where player successfully reaches age 100
        if (player.getAge() >= 100) {
            cout << "\n SUCCESS! You have reached the legendary age of 100! \n";
            break;
        }

        // 1. Create a temporary container for events matching the player's age
        vector<LifeEvent> availableEvents;

        // 2. Loop through the global event pool to check age limits
        for (const auto& event : eventPool) {
            if (player.getAge() >= event.minAge && player.getAge() <= event.maxAge) {
                availableEvents.push_back(event); // Valid event found!
            }
        }

        if (!availableEvents.empty()) {
            size_t idx = static_cast<size_t>(rand()) % availableEvents.size();
            // Fixed: changed from eventPool[idx] to availableEvents[idx] to actually use the filtered age-checked vector
            runEvent(player, availableEvents[idx]);
        }

        if (!player.isAlive() || player.getLifePoints() <= minLifePoints) {
            break;
        }

        if (player.getAge() % 10 == 0) {
            cout << "\n[Decade Check] Target Life Points: " << player.getLifeQuota()
                 << " | Current: " << player.getLifePoints() << "\n";
            if (player.getLifePoints() < player.getLifeQuota()) {
                cout << "You fell short of the decade quota!\n";
                break;
            }
            // Fixed: 'quota' didn't exist in main, replaced with the public player setter function
            player.raiseQuota();
            cout << "Quota passed! Next decade quota: " << player.getLifeQuota() << "\n";
        }
    }

    cout << "\n    GAME OVER    \n"
         << player.getName() << " ended at age " << player.getAge()
         << " with " << player.getLifePoints() << " Life Points.\n";

    return 0;
}
