
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <random>
using namespace std;

// ANSI color codes
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string BLUE   = "\033[34m";
const string YELLOW = "\033[33m";
const string RESET  = "\033[0m";

// Class for the game
class overFlowingPalletes
{
private:
    char originalBoard[6][6];
    char currentBoard[6][6];
    // variables for rows and columns
    int rows;
    int columns;

    // variable for targetColor tells the player what color the entire board must be to win the game
    char targetColor;

    // variable for moves keeps track of how many moves the player has made and maxMoves is the maximum number of moves the player can make before they lose the game
    int movesUsed, maxMoves;

    // Array of possible colors
    const char COLORS[4] = {'R', 'G', 'B', 'Y'};

    // Function to get ANSI color code for a given color character
    string getColorCode(char c)
    {
        switch(c)
        {
            case 'R': return RED;
            case 'G': return GREEN;
            case 'B': return BLUE;
            case 'Y': return YELLOW;
            default:  return RESET;
        }
    }

    // Function to generate a random color
    char randomColor()
    {
        return COLORS[rand() % 4];
    }

    // Function to fill board with random colors
    void randomizeBoard()
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                originalBoard[i][j] = randomColor();
                currentBoard[i][j]  = originalBoard[i][j];
            }
        }
    }

    // Pick a random target color
    char randomTargetColor()
    {
        return COLORS[rand() % 4];
    }

