#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <cstdint>
#include "ukkonen.h"

int main() {
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_int_distribution<std::mt19937::result_type> dist(97, 122);

	std::vector<std::uint16_t> text;
	int length = 1000000;

    for (int i = 0; i < length; ++i) {
		text.push_back(dist(rng));
    }

	auto t1 = std::chrono::high_resolution_clock::now();

	ukkonen ukkonen;
	ukkonen.append(text.data(), length);

	auto t2 = std::chrono::high_resolution_clock::now();

	std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count() << '\n';

	return 0;
}
