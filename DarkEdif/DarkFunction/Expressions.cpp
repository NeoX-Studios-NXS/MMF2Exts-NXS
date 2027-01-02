#include "Common.hpp"

const TCHAR* Extension::ErrorMessage()
{
	return Runtime.CopyString(df.lastError.c_str());
}
