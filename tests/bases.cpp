#include <cassert>
#include <sstream>
#include "../Bases.h"

int main() {
	BigInt bases[] = {25, 16, 9};
	assert(!NotCoPrime(bases, 3));
	bases[2] = 15;
	assert(NotCoPrime(bases, 3));
	assert(!NotCoPrime(bases, 1));

	std::istringstream input("18446744073709551615 18446744073709551616 18446744073709551617");
	input >> bases[0] >> bases[1] >> bases[2];
	assert(input);
	assert(SmallBase(bases[0]) == UINT64_MAX);
	assert(SmallBase(bases[1]) == 0);
	assert(SmallBase(bases[2]) == 0);
	assert(!NotCoPrime(bases, 3));

	bases[1] = 3;
	assert(NotCoPrime(bases, 2));
	bases[1] = 2;
	assert(!NotCoPrime(bases + 1, 2));
	std::istringstream even("18446744073709551618");
	even >> bases[2];
	assert(even);
	bases[1] = 3;
	assert(NotCoPrime(bases + 1, 2));
	bases[1] = bases[2];
	assert(NotCoPrime(bases + 1, 2));
}
