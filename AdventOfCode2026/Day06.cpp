#include <cstring>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
#include <queue>
#include <cmath>

#include "directions.cpp"
#include "parser.cpp"
#include "util.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

struct element
{
    int id;
    int centerId;
    int firstNeighbour;
    int secondNeighbour;
};

static int doubleToInt(const double a) {
    return static_cast<int>(std::round(a));
}

static std::vector<element> findSurroundingElements(const std::map<int, std::set<int>>& connections, const int centerId) {
    std::vector<element> result;

    assert(connections.contains(centerId));
    const std::set<int>& siblingsSet = connections.find(centerId)->second;
    const std::vector<int> siblings(siblingsSet.begin(), siblingsSet.end());

    std::set<int> cornerIds;

    for (int i = 0; i < siblings.size(); ++i) {
        const int firstSibling = siblings[i];
        for (int j = i + 1; j < siblings.size(); ++j) {
            const int secondSibling = siblings[j];
            assert(connections.contains(firstSibling));
            const std::set<int>& firstRelatives = connections.find(firstSibling)->second;
            assert(connections.contains(secondSibling));
            const std::set<int>& secondRelatives = connections.find(secondSibling)->second;

            for (const int firstRelative : firstRelatives) {
                if (firstRelative != centerId && secondRelatives.contains(firstRelative)) {
                    result.emplace_back(firstRelative, centerId, firstSibling, secondSibling);
                    cornerIds.insert(firstRelative);
                }
            }
        }
    }

    for (int i = 0; i < siblings.size(); ++i) {
        const int sibling = siblings[i];
        assert(connections.contains(sibling));

        const std::set<int>& relatives = connections.find(sibling)->second;
        element e { sibling, centerId, 0, 0 };

        for (int relative : relatives) {
            if (cornerIds.contains(relative)) {
                if (e.firstNeighbour == 0) {
                    e.firstNeighbour = relative;
                } else {
                    assert(e.secondNeighbour == 0);
                    e.secondNeighbour = relative;
                }
            }
        }

        if (e.firstNeighbour != 0 && e.secondNeighbour != 0) {
            result.push_back(e);
        }
    }

    return result;
}

static void setElement(std::map<int, vec2i>& loc, std::map<vec2i, int>& map, const int elementId, const vec2i& pos) {
    loc[elementId] = pos;
    map[pos] = elementId;
}

static int setMapSeed(const std::map<int, std::set<int>>& connections, std::map<int, vec2i>& loc, std::map<vec2i, int>& map) {
    const auto it = std::ranges::find_if(connections, [](const auto& e) {
        return e.second.size() == 4;
    });

    const vec2i center = {0, 0};
    const int centerId = it->first;
    setElement(loc, map, centerId, center);

    assert(connections.contains(centerId));
    const std::set<int>& siblings = connections.find(centerId)->second;
    const int upId = *siblings.begin();
    const vec2i up = center + aoc::direction::UP;
    setElement(loc, map, upId, up);

    return centerId;
}

static vec2i placeElement(const element& e, const vec2i& center, const vec2i& neighbour, std::map<int, vec2i>& loc, std::map<vec2i, int>& map) {
    const vec2i delta = neighbour - center;
    vec2i left, right;

    if (delta.x == 0) {
        left = { -1, delta.y };
        right = { 1, delta.y };
    } else if (delta.y == 0) {
        left = {delta.x, -1};
        right = {delta.x, 1};
    } else {
        left = {delta.x, delta.y - aoc::signum(delta.y) };
        right = {delta.x - aoc::signum(delta.x), delta.y};
    }

    left += center;
    right += center;

    if (!map.contains(left)) {
        setElement(loc, map, e.id, left);
        return left;
    } else {
        assert(!map.contains(right));
        setElement(loc, map, e.id, right);
        return right;
    }
}

