#include <cstring>
#include <array>
#include "parser.cpp"
#include "vec2.cpp"
#include "util.cpp"
#include "directions.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

// shape (up, right, down, left)

// 'F' (down, right)
constexpr std::array<bool, 4> SHAPE_F { false, true, true, false };
// '7' (down, left)
constexpr std::array<bool, 4> SHAPE_7 { false, false, true, true };
// 'L' (up, right)
constexpr std::array<bool, 4> SHAPE_L { true, true, false, false};
// 'J' (up, left)
constexpr std::array<bool, 4> SHAPE_J { true, false, false, true };
// '-' (left, right)
constexpr std::array<bool, 4> SHAPE_H { false, true, false, true };
// '|' (up, down)
constexpr std::array<bool, 4> SHAPE_V { true, false, true, false };

static bool hasShape(const std::array<bool, 4> &shape, const std::array<bool, 4> &reference) {
    return shape[0] == reference[0]
    && shape[1] == reference[1]
    && shape[2] == reference[2]
    && shape[3] == reference[3];
}

static char getCircuitPiece(const aoc::map<char> &map, const vec2i position) {
    const vec2i left = position + aoc::direction::LEFT;
    const vec2i right = position + aoc::direction::RIGHT;
    const vec2i up = position + aoc::direction::UP;
    const vec2i down = position + aoc::direction::DOWN;

    const std::array<bool, 4> connect {
        map.contains(up) && (map(up) == 'F' || map(up) == '7' || map(up) == '|'),
        map.contains(right) && (map(right) == '7' || map(right) == 'J' || map(right) == '-'),
        map.contains(down) && (map(down) == 'L' || map(down) == 'J' || map(down) == '|'),
        map.contains(left) && (map(left) == 'F' || map(left) == 'L' || map(left) == '-')
    };

    const std::array<bool, 4> trace {
        connect[0] || map.contains(up) && map(up) == '.', // hasTraceUp
        connect[1] || map.contains(right) && map(right) == '.', // hasTraceRight
        connect[2] || map.contains(down) && map(down) == '.', // hasTraceDown
        connect[3] || map.contains(left) && map(left) == '.', // hasTraceLeft
    };

    if (hasShape(connect, SHAPE_F) || hasShape(trace, SHAPE_F))
        return 'F';

    if (hasShape(connect, SHAPE_7) || hasShape(trace, SHAPE_7))
        return '7';

    if (hasShape(connect, SHAPE_L) || hasShape(trace, SHAPE_L))
        return 'L';

    if (hasShape(connect, SHAPE_J) || hasShape(trace, SHAPE_J))
        return 'J';

    if (hasShape(connect, SHAPE_H))
        return '-';

    if (hasShape(connect, SHAPE_V))
        return '|';

    return map(position);
}

static int printTime(const aoc::map<char> &map) {
    int sum = 0;
    for (int y = 0; y < map.height; ++y) {
        for (int x = 0; x < map.width; ++x) {
            int baseTime;
            switch (map(x, y)) {
            case '|': baseTime = 2; break;
            case '-': baseTime = 3; break;
            case 'F': baseTime = 5; break;
            case '7': baseTime = 7; break;
            case 'L': baseTime = 11; break;
            case 'J': baseTime = 13; break;
            default: baseTime = 0; break;
            }

            const int positionFactor = 1 + y + x * 1000;
            sum += positionFactor * baseTime;
        }
    }

    return sum;
}

void runDay(char* const buffer, const int length) {
    int part1 = 0;
    int part2 = 0;

    const Parser p(buffer);
    int offset;
    p.findNext("\n", offset);

    const aoc::map map(buffer, offset, length / (offset + 1), offset + 1);

    bool changed;
    do {
        changed = false;

        vec2i position;
        for (position.y = 0; position.y < map.height; ++position.y) {
            for (position.x = 0; position.x < map.width; ++position.x) {
                const char c = map(position);
                if (c == '.') {
                    const char next = getCircuitPiece(map, position);
                    changed = changed || c != next;

                    map.at(position) = next;
                }
            }
        }
    } while (changed);

#ifndef NDEBUG
    printf("\n");
    for (int y = 0; y < map.height; ++y) {
        for (int x = 0; x < map.width; ++x) {
            printf("%c", map(x, y));
        }
        printf("\n");
    }
#endif

    part1 = printTime(map);

    printf("%d\n", part1);
    printf("%d\n", part2);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
	runDay(buffer, length);
}
