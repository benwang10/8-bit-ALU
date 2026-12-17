#include <iostream>
#include <bitset>
#include <string>
#include <cmath>
using namespace std;

// All word inputs are in the range 0..255. Bit indices are 0..7.
struct AdderBit { bool sum; bool carry; };
struct AdderWord { unsigned int value; bool carry; };
enum Opcode { ADD, SUB, AND, OR, XOR, NOT, SHL, SHR };
struct ALUResult { unsigned int value; bool zero; bool carry; bool negative; bool overflow; };

bool getBit(unsigned int x, int index) {
    unsigned int getter = 1u << index;
    if ((getter & x) == getter) {
        return true;
    }
    else {
        return false;
    }
    
}

unsigned int setBit(unsigned int x, int index, bool value) {
    if (value) {
        unsigned int setter = 1u << index;
        x = x | setter;
        return x;
    }
    else {
        unsigned int notSetter = ~(1u << index);
        x = x & notSetter;
        return x;
    }
}

AdderBit halfAdder(bool a, bool b) {
    // TODO: Implement this function.
    bool sum = a ^ b;
    bool carry = a && b;
    return { sum, carry };
}

AdderBit fullAdder(bool a, bool b, bool carryIn) {
    bool sum = a ^ b ^ carryIn;
    AdderBit result = halfAdder(a, b);
    AdderBit newResult = halfAdder(result.sum, carryIn);
    bool carry = newResult.carry || result.carry;
    return {sum, carry};  
}

AdderWord add8(unsigned int a, unsigned int b, bool carryIn = false) {
    unsigned int result = 0;
    bool carryOut = carryIn;
    for (int i = 0; i < 8; i++) {
        bool aBit = getBit(a, i);
        bool bBit = getBit(b, i);
        AdderBit current = fullAdder(aBit, bBit, carryOut);
        result = setBit(result, i, current.sum);
        carryOut = current.carry;
    }
    return { result, carryOut };
}

AdderWord subtract8(unsigned int a, unsigned int b) {
    unsigned int subtractor = ~b;
    
    return add8(a, subtractor, true);
}

ALUResult alu(unsigned int a, unsigned int b, Opcode op) {
    unsigned int value = 0;
    bool zero = false;
    bool carry = false;
    bool negative = false;
    bool overflow = false;
    switch (op) {
    case ADD: {
        AdderWord result = add8(a, b);
        value = result.value;
        carry = result.carry;
        if (getBit(a, 7) == getBit(b, 7) && getBit(a, 7) != getBit(value, 7)) {
            overflow = true;
        }
        break;
    }
    case SUB: {
        AdderWord result = subtract8(a, b);
        value = result.value;
        carry = result.carry;
        if (getBit(a, 7) != getBit(b, 7) && getBit(a, 7) != getBit(value, 7)) {
            overflow = true;
        }
        break;
    }
    case AND: {
        value = a & b;
        carry = false;
        overflow = false;
        break;
    }
    case OR: {
        value = a | b;
        carry = false;
        overflow = false;
        break;
    }
    case XOR: {
        value = a ^ b;
        carry = false;
        overflow = false;
        break;
    }
    case NOT: {
        value = (~a) & 0xFFu;
        carry = false;
        overflow = false;
        break;
    }
    case SHL: {
        value = a;
        if (getBit(value, 7)) carry = true;
        value = (a << 1) & 0xFFu;
        overflow = false;
        break;
    }
    case SHR: {
        value = a;
        if (getBit(value, 0)) carry = true;
        value = (a >> 1);
        overflow = false;
        break;
    }
    }

    zero = (value == 0);
    negative = (getBit(value, 7));



    return {value, zero, carry, negative, overflow};
}

// ===================== PROVIDED TESTS =====================
// The test oracle deliberately uses normal arithmetic. It is NOT the ALU implementation.
// Change stage in main() as you complete each section (1 through 6).
int failures = 0, checks = 0;
void check(bool ok, const string& label) {
    ++checks;
    if (!ok) {
        ++failures;
        if (failures <= 15) cout << "FAIL: " << label << '\n';
    }
}
int signed8(unsigned int x) { return x < 128 ? int(x) : int(x) - 256; }
void runTests(int stage) {
    if (stage >= 1) {
        for (unsigned int a=0; a<256; ++a) for (int i=0; i<8; ++i) {
            bool expected = (a & (1u << i)) != 0;
            check(getBit(a,i)==expected, "getBit " + to_string(a) + "," + to_string(i));
            check(setBit(a,i,true)==(a | (1u<<i)), "setBit true");
            check(setBit(a,i,false)==(a & ~(1u<<i)), "setBit false");
        }
    }
    if (stage >= 2) {
        for (int a=0; a<2; ++a) for (int b=0; b<2; ++b) {
            AdderBit r = halfAdder(a,b);
            check(r.sum == bool((a+b)%2) && r.carry == bool((a+b)/2), "halfAdder");
        }
    }
    if (stage >= 3) {
        for (int a=0; a<2; ++a) for (int b=0; b<2; ++b) for (int c=0; c<2; ++c) {
            AdderBit r = fullAdder(a,b,c);
            check(r.sum == bool((a+b+c)%2) && r.carry == bool((a+b+c)/2), "fullAdder");
        }
    }
    if (stage >= 4) {
        for (unsigned int a=0; a<256; ++a) for (unsigned int b=0; b<256; ++b) for (int c=0; c<2; ++c) {
            AdderWord r = add8(a,b,c);
            unsigned int expected = a+b+c;
            check(r.value == expected%256 && r.carry == (expected>=256), "add8 " + to_string(a) + "," + to_string(b) + "," + to_string(c));
        }
    }
    if (stage >= 5) {
        for (unsigned int a=0; a<256; ++a) for (unsigned int b=0; b<256; ++b) {
            AdderWord r = subtract8(a,b);
            check(r.value == (256+a-b)%256 && r.carry == (a>=b), "subtract8 " + to_string(a) + "," + to_string(b));
        }
    }
    if (stage >= 6) {
        for (unsigned int a=0; a<256; ++a) for (unsigned int b=0; b<256; ++b) for (int op=0; op<8; ++op) {
            unsigned int expected = 0;
            bool c = false, v = false;
            int exact = 0;
            switch (op) {
                case ADD: expected=(a+b)%256; c=a+b>=256; exact=signed8(a)+signed8(b); v=exact< -128 || exact>127; break;
                case SUB: expected=(256+a-b)%256; c=a>=b; exact=signed8(a)-signed8(b); v=exact< -128 || exact>127; break;
                case AND: expected=a&b; break;
                case OR: expected=a|b; break;
                case XOR: expected=a^b; break;
                case NOT: expected=255-a; break;
                case SHL: expected=(a*2)%256; c=a>=128; break;
                case SHR: expected=a/2; c=a%2!=0; break;
            }
            ALUResult r=alu(a,b,static_cast<Opcode>(op));
            bool ok=r.value==expected && r.zero==(expected==0) && r.carry==c && r.negative==(expected>=128) && r.overflow==v;
            // Only form the detailed label on failure.
            if (ok) ++checks;
            else check(false,"alu op="+to_string(op)+" a="+to_string(a)+" b="+to_string(b));
        }
    }
    cout << checks-failures << "/" << checks << " checks passed.\n";
}
int main() {
    int stage = 6; // Change to 2, 3, 4, 5, 6 as you progress.
    runTests(stage);
    return failures == 0 ? 0 : 1;
}
