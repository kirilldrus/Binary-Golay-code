#include "Goley.hpp"
#include <iostream>
#include <iomanip>

GolayCode::GolayCode(uint32_t msg) : message(msg & ((1 << INFO_BITS) - 1)), encoded(0), received(0) {
    encode();
}

void GolayCode::setMessage(uint32_t msg) {
    message = msg & ((1 << INFO_BITS) - 1);
    encode();  
}

uint32_t GolayCode::getMessage() const {
    return message;
}

uint32_t GolayCode::getEncoded() const {
    return encoded;
}

uint32_t GolayCode::getReceived() const {
    return received;
}

void GolayCode::setReceived(uint32_t rec) {
    received = rec & ((1 << CODE_BITS) - 1);
}

void GolayCode::introduceErrors(uint32_t error_mask) {
    error_mask &= ((1 << CODE_BITS) - 1);
    received = encoded ^ error_mask;  
}

void GolayCode::encode() {
    encoded = multiplyPolynomials(message, GENERATOR_POLYNOMIAL);
    received = encoded;
}

uint32_t GolayCode::multiplyPolynomials(uint32_t a, uint32_t b) {
    uint32_t result = 0;
    for (int i = 0; i < INFO_BITS; i++) {
        if (a & (1 << i)) {
            result ^= (b << i);
        }
    }
    return result & ((1 << CODE_BITS) - 1);
}

uint32_t GolayCode::remainder(uint32_t a, uint32_t b) {
    uint32_t remainder_val = a;
    const int divisor_degree = 11;
    for (int i = CODE_BITS - 1; i >= divisor_degree; i--) {
        if (remainder_val & (1 << i)) {
            remainder_val ^= (b << (i - divisor_degree));
        }
    }
    return remainder_val & ((1 << SYNDROME_BITS) - 1);
}

uint32_t GolayCode::divide(uint32_t a, uint32_t b) {
    uint32_t quotient = 0;
    uint32_t remainder_val = a;
    const int divisor_degree = 11;
    for (int i = CODE_BITS - 1; i >= divisor_degree; i--) {
        if (remainder_val & (1 << i)) {
            remainder_val ^= (b << (i - divisor_degree));
            quotient ^= (1 << (i - divisor_degree));
        }
    }
    return quotient & ((1 << INFO_BITS) - 1);
}

int GolayCode::Hamming_weight(uint32_t a) {
    int k = 0;
    for (int i = 0; i < 23; i++) {
        k += (a >> i) & 1;
    }
    return k;
}

uint32_t GolayCode::cyclicShiftRight(uint32_t code_word) {
    uint32_t lsb = code_word & 1;
    return (code_word >> 1) | (lsb << (CODE_BITS - 1));
}

uint32_t GolayCode::cyclicShiftLeft(uint32_t code_word) {
    uint32_t msb = (code_word >> (CODE_BITS - 1)) & 1;
    return ((code_word << 1) & ((1 << CODE_BITS) - 1)) | msb;
}

uint32_t GolayCode::updateSyndrome(uint32_t old_syndrome) {
    if ((old_syndrome & 1) == 0) {
        uint32_t lsb = old_syndrome & 1;
        return (old_syndrome >> 1) | (lsb << (SYNDROME_BITS - 1));
    } else {
        return (old_syndrome ^ GENERATOR_POLYNOMIAL) >> 1;
    }
}

uint32_t GolayCode::decode() {
    uint32_t current_word = received;
    uint32_t syndrome;
    int shift_count = 0;
    
    syndrome = remainder(current_word, GENERATOR_POLYNOMIAL);
    
    for (int attempt = 0; attempt < CODE_BITS; attempt++) {
        if (Hamming_weight(syndrome) <= 3) {
            current_word ^= syndrome;
            for (int i = 0; i < shift_count; i++) {
                current_word = cyclicShiftLeft(current_word);
            }
            return divide(current_word, GENERATOR_POLYNOMIAL);
        }
        
        uint32_t mod_syndrome17 = syndrome ^ REMAINDER_X17;
        if (Hamming_weight(mod_syndrome17) <= 2) {
            current_word ^= mod_syndrome17;
            current_word ^= (1 << 17);
            for (int i = 0; i < shift_count; i++) {
                current_word = cyclicShiftLeft(current_word);
            }
            return divide(current_word, GENERATOR_POLYNOMIAL);
        }
        
        uint32_t mod_syndrome16 = syndrome ^ REMAINDER_X16;
        if (Hamming_weight(mod_syndrome16) <= 2) {
            current_word ^= mod_syndrome16;
            current_word ^= (1 << 16);
            for (int i = 0; i < shift_count; i++) {
                current_word = cyclicShiftLeft(current_word);
            }
            return divide(current_word, GENERATOR_POLYNOMIAL);
        }
        
        current_word = cyclicShiftRight(current_word);
        syndrome = updateSyndrome(syndrome);
        shift_count++;
    }
    
    return 0;
}

