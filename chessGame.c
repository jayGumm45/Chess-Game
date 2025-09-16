#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

//size of chessboard
#define boardSize 8


typedef struct
{
    int row;
    int col;
} Coord;

//direction for move checks
typedef enum {
    none,
    up,
    down,
    left,
    right,
    upLeft,
    upRight,
    downLeft,
    downRight
} Dir;

//chess pieces
typedef enum
{
    Empty,
    Pawn,
    Rook,
    Knight,
    Bishop,
    Queen,
    King
} PieceType;

//piece color
typedef enum
{
    None,
    White,
    Black
} Color;

typedef struct 
{
    PieceType type;
    Color color;
    bool canCastle;
} Piece;

typedef struct square
{
    Coord coord;
    Piece piece;

    struct square **up;
    struct square **down;
    struct square **left;
    struct square **right;
} Square;

//chessboard
Square *board[boardSize][boardSize];

bool coordEqual(Coord a, Coord b)
{
    if (a.row == b.row && a.col == b.col)
    {
        return true;
    }
    return false;
}

/*
* Function - posToCoord
* Expected Execution Time - O(1)
* Overview - Converts standard chess notation into board coordinates
* Preconditions - pos must be a string of length 2 where pos[0] is in 'a'-'h' and pos[1] is in '1'-'8'
* Output - Coord struct representing board coordinates
*/
Coord posToCoord(char *pos)
{
    char row = pos[1];
    char col = pos[0];
    int boardRow;
    int boardCol;
    switch (row)
    {
        case '1': 
            boardRow = 7;
            break;
        case '2': 
            boardRow = 6;
            break;
        case '3': 
            boardRow = 5;
            break;
        case '4': 
            boardRow = 4;
            break;
        case '5': 
            boardRow = 3;
            break;
        case '6': 
            boardRow = 2;
            break;
        case '7': 
            boardRow = 1;
            break;
        case '8': 
            boardRow = 0;
    }
    switch (col)
    {
        case 'a': 
            boardCol = 0;
            break;
        case 'b': 
            boardCol = 1;
            break;
        case 'c': 
            boardCol = 2;
            break;
        case 'd': 
            boardCol = 3;
            break;
        case 'e': 
            boardCol = 4;
            break;
        case 'f': 
            boardCol = 5;
            break;
        case 'g': 
            boardCol = 6;
            break;
        case 'h': 
            boardCol = 7;
    }
    return (Coord){boardRow, boardCol};
    
}

/*
* Function - initializeBoard
* Expected Execution TIme - O(n^2)
* Overeview - creates each Square on the board and sets directional pointers
* Postconditions - All board cells are allocated and linked directionally
*/
void initializeBoard()
{
    for (int row = 0; row < boardSize; row++)
    {
        for (int col = 0; col < boardSize; col++)
        {
            board[row][col] = (Square*)malloc(sizeof(Square));
            board[row][col]->coord = (Coord){row,col};
            board[row][col]->piece.type = Empty;
            board[row][col]->piece.color = None;
            board[row][col]->piece.canCastle = false;
            if (row - 1 >= 0)
            {
                board[row][col]->up = &board[row-1][col];
            } else {
                board[row][col]->up = NULL;
            }
            if (row + 1 <= 7)
            {
                board[row][col]->down = &board[row+1][col];
            } else {
                board[row][col]->down = NULL;
            }
            if (col-1 >= 0)
            {
                board[row][col]->left = &board[row][col-1];
            } else
            {
                board[row][col]->left = NULL;
            }
            if (col+1 <= 7)
            {
                board[row][col]->right = &board[row][col+1];
            } else {
                board[row][col]->right = NULL;
            }
        }
    }
}

void placePiece(Coord position, PieceType type, Color color, bool canCastle)
{
    if (board[position.row][position.col] != NULL)
    {
        board[position.row][position.col]->piece.type = type;
        board[position.row][position.col]->piece.color = color;
        board[position.row][position.col]->piece.canCastle = canCastle;
    }
    
}


/*
* Function - captureOrEmpty
* Expected Execution Time - O(1)
* Overview - determines if a move is allowed if the target square is empty or contains an opponent's piece
* Preconditions - both from and to must be non-null valid pointers
* Output - returns a bool that is true if the target square is empty or can be captured and otherwise returns false
*/
bool captureOrEmpty(Square *from, Square *to)
{
    if (to->piece.type == Empty)
    {
        return true;
    }
    else
    {
        return from->piece.color != to->piece.color;
    }
}

bool validPawnMove(Coord fromPos, Coord toPos)
{
    Square *from = board[fromPos.row][fromPos.col];
    Square *to = board[toPos.row][toPos.col];

    //separate conditions for white and black since the direction a pawn moves depends on its color
    if (from->piece.color == White)
    {
        //first move two spaces
        if ((fromPos.row == 6) && (fromPos.col == toPos.col) && fromPos.row-2==toPos.row)
        {
            //checks for pieces that could block the move
            if (to->piece.type == Empty && (*from->up)->piece.type == Empty)
            {
                return true;
            }
        }

        //checks target is empty and verifies target is valid with pointers from the initial position
        if (to->piece.type == Empty && (from->up != NULL && *from->up == to))
        {
            return true;
        }

        //checks for diagonal capture
        if (((from->up != NULL && (*from->up)->left != NULL && *(*from->up)->left == to) || 
        (from->up != NULL && (*from->up)->right != NULL && *(*from->up)->right == to)) && to->piece.color == Black)
        {
            return true;
        }
    }

    //Same but for black pieces
    if (from->piece.color == Black)
    {
        if (fromPos.row == 1 && fromPos.col == toPos.col && fromPos.row+2 == toPos.row)
        {
            if (to->piece.type == Empty && (*from->down)->piece.type == Empty)
            {
                return true;
            }
        }

        if (to->piece.type == Empty && (from->down != NULL && *from->down == to))
        {
            return true;
        }

        if (((from->down != NULL && (*from->down)->left != NULL && *(*from->down)->left == to) || 
        (from->down != NULL && (*from->down)->right != NULL && *(*from->down)->right == to)) && to->piece.color == Black)
        {
            return true;
        }
    }
    return false;
}

//validRookMove helper
Dir rookDirection(Coord from, Coord to)
{
    //sets direction of piece
    int rowDir = from.row - to.row;
    int colDir = from.col - to.col;

    if (colDir == 0)
    {
        if (rowDir > 0)
        {
            return up;
        } else {
            return down;
        }
    } else {
        if (colDir > 0)
        {
            return left;
        } else {
            return right;
        }
    }
}

bool validRookMove (Coord fromPos, Coord toPos)
{
    //checks target is same row or column for vertical/horizontal movement
    if (fromPos.row == toPos.row || fromPos.col == toPos.col)
    {
        //variable for later switch statement on direction
        Dir dir = rookDirection(fromPos, toPos);

        Square *curr = NULL;

        //checks all spaces between initial and target are empty, switch for different direction
        switch (dir)
        {
            case up:
                curr = *board[fromPos.row][fromPos.col]->up;
                while (curr->coord.row != toPos.row && curr->coord.col != toPos.col)
                {
                    if (curr->piece.type == Empty)
                    {
                        curr = *curr->up;
                    } else {
                        return false;
                    }
                }
                break;
            case down:
                curr = *board[fromPos.row][fromPos.col]->down;
                while (curr->coord.row != toPos.row && curr->coord.col != toPos.col)
                {
                    if (curr->piece.type == Empty)
                    {
                        curr = *curr->down;
                    } else {
                        return false;
                    }
                }
                break;
            case left:
                curr = *board[fromPos.row][fromPos.col]->left;
                while (curr->coord.row != toPos.row && curr->coord.col != toPos.col)
                {
                    if (curr->piece.type == Empty)
                    {
                        curr = *curr->left;
                    } else {
                        return false;
                    }
                }
                break;
            case right:
                curr = *board[fromPos.row][fromPos.col]->right;
                while (curr->coord.row != toPos.row && curr->coord.col != toPos.col)
                {
                    if (curr->piece.type == Empty)
                    {
                        curr = *curr->right;
                    } else {
                        return false;
                    }
                }
                break;
        }

        return captureOrEmpty(board[fromPos.row][fromPos.col], curr);
    }
    return false;
}

