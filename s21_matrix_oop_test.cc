#include "s21_matrix_oop.h"

#include <gtest/gtest.h>

// S21Matrix()
TEST(S21MatrixTest, DefaultConstructor) {
  S21Matrix matrix;
  EXPECT_EQ(matrix.GetRows(), 0);
  EXPECT_EQ(matrix.GetColumns(), 0);
}

// S21Matrix(int rows, int columns)
TEST(S21MatrixTest, ParameterizedConstructor) {
  S21Matrix matrix(2, 3);
  EXPECT_EQ(matrix.GetRows(), 2);
  EXPECT_EQ(matrix.GetColumns(), 3);
}

// S21Matrix(const S21Matrix& other)
TEST(S21MatrixTest, CopyConstructor) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1.0;
  const double INDEX_TWO = 2.0;
  matrix1(0, 1) = INDEX_TWO;

  S21Matrix matrix2(matrix1);
  EXPECT_EQ(matrix2(0, 0), 1.0);
  EXPECT_EQ(matrix2(0, 1), INDEX_TWO);
}

// S21Matrix(S21Matrix&& other)
TEST(S21MatrixTest, MoveConstructor) {
  S21Matrix matrix1(2, 2);
  const double VALUE = 2.0;
  matrix1(0, 0) = 1.0;
  matrix1(1, 1) = VALUE;

  EXPECT_EQ(matrix1.GetRows(), 2);
  EXPECT_EQ(matrix1.GetColumns(), 2);

  S21Matrix matrix2(std::move(matrix1));

  EXPECT_EQ(matrix2.GetRows(), 2);
  EXPECT_EQ(matrix2.GetColumns(), 2);
  EXPECT_EQ(matrix2(0, 0), 1.0);
  EXPECT_EQ(matrix2(1, 1), VALUE);
}

// S21Matrix::operator()
TEST(S21MatrixTest, AccessOperator) {
  S21Matrix matrix(2, 2);
  matrix(0, 0) = 1.0;
  EXPECT_EQ(matrix(0, 0), 1.0);
}

// Test out-of-bounds access
TEST(S21MatrixTest, OutOfBoundsAccess) {
  S21Matrix matrix(2, 2);
  EXPECT_THROW(matrix(2, 2), std::out_of_range);
  EXPECT_THROW(matrix(-1, 0), std::out_of_range);
}

// Test creating matrix with invalid size
TEST(S21MatrixTest, CreateMatrixWithInvalidSize) {
  EXPECT_THROW(S21Matrix matrix(0, 2), std::length_error);
  EXPECT_THROW(S21Matrix matrix(2, 0), std::length_error);
}

TEST(S21MatrixTest, AssignmentOperator) {
  S21Matrix matrix1(2, 2);
  matrix1(0, 0) = 1.0;
  const double VALUE = 2.0;
  matrix1(0, 1) = VALUE;

  S21Matrix matrix2;
  matrix2 = matrix1;

  EXPECT_EQ(matrix2(0, 0), 1.0);
  EXPECT_EQ(matrix2(0, 1), VALUE);
  EXPECT_EQ(matrix2.GetRows(), 2);
  EXPECT_EQ(matrix2.GetColumns(), 2);
}

// SetRows
TEST(S21MatrixTest, SetRows) {
  S21Matrix matrix(2, 2);
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;

  matrix(0, 0) = 1.0;
  matrix(0, 1) = VALUE2;
  matrix(1, 0) = VALUE3;
  matrix(1, 1) = VALUE4;

  EXPECT_EQ(matrix.GetRows(), 2);
  EXPECT_EQ(matrix.GetColumns(), 2);

  matrix.SetRows(3);
  EXPECT_EQ(matrix.GetRows(), 3);
  EXPECT_EQ(matrix.GetColumns(), 2);
  EXPECT_EQ(matrix(0, 0), 1.0);
  EXPECT_EQ(matrix(0, 1), VALUE2);
  EXPECT_EQ(matrix(1, 0), VALUE3);
  EXPECT_EQ(matrix(1, 1), VALUE4);
  // NEW
  EXPECT_EQ(matrix(2, 0), 0.0);
  EXPECT_EQ(matrix(2, 1), 0.0);
  // 1 rows
  matrix.SetRows(1);
  EXPECT_EQ(matrix.GetRows(), 1);
  EXPECT_EQ(matrix.GetColumns(), 2);
  EXPECT_EQ(matrix(0, 0), 1.0);
  EXPECT_EQ(matrix(0, 1), VALUE2);

  // Checkout
  EXPECT_THROW(matrix(1, 0), std::out_of_range);
  // Incorrect size
  EXPECT_THROW(matrix.SetRows(0), std::length_error);
  EXPECT_THROW(matrix.SetRows(-1), std::length_error);
}

