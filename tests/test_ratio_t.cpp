#include "ratio_t.h"
#include <gtest/gtest.h>



// -----------------------------------------------------------------------------
// Constructors
// -----------------------------------------------------------------------------

TEST(RatioConstructorTest, DefaultConstructorCreatesZero)
{
  ratio_t ratio;

  EXPECT_EQ(ratio.get_numerator(), 0);
  EXPECT_EQ(ratio.get_denominator(), 1);
}


TEST(RatioConstructorTest, ConstructsFromNumeratorAndDenominator)
{
  ratio_t ratio(3, 4);

  EXPECT_EQ(ratio.get_numerator(), 3);
  EXPECT_EQ(ratio.get_denominator(), 4);
}


TEST(RatioConstructorTest, ReducesFraction)
{
  ratio_t ratio(6, 8);

  EXPECT_EQ(ratio.get_numerator(), 3);
  EXPECT_EQ(ratio.get_denominator(), 4);
}


TEST(RatioConstructorTest, KeepsDenominatorPositive)
{
  ratio_t ratio(3, -4);

  EXPECT_EQ(ratio.get_numerator(), -3);
  EXPECT_EQ(ratio.get_denominator(), 4);
}


TEST(RatioConstructorTest, HandlesBothNegativeNumbers)
{
  ratio_t ratio(-3, -4);

  EXPECT_EQ(ratio.get_numerator(), 3);
  EXPECT_EQ(ratio.get_denominator(), 4);
}


TEST(RatioConstructorTest, NormalizesZero)
{
  ratio_t ratio(0, 10);

  EXPECT_EQ(ratio.get_numerator(), 0);
  EXPECT_EQ(ratio.get_denominator(), 1);
}

// -----------------------------------------------------------------------------
// reduceRatio() behavior
// -----------------------------------------------------------------------------

TEST(RatioReduceTest, ReducesCommonFactor)
{
  ratio_t ratio(8, 12);

  EXPECT_EQ(ratio.get_numerator(), 2);
  EXPECT_EQ(ratio.get_denominator(), 3);
}


TEST(RatioReduceTest, ReducesLargeCommonFactor)
{
  ratio_t ratio(100, 250);

  EXPECT_EQ(ratio.get_numerator(), 2);
  EXPECT_EQ(ratio.get_denominator(), 5);
}


TEST(RatioReduceTest, DoesNotChangeAlreadyReducedFraction)
{
  ratio_t ratio(5, 7);

  EXPECT_EQ(ratio.get_numerator(), 5);
  EXPECT_EQ(ratio.get_denominator(), 7);
}


TEST(RatioReduceTest, MovesNegativeSignToNumerator)
{
  ratio_t ratio(3, -4);

  EXPECT_EQ(ratio.get_numerator(), -3);
  EXPECT_EQ(ratio.get_denominator(), 4);
}


TEST(RatioReduceTest, HandlesNegativeNumerator)
{
  ratio_t ratio(-2, 4);

  EXPECT_EQ(ratio.get_numerator(), -1);
  EXPECT_EQ(ratio.get_denominator(), 2);
}


TEST(RatioReduceTest, HandlesBothNegative)
{
  ratio_t ratio(-6, -8);

  EXPECT_EQ(ratio.get_numerator(), 3);
  EXPECT_EQ(ratio.get_denominator(), 4);
}


TEST(RatioReduceTest, NormalizesZeroNumerator)
{
  ratio_t ratio(0, 15);

  EXPECT_EQ(ratio.get_numerator(), 0);
  EXPECT_EQ(ratio.get_denominator(), 1);
}


TEST(RatioReduceTest, NormalizesZeroWithNegativeDenominator)
{
  ratio_t ratio(0, -15);

  EXPECT_EQ(ratio.get_numerator(), 0);
  EXPECT_EQ(ratio.get_denominator(), 1);
}


TEST(RatioReduceTest, NormalizesPositiveInfinity)
{
  ratio_t ratio(15, 0);

  EXPECT_EQ(ratio.get_numerator(), 1);
  EXPECT_EQ(ratio.get_denominator(), 0);
}