//validBishopMove helper
Dir bishopDirection(Coord from, Coord to)
{
    //same direction idea similar to rook
    int rowDir = from.row - to.row;
    int colDir = from.col - to.col;

    if (rowDir > 0)
    {
        if (colDir > 0)
        {
            return upLeft;
        } else {
            return upRight;
        }
    } else {
        if (colDir > 0)
        {
            return downLeft;
        } else {
            return downRight;
        }
    }
}

bool validBishopMove (Coord fromPos, Coord toPos)
{
    //checks that target is not same row and column as initial position for diagonal movement
    if (fromPos.row != toPos.row && fromPos.col != toPos.col)
    {

        Dir dir = bishopDirection(fromPos, toPos);


        Square *curr = NULL;

        //checks all squares between initial and target are empty
        switch (dir)
        {
            case upLeft:
                curr = *(*board[fromPos.row][fromPos.col]->up)->left;
                while (curr->coord.row != toPos.row && curr->coord.col != toPos.col)
                {
                    if (curr->piece.type == Empty)
                    {
                        curr = *(*curr->up)->left;
                    } else {
                        return false;
                    }
                }
                break;
            case upRight:
                curr = *(*board[fromPos.row][fromPos.col]->up)->right;
                while (curr->coord.row != toPos.row && curr->coord.col != toPos.col)
                {
                    if (curr->piece.type == Empty)
                    {
                        curr = *(*curr->up)->right;
                    } else {
                        return false;
                    }
                }
                break;
            case downLeft:
                curr = *(*board[fromPos.row][fromPos.col]->down)->left;
                while (curr->coord.row != toPos.row && curr->coord.col != toPos.col)
                {
                    if (curr->piece.type == Empty)
                    {
                        curr = *(*curr->down)->left;
                    } else {
                        return false;
                    }
                }
                break;
            case downRight:
                curr = *(*board[fromPos.row][fromPos.col]->down)->right;
                while (curr->coord.row != toPos.row && curr->coord.col != toPos.col)
                {
                    if (curr->piece.type == Empty)
                    {
                        curr = *(*curr->down)->right;
                    } else {
                        return false;
                    }
                }
                break;
        }

        return captureOrEmpty(board[fromPos.row][fromPos.col], curr);

    }
    return false;
}

bool validKnightMove(Coord fromPos, Coord toPos)
{
    Square *from = board[fromPos.row][fromPos.col];
    Square *to = board[toPos.row][toPos.col];

    //checks that the target is one of the 8 possible knight moves
    if ((from->up != NULL && (*from->up)->up != NULL && (*(*from->up)->up)->left != NULL) && *(*(*from->up)->up)->left == to)
    {
        return captureOrEmpty(from, to);
    }
    else if ((from->up != NULL && (*from->up)->left != NULL && (*(*from->up)->left)->left != NULL) && *(*(*from->up)->left)->left == to)
    {
        return captureOrEmpty(from, to);
    }
    else if ((from->up != NULL && (*from->up)->up != NULL && (*(*from->up)->up)->right != NULL) && *(*(*from->up)->up)->right == to)
    {
        return captureOrEmpty(from, to);
    }
    else if ((from->up != NULL && (*from->up)->right != NULL && (*(*from->up)->right)->right != NULL) && *(*(*from->up)->right)->right == to)
    {
        return captureOrEmpty(from, to);
    }
    else if ((from->down != NULL && (*from->down)->down != NULL && (*(*from->down)->down)->left != NULL) && *(*(*from->down)->down)->left == to)
    {
        return captureOrEmpty(from,to);
    }
    else if ((from->down != NULL && (*from->down)->left != NULL && (*(*from->down)->left)->left != NULL) && *(*(*from->down)->left)->left == to)
    {
        return captureOrEmpty(from,to);
    }
    else if ((from->down != NULL && (*from->down)->down != NULL && (*(*from->down)->down)->right != NULL) && *(*(*from->down)->down)->right == to)
    {
        return captureOrEmpty(from,to);
    }
    else if ((from->down != NULL && (*from->down)->right != NULL && (*(*from->down)->right)->right != NULL) && *(*(*from->down)->right)->right == to)
    {
        return captureOrEmpty(from,to);
    }
    return false;
}

bool validQueenMove (Coord fromPos, Coord toPos)
{
    //since queen moves either diagonally (like bishop) or vertically/horizontally (like rook), just check both other checks in one
    return validRookMove(fromPos, toPos) || validBishopMove(fromPos, toPos);
    
}

/*
* Function - appendChar
* Expected Execution time - O(1)
* Overview - Appends a character to the end of a string for the purpose of a string to represent a chess piece
* Preconditions - str must have enough space to hold the new character
* Postconditions - The character is added to the end of the string
*/
void appendChar(char *str, char c) {
    int length = strlen(str);

    str[length] = c;
    str[length + 1] = '\0'; 
}

/*
* Function - pieceText
* Expected Execution time - O(1)
* Overview - Converts a piece's type and color into a two character string
* Preconditions - piece must be a valid pointer and text must be a char array of at least 3
*text contains the piece representation
*/
void pieceText(Piece *piece, char *text)
{
    char typePiece;
    char color;

    switch (piece->type)
    {
        case Pawn:
            typePiece = 'P';
            break;
        case Rook:
            typePiece = 'R';
            break;
        case Knight:
            typePiece = 'N';
            break;
        case Bishop:
            typePiece = 'B';
            break;
        case Queen:
            typePiece = 'Q';
            break;
        case King:
            typePiece = 'K';
            break;
        default:
    }
    switch (piece->color)
    {
        case White:
            color = 'W';
            break;
        case Black:
            color = 'B';
            break;
        default:
    }

    appendChar(text, typePiece);
    appendChar(text, color);
}

/*
* Function - generateNewBoard
* Expected Execution Time - O(1)
* Overview - places all pieces in the standard initial chess set up
* Preconditions - the board must be initialized using initializeBoard()
*/
void generateNewBoard()
{
    placePiece((Coord){0,0}, Rook, Black, true);
    placePiece((Coord){0,1}, Knight, Black, false);
    placePiece((Coord){0,2}, Bishop, Black, false);
    placePiece((Coord){0,3}, Queen, Black, false);
    placePiece((Coord){0,4}, King, Black, true);
    placePiece((Coord){0,5}, Bishop, Black, false);
    placePiece((Coord){0,6}, Knight, Black, false);
    placePiece((Coord){0,7}, Rook, Black, true);

    for (int col = 0; col < boardSize; col++)
    {
        placePiece((Coord){1,col}, Pawn, Black, false);
    }
    for (int col = 0; col < boardSize; col++)
    {
        placePiece((Coord){6,col}, Pawn, White, false);
    }

    placePiece((Coord){7,0}, Rook, White, true);
    placePiece((Coord){7,1}, Knight, White, false);
    placePiece((Coord){7,2}, Bishop, White, false);
    placePiece((Coord){7,3}, Queen, White, false);
    placePiece((Coord){7,4}, King, White, true);
    placePiece((Coord){7,5}, Bishop, White, false);
    placePiece((Coord){7,6}, Knight, White, false);
    placePiece((Coord){7,7}, Rook, White, true);
}

