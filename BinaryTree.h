#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <iostream>

template <typename T>
class BinaryTree
{
public:
	void setDepth(int depth);
	void setNode(int level, int index, T value);
	T getNode(int level, int index) const;
	void display() const;

private:
	int _depth = 0;
	std::vector<std::vector<T>> _tree;
};

template <typename T>
void BinaryTree<T>::setDepth(int depth)
{
	_depth = depth;
	_tree.resize(depth + 1);          // N+1 niveaux : n = 0..N
	for (int n = 0; n <= depth; ++n)
		_tree[n].resize(n + 1);       // le niveau n a n+1 noeuds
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
	// 1) Triangle simple : une ligne par niveau, n+1 valeurs
	for (int n = 0; n <= _depth; ++n)
	{
		for (int i = 0; i <= n; ++i)
			std::cout << _tree[n][i] << " ";
		std::cout << std::endl;
	}
	std::cout << std::endl;

	// 2) Pyramide centree avec les branches
	// Largeur d'une case : assez grande pour la plus longue valeur (nombre pair)
	int w = 4;
	for (int n = 0; n <= _depth; ++n)
		for (int i = 0; i <= n; ++i)
		{
			std::ostringstream oss;
			oss << _tree[n][i];
			int len = (int)oss.str().size() + 1;
			if (len > w) w = len + (len % 2);
		}

	int width = (_depth + 1) * w + w;
	for (int n = 0; n <= _depth; ++n)
	{
		std::string values(width, ' ');
		std::string branches(width, ' ');
		for (int i = 0; i <= n; ++i)
		{
			int c = (_depth - n) * w / 2 + i * w + w / 2;   // centre du noeud (n, i)
			std::ostringstream oss;
			oss << _tree[n][i];
			std::string s = oss.str();
			values.replace(c - (int)s.size() / 2, s.size(), s);
			branches[c - w / 4] = '/';    // vers l'enfant (n+1, i)
			branches[c + w / 4] = '\\';   // vers l'enfant (n+1, i+1)
		}
		values.erase(values.find_last_not_of(' ') + 1);
		branches.erase(branches.find_last_not_of(' ') + 1);
		std::cout << values << std::endl;
		if (n < _depth)
			std::cout << branches << std::endl;
	}
}