#include "Common.hpp"

bool Extension::OnError()
{
	return zline.lastError != ZError::None;
}

bool Extension::IsTextLoaded()
{
	return zline.open;
}

bool Extension::OnTextLoad()
{
	return true;
}

bool Extension::OnTextClose()
{
	return true;
}

bool Extension::OnSave()
{
	return true;
}

bool Extension::DoesCurrentLineContain(const TCHAR* text)
{
	bool result = false;
	if (zline.DoesLineContain((int)zline.currentLine, DarkEdif::TStringToUTF8(text), result) == ZError::None)
	{
		return result;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return false;
	}
}

bool Extension::DoesSpecificLineContain(int index, const TCHAR* text)
{
	bool result = false;
	if (zline.DoesLineContain(index, DarkEdif::TStringToUTF8(text), result) == ZError::None)
	{
		return result;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return false;
	}
}

bool Extension::OnSearchSuccess()
{
	return true;
}
