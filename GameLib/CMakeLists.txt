project(GameLib)

set(SOURCE_FILES pch.h
        GameView.cpp
        GameView.h
        MainFrame.cpp
        MainFrame.h
        ids.h
        Game.cpp
        Game.h
        Game.cpp
        Game.h
        Item.cpp
        Item.h
        LevelLoader.cpp
        LevelLoader.h
        Soundboard.cpp
        Soundboard.h
        Track.cpp
        Track.h
        Note.cpp
        Note.h
        Music.cpp
        Music.h
        Scoreboard.cpp
        Scoreboard.h
        Meter.cpp
        Meter.h
        Meter.cpp
        ItemVisitor.cpp
        ItemVisitor.h
        TrackGetterVisitor.cpp
        TrackGetterVisitor.h
        Sound.cpp
        Image.cpp
        Image.h
        Keyboard.cpp
        Keyboard.h
        SoundboardGetterVisitor.cpp
        SoundboardGetterVisitor.h
        SoundVisitor.cpp
        SoundVisitor.h
        LongSoundVisitor.cpp
        LongSoundVisitor.h
        GameState.h
        NoteGetterVisitor.cpp
        NoteGetterVisitor.h
        GameView.cpp
        ScoreboardGetterVisitor.cpp
        ScoreboardGetterVisitor.h
        Score.cpp
        Score.h
)

set(wxBUILD_PRECOMP OFF)
find_package(wxWidgets COMPONENTS core base xrc html xml REQUIRED)

include(${wxWidgets_USE_FILE})

add_library(${PROJECT_NAME} STATIC ${SOURCE_FILES})

target_link_libraries(${PROJECT_NAME} ${wxWidgets_LIBRARIES})

target_precompile_headers(${PROJECT_NAME} PRIVATE pch.h)