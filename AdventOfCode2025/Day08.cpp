#include <algorithm>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <utility>
#include <vector>

#include "parser.cpp"
#include "vec3.cpp"
#include "disjoint_set_union.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

struct measurement
{
    int i;
    int j;
    int64_t distance;

    friend bool operator<(const measurement& lhs, const measurement& rhs) { return lhs.distance < rhs.distance; }
};

void runDay(char* const buffer, const int length) {
    int part1 = 0;
    int64_t part2 = 0;

    std::vector<vec3i> points;
    Parser p(buffer);

    while (!p.eof())
    {
        vec3i pos;
        p.readNumber(pos.x);
        p.consume(',');
        p.readNumber(pos.y);
        p.consume(',');
        p.readNumber(pos.z);
        p.readNewLine();
        points.push_back(pos);
    }

    std::vector<measurement> measurements;
    for (int i = 0; i < points.size(); ++i)
    {
        for (int j = i + 1; j < points.size(); ++j)
        {
            const vec3i diff = points[j] - points[i];
            const int64_t x = diff.x;
            const int64_t y = diff.y;
            const int64_t z = diff.z;
            const int64_t distance = x * x + y * y + z * z;
            measurements.push_back({ i, j, distance});
        }
    }

    int max = std::max_element(measurements.begin(), measurements.end())->distance;
    int min = std::min_element(measurements.begin(), measurements.end())->distance;

    std::sort(measurements.begin(), measurements.end());

    aoc::disjoint_set_union<vec3i> dsu;
    for (auto const& point : points)
        dsu.make_set(point);

    for (int i = 0; i < measurements.size(); i++)
    {
        const auto& a = points[measurements[i].i];
        const auto& b = points[measurements[i].j];

        const vec3i parent = dsu.union_sets(a, b);

        [[unlikely]]
        if (i == 999)
        {
            std::vector<vec3i> roots = dsu.get_set_roots();

            std::vector<size_t> counts;
            std::ranges::transform(roots, std::back_inserter(counts), [&dsu](const vec3i& root) { return dsu.get_size(root); });

            std::ranges::sort(counts, std::greater<>());
            part1 = static_cast<int>(counts[0] * counts[1] * counts[2]);
        }

        int size = dsu.get_size(parent);
        if (size == points.size())
        {
            part2 = static_cast<int64_t>(a.x) * static_cast<int64_t>(b.x);
            break;
        }
    }

    printf("%d\n",part1);
    printf("%lld\n",part2);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
	runDay(buffer, length);
}
