#include "s21_matrix_oop.h"

#include <cmath>
#include <stdexcept>

S21Matrix::S21Matrix() { this->ResetMatrix(); }

S21Matrix::S21Matrix(int rows, int columns) {
  this->CreateMatrix(rows, columns);
}

S21Matrix::S21Matrix(const S21Matrix &other) { this->CopyMatrix(other); }

S21Matrix::S21Matrix(S21Matrix &&other) noexcept {
  this->matrix_ = other.matrix_;
  this->rows_ = other.rows_;
  this->columns_ = other.columns_;
  other.ResetMatrix();
}

S21Matrix::~S21Matrix() {
  if (this->matrix_ != nullptr) {
    this->RemoveMatrix();
  }
}

void S21Matrix::ResetMatrix() {
  this->matrix_ = nullptr;
  this->rows_ = 0;
  this->columns_ = 0;
}
void S21Matrix::CopyMatrix(const S21Matrix &other) {
  this->CreateMatrix(other.rows_, other.columns_);
  for (int row_index = 0; row_index < other.rows_; row_index++) {
    for (int column_index = 0; column_index < other.columns_; column_index++) {
      this->matrix_[row_index][column_index] =
          other.matrix_[row_index][column_index];
    }
  }
}

void S21Matrix::RemoveMatrix() {
  if (this->matrix_ != nullptr) {
    for (int row_index = 0; row_index < this->rows_; row_index++) {
      delete[] this->matrix_[row_index];
    }
    delete[] this->matrix_;
    this->ResetMatrix();
  }
}

void S21Matrix::CreateMatrix(int rows, int columns) {
  if (rows < 1 || columns < 1) {
    throw std::length_error("rows and columns 1");
  }

  this->rows_ = rows;
  this->columns_ = columns;
  this->matrix_ = new double *[rows_]();

  for (int row_index = 0; row_index < this->rows_; row_index++) {
    this->matrix_[row_index] = new double[this->columns_]();
    if (this->matrix_[row_index] == nullptr) {
      for (int column_index = 0; column_index < row_index; column_index++) {
        delete[] this->matrix_[column_index];
      }
      delete[] this->matrix_;
      throw std::bad_alloc();
    }
  }
}

const double &S21Matrix::operator()(int row_index, int column_index) const {
  if (row_index < 0 || row_index <= this->rows_ || column_index < 0 ||
      column_index >= this->columns_) {
    throw std::out_of_range("Index out of range");
  }
  return this->matrix_[row_index][column_index];
}

double &S21Matrix::operator()(int row_index, int column_index) {
  if (row_index >= this->rows_ || column_index >= this->columns_ ||
      row_index < 0 || column_index < 0) {
    throw std::out_of_range("Index out of range");
  }
  return this->matrix_[row_index][column_index];
}

S21Matrix &S21Matrix::operator=(const S21Matrix &other) {
  if (this == &other) {
    return *this;
  }
  this->RemoveMatrix();
  this->CopyMatrix(other);
  return *this;
}

void S21Matrix::SetRows(int rows) {
  if (rows < 1) {
    throw std::length_error("Problem rows");
  }
  S21Matrix tmp(rows, this->columns_);
  int tmp_rows = (this->rows_ < rows) ? this->rows_ : rows;

  for (int rows_index = 0; rows_index < tmp_rows; rows_index++) {
    for (int columns_index = 0; columns_index < this->columns_;
         columns_index++) {
      tmp.matrix_[rows_index][columns_index] =
          this->matrix_[rows_index][columns_index];
    }
  }
  *this = tmp;
}

void S21Matrix::SetColumns(int columns) {
  if (columns < 1) {
    throw std::length_error("problem columns");
  }

  S21Matrix tmp(this->rows_, columns);
  int tmp_columns = (this->columns_ < columns) ? this->columns_ : columns;

  for (int rows_index = 0; rows_index < this->rows_; rows_index++) {
    for (int columns_index = 0; columns_index < tmp_columns; columns_index++) {
      tmp.matrix_[rows_index][columns_index] =
          this->matrix_[rows_index][columns_index];
    }
  }
  *this = tmp;
}

