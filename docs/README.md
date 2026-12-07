# Fullsail_Portfolio1
Project and Portfolio I: Computer Science Project. This is a quest, item and key organization application that will understand which quests you have done, which you have currently active and inform you which keys/items/activities you should have when going into an Escape from Tarkov raid




## Standups:
### Week 1:
I've gotten to the point of a working Escape from Tarkov Raid Planner. I can create items/objectives and add them to a raid plan and print all that information out. Next I'll be handling the API pulls so I don't have to manually create all these items. I need to clean up the outputs and research if I can turn this into a discord bot or something to that effect in the future because it would be nicer to look at. It's definitely motivating to see the thing actually working and doing what I intended it to do. Excited to keep that momentum moving

## Week 2:
This week was pretty huge for my project because most of the underlying class structure and connections have been made to create a Raid Plan. I've got a PMC (private military contractor is the name of the characters in Tarkov) profile that holds level, name and quest progress. Quests hold Objectives, objectives hold map locations and Items. All of this is used to generate "what do I need to complete this quest" or "what do I need to get some things done on this map that I want to run". The primary obstacles I encountered was just remembering all the connections and remembering which class owns what so I understand whether I needed to use a reference vs a copy. I addressed them with a bunch of thorough testing. 

I feel like I cemented a good portion of the object ownership issues I was struggling with as well as did a fairly good job planning. I'm a father of 3 so I'm busy. I'm not going to say I finished all my work long before due dates, but I certainly had a good understanding of how much I needed to do and I got it all done. 

Next week I need to tie the core functionality into raid plans and begin on data persistence (File I/O). After this course, I'll definitely be vibing all this into a Discord bot so I'm excited to have multiple profiles so my squad mates can get this used :D
