//
// Created by jnf10 on 1/27/2026.
//

#ifndef MSP430_PROJECT_SCOREBOARD_H
#define MSP430_PROJECT_SCOREBOARD_H


class scoreboard {
    public:
        scoreboard();
        ~scoreboard();
        void increment_team_1_score();
        void increment_team_2_score();
        int get_team_1_score() const;
        int get_team_2_score() const;

    private:
        int team_1_score;
        int team_2_score;
};


#endif //MSP430_PROJECT_SCOREBOARD_H