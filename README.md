# Nokia-Snake-Game
I built this C++ console-based Snake game to recreate the nostalgic thrill of the classic Nokia Snake while adding my own vibrant, custom-built flair. Right from launch, players are greeted by a bold, hand-crafted "SNAKE X NOKIA" title screen featuring mouse-clickable start buttons—an unexpected interactive touch for a terminal application. Inside the arena, players steer a growing snake using the arrow keys to eat food and rack up points. To keep the gameplay exciting, I designed strategically placed internal hurdles alongside seamless wrap-around walls, allowing the snake to pass through one boundary and emerge directly from the opposite side in the exact same row or column. Live score tracking and a dedicated game-over screen round out the full arcade experience.

Behind the scenes, I relied on custom Windows console utility functions to make the game feel smooth and responsive. I used gotoRowCol as the core rendering engine, leveraging exact screen coordinates to draw and erase the snake, spawn food, build the title art, and update the score in real time without constantly clearing the screen. Paired with hideConsoleCursor, which removes the distracting blinking terminal cursor, the movement stays crisp and flicker-free. Finally, I used the color function to transform a plain monochrome command prompt into a lively arcade display—giving the snake, food, arena walls, score box, and shifting hurdles distinct, eye-catching hues. Together, these C++ techniques turn a standard text console into a polished, genuinely fun retro game.
## Screenshots
![Screenshot 1](media/ss1.png)
![Screenshot 2](media/ss2.png)
![Screenshot 3](media/ss3.png)

## Gameplay Videos
- [Watch gameplay 1](media/SnakeGameplay1.mp4)
- [Watch gameplay 2](media/SnakeGameplay2.mp4)
