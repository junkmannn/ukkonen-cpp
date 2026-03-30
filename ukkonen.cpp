#pragma once

#include "ukkonen.h"

#include <vector>
#include <utility>
#include <cstdint>
#include <climits>
#include "node.h"
#include "edge.h"

ukkonen::ukkonen() {
	root_node.suffix_link = &root_node;
	active_node = &root_node;
	active_edge = &empty_edge;
	active_length = 0;
	remainder = 0;

	empty_edge.begin = 0;
	empty_edge.end = 0;
	empty_edge.node = &root_node;
}

ukkonen::ukkonen(ukkonen&& other) noexcept : 
	text(std::move(other.text)),
	root_node(std::move(other.root_node)),
	empty_edge(std::move(other.empty_edge)),
	active_node(std::move(other.active_node)),
	active_edge(std::move(other.active_edge)),
	active_length(std::move(other.active_length)),
	remainder(std::move(other.remainder)) {

}

ukkonen::~ukkonen() {
	// TODO
}

void ukkonen::append(const std::uint16_t* s, int length) {
	for (int i = 0; i < length; ++i) {
		append(s[i]);
	}
}

void ukkonen::append(std::uint16_t c) {
	text.push_back(c);
	++remainder;

	if (active_length == active_edge->length()) {
		active_node = active_edge->node;
		active_length = 0;

		edge* edge = &active_node->edges[c];

		if (edge->end == 0) {
			edge->begin = text.size() - 1,
			edge->end = INT_MAX;
			create_suffixes(active_node);
		} else {
			active_edge = edge;
			active_length = 1;
		}
	} else if (c == text[active_edge->begin + active_length]) {
		++active_length;
	} else {
		create_suffixes(create_internal_node());
	}
}

void ukkonen::create_suffixes(node* stale_node) {
	for (--remainder; remainder > 0; --remainder) {
		if (active_node->suffix_link == &root_node) {
			active_length = remainder - 1;
		}

		active_edge = &empty_edge;
		active_edge->node = active_node->suffix_link;

		while (active_length > active_edge->length()) {
            active_length -= active_edge->length();
            active_node = active_edge->node;
            active_edge = &active_node->edges[text[text.size() - active_length - 1]];
		}

		if (active_length == active_edge->length()) {
			active_node = active_edge->node;
			active_length = 0;
			stale_node = stale_node->suffix_link = active_node;

			edge* edge = &active_node->edges[text.back()];

			if (edge->end == 0) {
				edge->begin = text.size() - 1,
				edge->end = INT_MAX;
			} else {
				active_edge = edge;
				active_length = 1;
				return;
			}
		} else {
			stale_node = stale_node->suffix_link = create_internal_node();
		}
	}
}

node* ukkonen::create_internal_node() {
	int next_active_position = active_edge->begin + active_length;
	node* new_node = new node;

	new_node->edges[text.back()] = {
		(int)text.size() - 1,
		INT_MAX
	};
	new_node->edges[text[next_active_position]] = {
		next_active_position,
		active_edge->end,
		active_edge->node
	};
	new_node->suffix_link = &root_node;

	active_edge->node = new_node;
	active_edge->end = next_active_position;

	return active_edge->node;
}
