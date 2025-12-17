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
		for (int i = 0; i < rows; i++)
			data[i] = new T[cols];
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
		cout << endl;
	}
	Matrix<T> operator+(const Matrix<T>& m)
	{
		int min_rows = (rows < m.rows) ? rows : m.rows;
		int min_cols = (cols < m.cols) ? cols : m.cols;

		Matrix result(min_rows, min_cols);

		for (int i = 0; i < min_rows; i++)
			for (int j = 0; j < min_cols; j++)
				result.data[i][j] = data[i][j] + m.data[i][j];

		return result;
	}


	Matrix<T> operator-(const Matrix<T>& m)
	{
		Matrix result(rows, cols);
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				result.data[i][j] = data[i][j] - m.data[i][j];
		return result;
	}

	Matrix<T> operator*(const Matrix<T>& m)
	{
		Matrix result(rows, cols);
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				result.data[i][j] = data[i][j] * m.data[i][j];
		return result;
	}

	Matrix<T> operator/(const Matrix<T>& m)
	{
		Matrix result(rows, cols);
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				result.data[i][j] = data[i][j] / m.data[i][j];
		return result;
	}

	Matrix<T>& operator=(const Matrix<T>& m)
	{
		if (this == &m) return *this;

		freeMemory();

		rows = m.rows;
		cols = m.cols;
		allocateMemory();

		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				data[i][j] = m.data[i][j];

		return *this;
	}


	void MinValue() const
	{
		if (rows == 0 || cols == 0) return;

		T Min = data[0][0];

		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++)
				if (data[i][j] < Min)
				{
					Min = data[i][j];
				}
		}
		cout << " " << Min << endl;
	}

	void MaxValue() const
	{
		if (rows == 0 || cols == 0) return;

		T max = data[0][0];

		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++)
				if (data[i][j] > max)
				{
					max = data[i][j];
				}
		}
		cout << " " << max << endl;
	}


};

int main()
{
	Matrix<int> m(3, 1);

	m.randomFill(1, 9);
	m.print();

	Matrix<int> n(5, 7);
	n.randomFill(1, 9);
	n.print();
	
	Matrix<int> x = m + n;
	x.print();

	x.MinValue();
}


