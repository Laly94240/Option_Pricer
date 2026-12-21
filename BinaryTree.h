#pragma once
#include <vector>

template <typename T>
class BinaryTree
{
public:
	void setDepth(int depth);
	void setNode(int level, int index, T value);
	T getNode(int level, int index) const;
	void display() const;

private:
	std::vector<std::vector<T>> _tree;
	int _depth = 0;
};