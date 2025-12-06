***Typing Speed Master Game***

**This is a C program that tests and improves your typing speed and accuracy. The player types displayed sentences as quickly and accurately as possible, and receives WPM (Words Per Minute) and accuracy statistics.
Features


**This program uses:

ASCII text-based interface to display the game menu and results.

Real-time input handling to capture user typing.

Three difficulty levels with different text complexity.

Statistical analysis to calculate WPM and accuracy.

Recursive string comparison for error detection.

Cross-platform support (Windows and Unix-based systems).



**Key Concepts Used:

time() and difftime() functions - to measure typing duration accurately.

fgets() and scanf() functions - to capture user input safely.

system("cls") or system("clear") - to clear screen between menus.

srand() and rand() - to randomly select sentences from text banks.

strcmp() and recursive comparison - to detect typing errors character by character.

structs - to organize and store game statistics efficiently.

Recursion - countdown timer and string comparison algorithms.




**Included Headers::
The program involves multiple header files:

<stdio.h> - 		Standard input/output function header file.

<stdlib.h> -		 For functions like rand(), srand(), system(), and exit().

<string.h> - 		For string manipulation functions like strlen(), strcpy(), strcspn().

<time.h> - 		To call time() and difftime() functions for timing measurements.

<ctype.h> -		 For character handling functions like tolower().

<windows.h>		 (Windows) - To call Sleep() for delays on Windows systems.

<unistd.h> 		(Unix/Linux) - To call sleep() for delays on Unix-based systems.




**Game Rules:

The player selects a difficulty level (Easy, Medium, or Hard).

A random sentence appears based on the chosen difficulty.

The player must type the sentence exactly as shown.

Timing starts when the countdown finishes and stops when Enter is pressed.

Statistics are calculated including WPM, accuracy, errors, and correct characters.



**Controls:

Type the sentence - Use keyboard to type the displayed text.

Press Enter - Submit your typed text.

Menu navigation - Enter numbers (1-3) to select menu options.

Play again - Press 'y' for yes, 'n' for no after each round.



**Game Flow:

Menu Display - Main menu with options: Start Game, Instructions, Exit.

Difficulty Selection - Choose Easy (1), Medium (2), or Hard (3).

Random Text Selection - Uses rand() to pick a sentence from the appropriate text bank.

Countdown - Recursive countdown function displays "3... 2... 1... GO!".

Typing Phase - Timer starts, player types the sentence.

Calculation - calculateStats() processes typing speed and accuracy using:


**WPM formula: (characters typed / 5) / (time in minutes)
**Accuracy formula: (correct chars / total chars) × 100


**Results Display - Shows original text, typed text, time, errors, accuracy, and WPM.
**Feedback - Provides performance feedback based on WPM and accuracy thresholds.
**Play Again - Recursive playAgain() function asks if user wants another round.

**Text Banks:
Easy Texts (7 sentences):

Short, simple phrases with common words.
Example: "The quick brown fox", "Hello world programming"

2. Medium Texts (6 sentences):

Programming-related sentences with moderate complexity.
Example: "Practice makes perfect in programming"

3. Hard Texts (5 sentences):

Complex sentences with punctuation and technical terminology.
Example: "Recursion is a powerful technique in computer science!"



**Statistics Calculated::
The GameStats structure stores:

totalChars 		Total characters in the original text.

correctChars 	Number of correctly typed characters.

errors 			 Number of typing mistakes.

timeTaken 		 Time taken to complete typing (in seconds).

wpm			 Words per minute (calculated as characters/5 per minute).

accuracy 		 Percentage of correctly typed characters.

original			 The original sentence displayed.

typed 			 The user's typed input.



**Performance Feedback

# Excellent typing! 					 WPM > 40 AND Accuracy > 90%
# Good job! Keep practicing.			 WPM > 30
# Keep practicing! You will improve. 	 Below 30 WPM



**Visual Example of Game Screen

+=====================================================+
|                  TYPING SPEED MASTER                                               |
+=====================================================+

Get Ready!
Starting in 3...

Type this exactly:
"Practice makes perfect in programming"

Your input: Practice makes perfekt in programming

============== RESULTS ==============

Original : Practice makes perfect in programming
Typed    : Practice makes perfekt in programming

Time Taken : 8.00 sec
Correct    : 36
Errors     : 1
Accuracy   : 97.30%
WPM        : 55.50

=====================================
Excellent typing!



**Cross-Platform Compatibility:
The program automatically detects the operating system:

Windows: Uses <windows.h>, Sleep(), and "cls" command.

Unix/Linux/Mac: Uses <unistd.h>, sleep(), and "clear" command.



**Input Validation:

Menu choices: Only accepts integers 1-3 using validateInput().

Difficulty selection: Only accepts integers 1-3.

Play again: Accepts 'y'/'Y' or 'n'/'N' with recursive validation.

Input buffer flushing: flushInput() prevents input skipping issues.



**Recursive Functions:

countdown(int n) - Displays countdown timer recursively.

compareStringsRecursive() - Compares strings character by character to count errors.

playAgain() - Recursively asks for valid 'y' or 'n' input.

displayMenu() - Recursively returns to menu after viewing instructions.



**Limitations

Works on Windows, Linux, and macOS (cross-platform).

Uses system("cls"/"clear") which may cause brief screen flicker.

WPM calculation is simplified (characters/5) and may differ from professional typing tests.

Maximum text length is 300 characters (buffer limit).

No persistent high score system or leaderboard.

No backspace correction during typing (what you type is final).



**Compilation Instructions
Windows:
bashgcc TYPE__SPEED__GAME.c -o typing_game.exe
typing_game.exe

Linux/Mac:
bashgcc TYPE__SPEED__GAME.c -o typing_game
./typing_game