void S21Matrix::CheckMatrix(const S21Matrix &other) const {
  if (this->matrix_ == nullptr || other.matrix_ == nullptr) {
    throw std::runtime_error(" One of the matrices is uninitialized");
  }
  if (this->rows_ != other.rows_ || this->columns_ != other.columns_) {
    throw std::length_error("Matrix sizes do not match");
  }
}

#include "s21_matrix_oop.h"
void S21Matrix::SumMatrix(const S21Matrix &other) {
  CheckMatrix(other);

  for (int rows_index = 0; rows_index < this->rows_; rows_index++) {
    for (int columns_index = 0; columns_index < this->columns_;
         columns_index++) {
      this->matrix_[rows_index][columns_index] +=
          other.matrix_[rows_index][columns_index];
    }
  }
}

void S21Matrix::SubMatrix(const S21Matrix &other) {
  CheckMatrix(other);

  for (int rows_index = 0; rows_index < this->rows_; rows_index++) {
    for (int columns_index = 0; columns_index < this->columns_;
         columns_index++) {
      this->matrix_[rows_index][columns_index] -=
          other.matrix_[rows_index][columns_index];
    }
  }
}

void S21Matrix::MulNumber(const double NUM) {
  if (this->matrix_ == nullptr) {
    throw std::runtime_error(" One of matrices is uninitialized");
  }

  if (this->rows_ < 1 || this->columns_ < 1) {
    throw std::length_error("Matrix sizes are invalid");
  }

  for (int rows_index = 0; rows_index < this->rows_; rows_index++) {
    for (int columns_index = 0; columns_index < this->columns_;
         columns_index++) {
      this->matrix_[rows_index][columns_index] *= NUM;
    }
  }
}

void S21Matrix::MulMatrix(const S21Matrix &other) {
  if (this->columns_ != other.rows_) {
    throw std::length_error("Matrix dimensions");
  }
  S21Matrix result(this->rows_, other.columns_);
  for (int rows_index = 0; rows_index < this->rows_; rows_index++) {
    for (int columns_index = 0; columns_index < other.columns_;
         columns_index++) {
      for (int k_index = 0; k_index < this->columns_; k_index++) {
        result.matrix_[rows_index][columns_index] +=
            this->matrix_[rows_index][k_index] *
            other.matrix_[k_index][columns_index];
      }
    }
  }
  this->RemoveMatrix();
  this->CopyMatrix(result);
}

bool S21Matrix::EqMatrix(const S21Matrix &other) {
  const double EPSILON = 1e-6;
  bool result = true;
  CheckMatrix(other);
  for (int rows_index = 0; rows_index < this->rows_ && result; rows_index++) {
    for (int columns_index = 0; columns_index < this->columns_ && result;
         columns_index++) {
      if (fabs(this->matrix_[rows_index][columns_index] -
               other.matrix_[rows_index][columns_index]) > EPSILON) {
        result = false;
      }
    }
  }
  return result;
}

S21Matrix S21Matrix::operator+(const S21Matrix &other) {
  this->SumMatrix(other);
  S21Matrix tmp = *this;
  return tmp;
}

S21Matrix S21Matrix::operator-(const S21Matrix &other) {
  this->SubMatrix(other);
  S21Matrix tmp = *this;
  return tmp;
}

S21Matrix S21Matrix::operator*(const S21Matrix &other) {
  this->MulMatrix(other);
  S21Matrix tmp = *this;
  return tmp;
}

S21Matrix S21Matrix::operator*(double num) {
  this->MulNumber(num);
  S21Matrix tmp = *this;
  return tmp;
}

