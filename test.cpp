#include <gtest/gtest.h>
#include "ordinal.hpp"
#include "fibonaccigenerator.hpp"
#include "appendgenerator.hpp"
#include "concatgenerator.hpp"
#include "lazysequence.hpp"
#include "exceptions.hpp"

TEST(OrdinalTest, DefaultConstructor) {
    Ordinal o;
    EXPECT_EQ(o.GetOmegaPart(), 0);
    EXPECT_EQ(o.GetFinitePart(), 0);
    EXPECT_FALSE(o.IsInfinite());
}

TEST(OrdinalTest, ConstructorWithValue) {
    Ordinal o(5);
    EXPECT_EQ(o.GetOmegaPart(), 0);
    EXPECT_EQ(o.GetFinitePart(), 5);
    EXPECT_FALSE(o.IsInfinite());
}

TEST(OrdinalTest, ConstructorOmegaFinite) {
    Ordinal o(2, 3);
    EXPECT_EQ(o.GetOmegaPart(), 2);
    EXPECT_EQ(o.GetFinitePart(), 3);
    EXPECT_TRUE(o.IsInfinite());
}

TEST(OrdinalTest, Infinity) {
    Ordinal inf = Ordinal::Infinity();
    EXPECT_EQ(inf.GetOmegaPart(), 1);
    EXPECT_EQ(inf.GetFinitePart(), 0);
    EXPECT_TRUE(inf.IsInfinite());
}

TEST(OrdinalTest, IsInfinite) {
    Ordinal o1(0, 10);
    EXPECT_FALSE(o1.IsInfinite());
    Ordinal o2(1, 0);
    EXPECT_TRUE(o2.IsInfinite());
    Ordinal o3(2, 5);
    EXPECT_TRUE(o3.IsInfinite());
}

TEST(OrdinalTest, ComparisonOperators) {
    Ordinal a(5);
    Ordinal b(5);
    Ordinal c(6);
    Ordinal d(1, 0);
    Ordinal e(1, 2);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a < c);
    EXPECT_TRUE(c > a);
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(c >= a);
    EXPECT_TRUE(a < d);
    EXPECT_TRUE(d < e);
    EXPECT_TRUE(e < Ordinal(2, 0));
}

TEST(OrdinalTest, Addition) {
    Ordinal a(5);
    Ordinal b(3);
    Ordinal omega = Ordinal::Infinity();

    Ordinal sum1 = a + b;
    EXPECT_EQ(sum1.GetOmegaPart(), 0);
    EXPECT_EQ(sum1.GetFinitePart(), 8);

    Ordinal sum2 = a + omega;
    EXPECT_EQ(sum2.GetOmegaPart(), 1);
    EXPECT_EQ(sum2.GetFinitePart(), 0);

    Ordinal sum3 = omega + a;
    EXPECT_EQ(sum3.GetOmegaPart(), 1);
    EXPECT_EQ(sum3.GetFinitePart(), 5);

    Ordinal sum4 = omega + omega;
    EXPECT_EQ(sum4.GetOmegaPart(), 2);
    EXPECT_EQ(sum4.GetFinitePart(), 0);
}

TEST(OrdinalTest, Next) {
    Ordinal o(0, 5);
    Ordinal next = o.Next();
    EXPECT_EQ(next.GetFinitePart(), 6);
    EXPECT_EQ(next.GetOmegaPart(), 0);

    Ordinal o2(1, 2);
    Ordinal next2 = o2.Next();
    EXPECT_EQ(next2.GetOmegaPart(), 1);
    EXPECT_EQ(next2.GetFinitePart(), 3);
}

TEST(OrdinalTest, NegativeValuesThrow) {
    EXPECT_THROW(Ordinal(-1), BadCapacity);
    EXPECT_THROW(Ordinal(-1, 0), BadCapacity);
    EXPECT_THROW(Ordinal(1, -1), BadCapacity);
}

TEST(FibonacciGeneratorTest, GetFirstNumbers) {
    FibonacciGenerator<int> fib(10);
    EXPECT_EQ(fib.Get(0), 1);
    EXPECT_EQ(fib.Get(1), 1);
    EXPECT_EQ(fib.Get(2), 2);
    EXPECT_EQ(fib.Get(3), 3);
    EXPECT_EQ(fib.Get(4), 5);
    EXPECT_EQ(fib.Get(5), 8);
    EXPECT_EQ(fib.Get(6), 13);
    EXPECT_EQ(fib.Get(7), 21);
    EXPECT_EQ(fib.Get(8), 34);
    EXPECT_EQ(fib.Get(9), 55);
}

TEST(FibonacciGeneratorTest, NegativeIndexThrows) {
    FibonacciGenerator<int> fib(10);
    EXPECT_THROW(fib.Get(-1), IndexOutOfRange);
}

TEST(FibonacciGeneratorTest, MaterializedCount) {
    FibonacciGenerator<int> fib(10);
    EXPECT_EQ(fib.materializedCount(), 0);
    fib.Get(5);
    EXPECT_EQ(fib.materializedCount(), 6);
    fib.Get(3);
    EXPECT_EQ(fib.materializedCount(), 6);
    fib.Get(10);
    EXPECT_EQ(fib.materializedCount(), 11);
}

