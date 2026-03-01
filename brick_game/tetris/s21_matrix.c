#include "s21_matrix.h"

#include <math.h>

void duplicate_matrix(matrix_t* src, matrix_t* dst) {
  int rows = src->rows;
  int columns = src->columns;
  s21_create_matrix(rows, columns, dst);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      dst->matrix[i][j] = src->matrix[i][j];
    }
  }
}

int s21_create_matrix(int rows, int columns, matrix_t* result) {
  if (!rows || !columns) {
    return INVALID_MATRIX;
  }
  if (!result) {
    return INVALID_MATRIX;
  }
  double** matrix = malloc(sizeof(double*) * rows);
  if (!matrix) {
    return INVALID_MATRIX;
  }
  for (int i = 0; i < rows; i++) {
    matrix[i] = malloc(columns * sizeof(double));
    if (!matrix[i]) {
      // free previously allocated rows to avoid leaks
      for (int k = 0; k < i; k++) {
        free(matrix[k]);
      }
      free(matrix);
      return INVALID_MATRIX;
    }
    for (int j = 0; j < columns; j++) {
      matrix[i][j] = 0.0;
    }
  }
  (*result).columns = columns;
  (*result).rows = rows;
  (*result).matrix = matrix;
  return SUCCESS;
}

void s21_remove_matrix(matrix_t* a) {
  if (a == NULL) return;  // Защита от NULL указателя

  if (a->matrix != NULL) {
    // Освобождаем каждую строку
    for (int i = 0; i < a->rows; i++) {
      if (a->matrix[i] != NULL) {
        free(a->matrix[i]);
        a->matrix[i] = NULL;  // Обнуляем указатель
      }
    }
    // Освобождаем массив указателей
    free(a->matrix);
    a->matrix = NULL;  // Обнуляем указатель
  }

  // Обнуляем размеры
  a->rows = 0;
  a->columns = 0;
}

int s21_eq_matrix(matrix_t* A, matrix_t* B) {
  if (!A->columns || !A->rows || !B->columns || !B->rows || !B->matrix ||
      !A->matrix) {
    return NO;
  }
  if (A->columns != B->columns || A->rows != B->rows) {
    return NO;
  }
  double tolerance = 1e-7;
  for (int i = 0; i < A->rows; i++) {
    for (int x = 0; x < A->columns; x++) {
      if (fabs(A->matrix[i][x] - B->matrix[i][x]) > tolerance) {
        return NO;
      }
    }
  }
  return YES;
}

int s21_clone_matrix(matrix_t* src, matrix_t* dst) {
  if (src == NULL || dst == NULL || src->matrix == NULL) {
    return INVALID_MATRIX;
  }
  int res = s21_create_matrix(src->rows, src->columns, dst);
  if (res != SUCCESS) {
    return res;
  }
  for (int i = 0; i < src->rows; i++) {
    for (int j = 0; j < src->columns; j++) {
      dst->matrix[i][j] = src->matrix[i][j];
    }
  }
  return SUCCESS;
}

int s21_sum_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
  if (!A->columns || !A->rows || !B->columns || !B->rows || !B->matrix ||
      !A->matrix) {
    return INVALID_MATRIX;
  }
  if (A->columns != B->columns || A->rows != B->rows) {
    return CALCULATION_ERROR;
  }
  s21_create_matrix(A->rows, A->columns, result);
  for (int i = 0; i < A->rows; i++) {
    for (int x = 0; x < A->columns; x++) {
      result->matrix[i][x] = (A->matrix[i][x] + B->matrix[i][x]);
    }
  }
  return SUCCESS;
}
int s21_sub_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
  if (!A->columns || !A->rows || !B->columns || !B->rows || !B->matrix ||
      !A->matrix) {
    return INVALID_MATRIX;
  }
  if (A->columns != B->columns || A->rows != B->rows) {
    return CALCULATION_ERROR;
  }
  s21_create_matrix(A->rows, A->columns, result);
  for (int i = 0; i < A->rows; i++) {
    for (int x = 0; x < A->columns; x++) {
      result->matrix[i][x] = (A->matrix[i][x] - B->matrix[i][x]);
    }
  }
  return SUCCESS;
}

int s21_mult_number(matrix_t* A, double number, matrix_t* result) {
  if (!A->columns || !A->rows || !A->matrix) {
    return INVALID_MATRIX;
  }
  s21_create_matrix(A->rows, A->columns, result);
  for (int i = 0; i < A->rows; i++) {
    for (int x = 0; x < A->columns; x++) {
      result->matrix[i][x] = (A->matrix[i][x] * number);
    }
  }
  return SUCCESS;
}

