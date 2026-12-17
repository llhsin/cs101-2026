#include <iostream>
#include <limits>
 
class TicTacToe {
public:
    TicTacToe() : current_player_(1), moves_count_(0) {
        for (int i = 0; i < kBoardSize; ++i) {
            board_[i] = static_cast<char>('1' + i);
        }
    }
 
    void run() {
        while (true) {
            displayBoard();
 
            int choice = getPlayerMove();
            makeMove(choice);
 
            if (checkWin()) {
                displayBoard();
                std::cout << "==>Player " << current_player_ << " win\n";
                break;
            }
 
            if (isDraw()) {
                displayBoard();
                std::cout << "==>Game draw\n";
                break;
            }
 
            switchPlayer();
        }
    }
 
private:
    static constexpr int kBoardSize = 9;
    static constexpr int kWinLines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };
 
    char board_[kBoardSize];
    int current_player_;
    int moves_count_;
 
    char getCurrentMark() const {
        return (current_player_ == 1) ? 'X' : 'O';
    }
 
    void displayBoard() const {
        std::cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "Player 1 (X) - Player 2 (O)\n\n";
 
        for (int row = 0; row < 3; ++row) {
            int base = row * 3;
            std::cout << "   █   █   \n";
            std::cout << " " << board_[base] << " █ "
<< board_[base + 1] << " █ "
<< board_[base + 2] << " \n";
            std::cout << "   █   █   \n";
            if (row < 2) {
                std::cout << "███████████\n";
            }
        }
        std::cout << "\n";
    }
 
    int getPlayerMove() const {
        int choice = 0;
        while (true) {
            std::cout << "Player " << current_player_
<< ", 請輸入 '1~9' 的數字: ";
 
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "請重新輸入下一步\n";
                continue;
            }
 
            if (isValidMove(choice)) {
                return choice;
            }
 
            std::cout << "請重新輸入下一步\n";
        }
    }
 
    bool isValidMove(int choice) const {
        if (choice < 1 || choice > kBoardSize) {
            return false;
        }
        char cell = board_[choice - 1];
        return (cell != 'X' && cell != 'O');
    }
 
    void makeMove(int choice) {
        board_[choice - 1] = getCurrentMark();
        ++moves_count_;
    }
 
    bool checkWin() const {
        char mark = getCurrentMark();
        for (const auto& line : kWinLines) {
            if (board_[line[0]] == mark &&
                board_[line[1]] == mark &&
                board_[line[2]] == mark) {
                return true;
            }
        }
        return false;
    }
 
    bool isDraw() const {
        return moves_count_ == kBoardSize;
    }
 
    void switchPlayer() {
        current_player_ = (current_player_ == 1) ? 2 : 1;
    }
};
 
int main() {
    TicTacToe game;
    game.run();
    return 0;
}
