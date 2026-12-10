# AI Usage Declaration

Both members used AI tools during the project. This document explains how each member used AI and how they worked with it, followed by each member's full AI interaction log.

## Lê Hồng Anh (26125003)

**Did I use AI?** Yes, in 38 logged interactions.

**Tools:** ChatGPT (GPT-6) and Gemini 3.8 Flash.

**How I used AI:**
- **Learning and checking concepts:** how audio and icons work in raylib, how to save and load game state and multiple save slots, whether only one ko cell can exist at a time, and how Minimax interacts with the board.
- **Asking for approaches before coding:** for the win/lose menu and rematch flow, undoing a pass, pausing the CPU move, autosaving settings, the music dropdown, a sound handler shared across files, and per-player timers. For several of these I asked for suggestions only, not code.
- **Generating code for well-defined, repetitive tasks:** mainly UI layout in `ui.cpp`/`ui.h` (mode and difficulty menus, button positions, player info boxes, fonts, the trophy image), the overwrite-save notice, moving difficulty and game mode into the board, and Makefile support for Linux and macOS.
- **Reviewing and debugging:** reviewing the code for potential bugs, finding a double-click bug between the load-slot menu and the start menu, and checking that variables follow snake_case.
- **Report work:** splitting the LaTeX report into section files, building the testing table template, checking the tutorial for mistakes, drawing a flowchart of the program, and merging sections into the shared template.

**My process:** I first tried to understand the problem myself, then asked the AI to explain the concept or suggest an approach. When I asked for code, I gave a specific, small instruction (one function, one menu or one layout change) so I could read and understand the result before using it. I then built and ran the game to test the change, adjusted the code by hand where it did not fit the existing design, and committed it. I logged every AI interaction in the table below as I went.

## Đoàn Nhật Anh (26125002)

**Did I use AI?** Yes, in 16 logged interactions.

**Tools:** Gemini 3.8 Flash and Gemini 4 Hydrogen.

**How I used AI:**
- **Keeping up with my teammate:** asking for a summary of what changed in the code since I last worked on it, so I could continue from the latest version.
- **Learning algorithms and library functions:** explanations of Minimax and alpha-beta pruning for the Medium and Hard CPU modes, and of raylib functions such as `Vector2` mouse position.
- **Getting suggestions before coding:** functions needed for board-size buttons (9x9, 13x13, 19x19) and undo/redo, how to structure the Minimax and alpha-beta code, how to improve rendering resolution, how to use .png files for stones and buttons, fullscreen switching, button positions and hover colours.
- **Editing code:** removing the fullscreen feature to reduce bugs, switching button styles from colours to .png images, and loading new images and sounds from `assets` automatically.
- **Ideas:** suggestions for themes and sounds.

**My process:** I usually started a prompt with "don't code" or "only suggest" so the AI explained the idea and pointed me to where in the code to change it, and then I wrote the code myself. I let the AI change code directly only for a few tasks (such as removing fullscreen and the .png theme system), and I tested each change in the game before committing. I logged every AI interaction in the table below.

## AI Logs

### Lê Hồng Anh

