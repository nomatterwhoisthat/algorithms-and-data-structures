#include <iostream>
#include <fstream>

void radix_sort(char** A, int n, int m, int k) {
	int counter = 0;
	char** B = new char* [n + 1];

	for (int i = m - 1; i >= 0; --i, ++counter) {
		if (counter == k) {
			break;
		}
		int C[256]{ 0 };
		for (int j = 0; j < n; ++j) {
			int val = int(A[j][i]);
			++C[val];
		}
		int count = 0;
		for (int j = 0; j < 256; ++j) {
			int tmp = C[j];
			C[j] = count;
			count += tmp;
		}

		for (int j = 0; j < n; ++j) {
			int val = int(A[j][i]);
			B[C[val]] = A[j];
			++C[val];
		}
		for (int j = 0; j < n; ++j) {
			A[j] = B[j];
		}

	}
	delete[] B;
	/*for (int i = 0; i < n; ++i) {
		std::cout << A[i][0];
	}*/

}

int main(int atgc, char* argv[])
{
	std::ifstream in(argv[1]);
	if (!in.is_open()) {
		std::cerr << "File can not be opened!\n";
		return -1;
	}

	int num;
	in >> num;
	int len;
	in >> len;
	int phase;
	in >> phase;

	char** strings = new char* [num + 1];
	for (int i = 0; i < num; ++i)
	{
		strings[i] = new char[len + 1];
	}

	for (int i = 0; i < len; ++i)
	{
		for (int j = 0; j < num; ++j)
		{
			in >> strings[j][i];
		}
	}
	radix_sort(strings, num, len, phase);
	std::ofstream out(argv[2]);
	if (!out.is_open()) {
		std::cerr << "File can not be opened!\n";
		return -2;
	}

	for (int i = 0; i < num; ++i) {
		out << strings[i][0];
	}

	for (int i = 0; i < num; ++i) {
		delete[]strings[i];
	}
	delete[]strings;

	in.close();
	out.close();
}
