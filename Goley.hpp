#ifndef GOLAY_CODE_HPP
#define GOLAY_CODE_HPP

class GolayCode {
public:
    static const unsigned int GENERATOR_POLYNOMIAL = 0b110001110101;
    static const unsigned int REMAINDER_X17 = 0b110110011100; 
    static const unsigned int REMAINDER_X16 = 0b011011001110; 

    static const int INFO_BITS = 12; 
    static const int CODE_BITS = 23; 
    static const int SYNDROME_BITS = 11;   

    unsigned int message;       
    unsigned int encoded;        
    unsigned int received;

public:
    explicit GolayCode(unsigned int msg);

    void setMessage(unsigned int msg);
    unsigned int getMessage() const;
    unsigned int getEncoded() const;
    unsigned int getReceived() const;

    void introduceErrors(unsigned int error_mask);

    void encode();

    static unsigned int multiplyPolynomials(unsigned int a, unsigned int b);
    static unsigned int remainder(unsigned int a, unsigned int b);
    static unsigned int Hamming_weight(unsigned int a);
    static unsigned int cyclicShiftRight(unsigned int code_word);
    static unsigned int cyclicShiftLeft(unsigned int code_word, int shifts);
    static unsigned int updateSyndrome(unsigned int old_syndrome);
    static bool checkLowerBitsErrors(unsigned int syndrome, unsigned int& error_mask);
    static bool checkErrorWithX16(unsigned int syndrome, unsigned int& error_mask);
    static bool checkErrorWithX17(unsigned int syndrome, unsigned int& error_mask);

    unsigned int decode();
};

#endif
