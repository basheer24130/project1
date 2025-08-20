#include <iostream> 
#include <string>   
#include <cstdlib>  
#include <ctime> 
using namespace std;

enum enGameType { stone = 1, paper = 2, scissors = 3 };
enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

struct stResult
{
    int NumberOfRounds = 0;
    int Player1Won = 0;
    int ComputerWon = 0;
    int Draw = 0;
    string FinalWinner = "";
   
};

int RandomNumber(int From, int To)
{
    int RandomNum = rand() % (To - From + 1) + From;
    return RandomNum;
}

int RoundNumbers(string message)
{
    int number;
    do
    {
    cout << message << endl; 

        cin >> number;

    } while (number <= 0);

    return number;
}

int ReadPlayerChoice()
{
    int YourChoice;
    do
    {
        cout << "Your choice : [1]:stone , [2]:paper , [3]:scissors ?  ";
        cin >> YourChoice;
        cin.clear();

    } while (YourChoice < 1 || YourChoice > 3);
   
    return YourChoice;
}

int GetComputerChoice()
{
    return RandomNumber(1, 3);
}

enWinner WhoWon(int player, int computer)
{
    if (player == computer)
        return enWinner::Draw;

    else if ((player == enGameType::stone && computer == enGameType::scissors) 
        ||(player == enGameType::scissors && computer == enGameType::paper) 
        ||(player == enGameType::paper && computer == enGameType::stone))
    {
        return enWinner::Player1;
    }
    return enWinner::Computer;
}

string ChoiceToString(int choice)
{
    switch (choice)
    {
    case 1: return "Stone";
    case 2: return "Paper";
    case 3: return "Scissors";
    }
    return "";
}

enWinner PlayRound()
{
    int playerChoice = ReadPlayerChoice();
    int computerChoice = GetComputerChoice();

    cout << "\nPlayer chose: " << ChoiceToString(playerChoice) << endl;
    cout << "\nComputer chose: " << ChoiceToString(computerChoice) << endl;

    return WhoWon(playerChoice, computerChoice);
}

void PrintRoundHeader(int round)
{
    
        cout << endl << "Round[" << round << "] begins: \n" << endl;
        cout << "-------------------Round[" << round << "] ---------------------- \n" << endl;

    
}

void UpdateRoundResults(stResult& scoreboard, enWinner roundWinner)

{
   
    if (roundWinner == enWinner::Player1)
    {

        system("color 2F");
        cout << " \n\t\t   Y O U   A R E  T H E WINNER! " << endl;
        scoreboard.Player1Won++;
   }
    else if (roundWinner == enWinner::Computer)
    {
        system("color 4F");
        cout << " \n\t\t   COMPUTER WINS! \n" << endl;
        scoreboard.ComputerWon++;
    }
    else if (roundWinner == enWinner::Draw)
    {
        system("color 6F");
        cout << "\a";
        cout << " \n\t\t   IT'S A DRAW! \n" << endl;
        scoreboard.Draw++;
    }


}

stResult  DetermineFinalWinner(stResult & result)
{
  

    if (result.Player1Won > result.ComputerWon)
        result.FinalWinner = "Player";
    else if (result.ComputerWon > result.Player1Won)
        result.FinalWinner = "Computer";
    else
        result.FinalWinner = "Draw";

    return result;
}

void PlayGame(int rounds, stResult & scoreboard)
{
   
    enWinner roundWinner  ;
    for (int i = 1; i <= rounds; i++)
    {
        PrintRoundHeader(i);
        roundWinner= PlayRound();
        UpdateRoundResults(scoreboard, roundWinner);
    }
    DetermineFinalWinner(scoreboard);
   
}

void PrintGameOverHeader()
{
    cout << "\n____________________________________________________________________________\n" << endl;

    cout << "\t \t \t  ++++G A M E O V E R           " << endl;

    cout << "\n____________________________________________________________________________\n" << endl;

    cout << "\n_________________________ [G A M E  R E S U L T] ____________________________\n\n" << endl;

}
void GameStart()
{
   stResult scoreboard;

  int rounds = RoundNumbers("How many rounds 1 to 10 ?");
  PlayGame(rounds, scoreboard);
  PrintGameOverHeader();
  cout << "\t\t\t Player wins: " << scoreboard.Player1Won << endl;
  cout << "\t\t\tComputer wins: " << scoreboard.ComputerWon << endl;
  cout << "\t\t\t Draws: " << scoreboard.Draw << endl;
  cout << "\t\t\t Final Winner: " << scoreboard.FinalWinner << endl;

  cout << "\n____________________________________________________________________________\n" << endl;

 
}

void RestartGame()
{
    char PlayAgain = 'Y';
    
    do
    {
        system("cls");
        GameStart();
        
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
    
   
       
}

int main()
{
    srand((unsigned)time(NULL));
    
    RestartGame();
   

    return 0;
}
