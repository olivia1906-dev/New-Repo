This is a C code of a game where a player moves left or right using left or right arrow keys to avoid falling obstacle.





This program uses:



* ASCII characters to draw the game.



* Arrow key input to move the game.



* a continuous game loop with collision detection.





Key concepts used:



* rand() and srand() function - to make random lane generation.



* \_kbhit() and getch() function - to get real time keyboard input.



* system("cls") - clear screen continuously to continue game.



* Sleep() -  to create time delay for movement.



* it involve infinite game loop.



* it uses ASCII characters to display player and obstacle.









Included Headers involves multiple header files :

*  <stdio.h>		it is the standard input output function header file.



*  <conio.h>		it is used to call functions like getch() and \_kbhit() for live keyboard input.



*  <windows.h>	to call Sleep() and windows console functions.



*  <stdlib.h>		to call functions like rand() and srand() to generate random number for random lane 				selection.



*  <time.h>		to call time() function for ramdom speed of the falling obstacle.







Game rules:

* the player can move among different lanes.



* an obstacle appears at the  top and moves down every frame.



* if the obstacle reaches bottom in the same lane as the player the game ends.





Controls:

* left arrow --- to move player left.



* right arrow --- to move player right.





Game flow:

* random setup using "obstaclePos" variable which is stores value from rand() and that to with modulus of 3 signifying three lanes.



*  "x" variable to show players position.



* game loop is made using while loop.



* takes user input using \_kbhit() and getch().



* arrow key codes are 75 and 77 for left and right arrow repectively.



* screen is cleared after each frame with the help of system("cls").



* obstacle move downward vertically and as it reaches bottom new obstacle is created with if condition and rand() function.



* collision is detected if position of variable and obstacle is equal and prints"GAME OVER!".



* game speed is controlled using Sleep(120).\[120 millisecond delay between frames.] 







VISUAL EXAMPLE OF GAME SCREEN:

|--- --- ---|

|	       |

|      \*      |

|	       |

|	       |

|     #       |





Limitations:

* works only on windows



* uses system("cls") causing screen to flicker.



* no scoring system



