 #include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

#define BOARD_SIZE 3
#define X 'X'
#define O 'O'
#define EMPTY ' '

// Console colors
#define COLOR_RESET   7
#define COLOR_GREEN   10
#define COLOR_RED     12
#define COLOR_BLUE    9
#define COLOR_YELLOW  14
#define COLOR_CYAN    11

typedef struct
{
    int player;
    int computer;
    int draw;
} Score;

int difficulty;
Score score = {.player = 0, .computer = 0, .draw = 0};

void set_color(int color);
void clear_screen();
void input_difficulty();
void print_board(char board[BOARD_SIZE][BOARD_SIZE]);
char check_win(char board[BOARD_SIZE][BOARD_SIZE]);
int is_board_full(char board[BOARD_SIZE][BOARD_SIZE]);
void player_move(char board[BOARD_SIZE][BOARD_SIZE]);
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]);
void computer_move_easy(char board[BOARD_SIZE][BOARD_SIZE]);
void computer_move_hard(char board[BOARD_SIZE][BOARD_SIZE]);
int minimax(char board[BOARD_SIZE][BOARD_SIZE], int depth, int is_maximizing);
void print_score();

int main()
{
    srand(time(NULL));

    input_difficulty();

    char play_again = 1;

    while (play_again)
    {
        char board[BOARD_SIZE][BOARD_SIZE] = {
            {EMPTY, EMPTY, EMPTY},
            {EMPTY, EMPTY, EMPTY},
            {EMPTY, EMPTY, EMPTY}
        };

        char winner = EMPTY;
        int turn = 0;

        clear_screen();
        print_score();
        print_board(board);

        while (1)
        {
            if (turn == 0)
            {
                player_move(board);
            }
            else
            {
                computer_move(board);
            }

            clear_screen();
            print_score();
            print_board(board);

            winner = check_win(board);
            if (winner != EMPTY || is_board_full(board))
                break;

            turn = 1 - turn;
        }

        if (winner == X)
        {
            score.player++;
            set_color(COLOR_GREEN);
            printf("\nYou win!\n");
            set_color(COLOR_RESET);
        }
        else if (winner == O)
        {
            score.computer++;
            set_color(COLOR_RED);
            printf("\nComputer wins!\n");
            set_color(COLOR_RESET);
        }
        else
        {
            score.draw++;
            set_color(COLOR_YELLOW);
            printf("\nIt's a draw!\n");
            set_color(COLOR_RESET);
        }

        int choice;
        printf("Play again? (1 for yes, 0 for no): ");
        scanf("%d", &choice);
        while (getchar() != '\n');

        play_again = (choice == 1);
    }

    set_color(COLOR_BLUE);
    printf("\nThanks for playing! Final Score - Player X: %d, Computer: %d, Draws: %d\n",
           score.player, score.computer, score.draw);
    set_color(COLOR_RESET);

    return 0;
}

void set_color(int color)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void clear_screen()
{
    system("cls");
}

void input_difficulty()
{
    clear_screen();
    set_color(COLOR_BLUE);
    printf("Select difficulty level:\n");
    set_color(COLOR_RESET);
    printf("1 - Human (Standard)\n");
    printf("2 - God (Impossible to win)\n");
    printf("Choice: ");

    while (scanf("%d", &difficulty) != 1 || (difficulty != 1 && difficulty != 2))
    {
        while (getchar() != '\n');
        set_color(COLOR_RED);
        printf("Invalid choice! Enter 1 or 2: ");
        set_color(COLOR_RESET);
    }
    while (getchar() != '\n');
}

void print_score()
{
    set_color(COLOR_CYAN);
    printf("Score - Player X: %d, Computer: %d, Draws: %d\n", score.player, score.computer, score.draw);
    set_color(COLOR_RESET);
}