public:
    // Set the target color for the game
    void setTargetColor(char color)
    {
        targetColor = color;
    }

    // Function to set the maximum number of moves allowed
    void setMaxMoves(int maxMoves)
    {
        this->maxMoves = maxMoves;
    }

    // Function to set the number of moves used
    void setMovesUsed(int movesUsed)
    {
        this->movesUsed = movesUsed;
    }

    // Function to return target color
    char getTargetColor()
    {
        return targetColor;
    }

    // Function to return max moves
    int getMaxMoves()
    {
        return maxMoves;
    }

    // Function to return moves used
    int getMovesUsed()
    {
        return movesUsed;
    }

    // This part of the code is just for aesthetics generating a color grid
    void printColorGrid()
    {
        cout << "+---+---+---+---+" << endl;
        cout << "| ";
        for (int i = 0; i < 4; i++)
        {
            cout << getColorCode(COLORS[i]) << COLORS[i] << RESET << " | ";
        }
        cout << endl;
        cout << "+---+---+---+---+" << endl;
    }

    // Function to setup easy difficulty board
    void easyBoard()
    {
        // Set the board to 4x4 grid,
        rows = 4;
        columns = 4;

        // Set the original board, target color, max moves, and moves used
        srand(time(0));
        randomizeBoard();
        setTargetColor(randomTargetColor());
        setMaxMoves(5);
        setMovesUsed(0);
    }

    // Function to restart the game if player loses or wins
    void restartGame()
    {
        // Reset the current board to the original board
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                currentBoard[i][j] = originalBoard[i][j];
            }
        }

        setMovesUsed(0);
    }

    // Function to read the selected square's current color
    char readSquare(int row, int column)
    {
        return currentBoard[row][column];
    }

    // Function to prevent the player from selecting a square that is already the same color that matches the same square they are trying to change to
    bool isValidMove(int row, int column, char color)
    {
        if (currentBoard[row][column] == color)
        {
            return false;
        }
        return true;
    }

    // Floodfill function to change the color of the selected square and all adjacent squares of the same color to the new color
    void floodFill(int row, int column, char newColor, char originalColor)
    {
        // if the current square is out of bounds or is not the original color, return
        if (row < 0 || row >= rows || column < 0 || column >= columns)
        {
            return;
        }

        // if the current square is not the original color, return
        if (currentBoard[row][column] != originalColor)
        {
            return;
        }

        // change the color of the current square to the new color
        currentBoard[row][column] = newColor;

        // recursively call floodFill on the adjacent squares
        floodFill(row - 1, column, newColor, originalColor); // up
        floodFill(row + 1, column, newColor, originalColor); // down
        floodFill(row, column - 1, newColor, originalColor); // left
        floodFill(row, column + 1, newColor, originalColor); // right
    }

    // Function to get selected position, chosen new color, read original square, check if move is valid, increase moves used, and call floodfill function
    void makeMove(int row, int column, char newColor)
    {
        // Read the original color of the selected square
        char originalColor = readSquare(row, column);

        // Check if the move is valid (the new color is different from the original color)
        if (isValidMove(row, column, newColor))
        {
            // If the move is valid, increase the moves used and call the floodFill function
            setMovesUsed(movesUsed + 1);
            floodFill(row, column, newColor, originalColor);
        }
        else
        {
            cout << "Invalid move. Please select a different color." << endl;
        }
    }

    // Function to print the current board to the console
    void printBoard()
    {
        for (int i = 0; i < rows; i++)
        {
            cout << "+";
            for (int j = 0; j < columns; j++)
                cout << "---+";
            cout << endl;

            cout << "| ";
            for (int j = 0; j < columns; j++)
            {
                cout << getColorCode(currentBoard[i][j]) << currentBoard[i][j] << RESET << " | ";
            }
            cout << endl;
        }
        cout << "+";
        for (int j = 0; j < columns; j++)
            cout << "---+";
        cout << endl;
    }

    // Function to check win condition
    bool winConditon()
    {
        // loops through board and checks to see if the board is one color
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                if (currentBoard[i][j] != targetColor)
                {
                    // if any square is not the target color, return false
                    return false;
                }
            }
        }
        return true;
    }

    // Function to check lose condition
    bool loseCondition()
    {
        // if the player has used all their moves and has not won the game, they lose
        if (movesUsed >= maxMoves && !winConditon())
        {
            return true;
        }

        // if the board becomes any other solid color that is not the target color, the player loses
        char firstColor = currentBoard[0][0];
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                if (currentBoard[i][j] != firstColor)
                {
                    // if any square is not the same color as the first square, return false
                    return false;
                }
            }
        }

        // if the board is a solid color that is not the target color, return true
        if (firstColor != targetColor)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    // Medium difficulty 5x5
    void mediumBoard()
    {
        // Set the board to 5x5 grid,
        rows = 5;
        columns = 5;

        // The original board is a 5x5 grid with the following colors:
        // R = Red, G = Green, B = Blue, Y = Yellow
        srand(time(0));
        randomizeBoard();
        setTargetColor(randomTargetColor());
        setMaxMoves(7);
        setMovesUsed(0);
    }

    // Hard difficulty 6x6
    void hardBoard()
    {
        // Set the board to 6x6 grid,
        rows = 6;
        columns = 6;

        // The original board is a 6x6 grid with the following colors:
        // R = Red, G = Green, B = Blue, Y = Yellow
        srand(time(0));
        randomizeBoard();
        setTargetColor(randomTargetColor());
        setMaxMoves(10);
        setMovesUsed(0);
    }

    // Getters for rows and columns
    int getRows()    { return rows; }
    int getColumns() { return columns; }
};

