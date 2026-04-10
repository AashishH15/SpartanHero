#include <pch.h>
#include <gtest/gtest.h>
#include <Game.h>
#include <LevelLoader.h>
#include <Item.h>

class LevelLocationTest : public ::testing::Test {
protected:
    std::unique_ptr<Game> game;
    std::unique_ptr<LevelLoader> levelLoader;

    void SetUp() override {
        game = std::make_unique<Game>(nullptr);
        levelLoader = std::make_unique<LevelLoader>(game.get());
    }
};

TEST_F(LevelLocationTest, LoadItemPositionLevel0) {
    levelLoader->LoadLevelFromXML(L"levels/level0.xml");

    ASSERT_NE(game->FindByID("i600"), nullptr); // background image
    std::cout << "background found" << std::endl;
    ASSERT_NE(game->FindByID("i871"), nullptr); // scoreboard
    std::cout << "scoreboard found" << std::endl;
//    ASSERT_NE(game->FindByID("i622"), nullptr); // soundboard
//    std::cout << "soundboard found" << std::endl;
    ASSERT_NE(game->FindByID("i921"), nullptr); // meter
    std::cout << "meter found" << std::endl;


    for (const auto& item : *game->GetItems()) {
        //std::cout << "Item ID: " << item->GetId() << std::endl;
    }

}

TEST_F(LevelLocationTest, LoadItemPositionLevel1) {
    levelLoader->LoadLevelFromXML(L"levels/level1.xml");

    ASSERT_NE(game->FindByID("i600"), nullptr); // background image
    ASSERT_NE(game->FindByID("i871"), nullptr); // scoreboard
//    ASSERT_NE(game->FindByID("i622"), nullptr); // soundboard
    ASSERT_NE(game->FindByID("i921"), nullptr); // meter

    for (const auto& item : *game->GetItems()) {
        //std::cout << "Item ID: " << item->GetId() << std::endl;
    }

    auto item = game->FindByID("i600");
    ASSERT_NE(item, nullptr);
    EXPECT_DOUBLE_EQ(item->GetX(), 652.0);
    EXPECT_DOUBLE_EQ(item->GetY(), 450.0);

    item = game->FindByID("i601");
    ASSERT_NE(item, nullptr);
    EXPECT_DOUBLE_EQ(item->GetX(), 1010.0);
    EXPECT_DOUBLE_EQ(item->GetY(), 640.0);

    item = game->FindByID("i603");
    ASSERT_NE(item, nullptr);
    EXPECT_DOUBLE_EQ(item->GetX(), 215.0);
    EXPECT_DOUBLE_EQ(item->GetY(), 570.0);
}

TEST_F(LevelLocationTest, LoadItemPositionLevel2) {
    levelLoader->LoadLevelFromXML(L"levels/level2.xml");

    ASSERT_NE(game->FindByID("i600"), nullptr); // background image
    ASSERT_NE(game->FindByID("i871"), nullptr); // scoreboard
//    ASSERT_NE(game->FindByID("i622"), nullptr); // soundboard
    ASSERT_NE(game->FindByID("i921"), nullptr); // meter

    for (const auto& item : *game->GetItems()) {
        //std::cout << "Item ID: " << item->GetId() << std::endl;
    }

    auto item = game->FindByID("i600");
    ASSERT_NE(item, nullptr);
    EXPECT_DOUBLE_EQ(item->GetX(), 750.0);
    EXPECT_DOUBLE_EQ(item->GetY(), 517.0);

    item = game->FindByID("i601");
    ASSERT_NE(item, nullptr);
    EXPECT_DOUBLE_EQ(item->GetX(), 247.0);
    EXPECT_DOUBLE_EQ(item->GetY(), 753.0);

    item = game->FindByID("i603");
    ASSERT_NE(item, nullptr);
    EXPECT_DOUBLE_EQ(item->GetX(), 1230.0);
    EXPECT_DOUBLE_EQ(item->GetY(), 656.0);
}