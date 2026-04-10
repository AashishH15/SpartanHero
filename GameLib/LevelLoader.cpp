/**
 * @file LevelLoader.cpp
 * @author Aashish Harishchandre, Elijah Gleckler, Noah Austad, Eli Asmar, Shahaab Ali
 * Class to load levels from files
 */

#include "pch.h"
#include <sstream>
#include "LevelLoader.h"
#include "Note.h"
#include "TrackGetterVisitor.h"
#include "Track.h"
#include "Image.h"
#include "Music.h"
#include "Meter.h"
#include "Soundboard.h"
#include "SoundboardGetterVisitor.h"
#include "Scoreboard.h"



using namespace std;

/**
 * Loads level information from XML
 * @param filePath path to level config xml file
 */
void LevelLoader::LoadLevelFromXML(const std::wstring &filePath)
{

    // Loop through the file and load the level
    wxXmlDocument xmlDoc;
    if(!xmlDoc.Load(filePath))
    {
        wxMessageBox(L"Unable to load level configuration file");
        return;
    }

    // A function in Game that clears all items from item vector
    // prepares for new level
    mGame->Clear();

    // Get the XML document root node
    auto root = xmlDoc.GetRoot();

    // The root is the 'level' node with the information for the level size
    int levelWidth;
    int levelHeight;
    wstring levelSizeString = root->GetAttribute(L"size", L"1304,900").ToStdWstring();


    // Split up the levelSizeString into a width and height
    int indexOfComma = levelSizeString.find(L",");

    levelWidth = stoi(levelSizeString.substr(0, indexOfComma));
    levelHeight = stoi(levelSizeString.substr(1 + indexOfComma));


    // Now set the Game to have the correct dimensions:
    mGame->SetLevelSize(levelWidth, levelHeight);


    // Traverse the children of the root
    auto child = root->GetChildren();
    for( ; child; child=child->GetNext())
    {
        auto name = child->GetName();

        if(name == L"audio")
        {
            LoadAudioXml(child);
        }

        else if(name == L"declarations")
        {
            LoadDeclarationXml(child);
        }

        else if(name == L"items")
        {
            LoadItemPositionXml(child);
        }

        else if(name == L"music")
        {
            LoadMusicXml(child);
        }

    }


    // Now, finally, add all the items to the Game
    // THis should put them in the correct drawing order,
    // since they were added to mItems in the order they
    // appeared under the 'items' node.
    for (auto& item : mItems)
    {
        mGame->AddItem(item); // Add items to the game
    }


}


/**
 * Loads audio information from XML
 * @param audioNode wxXmlNode from the 'audio' node from the config file
 */
void LevelLoader::LoadAudioXml(wxXmlNode* audioNode)
{
    if (audioNode->GetName() == L"audio")
    {
        auto child = audioNode->GetChildren();

        for (; child; child = child->GetNext())
        {
            auto name = child->GetName();
            if (name == L"sound")
            {
                wstring soundName = child->GetAttribute(L"name").ToStdWstring();
                // Insert the sound node into the mSounds map
                mSounds[soundName] = *child;

            }
        }
    }
}


/**
 * Loads sound information from XML
 * @param soundNode wxXmlNode from the 'sound' node from the config file
 * @return unique pointer to the sound object
 */
unique_ptr<Sound> LevelLoader::LoadSound(wxXmlNode soundNode)
{
    wstring audioFilePath = L"audio/" + soundNode.GetAttribute(L"audio").ToStdWstring();
    // Load the sound using the Sound constructor
    std::unique_ptr<Sound> sound = std::make_unique<Sound>(mAudioEngine, audioFilePath, 1.0f,
                                                           soundNode.GetAttribute(L"long", L"false") == L"true" );

    return sound;
}




/**
 * Loads all the Note objects from the 'music' node
 * @param musicNode wxXmlNode from the 'music' node from the config file
 */
