#include "BinaryTree.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <cstddef>

template <typename T>
void BinaryTree<T>::setDepth(int depth)
{
	_depth = depth;
	_tree.resize(depth + 1);
	for (int i = 0; i <= depth; ++i)
		_tree[i].resize(i + 1); // n+1 noeuds au niveau n (arbre recombinant)
}

template <typename T>
void BinaryTree<T>::setNode(int level, int index, T value)
{
	_tree[level][index] = value;
}

template <typename T>
T BinaryTree<T>::getNode(int level, int index) const
{
	return _tree[level][index];
}

template <typename T>
void BinaryTree<T>::display() const
{
	// ostringstream : un double 20.0 s'affiche "20" (comme sur la figure du sujet)
	std::size_t maxLen = 1;
	std::vector<std::vector<std::string>> text(_depth + 1);
	for (int n = 0; n <= _depth; ++n)
	{
		for (int j = 0; j <= n; ++j)
		{
			std::ostringstream oss;
			oss << _tree[n][j];
			std::string s = oss.str();
			maxLen = std::max(maxLen, s.size());
			text[n].push_back(s);
		}
	}

	int w = std::max(2, ((int)maxLen + 2) / 2); // demi-ecart horizontal parent -> enfant
	int offset = (int)maxLen;
	int width = 2 * _depth * w + 2 * offset + 2;
	std::vector<std::string> lines(2 * _depth + 1, std::string(width, ' '));

	// Noeuds : le noeud (n, j) est centre en x = offset + (N - n + 2j) * w
	for (int n = 0; n <= _depth; ++n)
	{
		for (int j = 0; j <= n; ++j)
		{
			int x = offset + (_depth - n + 2 * j) * w;
			int start = x - (int)text[n][j].size() / 2;
			lines[2 * n].replace(start, text[n][j].size(), text[n][j]);
		}
	}

	// Branches : (n, j) est enfant gauche de (n-1, j) et enfant droit de (n-1, j-1)
	for (int n = 1; n <= _depth; ++n)
	{
		for (int j = 0; j <= n; ++j)
		{
			int x = offset + (_depth - n + 2 * j) * w;
			if (j <= n - 1)
				lines[2 * n - 1][x + w / 2] = '/';
			if (j >= 1)
				lines[2 * n - 1][x - w / 2] = '\\';
		}
	}

	for (const std::string& line : lines)
		std::cout << line << std::endl;
}

// Instanciations explicites : necessaires car l'implementation du template est dans ce .cpp.
template class BinaryTree<int>;
template class BinaryTree<double>;
template class BinaryTree<bool>;