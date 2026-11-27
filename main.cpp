
#include <iostream>
#include <cstdint>
#include <string>

using namespace std;

using Bitboard = uint64_t;

// ============================================================
// HOPECHESS ENGINE
// Version 0.1 - Board Foundation
// ============================================================

// Piece indexes
enum Piece {
    WHITE_PAWN,
    WHITE_KNIGHT,
    WHITE_BISHOP,
    WHITE_ROOK,
    WHITE_QUEEN,
    WHITE_KING,

    BLACK_PAWN,
    BLACK_KNIGHT,
    BLACK_BISHOP,
    BLACK_ROOK,
    BLACK_QUEEN,
    BLACK_KING,

    NO_PIECE
};

// Board representation
struct Board {
    Bitboard pieces[12]{};
    Bitboard whitePieces = 0;
    Bitboard blackPieces = 0;
    Bitboard occupied = 0;

    bool whiteToMove = true;
};

// Square numbering:
// A1 = 0, B1 = 1, ..., H1 = 7
// A2 = 8, B2 = 9, ..., H8 = 63

Bitboard squareBit(int square) {
    return 1ULL << square;
}

// ============================================================
// INITIALIZE STARTING POSITION
// ============================================================

void initializeBoard(Board& board) {

    // White pawns
    board.pieces[WHITE_PAWN] = 0x000000000000FF00ULL;

    // White pieces
    board.pieces[WHITE_ROOK]   = 0x0000000000000081ULL;
    board.pieces[WHITE_KNIGHT] = 0x0000000000000042ULL;
    board.pieces[WHITE_BISHOP] = 0x0000000000000024ULL;
    board.pieces[WHITE_QUEEN]  = 0x0000000000000008ULL;
    board.pieces[WHITE_KING]   = 0x0000000000000010ULL;

    // Black pawns
    board.pieces[BLACK_PAWN] = 0x00FF000000000000ULL;

    // Black pieces
    board.pieces[BLACK_ROOK]   = 0x8100000000000000ULL;
    board.pieces[BLACK_KNIGHT] = 0x4200000000000000ULL;
    board.pieces[BLACK_BISHOP] = 0x2400000000000000ULL;
    board.pieces[BLACK_QUEEN]  = 0x0800000000000000ULL;
    board.pieces[BLACK_KING]   = 0x1000000000000000ULL;

    board.whiteToMove = true;

    // Calculate occupied squares
    board.whitePieces = 0;
    board.blackPieces = 0;
    board.occupied = 0;

    for (int i = WHITE_PAWN; i <= WHITE_KING; i++) {
        board.whitePieces |= board.pieces[i];
    }

    for (int i = BLACK_PAWN; i <= BLACK_KING; i++) {
        board.blackPieces |= board.pieces[i];
    }

    board.occupied = board.whitePieces | board.blackPieces;
}

// ============================================================
// PIECE SYMBOLS
// ============================================================

char pieceSymbol(int piece) {

    const char symbols[] = {
        'P', 'N', 'B', 'R', 'Q', 'K',
        'p', 'n', 'b', 'r', 'q', 'k'
    };

    if (piece == NO_PIECE)
        return '.';

    return symbols[piece];
}

// ============================================================
// FIND PIECE ON A SQUARE
// ============================================================

int pieceAt(const Board& board, int square) {

    Bitboard mask = squareBit(square);

    for (int piece = 0; piece < 12; piece++) {

        if (board.pieces[piece] & mask)
            return piece;
    }

    return NO_PIECE;
}

// ============================================================
// DISPLAY BOARD
// ============================================================

void printBoard(const Board& board) {

    cout << "\n";

    for (int rank = 7; rank >= 0; rank--) {

        cout << rank + 1 << "  ";

        for (int file = 0; file < 8; file++) {

            int square = rank * 8 + file;

            int piece = pieceAt(board, square);

            cout << pieceSymbol(piece) << " ";
        }

        cout << "\n";
    }

    cout << "\n   a b c d e f g h\n\n";

    cout << "Side to move: "
         << (board.whiteToMove ? "White" : "Black")
         << "\n";

    cout << "Occupied squares: "
         << __builtin_popcountll(board.occupied)
         << "\n";
}

// ============================================================
// MAIN
// ============================================================

int main() {

    Board board;

    initializeBoard(board);

    cout << "====================================\n";
    cout << "       HOPECHESS ENGINE v0.1\n";
    cout << "       BITBOARD FOUNDATION\n";
    cout << "====================================\n";

    printBoard(board);

    cout << "Engine foundation initialized.\n";

    return 0;
}
