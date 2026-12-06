#include <cstring>
#include <vector>
#include <cassert>
#include <numeric>
#include <set>
#include <queue>
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;
constexpr char MODE_INPUT = '+';
constexpr char MODE_MULTIPLY = '*';
constexpr char MODE_DIVIDE = '/';
constexpr char MODE_OCT = 'o';
constexpr char MODE_REPACE = 'r';

namespace {
    struct operation
    {
        char mode { 0 };
        int number { 0 };
        int replacement { 0 };
    };
}

static int doOperation(int input, const operation& operation) {
#ifndef NDEBUG
    int inputCopy = input;
#endif

    int output = 0;
    switch (operation.mode) {
    case MODE_INPUT:
        output = input * 10 + operation.number;
        break;
    case MODE_MULTIPLY:
        output = input * operation.number;
        break;
    case MODE_DIVIDE:
        output = input / operation.number;
        break;
    case MODE_OCT: {
        int decimalPlace = 1;
        while (input > 0) {
            const int digit = input & 0x7;

            output += digit * decimalPlace;

            decimalPlace *= 10;
            input = input >> 3;
        }

        break;
    }
    case MODE_REPACE: {
        int decimalPlace = 1;

        do {
            int digit = input % 10;
            if (digit == operation.number) {
                digit = operation.replacement;
            }

            output += digit * decimalPlace;

            decimalPlace *= 10;
            input = input / 10;
        } while (input > 0);

        break;
    }
    default: assert(false);
    }

#ifndef NDEBUG
    printf("%llu -> %llu (%c %llu %llu)\n", inputCopy, output, operation.mode, operation.number, operation.replacement);
#endif

    return output;
}

void runDay(char* const buffer, const int length) {
    int part1 = 0;
    int part2 = 0;

    std::vector<operation> ops;
    Parser p(buffer);
    while (!p.eof() && !p.isNewLine()) {
        operation op;
        p.consume('[');
        switch (p.peek()) {
            case '*': op.mode = MODE_MULTIPLY; p.consume('*'); break;
            case '/': op.mode = MODE_DIVIDE; p.consume('/'); break;
            case 'o': op.mode = MODE_OCT; p.consume("oct"); break;
            case 'b': op.mode = MODE_DIVIDE; op.number = 10; p.consume("bksp"); break;
            default: op.mode = MODE_INPUT; break;
        }

        if (p.isNumeric()) {
            p.readNumber(op.number);
        }
        if (p.consume("->")) {
            p.readNumber(op.replacement);
            op.mode = MODE_REPACE;
        }

        ops.push_back(op);

        p.consume(']');
        p.consumeWhitespace();
    }

    std::set<int> b;
    b.insert(0);

    for (const operation& button1 : ops) {
        const int output1 = doOperation(0, button1);
        for (const operation& button2 : ops) {
            const int output2 = doOperation(output1, button2);
            for (const operation& button3 : ops) {
                const int output3 = doOperation(output2, button3);
                b.insert(output3);
            }
        }
    }

#ifndef NDEBUG
    for (const auto& output : b) {
        printf("%llu\n", output);
    }
#endif

    part1 = std::accumulate(b.begin(), b.end(), 0);

    std::queue<int> explore;
    for (const int output : b) {
        explore.push(output);
    }

    while (!explore.empty()) {
        const int input = explore.front();
        explore.pop();

        for (const operation& op : ops) {
            const int output = doOperation(input, op);
            if (output <= 9999 && !b.contains(output)) {
                explore.push(output);
                b.insert(output);
            }
        }
    }

    part2 = std::accumulate(b.begin(), b.end(), 0);

    printf("%d\n",part1);
    printf("%d\n",part2);
}

// BOILER PLATE CODE BELOW

int main()
{
    char buffer[INPUT_BUFFER_SIZE] {};
    const int length = static_cast<int>(fread(buffer, 1, INPUT_BUFFER_SIZE, stdin));

    /*
    assert(doOperation(101ULL, {'r', 0, 2}) == 121ULL);
    assert(doOperation(123ULL, {'o', 0, 0}) == 173ULL);
    assert(doOperation(173ULL, {'o', 0, 0}) == 255ULL);
    assert(doOperation(26ULL, {'/', 10, 0}) == 2ULL);
    assert(doOperation(2ULL, {'/', 10, 0}) == 0ULL);
    */

	runDay(buffer, length);
}
