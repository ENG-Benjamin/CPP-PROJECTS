void resetBoard(char board[3][3]) {
    char number = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = number++;
}