// SetColumns
TEST(S21MatrixTest, SetColumns) {
  S21Matrix matrix(2, 2);
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;

  matrix(0, 0) = 1.0;
  matrix(0, 1) = VALUE2;
  matrix(1, 0) = VALUE3;
  matrix(1, 1) = VALUE4;

  EXPECT_EQ(matrix.GetRows(), 2);
  EXPECT_EQ(matrix.GetColumns(), 2);

  matrix.SetColumns(3);
  EXPECT_EQ(matrix.GetRows(), 2);
  EXPECT_EQ(matrix.GetColumns(), 3);
  EXPECT_EQ(matrix(0, 0), 1.0);
  EXPECT_EQ(matrix(0, 1), VALUE2);
  EXPECT_EQ(matrix(1, 0), VALUE3);
  EXPECT_EQ(matrix(1, 1), VALUE4);
  // NEW
  EXPECT_EQ(matrix(0, 2), 0.0);
  EXPECT_EQ(matrix(1, 2), 0.0);
  // 1 rows
  matrix.SetColumns(1);
  EXPECT_EQ(matrix.GetRows(), 2);
  EXPECT_EQ(matrix.GetColumns(), 1);
  EXPECT_EQ(matrix(0, 0), 1.0);
  EXPECT_EQ(matrix(1, 0), VALUE3);

  // Checkout
  EXPECT_THROW(matrix(1, 1), std::out_of_range);
  // Incorrect size
  EXPECT_THROW(matrix.SetRows(0), std::length_error);
  EXPECT_THROW(matrix.SetRows(-1), std::length_error);
}

// SumMatrix
TEST(S21MatrixTest, SumMatrixSameSize) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);

  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE5 = 5.0;
  const double VALUE6 = 6.0;
  const double VALUE7 = 7.0;
  const double VALUE8 = 8.0;

  matrix1(0, 0) = 1.0;
  matrix1(0, 1) = VALUE2;
  matrix1(1, 0) = VALUE3;
  matrix1(1, 1) = VALUE4;

  matrix2(0, 0) = VALUE5;
  matrix2(0, 1) = VALUE6;
  matrix2(1, 0) = VALUE7;
  matrix2(1, 1) = VALUE8;

  matrix1.SumMatrix(matrix2);

  EXPECT_EQ(matrix1(0, 0), 6.0);
  EXPECT_EQ(matrix1(0, 1), 8.0);
  EXPECT_EQ(matrix1(1, 0), 10.0);
  EXPECT_EQ(matrix1(1, 1), 12.0);
}
// Throw sum
TEST(S21MatrixTest, SumMatrixDifferentSize) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(3, 3);
  EXPECT_THROW(matrix1.SumMatrix(matrix2), std::length_error);
}

// No init matrix2 sum
TEST(S21MatrixTest, SumMatrixUninitialized) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2;
  EXPECT_THROW(matrix1.SumMatrix(matrix2), std::runtime_error);
}

// SubMatrix
TEST(S21MatrixTest, SubMatrixSameSize) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);
  const double VALUE8 = 8.0;
  const double VALUE7 = 7.0;
  const double VALUE6 = 6.0;
  const double VALUE5 = 5.0;
  const double VALUE4 = 4.0;
  const double VALUE3 = 3.0;
  const double VALUE2 = 2.0;
  const double VALUE1 = 1.0;

  matrix1(0, 0) = VALUE8;
  matrix1(0, 1) = VALUE7;
  matrix1(1, 0) = VALUE6;
  matrix1(1, 1) = VALUE5;

  matrix2(0, 0) = VALUE4;
  matrix2(0, 1) = VALUE3;
  matrix2(1, 0) = VALUE2;
  matrix2(1, 1) = VALUE1;

  matrix1.SubMatrix(matrix2);

  EXPECT_EQ(matrix1(0, 0), 4.0);
  EXPECT_EQ(matrix1(0, 1), 4.0);
  EXPECT_EQ(matrix1(1, 0), 4.0);
  EXPECT_EQ(matrix1(1, 1), 4.0);
}