void LevelLoader::LoadMusicXml(wxXmlNode* musicNode)
{

    // We only want to do any of this if we have some Sounds loaded
    // and we actually have Note declarations to draw from...
    if (!mSounds.empty() && !mDeclarations.empty())
    {
        // Check we have the right node...
        if (musicNode->GetName() == L"music")
        {

            // <music beats-per-minute="100.0" beats-per-measure="4" measures="9" backing="BACK">
            // Get the information from the music node itself...
            double beatsPerMinute;
            int beatsPerMeasure;
            int measures;
            wstring backingTrackName;

            musicNode->GetAttribute(L"beats-per-minute", L"120.0").ToDouble(&beatsPerMinute);
            musicNode->GetAttribute(L"beats-per-measure", L"4").ToInt(&beatsPerMeasure);
            musicNode->GetAttribute(L"measures", L"120.0").ToInt(&measures);
            backingTrackName = musicNode->GetAttribute(L"backing", L"NO BACKING TRACK FOUND").ToStdWstring();

            // Find the actual initialized sound
            auto backingTrackSoundNode = mSounds.find(backingTrackName)->second;
            unique_ptr<Sound> backingTrackSound = LoadSound(backingTrackSoundNode);

            // Create the Music object
            shared_ptr<Music> levelMusic = make_shared<Music>(beatsPerMinute, beatsPerMeasure, measures, std::move(backingTrackSound));
            // Where does the Music object go???
            // multiple places need to know about the music beats, timing, etc.
            // so we'll send this point over to Game so it can sequence events
            mGame->SetMusic(levelMusic);


            // Now all the information is in the 'note' children
            auto child = musicNode->GetChildren();


            // This loop syntax is truly strange... using Dr. Owen's code...
            for(; child; child = child->GetNext())
            {

                // Get this first child node
                auto name = child->GetName();

                // Make sure it's a note
                if(name == L"note")
                {

                    // Attributes we need from this 'note' node
                    wstring noteId;
                    wstring soundName;
                    int measure;
                    double beat;
                    double duration;

                    // Yoink the attributes from the node
                    noteId = child->GetAttribute(L"id", L"t1").ToStdWstring();
                    soundName = child->GetAttribute(L"sound", L"C4").ToStdWstring();
                    child->GetAttribute(L"measure", L"0").ToInt(&measure);
                    child->GetAttribute(L"beat", L"0").ToDouble(&beat);
                    child->GetAttribute(L"duration", L"0").ToDouble(&duration);

                    // We'll need some additional information from the 'declarations' node:
                    int trackNum;
                    shared_ptr<Track> trackPtr = nullptr;
                    wstring imgFilename = L"images/";
                    wstring sizeString;
                    double tolerance;
                    double bmapWidth;
                    double bmapHeight;

                    // Match it to the Declarations 'note' id to find this out!
                    wxXmlNode* declarationsNode = (mDeclarations.find(noteId))->second;

                    // Just to be sure...
                    if (declarationsNode != nullptr)
                    {
                        declarationsNode->GetAttribute(L"track", L"0").ToInt(&trackNum);
                        imgFilename += declarationsNode->GetAttribute(L"image", L"NO IMAGE FOUND").ToStdWstring();
                        sizeString = declarationsNode->GetAttribute(L"size", "0,0").ToStdWstring();
                        declarationsNode->GetAttribute(L"tolerance", L"0").ToDouble(&tolerance);
                    }

                    // Split up the keySizeString into a width and height
                    int indexOfComma = sizeString.find(L",");
                    bmapWidth = stoi(sizeString.substr(0, indexOfComma));
                    bmapHeight = stoi(sizeString.substr(1 + indexOfComma));


                    // Before we construct a Note, we need its sound, too!
                    unique_ptr<Sound> sound;


                    // It's imperative to check that this sound was actually loaded, I guess...
                    auto soundIndex= mSounds.find(soundName);
                    if (soundIndex != mSounds.end())
                    {

                        // The sound was found, now get it
                        auto soundNode = soundIndex->second;
                        sound = LoadSound(soundNode);
                    }
                    else
                    {
                        // The sound was not found in the map! Perhaps it wasn't present in the xml config...
                        cout << "Uh-oh... " <<
                        "an indexed sound name of " << soundName << " was never successfully loaded!" << endl <<
                        "Please check the configuration file to make sure a sound named " <<
                        soundName << " is present in the content of the <audio> node." << endl;

                        // We'll set this to nullptr just to make it obvious that
                        // this sound could not be properly loaded from the xml file
                        sound = nullptr;
                        // Then, Note can have its own error handling for when Note::mSound = nullptr

                    }

                    // Create the Note object!! (or rather, a smart pointer to it
                    shared_ptr<Note> note = make_shared<Note>(  mGame, imgFilename, bmapWidth, bmapHeight,
                                                                measure, beat, duration, tolerance,
                                                                std::move(sound));

                    // also... this. This will help game know whether or not to draw the
                    // Notes, since all Note Id's start with t.
                    note->SetId(noteId);

                    // ... and add it to the list of items!
                    mItems.push_back(note);


                    /*
                     * Now trackPtr, declarationsNode, tracks, sound all fall out of scope.
                     * These are the pointers we used in this block. We're ok though:
                     *
                     * - trackPtr points at a track that will be deleted later
                     * - declarationsNode points at a wxXmlNode that will be deleted later
                     * - track is a vector of shared_ptr, so all those Tracks will still exist
                     *      and be deleted later when their Soundboard is destructed
                     * - sound is a shared_ptr to a Sound that should only be deleted after
                     *      its Note, the last remaining holder of its pointer, is deleted
                     *
                     * So, there shouldn't be any leaks...
                     *
                     */

                }

            } // end of for loop on 'note' nodes

        }

    }

}




