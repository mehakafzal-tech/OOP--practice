#include <iostream>
#include <cstdlib> // For rand() and srand()
#include <ctime>   //for seed and time
#include <fstream> //file
using namespace std;

struct Player
{
    int id;
    string name, role;
};
class Team
{
private:
    int totalScore = 0, wicketsLeft = 10, wicketsTaken = 0, ballsLeft = 120,
        playerCount = 0, selectedCount = 0, enteredId;
    Player allPlayers[32];
    Player selectedPlayers[11];
    string teamName;
    int statusWin;

public:
    void addRunsToScore(int runscored)
    {
        totalScore += runscored;
    }
    void DecisionOfToss()
    {

        statusWin = rand() % 2;
        cout << "The toss result  of team is(1 for win / 0 for loss) " << statusWin << endl;
    }
    int getDecisionOfToss()
    {
        return statusWin;
    }
    void decrementBall()
    {
        if (ballsLeft > 0)
            ballsLeft--;
    }
    void increamentBall()
    {
        if (ballsLeft < 120)
            ballsLeft++;
    }
    void decrementWicket()
    {
        if (wicketsLeft > 0)
            wicketsLeft--;
    }
    int getBallsLeft()
    {
        return ballsLeft;
    }
    int getWicketLeft()
    {
        return wicketsLeft;
    }
    int getWicketTaken()
    {
        return 10 - wicketsLeft;
    }

    void addplayer(int team)
    {

        ifstream in("teamPlayers.txt");

        int currentTeam = 0; // Find the team in the file

        while (getline(in >> ws, teamName))
        {
            currentTeam++;
            if (currentTeam == team)
            {

                cout << "\nSelected Team: " << teamName << endl;
                cout << "The player  to choosen  from  " << teamName << " are : " << endl;
                while (playerCount < 16 && (in >> allPlayers[playerCount].id))
                {

                    in.ignore();
                    getline(in >> ws, allPlayers[playerCount].name);
                    getline(in, allPlayers[playerCount].role);
                    playerCount++;
                }

                for (int i = 0; i < playerCount; i++)
                {
                    cout << "ID: " << allPlayers[i].id << endl
                         << "Name: " << allPlayers[i].name << endl
                         << "Role: " << allPlayers[i].role << endl;
                }
            }
            else
            {
                // Skip 16 players' data (3 lines per player)
                string temp;
                for (int i = 0; i < 16 * 3; i++) // 16 players * 3 lines each = 48 lines
                {
                    getline(in, temp); // Read and discard the line
                }
            }
        }
        in.close();

        while (selectedCount < 11)
        {
            cout << "Enter the id of the player" << endl;
            cin >> enteredId;
            for (int i = 0; i < playerCount; i++)
            {

                if (allPlayers[i].id == enteredId)
                {
                    selectedPlayers[selectedCount] = allPlayers[i];
                    selectedCount++;
                    break;
                }
            }
        }
    }

    void showTeam()
    {

        cout << "The name of the team is :  " << teamName << endl;
        cout << "The player you choosen to play for  " << teamName << " are : " << endl;
        for (int i = 0; i < selectedCount; i++)
        {
            cout << "ID: " << selectedPlayers[i].id << " Name: " << selectedPlayers[i].name << ", Role: " << selectedPlayers[i].role << endl;
        }
        cout << "The total score  of the team is :  " << totalScore << endl;
        cout << "The wicket left for  the team  " << teamName << " are : " << wicketsLeft << endl;
        cout << "The ball left for  the team " << teamName << " are " << ballsLeft << endl;
    }
};
class player
{
private:
    int playerId, runsScored = 0, temp = 0; // temp for rendom strick decision

