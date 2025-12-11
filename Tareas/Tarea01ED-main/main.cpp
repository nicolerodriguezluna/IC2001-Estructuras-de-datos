#include <iostream>
#include "Matrix.h"
using namespace std;

int main()
{
    int rows;
    int columns;
    int value;
    int column;
    int row;
    cout << "This program implements a dynamic matrix, through which you can do different things by entering positive integers." ;
    cout << "Enter a number of rows for the matrix: " ;
    cin >> rows;
    cout << "Enter a number of columns for the matrix: " ;
    cin >> columns;

    Matrix<int> *matrix = new Matrix<int>(rows,columns);
    for (int i = 0; i < matrix->getRows(); i++){
        for (int j = 0; j < matrix->getColumns(); j++){
            matrix->setValue(i, j, i+j);
        }
    }
    for (int i = 0; i < matrix->getRows(); i++){
        for (int j = 0; j < matrix->getColumns(); j++){
            cout << matrix->getValue(i,j) << "\t";
        }
        cout << endl;
    }

    cout << "Enter the number that the new row has: ";
    cin >> value;
    matrix->addRow(value);
    matrix->print();

    cout << "The matrix transpose:"<< endl;
    matrix->transpose();
    matrix->print();

    cout << "Enter the number that the new column has:  ";
    cin >> value;
    matrix->addColumn(value);
    matrix->print();

    cout << "Enter the row number to delete: ";
    cin >> row;
    matrix->removeRow(row);
    matrix->print();

    cout << "Enter the column number to delete: ";
    cin >> column;
    matrix->removeColumn(column);
    matrix->print();

    cout << "Enter the number that is in the entire matrix: ";
    cin >> value;
    matrix->setAll(value);
    matrix->print();

    delete matrix;
    return 0;
}
