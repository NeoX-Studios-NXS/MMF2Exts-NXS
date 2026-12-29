#include "Common.hpp"

bool Extension::OnError()
{
	return zline.LastError() != ZError::None;
}

bool Extension::IsTextLoaded()
{
	return zline.IsOpen();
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
	if (zline.DoesLineContain((int)zline.CurrentLine(), DarkEdif::TStringToUTF8(text), result) == ZError::None)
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