    string name, role;

public:
    Team *t;
    player() {}
    player(int playerId, string name, string role)
    {
        this->playerId = playerId;
        this->name = name;
        this->role = role;
    }
    void bowling()
    {
        int angle_of_deviation, const_distanceP = 50, distanceP, const_distanceW = 20, distanceW, const_hight = 20, hight;

        cout << "Enter the angle of deviation at which the bowler throwed a ball" << endl;
        cin >> angle_of_deviation;
        if ((angle_of_deviation > -5 && angle_of_deviation > 5))
        {
            cout << "its a spin " << endl;
            t->decrementBall();
            cout << "The ball left : " << t->getBallsLeft() << endl;
        }
        cout << "Enter the distance at which the bowler throwed a ball" << endl;
        cin >> distanceP;
        if (distanceP < const_distanceP)
        {

            cout << "No ball" << endl;

            cout << "The ball left : " << t->getBallsLeft() << endl;
        }
        cout << "Enter the hight at which the bowler throwed a ball" << endl;
        cin >> hight;

        if (hight < const_hight)
        {
            cout << "bouncer ball" << endl;
        }

        cout << "Enter the widht at which the bowler throwed a ball" << endl;
        cin >> distanceW;
        if (distanceW < const_distanceW)
        {
            cout << "White ball" << endl;

            cout << "The ball left : " << t->getBallsLeft() << endl;
        }
    }
    void batting()
    {
        string bowlingType, outType = "";
        bool isStrike;
        cout << "Do you want to strike? (1 for Yes, 0 for No): ";
        cin >> isStrike;
        cout << "Enter Bowling Type (Noball, Wide, Bouncer, Spin, Normal): ";
        cin >> bowlingType;
        if (bowlingType == "Bouncer" || bowlingType == "Spin" || bowlingType == "Normal")
        {

            outType = "Hit Wicket";
            t->decrementBall();
            t->decrementWicket();
        }
        if ((bowlingType == "Spin" || bowlingType == "Normal") && !isStrike)
        {
            outType = "LBW";
            t->decrementBall();
            t->decrementWicket();
        }
        if ((bowlingType == "Bouncer" || bowlingType == "Spin" || bowlingType == "Normal") && isStrike)
        {
            outType = "Catch Out";
            t->decrementBall();
            t->decrementWicket();
        }
        if (outType == " " && isStrike && bowlingType == "Spin")
        {
            temp = rand() % 6 + 1;
            runsScored = runsScored + temp;
            cout << "The result of strick is :" << temp << endl;
            cout << "The total score is  is :" << runsScored << endl;
        }

        if (outType == " " && isStrike && bowlingType == "no ball")
        {
            temp = 4 + rand() % 3;

            runsScored = runsScored + temp;
            t->addRunsToScore(runsScored);
            cout << "The result of strick is :" << temp << endl;
            cout << "The total score  is :" << runsScored << endl;
        }
        if (outType == " " && isStrike && bowlingType == "bouncer ball")
        {
            runsScored = runsScored + 6;
            t->addRunsToScore(runsScored);
            cout << "The total score  is :" << runsScored << endl;
        }
        if (outType == " " && isStrike && bowlingType == "white ball")
        {
            runsScored += 4;
            t->addRunsToScore(runsScored);
            cout << "The total score  is :" << runsScored << endl;
        }
    }

    int getrunsScored()
    {
        return runsScored;
    }

    void showPlayer() //: Displays the  player.
    {
        cout << "The  Id of " << t->getWicketTaken() << " player in the team is: " << playerId << endl;
        cout << "The name of the player is " << name << endl;
        cout << "The role of the player is " << role << endl;

        cout << "The run scored of the  player is:  " << runsScored << endl;
    }
};
int main()
{
    srand(time(0));
    int playerId, team1, team2, chocie;
    string name, role;

    cout << "**Welcome**" << endl
         << "Select an option (1 or 2 ):" << endl
         << "1. Play " << endl
         << "2. Exit " << endl;
    cin >> chocie;
    if (chocie == 1)
    {
        cout << "Select your 1st team from the following." << endl;
        cout << "1. Pakistan\n2. Australia\n3. New Zealand\n4. Zimbabwe\n5. Sri Lanka \n";
        cin >> team1;
        Team first, second;
        first.addplayer(team1);
        first.showTeam();
        cout << "Select your 2nd team from the following." << endl;
        cout << "1. Pakistan\n2. Australia\n3. New Zealand\n4. Zimbabwe\n5. Sri Lanka \n";
        cin >> team2;
        second.addplayer(team2);
        second.showTeam();
        first.DecisionOfToss();
        if (first.getDecisionOfToss() == 1)
        {
            cout << "The first team won the toss,they will bat first" << endl;
            cout << "Enter player id, name and role" << endl;
            cin >> playerId >> name >> role;

            player p(playerId, name, role);
            p.showPlayer();
        }
    }
    if (chocie == 2)
    {
        return 0;
    }
}
