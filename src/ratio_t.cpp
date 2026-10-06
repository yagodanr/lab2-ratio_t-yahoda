#include "ratio_t.h"

#include <iostream>
#include <cmath>
#include <cstdint>
#include <limits>
#if defined(ENABLE_SIMD) && defined(__SSE4_1__)
#include <immintrin.h>
#endif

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

ratio_t::ratio_t(double ratio) {
    if (std::isnan(ratio)) {
        numerator_ = 0;
        denominator_ = 0;
        return;
    }

    if (std::isinf(ratio)) {
        numerator_ = std::signbit(ratio) ? -1 : 1;
        denominator_ = 0;
        return;
    }

    if (ratio == 0.0) {
        numerator_ = 0;
        denominator_ = 1;
        return;
    }

    constexpr int64_t kMaxValue = std::numeric_limits<int32_t>::max();
    constexpr int64_t kMaxDenominator = 1'000'000;

    const bool negative = ratio < 0.0;
    double value = std::abs(ratio);

    // Continued fraction convergents:
    //
    // p[-2] = 0, p[-1] = 1
    // q[-2] = 1, q[-1] = 0
    int64_t previous_numerator = 0;
    int64_t numerator = 1;

    int64_t previous_denominator = 1;
    int64_t denominator = 0;

    while (true) {
        const auto integer_part = static_cast<int64_t>(std::floor(value));

        if (integer_part > kMaxValue) {
            break;
        }

        const int64_t next_numerator =
            integer_part * numerator + previous_numerator;
        const int64_t next_denominator =
            integer_part * denominator + previous_denominator;

        if (next_numerator > kMaxValue ||
            next_denominator > kMaxDenominator) {
            break;
        }



        previous_numerator = numerator;
        numerator = next_numerator;

        previous_denominator = denominator;
        denominator = next_denominator;

        const double fractional_part = value - integer_part;

        if (fractional_part <
            std::numeric_limits<double>::epsilon()) {
            break;
            }

        value = 1.0 / fractional_part;
    }

    if (denominator == 0) {
        throw std::overflow_error("ratio_t: double is out of int32_t range");
    }

    numerator_ = static_cast<int32_t>(
        negative ? -numerator : numerator);
    denominator_ = static_cast<int32_t>(denominator);

    reduceRatio();

}


ratio_t& ratio_t::operator*=(ratio_t const& rhs)
{
#if defined(ENABLE_SIMD) && defined(__SSE4_1__)

    const __m128i lhs_values = _mm_set_epi32(
        0,
        0,
        denominator_,
        numerator_
    );

    const __m128i rhs_values = _mm_set_epi32(
        0,
        0,
        rhs.denominator_,
        rhs.numerator_
    );

    const __m128i result =
        _mm_mullo_epi32(lhs_values, rhs_values);

    numerator_ = _mm_extract_epi32(result, 0);
    denominator_ = _mm_extract_epi32(result, 1);

#else

    numerator_ *= rhs.numerator_;
    denominator_ *= rhs.denominator_;

#endif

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


ratio_t operator+(ratio_t lhs, ratio_t const &rhs) {
    lhs += rhs;
    return lhs;
}


ratio_t operator-(ratio_t lhs, ratio_t const &rhs) {
    lhs -= rhs;
    return lhs;
}

ratio_t operator*(ratio_t lhs, ratio_t const &rhs) {
    lhs *= rhs;
    return lhs;
}

ratio_t operator/(ratio_t lhs, ratio_t const &rhs) {
    lhs /= rhs;
    return lhs;
}

bool operator==(ratio_t const &lhs, ratio_t const &rhs) {
    return lhs.get_numerator() == rhs.get_numerator() && lhs.get_denominator() == rhs.get_denominator();
}


ratio_t abs(ratio_t const& rhs)
{
    return {
        std::abs(rhs.get_numerator()),
        rhs.get_denominator()
    };
}


ratio_t pow(ratio_t const& rhs, uint32_t const& power)
{
    int32_t numerator = rhs.get_numerator();
    int32_t denominator = rhs.get_denominator();
    return {
        static_cast<int32_t>(std::pow(numerator, power)),
        static_cast<int32_t>(std::pow(denominator, power))
    };
}


ratio_t floor(ratio_t const& ratio)
{
    const std::int32_t numerator = ratio.get_numerator();
    const std::int32_t denominator = ratio.get_denominator();

    std::int32_t quotient = numerator / denominator;
    const std::int32_t remainder = numerator % denominator;

    if (remainder != 0 && numerator < 0) {
        --quotient;
    }

    return {quotient, 1};
}


ratio_t ceil(ratio_t const& ratio)
{
    const std::int32_t numerator = ratio.get_numerator();
    const std::int32_t denominator = ratio.get_denominator();

    std::int32_t quotient = numerator / denominator;
    const std::int32_t remainder = numerator % denominator;

    if (remainder != 0 && numerator > 0) {
        ++quotient;
    }

    return {quotient, 1};
}