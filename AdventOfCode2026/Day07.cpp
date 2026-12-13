#include <cstring>
#include <map>

#include "vec2.cpp"
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;

typedef std::array<char, 8> marker;

/** y = (fc * c + fa * a + fb * b) / div */
struct equation
{
    marker y {};
    int fc{1};
    vec2i c {};
    int fa {0};
    marker a {};
    int fb {0};
    marker b {};
    int div {1};
};

static bool canEvaluateEquation(const equation &e, const std::map<marker, vec2i> &cache) {
    return (e.fa == 0 || cache.contains(e.a)) && (e.fb == 0 || cache.contains(e.b));
}

static vec2i evaluateEquation(const equation &e, const std::map<marker, vec2i> &cache) {
    assert(e.fa == 0 || cache.contains(e.a));
    assert(e.fb == 0 || cache.contains(e.b));

    const vec2i a = e.fa != 0 ? cache.find(e.a)->second : vec2i {};
    const vec2i b = e.fb != 0 ? cache.find(e.b)->second : vec2i {};
    const vec2i r = (e.fc * e.c + e.fa * a + e.fb * b) / e.div;

    printf("%s = (%d * (%d, %d) + (%d * %s) + (%d * %s)) / %d\n",
        e.y.cbegin(), e.fc, e.c.x, e.c.y, e.fa, e.a.cbegin(), e.fb, e.b.cbegin(), e.div);
    printf("(%d, %d) = (%d * (%d, %d) + (%d * (%d, %d)) + (%d * (%d, %d))) / %d\n\n",
        r.x, r.y, e.fc, e.c.x, e.c.y, e.fa, a.x, a.y, e.fb, b.x, b.y, e.div);

    return r;
}

void runDay(char* const buffer, const int length) {
    std::vector<equation> equations;
    const marker shovel { "SHOVEL" };
    const marker x { "X" };

    Parser p(buffer);
    while (!p.eof()) {
        int offset = 0;
        p.findNext(" ", offset);

        marker y {};
        marker a {};
        marker b {};
        vec2i c {0, 0};

        p.readToBuffer(y.data(), offset);

        if (p.consume(" is at ")) {
            p.readNumber(c.x);
            p.consume(',');
            p.readNumber(c.y);

            // y = c
            equations.emplace_back(y, 1, c, 0, a, 0, b, 1);
        } else if (p.consume(" is between ")) {
            p.findNext(" ", offset);
            p.readToBuffer(a.data(), offset);
            p.consume(" and ");
            p.findNext("\n", offset);
            p.readToBuffer(b.data(), offset);

            // y = (a + b) / 2
            equations.emplace_back(y, 0, c, 1, a, 1, b, 2);

            // a = 2y - b
            equations.emplace_back(a, 0, c, 2, y, -1, b, 1);

            // b = 2y - a
            equations.emplace_back(b, 0, c, 2, y, -1, a, 1);
        } else if (p.consume(" is ")) {
            p.readNumber(c.x);
            p.consume(',');
            p.readNumber(c.y);
            p.consume(" from ");
            p.findNext("\n", offset);
            p.readToBuffer(a.data(), offset);

            // y = a + c
            equations.emplace_back(y, 1, c, 1, a, 0, b, 1);

            // a = y - c
            equations.emplace_back(a, -1, c, 1, y, 0, b, 1);
        } else {
            assert(false);
        }

        p.readNewLine();
    }

    std::map<marker, vec2i> cache;

    size_t eqs = 0;
    while (eqs != equations.size()) {
        eqs = equations.size();
        std::vector<equation> openEquations;

        for (const equation &e : equations) {
            if (cache.contains(e.y))
                continue;

            if (e.y == x)
                printf("");

            if (canEvaluateEquation(e, cache)) {
                const vec2i y = evaluateEquation(e, cache);
                cache[e.y] = y;
            } else {
                openEquations.push_back(e);
            }
        }

        equations = openEquations;
    }

    marker m { "KFN" };
    assert(cache.contains(m));

    assert(cache.contains(shovel));
    assert(cache.contains(x));
    const vec2i part1 = cache.find(shovel)->second;
    const vec2i part2 = cache.find(x)->second;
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
