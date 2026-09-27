#include "ratio_t.h"

#include <iostream>
#include <ostream>

static int32_t gcd(int32_t a, int32_t b) {
    while (b != 0) {
        const int32_t temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

static int32_t lcm(const int32_t a, const int32_t b) {
    return (a * b) / gcd(a, b);
}

void ratio_t::reduceRatio() {
    if (denominator_ == 0) {
        if (numerator_ == 0) {
            return;
        }
        numerator_ = numerator_ > 0 ? 1 : -1;
        return;
    }
    const int32_t k = gcd(denominator_, numerator_);
    numerator_ = numerator_ / k;
    denominator_ = denominator_ / k;


    if (denominator_ < 0) {
        denominator_ = -denominator_;
        numerator_ = -numerator_;
    }
}

ratio_t &ratio_t::operator*=(ratio_t const &rhs) {
    numerator_ *= rhs.numerator_;
    denominator_ *= rhs.denominator_;
    reduceRatio();
    return *this;
}

ratio_t &ratio_t::operator/=(ratio_t const &rhs) {
    numerator_ *= rhs.denominator_;
    denominator_ *= rhs.numerator_;
    reduceRatio();
    return *this;
}

ratio_t &ratio_t::operator+=(ratio_t const &rhs) {
    const int32_t common = lcm(denominator_, rhs.denominator_);

    numerator_ *= common / denominator_;
    denominator_ = common;
    const int32_t num_ = rhs.numerator_ * common / rhs.denominator_;
    numerator_ += num_;

    reduceRatio();
    return *this;
}

ratio_t &ratio_t::operator-=(ratio_t const &rhs) {
    const int32_t common = lcm(denominator_, rhs.denominator_);

    numerator_ *= common / denominator_;
    denominator_ = common;
    const int32_t num_ = rhs.numerator_ * common / rhs.denominator_;
    numerator_ -= num_;
    reduceRatio();
    return *this;
}
