#include <cstring>
#include <map>
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

namespace {
    struct sample
    {
        int id;
        int count;
    };
}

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

    std::vector<sample> v;

    std::ranges::for_each(m, [&](const auto& pair){ v.push_back(sample(pair.first, pair.second)); });
    std::ranges::sort(v, [](const sample& a, const sample& b) { return a.count > b.count; });

    part1 = v[0].id * v[1].id * v[2].id;
    part2 = v[v.size() - 1].id * v[v.size() - 2].id * v[v.size() - 3].id;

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
