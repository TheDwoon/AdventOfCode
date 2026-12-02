#include <cstring>
#include <cassert>
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;


constexpr char red = 0;
constexpr char orange = 1;
constexpr char yellow = 2;
constexpr char green = 3;
constexpr char blue = 4;
constexpr char violet = 5;

static constexpr int transitionCost(const int currentPosition, const int nextPosition) {
    return currentPosition < nextPosition ? nextPosition - currentPosition : 6 + nextPosition - currentPosition;
}

static void massMove(int& robotMoves, int& robotPosition, int nextPosition, int moveCount) {
    if (moveCount > 0) {
        robotMoves += transitionCost(robotPosition, nextPosition) + (moveCount - 1) * 6;
        robotPosition = nextPosition;
    }
}

void runDay(const char* const buffer, const int length) {
    int robotMoves = 0;
    int occurrences[6] {};

    const char* program = buffer;
    for (unsigned int i = 0; program[i] != '\0' && program[i] != '\n'; i++) {
        char nextPosition;
        switch (program[i]) {
        case 'r': nextPosition = red; break;
        case 'o': nextPosition = orange; break;
        case 'y': nextPosition = yellow; break;
        case 'g': nextPosition = green; break;
        case 'b': nextPosition = blue; break;
        case 'v': nextPosition = violet; break;
        default: assert(false);
        }

        occurrences[nextPosition]++;
        robotMoves += transitionCost(robotMoves % 6, nextPosition);
    }

    int robotMaxPosition = red;
    int robotMaxMoves = occurrences[red] * 6;
    massMove(robotMaxMoves, robotMaxPosition, violet, occurrences[violet]);
    massMove(robotMaxMoves, robotMaxPosition, blue, occurrences[blue]);
    massMove(robotMaxMoves, robotMaxPosition, green, occurrences[green]);
    massMove(robotMaxMoves, robotMaxPosition, yellow, occurrences[yellow]);
    massMove(robotMaxMoves, robotMaxPosition, orange, occurrences[orange]);

    printf("%d\n", robotMoves);
    printf("%d\n", robotMaxMoves);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
	runDay(buffer, length);
}
