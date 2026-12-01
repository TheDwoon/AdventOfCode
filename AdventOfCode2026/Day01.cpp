#include <cstring>
#include <unistd.h>
#include <map>
#include <vector>
#include <algorithm>
#include "vec2.cpp"
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 12 * 1024;

void runDay(char* const buffer, const int length) {
    int part1 = 0;
    int part2 = 0;

    std::map<int, int> m;

    Parser p(buffer);
    while (!p.eof()) {
        int i = 0;
        p.readInt(i);
        p.readNewLine();
        m[i] += 1;
    }

    std::vector<vec2i> v;

    std::ranges::for_each(m, [&](const auto& pair){ v.emplace_back(pair.first, pair.second); });
    std::ranges::sort(v, [](const vec2i& a, const vec2i& b) { return a.y > b.y; });

    part1 = v[0].x * v[1].x * v[2].x;
    part2 = v[v.size() - 1].x * v[v.size() - 2].x * v[v.size() - 3].x;

    printf("%d\n",part1);
    printf("%d\n",part2);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
	runDay(buffer, length);
}
