#pragma once

class S21Matrix {
private:
  int rows_, columns_;
  double **matrix_;

  void ResetMatrix();
  void RemoveMatrix();
  void CreateMatrix(int rows, int columns);
  void CopyMatrix(const S21Matrix &other);
  void CheckMatrix(const S21Matrix &other) const;
  void GetMatrix(int rows, int columns, const S21Matrix &tmp);
  [[nodiscard]] double GetDeterminant();
  void CreateSubmatrix(int row, S21Matrix &submatrix, int col) const;

public:
  S21Matrix();
  S21Matrix(int rows, int columns);
  S21Matrix(const S21Matrix &other);
  S21Matrix(S21Matrix &&other) noexcept;
  ~S21Matrix();

  bool EqMatrix(const S21Matrix &other);
  void SumMatrix(const S21Matrix &other);
  void SubMatrix(const S21Matrix &other);
  void MulNumber(double num);
  void MulMatrix(const S21Matrix &other);

  S21Matrix Transpose();
  S21Matrix CalcComplements();
  double Determinant();
  S21Matrix InverseMatrix();

  void SetRows(int rows);
  void SetColumns(int columns);
  [[nodiscard]] int GetRows() const { return rows_; }
  [[nodiscard]] int GetColumns() const { return columns_; }
  double &operator()(int row_index, int column_index);
  const double &operator()(int row_index, int column_index) const;

  S21Matrix operator+(const S21Matrix &other);
  S21Matrix operator-(const S21Matrix &other);
  S21Matrix operator*(const S21Matrix &other);
  S21Matrix operator*(double num);

  S21Matrix operator+=(const S21Matrix &other);
  S21Matrix operator-=(const S21Matrix &other);
  S21Matrix operator*=(const S21Matrix &other);
  S21Matrix operator*=(double num);

  S21Matrix &operator=(const S21Matrix &other);
  bool operator==(const S21Matrix &other);
};