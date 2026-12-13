#include <print>
#include <string_view>
#include <ranges>
#include <charconv>
#include <vector>
#include <algorithm>

constexpr char input_bytes[] {
#embed "input.txt"
};

constexpr auto to_int = [](auto&& seq) {
	std::string_view str(seq);
	const char* begin = std::to_address(str.begin()), *end = std::to_address(str.end());

	std::uint64_t ret;
	if (auto [p, e] = std::from_chars(begin, end, ret); e != std::errc{} || p != end) {
		std::unreachable();
	}
	return ret;
};

struct pair {
	std::uint64_t id;
	std::size_t count;

	constexpr auto operator<=>(const pair& o) const noexcept { return count <=> o.count; }
};

int main() {
	// Convert the input bytes to a sequence of ids as integers
	std::vector input(std::from_range, std::string_view(input_bytes, std::size(input_bytes))
	                                 | std::views::split('\n')
	                                 | std::views::filter([](auto&& seq) { return !std::empty(seq); })
	                                 | std::views::transform(to_int));

	// Collect pairs of ids + number of occurrences
	auto [min_id, max_id] = std::ranges::minmax(input);
	std::vector counted(std::from_range, std::views::iota(min_id, max_id + 1)
	                                   | std::views::transform([&input](std::uint64_t id) {
	                                         return pair{
	                                             .id = id,
	                                         	 .count = static_cast<std::size_t>(std::ranges::count(input, id))
	                                         };
	                                     })
	                                   | std::views::filter([](const pair& p) { return p.count != 0; }));

	// Sort pairs from most to least common
	std::ranges::sort(counted, std::greater{});

	// For solution 1, we just multiply the first 3 (most common) ids
	std::println("Solution 1: {}", std::ranges::fold_left(counted | std::views::take(3)
	                                                              | std::views::transform(&pair::id), 1, std::multiplies{}));

	// For solution 2, we reverse the view to multiply the last 3 (least common) ids
	std::println("Solution 2: {}", std::ranges::fold_left(counted | std::views::reverse
	                                                              | std::views::take(3)
	                                                              | std::views::transform(&pair::id), 1, std::multiplies{}));
}