#include <cassert>
#include <climits>
#include "../BigInt.h"

int main() {
	const int values[] = {INT_MIN, -1001, -999, -1, 0, 1, 2, 999, 1000, 1001, 1000000, INT_MAX};
	for (int a : values) {
		for (int b : values) {
			if (b == 0 || (a == INT_MIN && b == -1)) continue;
			BigInt dividend(a), divisor(b), remainder;
			BigInt quotient = dividend.Divide(divisor, remainder);
			assert(quotient == a / b);
			assert(remainder == a % b);
			assert(dividend / b == quotient);
			assert(dividend % divisor == remainder);
		}
	}

	try {
		BigInt(1) / 0;
		return 1;
	} catch (const std::domain_error&) {
		return 0;
	}
}
