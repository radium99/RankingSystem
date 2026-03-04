#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "BST.h"

// 전방 선언.
template<typename T>
class BST;	


struct RecordData
{
	std::string name = "";
	int score = 0;

	// 비교 연산자
	bool operator<(const RecordData& other) const
	{
		return this->score < other.score;
	}

	bool operator>(const RecordData& other) const
	{
		return this->score > other.score;
	}

	bool operator==(const RecordData& other) const
	{
		return this->score == other.score;
	}
};


class DataManager {
private:

	std::unique_ptr<BST<RecordData>> bst;

public:

	DataManager()
		: bst(std::make_unique<BST<RecordData>>())
	{
	}

	// BST 노드 Insert 함수 호출. 
	void AddRecord(const std::string& name, const int score)
	{
		RecordData nData = {name, score};
		bst->Insert(nData);
	}

	// BST 노드 제거 함수 호출. 
	void DeleteRecord(const std::string& name)
	{
		bst->DeleteByName(name);

	}

	// BST 노드 이름 탐색 함수 호출. 
	void FindRecord(const std::string& name)
	{
		bst->Find(name);
	}

	// BST 랭킹 순위 함수 호출. 
	void TopR(int k)
	{
		bst->Top(k);
	}

	// 플레이어 데이터 읽어오는 함수. 
	void LoadData(const std::string& filePath)
	{
		std::ifstream file(filePath); // 경로 불확실 "players_data.csv"
		std::string line;

		std::getline(file, line);

		while (std::getline(file, line)) { // 한 줄씩 가져옴(개행 만날 때까지가 한 줄)
			
			std::stringstream ss(line);
			
			std::string tempN;

			RecordData data;

			if (std::getline(ss, tempN, ',')) {
				data.name = tempN;
				if (std::getline(ss, tempN, '\n') && !tempN.empty()) {
					data.score = std::stoi(tempN);
				}
			}

			bst->Insert(data);
		}
	}
};