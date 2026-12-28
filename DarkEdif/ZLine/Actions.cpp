#include "Common.hpp"

void Extension::LoadTextFromFile(const TCHAR * path)
{
	if (zline.LoadTextFromFile(DarkEdif::TStringToUTF8(path)) == ZError::None)
	{
		// Runtime.GenerateEvent(2);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}
}
