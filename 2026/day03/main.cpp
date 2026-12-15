#include <print>
#include <ranges>
#include <algorithm>
#include <vector>
#include <mdspan>

constexpr char input[] {
#embed "input.txt"
};
constexpr std::size_t size_x = std::ranges::find(input, '\n') - std::begin(input) + 1;
constexpr std::size_t size_y = std::size(input) / size_x;
static_assert(std::size(input) % size_x == 0);

int main() {
	std::mdspan forest(input, size_y, size_x);

	auto num_squares = 0zu;

	for (auto y = 0zu; y < size_y - 1; ++y) {
		for (auto x = 0zu; x < size_x - 1; ++x) {
			if (forest[y, x] != '#')
				continue;

			for (auto i = x + 1; i < size_x; ++i) {
				if (forest[y, i] != '#')
					continue;

				for (auto j = y + 1; j < size_y; ++j) {
					if (forest[j, i] != '#')
						continue;

					num_squares += forest[j, x] == '#' && i - x == j - y;
				}
			}
		}
	}

	std::println("Solution 1: {}", num_squares);
}