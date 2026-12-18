# 🚀 Welcome to Project & Portfolio!


# Project & Portfolio 1

### Connor Ethridge

Hello my name is [Connor Ethridge]. I am a student from [Baton Rouge, LA]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>

## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br>
🏆 Accomplishments - What is something I "leveled up" on this week
<br>
🔮 Next Steps - What I plan to prioritize and do next

<br>

### Week 1

⚙️ Overview - I added the Ship and Board classes.
<br>
🌵 Challenges - I really struggled to come up with an app I wanted to work on.
<br>
🏆 Accomplishments - I decided to work on a classic board game, and started on the application.
<br>
🔮 Next Steps - I want to implement a main menu loop and a working two-player mode.

### Week 2

⚙️ Overview - I added the Main Menu function and implemented the two-player hot-seat game mode.
<br>
🌵 Challenges - I ran into an issue where placed ships were marked as invalid targets, but resolved this through reserving the space so the vector did not reallocate those coordinates.
<br>
🏆 Accomplishments - Properly looping through the ship placement took some work in navigating vectors, and I'm glad I got it to work properly.
<br>
🔮 Next Steps - I want to add an AI opponent for single-player games.

### Week 3

⚙️ Overview - I added random placement of ships for both players and AI, then added a simple AI opponent to allow for Player versus Computer mode. I also changed input validation to follow the try/catch method.
<br>
🌵 Challenges - It was difficult to get the try/catch method to work properly, as my first iteration completely ignored the initial input as well as allowed for trailing characters. I did manage to get it to work eventually.
<br>
🏆 Accomplishments - The game is now fully functioning for both Player versus Computer and Player versus Player modes.
<br>
🔮 Next Steps - The only possible thing I might add is difficulty levels to the AI. Currently it just randomly targets, but I might try to figure out how to get it to hunt nearby after a successful hit.

### Week 4

⚙️ Overview - I fixed an issue where the player could not when against the AI during Player versus Computer mode, as I had initially skipped a necessary check. I updated input validation, this time to use getline and stoi instead of cin.clear() etc. within thr try/catch method. I also added an AI class and implemented difficulties for Player versus Computer.
<br>
🌵 Challenges - Getting the AI to properly hunt as well as use a search method for Medium and Hard difficulties required a few iterations until it worked properly. Even once working, I found and resolved a problem where the AI would stop hunting and return to random or parity targeting if adjacent ships were hit consecutively.
<br>
🏆 Accomplishments - The game is now fully functioning for both Player versus Computer and Player versus Player modes, and even includes difficulty options for the versus Computer mode.
<br>
🔮 Next Steps - I need to save the completed project and add it to a portfolio.