uint32_t GolayCode::decodeVerbose() {
    uint32_t current_word = received;
    uint32_t syndrome;
    int shift_count = 0;
    
    std::cout << "=== НАЧАЛО ДЕКОДИРОВАНИЯ ===" << std::endl;
    std::cout << "Принятое слово: " << std::bitset<23>(received) << std::endl;
    
    syndrome = remainder(current_word, GENERATOR_POLYNOMIAL);
    
    std::cout << "Начальный синдром: " << std::bitset<11>(syndrome) 
              << " (вес " << Hamming_weight(syndrome) << ")" << std::endl;
    std::cout << std::endl;
    
    for (int attempt = 0; attempt < CODE_BITS; attempt++) {
        std::cout << "===== Шаг " << attempt << " =====" << std::endl;
        std::cout << "Текущее слово: " << std::bitset<23>(current_word) << std::endl;
        std::cout << "Синдром: " << std::bitset<11>(syndrome) 
                  << " (вес " << Hamming_weight(syndrome) << ")" << std::endl;
        
        if (Hamming_weight(syndrome) <= 3) {
            std::cout << "✓ Найдены ошибки в младших 11 битах!" << std::endl;
            std::cout << "  Маска ошибок: " << std::bitset<11>(syndrome) << std::endl;
            
            current_word ^= syndrome;
            
            if (shift_count > 0) {
                std::cout << "  Обратный сдвиг на " << shift_count << " позиций влево" << std::endl;
                for (int i = 0; i < shift_count; i++) {
                    current_word = cyclicShiftLeft(current_word);
                }
            }
            
            std::cout << "  Исправленное слово: " << std::bitset<23>(current_word) << std::endl;
            uint32_t check = remainder(current_word, GENERATOR_POLYNOMIAL);
            std::cout << "  Проверка (остаток): " << std::bitset<11>(check) << std::endl;
            
            uint32_t result = divide(current_word, GENERATOR_POLYNOMIAL);
            std::cout << "  Декодированное сообщение: " << std::bitset<12>(result) << std::endl;
            return result;
        }
        
        uint32_t mod_syndrome17 = syndrome ^ REMAINDER_X17;
        int weight17 = Hamming_weight(mod_syndrome17);
        std::cout << "Синдром с x^17: " << std::bitset<11>(mod_syndrome17) 
                  << " (вес " << weight17 << ")" << std::endl;
        
        if (weight17 <= 2) {
            std::cout << "✓ Найдена ошибка в 18-м бите (x^17) и младших 11 битах!" << std::endl;
            std::cout << "  Маска ошибок: " << std::bitset<11>(mod_syndrome17) << std::endl;
            
            current_word ^= mod_syndrome17;
            current_word ^= (1 << 17);
            
            if (shift_count > 0) {
                std::cout << "  Обратный сдвиг на " << shift_count << " позиций влево" << std::endl;
                for (int i = 0; i < shift_count; i++) {
                    current_word = cyclicShiftLeft(current_word);
                }
            }
            
            std::cout << "  Исправленное слово: " << std::bitset<23>(current_word) << std::endl;
            uint32_t check = remainder(current_word, GENERATOR_POLYNOMIAL);
            std::cout << "  Проверка (остаток): " << std::bitset<11>(check) << std::endl;
            
            uint32_t result = divide(current_word, GENERATOR_POLYNOMIAL);
            std::cout << "  Декодированное сообщение: " << std::bitset<12>(result) << std::endl;
            return result;
        }
        
        uint32_t mod_syndrome16 = syndrome ^ REMAINDER_X16;
        int weight16 = Hamming_weight(mod_syndrome16);
        std::cout << "Синдром с x^16: " << std::bitset<11>(mod_syndrome16) 
                  << " (вес " << weight16 << ")" << std::endl;
        
        if (weight16 <= 2) {
            std::cout << "✓ Найдена ошибка в 17-м бите (x^16) и младших 11 битах!" << std::endl;
            std::cout << "  Маска ошибок: " << std::bitset<11>(mod_syndrome16) << std::endl;
            
            current_word ^= mod_syndrome16;
            current_word ^= (1 << 16);
            
            if (shift_count > 0) {
                std::cout << "  Обратный сдвиг на " << shift_count << " позиций влево" << std::endl;
                for (int i = 0; i < shift_count; i++) {
                    current_word = cyclicShiftLeft(current_word);
                }
            }
            
            std::cout << "  Исправленное слово: " << std::bitset<23>(current_word) << std::endl;
            uint32_t check = remainder(current_word, GENERATOR_POLYNOMIAL);
            std::cout << "  Проверка (остаток): " << std::bitset<11>(check) << std::endl;
            
            uint32_t result = divide(current_word, GENERATOR_POLYNOMIAL);
            std::cout << "  Декодированное сообщение: " << std::bitset<12>(result) << std::endl;
            return result;
        }
        
        std::cout << "✗ Ошибки не найдены" << std::endl;
        std::cout << "  Сдвигаем слово вправо и обновляем синдром" << std::endl;
        std::cout << std::endl;
        
        current_word = cyclicShiftRight(current_word);
        syndrome = updateSyndrome(syndrome);
        shift_count++;
    }
    
    std::cout << "=== НЕ УДАЛОСЬ ДЕКОДИРОВАТЬ ===" << std::endl;
    return 0;
}