/*
* Function - generateGameBoard
* Expected Execution time - O(1)
* Overview - creates a board layout of the middle of a game I played with my friend the other day
* Preconditions - the board must be initialized using initializeBoard()
*/
void generateGameBoard() 
{
    placePiece((Coord){0,0}, Rook, Black, false);
    placePiece((Coord){0,3}, Bishop, Black, false);
    placePiece((Coord){0,5}, King, Black, false);
    placePiece((Coord){0,7}, Rook, Black, false);
    placePiece((Coord){1,0}, Pawn, Black, false);
    placePiece((Coord){1,1}, Pawn, Black, false);
    placePiece((Coord){1,2}, Pawn, Black, false);
    placePiece((Coord){1,5}, Pawn, Black, false);
    placePiece((Coord){1,6}, Pawn, Black, false);
    placePiece((Coord){1,7}, Pawn, Black, false);
    placePiece((Coord){2,2}, Knight, Black, false);
    placePiece((Coord){2,3}, Queen, Black, false);
    placePiece((Coord){2,5}, Knight, Black, false);
    placePiece((Coord){3,1}, Bishop, White, false);
    placePiece((Coord){3,2}, Bishop, Black, false);
    placePiece((Coord){3,4}, Pawn, Black, false);
    placePiece((Coord){4,4}, Pawn, White, false);
    placePiece((Coord){5,2}, Pawn, White, false);
    placePiece((Coord){5,5}, Knight, White, false);
    placePiece((Coord){6,0}, Pawn, White, false);
    placePiece((Coord){6,1}, Pawn, White, false);
    placePiece((Coord){6,3}, Knight, White, false);
    placePiece((Coord){6,6}, Pawn, White, false);
    placePiece((Coord){6,7}, Pawn, White, false);
    placePiece((Coord){7,0}, Rook, White, false);
    placePiece((Coord){7,2}, Bishop, White, false);
    placePiece((Coord){7,3}, Queen, White, false);
    placePiece((Coord){7,4}, King, White, false);
    placePiece((Coord){7,7}, Rook, White, false);
}

void printBoard() 
{
    //make a boarder for the printed board
    for (int i = 0; i < 8; i++)
    {
        printf("___");
    }
    printf("\n");
    for (int row = 0; row < boardSize; row++)
    {
        for (int col = 0; col < boardSize; col++)
        {
            Piece curr = board[row][col]->piece;
            if (curr.type == Empty)
            {
                printf(".  ");
            }
            else 
            {
                //string with length 3 for piece type (one char), color (one char), and null terminator
                char pieceDisplay[3] = "";
                pieceText(&curr, pieceDisplay);
                printf("%s ", pieceDisplay);
            }
        }
        printf("\n");
        
    }
    //bottom of boarder
        for (int i = 0; i < 8; i++)
        {
            printf("___");
        }
        printf("\n");
}

//determines if the king is in check by a pawn
bool pawnCheck(Square *kingSpace)
{
    if (kingSpace->piece.color == White)
    {
        if ((kingSpace->down != NULL && (*kingSpace->down)->left != NULL && ((*(*kingSpace->down)->left)->piece.type == Pawn && (*(*kingSpace->down)->left)->piece.color == Black)) ||
        kingSpace->down != NULL && (*kingSpace->down)->right != NULL && ((*(*kingSpace->down)->right)->piece.type == Pawn && (*(*kingSpace->down)->right)->piece.color == Black))
        {
            return true;
        }
    }
    if (kingSpace->piece.color == Black)
    {
        if ((kingSpace->up != NULL && (*kingSpace->up)->left != NULL && ((*(*kingSpace->up)->left)->piece.type == Pawn && (*(*kingSpace->up)->left)->piece.color == White)) ||
        kingSpace->up != NULL && (*kingSpace->up)->right != NULL && ((*(*kingSpace->up)->right)->piece.type == Pawn && (*(*kingSpace->up)->right)->piece.color == White))
        {
            return true;
        }
    }
    return false;
}

//locates pawn attacker
Coord pawnAttacker(Square *kingSpace)
{
    if (kingSpace->piece.color == White)
    {
        if (kingSpace->down != NULL && (*kingSpace->down)->left != NULL && (*(*kingSpace->down)->left)->piece.type == Pawn)
        {
            if ((*(*kingSpace->down)->left)->piece.color == Black)
            {
                return (*(*kingSpace->down)->left)->coord;
            }
        }
        else if (kingSpace->down != NULL && (*kingSpace->down)->right != NULL && (*(*kingSpace->down)->right)->piece.type == Pawn)
        {
            if ((*(*kingSpace->down)->right)->piece.color == Black)
            {
                return (*(*kingSpace->down)->right)->coord;
            }
        }
    }
    if (kingSpace->piece.color == Black)
    {
        if (kingSpace->up != NULL && (*kingSpace->up)->left != NULL && (*(*kingSpace->up)->left)->piece.type == Pawn)
        {
            if ((*(*kingSpace->up)->left)->piece.color == White)
            {
                return (*(*kingSpace->up)->left)->coord;
            }
        }
        else if (kingSpace->up != NULL && (*kingSpace->up)->right != NULL && (*(*kingSpace->up)->right)->piece.type == Pawn)
        {
            if ((*(*kingSpace->up)->right)->piece.color == White)
            {
                return (*(*kingSpace->up)->right)->coord;
            }
        }
    }
    return (Coord){-1, -1};
}

//determines if the king is in check by a rook
bool rookCheck(Square *kingSpace)
{
    Square *curr = NULL;
    if (kingSpace->up != NULL)
    {
        curr = *kingSpace->up;
        while (curr != NULL)
        {
            if (curr->piece.type == Rook && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }

            if (curr->up != NULL)
            {
                curr = *curr->up;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down != NULL)
    {
        curr = *kingSpace->down;
        while (curr != NULL)
        {
            if (curr->piece.type == Rook && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }

            if (curr->down != NULL)
            {
                curr = *curr->down;
            }
            else
            {
                curr = NULL;
            }        
        }
    }
    if (kingSpace->left != NULL)
    {
        curr = *kingSpace->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Rook && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->left != NULL)
            {
                curr = *curr->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->right != NULL)
    {
        curr = *kingSpace->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Rook && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->right != NULL)
            {
                curr = *curr->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
}

//locates rook attacker
Coord rookAttacker(Square *kingSpace)
{
    Square *curr = NULL;
    if (kingSpace->up != NULL)
    {
        curr = *kingSpace->up;
        while (curr != NULL)
        {
            if (curr->piece.type == Rook && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }

            if (curr->up != NULL)
            {
                curr = *curr->up;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down != NULL)
    {
        curr = *kingSpace->down;
        while (curr != NULL)
        {
            if (curr->piece.type == Rook && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }

            if (curr->down != NULL)
            {
                curr = *curr->down;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->left != NULL)
    {
        curr = *kingSpace->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Rook && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }

            if (curr->left != NULL)
            {
                curr = *curr->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->right != NULL)
    {
        curr = *kingSpace->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Rook && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }

            if (curr->right != NULL)
            {
                curr = *curr->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    return (Coord){-1,-1};
}

//determines if king is in check by a bishop
bool bishopCheck(Square *kingSpace)
{
    Square *curr = NULL;
    if (kingSpace->up && (*kingSpace->up)->left)
    {
        curr = *(*kingSpace->up)->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Bishop && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->up != NULL && (*curr->up)->left != NULL)
            {
                curr = *(*curr->up)->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->up && (*kingSpace->up)->right)
    {
        curr = *(*kingSpace->up)->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Bishop && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->up != NULL && (*curr->up)->right != NULL)
            {
                curr = *(*curr->up)->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down && (*kingSpace->down)->left)
    {
        curr = *(*kingSpace->down)->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Bishop && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->down != NULL && (*curr->down)->left != NULL)
            {
                curr = *(*curr->down)->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down && (*kingSpace->down)->right)
    {
        curr = *(*kingSpace->down)->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Bishop && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->down != NULL && (*curr->down)->right != NULL)
            {
                curr = *(*curr->down)->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    return false;
}

//locates bishop attacker
Coord bishopAttacker(Square *kingSpace)
{
    Square *curr = NULL;
    if (kingSpace->up != NULL && (*kingSpace->up)->left != NULL)
    {
        curr = *(*kingSpace->up)->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Bishop && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->up != NULL && (*curr->up)->left != NULL)
            {
                curr = *(*curr->up)->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->up != NULL && (*kingSpace->up)->right != NULL)
    {
        curr = *(*kingSpace->up)->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Bishop && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->up != NULL && (*curr->up)->right != NULL)
            {
                curr = *(*curr->up)->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down != NULL && (*kingSpace->down)->left != NULL)
    {
        curr = *(*kingSpace->down)->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Bishop && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->down != NULL && (*curr->up)->left != NULL)
            {
                curr = *(*curr->down)->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down != NULL && (*kingSpace->down)->right != NULL)
    {
        curr = *(*kingSpace->down)->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Bishop && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->up != NULL && (*curr->down)->right != NULL)
            {
                curr = *(*curr->down)->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    return (Coord){-1,-1};
}

//determines if king is in check by a knight
bool knightCheck(Square *kingSpace)
{
    if ((kingSpace->up != NULL && (*kingSpace->up)->up != NULL && (*(*kingSpace->up)->up)->left != NULL) && (*(*(*kingSpace->up)->up)->left)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->up)->up)->left)->piece.color != kingSpace->piece.color)
        {
            return true;
        }
    }
    else if ((kingSpace->up != NULL && (*kingSpace->up)->left != NULL && (*(*kingSpace->up)->left)->left != NULL) && (*(*(*kingSpace->up)->left)->left)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->up)->left)->left)->piece.color != kingSpace->piece.color)
        {
            return true;
        }
    }
    else if ((kingSpace->up != NULL && (*kingSpace->up)->up != NULL && (*(*kingSpace->up)->up)->right != NULL) && (*(*(*kingSpace->up)->up)->right)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->up)->up)->right)->piece.color != kingSpace->piece.color)
        {
            return true;
        }
    }
    else if ((kingSpace->up != NULL && (*kingSpace->up)->right != NULL && (*(*kingSpace->up)->right)->right != NULL) && (*(*(*kingSpace->up)->right)->right)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->up)->right)->right)->piece.color != kingSpace->piece.color)
        {
            return true;
        }
    }
    else if ((kingSpace->down != NULL && (*kingSpace->down)->down != NULL && (*(*kingSpace->down)->down)->left != NULL) && (*(*(*kingSpace->down)->down)->left)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->down)->down)->left)->piece.color != kingSpace->piece.color)
        {
            return true;
        }
    }
    else if ((kingSpace->down != NULL && (*kingSpace->down)->left != NULL && (*(*kingSpace->down)->left)->left != NULL) && (*(*(*kingSpace->down)->left)->left)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->down)->left)->left)->piece.color != kingSpace->piece.color)
        {
            return true;
        }
    }
    else if ((kingSpace->down != NULL && (*kingSpace->down)->down != NULL && (*(*kingSpace->down)->down)->right != NULL) && (*(*(*kingSpace->down)->down)->right)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->down)->down)->right)->piece.color != kingSpace->piece.color)
        {
            return true;
        }
    }
    else if ((kingSpace->down != NULL && (*kingSpace->down)->right != NULL && (*(*kingSpace->down)->right)->right != NULL) && (*(*(*kingSpace->down)->right)->right)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->down)->right)->right)->piece.color != kingSpace->piece.color)
        {
            return true;
        }
    }
    return false;
}

