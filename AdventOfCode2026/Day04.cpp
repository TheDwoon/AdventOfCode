#include <cstring>
#include <vector>
#include <array>
#include "parser.cpp"

constexpr long INPUT_BUFFER_SIZE = 32 * 1024;
constexpr int MOAB_SIZE = 20 * 1024;

template<int BarcodeSize>
static bool canPrintBarcode(std::array<char, BarcodeSize> barcode, const int ic) {
    for (int i = ic; i < barcode.size() && barcode[i] != 0; ++i) {
        const int block = i / ic - 1;
        const int offset = i % ic;

        if (barcode[i] == '?')
            barcode[i] = barcode[block * ic + offset];
        else if (barcode[block * ic + offset] != '?' && barcode[i] != barcode[block * ic + offset])
            return false;
    }

    return true;
}

template<int BarcodeSize>
static int printBarcode(const std::array<char, BarcodeSize>& barcode) {
    int ic = 1;
    while (ic < barcode.size() && !canPrintBarcode<BarcodeSize>(barcode, ic))
        ++ic;

    return ic;
}

void runDay(const char* const buffer, const int length) {
    int part1 = 0;
    int part2 = 0;

    std::vector<std::array<char, 10>> barcodes;
    Parser p(buffer);

    std::array<char, MOAB_SIZE> moab {};
    int idx = 0;

    while (!p.eof()) {
        std::array<char, 10> code {};
        for (int i = 0; i < code.size() && p.peek() != '\n'; ++i) {
            moab[idx++] = code[i] = p.read();
        }
        p.readNewLine();
        barcodes.push_back(code);
    }

    for (const std::array<char, 10>& code : barcodes) {
        part1 += printBarcode<10>(code);
    }

    part2 = printBarcode<MOAB_SIZE>(moab);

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
