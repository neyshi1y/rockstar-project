Welcome to Kitchen rockstar implimentation!

* december 13th -- created a new menu and added it to the game. After pressing enter button menuState changed to playingState
* december 15th -- worked on first prototype. it consists of a circles flying from the right side, after 10 circles they flew both from the right and from the left side
* december 20th -- implemented std::chrono library in my prototype, added a parabolic section for the game by adding new logic in struct Circle, added enum CircleType to assign direction of the keys, relocated logic from main playing state case into a new header gameLogic, created three new methods appendCircles(); trackKeyPress(); circleProcessing();, edited logic in new methods to make it more readable