//locates knight attacker
Coord knightAttacker(Square *kingSpace)
{
    if ((kingSpace->up != NULL && (*kingSpace->up)->up != NULL && (*(*kingSpace->up)->up)->left != NULL) && (*(*(*kingSpace->up)->up)->left)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->up)->up)->left)->piece.color != kingSpace->piece.color)
        {
            return (*(*(*kingSpace->up)->up)->left)->coord;
        }
    }
    else if ((kingSpace->up != NULL && (*kingSpace->up)->left != NULL && (*(*kingSpace->up)->left)->left != NULL) && (*(*(*kingSpace->up)->left)->left)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->up)->left)->left)->piece.color != kingSpace->piece.color)
        {
            return (*(*(*kingSpace->up)->left)->left)->coord;
        }
    }
    else if ((kingSpace->up != NULL && (*kingSpace->up)->up != NULL && (*(*kingSpace->up)->up)->right != NULL) && (*(*(*kingSpace->up)->up)->right)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->up)->up)->right)->piece.color != kingSpace->piece.color)
        {
            return (*(*(*kingSpace->up)->up)->right)->coord;
        }
    }
    else if ((kingSpace->up != NULL && (*kingSpace->up)->right != NULL && (*(*kingSpace->up)->right)->right != NULL) && (*(*(*kingSpace->up)->right)->right)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->up)->right)->right)->piece.color != kingSpace->piece.color)
        {
            return (*(*(*kingSpace->up)->right)->right)->coord;
        }
    }
    else if ((kingSpace->down != NULL && (*kingSpace->down)->down != NULL && (*(*kingSpace->down)->down)->left != NULL) && (*(*(*kingSpace->down)->down)->left)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->down)->down)->left)->piece.color != kingSpace->piece.color)
        {
            return (*(*(*kingSpace->down)->down)->left)->coord;
        }
    }
    else if ((kingSpace->down != NULL && (*kingSpace->down)->left != NULL && (*(*kingSpace->down)->left)->left != NULL) && (*(*(*kingSpace->down)->left)->left)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->down)->left)->left)->piece.color != kingSpace->piece.color)
        {
            return (*(*(*kingSpace->down)->left)->left)->coord;
        }
    }
    else if ((kingSpace->down != NULL && (*kingSpace->down)->down != NULL && (*(*kingSpace->down)->down)->right != NULL) && (*(*(*kingSpace->down)->down)->right)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->down)->down)->right)->piece.color != kingSpace->piece.color)
        {
            return (*(*(*kingSpace->down)->down)->right)->coord;
        }
    }
    else if ((kingSpace->down != NULL && (*kingSpace->down)->right != NULL && (*(*kingSpace->down)->right)->right != NULL) && (*(*(*kingSpace->down)->right)->right)->piece.type == Knight)
    {
        if ((*(*(*kingSpace->down)->right)->right)->piece.color != kingSpace->piece.color)
        {
            return (*(*(*kingSpace->down)->right)->right)->coord;
        }
    }
    return (Coord){-1,-1};
}

//determines if king is in check by a queen
bool queenCheck(Square *kingSpace)
{
    Square *curr = NULL;
    if (kingSpace->up != NULL)
    {
        curr = *kingSpace->up;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }

            if (curr->up != NULL)
            {
                curr = *curr->up;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down != NULL)
    {
        curr = *kingSpace->down;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }

            if (curr->down != NULL)
            {
                curr = *curr->down;
            }
            else
            {
                curr = NULL;
            }        
        }
    }
    if (kingSpace->left != NULL)
    {
        curr = *kingSpace->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->left != NULL)
            {
                curr = *curr->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->right != NULL)
    {
        curr = *kingSpace->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->right != NULL)
            {
                curr = *curr->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->up && (*kingSpace->up)->left)
    {
        curr = *(*kingSpace->up)->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->up != NULL && (*curr->up)->left != NULL)
            {
                curr = *(*curr->up)->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->up && (*kingSpace->up)->right)
    {
        curr = *(*kingSpace->up)->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->up != NULL && (*curr->up)->right != NULL)
            {
                curr = *(*curr->up)->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down && (*kingSpace->down)->left)
    {
        curr = *(*kingSpace->down)->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->down != NULL && (*curr->down)->left != NULL)
            {
                curr = *(*curr->down)->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down && (*kingSpace->down)->right)
    {
        curr = *(*kingSpace->down)->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return true;
            }
            
            if (curr->down != NULL && (*curr->down)->right != NULL)
            {
                curr = *(*curr->down)->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    return false;

}

