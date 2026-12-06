#ifndef EQEMU_CAMP_PLACEMENT_H
#define EQEMU_CAMP_PLACEMENT_H

#include "map.h"

#include <algorithm>
#include <array>
#include <optional>

inline std::optional<float> FindCampPlacementGround(
	const Map& map, const glm::vec3& origin, float sample_radius, float maximum_slope_delta
)
{
	const std::array<glm::vec2, 5> offsets = {{
		{0.0f, 0.0f},
		{sample_radius, 0.0f}, {-sample_radius, 0.0f},
		{0.0f, sample_radius}, {0.0f, -sample_radius}
	}};
	std::array<float, offsets.size()> heights = {};
	for (size_t i = 0; i < offsets.size(); ++i) {
		glm::vec3 sample(origin.x + offsets[i].x, origin.y + offsets[i].y, origin.z);
		heights[i] = map.FindBestZ(sample, nullptr);
		if (heights[i] == BEST_Z_INVALID) {
			return std::nullopt;
		}
	}
	const auto [low, high] = std::minmax_element(heights.begin(), heights.end());
	return *high - *low <= maximum_slope_delta ? std::optional<float>(heights[0]) : std::nullopt;
}

#endif
