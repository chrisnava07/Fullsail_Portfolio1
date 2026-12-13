# Fullsail_Portfolio1
Project and Portfolio I: Computer Science Project. This is a quest, item and key organization application that will understand which quests you have done, which you have currently active and inform you which keys/items/activities you should have when going into an Escape from Tarkov raid




## Standups:
### Week 1:
I've gotten to the point of a working Escape from Tarkov Raid Planner. I can create items/objectives and add them to a raid plan and print all that information out. Next I'll be handling the API pulls so I don't have to manually create all these items. I need to clean up the outputs and research if I can turn this into a discord bot or something to that effect in the future because it would be nicer to look at. It's definitely motivating to see the thing actually working and doing what I intended it to do. Excited to keep that momentum moving

## Week 2:
This week was pretty huge for my project because most of the underlying class structure and connections have been made to create a Raid Plan. I've got a PMC (private military contractor is the name of the characters in Tarkov) profile that holds level, name and quest progress. Quests hold Objectives, objectives hold map locations and Items. All of this is used to generate "what do I need to complete this quest" or "what do I need to get some things done on this map that I want to run". The primary obstacles I encountered was just remembering all the connections and remembering which class owns what so I understand whether I needed to use a reference vs a copy. I addressed them with a bunch of thorough testing. 

I feel like I cemented a good portion of the object ownership issues I was struggling with as well as did a fairly good job planning. I'm a father of 3 so I'm busy. I'm not going to say I finished all my work long before due dates, but I certainly had a good understanding of how much I needed to do and I got it all done. 

Next week I need to tie the core functionality into raid plans and begin on data persistence (File I/O). After this course, I'll definitely be vibing all this into a Discord bot so I'm excited to have multiple profiles so my squad mates can get this used :D

## Week 3:
![⚙️](https://discord.com/assets/7afdc0163bb3fba3.svg) Overview – What did you work on this past week? I made huge progress in the refactor. I have a very simplified main.cpp, moved most of the functionality to an App class and split off some of those items into Display and Input classes as well. I'm trying to focus on the Single Responsibility Principle. 

![🛠️](https://discord.com/assets/73763de9b2924904.svg) Improvements – What changes, refinements, or new features did you make? I made huge improvements in readability and organization which was a large weak point for me. At this point the only feature that I think will be complete before the class is complete will be the file I/O to store profiles.
 
 ![🌵](https://discord.com/assets/37be3ccf68ee491b.svg) Challenges – What obstacles did you encounter, and how are you addressing them? Refactoring without breaking things was an initial challenge but once I got into the groove of doing it, the purpose drove the implementation and the modifications became clear. "I changed this, so that must change" became more natural as I went through the process. 
 
 ![💬](https://discord.com/assets/e121c79c0d9d21e5.svg) Feedback – What feedback have you received, and how will it influence your next steps? The feedback on the poor readability and organization drove the steps I took this week and will inform how I approach the File I/O tasks I'll be doing to finish up this project. 
 
 ![🔮](https://discord.com/assets/b1b7b56fe20bf6c6.svg) Next Steps – What is your primary goal for Week 4? Primary goal will be to implement the File I/O class that will read in the profile information and store the session's information off. I'll likely use the exit condition of my menu to save the profile off