int main()
{
    // Variable to store the player's selected difficulty level
    int difficulty;

    // Menu to introduce the game and ask the player to choose a difficulty level
    cout << "+----------------------------------------------------------+" << endl;
    cout << "|        Welcome to Overflowing Palletes!                  |" << endl;
    cout << "| Goal: change the entire board to the target color (X)   |" << endl;
    cout << "| within a certain number of moves.                        |" << endl;
    cout << "+----------------------------------------------------------+" << endl;
    cout << endl;

    cout << "Please choose a difficulty level: " << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    cout << "| 1. Easy   (4x4 board, target color is random, max moves is 5) |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    cout << "| 2. Medium (5x5 board, target color is random, max moves is 7) |" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    cout << "| 3. Hard   (6x6 board, target color is random, max moves is 10)|" << endl;
    cout << "+---------------------------------------------------------------+" << endl;
    cout << "Enter the number corresponding to your chosen difficulty level: ";
    cin >> difficulty;

    overFlowingPalletes game;

    // Switch statement to load the selected difficulty level
    switch (difficulty)
    {
    case 1:
        // Load easy board
        game.easyBoard();
        break;

    case 2:
        // Load medium board
        game.mediumBoard();
        break;

    case 3:
        // Load hard board
        game.hardBoard();
        break;

    default:
        cout << "Invalid difficulty. Loading easy board." << endl;
        game.easyBoard();
    }

    // Print the color selection grid
    cout << "\nAvailable colors:" << endl;
    game.printColorGrid();

    // Print the current board to the console
    cout << "\nThe target color is " 
         << game.getTargetColor() 
         << " and you have a maximum of " 
         << game.getMaxMoves() << " moves to win the game." << endl;

    // Print the current board to the console
    game.printBoard();

    // Shows how many moves the player has used and how many moves they have left
    cout << "You have used " << game.getMovesUsed() << " moves and have " 
         << game.getMaxMoves() - game.getMovesUsed() << " moves left." << endl;

    // Ask player for the row
    int row, column;
    char newColor;
    while (true)
    {
        // Ask player for the row but make it start from 1 instead of 0 to make it more user friendly
        cout << "\nEnter the row of the square you want to change (1-" << game.getRows() << "): ";
        cin >> row;
        // Ask player for the column
        cout << "Enter the column of the square you want to change (1-" << game.getColumns() << "): ";
        cin >> column;

        // Ask player for the new color
        cout << "Enter the new color you want to change to (R, G, B, Y): ";
        cin >> newColor;

        // convert newColor to uppercase if it is lowercase
        if (newColor >= 'a' && newColor <= 'z')
        {
            newColor = toupper(newColor);
        }

        // check to see if the user inputted valid number for row and column and R, G, B, Y for new color
        if (row < 1 || row > game.getRows() || column < 1 || column > game.getColumns() || 
           (newColor != 'R' && newColor != 'G' && newColor != 'B' && newColor != 'Y'))
        {
            cout << "Invalid input. Please enter a row and column between 1 and " 
                 << game.getRows() << " and a new color of R, G, B, or Y." << endl;
            continue;
        }

        // Subtract 1 from row and column to convert it back to 0 indexed for the makeMove function
        row--;
        column--;

        game.makeMove(row, column, newColor);

        // Print the current board to the console
        game.printBoard();

        // Shows how many moves the player has used and how many moves they have left
        cout << "You have used " << game.getMovesUsed() << " moves and have " 
             << game.getMaxMoves() - game.getMovesUsed() << " moves left." << endl;

        // Check win condition
        if (game.winConditon())
        {
            cout << "Congratulations! You win!" << endl;

            // Ask player if they want to play again
            char playAgain;
            cout << "Do you want to play again? (Y/N): ";
            cin >> playAgain;
            if (playAgain == 'Y' || playAgain == 'y')
            {
                game.restartGame();
                cout << "The target color is " << game.getTargetColor() 
                     << " and you have a maximum of " << game.getMaxMoves() 
                     << " moves to win the game." << endl;
                game.printBoard();
            }
            else
            {
                break;
            }
        }

        // Check lose condition
        if (game.loseCondition())
        {
            cout << "Sorry, you lose. Better luck next time!" << endl;

            // Give the reason for losing
            if (game.getMovesUsed() >= game.getMaxMoves())
            {
                cout << "You have used all your moves." << endl;
            }
            else
            {
                cout << "The board has become a solid color that is not the target color." << endl;
            }

            // Ask player if they want to play again
            char playAgain;
            cout << "Do you want to play again? (Y/N): ";
            cin >> playAgain;
            if (playAgain == 'Y' || playAgain == 'y')
            {
                game.restartGame();
                cout << "The target color is " << game.getTargetColor() 
                     << " and you have a maximum of " << game.getMaxMoves() 
                     << " moves to win the game." << endl;
                game.printBoard();
            }
            else
            {
                break;
            }
        }
    }

    return 0;
}
