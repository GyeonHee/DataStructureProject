#pragma once
#include "Vector.h"
#include <string>

class CSVParser
{
public:
	// id,name,type,cost,rarity
	struct CardInfo
	{
		int id;
		std::string name;
		std::string type;
		int cost;
		int rarity;

		// 한 줄 출력용 오버로딩
		friend std::ostream& operator<<(std::ostream& os, const CardInfo& c)
		{
			os << c.id << ", " << c.name << ", " << c.type
				<< ", " << c.cost << ", " << c.rarity << "\n";
			return os;
		}
	}cardInfo;

public:
	CSVParser();
	~CSVParser() = default;

	void FileRead(const char* fileName);
	void Print();
private:
	Vector<CardInfo> vInfo;
};