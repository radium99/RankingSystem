#include <iostream>
#include "Algorithm/DataManager.h"


int main()
{
	DataManager dataManager;
	dataManager.LoadData("Algorithm/players_data.csv");
	std::string command;


	std::cout << "Commands: insert [name] [score], delete [name], find [name], top [k], exit" << std::endl;


	std::cout << "===== ·©Å· ½Ã½ºÅÛ =====\n";

	while (true)
	{
		std::cout << "\n";

		if (!(std::cin>>command)) break;


		if (command == "insert") {
			std::string name;
			int score;
			if (std::cin >> name >> score)
			{
				RecordData Nrecord;
				Nrecord.name = name;
				Nrecord.score = score;
				 
				dataManager.AddRecord(name, score);
			}
		}
		else if (command == "delete")
		{
			std::string name;
			if (std::cin >> name)
			{
				dataManager.DeleteRecord(name);
			}
		}
		else if (command == "find")
		{
			std::string name;
			if (std::cin >> name) { dataManager.FindRecord(name); }
		}
		else if (command == "top")
		{
			int k;
			if (std::cin >> k)
			{
				dataManager.TopR(k);
			}
		}
	}	
}