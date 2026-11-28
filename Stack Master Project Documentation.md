anthe Stack Master: Project Documentation

## I. Introduction

Data structures are a foundation of computing because they provide efficient ways to store and manipulate data ([Srihith et al., 2023](https://www.academia.edu/100168710/The_Backbone_of_Computing_An_Exploration_of_Data_Structures)). They are the building blocks behind many applications we use today like undoing in text to back button of browser. However, the subject is difficult for many Computer Science students. [Mtaho and Mselle (2024)](https://ajol.info/index.php/tji/article/view/276299) describe it as a highly demanding course, often associated with high cognitive load and high failure and dropout rates.

Faulty mental models can also keep students from fully understanding specific topics. This makes it harder to apply higher-order thinking skills and solve complex real-world problems (Kandakatla, 2024). For some examples, some newbies confuse a stack with a queue. 

STACK MASTER responds to this by letting users practice stack operations directly and then apply them in a card-based memory game. Instead of reading about stacks, the user pushes cards, pop cards, peeks  the top card, and 
sees the stack change in time. By using Play cards, the concept will becomes easier to visualize and remember. 

## II. Description of the Project

STACK MASTER is a C++17 console application for Windows that demonstrates the stack, a last-in, first-out data structure holding up to 15 playing cards. It has two parts: a stack operations menu and a hidden card game.

The stack is implemented using an array with a fixed capacity  15. A variable called 
topindex keeps track of the top card. At the start, it is -1 but every push increases it and every pop decreases it. 

### Stack operations menu

- **Push:** adds a card with a suit and rank entered by the user, unless the stack is full.
- **Pop:** removes and shows the top card.
- **Peek:** shows the top card without removing it.
- **Display:** lists all cards from top to bottom.
- **Exit:** closes the program. Three invalid choices also end it.

### Hidden game

Entering 777 three times opens the game. It starts with seven cards, and the player tries to empty the stack before it reaches 15 cards or the player receives 5 marks.

- **Guess:** a correct rank and suit removes the top card. A wrong guess adds a mark.
- **Peek:** randomly reveals either the suit or the rank, using up the turn.
- **Jokers:** one red and one black. A color match reveals the top card. A Joker is used up even if the color does not match.
- **Random additions:** after a turn, there is about a one-in-three chance that one or two cards are added while the game is not over.
- **Face cards:** shown as ?? when added. Guessing at one triggers an effect.
- **Replay:** after a game, pressing Enter within a five-count starts another.

| Card | Correct guess | Wrong guess |
| --- | --- | --- |
| Jack | Removes more cards | Adds cards |
| Queen | Reduces marks | Adds marks |
| King | Restores both Jokers | Shuffles the top cards |

The suit sets the strength: Clubs 1, Spades 2, Hearts 3, Diamonds 5. Jacks and King shuffles use this number of cards. Queens change marks by half of it, rounded down.

### Interface features

Text appears with a typewriter effect that Enter can skip. The program also uses colored text, card symbols, and input checking for numeric menu choices.

## III. Objectives

The main objective is to develop an interactive C++ program that helps users understand and apply stack operations.

This main objective is divided by 4 specific objectives.

1. To implement an array-based stack that supports push, pop, peek, and display.
2. To use programming concepts such as structures, classes, references, optional values, and the Standard Library.
3. To apply stack concepts in a game that exercises memory and decision-making.
4. To handle full stacks, empty stacks, and non-numeric menu input.

## IV. Significance of the Study

The project offers a hands-on way to learn a topic that many students find difficult. It is relevant because stacks underlie common computing tasks such as function calls, undo features, and expression evaluation.

- **Students:** can see the effect of each stack operation and reinforce it through play.
- **Instructors:** can use it as a classroom demonstration of last-in, first-out behavior.
- **Developers of this project:** gain practice in program design, input handling, and debugging.
- **Future researchers:** can use it as a starting point for game-based learning tools.

Its possible contribution is an example of combining a data structure lesson with game mechanics. Its effect on learning has not been measured and could be tested in future work.

## V. Scope and Delimitations

The project covers the design of a single-user C++ program that demonstrates stack operations through a menu and a card game. Its intended users are students learning data structures, and it was developed in 2026.

**Scope**

- Push, pop, peek, and display on a stack of up to 15 cards.
- A hidden game with guessing, peeking, Jokers, face card effects, marks, and replay.
- A text-based interface in the Windows console.

**Delimitations**

- Runs only on Windows because it uses `windows.h`, `conio.h`, and `cls`.
- Has no graphical interface, online play, or multiplayer mode.
- Does not save games or scores, and does not use file handling.
- Does not check whether pushed suits and ranks are valid cards.
- Game rank guesses are case-sensitive, so J, Q, K, and A must be uppercase.
- Covers only the stack, not other data structures.

## VI. Screen Output

Insert a screenshot above each caption.

**Figure 1. Welcome Screen.** Shows the project name, developer, date, and description. Pressing Enter continues.

**Figure 2. Main Menu.** Lists the five choices: push, pop, peek, display, and exit.

**Figure 3. Push a Card.** The user enters a suit and rank. The program confirms the card, or reports that the stack is full.

**Figure 4. Pop a Card.** The program removes and names the top card, or reports that the stack is empty.

**Figure 5. Peek.** The top card is shown and stays on the stack.

**Figure 6. Display Stack.** All cards are listed from top to bottom.

**Figure 7. Invalid Input.** The program asks again after a non-numeric or unlisted choice.

**Figure 8. Secret Game Introduction.** Appears after 777 is entered three times.

**Figure 9. Game Rules.** Explains the mechanics, face cards, Jokers, and losing conditions.

**Figure 10. Starting Cards.** Seven cards are announced, with face cards hidden as ??.

**Figure 11. Game Board.** Shows marks, available Jokers, the card stack, and three actions.

**Figure 12. Guess.** The user enters a rank and suit and sees whether the guess is correct.

**Figure 13. Peek in Game.** Either the suit or the rank is revealed.

**Figure 14. Joker.** A matching color reveals the top card.

**Figure 15. Face Card Effect.** A message announces the Jack, Queen, or King effect.

**Figure 16. Win or Lose Screen.** Shows the result, followed by the replay countdown.

## VII. Source Code


## VIII. Conclusion

Understanding advanced programming concepts is essential to building organized and reliable systems in C++. STACK MASTER applies a stack to store cards and control which one can be accessed, showing the last-in, first-out principle in action.

Structures and classes group related data and behavior. References let functions work with the original objects, `const` member functions protect objects from unintended changes, and `optional` represents the result of popping or peeking an empty stack. Input checks and boundary conditions help the program respond to errors.

Turning these concepts into a game shows that a basic data structure can support a complete interactive system. Mastering them prepares students to design solutions for more complex problems.
