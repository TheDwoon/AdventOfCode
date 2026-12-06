#include <cstring>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
#include <queue>

#include "directions.cpp"
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

struct element
{
    int id;
    int centerId;
    int firstNeighbour;
    int secondNeighbour;
};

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

static void setElement(std::map<int, vec2i>& loc, std::map<vec2i, int>& map, const int elementId, const vec2i& pos) {
    loc[elementId] = pos;
    map[pos] = elementId;
}

static int setMapSeed(std::map<int, std::set<int>>& connections, std::map<int, vec2i>& loc, std::map<vec2i, int>& map) {
    const auto it = std::ranges::find_if(std::as_const(connections), [](const auto& e) {
        return e.second.size() == 4;
    });

    const vec2i center = {0, 0};
    const int centerId = it->first;
    setElement(loc, map, centerId, center);

    const std::vector<element> elements = findSurroundingElements(connections, centerId);

    const int upId = elements[0].id;
    const vec2i up = center + aoc::direction::UP;
    setElement(loc, map, upId, up);

    return centerId;
}

static void placeElement(const element& e, const vec2i& center, const vec2i& neighbour, std::map<int, vec2i>& loc, std::map<vec2i, int>& map) {
    // TODO: Haha
}

static void placeElements(const std::vector<element>& elements, std::map<int, vec2i>& loc, std::map<vec2i, int>& map) {
    for (auto it = std::ranges::find_if(elements, [loc](const element& e) {
            return !loc.contains(e.id) && (loc.contains(e.firstNeighbour) || loc.contains(e.secondNeighbour));
    }); it != elements.end(); it = std::ranges::find_if(elements, [loc](const element& e) {
        return !loc.contains(e.id) && (loc.contains(e.firstNeighbour) || loc.contains(e.secondNeighbour));
    })) {
        assert(loc.contains(it->centerId));
        const vec2i center = loc[it->centerId];
        if (loc.contains(it->firstNeighbour)) {
            const vec2i neighbour = loc[it->firstNeighbour];
            placeElement(*it, center, neighbour, loc, map);
        } else if (loc.contains(it->secondNeighbour)) {
            const vec2i neighbour = loc[it->secondNeighbour];
            placeElement(*it, center, neighbour, loc, map);
        }
    }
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
