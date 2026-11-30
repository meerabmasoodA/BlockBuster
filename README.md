# BlockBuster



Part 1: Start to before Paddle (setup and level loading)

This part includes the SFML libraries and defines the game's constants (grid size, window size, brick, paddle and ball dimensions). It declares the global variables for the bricks, score, lives, ball and paddle positions. It also holds three functions: loadLvl() reads and validates the brick layout from level.txt, resetBall() puts the ball back on the paddle, and newGame() resets the score and lives and starts a fresh game.



Part 2: Paddle to Menu (gameplay logic and saving)

This part contains the core mechanics. movePad() moves the paddle with the arrow keys or A/D and keeps it inside the window. launch() fires the ball with Space in a random left or right direction. moveBall() handles wall bounces, paddle bounces and lost lives. brickAt() and hitBrick() detect brick collisions, reduce brick strength and add score. noBricks() checks for a win. The save functions (saveGame(), loadGame(), clearSave()) store and restore progress in savegame.txt, and handleInput() reads keyboard and window events.



Part 3: Menu to End (screens, drawing and main loop)

This part controls what the player sees and does on each screen. updateMenu(), updatePlay() and updateOver() run the menu, gameplay and game over states, and updateGame() picks between them. The drawing functions (drawText(), drawBricks(), drawHUD(), drawGame()) render the menu, bricks, paddle, ball, score, lives and win/lose screens. main() creates the window, loads the Arial font and runs the main loop of input, update and draw at 60 FPS.

