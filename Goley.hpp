#ifndef GOLAY_CODE_HPP
#define GOLAY_CODE_HPP

#include <cstdint>
#include <bitset>
#include <iostream>

class GolayCode {
public:
    static const uint32_t GENERATOR_POLYNOMIAL = 0b110001110101;
    
    static const uint32_t REMAINDER_X17 = 0b11011001100;   
    static const uint32_t REMAINDER_X16 = 0b01101100110;   

    static const int INFO_BITS = 12; 
    static const int CODE_BITS = 23; 
    static const int SYNDROME_BITS = 11;   

private:
    uint32_t message;       
    uint32_t encoded;        
    uint32_t received;

public:
    explicit GolayCode(uint32_t msg = 0);
    
    void setMessage(uint32_t msg);
    uint32_t getMessage() const;
    uint32_t getEncoded() const;
    uint32_t getReceived() const;
    void setReceived(uint32_t rec);
    
    void introduceErrors(uint32_t error_mask);
    void encode();
    
    static uint32_t multiplyPolynomials(uint32_t a, uint32_t b);
    static uint32_t remainder(uint32_t a, uint32_t b);
    static uint32_t divide(uint32_t a, uint32_t b);
    static int Hamming_weight(uint32_t a);
    static uint32_t cyclicShiftRight(uint32_t code_word);
    static uint32_t cyclicShiftLeft(uint32_t code_word);
    static uint32_t updateSyndrome(uint32_t old_syndrome);
    
    uint32_t decode();
    uint32_t decodeVerbose();
};

#endif
