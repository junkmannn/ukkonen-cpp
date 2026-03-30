#pragma once

struct node;

struct edge {
	int begin;
	int end;
	node* node;

	int length() { return end - begin; };
};