static void placeElements(const std::vector<element>& elements, std::map<int, vec2i>& loc, std::map<vec2i, int>& map, std::queue<vec2i>& queue) {
    for (auto it = std::ranges::find_if(elements, [&loc](const element& e) {
            return !loc.contains(e.id) && (loc.contains(e.firstNeighbour) || loc.contains(e.secondNeighbour));
    }); it != elements.end(); it = std::ranges::find_if(elements, [&loc](const element& e) {
        return !loc.contains(e.id) && (loc.contains(e.firstNeighbour) || loc.contains(e.secondNeighbour));
    })) {
        assert(loc.contains(it->centerId));
        const vec2i center = loc[it->centerId];
        vec2i newLocation;
        if (loc.contains(it->firstNeighbour)) {
            const vec2i neighbour = loc[it->firstNeighbour];
            newLocation = placeElement(*it, center, neighbour, loc, map);
        } else if (loc.contains(it->secondNeighbour)) {
            const vec2i neighbour = loc[it->secondNeighbour];
            newLocation = placeElement(*it, center, neighbour, loc, map);
        }

        // if (std::abs(newLocation.x) % 2 == 1 && std::abs(newLocation.y) % 2 == 1) {
            queue.push(newLocation);
        // }
    }
}

void runDay(char* const buffer, const int length) {
    int part1 = 0;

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

    std::queue<vec2i> queue;
    queue.emplace(0, 0);

    while (!queue.empty()) {
        const vec2i pos = queue.front();
        queue.pop();

        assert(map.contains(pos));
        const int elementId = map.find(pos)->second;

        std::vector<element> elements = findSurroundingElements(connections, elementId);
        placeElements(elements, loc, map, queue);
    }

    const vec2i topLeft = std::ranges::min_element(map)->first;
    const vec2i bottomRight = std::ranges::max_element(map)->first;
    const vec2i center = (topLeft + bottomRight) / 2;

    part1 = map.find(center)->second;

#ifndef NDEBUG
    printf("\n");
    for (int y = topLeft.y; y <= bottomRight.y; ++y) {
        for (int x = topLeft.x; x <= bottomRight.x; ++x) {
            const vec2i pos { x, y };
            const int elementId = map.contains(pos) ? map.find(pos)->second : 0;
            printf("%5d ", elementId);
        }
        printf("\n");
    }
#endif

    assert(loc.contains(1));
    const vec2i one = loc.find(1)->second;
    assert(loc.contains(2));
    const vec2i two = loc.find(2)->second;
    assert(loc.contains(3));
    const vec2i three = loc.find(3)->second;

#ifndef NDEBUG
    printf("1: (%d, %d)\n", one.x, one.y);
    printf("2: (%d, %d)\n", two.x, two.y);
    printf("3: (%d, %d)\n", three.x, three.y);
#endif

    const vec2i a = two - one;
    const vec2i b = three - one;

    const vec2i targetX1 = {47, 30};
    const vec2i targetX2 = {29, 59};
    const vec2i targetX3 = {56, 35};

    const vec2i as = targetX2 - targetX1;
    const vec2i bs = targetX3 - targetX1;

    const mat2d B = mat2(static_cast<double>(a.x), static_cast<double>(b.x), static_cast<double>(a.y), static_cast<double>(b.y));
    const mat2d BInv = B.inverse();
    const mat2d BS = mat2(static_cast<double>(as.x), static_cast<double>(bs.x), static_cast<double>(as.y), static_cast<double>(bs.y));

    const mat2d A = BS * BInv;
    const mat2i AR = mat2(doubleToInt(A.m00), doubleToInt(A.m01), doubleToInt(A.m10), doubleToInt(A.m11));

    assert(loc.contains(2026));
    const vec2i t = loc.find(2026)->second;

    const vec2i ts = (AR * (t - one)) + targetX1;

    printf("%d\n",part1);
    printf("%d,%d\n",ts.x,ts.y);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
	runDay(buffer, length);
}