| No. | Date | AI Tool | Purpose | Prompt | Usage of Output | Related Files/Functions |
| --- | --- | --- | --- | --- | --- | --- |
| AI01 | 2026-10-21 | ChatGPT (GPT-6) | Generating code | How to make for both os | To make the build work on both OSes | Makefile |
| AI05 | 2026-10-28 | Gemini 3.8 Flash | Checking | identify if the variables in the code base in include and src is all snake_case | To check if the code is formatted | src and include folder |
| AI06 | 2026-10-28 | Gemini 3.8 Flash | Asking | what option can I use to display captured stones from white and black in raylib | To know how to display | ui.cpp |
| AI07 | 2026-10-28 | Gemini 3.8 Flash | Asking | In a state of a match, only one ko cell can exist, right? | To double checking | rule.cpp |
| AI08 | 2026-10-30 | Gemini 3.8 Flash | Asking | only sugestion, don't code: How can I order my code in main.cpp to display a winning/losing menu and a rematch button | To ask | main.cpp, ui.cpp |
| AI09 | 2026-11-06 | ChatGPT (GPT-6) | Asking | check out why my set game icon does not work in main.cpp | To know about icon setting | main.cpp |
| AI10 | 2026-11-13 | ChatGPT (GPT-6) | Asking | How can I save the state of the game through save and load | To know about saving | board.cpp, ui.cpp |
| AI11 | 2026-11-13 | ChatGPT (GPT-6) | Asking | How can I save multiple slots and let user decide which slot | To know about saving | board.cpp, ui.cpp |
| AI12 | 2026-11-13 | ChatGPT (GPT-6) | Generating code | Implementing notice for overwriting saves | To notify the user before overwriting saves | ui.cpp |
| AI13 | 2026-11-13 | ChatGPT (GPT-6) | Generating code | change btn_back of ui to btn_back_from_end and add a btn_back_from_play | Implementing back button from playing phase | ui.cpp |
| AI14 | 2026-11-13 | ChatGPT (GPT-6) | Asking | Minimax algorithm for chess/go play communicate through the board right? | To know about Minimax | cpu.cpp, board.cpp |
| AI15 | 2026-11-13 | ChatGPT (GPT-6) | Generating code | fix the code for me to include difficulty and gamemode in board instead of in main | To refactor the code | main.cpp and board.cpp |
| AI16 | 2026-11-13 | ChatGPT (GPT-6) | Generating code | draw the choose mode in draw_mode in ui.cpp for me | To design the choosing mode menu | ui.cpp |
| AI17 | 2026-11-13 | ChatGPT (GPT-6) | Generating code | draw the choose difficulty in ui.cpp for me | To design the choosing difficulty mode menu | ui.cpp |
| AI18 | 2026-11-13 | ChatGPT (GPT-6) | Reviewing | review my code | To review potential bugs | all |
| AI25 | 2026-11-14 | ChatGPT (GPT-6) | Fixing bug | why tapping the return to title screen in the load slot menu is affecting on the button in start menu | To fix the bug of double click | main.cpp |
| AI26 | 2026-11-17 | ChatGPT (GPT-6) | Asking | how audio works in raylib | To learn the audio of raylib | audio.cpp |
| AI27 | 2026-11-17 | ChatGPT (GPT-6) | Generating code | in the ui.h add for me btn for music, sound, and master audio | To speed up the development | ui.h |
| AI28 | 2026-11-18 | ChatGPT (GPT-6) | Asking | in the cs160-go-game project, how can handle sound from multiple files without passing too much parameter, i am thinking of creating another file | To ask about the sound handler | audio.cpp, audio.h |
| AI29 | 2026-11-18 | ChatGPT (GPT-6) | Asking | how can i pause the cpu move | To make artificial move | main.cpp |
| AI30 | 2026-11-20 | ChatGPT (GPT-6) | Asking | can you hint me an approach to tackle the problem of cannot undo pass | To handle the problem of cannot undo pass | board.cpp |
| AI31 | 2026-11-20 | ChatGPT (GPT-6) | Asking | how can i create a dropdown for change_music feature | To make a dropdown for music configuration | audio.cpp, ui.cpp |
| AI32 | 2026-11-20 | ChatGPT (GPT-6) | Asking | how can i tackle the autosave, should i put in the exit of the game or after config is open | To autosave configuration | main.cpp, ui.cpp |
| AI33 | 2026-11-20 | ChatGPT (GPT-6) | Generating code | update the current makefile to suport MacOS | To support building on macOS | Makefile |
| AI37 | 2026-11-20 | ChatGPT (GPT-6) | Generating code | center the title in draw_starting and put the Press H to exit to the right corner | To center the UI | ui.cpp |
| AI38 | 2026-11-20 | ChatGPT (GPT-6) | Generating code | reapply the font for text | To apply font on each type of text | ui.cpp |
| AI39 | 2026-11-21 | ChatGPT (GPT-6) | Generating code | move all the buttons of button to right and align it line by line in ui.cpp in the playing phase | To test position for user interface | ui.cpp |
| AI40 | 2026-11-21 | ChatGPT (GPT-6) | Asking | i want to add a using time of each white and black player, how should I do that | To add new timer feature | board.cpp, ui.cpp |
| AI41 | 2026-11-21 | ChatGPT (GPT-6) | Asking | is there any formal way that the one-digit is given a zero before in the draw timer | To make the timer better | ui.cpp |
| AI42 | 2026-11-21 | ChatGPT (GPT-6) | Generating code | encap the information for white and black in seperate boxes | To make boxes for better user experience | ui.cpp |
| AI43 | 2026-11-21 | ChatGPT (GPT-6) | Generating code | move the text into the boxes | To move the text into the boxes for better user interface | ui.cpp |
| AI44 | 2026-11-21 | ChatGPT (GPT-6) | Generating code | add a trophy image in assest in the top of the panel | To add image | ui.cpp |
| AI49 | 2026-11-22 | ChatGPT (GPT-6) | Refactoring | in the document folder, in the report folder, split the main.tex into each section.tex, keep the main.tex as the compiler | Split the seven report sections into separate `.tex` files and kept `main.tex` as the compilation entry point; verified the PDF build | main.tex |
| AI50 | 2026-11-22 | ChatGPT (GPT-6) | Generating code | add a table for me in the testing document | To make a table for test cases | testing_document.tex |
| AI51 | 2026-11-24 | ChatGPT (GPT-6) | Scanning | scan through this tex for mistakes and bugs | To scan through tex for bugs in code and grammar mistakes in text | tutorial_to_game_development_in_cpp.tex |
| AI52 | 2026-11-27 | ChatGPT (GPT-6) | Generating code | create a template for the table in the testing document, first, show me what you gonna do | To make a template for testing document table | testing_document.tex |
| AI53 | 2026-11-30 | ChatGPT (GPT-6) | Generating image | draw a flowchart for me describe the flow of current code | To draw flowchart | design_document.tex |
| AI54 | 2026-12-02 | ChatGPT (GPT-6) | Generating code | merge the sections with my template | To unite the files into one template | code_modification.tex and testing_document.tex |

