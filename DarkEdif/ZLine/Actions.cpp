#include "Common.hpp"

void Extension::LoadTextFromFile(const TCHAR* path)
{
	if (zline.LoadTextFromFile(DarkEdif::TStringToUTF8(path)) == ZError::None)
	{
		Runtime.GenerateEvent(2); // OnTextLoad()
	}
	else
	{
		Runtime.GenerateEvent(0); // OnError()
	}
}

void Extension::LoadTextFromString(const TCHAR* text)
{
	if (zline.LoadTextFromString(DarkEdif::TStringToUTF8(text)) == ZError::None)
	{
		Runtime.GenerateEvent(2);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::Close()
{
	if (zline.Close() == ZError::None)
	{
		Runtime.GenerateEvent(3); // OnTextClose()
	}
	else
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::Save(int encodingId, int lineEndingId)
{
	if (zline.Save(encodingId, lineEndingId) == ZError::None)
	{
		Runtime.GenerateEvent(4); // OnSave()
	}
	else
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::SaveAs(const TCHAR* path, int encodingId, int lineEndingId)
{
	if (zline.SaveAs(DarkEdif::TStringToUTF8(path), encodingId, lineEndingId) == ZError::None)
	{
		Runtime.GenerateEvent(4);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::NextLine()
{
	if (zline.NextLine() != ZError::None)
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::PreviousLine()
{
	if (zline.PreviousLine() != ZError::None)
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::FirstLine()
{
	if (zline.FirstLine() != ZError::None)
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::LastLine()
{
	if (zline.LastLine() != ZError::None)
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::SearchLines(int mode)
{
	if (zline.SearchLines(mode) == ZError::None)
	{
		Runtime.GenerateEvent(7); // OnSearchSuccess()
	}
	else
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::GoToLine(int index)
{
	if (zline.GoToLine(index) != ZError::None)
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::AddFilter(const TCHAR* filter)
{
	if (zline.AddFilter(DarkEdif::TStringToUTF8(filter)) != ZError::None)
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::RemoveFilter(const TCHAR* filter)
{
	if (zline.RemoveFilter(DarkEdif::TStringToUTF8(filter)) != ZError::None)
	{
		Runtime.GenerateEvent(0);
	}
}

void Extension::ClearFilters()
{
	std::vector<std::string>().swap(zline.filters);
}
