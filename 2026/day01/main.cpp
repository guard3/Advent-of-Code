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
	const char *begin = str.data(), *end = begin + str.size();

	std::uint64_t ret;
	if (auto [p, e] = std::from_chars(begin, end, ret); e != std::errc{} || p != end) {
		std::unreachable();
	}
	return ret;
};

int main() {
	// Convert the input bytes to a sequence of ids as integers
	auto input = input_bytes | std::views::split('\n')
	                         | std::views::filter([](auto&& seq) { return !seq.empty(); })
	                         | std::views::transform(to_int)
	                         | std::ranges::to<std::vector>();

	// Count the number of occurrences of each id
	std::ranges::sort(input);
	auto counted = input | std::views::chunk_by(std::equal_to{})
	                     | std::views::transform([](auto&& seq) { return std::pair{ seq.front(), seq.size() }; })
	                     | std::ranges::to<std::vector>();

	// Sort id+count pairs from most to least common
	using pair_type = decltype(counted)::value_type;
	std::ranges::sort(counted, std::greater{}, &pair_type::second);

	// Multiply the first 3 (most common) ids
	std::println("Solution 1: {}", std::ranges::fold_left(counted | std::views::take(3)
	                                                              | std::views::transform(&pair_type::first), 1, std::multiplies{}));

	// Multiply the last 3 (least common) ids
	std::println("Solution 2: {}", std::ranges::fold_left(counted | std::views::reverse
	                                                              | std::views::take(3)
	                                                              | std::views::transform(&pair_type::first), 1, std::multiplies{}));
}