### Đoàn Nhật Anh

| No. | Date | AI Tool | Purpose | Prompt | Usage of Output | Related Files/Functions |
| --- | --- | --- | --- | --- | --- | --- |
| AI02 | 2026-10-27 | Gemini 3.8 Flash | Asking | What did my friend change since the last time I checked, can you summarise what he did | To continue the project | src and include folder |
| AI03 | 2026-10-27 | Gemini 3.8 Flash | Asking | Only suggest, don't code. Can you suggest me the functions and codes needed to create interactable buttons to change sizes (9x9, 13x13, 19x19), to redo, undo. | Adding modes and features | ui.cpp, main.cpp, board.cpp |
| AI04 | 2026-10-27 | Gemini 3.8 Flash | Asking | Explain to me more clearly about Vector2 mouse_pos | Question about library function | main.cpp, ui.cpp |
| AI19 | 2026-11-13 | Gemini 4 Hydrogen | Asking | what's changed since the last time I was here | To know what my teammate changed | src and include folder |
| AI20 | 2026-11-13 | Gemini 4 Hydrogen | Asking | don't code, can you explain me about the Minimax algorithm and Alpha-Beta pruning so I can make the Medium and Hard gamemodes |  | cpu.cpp |
| AI21 | 2026-11-13 | Gemini 4 Hydrogen | Asking | Can you suggest me how I should code the Minimax algorithm and Alpha-beta pruning |  | cpu.cpp |
| AI22 | 2026-11-13 | Gemini 4 Hydrogen | Asking | my game's resolution is so low, I can see the edges of the circle, especially when changing the board size. Can you help me to improve the resolution of my game, suggest me some codes, libraries, and explain me the code, note where I should use the code (which line) |  | main.cpp, ui.cpp |
| AI23 | 2026-11-13 | Gemini 4 Hydrogen | Asking | How do I put my personal .png file into the game, I want the stones to have the appearence of .png files. Suggest me the code and where should I implement it |  | ui.cpp |
| AI24 | 2026-11-13 | Gemini 4 Hydrogen | Asking | How do I make my game fullscreen, and can switch between windowed and fullscreen |  | main.cpp, ui.cpp |
| AI34 | 2026-11-20 | Gemini 4 Hydrogen | Editing code | remove everything related to fullscreen feature | To reduce bugs and make the code cleaner | main.cpp, ui.cpp, ui.h |
| AI35 | 2026-11-20 | Gemini 4 Hydrogen | Asking | tell me which line in which file do I need to change to reposition the board size buttons in the middle, and suggest me the (x,y) cordinate along with the rectangle size | To make the game look cleaner | ui.cpp |
| AI36 | 2026-11-20 | Gemini 4 Hydrogen | Asking | how do I make button orange when I hover my mouse in the "choose mode" screen | Quality of life | ui.cpp |
| AI45 | 2026-11-22 | Gemini 4 Hydrogen | Asking | how to custom button, not just color, I want .png to custom them | Theme editing | ui.cpp, ui.h |
| AI46 | 2026-11-22 | Gemini 4 Hydrogen | Editing code | can you change the "color" option of buttons to ".png" instead, I want to custom | remove color, use .png instead | ui.cpp and ui.h |
| AI47 | 2026-11-22 | Gemini 4 Hydrogen | Generating code | can you make it so that when I add the image/sound in assets, it automatically updates in the game | Theme editing | ui.cpp |
| AI48 | 2026-11-22 | Gemini 4 Hydrogen | Asking | can you suggest me some theme and sound for the game | Quality of life | assets |
