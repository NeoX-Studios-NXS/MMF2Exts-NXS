#include "Common.hpp"

void Extension::AddIntParam(const TCHAR* name, int value)
{
	df.AddIntParam(name, value);
}

void Extension::AddFloatParam(const TCHAR* name, double value)
{
	df.AddFloatParam(name, value);
}

void Extension::AddStringParam(const TCHAR* name, const TCHAR* value)
{
	df.AddStringParam(name, value);
}

void Extension::AddBoolParam(const TCHAR* name, int value)
{
	df.AddBoolParam(name, value);
}

void Extension::RemoveParameter(const TCHAR* name)
{
	df.RemoveParameter(name);
}

void Extension::CallFunction(const TCHAR* name, int returnType, int loopCount, int clearParams)
{
	if (clearParams < 0 || clearParams > 1 || returnType < 0 || loopCount < 1)
	{
		df.lastError = _T("One or more parameters have invalid values");
		Runtime.GenerateEvent(0); // OnError()
		return;
	}

	df.CallFunction(name, returnType, loopCount, clearParams == 1);
}

void Extension::CallFunctionDelay(const TCHAR* name, int returnType, int loopCount, int clearParams, int delay)
{
	if (clearParams < 0 || clearParams > 1 || returnType < 0 || loopCount < 1 || delay < 0)
	{
		df.lastError = _T("One or more parameters have invalid values");
		Runtime.GenerateEvent(0);
		return;
	}

	df.DelayCall(name, static_cast<size_t>(returnType), static_cast<size_t>(loopCount), clearParams == 1, static_cast<size_t>(delay));
	Runtime.Rehandle();
}

void Extension::ReturnInteger(int value)
{
	df.ReturnInteger(value);
}

void Extension::ReturnFloat(double value)
{
	df.ReturnFloat(value);
}

void Extension::ReturnString(const TCHAR* value)
{
	df.ReturnString(value);
}

void Extension::ReturnBoolean(int value)
{
	df.ReturnBoolean(value);
}
