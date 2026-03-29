#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int SIZE = 4;

class Matrix {
private:
    int data[SIZE][SIZE];

public:
    // Read matrix from file stream
    bool readFromStream(istream& in) {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (!(in >> data[i][j])) {
                    return false;
                }
            }
        }
        return true;
    }

    // Display matrix
    void display() const {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                cout << setw(4) << data[i][j];
            }
            cout << endl;
        }
    }

    // Addition
    Matrix operator+(const Matrix& other) const {
        Matrix result;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                result.data[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return result;
    }

    // Multiplication
    Matrix operator*(const Matrix& other) const {
        Matrix result;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                result.data[i][j] = 0;
                for (int k = 0; k < SIZE; k++) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    // Diagonal sum
    int sumOfDiagonals() const {
        int sum = 0;
        for (int i = 0; i < SIZE; i++) {
            sum += data[i][i];
            sum += data[i][SIZE - 1 - i];
        }
        return sum;
    }

    // Swap rows
    void swapRows(int r1, int r2) {
        if (r1 < 0 || r1 >= SIZE || r2 < 0 || r2 >= SIZE) {
            cout << "Invalid row indices" << endl;
            return;
        }

        for (int j = 0; j < SIZE; j++) {
            int temp = data[r1][j];
            data[r1][j] = data[r2][j];
            data[r2][j] = temp;
        }
    }
};

int main() {
    ifstream fin("matrix-data.txt");

    if (!fin) {
        cout << "Error opening file." << endl;
        return 1;
    }

    Matrix mat1, mat2;

    // Read both matrices (no size line in file)
    if (!mat1.readFromStream(fin) || !mat2.readFromStream(fin)) {
        cout << "Error reading data." << endl;
        return 1;
    }

    cout << "Matrix 1:" << endl;
    mat1.display();

    cout << "\nMatrix 2:" << endl;
    mat2.display();

    Matrix sum = mat1 + mat2;
    cout << "\nSum:" << endl;
    sum.display();

    Matrix product = mat1 * mat2;
    cout << "\nProduct:" << endl;
    product.display();

    cout << "\nDiagonal sum (Matrix 1): " << mat1.sumOfDiagonals() << endl;

    mat1.swapRows(0, 2);
    cout << "\nMatrix 1 after swapping rows 0 and 2:" << endl;
    mat1.display();

    return 0;
}