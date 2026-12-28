#include "Common.hpp"

void Extension::LoadTextFromFile(const TCHAR* path)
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

void Extension::LoadTextFromString(const TCHAR* text)
{
	if (zline.LoadTextFromString(DarkEdif::TStringToUTF8(text)) == ZError::None)
	{
		// Runtime.GenerateEvent(2);
	}
	else
	{
		Runtime.GenerateEvent(0); // Should never happen
	}
}

void Extension::Close()
{
	if (zline.Close() == ZError::None)
	{
		// Runtime.GenerateEvent(3);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}
}
