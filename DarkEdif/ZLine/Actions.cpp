#include "Common.hpp"
#include "ZLine.hpp"

ZLine zline;

void Extension::LoadTextFromFile(const TCHAR* path)
{
	if (zline.LoadTextFromFile(DarkEdif::TStringToUTF8(path)) == ZError::None) // Does this run without any errors?
	{
		// Runtime.GenerateEvent(2);
	}
	else
	{
		// Runtime.GenerateEvent(0);
	}
}
