#ifndef ROCK_PAPER_SCISSORS_H
#define ROCK_PAPER_SCISSORS_H

#include <string>

std::string getHumanChoice();
std::string getComputerChoice();

std::string determineWinner(const std::string& human, const std::string& computer);

void updateScores(const std::string& winner, int& humanScore, int& computerScore);

void printRoundSummary(const std::string& human, const std::string& computer,
                       const std::string& winner, int humanScore, int computerScore);

void announceTournamentWinner(int humanScore, int computerScore);

void runRockPaperScissors();

#endif
