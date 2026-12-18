// The Mentalist - Number Guessing Game
// ------------------------------------------------------------
// This file has the whole brain of the game (all the logic).
// 1) The website (index.html) runs this code through WebAssembly.
// 2) It also runs as a normal console game in Code::Blocks / gcc.
// ------------------------------------------------------------

#ifndef __wasm__            // only the console version needs these
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#endif

// ---------- global variables (every function can use them) ----------
int secret;                 // the secret number
int guesses[10];            // stores every guess of the player
int hints[10];              // hint of each guess: 0 = low, 1 = high, 2 = correct
int count;                  // how many guesses are used
int won;                    // 1 = player won, 0 = not won
int low, high;              // the secret number is always between low and high
unsigned int seedValue;     // seed for our own random number

// ---------- function prototypes ----------
void startGame(int seed);
int myRand();
int checkAnswer(int ch);
int makeGuess(int guess);
int getResult();
int getCount();
int getGuess(int i);
int getHint(int i);
int getSecret();
int getLow();
int getHigh();

// ---------- start a new round ----------
void startGame(int seed)
{
    seedValue = seed;               // same job as srand(time(NULL))

    secret = myRand() % 100 + 1;    // secret number from 1 to 100
    count = 0;                      // no guess yet
    won = 0;
    low = 1;                        // at first the secret can be anywhere
    high = 100;
}

// ---------- our own random number ----------
// The browser has no rand(), so we make a small one by ourselves
int myRand()
{
    seedValue = seedValue * 1103515245 + 12345;
    return (seedValue / 65536) % 32768;
}

// ---------- check the Y/N answer ----------
// return 1 for Y, 0 for N, -1 for anything else
int checkAnswer(int ch)
{
    if (ch == 'Y' || ch == 'y')
        return 1;
    else if (ch == 'N' || ch == 'n')
        return 0;
    else
        return -1;
}

// ---------- check one guess ----------
// return -1 = out of 1-100 (not counted)
// return  0 = too low, 1 = too high, 2 = correct
int makeGuess(int guess)
{
    int result;

    if (guess < 1 || guess > 100)
        return -1;

    if (count >= 10)                // no attempt is left
        return -1;

    guesses[count] = guess;         // save the guess

    if (guess == secret)
    {
        won = 1;
        result = 2;
    }
    else if (guess < secret)
    {
        if (guess + 1 > low)        // the secret is bigger than this guess
            low = guess + 1;
        result = 0;
    }
    else
    {
        if (guess - 1 < high)       // the secret is smaller than this guess
            high = guess - 1;
        result = 1;
    }

    hints[count] = result;          // save the hint too
    count = count + 1;

    return result;
}

// ---------- final result ----------
// return 0 = lost, 1 = won within 5 guesses, 2 = won but later
int getResult()
{
    if (won == 1 && count <= 5)
        return 1;
    else if (won == 1)
        return 2;
    else
        return 0;
}

// ---------- small functions so the website can read our variables ----------
int getCount()    { return count; }
int getGuess(int i) { return guesses[i]; }
int getHint(int i)  { return hints[i]; }
int getSecret()   { return secret; }
int getLow()      { return low; }
int getHigh()     { return high; }

// ============================================================
// Console version (not used by the website)
// ============================================================
#ifndef __wasm__
void main()
{
    int guess, check, ch, i, r;
    char answer[50];

    startGame((int)time(NULL));

    while (1)
    {
        printf("\n~~~~ Do you really think you are the mentalist, Patrick Jane? (Y/N): ");

        if (scanf("%49s", answer) != 1)
            return;

        if (answer[1] != '\0')
            r = -1;                         // more than one letter
        else
            r = checkAnswer(answer[0]);

        if (r == 1)
        {
            printf("\n~~~~ Alright then, let's see what you've got!\n");
            break;
        }
        else if (r == 0)
        {
            printf("\n~~~~ Haha, we knew it.\n");
            return;
        }
        else
            printf("\n~~~~ You have to answer with Y or N, idiot!\n");
    }

    while (count < 10 && won == 0)
    {
        printf("\n~~~~ Enter your guess (1-100): ");
        check = scanf("%d", &guess);

        if (check == EOF)
            return;

        if (check == 0)                     // player typed a letter
        {
            ch = getchar();
            while (ch != '\n' && ch != EOF)
                ch = getchar();

            printf("~~~~ Numbers only, please.\n");
            continue;
        }

        r = makeGuess(guess);

        if (r == -1)
            printf("~~~~ Enter a number between 1 and 100.\n");
        else if (r == 0)
            printf("~~~~ Too low! Try again.\n");
        else if (r == 1)
            printf("~~~~ Too high! Try again.\n");
    }

    printf("\n~~~~ Your guesses: ");
    for (i = 0; i < count; i++)
        printf("%d ", guesses[i]);

    printf("\n");
    printf("\n\t\t======================================\n");

    r = getResult();

    if (r == 1)
        printf("\t\t\tYeah, you are the mentalist!\n");
    else if (r == 2)
        printf("\t\t\tYou should try harder.\n");
    else
        printf("\tYou shouldn't have dreamed about becoming the mentalist.\n");

    printf("\t\t======================================\n");
    printf("\n~~~~ The number was %d.\n", secret);

    if (won == 1)
        printf("~~~~ You needed %d attempt(s) to get it.\n", count);
    else
        printf("~~~~ You couldn't get it in %d attempts.\n", count);
}
#endif
