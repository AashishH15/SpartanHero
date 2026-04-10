/**
 * @file ids.h
 * @author Elijah Gleckler, Aashish Harishchandre, Noah Austad, Eli Asmar, Shahaab Ali
 *
 * Contains an enum of ids that this project uses
 * to identify and handle events
 */

#ifndef PROJECT1_GAMELIB_IDS_H
#define PROJECT1_GAMELIB_IDS_H

/**
 * Event id's for menu bar events
 * and other game events
 *
 * DEV NOTE: ADJUST AS NEEDED AS YOU ADD EVENTS
 */
enum IDs {
    IDM_TEST_ID = wxID_HIGHEST + 1, // stay out of wxWidgets' turf!
    IDM_Leve0,
    IDM_Leve1,
    IDM_Level2,
    IDM_Leve3,
    IDM_Auto,

};

#endif //PROJECT1_GAMELIB_IDS_H
