
#pragma once
template<typename T> class BST; // 전방 선언.

template<typename T>
class Node
{	
public:

	friend class BST<T>;

private:

	// 노드가 가지는 데이터.
	T data;

	Node<T>* parent;
	Node<T>* left;
	Node<T>* right;

	Node(const T& data, Node<T>* parent = nullptr)
		: data(data), parent(parent), left(nullptr), right(nullptr)
	{
	}
};