#include <iostream>
long long partition(int lhs, int rhs);

int main() {
	int n = 0;
	int k = 0;
	std::cin >> n >> k;
	std::cout << partition(n, k);
	return 0;
}

long long partition(int lhs, int rhs) {
	/* Здесь ваш код */
	long long* dp_in = new long long[lhs + 1];
	
	for (int i = 0; i <= lhs; ++i) {
		dp_in[i] = 1;
	}
	
	for (int j = 2; j <= rhs; ++j) {
		long long old = 1;
		for (int i = 0; i <= lhs; ++i) {
			if (i == j) {
				dp_in[i] = 1;
			}
			else if (j > i) {
				dp_in[i] = 0;
			}
			else {
				long long tmp = dp_in[i];
				dp_in[i] = dp_in[i - j] + old;
				old = tmp;
			}
		}	
	}
	long long res = dp_in[lhs];
	delete[] dp_in;
	
	return res;

}
