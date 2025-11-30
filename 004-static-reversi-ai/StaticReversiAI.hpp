#include <vector>

#include "ReversiBoard.hpp"

class StaticReversiAI {
   public:
    int chooseMove(const ReversiBoard& board) const {
        int bestMove = -1;
        int bestPriority = -1;
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                int index = board.toIndex(i, j);
                if (board.isValidMove(i, j)) {
                    if (priorities[index] > bestPriority) {
                        bestPriority = priorities[index];
                        bestMove = index;
                    }
                }
            }
        }
        return bestMove;
    }

    void setPriorities(const std::vector<int>& pri) { priorities = pri; }

    void printPriorities() const {
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                std::cout << priorities[i * 8 + j] << "\t";
            }
            std::cout << std::endl;
        }
    }

   private:
    std::vector<int> priorities;
};

void game(StaticReversiAI& blackAI, StaticReversiAI& whiteAI, int& blackResult,
          int& whiteResult) {
    ReversiBoard board;
    while (board.getGameState() != ReversiBoard::GameState::GAME_OVER) {
        int moveIndex;
        if (board.getGameState() == ReversiBoard::GameState::BLACK_TURN) {
            moveIndex = blackAI.chooseMove(board);
        } else if (board.getGameState() ==
                   ReversiBoard::GameState::WHITE_TURN) {
            moveIndex = whiteAI.chooseMove(board);
        }
        int row, col;
        board.fromIndex(moveIndex, row, col);
        board.move(row, col);
    }
    board.countPieces(blackResult, whiteResult);
}
