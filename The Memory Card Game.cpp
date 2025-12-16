#include <iostream>           
#include <string>             
#include <cstdlib>          
using namespace std;          

class Card 
{                  
public:
    string symbol;   
    bool matched;    
    Card() 
    {                
        symbol = "";        
        matched = false;    
    }
};

class MemoryGame 
{            
private:
    Card cards[12];           
    int tries;
    int pairsMatched;

public:
    MemoryGame() 
    {         
        cout << "                                  Get ready to test your memory...." << endl;
    }

    int startChallenge() 
    {
        tries = 10;
        pairsMatched = 0;
        string Symbols[12] = { "@", "#", "$", "@", "$", "!", "&", "!", "*", "&", "*", "#" };

        for (int i = 0; i < 12; i++) 
        {
            cards[i].symbol = Symbols[i];
            cards[i].matched = false;
        }

        playGame();
        return 0;
    }

    int replayChallenge()
    {
        tries = 10;
        pairsMatched = 0;

        string Symbols[12] = { "!", "*", "@", "&", "#", "$", "*", "#", "!", "$", "@", "&" };

        for (int i = 0; i < 12; i++)
        {
            cards[i].symbol = Symbols[i];
            cards[i].matched = false;
        }

        playGame();
        return 0;
    }

    int displayGrid(int reveal1 = -1, int reveal2 = -1) 
    {
        cout << "                               ========================================" << endl;
        cout << "                                            Current Grid\n";
        cout << "                               ========================================" << endl;
        for (int i = 0; i < 12; i++)
        {
            if (cards[i].matched || i == reveal1 || i == reveal2)
                cout << "                   [" << cards[i].symbol << "] ";
            else
                cout << "                  [" << i + 1 << "] ";

            if ((i + 1) % 4 == 0)
                cout << endl;
        }
        return 0;
    }

    int playGame() 
{
        while (tries > 0 && pairsMatched < 6) 
        {
            displayGrid();
            cout << "\n                                        Tries left: " << tries;
            int first, second;
            cout << "\n                                        Select first card: ";
            cin >> first;
            cout << "                                        Select second card: ";
            cin >> second;

            if (first < 1 || first > 12 || second < 1 || second > 12 || first == second) 
            {
                cout << "\n                                        Invalid choice! Try again.\n";
                cout << "                                        Press Enter to continue...";
                cin.ignore();
                cin.get();
                system("cls");
                continue;
            }

            first--; second--;

            system("cls");
            displayGrid(first, second); // show both revealed cards
            cout << "\n                                     You selected: " << cards[first].symbol << " and " << cards[second].symbol << endl;

            if (cards[first].symbol == cards[second].symbol &&
                !cards[first].matched && !cards[second].matched) 
            {
                cout << "                                     Pair Matched Successfully!\n";
                cards[first].matched = true;
                cards[second].matched = true;
                pairsMatched++;
                cout << "                                     Pairs Matched: " << pairsMatched << "/6\n";
            }
            else 
            {
                cout << "                                     Pair not matched, unfortunately.\n";
                tries--;
            }

            cout << "\n                                     Press Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
        }

        if (pairsMatched == 6)
            cout << "\n                                  Congratulations! You matched all pairs!\n";
        else
            cout << "\n                                  Game Over! You ran out of tries.\n";

        replayMenu();
        return 0;
    }

    int replayMenu() 
    {
        int choice;
        cout << "\n                                   1. Replay" << endl;
        cout << "                                   2. Exit to Main Menu" << endl;
        cout << "                                   Enter choice: ";
        cin >> choice;
        system("cls");
        if (choice == 1)
            replayChallenge();
        return 0;
    }

    int showInstructions() 
    {
        cout << "\n                                            INSTRUCTIONS:          " << endl;
        cout << "                           1. The grid has 12 cards (6 pairs of symbols)." << endl;
        cout << "                           2. Pick two numbers each turn to reveal the symbols." << endl;
        cout << "                           3. If they match, they stay revealed." << endl;
        cout << "                           4. You have 10 tries to match all pairs." << endl;
        cout << "                           5. After finishing, you can replay or exit." << endl;
        return 0;
    }
};

int main() 
{
    system("color 5F");
    MemoryGame game;
    int choice;

    do 
    {
        cout << "\n                                ====================================\n";
        cout << "                                    ~ The Memory Card Game ~\n";
        cout << "                                ====================================\n";
        cout << "                                        1. Start Challenge\n";
        cout << "                                        2. Instructions\n";
        cout << "                                        3. Exit\n";
        cout << "                                        Enter your choice: ";
        cin >> choice;
        system("cls");

        switch (choice) 
        {
        case 1:
            game.startChallenge();
            system("pause");
            system("cls");
            break;
        case 2:
            game.showInstructions();
            cout << "\n                                   Press Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
            break;
        case 3:
            cout << "                                     Thank you for playing!" << endl;
            break;
        default:
            cout << "                               Invalid choice. Please try again." << endl;
        }
    } 
    while (choice != 3);
    return 0;
}