// Throw sub
TEST(S21MatrixTest, SubMatrixDifferentSize) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(3, 3);
  EXPECT_THROW(matrix1.SubMatrix(matrix2), std::length_error);
}

// no init matrix2 sub
TEST(S21MatrixTest, SubMatrixUninitialized) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2;
  EXPECT_THROW(matrix1.SubMatrix(matrix2), std::runtime_error);
}

// MulNumber
TEST(S21MatrixTest, MulNumber) {
  S21Matrix matrix(2, 2);
  const double VALUE1 = 3.0;
  const double VALUE2 = 4.0;
  const double MULTIPLY_NUM = 2.0;

  matrix(0, 0) = VALUE1;
  matrix(0, 1) = VALUE2;
  matrix(1, 0) = VALUE1;
  matrix(1, 1) = VALUE2;

  matrix.MulNumber(MULTIPLY_NUM);

  EXPECT_EQ(matrix(0, 0), 6.0);
  EXPECT_EQ(matrix(0, 1), 8.0);
  EXPECT_EQ(matrix(1, 0), 6.0);
  EXPECT_EQ(matrix(1, 1), 8.0);
}

TEST(MULMatrixTest, MultiplyMatrices) {
  S21Matrix matrix1(2, 3);
  S21Matrix matrix2(3, 2);

  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE3 = 3.0;
  constexpr double VALUE4 = 4.0;
  constexpr double VALUE5 = 5.0;
  constexpr double VALUE6 = 6.0;
  constexpr double VALUE7 = 7.0;
  constexpr double VALUE8 = 8.0;
  constexpr double VALUE9 = 9.0;
  constexpr double VALUE10 = 10.0;
  constexpr double VALUE11 = 11.0;
  constexpr double VALUE12 = 12.0;

  matrix1(0, 0) = VALUE1;
  matrix1(0, 1) = VALUE2;
  matrix1(0, 2) = VALUE3;
  matrix1(1, 0) = VALUE4;
  matrix1(1, 1) = VALUE5;
  matrix1(1, 2) = VALUE6;

  matrix2(0, 0) = VALUE7;
  matrix2(0, 1) = VALUE8;
  matrix2(1, 0) = VALUE9;
  matrix2(1, 1) = VALUE10;
  matrix2(2, 0) = VALUE11;
  matrix2(2, 1) = VALUE12;

  matrix1.MulMatrix(matrix2);

  EXPECT_EQ(matrix1(0, 0), 58.0);  // 1*7 +2*9 + 3*11
  EXPECT_EQ(matrix1(0, 1), 64.0);  // 1*8 +2*10+3*12
  EXPECT_EQ(matrix1(1, 0), 139.0); // 4*7 +5*9+6*11
  EXPECT_EQ(matrix1(1, 1), 154.0); // 4*8+5*10+6*12
}

TEST(S21MatrixTest, MulMatrixInvalidDimensions) {
  S21Matrix matrix1(2, 3);
  S21Matrix matrix2(2, 2);

  EXPECT_THROW(matrix1.MulMatrix(matrix2), std::length_error);
}

TEST(S21MatrixTest, EqMatrixSameValues) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);

  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE3 = 3.0;
  constexpr double VALUE4 = 4.0;

  matrix1(0, 0) = VALUE1;
  matrix1(0, 1) = VALUE2;
  matrix1(1, 0) = VALUE3;
  matrix1(1, 1) = VALUE4;

  matrix2(0, 0) = VALUE1;
  matrix2(0, 1) = VALUE2;
  matrix2(1, 0) = VALUE3;
  matrix2(1, 1) = VALUE4;

  EXPECT_TRUE(matrix1.EqMatrix(matrix2));
}