int s21_mult_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
  if (!A->columns || !A->rows || !B->columns || !B->rows || !B->matrix ||
      !A->matrix) {
    return INVALID_MATRIX;
  }
  if (A->columns != B->rows) {
    return CALCULATION_ERROR;
  }
  int rows = A->rows;
  int columns = B->columns;
  s21_create_matrix(rows, columns, result);
  for (int i = 0; i < A->rows; i++) {
    for (int x = 0; x < B->columns; x++) {
      double res = 0;
      for (int j = 0; j < A->columns; j++) {
        res += A->matrix[i][j] * B->matrix[j][x];
      }
      result->matrix[i][x] = res;
    }
  }
  return SUCCESS;
}

int s21_transpose(matrix_t* A, matrix_t* result) {
  if (!A->columns || !A->rows) {
    return INVALID_MATRIX;
  }
  s21_create_matrix(A->columns, A->rows, result);
  for (int i = 0; i < A->rows; i++) {
    for (int x = 0; x < A->columns; x++) {
      result->matrix[x][i] = (A->matrix[i][x]);
    }
  }
  return SUCCESS;
}

int s21_calc_complements(matrix_t* a, matrix_t* result) {
  if (!a->columns || !a->rows) {
    return INVALID_MATRIX;
  }
  if (a->columns != a->rows) {
    return CALCULATION_ERROR;
  }
  int rows = a->rows;
  s21_create_matrix(rows, rows, result);
  if (rows == 1) {
    result->matrix[0][0] = 1;
    return SUCCESS;
  }
  for (int i = 0; i < rows; i++) {
    for (int x = 0; x < rows; x++) {
      result->matrix[i][x] = get_matrix_minor(a, i, x) * (pow(-1, (i + x)));
    }
  }
  return SUCCESS;
}

double get_matrix_minor(matrix_t* a, int row, int column) {
  int rows = a->rows;
  int columns = a->columns;
  if (row >= rows || column >= columns) {
    return INVALID_MATRIX;
  }
  if (columns == 1 && rows == 1) {
    return 1.0;
  }
  matrix_t mat;
  s21_create_matrix(rows - 1, columns - 1, &mat);
  int indexA = -1;
  for (int i = 0; i < rows; i++) {
    if (i == row) {
      continue;
    }
    indexA++;
    int indexB = -1;
    for (int x = 0; x < rows; x++) {
      if (x == column) {
        continue;
      }
      indexB++;
      mat.matrix[indexA][indexB] = a->matrix[i][x];
    }
  }
  double minor;
  s21_determinant(&mat, &minor);
  s21_remove_matrix(&mat);
  return minor;
}

static int validate_determinant_input(matrix_t* a, double* result) {
  if (!a || !result || !a->matrix || a->rows <= 0 || a->columns <= 0)
    return INVALID_MATRIX;
  return (a->rows != a->columns) ? CALCULATION_ERROR : SUCCESS;
}

int s21_determinant(matrix_t* a, double* result) {
  int status = validate_determinant_input(a, result);
  if (status != SUCCESS) return status;

  int r = a->rows;
  if (r == 1) {
    *result = a->matrix[0][0];
    return SUCCESS;
  }
  if (r == 2) {
    *result =
        a->matrix[0][0] * a->matrix[1][1] - a->matrix[0][1] * a->matrix[1][0];
    return SUCCESS;
  }

  matrix_t b;
  duplicate_matrix(a, &b);
  double** mat = b.matrix;
  double det = 1;

  for (int i = 0; i < r - 1; i++) {
    int max_row = i;
    for (int x = i + 1; x < r; x++)
      if (fabs(mat[x][i]) > fabs(mat[max_row][i])) max_row = x;

    if (fabs(mat[max_row][i]) < 0.00001) {
      s21_remove_matrix(&b);
      return CALCULATION_ERROR;
    }

    if (max_row != i) {
      det *= -1;
      double* prev_mat = mat[i];
      double* now_mat = mat[max_row];
      mat[i] = now_mat;
      mat[max_row] = prev_mat;
    }

    for (int j = i + 1; j < r; j++) {
      double factor = mat[j][i] / mat[i][i];
      for (int k = 0; k < r; k++) mat[j][k] -= mat[i][k] * factor;
    }
  }

  for (int i = 0; i < r; i++) det *= mat[i][i];
  *result = det;
  s21_remove_matrix(&b);
  return SUCCESS;
}

int s21_inverse_matrix(matrix_t* a, matrix_t* result) {
  matrix_t b;
  matrix_t c;
  double res;
  int det = s21_determinant(a, &res);
  if (det != 0) {
    return det;
  }
  if ((int)res == 0) {
    return INVALID_MATRIX;
  }
  res = 1 / res;
  s21_calc_complements(a, &b);
  s21_transpose(&b, &c);
  s21_mult_number(&c, res, result);
  s21_remove_matrix(&c);
  s21_remove_matrix(&b);
  return SUCCESS;
}