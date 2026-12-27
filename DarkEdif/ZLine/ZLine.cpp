#include "Common.hpp"
#include "ZLine.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>

// Actions
// --------------------------------------------------
// Attemps to load the current text from a file. Throws an error if it cannot find the file, or it is invalid (Lock in Google)
bool ZLine::LoadTextFromFile(const std::string& pathUtf8)
{
	std::ifstream file(std::filesystem::u8path(pathUtf8), std::iostream::binary);
}
