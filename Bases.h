#pragma once
#include <cstdint>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>
#include "BigInt.h"

// Основания больше единицы. Ноль означает, что нужен BigInt.
inline std::uint64_t SmallBase(const BigInt& base) {
	std::uint64_t value = 0;
	for (int i = base.size; i > 0; i--) {
		if (value > (std::numeric_limits<std::uint64_t>::max() - base.data[i]) / Osn) return 0;
		value = value * Osn + base.data[i];
	}
	return value;
}

inline bool PairCoPrime(BigInt a, BigInt b) {
	while (b != 0) {
		BigInt tmp = a % b;
		a = std::move(b);
		b = std::move(tmp);
	}
	return a == 1;
}

inline bool NotCoPrime(const BigInt* bases, int n) {
	std::vector<std::uint64_t> small(n);
	for (int i = 0; i < n; i++) small[i] = SmallBase(bases[i]);
	for (int i = 0; i < n - 1; i++) {
		for (int j = i + 1; j < n; j++) {
			if (small[i] && small[j]) {
				if (std::gcd(small[i], small[j]) != 1) return true;
			} else if (!PairCoPrime(bases[i], bases[j])) return true;
		}
	}
	return false;
}
