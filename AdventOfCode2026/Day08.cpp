#include <cstring>
#include <vector>
#include <array>
#include <cmath>
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 1 * 1024;
constexpr int64_t MAGIC_OFFSET = 100000000000000L;

static int64_t getStep(const int64_t index) {
    return static_cast<int64_t>(std::ceil(0.5 * (std::sqrt(8 * index + 1) - 1)));
}

static int64_t getStepStart(const int64_t index) {
    const int64_t n = index - 1;
    return n * (n + 1L) / 2L + 1L;
}

static int64_t getStepEnd(const int64_t index) {
    return index * (index + 1L) / 2L;
}

static char getChar(int64_t index, const std::vector<char>& seed) {
    assert(index >= 1);

    const auto seedLength = static_cast<int64_t>(seed.size());

    while (index > seedLength) {
        const int64_t step = getStep(index - seedLength);
        const int64_t stepStart = getStepStart(step) + seedLength;
        const int64_t stepEnd = getStepEnd(step) + seedLength;

        assert(stepEnd - stepStart + 1 == step);
        assert(stepStart <= index);
        const int64_t stepIndex = index - stepStart;
        assert(stepIndex < step);

        const int64_t reversedIndex = step - stepIndex - 1;

        index = step + reversedIndex;
    }


    const char c = seed[index - 1];
    return c;
}

static void runDay(const char* const buffer, const int length) {
    std::vector<char> seed;
    int64_t passwordStart;
    int64_t passwordLength;

    Parser p(buffer);
    while (!p.eof()) {
        p.consume("Seed: ");
        while (!p.isNewLine())
            seed.push_back(p.read());

        p.readNewLine();
        p.consume("Password start: ");
        p.readNumber(passwordStart);
        p.readNewLine();
        p.consume("Password length: ");
        p.readNumber(passwordLength);
        p.readNewLine();
    }

    std::array<char, 32> part1 {};
    std::array<char, 32> part2 {};
    for (int i = 0; i < passwordLength; ++i) {
        part1[i] = getChar(passwordStart + i, seed);
        part2[i] = getChar(MAGIC_OFFSET + passwordStart + i, seed);
    }

    printf("%s\n", part1.data());
    printf("%s\n", part2.data());
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));
	runDay(buffer, length);
}