TEST(FibonacciGeneratorTest, CacheEviction) {
    FibonacciGenerator<int> fib(3);
    for (int i = 0; i <= 10; ++i) {
        fib.Get(i);
    }
    EXPECT_THROW(fib.Get(0), IndexOutOfRange);
    EXPECT_NO_THROW(fib.Get(8));
    EXPECT_NO_THROW(fib.Get(9));
    EXPECT_NO_THROW(fib.Get(10));
}

TEST(FibonacciGeneratorTest, GetOrdinalFinite) {
    FibonacciGenerator<int> fib(10);
    Ordinal idx(5);
    const int& val = fib.Get(idx);
    EXPECT_EQ(val, fib.Get(5));
}

TEST(FibonacciGeneratorTest, GetOrdinalInfiniteThrows) {
    FibonacciGenerator<int> fib(10);
    Ordinal omega = Ordinal::Infinity();
    EXPECT_THROW(fib.Get(omega), IndexOutOfRange);
}

TEST(AppendGeneratorTest, GetFiniteIndices) {
    FibonacciGenerator<int> fib(10);
    AppendGenerator<int> app(&fib, 100);
    EXPECT_EQ(app.Get(0), 1);
    EXPECT_EQ(app.Get(1), 1);
    EXPECT_EQ(app.Get(5), 8);
}

TEST(AppendGeneratorTest, GetOmegaPlus1ReturnsAppended) {
    FibonacciGenerator<int> fib(10);
    AppendGenerator<int> app(&fib, 100);
    Ordinal idx(1, 1);
    EXPECT_EQ(app.Get(idx), 100);
}

TEST(AppendGeneratorTest, GetOmegaThrows) {
    FibonacciGenerator<int> fib(10);
    AppendGenerator<int> app(&fib, 100);
    Ordinal omega(1, 0);
    EXPECT_THROW(app.Get(omega), IndexOutOfRange);
}

TEST(AppendGeneratorTest, GetOmegaPlusNThrowsForNGreaterThan1) {
    FibonacciGenerator<int> fib(10);
    AppendGenerator<int> app(&fib, 100);
    Ordinal idx2(1, 2);
    EXPECT_THROW(app.Get(idx2), IndexOutOfRange);
    Ordinal idx3(1, 5);
    EXPECT_THROW(app.Get(idx3), IndexOutOfRange);
}

TEST(AppendGeneratorTest, GetOmegaGreaterThrows) {
    FibonacciGenerator<int> fib(10);
    AppendGenerator<int> app(&fib, 100);
    Ordinal idx(2, 0);
    EXPECT_THROW(app.Get(idx), IndexOutOfRange);
}

TEST(AppendGeneratorTest, NegativeOrdinalThrows) {
    FibonacciGenerator<int> fib(10);
    AppendGenerator<int> app(&fib, 100);
    EXPECT_THROW(app.Get(-1), IndexOutOfRange);
}

TEST(AppendGeneratorTest, MaterializedCount) {
    FibonacciGenerator<int> fib(10);
    AppendGenerator<int> app(&fib, 100);
    EXPECT_EQ(app.materializedCount(), 0);
    app.Get(5);
    EXPECT_EQ(app.materializedCount(), 0);
    app.Get(10);
    EXPECT_EQ(app.materializedCount(), 0);
}

TEST(ConcatGeneratorTest, GetFiniteIndicesFromFirst) {
    FibonacciGenerator<int> fib1(10);
    FibonacciGenerator<int> fib2(10);
    ConcatGenerator<int> concat(&fib1, &fib2);
    EXPECT_EQ(concat.Get(0), 1);
    EXPECT_EQ(concat.Get(1), 1);
    EXPECT_EQ(concat.Get(5), 8);
}

TEST(ConcatGeneratorTest, GetOmegaNFromSecond) {
    FibonacciGenerator<int> fib1(10);
    FibonacciGenerator<int> fib2(10);
    ConcatGenerator<int> concat(&fib1, &fib2);
    Ordinal idx(1, 0);
    EXPECT_EQ(concat.Get(idx), fib2.Get(0));
    Ordinal idx2(1, 2);
    EXPECT_EQ(concat.Get(idx2), fib2.Get(2));
    Ordinal idx3(1, 5);
    EXPECT_EQ(concat.Get(idx3), fib2.Get(5));
}

TEST(ConcatGeneratorTest, GetOmegaSquaredThrowsForFibonacciSecond) {
    FibonacciGenerator<int> fib1(10);
    FibonacciGenerator<int> fib2(10);
    ConcatGenerator<int> concat(&fib1, &fib2);
    Ordinal idx(2, 0);
    EXPECT_THROW(concat.Get(idx), IndexOutOfRange);
}

