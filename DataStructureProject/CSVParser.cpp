#include "CSVParser.h"

#include <iostream>
#include <conio.h>
#include <fstream>
#include <sstream>
#include <string>

#define LEFT	75
#define RIGHT	77
#define ESC     27

CSVParser::CSVParser()
{

}

void CSVParser::FileRead(const char* fileName)
{
	std::ifstream file(fileName);
	if (!file.is_open()) __debugbreak();

	std::string line;

	// 헤더 무시
	std::getline(file, line);

	while (std::getline(file, line))
	{
		if (line.empty()) continue;

		std::stringstream ss(line);
		std::string token;
		CardInfo card;

		std::getline(ss, token, ','); card.id = std::stoi(token);
		std::getline(ss, token, ','); card.name = token;
		std::getline(ss, token, ','); card.type = token;
		std::getline(ss, token, ','); card.cost = std::stoi(token);
		std::getline(ss, token, ','); card.rarity = std::stoi(token);

		vInfo.PushBack(std::move(card)); // move 사용
	}
}

void CSVParser::Print()
{
	char c;

	// 동적 배열의 인덱스
	int idx = 0;

	// 첫번째 목록 출력
	std::cout << "[<-]: 왼쪽 이동 | [->]: 오른쪽 이동 | [ESC]: 종료.\n\n";
	std::cout << vInfo[idx];

	// 왼쪽 오른쪽 키 입력 받는 루프
	for (;;) 
	{
		//키보드 입력 확인 (true / false)
		if (_kbhit()) 
		{       
			//system("cls");
			// 방향키 입력시 224 00이 들어오게 되기에 앞에 있는 값 224를 없앰
			c = _getch();    
			if (c == ESC)
			{
				break;
			}
			// -32로 입력되면
			if (c == -32) 
			{    
				// 새로 입력값을 판별하여 좌우 출력
				c = _getch(); 
				switch (c) 
				{
				case LEFT:
					idx = (idx == 0) ? vInfo.Size() - 1 : idx - 1;
					break;
				case RIGHT:
					idx = (idx == vInfo.Size() - 1) ? 0 : idx + 1;
					break;
				}
				std::cout << vInfo[idx];
			}
		}
	}
}
