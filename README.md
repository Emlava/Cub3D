_This project has been created as part of the 42 curriculum by elara-va._

## Description
Cub3D is a project whose aim is to render a 3D view of a 2D grid map by using a technique known as ray-casting.  
This technique was famously used in the game Wolfenstein 3D, and consists in casting rays from the player's point of view  
until they hit a surface, then measuring their length. We cast as many rays as the pixel-width of the window, using their length  
to know the height of the column of the projected surface that we are going to draw on a given pixel-column of our screen.  
Every frame is drawn by doing these calculations based on the current position and angle of view of the player, which means that,  
in order to create the illusion of movement, we just need to modify the player's coordinates or angle of view and render the frame again.

## Instructions
#### Compilation
To compile, run `make` or `make all`.  
To remove all the object files but keep the program binary, run `make clean`.  
To remove all the object files and the program binary, run `make fclean`.

#### Running the program
The name of the program will be cub3D, and it takes as argument a file with the .cub extension, which will contain the grid map to be used.  
To start the 3D visualization of the given map, run `./cub3d <your_map.cub>`.  
Use the **W**, **A**, **S**, and **D** keys to move the point of view (walk) through the map, and the left an right arrows to look left and right.

#### .cub file
The .cub file needs to include the paths to .xpm images to be used as the textures of the walls. Each path must be preceded by an identifier  
indicating the wall to which it will be applied: NO for the north wall, SO for the south wall, WE for the west wall, and EA for the east wall.  
One color has to be given for the ceiling, and one for the floor. They also have to be preceded by an identifier: C for the ceiling and F for  
the floor. The colors have to be given in RGB format in the following manner: _<0-255>, <0-255>, <0-255>_.

At the end of the .cub file, a grid map must be included, consisting of only 7 possible characters: 0 for a walkable space, 1 for a wall,  
N, S, W or E (as in cardinal points) for the player's starting position and spawning orientation, and ' ' (space) for an empty space.

Note that the map has to be enclosed (surrounded by 1s), there has to be one player, and any empty spaces (' ') must be either outside the  
enclosed map or surrounded by 1s. There are some maps and textures provided in this repository, which you can find inside the _maps_ folder.

## Resources
- Ray-Casting Tutorial For Game Development And Other Purposes by F. Permadi  
(https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/)  
#### AI Usage
Claude was used to better understand trigonometrical concepts needed for ray-casting.