//locates queen attacker
Coord queenAttacker(Square *kingSpace)
{
    Square *curr = NULL;
    if (kingSpace->up != NULL)
    {
        curr = *kingSpace->up;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }

            if (curr->up != NULL)
            {
                curr = *curr->up;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down != NULL)
    {
        curr = *kingSpace->down;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }

            if (curr->down != NULL)
            {
                curr = *curr->down;
            }
            else
            {
                curr = NULL;
            }        
        }
    }
    if (kingSpace->left != NULL)
    {
        curr = *kingSpace->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->left != NULL)
            {
                curr = *curr->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->right != NULL)
    {
        curr = *kingSpace->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->right != NULL)
            {
                curr = *curr->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->up && (*kingSpace->up)->left)
    {
        curr = *(*kingSpace->up)->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->up != NULL && (*curr->up)->left != NULL)
            {
                curr = *(*curr->up)->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->up && (*kingSpace->up)->right)
    {
        curr = *(*kingSpace->up)->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->up != NULL && (*curr->up)->right != NULL)
            {
                curr = *(*curr->up)->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down && (*kingSpace->down)->left)
    {
        curr = *(*kingSpace->down)->left;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->down != NULL && (*curr->down)->left != NULL)
            {
                curr = *(*curr->down)->left;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    if (kingSpace->down && (*kingSpace->down)->right)
    {
        curr = *(*kingSpace->down)->right;
        while (curr != NULL)
        {
            if (curr->piece.type == Queen && kingSpace->piece.color != curr->piece.color)
            {
                return curr->coord;
            }
            
            if (curr->down != NULL && (*curr->down)->right != NULL)
            {
                curr = *(*curr->down)->right;
            }
            else
            {
                curr = NULL;
            }
        }
    }
    return (Coord){-1,-1};
}

//determines if king is in check by king (only use case for checking a potential king move)
bool kingCheck(Square *kingSpace)
{
    if (kingSpace->up != NULL && (*kingSpace->up)->piece.type == King)
    {
        return true;
    }
    else if (kingSpace->down != NULL &&(*kingSpace->down)->piece.type == King)
    {
        return true;
    }
    else if (kingSpace->left != NULL &&(*kingSpace->left)->piece.type == King)
    {
        return true;
    }
    else if (kingSpace->right != NULL &&(*kingSpace->right)->piece.type == King)
    {
        return true;
    }
    else if (kingSpace->up != NULL && (*kingSpace->up)->left != NULL && (*(*kingSpace->up)->left)->piece.type == King)
    {
        return true;
    }
    else if (kingSpace->up != NULL && (*kingSpace->up)->right != NULL && (*(*kingSpace->up)->right)->piece.type == King)
    {
        return true;
    }
    else if (kingSpace->down != NULL && (*kingSpace->down)->left != NULL && (*(*kingSpace->down)->left)->piece.type == King)
    {
        return true;
    }
    else if (kingSpace->down != NULL && (*kingSpace->down)->right != NULL && (*(*kingSpace->down)->right)->piece.type == King)
    {
        return true;
    }
    return false;
}

bool isCheck(Square *kingSpace)
{
    bool check = false;
    check = pawnCheck(kingSpace) || rookCheck(kingSpace) || bishopCheck(kingSpace) || knightCheck(kingSpace) || queenCheck(kingSpace) || kingCheck(kingSpace);
    return check;
}

bool kingMoveHelper (Square *from, Square *to)
{
    //moves king to new space temporarily for isCheck
    Piece temp = to->piece;
    to->piece = from->piece;
    from->piece = (Piece){Empty, None, false};
    bool check = isCheck(to);
    from->piece = to->piece;
    to->piece = temp;
    return check;
}

//validKingMove here to use isCheck function to determine valid moves
bool validKingMove (Coord fromPos, Coord toPos)
{
    Square *from = board[fromPos.row][fromPos.col];
    Square *to = board[toPos.row][toPos.col];

    bool moveIsCheck = false;
    //checks that the target is a square adjacent or diagonally adjacent to the initial 
    if ( (from->up != NULL && *from->up == to))
    {
        moveIsCheck = kingMoveHelper(from, to);
    }
    else if (from->down != NULL && *from->down == to)
    {
        moveIsCheck = kingMoveHelper(from, to);
    }
    else if (from->left != NULL && *from->left == to)
    {
        moveIsCheck = kingMoveHelper(from, to);
    }
    else if (from->right != NULL && *from->right == to)
    {
        moveIsCheck = kingMoveHelper(from, to);
    }
    else if (from->up != NULL && (*from->up)->left != NULL && *(*from->up)->left == to)
    {
        moveIsCheck = kingMoveHelper(from, to);
    }
    else if (from->up != NULL && (*from->up)->right != NULL && *(*from->up)->right == to) 
    {
        moveIsCheck = kingMoveHelper(from, to);
    }
    else if (from->down != NULL && (*from->down)->left != NULL && *(*from->down)->left == to)
    {
        moveIsCheck = kingMoveHelper(from, to);
    }
    else if (from->down != NULL && (*from->down)->right != NULL && *(*from->down)->right == to)
    {
        moveIsCheck = kingMoveHelper(from, to);
    }

    if (!moveIsCheck)
    {
        return captureOrEmpty(from, to);
    }
    return false;
}

/*
* Function - checkIfValid
* Expected Execution Time - O(n)
* Overview - Determines if a move between two coordinates is legal
* Preconditions - from and to must be valid coordinates 
*/
bool checkIfValid(Coord from, Coord to)
{
    switch (board[from.row][from.col]->piece.type) 
    {
        case Empty:
            return false;
        case Pawn:
            return validPawnMove(from, to);
        case Rook:
            return validRookMove(from, to);
        case Bishop:
            return validBishopMove(from, to);
        case Knight:
            return validKnightMove(from, to);
        case Queen:
            return validQueenMove(from, to);
        case King:
            return validKingMove(from, to);
    }
}

void findAttacker(Square *kingSquare, Coord attackers[2])
{
    //there is often only up to two attackers at one time so I will assume there can be at maximum 2 to help reduce edge cases
    Coord attacker1 = {-1,-1};
    Coord attacker2 = {-1,-1};
    if (pawnCheck(kingSquare))
    {
        attacker1 = pawnAttacker(kingSquare);
    }
    if (rookCheck(kingSquare))
    {
        if (!coordEqual(attacker1, (Coord){-1,-1}))
        {
            attacker2 = rookAttacker(kingSquare);
        }
        attacker1 = rookAttacker(kingSquare);
    }
    if (bishopCheck(kingSquare))
    {
        if (!coordEqual(attacker1, (Coord){-1,-1}))
        {
            attacker2 = bishopAttacker(kingSquare);
        }
        attacker1 = bishopAttacker(kingSquare);
        
    }
    if (knightCheck(kingSquare))
    {
        if (!coordEqual(attacker1, (Coord){-1,-1}))
        {
            attacker2 = knightAttacker(kingSquare);
        }
        attacker1 = knightAttacker(kingSquare);
    }
    if (queenCheck(kingSquare))
    {
        if (!coordEqual(attacker1, (Coord){-1,-1}))
        {
            attacker2 = queenAttacker(kingSquare);
        }
        attacker1 = queenAttacker(kingSquare);
    }
    attackers[0] = attacker1;
    attackers[1] = attacker2;
}

