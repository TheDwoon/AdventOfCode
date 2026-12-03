#include <cstring>
#include <future>
#include <vector>
#include "parser.cpp"
#include "util.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

struct result
{
    int axisAlignedSquares { 0 };
    int rotatedSquares { 0 };
};

static result runIteration(const aoc::map<char> &map, const int startY, const int endY) {
    result r;

    for (int y = startY; y < endY; ++y) {
        for (int x = 0; x < map.width; ++x) {
            if (map(x, y) != '#')
                continue;

            for (int square = 1; x + square < map.width && y + square < map.height; ++square) {
                if (map(x + square, y) == '#' && map(x, y + square) == '#' && map(x + square, y + square) == '#')
                    r.axisAlignedSquares++;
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
                        r.rotatedSquares++;
                }
            }
        }
    }

    return r;
}

void runDay(char* const buffer, const int length) {
    result r;

    const Parser p(buffer);
    int offset;
    p.findNext("\n", offset);

    const aoc::map map(buffer, offset, length / (offset + 1), offset + 1);

    std::vector<std::future<result>> futures;
    constexpr int threads = 8;
    for (int block = 0; block < (map.height + threads - 1) / threads; ++block) {
        const int startY = block * threads;
        const int endY = std::min(startY + threads, map.height);
        std::future<result> f = std::async(std::launch::async, runIteration, map, startY, endY);
        futures.push_back(std::move(f));
    }

    for (std::future<result> &f : futures) {
        const auto [axisAlignedSquares, rotatedSquares] = f.get();
        r.rotatedSquares += rotatedSquares;
        r.axisAlignedSquares += axisAlignedSquares;
    }

    printf("%d\n", r.axisAlignedSquares);
    printf("%d\n", r.axisAlignedSquares + r.rotatedSquares);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
    runDay(buffer, length);
}
