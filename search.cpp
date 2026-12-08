/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>

Search::Search(Mothership &mothership)
    : mothership(mothership)
// , robotSelector(mothership, seafloorSurvey) /* EXAMPLE
{
}

SearchResult Search::findShipwreck()
{
  /* TOY APPROACH - Depth First Search - (CHANGE OR REPLACE) */
    //instead of each robot exploring robots need to alternate more based on tracking debre
  // need to track if robots have explored all paths so they dont stop short and miss wreck
    // note robots dont drive until the max tether as its capped

  const std::vector<Location> &abysses = mothership.getAbysses();
    bool allSegExplored = false;  // track if the robot needs to keep exploring further per turn 
  //need to keep looping until the robots finish
  while (allSegExplored== false) { // keep looping while not all paths have been xpl
        // need to assume true to explore paths so 
      allSegExplored= true; // go until r dreives dur lap
  for (int robot = 0; robot < mothership.getRobotCount(); ++robot)
  {
    bool hasAbyss = false;

    int abyssSegment = 0;
    for (const Location &abyss : abysses)
    {
      if (abyss.robot == robot)
      {
        hasAbyss = true;
        abyssSegment = abyss.segment;
        break;
      }
    }

    int lastSegment = TETHER_LENGTH;
    if (hasAbyss)
    {
      lastSegment = std::min(TETHER_LENGTH, abyssSegment - 1);
    }

    if (mothership.getRobotPosition(robot) >= lastSegment)
    {
      continue;

    }
    mothership.switchToRobot(robot);
    // track segments per robot to explore 
      // set amount of turns that can depend on debre criteria
      int segExplored = 10; 

    while (mothership.getRobotPosition(robot) < lastSegment &&segExplored>0) // while segments explored is within ran
      // robots no longer explore all segments in a turn give need a stop variable
    {
      const int safeDistance = lastSegment - mothership.getRobotPosition(robot);
      DriveResult result = mothership.driveActiveRobot(
          std::min(MAX_SEGMENTS_PER_DRIVE, safeDistance));
        // decrement the segExplored counter afdsj 
        segExplored--; // robot drove one seg in t
              //update bool given 
        //set it to false 
        allSegExplored =false; // robot drives 

      if (result.reason == DriveStopReason::ShipwreckFound)
      {
        return SearchResult{true, Location{robot, mothership.getRobotPosition(robot)}};
      }

      if (result.reason == DriveStopReason::DebrisFound)
      {
        seafloorSurvey.recordDebris({robot, mothership.getRobotPosition(robot)});
        // if dbreif is found then keep exploring tht area that may be closer 
        // 
        segExplored = segExplored+5;  // given debri this robot keep searching on p
      }
    }
  }
}
    return SearchResult{false, Location{}};
}


