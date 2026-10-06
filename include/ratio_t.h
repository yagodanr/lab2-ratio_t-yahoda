#pragma once
#ifndef TEMPLATE_RATIO_T_H
#define TEMPLATE_RATIO_T_H
#include <cstdint>

class ratio_t {
public:
    ratio_t(): numerator_(0), denominator_(1) {};
    ratio_t(double ratio); // not using `explicit` keyword is intended
    ratio_t(int32_t numerator, int32_t denominator): numerator_(numerator), denominator_(denominator) {
        reduceRatio();
    };
    ratio_t& operator+=(ratio_t const& rhs);
    ratio_t& operator-=(ratio_t const& rhs);
    ratio_t& operator*=(ratio_t const& rhs);
    ratio_t& operator/=(ratio_t const& rhs);

    [[nodiscard]] inline int32_t get_numerator() const {
        return numerator_;
    }
    [[nodiscard]] inline int32_t get_denominator() const {
        return denominator_;
    }
private:
    int32_t numerator_;
    int32_t denominator_;
    void reduceRatio();
};

ratio_t operator+(ratio_t lhs, ratio_t const& rhs);
ratio_t operator-(ratio_t lhs, ratio_t const& rhs);
ratio_t operator*(ratio_t lhs, ratio_t const& rhs);
ratio_t operator/(ratio_t lhs, ratio_t const& rhs);


bool operator==(ratio_t const& lhs, ratio_t const& rhs);

ratio_t abs(ratio_t const& rhs);
ratio_t pow(ratio_t const& rhs, uint32_t const& power);
ratio_t floor(ratio_t const& rhs);
ratio_t ceil(ratio_t const& rhs);



#endif //TEMPLATE_RATIO_T_H
