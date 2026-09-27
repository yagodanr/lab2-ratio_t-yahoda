#pragma once
#ifndef TEMPLATE_RATIO_T_H
#define TEMPLATE_RATIO_T_H
#include <cstdint>

class ratio_t {
public:
    ratio_t(): numerator_(0), denominator_(1) {};
    ratio_t(double ratio); // not using `explicit` keyword is intended
    ratio_t(int32_t numerator, int32_t denominator): numerator_(numerator), denominator_(denominator) {};
    ratio_t& operator+=(ratio_t const& rhs);
    ratio_t& operator-=(ratio_t const& rhs);
    ratio_t& operator*=(ratio_t const& rhs);
    ratio_t& operator/=(ratio_t const& rhs);
private:
    int32_t numerator_;
    int32_t denominator_;
};

ratio_t operator+(ratio_t const& lhs, ratio_t const& rhs);
ratio_t operator-(ratio_t const& lhs, ratio_t const& rhs);
ratio_t operator*(ratio_t const& lhs, ratio_t const& rhs);
ratio_t operator/(ratio_t const& lhs, ratio_t const& rhs);

#endif //TEMPLATE_RATIO_T_H
