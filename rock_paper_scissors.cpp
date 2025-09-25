#include "pch.h"
#include "rock_paper_scissors.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <cctype>
#include <iomanip>

using std::cout;
using std::cin;
using std::endl;
using std::string;


static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    return s;
}

std::string getHumanChoice() {
    while (true) {
        cout << "\nEnter your choice (rock, paper, scissors) or 'quit' to end: ";
        string in;
        if (!std::getline(cin, in)) {
            return "quit";
        }
        in = toLower(in);
        if (in == "quit" || in == "rock" || in == "paper" || in == "scissors") {
            return in;
        }
        cout << "Invalid option. Please type 'rock', 'paper', 'scissors', or 'quit'.\n";
    }
}

std::string getComputerChoice() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dist(0, 2);
    const char* opts[3] = {"rock", "paper", "scissors"};
    return opts[dist(gen)];
}

std::string determineWinner(const std::string& human, const std::string& computer) {
    if (human == computer) return "draw";
    if ((human == "rock"     && computer == "scissors") ||
        (human == "scissors" && computer == "paper")    ||
        (human == "paper"    && computer == "rock")) {
        return "human";
    }
    return "computer";
}

void updateScores(const std::string& winner, int& humanScore, int& computerScore) {
    if (winner == "human") ++humanScore;
    else if (winner == "computer") ++computerScore;
}

void printRoundSummary(const std::string& human, const std::string& computer,
                       const std::string& winner, int humanScore, int computerScore) {
    cout << "\n--- Round Summary ---\n";
    cout << "You:      " << human    << "\n";
    cout << "Computer: " << computer << "\n";
    string msg = (winner == "draw" ? "It's a draw!" : (winner == "human" ? "You win the round!" : "Computer wins the round!"));
    cout << msg << "\n";
    cout << "Score => You: " << humanScore << " | Computer: " << computerScore << "\n";
}

void announceTournamentWinner(int humanScore, int computerScore) {
    cout << "\n=============================\n";
    cout << "      Tournament Result      \n";
    cout << "=============================\n";
    cout << "Final Score => You: " << humanScore << " | Computer: " << computerScore << "\n";
    if (humanScore > computerScore)      cout << "Congrats! You won!\n";
    else if (computerScore > humanScore) cout << "Computer won.\n";
    else                                  cout << "It's a draw.\n";
}


void runRockPaperScissors() {
    int humanScore = 0, computerScore = 0;
    while (true) {
        std::string human = getHumanChoice();
        if (human == "quit") break;
        std::string comp  = getComputerChoice();
        std::string winner = determineWinner(human, comp);
        updateScores(winner, humanScore, computerScore);
        printRoundSummary(human, comp, winner, humanScore, computerScore);
    }
    announceTournamentWinner(humanScore, computerScore);
}
