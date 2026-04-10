/**
 * @file Scoreboard.h
 * @author Eli Asmar, Elijah Gleckler, Aashish Harishchandre, Noah Austad, Shahaab Ali
 *
 *
 */
#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include "Item.h"
#include <wx/graphics.h>
#include <memory>

// Forward declaration of Game, if Game.h is not included before this header
class Game;

/**
 * @class Scoreboard
 * This class represents a scoreboard in the game.
 *
 * The scoreboard is responsible for tracking and displaying the player's score.
 * It updates the score based on the player's actions and displays it in a graphical format.
 * It also handles the countdown before the level begins and updates the beat and measure information.
 */
class Scoreboard : public Item
{
public:

    /**
     * @brief Constructs a new Scoreboard object.
     * @param game Pointer to the Game object.
     * @param filename The filename of the scoreboard.
     * @param bmapWidth The width of the bitmap.
     * @param bmapHeight The height of the bitmap.
     * @param id The id of the scoreboard.
     */
    Scoreboard(Game* game, const std::wstring& filename, double bmapWidth, double bmapHeight, std::wstring& id);

    /**
     * @brief Loads the Scoreboard data from an XML node.
     * @param node The XML node to load data from.
     */
    void LoadFromXmlNode(const wxXmlNode* node);

    /**
     * @brief Draws the Scoreboard on the graphics context.
     * @param graphics The graphics context to draw on.
     */
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /**
     * @brief Updates the score.
     */
    void UpdateScore();

    /**
     * @brief Adds a score bonus to the player's score.
     * @param note The note that the player hit.
     * @param currentBeat The current beat of the song.
     * @param autoPlayOn Is the autoplay feature on?
     */
    void AddScoreBonus(Note* note, double currentBeat, bool autoPlayOn);

    /**
     * @brief Accepts a visitor to perform operations on the Scoreboard.
     * @param visitor The visitor to accept.
     */
    virtual void AcceptVisitor(ItemVisitor* visitor) override;

    /**
     * @brief Sets the level about to begin status.
     * @param isAboutToBegin The status to set.
     */
    void SetLevelAboutToBegin(bool isAboutToBegin);

    /**
     * @brief Sets the countdown value.
     * @param countdown The countdown value to set.
     */
    void SetCountdown(int countdown);

    /**
     * @brief Decreases the countdown value by one.
     */
    void DecreaseCountdown();

    /**
     * @brief Updates the beat value.
     * @param absoluteBeat The beat value to update.
     */
    void UpdateBeat(double absoluteBeat);

private:

    /// @brief The player's score.
    int mScore = 0;

    /// @brief The status of whether the level is about to begin.
    bool mIsLevelAboutToBegin;

    /// @brief The countdown value.
    int mCountdown = 4;

    /// @brief The status of whether the level is about to begin.
    int mMeasure = 1;

    /// @brief The countdown value.
    int mBeat = 1;
};

#endif //SCOREBOARD_H
