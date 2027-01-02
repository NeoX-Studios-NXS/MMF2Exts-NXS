#include "Common.hpp"

bool Extension::OnError()
{
	return df.lastError.empty() == false;
}

bool Extension::OnFunction(const TCHAR* name)
{
	return !df.funcs.empty() && df.funcs.top().name == name;
}
