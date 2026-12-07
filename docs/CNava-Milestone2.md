> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
→   Tarkov Raid Planner
  
**What does your program currently do? (1–3 sentences)**   
→    You are currently able to iterate through all quests in the game, specify whether you've completed a quest or not, you can update progress on your Player character, you can reset progress. All of these features will eventually be used to create a game plan for your next raid

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
→   Logging progress (not persistent right now), updating progress, updating your player's level/name, tying items to objectives and objectives to quests.
  
**What is NOT working or incomplete?**   
→   persistence after closing the program, ability to make a plan for the next raid based on your inputs
  
**What feels confusing or messy in your code?**   
→  The main thing I had issues with was whether I should be using references vs copies and which class owns which piece of the character's data was difficult to keep straight at times.

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
→   Ability to make a raid plan
  
**What does this feature do?**   
→   This will tell you, based on whether you want to complete a specific quest or run a specific map, which items you should bring with you 
  
**Why is this feature important?**   
→   this is the entire point of this application
  
---
### Feature 2  
**Name:**   
→   store a player profile in some way
  
**What does this feature do?**   
→   allow persistence
  
**Why is this feature important?**   
→   you dont have to enter ~500 quests worth of progress every time you open the application
  
---
  
### Feature 3 (optional)  
**Name:**   
→   multiple profiles
  
**What does this feature do?**   
→   allow for multiple PMC (Private Military Contractor is the name of the players in game) profiles
  
**Why is this feature important?**   
→   I eventually want to turn this into a Discord bot
  
---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
→   RaidPlan already exists but I may need one as a data handler that ingests a player. the other option would be to add the profile storage to the Player classes themselves
  
**Will you modify any existing classes? How?**   
→   I will either make a new class that stores profile information or add the storage to the PMC class
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
→   Vectors and maps are already used, 2D vectors might come in handy because i've got quests that are a vector of objectives and objectives contain vectors of required items
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts →   Data loaded, main menu presented
2. User chooses →   what aspect they want to modify
3. Program responds →   with a function based on their selection
4. Loop/next step →   main menu is accessed again for more actions, if desired
5. options include updating PMC level/Name, updating full quest progress, updating PMC completely, updating individual quests, updating individual objectives
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Figuring out how to clear the screen:   
→   There's a lot of output, the ability to clear the screen would be awesome
  
- Better error handling:   
→   you can put in letters or numbers outside of the available options, handling that elegantly is something I need to ensure I'm doing properly
  
- Improved menu/navigation:   
→   clearing screen would make this FAR more user friendly. or re-presenting the menus as you work through
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
→   This week (week 3 because i'm doing this at the end of week 2) will be the culmination of everything so I see some challenges in ensuring that I tie everything together. Also, Python handles File I/O much simpler so adjusting my brain to do it in the C++ style is always a challenge
  
**What is your plan if you get stuck?**   
→   constant testing and iteration. I'm avoiding getting stuck by doing constant testing and small iterations
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
→   
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
→   
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
- [ ]   Create and implement storage of PMC Data
- [ ]   Create Profile system
- [ ]   Load separate profiles
- [ ]   
  
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [ ] Do I know what I’m building this week?   
- [ ] Do I know where to start?   
- [ ] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.
> This has been one of the more rewarding projects I've done because it's something I'm actually going to use after the class, not just a little game or something that checks a box and completes the class. Admittedly there will be HEAVY AI use after the course, but I've already learned a lot and cemented a few concepts in my head as I've worked through this class.