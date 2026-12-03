#include <cstring>
#include "parser.cpp"
#include "util.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

void runDay(char* const buffer, const int length) {
    int axisAlignedSquares = 0;
    int rotatedSquares = 0;

    Parser p(buffer);
    int offset;
    p.findNext("\n", offset);

    const aoc::map map(buffer, offset, length / (offset + 1), offset + 1);

    for (int y = 0; y < map.height; ++y) {
        for (int x = 0; x < map.width; ++x) {
            if (map(x, y) != '#')
                continue;

            const vec2i topLeft = {x, y};

            for (int square = 1; x + square < map.width && y + square < map.height; ++square) {
                if (map(x + square, y) == '#' && map(x, y + square) == '#' && map(x + square, y + square) == '#')
                    axisAlignedSquares++;
            }

            for (int square = 1; square < map.width; ++square) {
                const vec2i topRight = {x + square, y};
                const vec2i bottomRight = {x + square, y + square};
                const vec2i bottomLeft = {x, y + square};

                for (int rotation = 1; rotation < square; ++rotation) {
                    const vec2i shift = { rotation, 0 };
                    const vec2i rTopRight = topRight - shift + vec2i(0, rotation);
                    const vec2i rBottomRight = bottomRight - shift + vec2i(-rotation, 0);
                    const vec2i rBottomLeft = bottomLeft - shift + vec2i(0, -rotation);

                    if (!map.contains(rTopRight) || !map.contains(rBottomRight) || !map.contains(rBottomLeft))
                        continue;

                    if (map(rTopRight) == '#' && map(rBottomRight) == '#' && map(rBottomLeft) == '#')
                        rotatedSquares++;

                }
            }
        }
    }

    // 776 -> too low

    printf("%d\n", axisAlignedSquares);
    printf("%d\n", axisAlignedSquares + rotatedSquares);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
    runDay(buffer, length);
}
