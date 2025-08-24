#include <iostream>
#include <fstream>

struct Student{
	int id;
	double avarage_score;
};

void quick_sort(Student* st, int high, int low) {
	if (low < high) {
		double pivot = st[high].avarage_score;
		int i = low - 1;
		for (int j = low; j < high; ++j) {
			if (st[j].avarage_score <= pivot) {
				++i;
				std::swap(st[j],st[i]);
			}
		}
		std::swap(st[i+1], st[high]);
		quick_sort(st, i  , low);
		quick_sort(st, high,i + 2);
	}
}
int main(int argc, char* argv[]) {
	std::ifstream in(argv[1]);
	if (!in.is_open()) {
		std::cout << "File can not be opened!\n";
	}

	int n;
	in >> n;
	Student* st = new Student[n];
	for (int i = 0; i < n; ++i) {
		in >> st[i].avarage_score;
		st[i].id = i + 1;
	}
	
	quick_sort(st, n-1 , 0);
	std::cout << st[0].id << " " << st[n / 2].id << " " << st[n - 1].id << '\n';
	delete[]st;
	in.close();
}
