#ifndef MATRIX_H
#define MATRIX_H
#include <stdexcept>

using namespace std;
using std::runtime_error;

template <typename E>
class Matrix{
private:
    int rows;
    int columns;
    E **matrix;
public:
    Matrix(int rows,int columns){
        if (rows <= 0 || columns <= 0)
            throw runtime_error("Number of rows and columns must be greater than zero.");
        this->rows = rows;
        this->columns = columns;
        matrix = new E*[rows];
        for (int i = 0; i < rows; i++){
            matrix[i] = new E[columns];
    }
  }
  ~Matrix(){
        for (int i=0; i<rows; i++){
            delete []matrix[i];
        }
        delete [] matrix;
    }
    E getValue(int row, int column){
        if (row<0 || row>= rows)
            throw runtime_error("Invalid Row.");
        if (column<0|| column>= columns)
            throw runtime_error("Invalid Column.");
        return matrix[row][column];
    }
    void setValue(int row, int column, E value){
        if (row<0 || row>= rows)
            throw runtime_error("Invalid Row.");
        if (column<0 || column>= columns)
            throw runtime_error("Invalid Column.");
        matrix[row][column]=value;
    }
    int getRows(){
        return rows;
    }
    int getColumns(){
        return columns;
    }
    void setAll(E value){
        for (int i=0; i<rows; i++){
            for (int j=0; j<columns; j++){
                matrix[i][j]=value;
            }
        }
    }
    void transpose(){
        E **temp;
        temp = new E*[columns];
        for (int i = 0; i < columns; i++){
            temp[i] = new E[rows];
        }
        for (int i=0; i<columns; i++){
            for (int j=0; j<rows; j++){
                temp[i][j]= matrix[j][i];
            }
        }
        for (int i=0; i<rows; i++){
            delete []matrix[i];
        }
        matrix = temp;
        int x = rows;
        rows = columns;
        columns = x;
    }

    void addRow(E value){
        E **temp;
        rows = rows+1;
        temp = new E*[rows];
        for (int i = 0; i < rows; i++){
            temp[i] = new E[columns];
        }
        for (int i=0; i<rows; i++){
            for (int j=0; j<columns; j++){
                if (i!=rows-1){
                    temp[i][j]= matrix[i][j];
                }else{
                    temp[i][j]= value;
                }
            }
        }
        matrix = temp;
    }
    void addColumn(E value){
        E **temp;
        columns = columns+1;
        temp = new E*[rows];
        for (int i = 0; i < rows; i++){
            temp[i] = new E[columns];
        }
        for (int i=0; i<rows; i++){
            for (int j=0; j<columns; j++){
                if (j!=columns-1){
                    temp[i][j]= matrix[i][j];
                }else{
                    temp[i][j]= value;
                }
            }
        }
        matrix = temp;
    }
    void removeRow(int row){
        if (row <0 || row>rows)
            throw runtime_error("The number of the row entered must be valid.");
        E **temp;
        temp = new E*[rows-1];
        for (int i = 0; i < rows; i++){
            if(i>=row){
                temp[i] = matrix[i+1];
            }else{
                temp[i] = matrix[i];
            }
        }
        delete []matrix[row];
        delete []matrix;
        matrix = temp;
        rows= rows-1;
    }

    void removeColumn(int column){
        if (column <0 || column>columns)
            throw runtime_error("The number of the column entered must be valid.");
        transpose();
        removeRow(column);
        transpose();
    }

    void print(){
        for (int i = 0; i < rows; i++){
           for (int j = 0; j < columns; j++){
                cout << matrix[i][j] << "\t";
           }
           cout << endl;
        }
    }

};
#endif // MATRIX_H
