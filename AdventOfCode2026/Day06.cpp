#include <cstring>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>

#include "dynamic_map.cpp"
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

struct element
{
    int id;
    int centerId;
    int firstNeighbour;
    int secondNeighbour;
};

static int setMapSeed(std::map<int, std::set<int>>& connections, std::map<int, vec2i>& loc, std::map<vec2i, int>& map) {
    const auto it = std::ranges::find_if(std::as_const(connections), [](const auto& e) {
        return e.second.size() == 4;
    });

    const vec2i center = {0, 0};
    loc[it->first] = center;
    map[center] = it->first;

    return it->first;
}

static std::vector<element> findSurroundingElements(const std::map<int, std::set<int>>& connections, const int centerId) {
    std::vector<element> result;

    assert(connections.contains(centerId));
    const std::set<int>& siblings = connections.find(centerId)->second;

    for (const int firstSibling : siblings) {
        for (const int secondSibling : siblings) {
            if (firstSibling == secondSibling)
                continue;

            assert(connections.contains(firstSibling));
            const std::set<int>& firstRelatives = connections.find(firstSibling)->second;
            assert(connections.contains(secondSibling));
            const std::set<int>& secondRelatives = connections.find(secondSibling)->second;

            for (const int firstRelative : firstRelatives) {
                if (firstRelative != centerId && secondRelatives.contains(firstRelative)) {
                    result.emplace_back(firstRelative, centerId, firstSibling, secondSibling);
                }
            }
        }
    }

    return result;
}

void runDay(char* const buffer, const int length) {
    int part1 = 0;
    int part2 = 0;

    std::map<int, std::set<int>> connections;

    Parser p(buffer);
    while (!p.eof()) {
        int from = 0;
        int to = 0;

        p.readNumber(from);
        p.consume('-');
        while (p.isNumeric()) {
            p.readNumber(to);

            connections[from].insert(to);
            connections[to].insert(from);
            p.consume(',');
        }
        p.readNewLine();
    }

    std::map<int, vec2i> loc;
    std::map<vec2i, int> map;

    int centerId = setMapSeed(connections, loc, map);
    std::vector<element> elements = findSurroundingElements(connections, centerId);
    // while (!connections.empty()) {
    //     auto it = std::ranges::max_element(connections, [](const auto& a, const auto&b) {
    //         return a.second.size() < b.second.size();
    //     });
    //
    //     assert(it != connections.end());
    //
    //     connections.erase(it);
    // }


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
