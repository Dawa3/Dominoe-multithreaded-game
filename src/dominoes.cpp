/*
 * Multi-threaded Dominoes Game
 * Author: Dawa Sherpa
 * Course: CSCI-300
 * Instructor: Dr. Adriano Cavalcanti
 * 
 * This implementation includes:
 * - Multi-threading for game simulation
 * - Mutex for critical section protection
 * - All required classes: CRandom, CTable, CDominoes, CPlayer
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <thread>
#include <mutex>
#include <chrono>
#include <string>

using namespace std;

// Global mutex for critical sections
mutex gameMutex;

// Class CRandom - Handles randomization and sorting
class CRandom {
private:
    random_device rd;
    mt19937 gen;

public:
    CRandom() : gen(rd()) {}

    template<typename T>
    void shuffle(vector<T>& vec) {
        std::shuffle(vec.begin(), vec.end(), gen);
    }

    int randomInt(int min, int max) {
        uniform_int_distribution<> dis(min, max);
        return dis(gen);
    }
};

// Domino piece structure
struct DominoPiece {
    int left;
    int right;
    string id;

    DominoPiece(int l, int r) : left(l), right(r) {
        id = to_string(l) + "-" + to_string(r);
    }

    void flip() {
        swap(left, right);
    }
};

// Class CDominoes - Contains the data structure with pieces
class CDominoes {
private:
    vector<DominoPiece> pieces;

public:
    CDominoes() {
        createDominoes();
    }

    void createDominoes() {
        // Create standard domino set (0-0 to 6-6)
        for (int i = 0; i <= 6; i++) {
            for (int j = i; j <= 6; j++) {
                pieces.emplace_back(i, j);
            }
        }
    }

    vector<DominoPiece> getPieces() const {
        return pieces;
    }
};

// Forward declaration
class CDominoes;

// Class CPlayer - Manages player actions
class CPlayer {
private:
    string name;
    vector<DominoPiece> hand;
    CDominoes* dominoPointer;
    bool hasPassed;

public:
    CPlayer(string playerName, CDominoes* domino) 
        : name(playerName), dominoPointer(domino), hasPassed(false) {}

    void drawPieces(const vector<DominoPiece>& pieces) {
        hand.insert(hand.end(), pieces.begin(), pieces.end());
    }

    DominoPiece* findMatchingPiece(int rightEnd) {
        for (auto& piece : hand) {
            if (piece.left == rightEnd || piece.right == rightEnd) {
                return &piece;
            }
        }
        return nullptr;
    }

    bool removePiece(const string& pieceId) {
        auto it = find_if(hand.begin(), hand.end(), 
            [&pieceId](const DominoPiece& p) { return p.id == pieceId; });
        
        if (it != hand.end()) {
            hand.erase(it);
            return true;
        }
        return false;
    }

    int getHandSize() const {
        return hand.size();
    }

    string getName() const {
        return name;
    }

    void setHasPassed(bool passed) {
        hasPassed = passed;
    }

    bool getHasPassed() const {
        return hasPassed;
    }

    void displayHand() const {
        cout << name << "'s hand (" << hand.size() << " pieces): ";
        for (const auto& piece : hand) {
            cout << piece.id << " ";
        }
        cout << endl;
    }
};

// Class CTable - Manages the game board (inherits from CRandom)
class CTable : public CRandom {
private:
    vector<DominoPiece> train;
    vector<DominoPiece> boneyard;
    int leftEnd;
    int rightEnd;

public:
    CTable() : leftEnd(-1), rightEnd(-1) {}

    void initialize(const vector<DominoPiece>& allPieces) {
        boneyard = allPieces;
        shuffle(boneyard);
    }

    DominoPiece drawFromBoneyard() {
        if (boneyard.empty()) {
            throw runtime_error("Boneyard is empty!");
        }
        DominoPiece piece = boneyard.back();
        boneyard.pop_back();
        return piece;
    }

    bool canDrawFromBoneyard() const {
        return !boneyard.empty();
    }

    void placeFirstPiece(DominoPiece piece) {
        train.push_back(piece);
        leftEnd = piece.left;
        rightEnd = piece.right;
    }

    void placePiece(DominoPiece piece) {
        // Check if piece needs to be flipped
        if (piece.left != rightEnd) {
            piece.flip();
        }
        train.push_back(piece);
        rightEnd = piece.right;
    }

    int getRightEnd() const {
        return rightEnd;
    }

    int getTrainSize() const {
        return train.size();
    }

    int getBoneyardSize() const {
        return boneyard.size();
    }

    void displayTrain() const {
        cout << "Train (" << train.size() << " pieces): ";
        for (const auto& piece : train) {
            cout << "[" << piece.left << "|" << piece.right << "] ";
        }
        cout << endl;
        if (!train.empty()) {
            cout << "Right end: " << rightEnd << endl;
        }
    }
};

// Game class to manage the entire game
class DominoesGame {
private:
    CRandom random;
    CDominoes dominoes;
    CTable* table;
    vector<CPlayer*> players;
    int currentPlayerIndex;
    CPlayer* winner;

public:
    DominoesGame() : table(nullptr), currentPlayerIndex(0), winner(nullptr) {}

    ~DominoesGame() {
        delete table;
        for (auto player : players) {
            delete player;
        }
    }

    void initializeGame() {
        // Create table
        table = new CTable();
        table->initialize(dominoes.getPieces());

        // Create players
        players.push_back(new CPlayer("Player 1", &dominoes));
        players.push_back(new CPlayer("Player 2", &dominoes));

        // Deal 7 pieces to each player
        for (int i = 0; i < 7; i++) {
            players[0]->drawPieces({table->drawFromBoneyard()});
            players[1]->drawPieces({table->drawFromBoneyard()});
        }

        // Randomly determine who goes first
        currentPlayerIndex = random.randomInt(0, 1);
        
        cout << "\n=== GAME INITIALIZED ===" << endl;
        cout << "Boneyard has " << table->getBoneyardSize() << " pieces remaining" << endl;
        cout << players[currentPlayerIndex]->getName() << " goes first!" << endl;
    }

    // Thread function for player turn
    void playTurn() {
        // CRITICAL SECTION - Protected by mutex
        lock_guard<mutex> lock(gameMutex);

        CPlayer* currentPlayer = players[currentPlayerIndex];
        cout << "\n--- " << currentPlayer->getName() << "'s Turn ---" << endl;

        // First piece placement
        if (table->getTrainSize() == 0) {
            DominoPiece* firstPiece = currentPlayer->findMatchingPiece(-1);
            if (firstPiece) {
                table->placeFirstPiece(*firstPiece);
                cout << currentPlayer->getName() << " placed first piece: " 
                     << firstPiece->id << endl;
                currentPlayer->removePiece(firstPiece->id);
            }
            return;
        }

        int rightEnd = table->getRightEnd();
        DominoPiece* matchingPiece = currentPlayer->findMatchingPiece(rightEnd);

        if (matchingPiece) {
            // Can play a piece
            bool needsFlip = (matchingPiece->left != rightEnd);
            cout << currentPlayer->getName() << " plays: " << matchingPiece->id;
            if (needsFlip) cout << " (flipped)";
            cout << endl;

            table->placePiece(*matchingPiece);
            currentPlayer->removePiece(matchingPiece->id);
            currentPlayer->setHasPassed(false);
        } else {
            // Try to draw
            if (table->canDrawFromBoneyard()) {
                DominoPiece drawnPiece = table->drawFromBoneyard();
                cout << currentPlayer->getName() << " draws: " << drawnPiece.id << endl;
                
                // Check if drawn piece can be played
                if (drawnPiece.left == rightEnd || drawnPiece.right == rightEnd) {
                    cout << currentPlayer->getName() << " plays drawn piece: " 
                         << drawnPiece.id << endl;
                    table->placePiece(drawnPiece);
                    currentPlayer->setHasPassed(false);
                } else {
                    currentPlayer->drawPieces({drawnPiece});
                    currentPlayer->setHasPassed(true);
                }
            } else {
                // Must pass
                cout << currentPlayer->getName() << " passes (cannot play or draw)" << endl;
                currentPlayer->setHasPassed(true);
            }
        }

        // Display current state
        table->displayTrain();
        currentPlayer->displayHand();
        cout << "Boneyard: " << table->getBoneyardSize() << " pieces" << endl;
    }

    CPlayer* checkWinner() {
        // Check if any player has no pieces
        for (auto player : players) {
            if (player->getHandSize() == 0) {
                return player;
            }
        }

        // Check if both players passed
        bool allPassed = true;
        for (auto player : players) {
            if (!player->getHasPassed()) {
                allPassed = false;
                break;
            }
        }

        if (allPassed) {
            // Player with fewer pieces wins
            return (players[0]->getHandSize() < players[1]->getHandSize()) 
                   ? players[0] : players[1];
        }

        return nullptr;
    }

    void runGame() {
        initializeGame();

        // Multi-threaded game loop
        while (true) {
            // Create thread for current player's turn
            thread playerThread(&DominoesGame::playTurn, this);
            playerThread.join();

            // Simulate thinking time
            this_thread::sleep_for(chrono::milliseconds(500));

            // Check for winner
            winner = checkWinner();
            if (winner != nullptr) {
                break;
            }

            // Next player
            currentPlayerIndex = (currentPlayerIndex + 1) % 2;
        }

        // Display winner
        cout << "\n==================================" << endl;
        cout << "🏆 " << winner->getName() << " WINS! 🏆" << endl;
        cout << "Final hand size: " << winner->getHandSize() << " pieces" << endl;
        cout << "==================================" << endl;
    }
};

// Main function
int main() {
    cout << "================================================" << endl;
    cout << "    MULTI-THREADED DOMINOES GAME" << endl;
    cout << "    CSCI-300 Group Project" << endl;
    cout << "================================================" << endl;

    DominoesGame game;
    game.runGame();

    return 0;
}