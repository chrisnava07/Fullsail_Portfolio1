
## Features added:
- this week was primarily refactoring. relatively few features were added. 
## Updates to system design and refactoring improvements:
- I have massively revamped how the primary logic of my app is structured. I have moved all of the main.cpp logic into a new App class.
- I stripped some functionality from the App class into input and display helper files to further organize.
## Input validation improvements:
- I have updated my number input validation to ensure i'm catching things like "1abc" to be in alignment with the lecture. I was already iterating through each character to ensure that wasnt happening, but leveraging the built-in functionality of stoi is more elegant and less...loopy than my solution.
## Thoughts on why:
My restructure was necessary because my functional program was somewhat of a mess to read and maintain. Doing these code changes has ultimately helped me adhere to the Single Use Principle where if something needs to be modified, I know exactly where to go because everything only does a single task