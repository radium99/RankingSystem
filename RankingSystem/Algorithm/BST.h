#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Node.h"

template<typename T>
class  BST
{
public: 

	BST()
		:root(nullptr)
	{
	}

	~BST()
	{
		Destroy();
	}

	void Find(const std::string& name) { FindRecursive(root, name); }

	void Top(int k) { TopRecursive(root, k); }

public:

	// 이름 및 점수를 묶어서 저장
	bool Insert(const T& nData)
	{
		bool isInserted = false;
		root = InsertRecursive(root, nullptr, nData, isInserted);
		return isInserted;
	}

	// 이름으로 검색 후 삭제.
	void Delete(const T& delDataName)
	{
		root = DeleteRecursive(root, delDataName);
	}

	Node<T>* InsertRecursive(Node<T>* node, Node<T>* parent, const T& nData, bool& isInserted)
	{	
		// 해당 노드가 비어있다면 노드 생성.
		if (node == nullptr)
		{
			isInserted = true;
			return new Node<T>(nData, parent);
		}

		if (node->data.score == nData.score)
		{
			// 점수가 같은 경우, 먼저 등록한 사람이 우선(더 높은 순위).
			node->left = InsertRecursive(node->left, node, nData, isInserted);
		}
		else if (node->data.score > nData.score)
		{
			// 비교대상 데이터가 작으면 Left로 이동.
			node->left = InsertRecursive(node->left, node, nData, isInserted);
		}
		else
		{
			// node->data < nData : 비교 대상 데이터가 더 큰 경우. right로 이동.
			node->right = InsertRecursive(node->right, node, nData, isInserted);
		}

		return node;
	}

	
	Node<T>* DeleteRecursive(Node<T>* node, const T& deleteData) // 비교할 기존 노드와 지울 목표 노드.
	{
		if (node == nullptr)
		{
			return nullptr;
		}

		if (node->data > deleteData)
		{
			node->left = DeleteRecursive(node->left, deleteData);
		}

		else if (node->data < deleteData)
		{
			node->right = DeleteRecursive(node->right, deleteData);
		}

		else // 목적지 도착. (지울 노드): node->data == deleteData
		{
			// 자식이 없는 경우.
			if (node->left == nullptr && node->right == nullptr)
			{
				// 노드 삭제.
				delete node;
				return nullptr;
			}

			// 오른쪽 자식이 없는 경우.
			if (node->right == nullptr)
			{
				// 오른쪽 서브 트리에서 가장 작은 값으로 업데이트.
				Node<T>* tempNode = node->left;
				if(tempNode){tempNode->parent = node->parent;}
				delete node;
				return tempNode;
			}
			// 왼쪽 자식이 없는 경우.
			if (node->left == nullptr)
			{
				Node<T>* tempNode = node->right;
				if (tempNode) { tempNode->parent = node->parent; }
				delete node;
				return tempNode;
			}

			// 자식이 둘 모두 있는 경우.
			
			// 오른쪽 서브 트리에서 가장 작은 값으로 업데이트.
			node->data = SearchMinValue(node->right)->data;
			// 업데이트한 오른쪽 서브트리에서 가장 작은 값 삭제.	(올렸으니까 기존 위치에서 삭제해야 함.)
			node->right = DeleteRecursive(node->right, node->data);
			
		}

		return node; // 변경 안 됐을 경우.
	}


	// 이름으로 노드 찾는 전위 순회 함수.
	Node<T>* FindByName(Node<T>* node, const std::string& name)
	{
		if (node == nullptr) return nullptr;
		if (node->data.name == name) return node;

		// 
		Node<T>* leftRes = FindByName(node->left, name);
		if (leftRes) return leftRes;

		return FindByName(node->right, name);
	}

	// 이름으로 노드 지우는 함수.
	void DeleteByName(const std::string& name)
	{
		Node<T>* delTarget = FindByName(root, name);
		if (delTarget)
		{
			root = DeleteRecursive(root, delTarget->data);
			std::cout << name << " 삭제 완료. \n";
		}
		else
		{
			std::cout << "해당 이름의 플레이어를 찾을 수 없습니다.\n";
		}

	}

	Node<T>* SearchMinValue(Node<T>* node)
	{
		while (node->left != nullptr) node = node->left;
		return node;
	}

	private:
		Node<T>* root;

		void Destroy()
		{
			if(root == nullptr)
			{
				return;
			}

			DestroyRecursive(root);
		}
		
		void DestroyRecursive(Node<T>* node)
		{                                                           
			if (node == nullptr)
			{
				return;
			}
			
			Node<T>* leftN = node->left;
			Node<T>* rightN = node->right;

			// 왼쪽 노드 지우는 재귀 함수.
			DestroyRecursive(leftN);

			// 오른쪽 노드 지우는 재귀 함수.
			DestroyRecursive(rightN);
			
			// 본인 제거.
			delete node;
		}

		// 이름으로 검색 후 출력.
		void FindRecursive(Node<T>* node, const std::string& name)
		{
			if (node == nullptr)
			{
				return;
			}

			FindRecursive(node->left, name);

			if (node->data.name == name)
			{
				std::cout << "검색 성공!\n" << node->data.name << "    " << node->data.score << "\n";
				return;
			}

			FindRecursive(node->right, name);
		}

		// 점수 높은 순 k명 출력.		Right -> Root -> Left 순으로 탐색.
		void TopRecursive(Node<T>* node, int& k)
		{
			if (node == nullptr || k <= 0) return;

			TopRecursive(node->right, k);

			if (k > 0)
			{
				std::cout << "이름: " << node->data.name << "    점수: " << node->data.score << "\n";
				k--;
			}

			TopRecursive(node->left, k);
		}
};