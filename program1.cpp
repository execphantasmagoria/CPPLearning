#include<iostream>
#include<stdlib.h>
#include <vector>

using namespace std;

class KindredMatrix
{
    private:
        vector<vector<int>> matrix;
    public:
        [[nothrow]] const vector<vector<int>>& getMatrix() const
        {
            return matrix;
        }

        void SetMatrix(const vector<vector<int>>& mat)
        {
            matrix = mat;
        }

        void SetMatrixAtPos(int row, int col, int value)
        {
            if (row >= matrix.size() || col >= matrix[0].size())
            {
                cout << "Error: Index out of bounds." << endl;
                return;
            }
            matrix[row][col] = value;
        }
        
        void Transpose()
        {
            vector<vector<int>> transposed(matrix[0].size(), vector<int>(matrix.size()));
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < matrix[i].size(); ++j)
                {
                    transposed[j][i] = matrix[i][j];
                }
            }
            matrix = transposed;
        }
        static void Transpose(KindredMatrix& mat)
        {
            vector<vector<int>> transposed(mat.getMatrix()[0].size(), vector<int>(mat.getMatrix().size()));
            for (size_t i = 0; i < mat.getMatrix().size(); ++i)
            {
                for (size_t j = 0; j < mat.getMatrix()[i].size(); ++j)
                {
                    transposed[j][i] = mat.getMatrix()[i][j];
                }
            }
            mat.SetMatrix(transposed);
        }
        
        void DotProduct(const KindredMatrix& other)
        {
            if (matrix[0].size() != other.getMatrix()[0].size())
            {
                cout << "Error: Incompatible dimensions for dot product." << endl;
                return;
            }
            vector<vector<int>> result(matrix.size(), vector<int>(other.getMatrix()[0].size(), 0));
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < other.getMatrix()[0].size(); ++j)
                {
                    for (size_t k = 0; k < matrix[0].size(); ++k)
                    {
                        result[i][j] += matrix[i][k] * other.getMatrix()[k][j];
                    }
                }
            }
            matrix = result;
        }
        
        void Add(int scalar)
        {
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < matrix[i].size(); ++j)
                {
                    matrix[i][j] += scalar;
                }
            }
        }

        void Add(const KindredMatrix& other)
        {
            if (matrix.size() != other.getMatrix().size() || matrix[0].size() != other.getMatrix()[0].size())
            {
                cout << "Error: Incompatible dimensions for addition." << endl;
                return;
            }
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < matrix[i].size(); ++j)
                {
                    matrix[i][j] += other.getMatrix()[i][j];
                }
            }
        }

        void operator+(int scalar)
        {
            Add(scalar);
        }
        void operator+(const KindredMatrix& other)
        {
            Add(other);
        }   

        void Multiply(int scalar)
        {
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < matrix[i].size(); ++j)
                {
                    matrix[i][j] *= scalar;
                }
            }
        }
        void operator*(int scalar)
        {
            Multiply(scalar);
        }
        void operator*(const KindredMatrix& other)
        {
            Multiply(other);
        }
        void Multiply(const KindredMatrix& other)
        {
            if (matrix[0].size() != other.getMatrix().size())
            {
                cout << "Error: Incompatible dimensions for multiplication." << endl;
                return;
            }
            vector<vector<int>> result(matrix.size(), vector<int>(other.getMatrix()[0].size(), 0));
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < other.getMatrix()[0].size(); ++j)
                {
                    for (size_t k = 0; k < matrix[0].size(); ++k)
                    {
                        result[i][j] += matrix[i][k] * other.getMatrix()[k][j];
                    }
                }
            }
            matrix = result;
        }
        static void IsSymmetric(const KindredMatrix& mat)
        {
            if (mat.getMatrix().size() != mat.getMatrix()[0].size())
            {
                cout << "Matrix is not square, hence not symmetric." << endl;
                return;
            }
            for (size_t i = 0; i < mat.getMatrix().size(); ++i)
            {
                for (size_t j = 0; j < mat.getMatrix()[i].size(); ++j)
                {
                    if (mat.getMatrix()[i][j] != mat.getMatrix()[j][i])
                    {
                        cout << "Matrix is not symmetric." << endl;
                        return;
                    }
                }
            }
            cout << "Matrix is symmetric." << endl;
        }
        
        void IsSymmetric()
        {
            if (matrix.size() != matrix[0].size())
            {
                cout << "Matrix is not square, hence not symmetric." << endl;
                return;
            }
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < matrix[i].size(); ++j)
                {
                    if (matrix[i][j] != matrix[j][i])
                    {
                        cout << "Matrix is not symmetric." << endl;
                        return;
                    }
                }
            }
            cout << "Matrix is symmetric." << endl;
        }

        void ZeroAllValues()
        {
            for (size_t i = 0; i < matrix.size(); ++i)
            {
                for (size_t j = 0; j < matrix[i].size(); ++j)
                {
                    matrix[i][j] = 0;
                }
            }
        }

        void Display() const
        {
            for (const auto& row : matrix)
            {
                for (const auto& val : row)
                {
                    cout << val << " ";
                }
                cout << endl;
            }
        }   

        static void Display(const KindredMatrix& mat)
        {
            for (const auto& row : mat.getMatrix())
            {
                for (const auto& val : row)
                {
                    cout << val << " ";
                }
                cout << endl;
            }
        }
};

int main()
{
    KindredMatrix mat1;
    vector<vector<int>> data = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    mat1.SetMatrix(data);
    KindredMatrix mat2;
    vector<vector<int>> data2 = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    mat2.SetMatrix(data2);
    mat1.IsSymmetric();
    cout << endl;
    KindredMatrix::IsSymmetric(mat2);
    cout << endl;
    mat1.Add(10);
    mat1.Display();
    cout << endl;
    mat1.Add(mat2);
    mat1.Display();
    cout << endl;
    mat1 + mat2;
    mat1.Display();

    return 0;
}