#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enSPS
{
    Stone = 1, Paper = 2, Scissors = 3
};

enum enWhoWinner
{
    ComputerWin = 1, PlayerWin = 2, NoWinner = 3
};

struct stPlayer
{
    short NumberWinPlay;
    short NumberLossPlay;
    short NumberDrawPlay;
    enSPS PlayerChoice;
};

struct stComputer
{
    short NumberWinCom;
    short NumberLossCom;
    short NumberDrawCom;
    enSPS ComputerChoice;
};

struct stGameResults
{
    stPlayer Player;
    stComputer Computer;
    short Round;
    
};

short ReadHowManyRoundsWithRange(int From,int To)
{
    short Round = 0;

    do
    {
        cout << "How Many Rounds 1 to 10 ?\n";
        cin >> Round;

    } while (Round < From || Round > To);

    return Round;
}

enSPS ReadChoicePlayer()
{
    short Choice = 0;
    
    do
    {
        cout << "Your Choice: [1]:Stone, [2]:Paper, [3]:Scissors ? ";
        cin >> Choice;

    } while (Choice < 1 || Choice > 3);

    return (enSPS)Choice;
}

int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;

    return randNum;
}

enSPS RandomComputerChoice()
{
    short CompChoice = RandomNumber(1, 3);
    return (enSPS)CompChoice;
}

string ChoiceToString(enSPS Choice) {
    switch (Choice) {
    case enSPS::Stone: return "Stone";
    case enSPS::Paper: return "Paper";
    case enSPS::Scissors: return "Scissors";
    default: return "Unknown";
    }
}

enWhoWinner CheackWinner(enSPS CompChoice, enSPS PlayChoice)
{
    if (CompChoice==PlayChoice)
    {
        return enWhoWinner::NoWinner;
    }
    if ((PlayChoice== enSPS::Stone && CompChoice == enSPS::Scissors) || (PlayChoice == enSPS::Paper && CompChoice == enSPS::Stone) || (PlayChoice == enSPS::Scissors && CompChoice == enSPS::Paper) )
    {
        return enWhoWinner::PlayerWin;
    }
    else
    {
        return enWhoWinner::ComputerWin;
    }
}

string RoundWinner(enSPS CopChoice, enSPS PlayChoice,stGameResults &Game)
{
    switch (CheackWinner(CopChoice, PlayChoice))
    {
    case enWhoWinner::ComputerWin:
        cout << "\a";
        system("color 4f");
        Game.Computer.NumberWinCom++;
        Game.Player.NumberLossPlay++;
        return "[Computer]";
    case enWhoWinner::PlayerWin:
        system("color 2f");
        Game.Player.NumberWinPlay++;
        Game.Computer.NumberLossCom++;
        return "[Player]";
    case enWhoWinner::NoWinner:
        system("color 6f");
        Game.Player.NumberDrawPlay++;
        Game.Computer.NumberDrawCom++;
        return "[No Winner]";
    }
}

void ShowRoundResult(enSPS CompChoice, enSPS PlayChoice,short NumberRound,string RoundResalt)
{
    cout << "\n_________________Round [" << NumberRound << "] _________________\n\n";
    cout << "Player   Choice: " << ChoiceToString(PlayChoice) << endl;
    cout << "Computer Choice: " << ChoiceToString(CompChoice) << endl;
    cout << "Round Winner   : " << RoundResalt << endl;
    cout << "\n_________________________________________________________________\n\n";
}

string FinalWinner(stGameResults PlayComp)
{
    if (PlayComp.Player.NumberWinPlay== PlayComp.Computer.NumberWinCom)
    {
        return "[No Winner]";
    }
    if (PlayComp.Player.NumberWinPlay > PlayComp.Computer.NumberWinCom)
    {
        return "[Player]";
    }
    else
    {
        return "[Computer]";
    }

}

void ShowFinalGameResults(stGameResults GameResults)
{
    cout << "\n                __________________________________________________________________________________________\n\n";
    cout << "                                         +++ G a m e  O v e r +++                                           \n\n";
    cout << "\n                __________________________________________________________________________________________\n\n";
    cout << "                  _____________________________ [Game Results ]_____________________________________________\n\n";

    cout << "                  Game Rounds                   : " << GameResults.Round << endl;
    cout << "                  Player won times              : " << GameResults.Player.NumberWinPlay << endl;
    cout << "                  Computer won times            : " << GameResults.Computer.NumberWinCom << endl;
    cout << "                  Draw times                    : " << GameResults.Player.NumberDrawPlay << endl;
    cout << "                  Final Winner                  : " << FinalWinner(GameResults) << endl;

    cout << "\n                __________________________________________________________________________________________\n\n";

}

void ResetScreen()
{
    system("cls");
    system("color 0f");
}

void RestartGame(stGameResults& GameResults)
{
    GameResults.Round = 0;

    GameResults.Player.NumberDrawPlay = 0;
    GameResults.Player.NumberLossPlay = 0;
    GameResults.Player.NumberWinPlay = 0;

    GameResults.Computer.NumberDrawCom = 0;
    GameResults.Computer.NumberLossCom = 0;
    GameResults.Computer.NumberWinCom = 0;
}

void StartRounds(stGameResults& GameResults)
{
    RestartGame(GameResults);

    GameResults.Round = ReadHowManyRoundsWithRange(1, 10);
    string RoundWin;
    short Counter = 1;
    while (Counter <= GameResults.Round)
    {
        cout << "Round [" << Counter << "] begins: \n\n";
        GameResults.Player.PlayerChoice = ReadChoicePlayer();
        GameResults.Computer.ComputerChoice = RandomComputerChoice();
        RoundWin = RoundWinner(GameResults.Computer.ComputerChoice, GameResults.Player.PlayerChoice, GameResults);
        ShowRoundResult(GameResults.Computer.ComputerChoice, GameResults.Player.PlayerChoice, Counter, RoundWin);

        Counter++;

    }
}

void StartGame()
{
    stGameResults GameResults;
    

    char DoYouPlauAgain = '\0';

    do
    {
        ResetScreen();
        StartRounds(GameResults);
        ShowFinalGameResults(GameResults);
        cout << "Do you want Play again?  [Y/N]: ";
        cin >> DoYouPlauAgain;

    } while (DoYouPlauAgain != 'N' && DoYouPlauAgain != 'n');
}



int main()
{
    srand((unsigned)time(NULL));

    StartGame();


    return 0;
}
