/**
 * @file GameState.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * Stores the data to describe this game state.
 */

#ifndef SPARTANHERO_GAMESTATE_H
#define SPARTANHERO_GAMESTATE_H

/**
 * Enumerations for the different states a game can be in.
 */
enum class GameState {
    Starting,        // The game is in the initial starting state
    Playing,         // The game is in the normal playing state
    LevelCompleted,  // A level has been completed
    Transitioning    // The game is transitioning between levels or states
};

#endif //SPARTANHERO_GAMESTATE_H
