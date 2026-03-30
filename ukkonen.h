#pragma once

#include <vector>
#include <cstdint>
#include "node.h"
#include "edge.h"

class ukkonen {
public:
	ukkonen();
	ukkonen(const ukkonen&) = delete; // TODO: implement eventually
	ukkonen(ukkonen&& other) noexcept;
	~ukkonen();
	ukkonen& operator=(const ukkonen&) = delete; // TODO: implement eventually
	ukkonen& operator=(ukkonen&&) = delete; // TODO: implement eventually
	void append(std::uint16_t c);
	void append(const std::uint16_t* s, int length);

private:
	void create_suffixes(node* stale_node);
	node* create_internal_node();

	std::vector<std::uint16_t> text;
	node root_node; // TODO: dynamically allocate it (makes moving easier)
	edge empty_edge; // TODO: dynamically allocate it (makes moving easier)
	node* active_node;
	edge* active_edge;
	int active_length;
	int remainder;
};
