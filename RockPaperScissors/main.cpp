#include <iostream>
#include <fstream>
#include <ctime>

//1-Rock 2-Paper 3-Scissors
int choice;
int computerChoice;
int navigator = 0;
int totalWins = 0;
int totalLosses = 0;
int totalDraws = 0;
int totalGames = 0;

void getStats(){
    int counter = 0;
    std::string text;
    std::ifstream stats;
    stats.open("stats.txt");
    if(stats.is_open()){
        while (std::getline(stats, text)){
            counter++;
            switch (counter) {
                case 2:
                    totalWins = stoi(text);
                    break;
                case 4:
                    totalLosses = stoi(text);
                    break;
                case 6:
                    totalDraws = stoi(text);
                    break;
                case 8:
                    totalGames = stoi(text);
                    break;
            }
        }
        stats.close();
    }
    // Keine Fehlermeldung, falls Datei nicht existiert (Erststart)
}
void writeStats(){
    std::ofstream stats;
    stats.open("stats.txt");
    if(stats.is_open()){
        stats << "Wins:\n";
        stats << totalWins << '\n';
        stats << "Losses:\n";
        stats << totalLosses << '\n';
        stats << "Draws:\n";
        stats << totalDraws << '\n';
        stats << "Total Games:\n";
        stats << totalGames << '\n';
        stats.close();
    }else{
        std::cout << "unable to open statsfile";
    }
}
void getComputerChoice(){
    computerChoice = rand() % 3 + 1;
}
void getPlayerChoice(){
    std::cout << "************************************\n";
    std::cout << "Please Choose!\n";
    std::cout << "1 - Rock\n";
    std::cout << "2 - Paper\n";
    std::cout << "3 - Scissors\n";
    std::cout << "Your Choice: ";
    std::cin >> choice;
}
int getWinner(){
    int winner;
    if (choice == 1){
        switch (computerChoice){
            case 1: 
                winner = 3;
                break;
            case 2:
                winner = 1;
                break;
            case 3:
                winner = 2;
                break;
        }
    } else if (choice == 2) {
        switch (computerChoice){
            case 1: 
                winner = 2;
                break;
            case 2:
                winner = 3;
                break;
            case 3:
                winner = 1;
                break;
        }
    } else if (choice == 3) {
        switch (computerChoice){
            case 1: 
                winner = 1;
                break;
            case 2:
                winner = 2;
                break;
            case 3:
                winner = 3;
                break;
        }
    }
    return winner;
}
void handleWin(){
    getStats();
    totalWins++;
    totalGames++;
    writeStats();
    std::cout << "You Won! - Stats are updated. The Computer had: " << computerChoice << '\n';
    std::cout << "Press Enter to continue!\n";
    std::cin.ignore();
    std::cin.get();
}
void handleLoss(){
    getStats();
    totalLosses++;
    totalGames++;
    writeStats();
    std::cout << "You Lost! - Stats are updated. The Computer had: " << computerChoice << '\n';
    std::cout << "Press Enter to continue!\n";
    std::cin.ignore();
    std::cin.get();
}
void handleDraw(){
    getStats();
    totalDraws++;
    totalGames++;
    writeStats();
    std::cout << "You Drew! - Stats are updated. The Computer had: " << computerChoice << '\n';
    std::cout << "Press Enter to continue!\n";
    std::cin.ignore();
    std::cin.get();
}
void startGame(){
    int winner; //1-Computer 2-Player 3-draw
    getComputerChoice();
    getPlayerChoice();
    while ((choice < 1) || (choice > 3)) {
        std::cout << choice << " is not a valid number. Please Try again!\n";
        getPlayerChoice();
    }
    winner = getWinner();
    switch (winner){
        case 1:
            handleLoss();
            break;
        case 2:
            handleWin();
            break;
        case 3:
            handleDraw();
            break;
    }
}
void showStats(){
    getStats();
    std::cout << "*********************\n";
    std::cout << "These are your stats!\n";
    std::cout << "*********************\n";
    std::cout << "Total Games: " << totalGames << '\n';
    std::cout << "Total Wins: " << totalWins << '\n';
    std::cout << "Total Losses: " << totalLosses << '\n';
    std::cout << "Total Draws: " << totalDraws << '\n';
    std::cout << "*********************\n";
    std::cout << "Press Enter to Continue\n";
    std::cin.ignore();
    std::cin.get();
}
void showMenu(){
    std::cout << "************************************\n";
    std::cout << "Welcome to Rock Paper Scissors!\n";
    std::cout << "************************************\n";
    std::cout << "1 - Play\n";
    std::cout << "2 - Statistics\n";
    std::cout << "3 - Exit Game\n";
    std::cout << "Please Choose what to do! (Type 1-3): ";
    std::cin >> navigator;
}

int main() {
    int wrongTries = 0;
    srand(time(0));
    while (navigator != 3) {
        showMenu();
        switch (navigator) {
            case 1:
                wrongTries = 0;
                startGame();
                break;
            case 2:
                wrongTries = 0;
                showStats();
                break;
            case 3:
                wrongTries = 0;
                break;
            default:
                std::cout << "Invalid Selection! Try again.";
                wrongTries++;
                break;
        }
    }
    return 0;
}