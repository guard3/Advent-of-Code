#include <print>
#include <ranges>
#include <algorithm>
#include <vector>

char input[] {
#embed "input.txt"
};

constexpr char waypoints[] { 'o', 'y', 'g', 'b', 'v', 'r' };
constexpr auto wp_begin = std::begin(waypoints);
constexpr auto wp_end = std::end(waypoints);
constexpr auto wp_size = std::size(waypoints);

int main() {
	std::println("Solution 1: {}", std::ranges::fold_left(input, 0zu, [last_wp = wp_end - 1](std::size_t total, char waypoint) mutable {
		// Find the next waypoint; ignore potentially bad characters
		auto it = std::ranges::find(waypoints, waypoint);
		if (it == wp_end)
			return total;

		// Calculate distance traveled, and wrap around if needed
		auto dist = it - std::exchange(last_wp, it);
		return total + (dist > 0 ? 0 : wp_size) + dist;
	}));

	// Count the number of occurrences for each waypoint
	std::ranges::sort(input);
	auto counted = input | std::views::chunk_by(std::equal_to{})
	                     | std::views::transform([](auto&& chunk) { return std::pair{ chunk.front(), chunk.size() }; })
	                     | std::ranges::to<std::vector>();

	// Sort the waypoint+count pair by distance, starting from r
	std::ranges::sort(counted, std::greater{}, [](auto&& chunk) {
		return std::ranges::find(waypoints, chunk.first);
	});

	std::println("Solution 2: {}", std::ranges::fold_left(counted, 0zu, [last_wp = wp_end - 1](std::size_t total, auto&& chunk) mutable {
		auto [waypoint, num] = chunk;
		// Find the next waypoint; ignore potentially bad characters or empty chunks
		auto it = std::ranges::find(waypoints, waypoint);
		if (it == wp_end || num == 0)
			return total;

		// The next result is the distance until the new waypoint + the maximum distance for each remaining waypoint
		auto dist = it - std::exchange(last_wp, it);
		return total + wp_size * (num - (dist > 0)) + dist;
	}));
}