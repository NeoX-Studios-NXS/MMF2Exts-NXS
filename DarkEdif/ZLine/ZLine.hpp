#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

class ZLine
{
public:
	// Define variables
	int cursor;
	std::string text;

	// Actions
	std::string LoadTextFromFile(std::string& filepath);

	std::string LoadTextFromString(std::string& str);
};