TEST(RatioReduceTest, NormalizesNegativeInfinity)
{
  ratio_t ratio(-15, 0);

  EXPECT_EQ(ratio.get_numerator(), -1);
  EXPECT_EQ(ratio.get_denominator(), 0);
}


TEST(RatioReduceTest, KeepsNaNRepresentation)
{
  ratio_t ratio(0, 0);

  EXPECT_EQ(ratio.get_numerator(), 0);
  EXPECT_EQ(ratio.get_denominator(), 0);
}

// -----------------------------------------------------------------------------
// Special values
// -----------------------------------------------------------------------------

TEST(RatioConstructorTest, PositiveInfinity)
{
  ratio_t ratio(5, 0);

  EXPECT_EQ(ratio.get_numerator(), 1);
  EXPECT_EQ(ratio.get_denominator(), 0);
}


TEST(RatioConstructorTest, NegativeInfinity)
{
  ratio_t ratio(-5, 0);

  EXPECT_EQ(ratio.get_numerator(), -1);
  EXPECT_EQ(ratio.get_denominator(), 0);
}


TEST(RatioConstructorTest, NaN)
{
  ratio_t ratio(0, 0);

  EXPECT_EQ(ratio.get_numerator(), 0);
  EXPECT_EQ(ratio.get_denominator(), 0);
}


// -----------------------------------------------------------------------------
// operator+=
// -----------------------------------------------------------------------------

TEST(RatioAdditionTest, AddsFractionsWithSameDenominator)
{
  ratio_t lhs(1, 4);
  ratio_t rhs(2, 4);

  lhs += rhs;

  EXPECT_EQ(lhs.get_numerator(), 3);
  EXPECT_EQ(lhs.get_denominator(), 4);
}


TEST(RatioAdditionTest, AddsFractionsWithDifferentDenominators)
{
  ratio_t lhs(1, 2);
  ratio_t rhs(1, 3);

  lhs += rhs;

  EXPECT_EQ(lhs.get_numerator(), 5);
  EXPECT_EQ(lhs.get_denominator(), 6);
}


TEST(RatioAdditionTest, AdditionReducesResult)
{
  ratio_t lhs(1, 4);
  ratio_t rhs(1, 4);

  lhs += rhs;

  EXPECT_EQ(lhs.get_numerator(), 1);
  EXPECT_EQ(lhs.get_denominator(), 2);
}


TEST(RatioAdditionTest, AddsNegativeFraction)
{
  ratio_t lhs(3, 4);
  ratio_t rhs(-1, 2);

  lhs += rhs;

  EXPECT_EQ(lhs.get_numerator(), 1);
  EXPECT_EQ(lhs.get_denominator(), 4);
}


TEST(RatioAdditionTest, ReturnsReferenceToLeftOperand)
{
  ratio_t lhs(1, 2);
  ratio_t rhs(1, 3);

  ratio_t& result = (lhs += rhs);

  EXPECT_EQ(&result, &lhs);
}


// -----------------------------------------------------------------------------
// operator-=
// -----------------------------------------------------------------------------

TEST(RatioSubtractionTest, SubtractsFractionsWithSameDenominator)
{
  ratio_t lhs(3, 4);
  ratio_t rhs(1, 4);

  lhs -= rhs;

  EXPECT_EQ(lhs.get_numerator(), 1);
  EXPECT_EQ(lhs.get_denominator(), 2);
}


TEST(RatioSubtractionTest, SubtractsFractionsWithDifferentDenominators)
{
  ratio_t lhs(3, 4);
  ratio_t rhs(1, 3);

  lhs -= rhs;

  EXPECT_EQ(lhs.get_numerator(), 5);
  EXPECT_EQ(lhs.get_denominator(), 12);
}


TEST(RatioSubtractionTest, CanProduceNegativeResult)
{
  ratio_t lhs(1, 4);
  ratio_t rhs(3, 4);

  lhs -= rhs;

  EXPECT_EQ(lhs.get_numerator(), -1);
  EXPECT_EQ(lhs.get_denominator(), 2);
}


