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
