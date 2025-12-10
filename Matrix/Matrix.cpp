#include <iostream>
using namespace std;

template <typename T>
class Matrix
{
	int rows;
	int cols;
	T** data;

	void allocateMemory()
	{
		data = new T * [rows];
		for (size_t i = 0; i < rows; i++)
		{
			data[i] = new T * [cols];
		}
	}
	void freeMemory()
	{
		if (data)
		{
			for (size_t i = 0; i < rows; i++)
			{
				delete[]data[i];
			}
			delete[]data;
			data = nullptr;
		}
	}
public:
	Matrix(int r, int c) : rows(r), cols(c)
	{
		allocateMemory();
	}
	Matrix() : rows(0), cols(0), data(nullptr) {}
	Matrix(const Matrix& m) {
		rows = m.rows;
		cols = m.cols;
		allocateMemory();
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				data[i][j] = m.data[i][j];
	}
	~Matrix()
	{
		freeMemory();
	}
	void input()
	{
		cout << "Enter elements for a " << rows << "x" << cols << " matrix:\n";
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				cin >> data[i][j];
	}
	void randomFill(T minVal = 0, T maxVal = 100)
	{
		srand(time(NULL));
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				data[i][j] = minVal + rand() % (maxVal - minVal + 1);

	}

	void print() const
	{
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++)
				cout << " " << data[i][j] << " ";
			cout << endl;
		}
	}
	Matrix<T> operator+(const Matrix<T>& m)
	{
		Matrix result(rows, cols);
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				result.data[i][j] = data[i][j] + m.data[i][j];
		return result;
	}

};

int main()
{

}

