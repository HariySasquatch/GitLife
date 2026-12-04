#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>

/*
 --- GitLife Ver 0.99 ---
- Contains:
    - Character Creation (limited to name)
    - Event addition and randomization and age appropriation
    - main aging loop
    - LifePoint system
    - Job (scary)
    - bug fixes
- Needs:
    - more stuff to do in general like maybe recreational stuff, or owning things to increase life points
    - anything else
*/

using namespace std;
using namespace chrono_literals;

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

public:
    Person(string startName, int startAge, double startWealth, int startLifePoints=25, int startingLifeQuota=18, int quotaR=20) :
    name(move(startName)), age(startAge), wealth(startWealth), health(100), lifePoints(startLifePoints), lifeQuota(startingLifeQuota), quotaRaise(quotaR), currentJob(nullptr),  alive(true) {}

    string getName() const {return name;}
    int getAge() const{return age;}
    double getWealth() const{return wealth;}
    int getHealth() const{return health;}
    int getLifePoints() const{return lifePoints;}
    int getLifeQuota() const{return lifeQuota;}
    bool isAlive() const{return alive;}

    void raiseQuota() {
        lifeQuota += quotaRaise;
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
        printf("   you have a quota of %d, it goes up by %d every decade\n", lifeQuota, quotaRaise), this_thread::sleep_for(4s);
        cout << "   Goodluck! \n", this_thread::sleep_for(2s);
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
        21,
        35
    });

    pool.push_back({
        "Stray Cat Appears",
        {
            {"Adopt It", "You take the cat home. It scratches your couch but makes you happy.", 5, -50.0, 0},
            {"Ignore It", "You walk past. The cat meows sadly at you.", -1, 0.0, 0},
            {"Feed It", "You buy a can of tuna and feed it on the sidewalk.", 3, -5.0, 2}
        },
        8,
        15
    });

    pool.push_back({
        "School Science Fair",
        {
            {"Build a Baking Soda Volcano", "Classic choice. It erupts cleanly and wins third place.", 4, 0.0, 0},
            {"Cheat", "You copy a project from the internet. You get caught and suspended.", -8, 0.0, -5},
            {"Procrastinate", "You build nothing and bring an empty box. Everyone laughs.", -2, 0.0, 0}
        },
        10,
        18
    });

    pool.push_back({
        "Crypto Craze",
        {
            {"Buy as Much as Possible", "The coin crashes completely. You lose your savings.", -2, -250.0, 0},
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
        "Vaccination",
        {
            {"Begin Screaming Loudly", "You scream as loud as possible hoping that it doesn't hurt.", -1, 0.0, +6},
            {"Sit There Peacefully", "You sit there peacefully as the doctor vaccinates you.", 5, 0.0, +8},
            {"Begin Hitting Everything in Sight", "You begin punching everything and successfully are not vaccinated.", -5, 0.0, -7}
        },
        2,
        4
    });

    pool.push_back({
        "Candy Man",
        {
            {"Run Away", "You run away from a suspicious White van offering free candy.", 4, 0.0, 0},
            {"Score Some Free Candy", "You go up to the Candy Van and actually get free candy!", -1, +5.0, 0},
        },
        6,
        9
    });

    pool.push_back({
        "A Game of Chess",
        {
            {"Move the pawn to take the king", "The opponent immediately laughs in your face as you boldy cheat at chess, you are disqualified.", -5, 0.0, 0},
            {"Move the rook to D8", "You move the rook to D8 successfully scoring a checkmate, you win the match.", 5, 300.0, 0},
            {"Turn the pawn into a queen", "A rook takes the queen as soon as it changed, you lose the match.", -1, 0.0, 0}
        },
        6,
        40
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
        "Bullied",
        {
            {"Punch Them", "You begin punching the snot out of your bullies, they give you 25 dollars and run away.", -3, 25.0, 5},
            {"Report Them to Your Teacher", "You report them and the teacher suspends them for 5 years.", 0, 0.0, -2},
            {"Do nothing", "The Bullies take 10 dollars and beat you up.", -8, -10.0, -11},
            {"tell your Parents", "They Immediately locate the bully and scold them, you get 20 dollars from your parents.", -2, 20.0, -3}
        },
        5,
        18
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
        "Investment Deal",
        {
            {"Trust Your Friend and Put $500 in", "Your friend runs a pyramid scheme; You lose every penny.", -6, -500.0, 0},
            {"Say No", "Your friend gets mad at you, but your money is safe.", 2, 0.0, 0}
        },
        25,
        55
    });

    pool.push_back({
        "Investment Deal",
        {
            {"Trust Your Friend and Put $500 in", "Your friend made 5x profits on his Pineapple Reselling business, he gives you double your investment.", -6, 1000.0, 0},
            {"Say No", "Your friend gets mad at you, he then brags to you about making 10x profits.", 2, 0.0, 0}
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
        "Inheritance",
        {
            {"Invest Wisely", "You put the money into a safe index fund.", 4, 1000.0, 0},
            {"Spend on Vacation", "You fly first class to a tropical island.", 12, -200.0, 5},
            {"Donate It", "You give it all to charity and feel fulfilled.", 20, 0.0, 0}
        },
        40,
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

    pool.push_back({
        "Common Cold",
        {
            {"Go to the Doctor", "The Dcotor treats you, you feel better but your wallet feels emptier.", 3, -350.0, 15},
            {"Thug it Out", "You self medicate and save hundreds from not seeing the doctor.", -5, -55.0, 4},
            {"Chug Some Water and Hope", "you drink water in hopes that you'll feel better.", -7, 0.0, -10}
        },
        2,
        101
    });

    pool.push_back({
        "Explosive Diarrhea",
        {
            {"Go to the Doctor", "The Dcotor treats you, you feel better but your wallet feels emptier.", 3, -350.0, 15},
            {"Thug it Out", "You self medicate and save hundreds from not seeing the doctor.", -6, -55.0, -5},
            {"Chug Some Water and Hope", "you drink water in hopes that you'll feel better.", -10, 0.0, -35}
        },
        2,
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
        15,
        10
    });

    jobs.push_back({
        "Retail Employee",
        6,
        15.0,
        16,
        12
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
        15,
        50.0,
        18,
        35
    });

    jobs.push_back({
        "Teacher",
        20,
        55.0,
        22,
        40
    });

    jobs.push_back({
        "Police",
        24,
        67.0,
        23,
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
        33,
        87.0,
        23,
        62
    });

    jobs.push_back({
        "Software Engineer",
        42,
        115.0,
        25,
        65
    });

    jobs.push_back({
        "Doctor",
        70,
        185.0,
        26,
        80
    });

    jobs.push_back({
        "CEO",
        100,
        375.0,
        28,
        115
    });

    return jobs;
}

void runEvent(Person& person, const LifeEvent& event) {
    cout << "\n!!! " << event.title << " !!! \n";
    for (size_t i = 0; i < event.choices.size(); ++i) {
        cout << (i + 1) << ". " << event.choices[i].scenario << "\n";
    }

    int choiceIndex = 0;
    while (choiceIndex < 1 || static_cast<size_t>(choiceIndex) > event.choices.size()) {
        cout << "\n Choose an option: ";
        if (!(cin >> choiceIndex)) {
            cout << "Please enter a valid option \n";
            cin.clear();
            cin.ignore(10000, '\n');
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
    vector<Job> jobPool = createJobs();

    const int minLifePoints = -10;

    player.applyGreeting();

    cin.ignore(10000, '\n');

    while (player.isAlive() && player.getLifePoints() > minLifePoints) {
        if (player.getAge() == 18) {
            cout << "\n--- You turned 18! Automatically applying for a job ---\n";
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

        // little fun achievement for reaching 100
        if (player.getAge() >= 100) {
            cout << "\n Horray! You have reached the legendary age of 100! \n";
            break;
        }

        vector<LifeEvent> availableEvents;


        for (const auto& event : eventPool) {
            if (player.getAge() >= event.minAge && player.getAge() <= event.maxAge) {
                availableEvents.push_back(event);
            }
        }

        // randomization of events
        if (!availableEvents.empty()) {
            size_t idx = static_cast<size_t>(rand()) % availableEvents.size();

            runEvent(player, availableEvents[idx]);
        }

        if (!player.isAlive() || player.getLifePoints() <= minLifePoints) {
            break;
        }

        if (player.getAge() % 10 == 0) {
            cout << "\nDecade Check; Target Life Points: " << player.getLifeQuota()
                 << " | Current: " << player.getLifePoints() << "\n";
            if (player.getLifePoints() < player.getLifeQuota()) {
                cout << "You fell short of the decade quota!\n";
                break;
            }

            player.raiseQuota();
            cout << "You Live to see another decade! Next decade quota: " << player.getLifeQuota() << "\n";
        }
    }

    cout << "\n === GAME OVER === \n"
         << player.getName() << " ended at age " << player.getAge() << " due to an unexpected heart attack in front of a WalMart."
         << " with " << player.getLifePoints() << " Life Points.\n";

    return 0;
}