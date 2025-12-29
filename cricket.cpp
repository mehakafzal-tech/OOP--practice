#include <iostream>
#include <cstdlib> // For rand() and srand()
#include <ctime>   //for seed and time
#include <fstream> //file
using namespace std;
class player
{
private:
    int playerId, runsScored = 0, wicketsTaken, ballsLeft, temp = 0; // temp for rendom strick decision
    bool isStrike;
    string name, role;

public:
    player() {}
    player(int playerId, int runsScored, int wicketsTaken, int ballsLeft, string name, string role, bool isStrike)
    {
        this->playerId = playerId;
        this->runsScored = runsScored;
        this->wicketsTaken = wicketsTaken;
        this->ballsLeft = ballsLeft;
        this->name = name;
        this->role = role;

        this->isStrike = isStrike;
    }

    void setIsStrike(bool isStrike)
    {
        this->isStrike = isStrike;
    }
    void playMatch()
    {
        int angle_of_deviation, const_distanceP = 50, distanceP, const_distanceW = 20, distanceW, const_hight = 20, hight;
        cout << "Enter the angle of deviation at which the bowler throwed a ball" << endl;
        cin >> angle_of_deviation;
        if (isStrike && (angle_of_deviation > 5 && angle_of_deviation > -5))
        {
            cout << "its a spin " << endl;
            srand(time(0));
            temp = rand() % 7;
            runsScored = runsScored + temp;
            ballsLeft--;
            cout << "The ball left : " << ballsLeft << endl;
            cout << "The result of strick is :" << temp << endl;
            cout << "The total score is  is :" << runsScored << endl;
        }

        cout << "Enter the distance at which the bowler throwed a ball" << endl;
        cin >> distanceP;
        if (isStrike && distanceP < const_distanceP)
        {

            cout << "No ball" << endl;
            ballsLeft++;
            cout << "The ball left : " << ballsLeft << endl;

            temp = 4 + rand() % 3;
            runsScored = runsScored + temp;
            cout << "The result of strick is :" << temp << endl;
            cout << "The total score  is :" << runsScored << endl;
        }

        cout << "Enter the widht at which the bowler throwed a ball" << endl;
        cin >> distanceW;
        if (isStrike && distanceW < const_distanceW)
        {
            cout << "White ball" << endl;
            cout << "The ball left : " << ballsLeft << endl;
            runsScored += 4;
            cout << "The total score  is :" << runsScored << endl;
        }

        cout << "Enter the hight at which the bowler throwed a ball" << endl;
        cin >> hight;
        if (isStrike && hight < const_hight)
        {
            cout << "bouncer ball" << endl;
            runsScored = runsScored + 6;
            cout << "The total score  is :" << runsScored << endl;
        }
    }
    int getBallsLeft()
    {
        return ballsLeft;
    }
    int getrunsScored()
    {
        return runsScored;
    }

    void showPlayer() //: Displays the  player.
    {
        cout << "The  Id of " << wicketsTaken << " player in the team is: " << playerId << endl;
        cout << "The name of the player is " << name << endl;
        cout << "The role of the player is " << role << endl;
        cout << "The run scored of the  player is:  " << runsScored << endl;
        cout << "The balls left for the team  is  " << ballsLeft << endl;
    }
};



int main()
{
    srand(time(0));
    int team_Choose;
    string teamName;
    int players;

    cout << "Select your team from the following." << endl;
    cout << "1. Pakistan\n2. Australia\n3. New Zealand\n4. Zimbabwe\n5. Sri Lanka \n";
    cin >> team_Choose;
    cout << "The team chossen is : " << team_Choose << endl;

    player player_Data[16];
    team team_Data;
    ifstream in("teamPlayers.txt");
    getline(in, teamName);
    in >> players;
    in.ignore();
    team_Data = team(teamName, players, 0);
    team_Data.showTeam();

    for (int i = 0; i < 16; i++)
    {
        string name, role;
        bool isStrike;
        int playerId;

        getline(in, name);
        getline(in, role);
        in >> playerId;
        in.ignore();
        player_Data[i] = player(playerId, 0, 0, 16, name, role, false);
        cout << "Did the batsman hit the ball (true or false)" << endl;
        cin >> isStrike;
        cin.ignore();
        player_Data[i].setIsStrike(isStrike);
        player_Data[i].playMatch();
        player_Data[i] = player(playerId, player_Data[i].getrunsScored(), 0, 16, name, role, isStrike);
    }

    for (int i = 0; i < 16; i++)
    {

        player_Data[i].showPlayer();
        cout << "------------------------\n";
    }

    return 0;
}