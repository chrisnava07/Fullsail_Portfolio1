## Tarkov Raid Planner
The purpose of this application is to help identify equipment and activities required before going into a raid in Escape from Tarkov. This is a very complex game relying on a lot of game knowledge and it can be very challenging to know what you need and where you need to go prior to entering. 

## General Information
The structure is laid out in this way:
- Items can be required for objectives
- Objectives are parts of a quest
- Quests are part of the raid plan for a selected map
- Raid Plans include which activities on a specified map and what items are required for those activities on the specified map.
### THERE IS A LOOP-LIMITING CONDITION IN APP.CPP LINE 98
This will only have you enter the first 10 quests worth of progression because there are ~500 quests. This is incredibly tedious to do, so I limited it to 10. if you comment out lines 98 through 100, it will remove that limit.