/**
 * Loads level information from XML
 * @param node node of declaration XML node
 *
 * Loads the declarations nodes
 */
void LevelLoader::LoadDeclarationXml(wxXmlNode* node)
{
    // Now all the information is in the 'note' children
    auto child = node->GetChildren();

    // This loop syntax is truly strange... using Dr. Owen's code...
    for(; child; child = child->GetNext())
    {
        // Get this first child node
        auto name = child->GetName().ToStdWstring();

        if(name == L"image")
        {
            wstring id = child->GetAttribute(L"id").ToStdWstring();

            string size = child->GetAttribute(L"size").ToStdString();
            stringstream ss(size);
            string xSizeStr, ySizeStr;

            // Parse the string and convert to integers
            std::getline(ss, xSizeStr, ',');
            std::getline(ss, ySizeStr);
            double xSize = stod(xSizeStr);
            double ySize = stod(ySizeStr);

            wstring imageName = L"images/" + child->GetAttribute(L"image").ToStdWstring();

            shared_ptr<Image> image = make_shared<Image>(mGame, imageName, xSize, ySize, id);

            mItems.push_back(image);


        }



        if (name == L"sound-board")
        {
            //<sound-board id="i622" size="726,545" size-beats="4" top-width="300" image="sound-board.png" cover="sound-board-cover.png" />
            wstring sizeString;
            int sizeBeats;
            int topWidth;
            wstring bgImageFilename;
            wstring coverImageFilename;

            // Grab all the data
            sizeString = child->GetAttribute(L"size", L"726,545").ToStdWstring();
            child->GetAttribute(L"size-beats", L"4").ToInt(&sizeBeats);
            child->GetAttribute(L"top-width", L"300").ToInt(&topWidth);
            bgImageFilename = child->GetAttribute(L"image", L"NO IMAGE FOUND").ToStdWstring();
            coverImageFilename = child->GetAttribute(L"cover", L"NO IMAGE FOUND").ToStdWstring();

            // Split up the size string
            int indexOfComma = sizeString.find(L",");
            double bmapWidth = stoi(sizeString.substr(0, indexOfComma));
            double bmapHeight = stoi(sizeString.substr(1 + indexOfComma));

            // Set up the image resource filepaths
            wstring bgImageFilepath = L"images/" + bgImageFilename;
            wstring coverImageFilepath = L"images/" + coverImageFilename;

            // Construct the Soundboard
            shared_ptr<Soundboard> soundBoard = make_shared<Soundboard>(mGame, bgImageFilepath, coverImageFilepath,
                                                                        bmapWidth, bmapHeight, topWidth, sizeBeats);

            // Add it to the Game!
            mItems.push_back(soundBoard);
        }




        if (name == L"score-board")
        {
            wstring id = child->GetAttribute(L"id").ToStdWstring();

            string size = child->GetAttribute(L"size").ToStdString();
            stringstream ss(size);
            string xSizeStr, ySizeStr;

            // Parse the string and convert to integers
            std::getline(ss, xSizeStr, ',');
            std::getline(ss, ySizeStr);
            double xSize = stod(xSizeStr);
            double ySize = stod(ySizeStr);

            wstring imageName = L"images/" + child->GetAttribute(L"image").ToStdWstring();

            shared_ptr<Scoreboard> scoreboard = make_shared<Scoreboard>(mGame, imageName, xSize, ySize, id);

            mItems.push_back(scoreboard);
        }




        if (name == L"meter")
        {
            wstring id = child->GetAttribute(L"id").ToStdWstring();

            string size = child->GetAttribute(L"size").ToStdString();
            stringstream ss(size);
            string xSizeStr, ySizeStr;

            // Parse the string and convert to integers
            std::getline(ss, xSizeStr, ',');
            std::getline(ss, ySizeStr);
            double xSize = stod(xSizeStr);
            double ySize = stod(ySizeStr);

            wstring imageName = L"images/" + child->GetAttribute(L"image").ToStdWstring();

            wstring needleImageName = L"images/" + child->GetAttribute(L"needle").ToStdWstring();
            wstring coverImageName = L"images/" + child->GetAttribute(L"cover").ToStdWstring();

            shared_ptr<Meter> meter = make_shared<Meter>(mGame, imageName, xSize, ySize, id, needleImageName, coverImageName);

            mItems.push_back(meter);

        }




        if (name == L"note")
        {
            wstring id = child->GetAttribute(L"id").ToStdWstring();
            mDeclarations[id] = child;
        }

    }

}







