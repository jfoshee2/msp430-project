//
// Created by jnf10 on 1/27/2026.
//

#include "scoreboard.h"

scoreboard::scoreboard() {
    this -> team_1_score = 0;
    this -> team_2_score = 0;
}

scoreboard::~scoreboard() {

}

void scoreboard::increment_team_1_score() {
    this -> team_1_score++;
}

void scoreboard::increment_team_2_score() {
    this -> team_2_score++;
}

int scoreboard::get_team_1_score() const {
    return this -> team_1_score;
}

int scoreboard::get_team_2_score() const {
    return this -> team_2_score;
}
