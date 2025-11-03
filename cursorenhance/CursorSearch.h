#pragma once
#include <iostream>
#include <windows.h>
#include <string>
#include <filesystem>
#include <unordered_map>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

namespace fs = std::filesystem;

void setCursor(const std::string& cursorName, const std::string& pathToNewCursors, const std::string& convertedEntry)
{
	std::string command = "powershell -Command \"Set-ItemProperty -Path 'HKCU:\\Control Panel\\Cursors' -Name '" + cursorName + "' -Value " + pathToNewCursors + convertedEntry;
	system(command.c_str());
	SystemParametersInfo(SPI_SETCURSORS, 0, NULL, SPIF_SENDCHANGE);
}

int menu(std::string pathToNewCursors, int cursorOption) 
{
	std::vector<fs::directory_entry> entries;
	for (const auto& entry : fs::directory_iterator(pathToNewCursors))
	{
		entries.push_back(entry);
	}
	for (auto entry = entries.begin(); entry != entries.end(); ++entry)
	{
		std::string convertedEntry = entry->path().filename().string();
		std::replace(convertedEntry.begin(), convertedEntry.end(), ' ', '-');

		fs::rename(pathToNewCursors + entry->path().filename().string(), pathToNewCursors + convertedEntry);
		system("cls");
		std::cout << std::endl;
		std::cout << GREEN << convertedEntry << std::endl;
		std::cout << WHITE << "What will this replace?\n\n";
		std::cout << "1.  Arrow									2.  Busy\n";
		std::cout << "3.  AppStarting									4.  Crosshair\n";
		std::cout << "5.  Hand									6.  Help\n";
		std::cout << "7.  Beam									8.  No\n";
		std::cout << "9.  Pen										10. Person\n";
		std::cout << "11. Pin										12. Resize\n";
		std::cout << "13. SizeNESW									14. SizeNS\n";
		std::cout << "15. SizeNWSE									16. SizeWE\n";
		std::cout << "17. Up Arrow									77. None\n";
		std::cout << "88. Go Back									99. Exit\n";
		std::cout << MAGENTA << "\n Enter option: ";
		std::cin >> cursorOption;

		std::unordered_map<int, std::string> cursorMap = {
			{1, "Arrow"},
			{2, "Wait"},
			{3, "AppStarting"},
			{4, "Crosshair"},
			{5, "Hand"},
			{6, "Help"},
			{7, "IBeam"},
			{8, "No"},
			{9, "NWPen"},
			{10, "Person"},
			{11, "Pin"},
			{12, "SizeAll"},
			{13, "SizeNESW"},
			{14, "SizeNS"},
			{15, "SizeNWSE"},
			{16, "SizeWE"},
			{17, "UpArrow"}

		};

		switch (cursorOption)
		{

			case 77: continue;
			case 88: if (entry != entries.begin()) { --entry; --entry; } continue;
			case 99: return 0;

			default: 
				if (auto it = cursorMap.find(cursorOption); it != cursorMap.end()) {
					setCursor(it->second, pathToNewCursors, convertedEntry);
				}
				else {
					std::cout << "Invalid otion.\n";
				}
				break;
		}

	}
	return 0;
}