/**
 * Loads level information from XML
 * @param node node of declaration XML node
 */
void LevelLoader::LoadItemPositionXml(wxXmlNode* node)
{

    auto child = node->GetChildren();

    for(; child; child = child->GetNext())
    {

        wstring nodeName = child->GetName().ToStdWstring();

        if(nodeName == L"image" || nodeName == L"sound-board" || nodeName == L"score-board" || nodeName == L"meter" || nodeName == L"note")
        {

            string id = child->GetAttribute(L"id").ToStdString();

            auto item = this->FindByID(id);
            if (item != nullptr)
            {
                item->XmlLoadItem(child);
            }

        }



        // Handle a soundboard
        if (nodeName == L"sound-board")
        {
            // we need a soundboard object... to properly call Soundboard::XmlLoadItem
            // So, use this handy visitor
            SoundboardGetterVisitor sbgv;
            this->AcceptVisitor(&sbgv);
            // Now, sbgv should be storing the last soundboard visitor it came across
            Soundboard* soundBoard = sbgv.GetSoundboard();

            // but, we just need to make sure
            if (soundBoard != nullptr)
            {
                // Load the 'item' node data from this child node!
                soundBoard->XmlLoadItem(child);
            }

        }

    }

}




shared_ptr<Item> LevelLoader::FindByID(const std::string& id)
{
    for (auto& item : mItems)
    {
        if (item->GetId() == id)
        {
            return item;
        }
    }
    return nullptr;
}



/**
 * Accept a visitor for the collection
 *
 * @param visitor The visitor for the collection
 */
void LevelLoader::AcceptVisitor(ItemVisitor* visitor)
{
    for (auto item : mItems)
    {
        item->AcceptVisitor(visitor);
    }
}



void LevelLoader::AcceptSoundVisitor(SoundVisitor& visitor) const {
//    for (const auto& soundPair : mSounds) {
//        auto sound = LoadSound(soundPair.second);
//        visitor.VisitSound(soundPair.first, sound.GetFilePath(), sound.IsLong());
//    }
}