bool captureAttackerlogic(Square *kingSquare, Coord attCoord)
{
    for (int row = 0; row < boardSize; row++)
    {
        for (int col = 0; col < boardSize; col++)
        {
            Square *curr = board[row][col];
            if (curr->piece.color == kingSquare->piece.color && curr->piece.type != King)
            {
                Coord from = {row, col};
                if (checkIfValid(from, attCoord))
                {
                    Piece temp = board[attCoord.row][attCoord.col]->piece;
                    board[attCoord.row][attCoord.col]->piece = curr->piece;
                    board[from.row][from.col]->piece = (Piece){Empty, None};

                    bool stillInCheck = isCheck(kingSquare);

                    board[from.row][from.col]->piece = curr->piece;
                    board[attCoord.row][attCoord.col]->piece = temp;

                    if (!stillInCheck)
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool canCaptureAttacker(Square *kingSquare, Coord attackers[])
{
    if (!coordEqual(attackers[0], (Coord){-1,-1}) && coordEqual(attackers[1], (Coord){-1,-1}))
    {
        return captureAttackerlogic(kingSquare, attackers[0]);
    }
    else if (!coordEqual(attackers[1], (Coord){-1,-1}))
    {
        for (int i = 0; i < 2; i++)
        {
            return captureAttackerlogic(kingSquare, attackers[i]);
        }
    }
    return false;
}

int getPathBetween(Square *kingSquare, Square *attacker, Coord *pathSquares)
{
    int squareCount = 0;
    if (attacker->piece.type == Rook)
    {
        Dir dir = rookDirection(kingSquare->coord, attacker->coord);

        Square *curr = NULL;

        switch (dir)
        {
            case up:
                curr = *kingSquare->up;
                while (curr != attacker)
                {
                    pathSquares[squareCount++] = curr->coord;
                    curr = *curr->up;
                }
                return squareCount;
            case down:
                curr = *kingSquare->down;
                while (curr != attacker)
                {
                    pathSquares[squareCount++] = curr->coord;
                    curr = *curr->down;
                }
                return squareCount;
            case left:
                curr = *kingSquare->left;
                while (curr != attacker)
                {
                    pathSquares[squareCount++] = curr->coord;
                    curr = *curr->left;
                }
                return squareCount;
            case right:
                curr = *kingSquare->right;
                while (curr != attacker)
                {
                    pathSquares[squareCount++] = curr->coord;
                    curr = *curr->right;
                }
                return squareCount;
        }
    }
    else if (attacker->piece.type == Bishop)
    {
        Dir dir = bishopDirection(kingSquare->coord, attacker->coord);

        Square *curr = NULL;

        switch (dir)
        {
            case upLeft:
                curr = *(*kingSquare->up)->left;
                while (curr != attacker)
                {
                    pathSquares[squareCount++] = curr->coord;
                    curr = *(*curr->up)->left;
                }
                return squareCount;
            case upRight:
                curr = *(*kingSquare->up)->right;
                while (curr != attacker)
                {
                    pathSquares[squareCount++] = curr->coord;
                    curr = *(*curr->up)->right;
                }
                return squareCount;
            case downLeft:
                curr = *(*kingSquare->down)->left;
                while (curr != attacker)
                {
                    pathSquares[squareCount++] = curr->coord;
                    curr = *(*curr->down)->left;
                }
                return squareCount;
            case downRight:
                curr = *(*kingSquare->down)->right;
                while (curr != attacker)
                {
                    pathSquares[squareCount++] = curr->coord;
                    curr = *(*curr->down)->right;
                }
                return squareCount;
        }
    }
    else if (attacker->piece.type == Queen)
    {
        //attacking like rook
        if (kingSquare->coord.row == attacker->coord.row || kingSquare->coord.col == attacker->coord.col)
        {
            Dir dir = rookDirection(kingSquare->coord, attacker->coord);

            Square *curr = NULL;

            switch (dir)
            {
                case up:
                    curr = *kingSquare->up;
                    while (curr != attacker)
                    {
                        pathSquares[squareCount++] = curr->coord;
                        curr = *curr->up;
                    }
                    return squareCount;
                case down:
                    curr = *kingSquare->down;
                    while (curr != attacker)
                    {
                        pathSquares[squareCount++] = curr->coord;
                        curr = *curr->down;
                    }
                    return squareCount;
                case left:
                    curr = *kingSquare->left;
                    while (curr != attacker)
                    {
                        pathSquares[squareCount++] = curr->coord;
                        curr = *curr->left;
                    }
                    return squareCount;
                case right:
                    curr = *kingSquare->right;
                    while (curr != attacker)
                    {
                        pathSquares[squareCount++] = curr->coord;
                        curr = *curr->right;
                    }
                    return squareCount;
            }
        }
        else //attacking like bishop
        {
            Dir dir = bishopDirection(kingSquare->coord, attacker->coord);

            Square *curr = NULL;

            switch (dir)
            {
                case upLeft:
                    curr = *(*kingSquare->up)->left;
                    while (curr != attacker)
                    {
                        pathSquares[squareCount++] = curr->coord;
                        curr = *(*curr->up)->left;
                    }
                    return squareCount;
                case upRight:
                    curr = *(*kingSquare->up)->right;
                    while (curr != attacker)
                    {
                        pathSquares[squareCount++] = curr->coord;
                        curr = *(*curr->up)->right;
                    }
                    return squareCount;
                case downLeft:
                    curr = *(*kingSquare->down)->left;
                    while (curr != attacker)
                    {
                        pathSquares[squareCount++] = curr->coord;
                        curr = *(*curr->down)->left;
                    }
                    return squareCount;
                case downRight:
                    curr = *(*kingSquare->down)->right;
                    while (curr != attacker)
                    {
                        pathSquares[squareCount++] = curr->coord;
                        curr = *(*curr->down)->right;
                    }
                    return squareCount;
            }
        }
    }
}

bool canBlockCheck(Square *kingSquare, Coord attackers[])
{
    //if there are two attackers, check cannot be blocked
    if (!coordEqual(attackers[1], (Coord){-1,-1}))
    {
        return false;
    }
    Square *attacker = board[attackers[0].row][attackers[0].col];

    //Only Rook, Bishop, and Queen attacks can be blocked
    if (attacker->piece.type == Knight || attacker->piece.type == Pawn)
    {
        return false;
    }

    Coord pathSquares[7];
    int count = getPathBetween(kingSquare, attacker, pathSquares);

    for (int i = 0; i < count; i++)
    {
        Coord target = pathSquares[i];
        for (int row = 0; row < boardSize; row++)
        {
            for (int col = 0; col < boardSize; col++)
            {
                Square *curr = board[row][col];
                if (curr->piece.color == kingSquare->piece.color && curr->piece.type != King)
                {
                    Coord from = {row, col};
                    if (checkIfValid(from, target))
                    {
                        //simulate move
                        Piece temp = board[target.row][target.col]->piece;
                        board[target.row][target.col]->piece = curr->piece;
                        board[from.row][from.col]->piece = (Piece){Empty, None};

                        bool stillInCheck = isCheck(kingSquare);

                        //undo
                        board[from.row][from.col]->piece = curr->piece;
                        board[target.row][target.col]->piece = temp;

                        if(!stillInCheck) return true;
                    }
                }
            }
        }
    }
    return false;
}

bool canKingMove(Square *kingSpace)
{
    //array of 8 bools for the 8 possible king moves that will hold whether each move can get it out of check or not, similar to validKingMove but has to check every possible move
    bool kingMoves[8];
    if (kingSpace->up != NULL)
    {
        Piece temp = (*kingSpace->up)->piece;
        (*kingSpace->up)->piece = kingSpace->piece;
        kingSpace->piece = (Piece){Empty, None};
        kingMoves[0] = isCheck(*kingSpace->up);
        kingSpace->piece = (*kingSpace->up)->piece;
        (*kingSpace->up)->piece = temp;
    }
    else
    {
        //if up is null, then king is at the top of the board and cannot move up out of check
        kingMoves[0] = true;
    }
    if (kingSpace->down != NULL)
    {
        Piece temp = (*kingSpace->down)->piece;
        (*kingSpace->down)->piece = kingSpace->piece;
        kingSpace->piece = (Piece){Empty, None};
        kingMoves[1] = isCheck(*kingSpace->down);
        kingSpace->piece = (*kingSpace->down)->piece;
        (*kingSpace->down)->piece = temp;
    }
    else 
    {
        kingMoves[1] = true;
    }
    if (kingSpace->left != NULL)
    {
        Piece temp = (*kingSpace->left)->piece;
        (*kingSpace->left)->piece = kingSpace->piece;
        kingSpace->piece = (Piece){Empty, None};
        kingMoves[2] = isCheck(*kingSpace->left);
        kingSpace->piece = (*kingSpace->left)->piece;
        (*kingSpace->left)->piece = temp;
    }
    else 
    {
        kingMoves[2] = true;
    }
    if (kingSpace->right != NULL)
    {
        Piece temp = (*kingSpace->right)->piece;
        (*kingSpace->right)->piece = kingSpace->piece;
        kingSpace->piece = (Piece){Empty, None};
        kingMoves[3] = isCheck(*kingSpace->right);
        kingSpace->piece = (*kingSpace->right)->piece;
        (*kingSpace->right)->piece = temp;
    }
    else 
    {
        kingMoves[3] = true;
    }
    if (kingSpace->up != NULL && (*kingSpace->up)->left != NULL)
    {
        Piece temp = (*(*kingSpace->up)->left)->piece;
        (*(*kingSpace->up)->left)->piece = kingSpace->piece;
        kingSpace->piece = (Piece){Empty, None};
        kingMoves[4] = isCheck(*(*kingSpace->up)->left);
        kingSpace->piece = (*(*kingSpace->up)->left)->piece;
        (*(*kingSpace->up)->left)->piece = temp;
    }
    else 
    {
        kingMoves[4] = true;
    }
    if (kingSpace->up != NULL && (*kingSpace->up)->right != NULL)
    {
        Piece temp = (*(*kingSpace->up)->right)->piece;
        (*(*kingSpace->up)->right)->piece = kingSpace->piece;
        kingSpace->piece = (Piece){Empty, None};
        kingMoves[5] = isCheck(*(*kingSpace->up)->right);
        kingSpace->piece = (*(*kingSpace->up)->right)->piece;
        (*(*kingSpace->up)->right)->piece = temp;
    }
    else 
    {
        kingMoves[5] = true;
    }
    if (kingSpace->down != NULL && (*kingSpace->down)->left != NULL)
    {
        Piece temp = (*(*kingSpace->down)->left)->piece;
        (*(*kingSpace->down)->left)->piece = kingSpace->piece;
        kingSpace->piece = (Piece){Empty, None};
        kingMoves[6] = isCheck(*(*kingSpace->down)->left);
        kingSpace->piece = (*(*kingSpace->down)->left)->piece;
        (*(*kingSpace->down)->left)->piece = temp;
    }
    else 
    {
        kingMoves[6] = true;
    }
    if (kingSpace->down != NULL && (*kingSpace->down)->right != NULL)
    {
        Piece temp = (*(*kingSpace->down)->right)->piece;
        (*(*kingSpace->down)->right)->piece = kingSpace->piece;
        kingSpace->piece = (Piece){Empty, None};
        kingMoves[7] = isCheck(*(*kingSpace->down)->right);
        kingSpace->piece = (*(*kingSpace->down)->right)->piece;
        (*(*kingSpace->down)->right)->piece = temp;
    }
    else 
    {
        kingMoves[7] = true;
    }
    for (int i = 0; i < 8; i++) //8 is the size of kingMoves
    {
        if (kingMoves[i] == false)
        {
            return true; //king can move
        }
    }
    return false;
    
}

bool isCheckmate(Square *kingSpace)
{
    //check that king is currently in check
    if (isCheck(kingSpace))
    {
        //check that king can't move out of check
        if (!canKingMove(kingSpace))
        {
            Coord attackers[2] = {{-1,-1},{-1,-1}};
            findAttacker(kingSpace, attackers);
            if (!canCaptureAttacker(kingSpace, attackers) && !canBlockCheck(kingSpace, attackers))
            {
                return true;
            }
        }
    }
    return false;
}

//searches for at least one valid move from a given piece
bool checkAllValid(Coord from)
{
    for (int row = 0; row < boardSize; row++)
    {
        for (int col = 0; col < boardSize; col++)
        {
            if (checkIfValid(from, board[row][col]->coord))
            {
                return true;
            }
        }
    }
    return false;
}

bool isStalemate(Square *kingSpace)
{
    //check the king is currently NOT in check
    if (!isCheck(kingSpace))
    {
        //check that the king cannot move
        if (!canKingMove(kingSpace))
        {
            //check that there is no other possible move
            for (int row = 0; row < boardSize; row++)
            {
                for (int col = 0; col < boardSize; col++)
                {
                    if (board[row][col]->piece.color == kingSpace->piece.color)
                    {
                        if (!checkAllValid(board[row][col]->coord))
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

//promotion if pawn gets to last row
void promotion(Square *pawnSpace)
{
    char promote;
    printf("Promote your pawn (Q/N/R/B): ");
    scanf(" %c", promote);
    switch (promote)
    {
        case 'Q':
            pawnSpace->piece.type = Queen;
            break;
        case 'N':
            pawnSpace->piece.type = Knight;
            break;
        case 'R':
            pawnSpace->piece.type = Rook;
            break;
        case 'B':
            pawnSpace->piece.type = Bishop;
            break;
        default:
            printf("Invalid type\n");
            promotion(pawnSpace);
    }
}

//castling logic
bool castling(Square *kingSpace, Square *kingTo)
{
    bool castleSuccess = false;
    if (kingSpace->piece.color == White)
    {
        if (kingTo == *(*kingSpace->right)->right)
        {
            if ((*kingSpace->right)->piece.type == Empty && kingTo->piece.type == Empty && board[7][7]->piece.canCastle == true)
            {
                (*kingSpace->right)->piece = kingSpace->piece;
                if (!isCheck(*kingSpace->right))
                {
                    (*kingSpace->right)->piece = (Piece){Empty, None, false};
                    kingTo->piece = kingSpace->piece;
                    if (!isCheck(kingTo))
                    {
                        kingSpace->piece = (Piece){Empty, None, false};
                        (*kingSpace->left)->piece = (Piece){Rook, White, false};
                        board[7][7]->piece = (Piece){Empty, None, false};
                        castleSuccess = true;              
                    }
                    kingTo->piece = (Piece){Empty, None, false};
                }
                (*kingSpace->right)->piece = (Piece){Empty, None, false};
            }
        }
        else if (kingTo == *(*kingSpace->left)->left)
        {
            if ((*kingSpace->left)->piece.type == Empty && kingTo->piece.type == Empty && board[7][0]->piece.canCastle == true)
            {
                (*kingSpace->left)->piece = kingSpace->piece;
                if (!isCheck(*kingSpace->left))
                {
                    (*kingSpace->left)->piece = (Piece){Empty, None, false};
                    kingTo->piece = kingSpace->piece;
                    if (!isCheck(kingTo))
                    {
                        kingSpace->piece = (Piece){Empty, None, false};
                        (*kingSpace->right)->piece = (Piece){Rook, White, false};
                        board[7][0]->piece = (Piece){Empty, None, false};
                        castleSuccess = true;              
                    }
                    kingTo->piece = (Piece){Empty, None, false};
                }
                (*kingSpace->left)->piece = (Piece){Empty, None, false};
            }
        }
    }
    else if (kingSpace->piece.color == Black)
    {
        if (kingTo == *(*kingSpace->right)->right)
        {
            if ((*kingSpace->right)->piece.type == Empty && kingTo->piece.type == Empty && board[0][7]->piece.canCastle == true)
            {
                (*kingSpace->right)->piece = kingSpace->piece;
                if (!isCheck(*kingSpace->right))
                {
                    (*kingSpace->right)->piece = (Piece){Empty, None, false};
                    kingTo->piece = kingSpace->piece;
                    if (!isCheck(kingTo))
                    {
                        kingSpace->piece = (Piece){Empty, None, false};
                        (*kingSpace->left)->piece = (Piece){Rook, Black, false};
                        board[0][7]->piece = (Piece){Empty, None, false};
                        castleSuccess = true;              
                    }
                    kingTo->piece = (Piece){Empty, None, false};
                }
                (*kingSpace->right)->piece = (Piece){Empty, None, false};
            }
        }
        else if (kingTo == *(*kingSpace->left)->left)
        {
            if ((*kingSpace->left)->piece.type == Empty && kingTo->piece.type == Empty && board[0][0]->piece.canCastle == true)
            {
                (*kingSpace->left)->piece = kingSpace->piece;
                if (!isCheck(*kingSpace->left))
                {
                    (*kingSpace->left)->piece = (Piece){Empty, None, false};
                    kingTo->piece = kingSpace->piece;
                    if (!isCheck(kingTo))
                    {
                        kingSpace->piece = (Piece){Empty, None, false};
                        (*kingSpace->right)->piece = (Piece){Rook, Black, false};
                        board[7][0]->piece = (Piece){Empty, None, false};
                        castleSuccess = true;              
                    }
                    kingTo->piece = (Piece){Empty, None, false};
                }
                (*kingSpace->left)->piece = (Piece){Empty, None, false};
            }
        }
    }
    return castleSuccess;
}

bool nextMove(Coord from, Coord to, Color color)
{
    
    if (color != board[from.row][from.col]->piece.color)
    {
        printf("Not your piece!\n");
        return false;
    }
    else if (board[from.row][from.col]->piece.color == None)
    {
        printf("Empty Space\n");
        return false;
    }

    if (!checkIfValid(from, to))
    {
        printf("Invalid move\n");
        return false;
    }
    else if (board[from.row][from.col]->piece.type == King && board[from.row][from.col]->piece.canCastle)//castle check
    {
        bool valid = castling(board[from.row][from.col], board[to.row][to.col]);
        return valid;
    }
    else if (board[from.row][from.col]->piece.type == Pawn && ((color == White && to.row == 0) || (color == Black && to.row == 7)))//promotion check
    {
        promotion(board[from.row][from.col]);
    }
    
    //board Coord to gets piece and from becomes empty
    placePiece(to, board[from.row][from.col]->piece.type, board[from.row][from.col]->piece.color, false);

    placePiece(from, Empty, None, false);

    return true;
}

Square *findKing(PieceType color)
{
    for (int row = 0; row < boardSize; row++)
    {
        for (int col = 0; row < boardSize; col++)
        {
            if (board[row][col]->piece.type == King && board[row][col]->piece.color == color)
            {
                return board[row][col];
            }
        }
    }
}

//universal value to edit in function but also check in main
bool gameOver = false;

void moveInput()
{
    char from[3];
    char to[3];

    bool valid = false;

    while (!valid)
    {
        printf("White to move\n");
        printf("\nEnter piece location (e.g. a2): ");
        scanf("%2s", from);

        printf("\nEnter piece location to move: ");
        scanf("%2s", to);

        valid = nextMove(posToCoord(from), posToCoord(to), White);

    }
    valid = false;
    printBoard();
    if (isCheckmate(findKing(Black)))
    {
        printf("Game Over! White Wins!");
        gameOver = true;
        return;
    }
    if (isStalemate(findKing(Black)))
    {
        printf("Game Over! Stalemate!");
        gameOver = true;
        return;
    }

    while (!valid)
    {
        printf("Black to move\n");
        printf("\nEnter piece location (e.g. a2): ");
        scanf("%2s", from);

        printf("\nEnter piece location to move: ");
        scanf("%2s", to);

        valid = nextMove(posToCoord(from), posToCoord(to), Black);
    }
    printBoard();
    if (isCheckmate(findKing(White)))
    {
        printf("Game Over! Black Wins!");
        gameOver = true;
        return;
    }
    if (isStalemate(findKing(White)))
    {
        printf("Game Over! Stalemate!");
        gameOver = true;
        return;
    }
}

Piece piecefromFile(char piece, char color, char canCastle)
{
    Piece newPiece = {Empty, None, false};
    switch (piece)
    {
        case 'P':
            newPiece.type = Pawn;
            break;
        case 'R':
            newPiece.type = Rook;
            break;
        case 'N':
            newPiece.type = Knight;
            break;
        case 'B':
            newPiece.type = Bishop;
            break;
        case 'Q':
            newPiece.type = Queen;
            break;
        case 'K':
            newPiece.type = King;
            break;
        default:
    }
    switch (color)
    {
        case 'W':
            newPiece.color = White;
            break;
        case 'B':
            newPiece.color = Black;
    }
    switch (canCastle)
    {
        case '0':
            newPiece.canCastle = false;
            break;
        case '1':
            newPiece.canCastle = true;
    }
    return newPiece;
}

//load game from text file
bool loadGame()
{
    FILE *fptr;

    fptr = fopen("loadGame.txt", "r");

    if(fptr == NULL) 
    {
        printf("No game saved\n");
        return false;
    }

    char pieceData[6];

    if (fptr!=NULL) {
        while (fgets(pieceData, 6, fptr))
        {
            char pos[3];
            strncpy(pos, pieceData, 2);
            Coord newCoord = posToCoord(pos);

            char piece = pieceData[2];
            char color = pieceData[3];
            char canCastle = pieceData[4];
            Piece newPiece = piecefromFile(piece, color, canCastle);

            board[newCoord.row][newCoord.col]->piece = newPiece;


        }
        fclose(fptr);
    }
    return true;
}

void coordtoPos(char *row, char *col, int boardRow, int boardCol)
{
    switch (boardRow)
    {
        case 7: 
            row[0] = '1';
            break;
        case 6: 
            row[0] = '2';
            break;
        case 5: 
            row[0] = '3';
            break;
        case 4: 
            row[0] = '4';
            break;
        case 3: 
            row[0] = '5';
            break;
        case 2: 
            row[0] = '6';
            break;
        case 1: 
            row[0] = '7';
            break;
        case 0: 
            row[0] = '8';
    }
    switch (boardCol)
    {
        case 0: 
            col[0] = 'a';
            break;
        case 1: 
            col[0] = 'b';
            break;
        case 2: 
            col[0] = 'c';
            break;
        case 3: 
            col[0] = 'd';
            break;
        case 4: 
            col[0] = 'e';
            break;
        case 5: 
            col[0] = 'f';
            break;
        case 6: 
            col[0] = 'g';
            break;
        case 7: 
            col[0] = 'h';
    }
}

//saves board position to text file
void saveGame()
{
    FILE *fptr;

    fptr = fopen("loadGame.txt", "w");

    //161 - 32 total pieces, 5 characters stored in text for each piece, 32*5 is 160 + 1 for null terminator
    char gameText[161] = "";

    for (int row = 0; row < boardSize; row++)
    {
        for (int col = 0; col < boardSize; col++)
        {
            if (board[row][col]->piece.type != Empty)
            {
                char letterCol;
                char numRow;
                coordtoPos(&numRow, &letterCol, row, col);
                appendChar(gameText, letterCol);
                appendChar(gameText, numRow);
                pieceText(&board[row][col]->piece, gameText);
                switch (board[row][col]->piece.canCastle)
                {
                    case true:
                        appendChar(gameText, '1');
                        break;
                    case false:
                        appendChar(gameText, '0');
                        break;
                }
            }
        }
    }

    fprintf(fptr, gameText);

    fclose(fptr);
}

/*
* Function - freeBoard
* Expected Execution Time - O(n^2)
* Overview - Frees dynamically allocated memory for all squares on the chessboard
* Preconditions - Board squares must have been allocated using initializeBoard()
*/
void freeBoard()
{
    for (int row = 0; row < boardSize; row++)
    {
        for (int col = 0; col < boardSize; col++)
        {
            free(board[row][col]);
        }
    }
}



int main() {
    initializeBoard();
   
    char gameState;
    bool gameBegin;
    while(!gameBegin)
    {
        printf("New game or Load game? (N/L): ");
        scanf(" %c", &gameState);
        if (gameState == 'N')
        {
            generateNewBoard();
            gameBegin = true;
        }
        else if (gameState == 'L')
        {
            if (loadGame())
            {
                loadGame();
                gameBegin = true;
            }
        }
        else
        {
            printf("Invalid Input\n");
        }
    }

    printBoard();
    
    char yorn;

    bool gameContinue = true;
    
    while (gameContinue)
    {
        printf("Next move? (Y/N): ");
        scanf(" %c", &yorn);
        if (yorn == 'N')
        {
            printf("Save game? (Y/N): ");
            scanf(" %c", &yorn);
            if (yorn == 'Y')
            {
                saveGame();
                gameContinue = false;
                printf("Thanks for playing!\n");
            }
            else if (yorn == 'N')
            {
                printf("Thanks for playing!\n");
                gameContinue = false;
            }
            else
            {
                printf("Invalid input\n");
            }
        }
        else if (yorn == 'Y')
        {
            moveInput();
        }   
        else 
        {
            printf("Invalid input\n");
        }

        if (gameOver)
        {
            gameContinue = false;
        }
        
    }
    
    freeBoard();

    return 0;
}