void print_board(char board[BOARD_SIZE][BOARD_SIZE])
{
    printf("Tic Tac Toe\n\n");
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        printf(" ");
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            char symbol = board[row][col];

            if (symbol == X)
                set_color(COLOR_GREEN);
            else if (symbol == O)
                set_color(COLOR_RED);

            printf("%c", symbol);
            set_color(COLOR_RESET);

            if (col < BOARD_SIZE - 1)
                printf(" | ");
        }
        printf("\n");

        if (row < BOARD_SIZE - 1)
            printf("---+---+---\n");
    }
    printf("\n");
}


char check_win(char board[BOARD_SIZE][BOARD_SIZE])
{
   
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }

    
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return EMPTY;
}

int is_board_full(char board[BOARD_SIZE][BOARD_SIZE])
{
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            if (board[row][col] == EMPTY)
                return 0;
        }
    }
    return 1;
}

void player_move(char board[BOARD_SIZE][BOARD_SIZE])
{
    int row, col;

    while (1)
    {
        printf("Player X's turn.\n");
        printf("Enter row and column (1-3) for X: ");

        if (scanf("%d %d", &row, &col) != 2)
        {
            while (getchar() != '\n');
            set_color(COLOR_RED);
            printf("Invalid input! Enter two numbers.\n\n");
            set_color(COLOR_RESET);
            continue;
        }
        while (getchar() != '\n');

        row--;
        col--;

        if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE)
        {
            set_color(COLOR_RED);
            printf("Out of range! Use numbers between 1 and 3.\n\n");
            set_color(COLOR_RESET);
            continue;
        }

        if (board[row][col] != EMPTY)
        {
            set_color(COLOR_RED);
            printf("That cell is already taken!\n\n");
            set_color(COLOR_RESET);
            continue;
        }

        board[row][col] = X;
        break;
    }
}

void computer_move(char board[BOARD_SIZE][BOARD_SIZE])
{
    if (difficulty == 1)
        computer_move_easy(board);
    else
        computer_move_hard(board);
}


void computer_move_easy(char board[BOARD_SIZE][BOARD_SIZE])
{
    int row, col;

    do
    {
        row = rand() % BOARD_SIZE;
        col = rand() % BOARD_SIZE;
    } while (board[row][col] != EMPTY);

    board[row][col] = O;
}

void computer_move_hard(char board[BOARD_SIZE][BOARD_SIZE])
{
    int best_score = -1000;
    int best_row = -1, best_col = -1;

    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            if (board[row][col] == EMPTY)
            {
                board[row][col] = O;
                int move_score = minimax(board, 0, 0);
                board[row][col] = EMPTY;

                if (move_score > best_score)
                {
                    best_score = move_score;
                    best_row = row;
                    best_col = col;
                }
            }
        }
    }

    board[best_row][best_col] = O;
}


int minimax(char board[BOARD_SIZE][BOARD_SIZE], int depth, int is_maximizing)
{
    char winner = check_win(board);

    if (winner == O)
        return 10 - depth;  
    if (winner == X)
        return depth - 10;  
    if (is_board_full(board))
        return 0;             

    if (is_maximizing)
    {
        int best_score = -1000;
        for (int row = 0; row < BOARD_SIZE; row++)
        {
            for (int col = 0; col < BOARD_SIZE; col++)
            {
                if (board[row][col] == EMPTY)
                {
                    board[row][col] = O;
                    int score_val = minimax(board, depth + 1, 0);
                    board[row][col] = EMPTY;
                    if (score_val > best_score)
                        best_score = score_val;
                }
            }
        }
        return best_score;
    }
    else
    {
        int best_score = 1000;
        for (int row = 0; row < BOARD_SIZE; row++)
        {
            for (int col = 0; col < BOARD_SIZE; col++)
            {
                if (board[row][col] == EMPTY)
                {
                    board[row][col] = X;
                    int score_val = minimax(board, depth + 1, 1);
                    board[row][col] = EMPTY;
                    if (score_val < best_score)
                        best_score = score_val;
                }
            }
        }
        return best_score;
    }
}