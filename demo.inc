// Stage 7: interactive console demo for ALU8.
// Include this file at the end of your existing ALU source file
// IN PLACE OF its original main(). Keep your ALU and test code above it.
//
// Requires: Opcode, ALUResult, alu(), runTests(int), checks, failures.

#include <iostream>
#include <string>
#include <sstream>
#include <bitset>

bool readNumber(const std::string& prompt, int minimum, int maximum, int& number) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false; // End of input
        }

        std::istringstream input(line);
        char extra;
        if (input >> number && !(input >> extra) &&
            number >= minimum && number <= maximum) {
            return true;
        }

        std::cout << "Please enter a whole number from "
                  << minimum << " to " << maximum << ".\n";
    }
}

void printALUResult(unsigned int a, unsigned int b, Opcode op) {
    const char* names[] = {"ADD", "SUB", "AND", "OR", "XOR", "NOT", "SHL", "SHR"};
    ALUResult result = alu(a, b, op);

    // Interpret the same 8-bit result as a signed two's complement value.
    int signedValue = static_cast<int>(result.value);
    if (signedValue >= 128) {
        signedValue -= 256;
    }

    std::cout << "\n=======================================\n";
    std::cout << "Operation: " << names[op]
              << " (opcode " << std::bitset<3>(op) << ")\n";
    std::cout << "A:       " << std::bitset<8>(a) << " (" << a << ")\n";

    if (op == NOT || op == SHL || op == SHR) {
        std::cout << "B:       unused\n";
    } else {
        std::cout << "B:       " << std::bitset<8>(b) << " (" << b << ")\n";
    }

    std::cout << "Result:  " << std::bitset<8>(result.value) << "\n";
    std::cout << "Unsigned result: " << result.value << "\n";
    std::cout << "Signed result:   " << signedValue << "\n\n";
    std::cout << "Z: " << static_cast<int>(result.zero)
              << "   C: " << static_cast<int>(result.carry)
              << "   N: " << static_cast<int>(result.negative)
              << "   V: " << static_cast<int>(result.overflow) << "\n";
    std::cout << "=======================================\n";
}

bool runDemo() {
    std::cout << "\nSelect an operation:\n";
    std::cout << "  0 ADD   1 SUB   2 AND   3 OR\n";
    std::cout << "  4 XOR   5 NOT   6 SHL   7 SHR\n";

    int choice, a, b = 0;
    if (!readNumber("Opcode (0-7): ", 0, 7, choice)) return false;
    if (!readNumber("Operand A (0-255): ", 0, 255, a)) return false;

    Opcode op = static_cast<Opcode>(choice);
    if (op != NOT && op != SHL && op != SHR) {
        if (!readNumber("Operand B (0-255): ", 0, 255, b)) return false;
    }

    printALUResult(static_cast<unsigned int>(a),
                   static_cast<unsigned int>(b), op);
    return true;
}

int main(int argc, char* argv[]) {
    // Automated test mode for command-line runs and future CI.
    if (argc == 2 && std::string(argv[1]) == "--test") {
        checks = 0;
        failures = 0;
        runTests(6);
        return failures == 0 ? 0 : 1;
    }

    std::cout << "=======================================\n";
    std::cout << "          8-BIT ALU SIMULATOR\n";
    std::cout << "=======================================\n";

    while (true) {
        std::cout << "\n1. Execute an ALU operation\n"
                  << "2. Run exhaustive tests\n"
                  << "0. Exit\n";

        int choice;
        if (!readNumber("Choice: ", 0, 2, choice) || choice == 0) {
            break;
        }

        if (choice == 1) {
            if (!runDemo()) break;
        } else {
            // Reset counts so repeated test runs report the same totals.
            checks = 0;
            failures = 0;
            runTests(6);
        }
    }

    return 0;
}