TEST(RatioSubtractionTest, SubtractingItselfProducesZero)
{
  ratio_t lhs(5, 7);
  ratio_t rhs(5, 7);

  lhs -= rhs;

  EXPECT_EQ(lhs.get_numerator(), 0);
  EXPECT_EQ(lhs.get_denominator(), 1);
}


TEST(RatioSubtractionTest, ReturnsReferenceToLeftOperand)
{
  ratio_t lhs(1, 2);
  ratio_t rhs(1, 3);

  ratio_t& result = (lhs -= rhs);

  EXPECT_EQ(&result, &lhs);
}


// -----------------------------------------------------------------------------
// operator*=
// -----------------------------------------------------------------------------

TEST(RatioMultiplicationTest, MultipliesFractions)
{
  ratio_t lhs(2, 3);
  ratio_t rhs(3, 4);

  lhs *= rhs;

  EXPECT_EQ(lhs.get_numerator(), 1);
  EXPECT_EQ(lhs.get_denominator(), 2);
}


TEST(RatioMultiplicationTest, MultipliesByNegativeFraction)
{
  ratio_t lhs(2, 3);
  ratio_t rhs(-3, 4);

  lhs *= rhs;

  EXPECT_EQ(lhs.get_numerator(), -1);
  EXPECT_EQ(lhs.get_denominator(), 2);
}


TEST(RatioMultiplicationTest, MultipliesByZero)
{
  ratio_t lhs(7, 9);
  ratio_t rhs(0, 1);

  lhs *= rhs;

  EXPECT_EQ(lhs.get_numerator(), 0);
  EXPECT_EQ(lhs.get_denominator(), 1);
}


TEST(RatioMultiplicationTest, ReturnsReferenceToLeftOperand)
{
  ratio_t lhs(2, 3);
  ratio_t rhs(3, 4);

  ratio_t& result = (lhs *= rhs);

  EXPECT_EQ(&result, &lhs);
}


// -----------------------------------------------------------------------------
// operator/=
// -----------------------------------------------------------------------------

TEST(RatioDivisionTest, DividesFractions)
{
  ratio_t lhs(2, 3);
  ratio_t rhs(4, 5);

  lhs /= rhs;

  EXPECT_EQ(lhs.get_numerator(), 5);
  EXPECT_EQ(lhs.get_denominator(), 6);
}


TEST(RatioDivisionTest, DivisionReducesResult)
{
  ratio_t lhs(2, 3);
  ratio_t rhs(4, 3);

  lhs /= rhs;

  EXPECT_EQ(lhs.get_numerator(), 1);
  EXPECT_EQ(lhs.get_denominator(), 2);
}


TEST(RatioDivisionTest, DividesByNegativeFraction)
{
  ratio_t lhs(2, 3);
  ratio_t rhs(-4, 5);

  lhs /= rhs;

  EXPECT_EQ(lhs.get_numerator(), -5);
  EXPECT_EQ(lhs.get_denominator(), 6);
}


TEST(RatioDivisionTest, DivisionByZeroProducesInfinity)
{
  ratio_t lhs(3, 4);
  ratio_t rhs(0, 1);

  lhs /= rhs;

  EXPECT_EQ(lhs.get_numerator(), 1);
  EXPECT_EQ(lhs.get_denominator(), 0);
}


TEST(RatioDivisionTest, ReturnsReferenceToLeftOperand)
{
  ratio_t lhs(2, 3);
  ratio_t rhs(4, 5);

  ratio_t& result = (lhs /= rhs);

  EXPECT_EQ(&result, &lhs);
}


// -----------------------------------------------------------------------------
// Chained compound operators
// -----------------------------------------------------------------------------

TEST(RatioCompoundOperatorTest, CanChainAddition)
{
  ratio_t lhs(1, 4);
  ratio_t rhs1(1, 4);
  ratio_t rhs2(1, 2);

  (lhs += rhs1) += rhs2;

  EXPECT_EQ(lhs.get_numerator(), 1);
  EXPECT_EQ(lhs.get_denominator(), 1);
}

