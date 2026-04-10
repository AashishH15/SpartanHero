/**
 * @file Score.h
 * @author Elijah Gleckler
 *
 * Keeps track of the score in the game
 */

#ifndef PROJECT1_GAMELIB_SCORE_H
#define PROJECT1_GAMELIB_SCORE_H


/**
 * Keeps track of the game's score
 */
class Score
{
private:

    /// The actual score
    int mScore;

public:

    /**
     * @brief Updates the score.
     */
    void UpdateScore();

    /**
     * @return the curent score of the game
     */
    int GetScore() { return mScore; }


};

#endif //PROJECT1_GAMELIB_SCORE_H