TEST(S21MatrixTest, EqMatrixDifferentValues) {
  S21Matrix matrix1(2, 2);
  S21Matrix matrix2(2, 2);

  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE3 = 3.0;
  constexpr double VALUE4 = 4.0;
  constexpr double EQ_VALUE4 = 4.00000001;

  matrix1(0, 0) = VALUE1;
  matrix1(0, 1) = VALUE2;
  matrix1(1, 0) = VALUE3;
  matrix1(1, 1) = VALUE4;

  matrix2(0, 0) = VALUE1;
  matrix2(0, 1) = VALUE2;
  matrix2(1, 0) = VALUE3;
  matrix2(1, 1) = EQ_VALUE4;

  EXPECT_TRUE(matrix1.EqMatrix(matrix2));
}

TEST(S21MatrixTest, TransposeMatrix) {
  S21Matrix matrix(2, 3);

  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE3 = 3.0;
  constexpr double VALUE4 = 4.0;
  constexpr double VALUE5 = 5.0;
  constexpr double VALUE6 = 6.0;

  matrix(0, 0) = VALUE1;
  matrix(0, 1) = VALUE2;
  matrix(0, 2) = VALUE3;
  matrix(1, 0) = VALUE4;
  matrix(1, 1) = VALUE5;
  matrix(1, 2) = VALUE6;

  S21Matrix result = matrix.Transpose();
  EXPECT_EQ(result(0, 0), 1.0);
  EXPECT_EQ(result(1, 0), 2.0);
  EXPECT_EQ(result(2, 0), 3.0);
  EXPECT_EQ(result(0, 1), 4.0);
  EXPECT_EQ(result(1, 1), 5.0);
  EXPECT_EQ(result(2, 1), 6.0);
}

TEST(S21MatrixTest, Determinant2x2) {
  S21Matrix matrix(2, 2);

  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE3 = 3.0;
  constexpr double VALUE4 = 4.0;

  matrix(0, 0) = VALUE1;
  matrix(0, 1) = VALUE2;
  matrix(1, 0) = VALUE3;
  matrix(1, 1) = VALUE4;

  double result = matrix.Determinant();
  EXPECT_DOUBLE_EQ(result, -2.0); // det ([[1,2], [3,4]]) = (1*4)-(2*3) = 4
}

TEST(S21MatrixTest, Determinant3x3) {
  S21Matrix matrix(3, 3);

  constexpr double VALUE0 = 0.0;
  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE3 = 3.0;
  constexpr double VALUE4 = 4.0;
  constexpr double VALUE5 = 5.0;
  constexpr double VALUE6 = 6.0;

  matrix(0, 0) = VALUE1;
  matrix(0, 1) = VALUE2;
  matrix(0, 2) = VALUE3;
  matrix(1, 0) = VALUE0;
  matrix(1, 1) = VALUE4;
  matrix(1, 2) = VALUE5;
  matrix(2, 0) = VALUE1;
  matrix(2, 1) = VALUE0;
  matrix(2, 2) = VALUE6;

  double result = matrix.Determinant();
  EXPECT_EQ(result, 22.0);
}

TEST(S21MatrixTest, Determinant1x1) {
  S21Matrix matrix(1, 1);

  const double VALUE = 5.0;
  matrix(0, 0) = VALUE;
  double result = matrix.Determinant();
  EXPECT_DOUBLE_EQ(result, 5.0);
}

TEST(S21MAtrixTest, DeterminantNonSquareMatrix) {
  S21Matrix matrix(2, 3);
  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE3 = 3.0;
  constexpr double VALUE4 = 4.0;
  constexpr double VALUE5 = 5.0;
  constexpr double VALUE6 = 6.0;

  matrix(0, 0) = VALUE1;
  matrix(0, 1) = VALUE2;
  matrix(0, 2) = VALUE3;
  matrix(1, 0) = VALUE4;
  matrix(1, 1) = VALUE5;
  matrix(1, 2) = VALUE6;

  EXPECT_THROW(matrix.Determinant(), std::length_error);
}

TEST(S21MatrixTest, CalcComplements2x2) {
  S21Matrix matrix(2, 2);
  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE3 = 3.0;
  constexpr double VALUE4 = 4.0;

  matrix(0, 0) = VALUE1;
  matrix(0, 1) = VALUE2;
  matrix(1, 0) = VALUE3;
  matrix(1, 1) = VALUE4;

  S21Matrix result = matrix.CalcComplements();

  EXPECT_EQ(result(0, 0), 4.0);
  EXPECT_EQ(result(0, 1), -3.0);
  EXPECT_EQ(result(1, 0), -2.0);
  EXPECT_EQ(result(1, 1), 1.0);
}

