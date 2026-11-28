#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <cstdio>
#include <conio.h>
#include <stdexcept>
#include <optional>
#include <random>
#include <algorithm>
#include <windows.h>
#include <math.h>
//includes all header files needed for the program

using namespace std;
using Clock = std::chrono::steady_clock;

//HELPER FUNCTIONS
bool waitOnEnterKey(char key = '\n', int milliseconds = 10){
    /*
    A boolean function that waits for a specific key input that can be changed or modified to spefic needs.
    If the key is pressed within 'milliseconds' milliseconds, the boolean ruturns true, false otherwise.
    Note that this function only waits once for the given amount of time, and returns false if it has waited for too long.
    */

    auto end = Clock::now() + std::chrono::milliseconds(milliseconds);
    do{
        while(_kbhit()){
            int ch = _getch();
            if(ch == key){
                return true;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }while(Clock::now() < end);
    return false;
}

void typeWriter(const string& text, int delayMS = 15){
    /*
    A function that prints characters in a string one at a time.
    It calls for the waitOnEnterKey() function each time in order to delay consecutive character prints.
    If at any point the user decided to press enter (\r) on their keyboard, waitOnEnterKey() returns true and the whole text prints immediately.
    */

    for(size_t i = 0; i < text.length(); ++i){
        cout << text[i] << flush;
        if(waitOnEnterKey('\r', delayMS)){
            cout << text.substr(i + 1) << flush;
            break;
        }
    }
}

bool pressEnterToContinue(int repeats = 0, int wait = 500){
    /*
    This function has two different, but similar jobs. 
    One is used as a count down, and the other is to be used as to wait for an input indefinitely.
    By repeadly calling waitOnEnterKey(), this function can keep track of the number of times it has waited.
    If it can wait indefinitely, then it will; otherwise, it will return false whenever it has exhausted the number of times it can wait.
    */

    int counter = -1;

    typeWriter("Press Enter to continue...");
    cout << endl;

    bool on = true;
    do{
        if(repeats > 0){
            counter++;
            cout << (repeats - counter) << '\r' << flush;
            if(repeats == counter){
                cout << " " << '\r' << flush;
                cout << endl;
                return false;
            }
        }else{
            cout << (on ? "| ": "  ") << '\r' << flush;
            on = !on;
        }
    }while(!waitOnEnterKey('\r', wait));
    cout << " " << '\r' << flush;
    cout << endl;

    return true;
}

struct Card{
    /*
    A struct that defines what properties and methods a card has.

    *****Definition of use of const in functions*****
    const function(){} -> a function returns something that cannot be modified 
    function(const parameter){} -> the function cannot modify the parameters given
    function() const {} -> the function cannot modify the object itself
    */

    string suit = ""; // Hearts, Diamonds, Clubs, Spades
    string rank = ""; // 2, 3, 4, 5, 6, 7, 8, 9, 10, J, Q, K, A
    bool revealed = false;

    string suitToSymbol() const {
        if(suit == "Hearts" || suit == "hearts" || suit == "HEARTS" || suit == "Heart" || suit == "heart" || suit == "HEART" || suit == "H" || suit == "h") return "♥";
        if(suit == "Diamonds" || suit == "diamonds" || suit == "DIAMONDS" || suit == "Diamond" || suit == "diamond" || suit == "DIAMOND" || suit == "D" || suit == "d") return "♦";
        if(suit == "Clubs" || suit == "clubs" || suit == "CLUBS" || suit == "Club" || suit == "club" || suit == "CLUB" || suit == "C" || suit == "c") return "♣";
        if(suit == "Spades" || suit == "spades" || suit == "SPADES" || suit == "Spade" || suit == "spade" || suit == "SPADE" || suit == "S" || suit == "s") return "♠";
        return "";
    }

    string toString() const {
        return rank + " of " + suit;
    }

    string toStringSymbol() const {
        return rank + ((isRed()) ? "\033[1;31m" + suitToSymbol() + "\033[0m" : "\033[1;30m" + suitToSymbol() + "\033[0m"); // Paints red if Red, black if Black.
    }

    bool isFaceCard() const {
        return (rank == "J" || rank == "Q" || rank == "K");
    }

    bool isRed() const {
        return (suitToSymbol() == "♥" || suitToSymbol() == "♦");
    }
};

class Stack{
    /*
    Think of this as the idea of where the Cards will be placed.
    */

    private:
        int topIndex = -1; //index of -1 means the end of an array. Since this is a stack the top card is the last one added.
        static constexpr int CAPACITY = 15; //It can only hold at most 15 cards.
        Card stackArray[CAPACITY];

    public:
        Stack() = default;

        void shuffleTop(int amount, mt19937& rng){
            amount = min(amount, topIndex + 1);
            shuffle(stackArray + topIndex + 1 - amount, stackArray + topIndex + 1, rng);
        }

        int size() const {
            return topIndex + 1;
        }

        Card& top(){
            return stackArray[topIndex];
        }

        Card& at(int i){
            return stackArray[i];
        }

        int getTopIndex() const {
            return topIndex;
        }

        bool isEmpty() const {
            return topIndex == -1;
        }

        bool isFull() const{
            return topIndex == CAPACITY - 1;
        }

        bool push(const Card& card){
            if(isFull()){
                return false;
            }
            stackArray[++topIndex] = card;;
            return true;
        }

        optional<Card> pop(){
            if(isEmpty()){
                return nullopt;
            }
            return stackArray[topIndex--];
        }

        optional<Card> peek() const {
            if(isEmpty()){
                return nullopt;
            }
            return stackArray[topIndex];
        }

        void display() const {
            if(isEmpty()){
                cout << "Stack is empty." << endl;
                return;
            }
            cout << "Stack elements:" << endl;
            for(int i = topIndex; i >= 0; --i){
                cout << stackArray[i].toString() << endl;
            }
        }
};

class Game{
    /*
    A class that defines the game.
    */

    Stack stack;
    vector<Card> deck;
    mt19937 rng{random_device{}()}; //random number generator

    int marks = 0;
    bool redJoker = true, blackJoker = true;

    void buildDeck(){ //Creates a deck of cards the game will draw from when called as to avoid non-unique cards.
        deck.clear();
        for(string suit : {"Hearts", "Diamonds", "Clubs", "Spades"}){
            for(string rank : {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"}){
                deck.push_back({suit, rank, false});
            }
        }
        shuffle(deck.begin(), deck.end(), rng);
    }

    Card draw(){
        if(deck.empty()){
            buildDeck();
        }

        Card card = deck.back();
        deck.pop_back();

        return card;
    }

    void addCards(int n){ //Adds n amount of cards onto the stack.
        for(int i = 0; i < n && !stack.isFull(); ++i){
            Card card = draw();
            stack.push(card);
            typeWriter("Added: ");
            cout << ((card.isFaceCard()) ? "??" : card.toStringSymbol()) << endl;  
        }

        pressEnterToContinue();
        system("cls");
    }

    bool isOver(){
        return stack.size() >= 15 || marks >= 5;
    }


    /*
    The next three functions determines the actions that can be used inside of the game.
    */

    void guess(){
        string rank, suit;
        typeWriter("Rank (2-10, J, Q, K, A): ");
        cin >> rank;
        typeWriter("Suit (H, D, C, S): ");
        cin >> suit;
        Card& top = stack.top();

        bool isCorrect = (top.rank == rank && top.suit[0] == toupper(suit[0]));

        Card card = top;
        if(isCorrect){
            stack.pop();
            typeWriter("You're correct! Card removed!\n\n");
        }else{
            marks++;
            typeWriter("You're incorrect! Card not removed!\n");
            typeWriter("Number of marks increased! Current marks: ");
            cout << marks << endl << endl;
        }

        if(card.isFaceCard()){
            applyEffect(card, isCorrect);
        }

        pressEnterToContinue();
        system("cls");
    }

    void peek(){
        Card& top = stack.top();
        if(rng() % 2){
            typeWriter("Suit: ");
            cout << top.suit << endl;
        }else{
            typeWriter("Rank: ");
            cout << top.rank << endl << endl;
        }

        pressEnterToContinue();
        system("cls");
    }

    void useJoker(){
        char color;
        typeWriter("Joker color (R/B): ");
        cin >> color;

        bool isRed = toupper(color) == 'R';
        bool& used = isRed ? redJoker : blackJoker;

        if(!used){
            typeWriter("Already used!");

            pressEnterToContinue();
            system("cls");
            return;
        }

        Card& target = stack.top();
        if(target.isRed() != isRed){
            typeWriter("Not a match!\n\n");
        }else{
            target.revealed = true;
            typeWriter(target.toStringSymbol());
            cout << endl << endl;
        }
        used = false;

        pressEnterToContinue();
        system("cls");
    }
    /*
    End of User Actions
    */

    void applyEffect(const Card& card, bool correct){ //Determines how the J, Q, and K affects the game.
        char suit = card.suit[0]; 
        char rank = card.rank[0];
        int amount = 0;
        switch(suit){
            case 'C':
                amount = 1;
                break;
            case 'S':
                amount = 2;
                break;
            case 'H':
                amount = 3;
                break;
            case 'D':
                amount = 5;
                break;
            default:
                break;
        }

        switch(rank){
            case 'J':
                if(correct){
                    typeWriter("Special ability activated! Heavy Storm!!\n");
                    for(int i = amount; i > 0 && !stack.isEmpty(); --i){
                        auto card = stack.pop();
                        typeWriter("Removed: ");
                        cout << card->toStringSymbol() << endl;
                    }
                }else{
                    typeWriter("You've activated my trap! Magician's Left Hand!!\n\n");
                    addCards(amount);
                }
                break;
            case 'Q':
                if(correct){
                    typeWriter("The Queen reveals her true self! Angel's Breath!\n\n");
                    marks = marks - int(amount/2);
                }else{
                    typeWriter("It's the Queen of Hearts' Poison! Couldron of the Old Witch!!\n\n");
                    marks = marks + int(amount/2);
                }
                marks = max(marks, 0);
                break;
            case 'K':
                if(correct){
                    typeWriter("The King is astounded! You get yor Jacks back, he declared!\n\n");
                    blackJoker = true;
                    redJoker = true;
                }else{
                    typeWriter("A cruel King's jester fiddled with the deck.\n");
                    typeWriter("Top ");
                    cout << amount;
                    typeWriter(" cards were shuffled!\n\n");
                    stack.shuffleTop(amount, rng);
                }
                break;
            default: 
                break;
        }
    }

    public:
        void run(){ //Entry point for the game.
            buildDeck();
            addCards(7);
            while(!isOver() && stack.size() > 0){
                typeWriter("Current Game State: \n"
                    "   Marks: ");
                    if(marks >= 4){
                        cout << "\033[31m" << marks << "\033[0m\n";
                    }else if(marks >= 2 && marks < 4){
                        cout << "\033[91m" << marks << "\033[0m\n";
                    }else{
                        cout << marks << endl;
                    }
                    
                typeWriter("   Jokers: ");
                    cout << (redJoker ? "Red" : " ") << "  " << (blackJoker ? "Black" : " ") << endl << endl;
                for(int i = 1; i <= stack.size(); i++){
                    if(i == 1){
                        typeWriter("⸢    ⸣");
                        cout << endl;
                        cout << "| " << ((stack.top().revealed) ? stack.top().toStringSymbol() : "??") << " |";
                        cout << endl;
                        typeWriter("⸤____⸥");
                    }else{
                        typeWriter("⸤____⸥");
                    }
                    cout << endl;
                }

                typeWriter("Actions: \n"
                    "1. Guess the top card. \n"
                    "2. Peek at the top card (loses a turn). \n"
                    "3. Use a Joker card. \n"
                    "Choice: ");

                int choice;
                while(!(cin >> choice)){ //Error handling.
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "\033[A\033[2K" << flush;
                    typeWriter("Numbers Only!! Choice: ");
                }

                switch(choice){
                    case 1:
                    if(stack.isEmpty()){
                        return;
                    }
                        guess();
                        break;
                    case 2:
                    if(stack.isEmpty()){
                        return;
                    }
                        peek();
                        break;
                    case 3:
                        useJoker();
                        break;
                    case 99: //Secret Code for cheaters.
                        typeWriter("Admin Code Detected... \n"
                            "Secret Condition Unlocked...\n"
                            "Clearing current cards...\n\n");
                        for(int i = 0; i < stack.size(); i){
                            stack.pop();
                        }
                        break;
                    default:
                        typeWriter("Not a choice!\nYou Lose a Turn!!\n\n");
                        system("cls");
                        break;
                }

                if(!isOver() && (rng() % 3) == 0){
                    addCards(1 + rng() % 2);
                }
            }

            if(isOver() && stack.size() > 0){
                typeWriter("\033[1;31mYOU LOSE!!!!\033[0m\n\n");
            }else{
                typeWriter("\033[1;32mYOU WIN!!!!\033[0m\n\n");
            }

            pressEnterToContinue();
            system("cls");
        }
};

//DISPLAY FUNCTIONS 
void displayIntroduction(){
    typeWriter("****WELCOME TO THE PROJECT****\n"
        "This project is developed using C++17 language standard version.");
    typeWriter("\n");
    typeWriter("\n");
    typeWriter("****PROJECT DETAILS****\n"
        "Project Name: STACK MASTER\n"
        "Developer: TS02\n"
        "Date: 2026-11-29");
    typeWriter("\n");
    typeWriter("\n");
}

void displayDescription(){
    typeWriter("****PROJECT DESCRIPTION****\n"
        "STACK MASTER is a C++ project that implements a stack data structure with various operations.\n"
        "It allows users to perform push, pop, peek, and display operations on the stack.\n"
        "The project demonstrates the use of C++17 features and provides a simple interface for interaction.\n"
        "This project is designed for educational purposes to help understand stack operations and their applications.");
    typeWriter("\n");
    typeWriter("\n");
}

void displayIntroMessage(){
    typeWriter("****STACK MASTER****\n"
        "Welcome to STACK MASTER! This project allows you to interact with a stack data structure.\n"
        "You can push elements onto the stack, pop elements from the stack, peek at the top element,\n"
        "and display all elements currently in the stack.");
    typeWriter("\n");
    typeWriter("\n");
}

void displayMenu(){
    typeWriter("****MENU****\n"
        "1. Push an element onto the stack\n"
        "2. Pop an element from the stack\n"
        "3. Peek at the top element of the stack\n"
        "4. Display all elements in the stack\n"
        "5. Exit", 10);
    typeWriter("\n");
    typeWriter("\n");
}

//SECRET GAME
//DISPLAY FUNCTIONS
void displaySecretGameIntro(){
    system("cls");
    typeWriter("****STACK MASTER****\n"
        "Welcome to the REAL Stack Master! This is a hidden feature in the STACK MASTER project.\n"
        "In this game, you will be challenged to apply your knowledge of stack operations.\n"
        "Prepare yourself and make sure that the top your mind is ready to be tested!\n");
    typeWriter("\n");
    typeWriter("\n");
    
    pressEnterToContinue();

    system("cls");
}

void displayGameRules(){
    typeWriter("****STACK MASTER GAME RULES****\n"
        "This will only appear once per game, so be warned!\n"
        "\n"
        "Mechanics\n"
        "1. The game is based on a stack of playing cards in which you have to remember the order in which they will be stacked.\n"
        "2. Your goal is to remove all cards from the stack by guessing the card that currently sits on top.\n"
        "   Doing so will remove it, but each incorrect guess gives you a Mark.\n"
        "3. At the start, seven cards will be shown and stacked onto a deck and you'll be given two Jokers: a black and red one.\n"
        "4. Face Cards will not be revealed when they are added, and will only state ' ??' \n"
        "5. The stack may be increased by additional cards every turn, so keep an eye out.\n"
        "6. You may skip a turn to peak at the topmost card, but only either the suit or its rank will be given."
        "\n"
        "Rules\n"
        "1. The Face Cards have varying effects that can affect the stack when correctly guessed.\n"
        "   However, detrimental effects are applied instead when you guess incorrectly\n"
        "2. You can reveal the top card using Jokers, but they must have matching colors. You can only use each Joker once (unless otherwise stated).\n"
        "3. The player loses if either the stack reaches 15 cards, or if the Mark reaches 5.\n"
    );
    typeWriter("\n");
    typeWriter("\n");

    pressEnterToContinue();

    system("cls");
}

void secretGame(){
    displaySecretGameIntro();
    displayGameRules();

    Game game;
    game.run();
}

int main(){
    /*
    Main function. Aside from the game, you can also use stack operations.
    */

    SetConsoleOutputCP(CP_UTF8); //Allows sepcific characters such as symbols, and escape sequences to be used.
    displayIntroduction();
    displayDescription();

    pressEnterToContinue();    

    system("cls"); // Clear the console screen

    displayIntroMessage();

    int choice;
    int counter = 0;
    int counterForSecret = 0;
    Stack stack;

    do{
        displayMenu();
        typeWriter("Choice: ");
        while(!(cin >> choice)){ //Error Handling
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\033[A\033[2K" << flush;
            typeWriter("Numbers Only!! Choice: ");
        }

        switch(choice){
            case 1: {
                system("cls"); // Clear the console screen
                string suit, rank;
                cout << "Enter card suit (Hearts, Diamonds, Clubs, Spades): ";
                cin >> suit;
                cout << "Enter card rank (2-10, J, Q, K, A): ";
                cin >> rank;
                Card card{ suit, rank };
                if(!stack.push(card)){
                    cout << "Stack is full. Cannot push." << endl;
                }else{
                    cout << "Pushed: " << rank << " of " << suit << endl;
                }
                break;
            }
            case 2: {
                system("cls"); // Clear the console screen  
                auto poppedCard = stack.pop();
                if(!poppedCard){
                    cout << "Stack is empty. Cannot pop." << endl;
                }else{
                    cout << "Popped: " << poppedCard->toString() << endl;
                }
                break;
            }
            case 3: {
                system("cls"); // Clear the console screen
                auto topCard = stack.peek();
                if(topCard){
                    cout << "Top card: " << topCard->toString() << endl;
                } else {
                    cout << "Stack is empty. Cannot peek." << endl;
                }
                break;
            }
            case 4: {
                system("cls"); // Clear the console screen
                if(stack.isEmpty()){
                    cout << "Stack is empty." << endl;
                } else {
                    stack.display();
                }
                break;
            }
            case 5:
                typeWriter("Exiting the program. Goodbye!");
                break;
            default: // A way to get inside of the game.
                system("cls"); // Clear the console screen
                typeWriter("\n");
                counter++;
                if(choice == 777){
                    counterForSecret++;
                    if(counterForSecret == 3){
                        system("cls");
                        counterForSecret = 0;
                        do{
                            secretGame();
                            typeWriter("Press Enter to play another game, not pressing will exit the program.");
                            typeWriter("\n");
                        }while(pressEnterToContinue(5, 1000));
                        choice = 5;
                    }
                }else if(counter >= 3){
                    typeWriter("Invalid choice entered 3 times. Exiting the program.");
                    choice = 5; // Exit the loop
                }else{
                    typeWriter("Invalid choice. Please try again.");
                }
        }

        cout << endl;
    }while(choice != 5);

    return 0;
}