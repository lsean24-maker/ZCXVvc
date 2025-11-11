#ifndef CODE_H
#define CODE_H

#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>

// ===== Enums carried from A07 =====
enum class PlayerPosition { QB, RB, WR, TE, NUM_POSITIONS };
enum class Play { PASSING, RUSHING, NUM_PLAYS };

// ===== Stats & core structs =====
struct PlayerStats {
    int num_pass_attempts;
    int num_pass_completions;
    int num_rush_attempts;
    int num_touchdowns;
    int yards_passing;
    int yards_rushing;
};

struct Player {
    std::string name;
    PlayerPosition position;
    std::string team;
    int jersey_number; // initialize -1 when creating
    int rating;        // non-negative
    PlayerStats game_stats;
};

struct Team {
    std::string name;
    std::vector<Player> roster;
};

struct Scoreboard {
    int home_score;
    int away_score;
    int current_down;
    int yards_to_go;
    std::string possession; // "home" or "away"
};

enum class GameState { PREGAME, PLAYTIME, HALFTIME, END, MAX_STATES };

struct Game {
    Team* home_team = nullptr;
    Team* away_team = nullptr;
    Scoreboard* scoreboard = nullptr;
};

enum class Error { SUCCESS, INVALID, MISSING, UNAVAILABLE, NUM_ERRORS };

// ===== Roster I/O =====
void loadTeam(Team* team, std::ifstream& fin);
std::string chooseOpponent(const std::string& current_team,
                           const std::vector<std::string>& teams,
                           int seed);
void saveGameStats(Team* home, Team* away);

// ===== CLI (roster) =====
Error displayPlayers(const std::string& teamName);
Error addPlayer(const std::string& teamName,
                const std::string& playerName,
                const std::string& positionStr,
                int jersey,
                int rating);
void help();
Error processRosterCommands();

// ===== Game + FSM entry points =====
Error playGame(const std::vector<std::string>& teamNames);
void simulatePregame(Game* game, int seed);
void simulateGameDay(Game* game, int seed);
void simulateHalftime(Game* game);
void simulateEndgame(Game* game);

// ===== A07-style utilities using integer-seed RNG (no <random>) =====
bool observeBernoulli(double p, int seed);
int observeUniformInt(int a, int b, int seed);

// team helpers
Player& getQB(Team* t);
Player& getPlayer(Team* t, PlayerPosition pos, int seed);

// game helpers
int getPlay(Team* offense, int seed);
double calcPlayProb(Team* offense);
bool execPassingPlay(Team* offenseQBTeam, Player& receiver,
                     Scoreboard* sb, int seed);
bool execRushingPlay(Team* rushingTeam, Player& runner,
                     Scoreboard* sb, int seed);
void simulatePossession(Team* offense, Scoreboard* sb, int seed);

// display helpers
void displayScoreboard(const std::string& homeName,
                       const std::string& awayName,
                       const Scoreboard* sb);
void displayTeamStats(Team* t);

#endif // CODE_H
