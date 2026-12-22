#include <iostream>
#include <locale.h>
#include <vector>
#include "BigInt.h"
using namespace std;
vector<BigInt> PolyodicCode(BigInt number, BigInt* bases, int size) {
	vector<BigInt> res(size);
	for (int i = 0; i < size; i++) {
		res[i] = number % bases[i];
		number = number / bases[i];
	}
	return res;
}
bool PairCoPrime(BigInt a, BigInt b) {
	while (b != 0) {
		BigInt tmp = a % b;
		a = b;
		b = tmp;
	}
	return a == 1;
}
int NotCoPrime(BigInt* bases, int n) {
	for (int i = 0; i < n - 1; i++) {
		for (int j = i + 1; j < n; j++) {
			if (!PairCoPrime(bases[i], bases[j])) return 1;
		}
	}
	return 0;
}
void bubbleSort(BigInt arr[], int n) {
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (arr[j] > arr[j + 1]) {
				BigInt temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}
}
int main() {
	setlocale(LC_ALL, "Russian");
	BigInt number;
	int size = 0;
	cout << "Введите количество оснований: ";
	if (!(cin >> size) || size <= 0 || size > 1000) {
		cout << "Количество оснований должно быть от 1 до 1000!" << endl;
		return 1;
	}
	vector<BigInt> bases(size);
	BigInt err = 1;
	cout << "Введите основания: " << endl;
	for (int i = 0; i < size; i++) {
		if (!(cin >> bases[i]) || bases[i] <= 1) {
			cout << "Основания должны быть больше единицы!" << endl;
			return 1;
		}
		if (err.size + bases[i].size >= 1000) {
			cout << "Слишком большое произведение оснований!" << endl;
			return 1;
		}
		err = err * bases[i];
	}
	if (NotCoPrime(bases.data(), size)) {
		cout << "Основания должны быть взаимно просты! " << endl;
		return 1;
	}
	cout << "Введите число: ";
	if (!(cin >> number) || number <= 0) {
		cout << "Число должно быть натуральным!" << endl;
		return 1;
	}
	if (number >= err) {
		cout << "Слишком большое число! " << endl;
		return 1;
	}
	bubbleSort(bases.data(), size);
	vector<BigInt> res = PolyodicCode(number, bases.data(), size);
	cout << "Ответ: (";
	for (int i = 0; i < size; i++) {
		cout << res[i];
		if (i != size - 1) {
			cout << ", ";
		}
	}
	cout << ")" << endl;
	return 0;
}