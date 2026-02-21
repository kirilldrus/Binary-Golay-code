#include <iostream>
#include "Goley.hpp"

GolayCode::GolayCode(unsigned int msg) : message(msg & ((1 << INFO_BITS) - 1)), encoded(0), received(0) {
    encode();
}

void GolayCode::setMessage(unsigned int msg) {
    message = msg & ((1 << INFO_BITS) - 1);
    encode();  
}

unsigned int GolayCode::getMessage() const {
    return message;
}

unsigned int GolayCode::getEncoded() const {
    return encoded;
}

unsigned int GolayCode::getReceived() const {
    return received;
}

void GolayCode::introduceErrors(unsigned int error_mask) {
    error_mask &= ((1 << CODE_BITS) - 1);
    received = encoded ^ error_mask;  
}

void GolayCode::encode() {
    encoded = multiplyPolynomials(message, GENERATOR_POLYNOMIAL);
    received = encoded;
}


unsigned int GolayCode::multiplyPolynomials(unsigned int a, unsigned int b) {
    unsigned int result = 0;
    for (int i = 0; i < CODE_BITS; i++) {
        if (b & (1 << i)) {
            result ^= (a << i);
        }
    }
    return result & ((1 << CODE_BITS) - 1);
}

unsigned int GolayCode::remainder(unsigned int a, unsigned int b) {
    unsigned int remainder_val = a;
    unsigned int divisor = b & 0xFFF; 
    for (int i = CODE_BITS - 1; i >= SYNDROME_BITS; i--) {
        if (remainder_val & (1 << i)) {
            remainder_val ^= (divisor << (i - SYNDROME_BITS));
        }
    }
    return remainder_val & ((1 << SYNDROME_BITS) - 1);
}

unsigned int GolayCode::Hamming_weight(unsigned int a) {
    int k = 0;
    for(int i = 0; i < SYNDROME_BITS; i++) {
        k += (a >> i) & 1;
    }
    return k;
}

unsigned int GolayCode::cyclicShiftLeft(unsigned int code_word, int shifts) {
    for (int i = 0; i < shifts; i++) {
        unsigned int msb = (code_word >> (CODE_BITS - 1)) & 1;
        code_word = ((code_word << 1) & ((1 << CODE_BITS) - 1)) | msb;
    }
    return code_word;
}

unsigned int GolayCode::cyclicShiftRight(unsigned int code_word) {
    unsigned int lsb = code_word & 1;
    return (code_word >> 1) | (lsb << (CODE_BITS - 1));
}

unsigned int GolayCode::updateSyndrome(unsigned int old_syndrome) {
    if ((old_syndrome & 1) == 0) {
        return (old_syndrome >> 1);
    } else {
        unsigned int new_syndrome = old_syndrome ^ 0b110001110101;
        return new_syndrome >> 1;
    }
}

bool GolayCode::checkLowerBitsErrors(unsigned int syndrome, unsigned int& error_mask) {
    unsigned int weight = Hamming_weight(syndrome);
    if (weight <= 3) {
        error_mask = syndrome;
        return true;
    }
    return false;
}

bool GolayCode::checkErrorWithX16(unsigned int syndrome, unsigned int& error_mask) {
    unsigned int modified = syndrome ^ REMAINDER_X16;
    unsigned int weight = Hamming_weight(modified);
    if (weight <= 2) {
        error_mask = modified;
        return true;
    }
    return false;
}

bool GolayCode::checkErrorWithX17(unsigned int syndrome, unsigned int& error_mask) {
    unsigned int modified = syndrome ^ REMAINDER_X17;
    unsigned int weight = Hamming_weight(modified);
    
    if (weight <= 2) {
        error_mask = modified;
        return true;
    }
    return false;
}
unsigned int GolayCode::decode() {
    unsigned int current_word = received;
    unsigned int syndrome;
    unsigned int error_mask;
    int shift_count = 0;
    
    for (int attempt = 0; attempt < CODE_BITS; attempt++) {

        syndrome = remainder(current_word, GENERATOR_POLYNOMIAL);
       
        if (checkLowerBitsErrors(syndrome, error_mask)) {
            current_word ^= error_mask;
            if (shift_count > 0) {
                current_word = cyclicShiftLeft(current_word, shift_count);
            }
            return current_word >> SYNDROME_BITS & ((1 << INFO_BITS) - 1);
        }
    
        if (checkErrorWithX16(syndrome, error_mask)) {
            current_word ^= error_mask;
            current_word ^= (1 << 16); 
            if (shift_count > 0) {
                current_word = cyclicShiftLeft(current_word, shift_count);
            }
            return current_word >> SYNDROME_BITS & ((1 << INFO_BITS) - 1);
        }

        if (checkErrorWithX17(syndrome, error_mask)) {
            current_word ^= error_mask;
            current_word ^= (1 << 17);  
            if (shift_count > 0) {
                current_word = cyclicShiftLeft(current_word, shift_count);
            }
            return current_word >> SYNDROME_BITS & ((1 << INFO_BITS) - 1);
        }

        current_word = cyclicShiftRight(current_word);
        shift_count++;
    }
    return 0;
}
