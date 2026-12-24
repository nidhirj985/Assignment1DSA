#include <stdio.h>
#define MAX 50
/* Ask the user for a normal matrix and store it in sparse form */
void readSparse(int s[MAX][3]) {
 int rows, cols, i, j, value, k = 1;
 printf("Enter rows and columns: ");
 scanf("%d %d", &rows, &cols);
 printf("Enter the %d elements:\n", rows * cols);
 for (i = 0; i < rows; i++) {
 for (j = 0; j < cols; j++) {
 scanf("%d", &value);
 if (value != 0) { /* keep only non-zero values */
 s[k][0] = i;
 s[k][1] = j;
 s[k][2] = value;
 k++;
 }
  }
 }
 s[0][0] = rows;
 s[0][1] = cols;
 s[0][2] = k - 1;
}
/* Print a sparse table */
void printSparse(int s[MAX][3]) {
 int k;
 printf(" %d x %d matrix, %d non-zero\n", s[0][0], s[0][1], s[0][2]);
 for (k = 1; k <= s[0][2]; k++)
 printf(" row %d, col %d, value %d\n", s[k][0], s[k][1], s[k][2]);
}
/* c = a + b */
void addSparse(int a[MAX][3], int b[MAX][3], int c[MAX][3]) {
 int i = 1, j = 1, k = 1, x, sum;
 int posA, posB;
 while (i <= a[0][2] && j <= b[0][2]) {
 /* turn (row, col) into one number so we can compare positions */
 posA = a[i][0] * a[0][1] + a[i][1];
 posB = b[j][0] * b[0][1] + b[j][1];
 if (posA < posB) { /* only a has this position */
 for (x = 0; x < 3; x++) c[k][x] = a[i][x];
 i++; k++;
 } else if (posB < posA) { /* only b has this position */
 for (x = 0; x < 3; x++) c[k][x] = b[j][x];
 j++; k++;
 } else { /* both have it: add the values */
 sum = a[i][2] + b[j][2];
 if (sum != 0) { /* skip if the sum is zero */
 c[k][0] = a[i][0];
 c[k][1] = a[i][1];
 c[k][2] = sum;
 k++;
 }
 i++; j++;
 }
 }
 while (i <= a[0][2]) { /* copy what is left of a */
 for (x = 0; x < 3; x++) c[k][x] = a[i][x];
 i++; k++;
 }
 while (j <= b[0][2]) { /* copy what is left of b */
 for (x = 0; x < 3; x++) c[k][x] = b[j][x];
 j++; k++;
 }
 c[0][0] = a[0][0];
 c[0][1] = a[0][1];
 c[0][2] = k - 1;
}
/* t = transpose of a: every (row, col, value) becomes (col, row, value) */
void transposeSparse(int a[MAX][3], int t[MAX][3]) {
 int i;
 t[0][0] = a[0][1]; /* rows and columns swap places */
 t[0][1] = a[0][0];
 t[0][2] = a[0][2]; /* number of non-zero values stays the same */
 for (i = 1; i <= a[0][2]; i++) {
 t[i][0] = a[i][1]; /* new row = old column */
 t[i][1] = a[i][0]; /* new col = old row */
 t[i][2] = a[i][2]; /* value stays the same */
 }
 }
int main(void) {
 int x[MAX][3], y[MAX][3], result[MAX][3];
 int choice;
 do {
 printf("\n1. Add two matrices\n");
 printf("2. Transpose a matrix\n");
 printf("0. Exit\n");
 printf("Choice: ");
 scanf("%d", &choice);
 if (choice == 1) {
 printf("\nFirst matrix:\n");
 readSparse(x);
 printf("\nSecond matrix:\n");
 readSparse(y);
 if (x[0][0] != y[0][0] || x[0][1] != y[0][1]) {
 printf("Error: both matrices must be the same size.\n");
 } else {
 addSparse(x, y, result);
 printf("\nSum in sparse form:\n");
 printSparse(result);
 }
 } else if (choice == 2) {
 printf("\nEnter the matrix:\n");
 readSparse(x);
 transposeSparse(x, result);
 printf("\nTranspose in sparse form:\n");
 printSparse(result);
 }
 } while (choice != 0);
  return 0;
}