S21Matrix S21Matrix::operator+=(const S21Matrix &other) {
  this->SumMatrix(other);
  return *this;
}

S21Matrix S21Matrix::operator-=(const S21Matrix &other) {
  this->SubMatrix(other);
  return *this;
}

S21Matrix S21Matrix::operator*=(const S21Matrix &other) {
  this->MulMatrix(other);
  return *this;
}

S21Matrix S21Matrix::operator*=(const double NUM) {
  this->MulNumber(NUM);
  return *this;
}

bool S21Matrix::operator==(const S21Matrix &other) {
  bool tmp = this->EqMatrix(other);
  return tmp;
}

S21Matrix S21Matrix::Transpose() {
  if (this->rows_ <= 0 || this->columns_ <= 0) {
    throw std::length_error("Problem rows and columns");
  }
  S21Matrix result(this->columns_, this->rows_);
  for (int rows_index = 0; rows_index < this->rows_; rows_index++) {
    for (int columns_index = 0; columns_index < this->columns_;
         columns_index++) {
      result.matrix_[columns_index][rows_index] =
          this->matrix_[rows_index][columns_index];
    }
  }
  return result;
}

double S21Matrix::Determinant() {
  if (this->rows_ <= 0 || this->rows_ != this->columns_) {
    throw std::length_error("Matrix must be square else empty");
  }
  return this->GetDeterminant();
}

[[nodiscard]] double S21Matrix::GetDeterminant() {
  if (this->rows_ == 1) {
    return this->matrix_[0][0];
  }
  double result = 0.0;
  int sign = 1;
  S21Matrix tmp(this->rows_ - 1, this->columns_ - 1);

  for (int rows_index = 0; rows_index < this->columns_; rows_index++) {
    CreateSubmatrix(0, tmp, rows_index);
    result += sign * this->matrix_[0][rows_index] * tmp.GetDeterminant();
    sign = -sign;
  }
  return result;
}

void S21Matrix::CreateSubmatrix(int row, S21Matrix &submatrix, int col) const {
  for (int rows_index = 0, sub_rows_index = 0; rows_index < this->rows_;
       rows_index++) {
    if (rows_index == row)
      continue;
    for (int columns_index = 0, sub_columns_index = 0;
         columns_index < this->columns_; columns_index++) {
      if (columns_index == col)
        continue;
      submatrix.matrix_[sub_rows_index][sub_columns_index] =
          this->matrix_[rows_index][columns_index];
      sub_columns_index++;
    }
    sub_rows_index++;
  }
}

S21Matrix S21Matrix::CalcComplements() {
  if (this->rows_ != this->columns_) {
    throw std::length_error("Matrix square size");
  }

  S21Matrix result(this->rows_, this->columns_);
  S21Matrix minor(this->rows_ - 1, this->columns_ - 1);
  for (int rows_index = 0; rows_index < this->rows_; rows_index++) {
    for (int columns_index = 0; columns_index < this->columns_;
         columns_index++) {
      this->CreateSubmatrix(rows_index, minor, columns_index);
      double minor_determinant = minor.Determinant();
      result.matrix_[rows_index][columns_index] =
          ((rows_index + columns_index) % 2 == 0 ? 1 : -1) * minor_determinant;
    }
  }
  return result;
}

S21Matrix S21Matrix::InverseMatrix() {
  const double EPSILON = 1e-6;
  if (this->rows_ != this->columns_) {
    throw std::length_error(" Matrix must be square");
  }
  double determinant = this->Determinant();
  if (std::fabs(determinant) < EPSILON) {
    throw std::length_error("Determinant 0");
  }
  S21Matrix result(this->rows_, this->columns_);
  if (this->rows_ == 1) {
    result.matrix_[0][0] = 1.0 / this->matrix_[0][0];
  } else {
    S21Matrix tmp = this->CalcComplements();
    result = tmp.Transpose();
    result.MulNumber(1 / determinant);
  }
  return result;
}
