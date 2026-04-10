/**
 * @file LevelLoader.h
 * @author Aashish Harishchandre, Elijah Gleckler, Noah Austad, Eli Asmar, Shahaab Ali
 * Class to load levels from files
 */

#ifndef PROJECT1_LEVELLOADER_H
#define PROJECT1_LEVELLOADER_H


#include <map>

#include "Game.h"
#include "Sound.h"
#include "SoundVisitor.h"



/**
 * Class to load levels from files
 * This class is responsible for loading levels from XML files
 */
class LevelLoader {
private:
    /// An object that describes our game
    Game* mGame;

    /// Vector to store items from XML file
    std::vector<std::shared_ptr<Item>> mItems;

    /// A map of string sound names to all the loaded Sound objects this Game might use
    std::map<std::wstring, wxXmlNode> mSounds;

    /// A map of ids to 'declaration' nodes!
    std::map<std::wstring, wxXmlNode*> mDeclarations;

    /// @brief miniaudio engine for audio processing
    ma_engine* mAudioEngine; //. miniaudio engine for audio processing

    void LoadDeclarationXml(wxXmlNode *node);

    void LoadMusicXml(wxXmlNode *musicNode);

    void LoadAudioXml(wxXmlNode* audioNode);

    std::unique_ptr<Sound> LoadSound(wxXmlNode soundNode);

public:

    // Delete the default constructor!
    LevelLoader() = delete;

    /**
     * Constructor
     * @param game Pointer to the game this LevelLoader loads levels for
     */
    LevelLoader(Game* game) : mGame(game), mAudioEngine(game->GetAudioEngine()) {}

    void LoadLevelFromXML(const std::wstring& filePath);

    void LoadItemPositionXml(wxXmlNode *node);

    /**
     * @brief Get the sounds associated with the level
     *
     * @return std::vector<Sound>& The sounds associated with the level
     */
    const std::map<std::wstring, wxXmlNode>& GetSounds() const { return mSounds; }

    void AcceptVisitor(ItemVisitor *visitor);

    /**
     * @brief Accepts a SoundVisitor and allows it to visit the sounds
     *
     * @param visitor The SoundVisitor to accept
     */
    void AcceptSoundVisitor(SoundVisitor& visitor) const;

    /**
    * @brief Finds an Item by its ID
    *
    * @param id The ID of the Item to find
    * @return std::shared_ptr<Item> The Item with the given ID, or nullptr if no such Item exists
    */
    std::shared_ptr<Item> FindByID(const std::string &id);



};


#endif //PROJECT1_LEVELLOADER_H
