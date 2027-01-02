#include "Common.hpp"

const TCHAR* Extension::ErrorMessage()
{
	return Runtime.CopyString(df.lastError.c_str());
}

int Extension::IntParam(const TCHAR* name)
{
	if (df.funcs.empty())
	{
		df.lastError = Runtime.CopyString(_T("Context is invalid for retrieving a parameter"));
		Runtime.GenerateEvent(0); // OnError()
		return 0;
	}

	if (df.funcs.top().intParams.count(name) == 0)
	{
		df.lastError = Runtime.CopyString(_T("Parameter was not found"));
		Runtime.GenerateEvent(0);
		return 0;
	}

	return df.funcs.top().intParams[name];
}

double Extension::FloatParam(const TCHAR* name)
{
	if (df.funcs.empty())
	{
		df.lastError = Runtime.CopyString(_T("Context is invalid for retrieving a parameter"));
		Runtime.GenerateEvent(0);
		return 0.0;
	}

	if (df.funcs.top().floatParams.count(name) == 0)
	{
		df.lastError = Runtime.CopyString(_T("Parameter was not found"));
		Runtime.GenerateEvent(0);
		return 0.0;
	}

	return df.funcs.top().floatParams[name];
}

const TCHAR* Extension::StringParam(const TCHAR* name)
{
	if (df.funcs.empty())
	{
		df.lastError = Runtime.CopyString(_T("Context is invalid for retrieving a parameter"));
		Runtime.GenerateEvent(0);
		return Runtime.CopyString(_T(""));
	}

	if (df.funcs.top().stringParams.count(name) == 0)
	{
		df.lastError = Runtime.CopyString(_T("Parameter was not found"));
		Runtime.GenerateEvent(0);
		return Runtime.CopyString(_T(""));
	}

	return Runtime.CopyString(df.funcs.top().stringParams[name].c_str());
}

int Extension::BoolParam(const TCHAR* name)
{
	if (df.funcs.empty())
	{
		df.lastError = Runtime.CopyString(_T("Context is invalid for retrieving a parameter"));
		Runtime.GenerateEvent(0);
		return -1;
	}

	if (df.funcs.top().boolParams.count(name) == 0)
	{
		df.lastError = Runtime.CopyString(_T("Parameter was not found"));
		Runtime.GenerateEvent(0);
		return -1;
	}

	return df.funcs.top().boolParams[name];
}

int Extension::AddIntParamExp(const TCHAR* name, int value)
{
	df.AddIntParam(name, value);
	return 0;
}

double Extension::AddFloatParamExp(const TCHAR* name, double value)
{
	df.AddFloatParam(name, value);
	return 0.0;
}

const TCHAR* Extension::AddStringParamExp(const TCHAR* name, const TCHAR* value)
{
	df.AddStringParam(name, value);
	return Runtime.CopyString(_T(""));
}

int Extension::AddBoolParamExp(const TCHAR* name, int value)
{
	df.AddBoolParam(name, value);
	return 0;
}

int Extension::NumParams()
{
	if (df.funcs.empty())
	{
		df.lastError = Runtime.CopyString(_T("Context is invalid for retrieving a parameter"));
		Runtime.GenerateEvent(0);
		return 0;
	}

	return df.funcs.top().intParams.size() + df.funcs.top().floatParams.size() + df.funcs.top().stringParams.size() + df.funcs.top().boolParams.size();
}

int Extension::NumParamsType(int type)
{
	if (df.funcs.empty())
	{
		df.lastError = Runtime.CopyString(_T("Context is invalid for retrieving a parameter"));
		Runtime.GenerateEvent(0);
		return 0;
	}

	if (type < 1 || type > 4)
	{
		df.lastError = Runtime.CopyString(_T("Type index is out of bounds"));
		Runtime.GenerateEvent(0);
		return 0;
	}

	switch (type)
	{
		case 1:
			return df.funcs.top().intParams.size();

		case 2:
			return df.funcs.top().floatParams.size();

		case 3:
			return df.funcs.top().stringParams.size();

		case 4:
			return df.funcs.top().boolParams.size();

		default:
			df.lastError = Runtime.CopyString(_T("No parameter of that type was found"));
			Runtime.GenerateEvent(0);
			return 0;
	}
}