TEST(S21MatrixTest, InverseMatrix2x2) {
  S21Matrix matrix(2, 2);

  constexpr double VALUE2 = 2.0;
  constexpr double VALUE4 = 4.0;
  constexpr double VALUE6 = 6.0;
  constexpr double VALUE7 = 7.0;

  const double EPSILON = 1e-6;

  matrix(0, 0) = VALUE4;
  matrix(0, 1) = VALUE7;
  matrix(1, 0) = VALUE2;
  matrix(1, 1) = VALUE6;

  S21Matrix result = matrix.InverseMatrix();
  EXPECT_NEAR(result(0, 0), 0.6, EPSILON);
  EXPECT_NEAR(result(0, 1), -0.7, EPSILON);
  EXPECT_NEAR(result(1, 0), -0.2, EPSILON);
  EXPECT_NEAR(result(1, 1), 0.4, EPSILON);
}

TEST(S21MatrixTest, InverseMatrix1x1) {
  S21Matrix matrix(1, 1);
  const double EPSILON = 1e-6;
  constexpr double VALUE2 = 2.0;
  matrix(0, 0) = VALUE2;

  S21Matrix result = matrix.InverseMatrix();

  EXPECT_NEAR(result(0, 0), 0.5, EPSILON);
}

TEST(S21MatrixTest, InverseMatrixSingular) {
  S21Matrix matrix(2, 2);
  constexpr double VALUE1 = 1.0;
  constexpr double VALUE2 = 2.0;
  constexpr double VALUE4 = 4.0;

  matrix(0, 0) = VALUE1;
  matrix(0, 1) = VALUE2;
  matrix(1, 0) = VALUE2;
  matrix(1, 1) = VALUE4;

  EXPECT_THROW(matrix.InverseMatrix(), std::length_error);
}

TEST(S21MatrixTest, AdditionOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix bbb(2, 2);
  S21Matrix ccc(2, 2);
  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE5 = 5.0;
  const double VALUE6 = 6.0;
  const double VALUE7 = 7.0;
  const double VALUE8 = 8.0;
  const double VALUE10 = 10;
  const double VALUE12 = 12.0;

  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  bbb(0, 0) = VALUE5;
  bbb(0, 1) = VALUE6;
  bbb(1, 0) = VALUE7;
  bbb(1, 1) = VALUE8;

  ccc(0, 0) = VALUE6;
  ccc(0, 1) = VALUE8;
  ccc(1, 0) = VALUE10;
  ccc(1, 1) = VALUE12;

  S21Matrix result = aaa + bbb;
  EXPECT_TRUE(result == ccc);
}

TEST(S21MatrixTest, SubtractionOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix bbb(2, 2);
  S21Matrix ccc(2, 2);
  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE5 = 5.0;
  const double VALUE6 = 6.0;
  const double VALUE7 = 7.0;
  const double VALUE8 = 8.0;
  const double VALUE10 = -4;

  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  bbb(0, 0) = VALUE5;
  bbb(0, 1) = VALUE6;
  bbb(1, 0) = VALUE7;
  bbb(1, 1) = VALUE8;

  ccc(0, 0) = VALUE10;
  ccc(0, 1) = VALUE10;
  ccc(1, 0) = VALUE10;
  ccc(1, 1) = VALUE10;

  S21Matrix result = aaa - bbb;
  EXPECT_TRUE(result == ccc);
}

TEST(S21MatrixTest, MultiplicationOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix bbb(2, 2);
  S21Matrix ccc(2, 2);
  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE5 = 5.0;
  const double VALUE6 = 6.0;
  const double VALUE7 = 7.0;
  const double VALUE8 = 8.0;
  const double VALUE19 = 19;
  const double VALUE22 = 22;
  const double VALUE43 = 43;
  const double VALUE50 = 50;

  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  bbb(0, 0) = VALUE5;
  bbb(0, 1) = VALUE6;
  bbb(1, 0) = VALUE7;
  bbb(1, 1) = VALUE8;

  ccc(0, 0) = VALUE19;
  ccc(0, 1) = VALUE22;
  ccc(1, 0) = VALUE43;
  ccc(1, 1) = VALUE50;

  S21Matrix result = aaa * bbb;
  EXPECT_TRUE(result == ccc);
}

