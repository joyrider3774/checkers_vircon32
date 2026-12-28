# Checkers Vircon32 Version
![DownloadCountTotal](https://img.shields.io/github/downloads/joyrider3774/checkers_vircon32/total?label=total%20downloads&style=plastic) ![DownloadCountLatest](https://img.shields.io/github/downloads/joyrider3774/checkers_vircon32/latest/total?style=plastic) ![LatestVersion](https://img.shields.io/github/v/tag/joyrider3774/checkers_vircon32?label=Latest%20version&style=plastic) ![License](https://img.shields.io/github/license/joyrider3774/checkers_vircon32?style=plastic)

Checkers is the well known board game against the computer, with four difficulties and a jump heuristic.
This version is a port of my Playdate (and GP2X) version made to work with the [Vircon32](https://www.vircon32.com/) console.

## Screenshots
![screenshot 1](screenshots/screenshot1.png)
![screenshot 2](screenshots/screenshot2.png)
![screenshot 3](screenshots/screenshot3.png)
![screenshot 4](screenshots/screenshot4.png)
![screenshot 5](screenshots/screenshot5.png)
![screenshot 6](screenshots/screenshot6.png)
![screenshot 7](screenshots/screenshot7.png)
![screenshot 8](screenshots/screenshot8.png)

## Vircon32 Game Features:
- Code adapted to work with the Vircon32 console (its C dialect, a single translation unit)
- Eight variants of the rules, picked after Play or in the options: English draughts / American checkers (the Playdate version's), Russian, Brazilian, Pool checkers, Spanish, Czech, Thai and German draughts, and giveaway on top of any of them (whoever loses all their pieces wins)
- 4 difficulties and a jump heuristic
- Music and sound can be turned on and off
- Options are saved on the memory card (if inserted)
- A perspective 3D board and tokens made by Carra, the creator of Vircon32 (the default), or the classic board: the Playdate version's colour graphics (with the GP2X version's board and pieces) scaled to 360 pixels high, with wooden bars on the sides. Chosen in the options ("board: 3d" / "board: classic") and saved
- The computer thinks spread over as many frames as it needs, never using more than about 80% of a frame, so the game keeps drawing and answering the buttons while it thinks
- A stronger computer player than the Playdate version's, in every variant: it deepens its search a turn at a time within a time limit, past its depth it follows the takes there are to make, so it does not walk into exchanges just beyond what it sees; it values guarding its back row, trades down when it is ahead and hunts the other side's pieces with its kings in an ending; it picks between equally good moves at random (a different game every time) and does not go back to earlier positions when it is ahead
- A piece is moved by picking it and then the square it goes to; the squares it can go to are marked
- A rules screen on the title menu, as in the Mote (Thumby Color) version: moving, taking, winning and the buttons, for the variant chosen (its name is shown with them)

## Playing the Game:
You are the cream (3D board) or blue (classic board) player playing against the red player, and start on the bottom of the screen. Move the selector around with the dpad, pick one of your pieces with (A) and then pick the square it goes to with (A); the squares it can go to are marked.
After a take that can go on, the same piece stays picked until it can not take any more.
When your turn is over the computer thinks about its move and makes it, a jump at a time. On the 3D board whose turn it is and the last 4 moves made are shown above the board, on the classic board in the panel on its right with the last 8 (yours on white, the computer's on black). On the 3D board a king is two tokens on top of each other.

### Variants
After Play you pick the variant (left / right) and giveaway (up / down), A plays it, B goes back, with its rules shown; both can also be changed in the options ("rules: ...", "giveaway: ...") and are remembered. The rules screen on the title menu shows the rules of the variant chosen; up and down there go through the variants.

| Variant | Men take backwards | Kings fly | Which take | A man reaching the far row while taking |
| ------ | ------ | ------ | ------ | ------ |
| English draughts / American checkers | no | no | any | is crowned, his move ends |
| Russian draughts | yes | yes | any | is crowned and goes on taking as a king |
| Brazilian draughts (international rules on 8x8) | yes | yes | the one taking the most pieces | is only crowned if his move ends there |
| Pool checkers | yes | yes | any | is only crowned if his move ends there |
| Spanish draughts | no | yes | the most pieces, then the most kings | is crowned, his move ends |
| Czech draughts | no | yes | a king's, when a king can take | is crowned, his move ends |
| Thai draughts (8 men each on 2 rows) | no | yes, but a king taking lands right behind the piece, and taken pieces go at once | any | is crowned, his move ends |
| German draughts (Dame) | no | yes, but a king taking lands right behind the piece | any | is crowned, his move ends |

**Giveaway** (poddavki, antidraughts) can be turned on for any variant, after Play (up / down) or in the options: the same moves, but whoever loses all their pieces, or has no move left, wins. Taking stays compulsory, so the trick is making the other side take.

In all of them:
- You must take a piece whenever you can, and a piece goes on taking while it can.
- Men move one square diagonally forward; a flying king moves any number of empty squares along a diagonal, and takes a piece from afar, landing on any empty square behind it; when it can take again from some of those squares, it has to land on one of them.
- Taken pieces stay on the board until the move is done: they block, and can not be jumped twice (in Thai draughts they go at once).
- If a player can not move any of his pieces, he loses the game.
- If only 1 piece remains for each player and neither can take, it is a draw.
- After a number of moves without a piece taken or a man moved it is a draw, as each variant's rules have it: 40 moves each in English draughts, 15 in Russian, Brazilian and Czech, 20 each in Spanish, 25 in Pool and 16 in Thai (German draughts: 40 each, no official count was found).
- If all pieces of the other player are taken you win.

The rules were checked against the variants' own rules (FMJD for Russian and Brazilian, the Czech draughts federation, and rule books and references for the others). German draughts has the least documented rules: sources disagree on who moves first and whether the longest take is compulsory; this version lets you choose. Simplifications: you always move first (officially dark moves first in English, Pool and Thai draughts, white in the others), and of the draw rules only the ones above are played (no draws by agreement, repetition or the special endgame counts some variants have).

### Options
Options on the title screen, saved on the memory card:
- **Jump heuristic** (off at first, as in the Playdate version): how the computer weighs a position. It always counts the pieces and kings each side has, how far the men got and where the kings stand; with the jump heuristic on it also counts every piece of each side that can take (3 points each) or, when none can, every piece that can move (1 point each). So it steers towards positions where it has takes and moves to make and you have few, and away from ones that give you takes. Off, it goes by the pieces and where they stand alone and plays a plainer game.
- **Difficulty**: Very Easy to Very Hard. The computer looks 1 to 4 turns ahead after its own, deepening a turn at a time within its time limit, and past that it follows the takes there are to make.
- **Music** and **Sound**: on or off.
- **Board**: the 3D board by Carra or the classic one.
- **Rules**: the variant, also picked after Play (see the table above).
- **Giveaway**: on or off, also picked after Play: whoever loses all their pieces, or has no move left, wins (see above). The computer then plays to lose its pieces.

### Caveats
- The Very Hard computer player thinks a few seconds a move, at most 8; forced moves are instant.
- Easy and Very Easy computer players may repeat moves near the end of the game.

## Controls
| Button | Action |
| ------ | ------ |
| Dpad | Select menus and options. Move the selector on the board. Left / Right pick the variant after Play, Up / Down turn giveaway on or off there |
| A | Confirm in menus. Pick a piece, then the square it goes to |
| B | Back in menus. During the game let go of the piece picked, or ask to quit the game (A quits, B plays on) |
| Start | Back in menus. During the game ask to quit the game |
| Left / Right | On the rules screen go to the previous / next page (A or B goes back) |
| Up / Down | On the rules screen go through the variants |

## Building
The game is built with the Vircon32 development tools (compile, assemble, png2vircon, wav2vircon and packrom on your PATH): run `Make.bat` on Windows or `Make.sh` on Linux / macOS. The cartridge is written to `bin/Checkers.v32`; `Run.bat` / `Run.sh` start it in the emulator.

The textures in `assets/graphics` and `src/images.h` are made by `python tools/make_assets.py` (needs Pillow) from the original graphics in `assets/.original`.

## Credits
- Checkers for Vircon32 (and Playdate and GP2X) is created by Willems Davy.
- Graphics made using Gimp
- The rules text uses Roboto Regular by Google, licensed under the Apache License 2.0 (assets/fonts/LICENSE.Roboto.font.txt)
- 3D board and tokens made by Carra, the creator of [Vircon32](https://www.vircon32.com/)
- The "board" option texts, the title menu and the rules headings are rendered in French Script MT, the font of the other menu texts
- Sounds come from [Kenney assets all in one](https://kenney.itch.io/kenney-game-assets)
- Music is "Checkers Rag", made by Harry J. Lincoln (1913), sequenced by John Cowles (29/04/96). (mid file can be found [here](https://web.archive.org/web/20070124193733/http://primeshop.com/midlist3.htm))

### Libs
Game makes use of the DrawPrimitives and TextFonts libraries from [@vircon32](https://www.github.com/vircon32) provided under 3-Clause BSD License.
