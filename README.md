# The Mentalist: Number Guessing Game

**Do you really think you are the mentalist, Patrick Jane?**

Guess the secret number between 1 and 100 in 10 attempts. After every guess you get a hint (too low or too high), and a bar shows how far the secret number has been narrowed down.

## Play it here

**https://adilahmod5-hue.github.io/mentalist-game/**

It runs in any modern browser, on a computer or a phone. Nothing to install.

![Screenshot of the game](screenshot.png)

## How to play

1. Answer the Patrick Jane question with **Yes** (or **No** if you are not brave enough).
2. Type a number from 1 to 100 and press **Guess**.
3. Use the hints and the range bar to close in on the secret number.
4. You have 10 attempts. Your result depends on how fast you win:

| Result | Message |
|---|---|
| Win in 5 guesses or fewer | Yeah, you are the mentalist! |
| Win in 6 to 10 guesses | You should try harder. |
| Do not find it in 10 guesses | You shouldn't have dreamed about becoming the mentalist. |

## How it is built

This started as my C programming course project (a console game). I then turned it into a web page.

- **`game.c`**: the game logic, written in C. It picks the secret number, checks every guess, tracks the remaining range, counts attempts and decides the final result.
- **`index.html`**: the web page (HTML and CSS for the look, a little JavaScript to connect the buttons). The C code from `game.c` is compiled to WebAssembly and embedded in this file, so the page runs the real C logic in the browser.
- **`patrick.jpg`** (optional): the picture shown behind the title.

The same `game.c` also runs as a normal console game.

### Run the console version

```
gcc game.c -o game
./game
```

On Windows you can also open `game.c` in Code::Blocks and press Run.

## What I learned

- Splitting a program into small functions: one starts a round, one checks a guess, one gives the final result.
- Functions that return codes instead of printing, so the same logic works in the console and on a website.
- Using global variables, arrays and `if / else if` decisions in a real project.
- How C code can be compiled to WebAssembly and run in a browser.

## About the AI help

I wrote the original game in C. I used AI (Claude) to help turn it into a web page and to explain parts of the code, and I studied the logic so I can explain how it works.

## Author

Dewan Adil Ahmod, BSc in Data Science & Analytics, East West University, Dhaka.
GitHub: [adilahmod5-hue](https://github.com/adilahmod5-hue)
