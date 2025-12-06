ASCII Lane Dodger — Console Game (C Language)

A simple console-based mini-game made in C, where the player moves left/right to avoid falling obstacles.
Designed as a beginner-friendly project demonstrating real-time keyboard input, ASCII rendering, and collision detection.



Game Overview

The player controls a character that can switch between three lanes using the left and right arrow keys.
An obstacle appears at the top and moves downward each frame.
If both the player and obstacle align on the same lane at the bottom — the game ends.



 Features

Real-time keyboard input using _kbhit() and _getch()

ASCII-based graphics for player and obstacle

Falling obstacle with randomized lane selection

Flicker-free screen rendering using Windows console cursor functions

Simple infinite game loop with collision detection

Adjustable game speed using Sleep()



 Concepts Used

Random Number Generation:
rand() and srand(time(0)) = for random obstacle lane selection.

Real-Time Input:
_kbhit() & _getch() = to detect arrow keys without pausing the game.

Screen Refreshing:
Windows API functions = re-position cursor and redraw the screen smoothly.

Game Loop:
The while(1) loop = continuously handles input → update → render → collision.

Delay Control:
Sleep(120) = regulates animation speed.




 Header Files Used
Header			Purpose
<stdio.h>			Standard input/output
<conio.h>			Keyboard input (_kbhit, _getch)
<windows.h>		Sleep(), console cursor manipulation
<stdlib.h>			rand(), srand()
<time.h>			time() for seeding random generator



 Game Rules

The player moves between three lanes.

An obstacle appears randomly in one lane and moves downward.

If the obstacle reaches the bottom in the same lane as the player → GAME OVER

Avoid obstacles as long as possible.




 Controls
Key	Action
<--- Left Arrow		Move player left
--->Right Arrow		Move player right



Game Flow

A random lane is chosen using obstaclePos = rand() % 3.

Player position is tracked in x.

Input is checked inside the loop using _kbhit().

Arrow keys (75 = left, 77 = right) update player lane.

Screen is cleared and redrawn each frame.

Obstacle moves down until step == 10.

Collision occurs if x == obstaclePos at the bottom.

New obstacle is created after each drop.




 Visual Example
|--- --- ---|
|           |
|     *     |
|           |
|           |
|    #      |


* = Obstacle
# = Player




 Limitations

Works only on Windows (uses Windows-specific APIs)

Uses console rendering (ASCII only)

No scoring system yet

Basic graphics (suitable for beginner-level projects)



