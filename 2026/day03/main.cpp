#include <print>
#include <algorithm>
#include <mdspan>

constexpr char input[] {
#embed "input.txt"
};
constexpr std::size_t size_x = std::ranges::find(input, '\n') - std::begin(input) + 1;
constexpr std::size_t size_y = std::size(input) / size_x;
static_assert(std::size(input) % size_x == 0);

int main() {
	constexpr std::mdspan forest(input, size_y, size_x);

	auto num_squares = 0zu, num_rotated = 0zu;

	for (auto y = 0zu; y < size_y - 1; ++y) {
		for (auto x = 0zu; x < size_x - 1; ++x) {
			if (forest[y, x] != '#')
				continue;

			// Found one potential point, find the next one as long as it's within the map bounds
			for (auto i = 1; x + i < size_x && y + i < size_y; ++i) {
				num_squares += forest[y,     x + i] == '#'
				            && forest[y + i, x    ] == '#'
				            && forest[y + i, x + i] == '#';

				// Find rotated points on the Y-axis, as long as the required indices are within the map bounds
				for (auto j = 1; y + i + j < size_y && x >= j; ++j) {
					num_rotated += forest[y + j,     x + i    ] == '#'
					            && forest[y + i + j, x + i - j] == '#'
					            && forest[y + i,     x - j    ] == '#';
				}
			}
		}
	}

	std::println("Solution 1: {}", num_squares);
	std::println("Solution 2: {}", num_squares + num_rotated);
}