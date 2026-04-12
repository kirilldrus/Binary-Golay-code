#include <iostream>
#include <bitset>
#include <iomanip>
#include "Goley.hpp"


void testExampleFromPDF() {
    std::cout << "ТЕСТ 1: Пример из pdf" << std::endl;
    
    uint32_t message = 0b100110011001;
    std::cout << "Исходное сообщение: " << std::bitset<12>(message) << std::endl;
    
    GolayCode code(message);
    
    std::cout << "Правильное кодовое слово: " << std::bitset<23>(code.getEncoded()) << std::endl;
    std::cout << "Ожидаемый результат: 11010010100111100001101" << std::endl;
    
    code.setReceived(0b10010011100111110001101);
    
    std::cout << "Принятое слово с ошибками: " << std::bitset<23>(code.getReceived()) << std::endl;
    std::cout << std::endl;
    
    uint32_t decoded = code.decodeVerbose();
    
    std::cout << std::endl;
    std::cout << "РЕЗУЛЬТАТ:" << std::endl;
    std::cout << "Декодированное сообщение: " << std::bitset<12>(decoded) << std::endl;
    std::cout << "Ожидаемое сообщение: " << std::bitset<12>(message) << std::endl;
    
    if (decoded == message) {
        std::cout << "✓ ТЕСТ ПРОЙДЕН УСПЕШНО!" << std::endl;
    } else {
        std::cout << "✗ ТЕСТ НЕ ПРОЙДЕН!" << std::endl;
    }
    std::cout << std::endl;
}

void testNoErrors() {
    std::cout << "ТЕСТ 2: Передача без ошибок" << std::endl;
    
    uint32_t message = 0b101010101010;
    GolayCode code(message);
    
    std::cout << "Сообщение: " << std::bitset<12>(message) << std::endl;
    std::cout << "Кодовое слово: " << std::bitset<23>(code.getEncoded()) << std::endl;
    std::cout << "Принятое слово:" << std::bitset<23>(code.getReceived()) << std::endl;
    
    uint32_t decoded = code.decode();
    
    std::cout << "Декодировано: " << std::bitset<12>(decoded) << std::endl;
    std::cout << (decoded == message ? "✓ УСПЕХ" : "✗ ОШИБКА") << std::endl;
    std::cout << std::endl;
}

void testOneError() {
    std::cout << "ТЕСТ 3: Одна ошибка" << std::endl;
    
    uint32_t message = 0b111100001111;
    GolayCode code(message);
    
    uint32_t error = 1 << 5;
    code.introduceErrors(error);
    
    std::cout << "Сообщение: " << std::bitset<12>(message) << std::endl;
    std::cout << "Кодовое слово: " << std::bitset<23>(code.getEncoded()) << std::endl;
    std::cout << "Ошибка: " << std::bitset<23>(error) << std::endl;
    std::cout << "Принятое слово: " << std::bitset<23>(code.getReceived()) << std::endl;
    
    uint32_t decoded = code.decode();
    
    std::cout << "Декодировано:   " << std::bitset<12>(decoded) << std::endl;
    std::cout << (decoded == message ? "✓ УСПЕХ" : "✗ ОШИБКА") << std::endl;
    std::cout << std::endl;
}

void testTwoErrors() {
    std::cout << "ТЕСТ 4: Две ошибки" << std::endl;
    
    uint32_t message = 0b000011110000;
    GolayCode code(message);
    
    uint32_t error = (1 << 3) | (1 << 15);
    code.introduceErrors(error);
    
    std::cout << "Сообщение: " << std::bitset<12>(message) << std::endl;
    std::cout << "Кодовое слово: " << std::bitset<23>(code.getEncoded()) << std::endl;
    std::cout << "Ошибки: " << std::bitset<23>(error) << " (вес " << GolayCode::Hamming_weight(error) << ")" << std::endl;
    std::cout << "Принятое слово: " << std::bitset<23>(code.getReceived()) << std::endl;
    
    uint32_t decoded = code.decode();
    
    std::cout << "Декодировано:   " << std::bitset<12>(decoded) << std::endl;
    std::cout << (decoded == message ? "✓ УСПЕХ" : "✗ ОШИБКА") << std::endl;
    std::cout << std::endl;
}

void testThreeErrors() {
    std::cout << "ТЕСТ 5: Три ошибки" << std::endl;
   
    uint32_t message = 0b010101010101;
    GolayCode code(message);
    
    // Вносим три ошибки
    uint32_t error = (1 << 0) | (1 << 11) | (1 << 22);
    code.introduceErrors(error);
    
    std::cout << "Сообщение: " << std::bitset<12>(message) << std::endl;
    std::cout << "Кодовое слово: " << std::bitset<23>(code.getEncoded()) << std::endl;
    std::cout << "Ошибки: " << std::bitset<23>(error) << " (вес " << GolayCode::Hamming_weight(error) << ")" << std::endl;
    std::cout << "Принятое слово: " << std::bitset<23>(code.getReceived()) << std::endl;
    
    uint32_t decoded = code.decodeVerbose();
    
    std::cout << "Декодировано: " << std::bitset<12>(decoded) << std::endl;
    std::cout << (decoded == message ? "✓ УСПЕХ" : "✗ ОШИБКА") << std::endl;
    std::cout << std::endl;
}

void testRandomMessages() {
    std::cout << "ТЕСТ 6: Проверка всех возможных ошибок веса 1-3" << std::endl;
    
    uint32_t messages[] = {
        0b000000000000,
        0b111111111111,
        0b101010101010,
        0b010101010101,
        0b110011001100,
        0b001100110011,
        0b100000000001,
        0b011111111110
    };
    
    int totalTests = 0;
    int passedTests = 0;
    
    for (uint32_t msg : messages) {
        GolayCode code(msg);
        uint32_t cleanEncoded = code.getEncoded();
        for (int i = 0; i < 23; i += 1) {
            for (int j = 0; j < 23; j += 1) {
                for (int k = 0; k < 23; k += 1) {
                    uint32_t error = (1 << i) | (1 << j) | (1 << k);
                    code.setReceived(cleanEncoded ^ error);
                    uint32_t decoded = code.decode();
                    totalTests++;
                    if (decoded == msg) passedTests++;
                }
            }
        }
    }
    
    std::cout << "Всего тестов: " << totalTests << std::endl;
    std::cout << "Успешно: " << passedTests << std::endl;
    std::cout << "Процент успеха: " << (100.0 * passedTests / totalTests) << "%" << std::endl;
    
    if (passedTests == totalTests) {
        std::cout << "✓ ВСЕ ТЕСТЫ ПРОЙДЕНЫ!" << std::endl;
    } else {
        std::cout << "✗ Некоторые тесты не пройдены" << std::endl;
    }
    std::cout << std::endl;
}

int main() {
    
    testExampleFromPDF();
    testNoErrors();
    testOneError();
    testTwoErrors();
    testThreeErrors();
    testRandomMessages();
    
    return 0;
}