TEST(S21MatrixTest, MultiplicationByNumberOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix ccc(2, 2);

  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE6 = 6.0;
  const double VALUE8 = 8.0;

  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  ccc(0, 0) = VALUE2;
  ccc(0, 1) = VALUE4;
  ccc(1, 0) = VALUE6;
  ccc(1, 1) = VALUE8;

  S21Matrix result = aaa * VALUE2;
  EXPECT_TRUE(result == ccc);
}

TEST(S21MatrixTest, AdditionAssignmentOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix bbb(2, 2);
  S21Matrix ccc(2, 2);

  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE5 = 5.0;
  const double VALUE6 = 6.0;
  const double VALUE7 = 7.0;
  const double VALUE8 = 8.0;
  const double VALUE10 = 10.0;
  const double VALUE12 = 12.0;
  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  bbb(0, 0) = VALUE5;
  bbb(0, 1) = VALUE6;
  bbb(1, 0) = VALUE7;
  bbb(1, 1) = VALUE8;

  ccc(0, 0) = VALUE6;
  ccc(0, 1) = VALUE8;
  ccc(1, 0) = VALUE10;
  ccc(1, 1) = VALUE12;

  aaa += bbb;
  EXPECT_TRUE(aaa == ccc);
}

TEST(S21MatrixTest, SubtractionAssignmentOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix bbb(2, 2);
  S21Matrix ccc(2, 2);

  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE5 = 5.0;
  const double VALUE6 = 6.0;
  const double VALUE7 = 7.0;
  const double VALUE8 = 8.0;
  const double VALUE10 = -4;

  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  bbb(0, 0) = VALUE5;
  bbb(0, 1) = VALUE6;
  bbb(1, 0) = VALUE7;
  bbb(1, 1) = VALUE8;

  ccc(0, 0) = VALUE10;
  ccc(0, 1) = VALUE10;
  ccc(1, 0) = VALUE10;
  ccc(1, 1) = VALUE10;

  aaa -= bbb;
  EXPECT_TRUE(aaa == ccc);
}

TEST(S21MatrixTest, MultiplicationAssignmentOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix bbb(2, 2);
  S21Matrix ccc(2, 2);

  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE5 = 5.0;
  const double VALUE6 = 6.0;
  const double VALUE7 = 7.0;
  const double VALUE8 = 8.0;
  const double VALUE19 = 19;
  const double VALUE22 = 22;
  const double VALUE43 = 43;
  const double VALUE50 = 50;

  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  bbb(0, 0) = VALUE5;
  bbb(0, 1) = VALUE6;
  bbb(1, 0) = VALUE7;
  bbb(1, 1) = VALUE8;

  ccc(0, 0) = VALUE19;
  ccc(0, 1) = VALUE22;
  ccc(1, 0) = VALUE43;
  ccc(1, 1) = VALUE50;

  aaa *= bbb;
  EXPECT_TRUE(aaa == ccc);
}

TEST(S21MatrixTest, MultiplicationByNumberAssignmentOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix ccc(2, 2);

  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE6 = 6.0;
  const double VALUE8 = 8.0;

  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  ccc(0, 0) = VALUE2;
  ccc(0, 1) = VALUE4;
  ccc(1, 0) = VALUE6;
  ccc(1, 1) = VALUE8;

  aaa *= 2;
  EXPECT_TRUE(aaa == ccc);
}

TEST(S21MatrixTest, EqualityOperator) {
  S21Matrix aaa(2, 2);
  S21Matrix bbb(2, 2);

  const double VALUE1 = 1.0;
  const double VALUE2 = 2.0;
  const double VALUE3 = 3.0;
  const double VALUE4 = 4.0;
  const double VALUE5 = 5.0;

  aaa(0, 0) = VALUE1;
  aaa(0, 1) = VALUE2;
  aaa(1, 0) = VALUE3;
  aaa(1, 1) = VALUE4;

  bbb(0, 0) = VALUE1;
  bbb(0, 1) = VALUE2;
  bbb(1, 0) = VALUE3;
  bbb(1, 1) = VALUE4;

  EXPECT_TRUE(aaa == bbb);

  bbb(0, 0) = VALUE5;
  EXPECT_FALSE(aaa == bbb);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