TEST(ConcatGeneratorTest, NestedConcatWithOmegaTimesTwo) {
    FibonacciGenerator<int> fib1(10);
    FibonacciGenerator<int> fib2(10);
    FibonacciGenerator<int> fib3(10);
    ConcatGenerator<int> inner(&fib2, &fib3);
    ConcatGenerator<int> outer(&fib1, &inner);
    EXPECT_EQ(outer.Get(0), 1);
    EXPECT_EQ(outer.Get(5), 8);
    Ordinal omega(1, 0);
    EXPECT_EQ(outer.Get(omega), fib2.Get(0));
    Ordinal omegaPlus2(1, 2);
    EXPECT_EQ(outer.Get(omegaPlus2), fib2.Get(2));
    Ordinal omegaTimes2(2, 0);
    EXPECT_EQ(outer.Get(omegaTimes2), fib3.Get(0));
    Ordinal omegaTimes2Plus3(2, 3);
    EXPECT_EQ(outer.Get(omegaTimes2Plus3), fib3.Get(3));
    Ordinal omegaTimes3(3, 0);
    EXPECT_THROW(outer.Get(omegaTimes3), IndexOutOfRange);
}

TEST(ConcatGeneratorTest, NegativeIndexThrows) {
    FibonacciGenerator<int> fib1(10);
    FibonacciGenerator<int> fib2(10);
    ConcatGenerator<int> concat(&fib1, &fib2);
    EXPECT_THROW(concat.Get(-1), IndexOutOfRange);
}

TEST(ConcatGeneratorTest, MaterializedCount) {
    FibonacciGenerator<int> fib1(10);
    FibonacciGenerator<int> fib2(10);
    ConcatGenerator<int> concat(&fib1, &fib2);
    EXPECT_EQ(concat.materializedCount(), 0);
    concat.Get(5);
    EXPECT_EQ(concat.materializedCount(), 6);
    concat.Get(Ordinal(1, 3));
    EXPECT_EQ(concat.materializedCount(), 10);
}

TEST(LazySequenceTest, BasicProperties) {
    FibonacciGenerator<int> fib(10);
    LazySequence<int> seq(&fib);
    EXPECT_EQ(seq.GetLength(), Ordinal::Infinity());
    EXPECT_TRUE(seq.IsInfinite());
    EXPECT_FALSE(seq.IsEmpty());
}

TEST(LazySequenceTest, GetInt) {
    FibonacciGenerator<int> fib(10);
    LazySequence<int> seq(&fib);
    EXPECT_EQ(seq.Get(0), 1);
    EXPECT_EQ(seq.Get(1), 1);
    EXPECT_EQ(seq.Get(5), 8);
}

TEST(LazySequenceTest, GetOrdinal) {
    FibonacciGenerator<int> fib(10);
    LazySequence<int> seq(&fib);
    Ordinal idx(3);
    EXPECT_EQ(seq.Get(idx), seq.Get(3));
    Ordinal omega(1, 0);
    EXPECT_THROW(seq.Get(omega), IndexOutOfRange);
}

TEST(LazySequenceTest, Append) {
    FibonacciGenerator<int> fib(10);
    LazySequence<int> seq(&fib);
    Sequence<int>* appended = seq.Append(100);
    Ordinal omegaPlus1(1, 1);
    EXPECT_EQ(appended->Get(omegaPlus1), 100);
    EXPECT_EQ(appended->Get(0), 1);
    EXPECT_EQ(appended->Get(5), 8);
    Ordinal omega(1, 0);
    EXPECT_THROW(appended->Get(omega), IndexOutOfRange);
    Ordinal omega2(1, 2);
    EXPECT_THROW(appended->Get(omega2), IndexOutOfRange);
    delete appended;
}

TEST(LazySequenceTest, Concat) {
    FibonacciGenerator<int> fib1(10);
    FibonacciGenerator<int> fib2(10);
    LazySequence<int> seq1(&fib1);
    LazySequence<int> seq2(&fib2);
    Sequence<int>* concat = seq1.Concat(&seq2);
    EXPECT_EQ(concat->Get(0), 1);
    EXPECT_EQ(concat->Get(5), 8);
    Ordinal omega(1, 0);
    EXPECT_EQ(concat->Get(omega), fib2.Get(0));
    Ordinal omega2(1, 2);
    EXPECT_EQ(concat->Get(omega2), fib2.Get(2));
    Ordinal omegaTimes2(2, 0);
    EXPECT_THROW(concat->Get(omegaTimes2), IndexOutOfRange);
    delete concat;
}

TEST(LazySequenceTest, Clone) {
    FibonacciGenerator<int> fib(10);
    LazySequence<int> seq(&fib);
    Sequence<int>* cloned = seq.Clone();
    EXPECT_EQ(cloned->Get(0), seq.Get(0));
    EXPECT_EQ(cloned->Get(5), seq.Get(5));
    EXPECT_NE(cloned, &seq);
    delete cloned;
}

TEST(LazySequenceTest, CreateEmpty) {
    FibonacciGenerator<int> fib(10);
    LazySequence<int> seq(&fib);
    Sequence<int>* empty = seq.CreateEmpty();
    EXPECT_EQ(empty, nullptr);
}

TEST(LazySequenceTest, NegativeIndexThrows) {
    FibonacciGenerator<int> fib(10);
    LazySequence<int> seq(&fib);
    EXPECT_THROW(seq.Get(-1), IndexOutOfRange);
}