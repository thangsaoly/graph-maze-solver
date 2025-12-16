In this read me file, we will explain how to use the Graph Maze Solver program.

# Graph Maze Solver
This program is designed to solve mazes represented as 2D grids using graph traversal algorithms. It utilizes the SFML library for graphical representation and visualization of the maze and the solving process.

## Features
- Maze representation as a 2D grid.
- Graph traversal algorithms (BFS and DFS) to find the path from start to goal.
- Visualization of the maze and the solving process using SFML.

## Requirements
- C++11 or higher
- SFML library installed

## How to Use
1. Clone the repository to your local machine.
    `git clone <repository_url>`
   
3. Navigate to the project directory.
    `cd graph-maze-solver`
    
4. Compile the program using your preferred C++ compiler, ensuring that the SFML library is linked correctly.

    For Windows: `g++ main.cpp -o my_sfml_app -I C:\SFML-3.0.2\include -L C:\SFML-3.0.2\lib -l sfml-graphics -l sfml-window -l sfml-system`
   
    For Linux: `g++ main.cpp -o my_sfml_app -lsfml-graphics -lsfml-window -lsfml-system`
   
    For MacOS: `g++ main.cpp -o my_sfml_app -lsfml-graphics -lsfml-window -lsfml-system`
   

5. Run the compiled program.

    `./my_sfml_app.exe`
6. The program will display a window with the maze and visualize the solving process.        

## Customization
- You can modify the maze layout by changing the `maze` variable in the `main.cpp` file.
- You can change the start and goal positions by modifying the `start` and `goal` variables in the `main.cpp` file.  
## Acknowledgments
- SFML Library: https://www.sfml-dev.org/
## Contact
For any questions or suggestions, please contact [saoly.thang@student.cadt.edu.kh]
