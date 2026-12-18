#include <iostream>
#include <fstream>
#include <new>
#include <limits>

namespace sowrov {

constexpr int MAX_ELEMENTS = 10000;

long long countRowsWithoutAdjacentEquals(const long long* matrix, int rows, int cols) {
    long long result = 0;
    for (int row = 0; row < rows; ++row) {
        bool valid = true;
        for (int col = 1; col < cols; ++col) {
            if (matrix[row * cols + col] == matrix[row * cols + col - 1]) {
                valid = false;
                break;
            }
        }
        if (valid) {
            ++result;
        }
    }
    return result;
}

void transformFromBottomLeftClockwise(long long* matrix, int rows, int cols) {
    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;
    long long decrement = 1;

    while (top <= bottom && left <= right) {
        // Move upward along the left edge.
        for (int row = bottom; row >= top; --row) {
            matrix[row * cols + left] -= decrement++;
        }
        ++left;

        // Move right along the top edge.
        for (int col = left; col <= right; ++col) {
            matrix[top * cols + col] -= decrement++;
        }
        ++top;

        // Move down along the right edge.
        for (int row = top; row <= bottom; ++row) {
            matrix[row * cols + right] -= decrement++;
        }
        --right;

        // Move left along the bottom edge.
        if (top <= bottom) {
            for (int col = right; col >= left; --col) {
                matrix[bottom * cols + col] -= decrement++;
            }
            --bottom;
        }

        // Move upward along the remaining left edge of the inner layer.
        if (left <= right) {
            for (int row = bottom; row >= top; --row) {
                matrix[row * cols + left] -= decrement++;
            }
            ++left;
        }
    }
}

int run(int argc, char* argv[]) {
    if (argc != 4 || (argv[1][0] != '1' && argv[1][0] != '2') || argv[1][1] != '\0') {
        std::cerr << "Invalid command line arguments\n";
        return 1;
    }

    std::ifstream input(argv[2]);
    if (!input) {
        std::cerr << "Cannot open input file\n";
        return 2;
    }

    int rows = 0;
    int cols = 0;
    long long fixedMatrix[MAX_ELEMENTS];
    long long* matrix = fixedMatrix;

    // Read dimensions first so the dynamic variant can allocate exact storage.
    long long r = 0;
    long long c = 0;
    if (!(input >> r >> c) || r < 0 || c < 0) {
        std::cerr << "Invalid matrix data\n";
        return 2;
    }

    if (r == 0 && c == 0) {
        rows = 0;
        cols = 0;
        input >> std::ws;
        if (!input.eof()) {
            std::cerr << "Invalid matrix data\n";
            return 2;
        }
    } else {
        if (r == 0 || c == 0 || r > std::numeric_limits<int>::max() ||
            c > std::numeric_limits<int>::max() ||
            r > std::numeric_limits<int>::max() / c) {
            std::cerr << "Invalid matrix dimensions\n";
            return 2;
        }
        rows = static_cast<int>(r);
        cols = static_cast<int>(c);
        const long long total = r * c;

        if (argv[1][0] == '1') {
            if (total > MAX_ELEMENTS) {
                std::cerr << "Matrix is too large for fixed-size storage\n";
                return 2;
            }
        } else {
            matrix = new (std::nothrow) long long[static_cast<unsigned long long>(total)];
            if (matrix == nullptr) {
                std::cerr << "Not enough memory\n";
                return 2;
            }
        }

        for (long long i = 0; i < total; ++i) {
            if (!(input >> matrix[i])) {
                if (matrix != fixedMatrix) delete[] matrix;
                std::cerr << "Invalid matrix data\n";
                return 2;
            }
        }
        input >> std::ws;
        if (!input.eof()) {
            if (matrix != fixedMatrix) delete[] matrix;
            std::cerr << "Invalid matrix data\n";
            return 2;
        }
    }

    std::ofstream output(argv[3]);
    if (!output) {
        if (matrix != fixedMatrix) delete[] matrix;
        std::cerr << "Cannot open output file\n";
        return 2;
    }

    // P3-V1: CNT-ROW-NSM
    output << countRowsWithoutAdjacentEquals(matrix, rows, cols) << '\n';

    // P3-V2: LFT-BOT-CLK
    transformFromBottomLeftClockwise(matrix, rows, cols);
    output << rows << ' ' << cols;
    for (int i = 0; i < rows * cols; ++i) {
        output << ' ' << matrix[i];
    }
    output << '\n';

    if (matrix != fixedMatrix) {
        delete[] matrix;
    }
    return 0;
}

} // namespace sowrov

int main(int argc, char* argv[]) {
    return sowrov::run(argc, argv);
}
