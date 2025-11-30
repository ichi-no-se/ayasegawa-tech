#include <iostream>

class ReversiBoard {
   public:
    enum class GameState { BLACK_TURN, WHITE_TURN, GAME_OVER };
    ReversiBoard() {
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                board[toIndex(i, j)] = CellState::EMPTY;
            }
        }
        board[toIndex(3, 3)] = CellState::WHITE;
        board[toIndex(3, 4)] = CellState::BLACK;
        board[toIndex(4, 3)] = CellState::BLACK;
        board[toIndex(4, 4)] = CellState::WHITE;
    }
    void print() const {
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                char c;
                switch (board[toIndex(i, j)]) {
                    case CellState::EMPTY:
                        c = '.';
                        break;
                    case CellState::BLACK:
                        c = 'B';
                        break;
                    case CellState::WHITE:
                        c = 'W';
                        break;
                }
                std::cout << c << " ";
            }
            std::cout << std::endl;
        }
    }

    bool isValidMove(const int row, const int col) const {
        if (board[toIndex(row, col)] != CellState::EMPTY) {
            return false;
        }
        for (int i = 0; i < 8; ++i) {
            int dRow = directions[i][0];
            int dCol = directions[i][1];
            int r = row + dRow;
            int c = col + dCol;
            bool foundOpponent = false;
            while (r >= 0 && r < 8 && c >= 0 && c < 8) {
                if (board[toIndex(r, c)] == CellState::EMPTY) {
                    break;
                }
                if (board[toIndex(r, c)] != board[toIndex(row, col)]) {
                    foundOpponent = true;
                } else {
                    if (foundOpponent) {
                        return true;
                    } else {
                        break;
                    }
                }
                r += dRow;
                c += dCol;
            }
        }
        return false;
    }

    bool hasValidMoves() const {
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                if (isValidMove(i, j)) {
                    return true;
                }
            }
        }
        return false;
    }

    bool move(const int row, const int col) {
        if (!isValidMove(row, col)) {
            return false;
        }

        CellState playerColor =
            getOpponentTurn(gameState) == GameState::BLACK_TURN
                ? CellState::BLACK
                : CellState::WHITE;

        board[toIndex(row, col)] = playerColor;
        for (int i = 0; i < 8; ++i) {
            int dRow = directions[i][0];
            int dCol = directions[i][1];
            int r = row + dRow;
            int c = col + dCol;
            while (r >= 0 && r < 8 && c >= 0 && c < 8) {
                if (board[toIndex(r, c)] == CellState::EMPTY) {
                    break;
                }
                if (board[toIndex(r, c)] == playerColor) {
                    int flipR = row + dRow;
                    int flipC = col + dCol;
                    while (flipR != r) {
                        board[toIndex(flipR, flipC)] = playerColor;
                        flipR += dRow;
                        flipC += dCol;
                    }
                    break;
                }
                r += dRow;
                c += dCol;
            }
        }
        gameState = (gameState == GameState::BLACK_TURN)
                        ? GameState::WHITE_TURN
                        : GameState::BLACK_TURN;
        if (!hasValidMoves()) {
            gameState = (gameState == GameState::BLACK_TURN)
                            ? GameState::WHITE_TURN
                            : GameState::BLACK_TURN;
            if (!hasValidMoves()) {
                gameState = GameState::GAME_OVER;
            }
        }
        return true;
    }

    void countPieces(int& blackCount, int& whiteCount) const {
        blackCount = 0;
        whiteCount = 0;
        for (int i = 0; i < 64; ++i) {
            if (board[i] == CellState::BLACK) {
                ++blackCount;
            } else if (board[i] == CellState::WHITE) {
                ++whiteCount;
            }
        }
    }

    inline int toIndex(const int row, const int col) const {
        return (row << 3) + col;
    }

    inline void fromIndex(const int index, int& row, int& col) const {
        row = index >> 3;
        col = index & 7;
    }

    inline GameState getGameState() const { return gameState; }

   private:
    inline GameState getOpponentTurn(const GameState& state) const {
        return (state == GameState::BLACK_TURN) ? GameState::WHITE_TURN
                                                : GameState::BLACK_TURN;
    }

    enum class CellState { EMPTY, BLACK, WHITE };
    enum class Color { BLACK, WHITE };
    enum class GameResult { BLACK_WIN, WHITE_WIN, DRAW };
    CellState board[64];
    GameState gameState;
    const int directions[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1},
                                  {0, 1},   {1, -1}, {1, 0},  {1, 1}};
};
