#include <cstring>
#include <map>

#include "vec2.cpp"
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

typedef std::array<char, 8> marker;
struct hint
{
    vec2i position {};
    marker a {};
    marker b {};

    [[nodiscard]]
    bool isLocation() const {
        return a[0] == 0 && b[0] == 0;
    }

    [[nodiscard]]
    bool isDistanceFrom() const {
        return a[0] != 0 && b[0] == 0;
    }

    [[nodiscard]]
    bool isBetween() const {
        return a[0] != 0 && b[0] != 0;
    }
};

static vec2i getPosition(const marker &m, const std::map<marker, hint> &hints, std::map<marker, vec2i> &cache) {
    auto it = cache.find(m);
    if (it != cache.end()) {
        return it->second;
    }

    assert(hints.contains(m));
    const hint &h = hints.find(m)->second;

    if (h.isLocation()) {
        cache[m] = h.position;
        return h.position;
    } else if (h.isBetween()) {
        const vec2i a = getPosition(h.a, hints, cache);
        const vec2i b = getPosition(h.b, hints, cache);

        const vec2i c = (a + b) / 2;
        cache[m] = c;
        return c;
    } else if (h.isDistanceFrom()) {
        const vec2i a = getPosition(h.a, hints, cache);
        const vec2i b = a + h.position;
        cache[m] = b;
        return b;
    } else {
        assert(false);
        return vec2i {};
    }
}

void runDay(char* const buffer, const int length) {
    std::map<marker, hint> hints;

    Parser p(buffer);
    while (!p.eof()) {
        int offset = 0;
        p.findNext(" ", offset);

        marker m {};
        hint h;
        p.readToBuffer(m.data(), offset);

        if (p.consume(" is at ")) {
            p.readNumber(h.position.x);
            p.consume(',');
            p.readNumber(h.position.y);
        } else if (p.consume(" is between ")) {
            p.findNext(" ", offset);
            p.readToBuffer(h.a.data(), offset);
            p.consume(" and ");
            p.findNext("\n", offset);
            p.readToBuffer(h.b.data(), offset);
        } else if (p.consume(" is ")) {
            p.readNumber(h.position.x);
            p.consume(',');
            p.readNumber(h.position.y);
            p.consume(" from ");
            p.findNext("\n", offset);
            p.readToBuffer(h.a.data(), offset);
        } else {
            assert(false);
        }

        hints[m] = h;
        p.readNewLine();
    }

    std::map<marker, vec2i> cache;

    marker shovel { "SHOVEL" };
    marker x { "X" };

    const vec2i part1 = getPosition(shovel, hints, cache);
    const vec2i part2 = getPosition(x, hints, cache);
    printf("%d,%d\n", part1.x, part1.y);
    printf("%d,%d\n", part2.x, part2.y);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
	runDay(buffer, length);
}
