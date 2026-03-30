#pragma once

#include <unordered_map>
#include <cstdint>
#include "edge.h"

struct node {
	std::unordered_map<std::uint16_t, edge> edges;
	node* suffix_link;
};
