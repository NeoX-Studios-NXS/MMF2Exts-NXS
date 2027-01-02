#include "Common.hpp"
#include <string>
#include <unordered_map>
#include <stack>
#include <vector>

// Adds an integer parameter. Overwrites if param name already exists
void DarkFunction::AddIntParam(const std::tstring& paramName, int value)
{
	if (temps.top().intParams.count(paramName) > 0)
	{
		temps.top().intParams.erase(paramName);
	}

	temps.top().intParams[paramName] = value;
}

// Adds a float parameter. Overwrites if param name already exists
void DarkFunction::AddFloatParam(const std::tstring& paramName, double value)
{
	if (temps.top().floatParams.count(paramName) > 0)
	{
		temps.top().floatParams.erase(paramName);
	}

	temps.top().floatParams[paramName] = value;
}

// Adds a string parameter. Overwrites if param name already exists
void DarkFunction::AddStringParam(const std::tstring& paramName, const std::tstring& value)
{
	if (temps.top().stringParams.count(paramName) > 0)
	{
		temps.top().stringParams.erase(paramName);
	}

	temps.top().stringParams[paramName] = value;
}

// Adds a boolean parameter. Overwrites if param name already exists
void DarkFunction::AddBoolParam(const std::tstring& paramName, int value)
{
	if (value < 0 || value > 1)
	{
		lastError = _T("One or more parameters have invalid values");
		fireEvent(0); // OnError()
		return;
	}

	if (temps.top().boolParams.count(paramName) > 0)
	{
		temps.top().boolParams.erase(paramName);
	}

	temps.top().boolParams[paramName] = value;
}

void DarkFunction::RemoveParameter(const std::tstring& paramName)
{
	if (temps.top().intParams.erase(paramName) == 0)
	{
		if (temps.top().floatParams.erase(paramName) == 0)
		{
			if (temps.top().stringParams.erase(paramName) == 0)
			{
				if (temps.top().boolParams.erase(paramName) == 0)
				{
					lastError = _T("Parameter was not found");
					fireEvent(0);
				}
			}
		}
	}
}

// Calls a function by name
void DarkFunction::FunctionRun(const std::tstring& name, size_t returnType, bool clear)
{
	temps.top().name = name;
	temps.top().rType = returnType;
	funcs.push(temps.top());

	fireEvent(1); // OnFunction()

	Function result = funcs.top();
	funcs.pop();

	if (clear)
	{
		result.intParams.clear();
		result.floatParams.clear();
		result.stringParams.clear();
		result.boolParams.clear();
	}

	temps.pop();
	temps.push(result); // We do this so we can access returns & params after the function is finished running
}

// Calls & loops a function as needed
void DarkFunction::CallFunction(const std::tstring& name, size_t returnType, size_t loopCount, bool clear)
{
	if (loopCount > 1)
	{
		for (size_t i = 0; i < loopCount; ++i)
		{
			FunctionRun(name, returnType, clear);
			funcLoopIndex++;
		}

		funcLoopIndex = 0;
	}
	else
	{
		FunctionRun(name, returnType, clear);
	}
}

// Calls CallFunction() after a number of frames. Thx Google
void DarkFunction::DelayCall(const std::tstring& name, size_t returnType, size_t loopCount, bool clear, size_t delayFrames)
{
	PendingCall call;
	call.name = name;
	call.returnType = returnType;
	call.loopCount = loopCount;
	call.clear = clear;
	call.framesLeft = delayFrames;
	pending.push_back(call);
}

// Runs the calls whose delay is up. Returns true while calls are still waiting
bool DarkFunction::ProcessPending()
{
	// Pull the due calls out first, because running one can delay another
	std::vector<PendingCall> due;
	for (auto it = pending.begin(); it != pending.end();)
	{
		if (--it->framesLeft <= 0)
		{
			due.push_back(*it);
			it = pending.erase(it);
		}
		else
		{
			++it;
		}
	}

	for (const PendingCall& call : due)
	{
		CallFunction(call.name, call.returnType, call.loopCount, call.clear);
	}

	return !pending.empty();
}

// Sets the current function's integer return value if it has one
void DarkFunction::ReturnInteger(int value)
{
	if (funcs.empty())
	{
		lastError = _T("Context is invalid for returning a value");
		fireEvent(0);
		return;
	}

	if (funcs.top().rType != 1)
	{
		lastError = _T("Return type is invalid for the current function");
		fireEvent(0);
		return;
	}

	funcs.top().intReturn = value;
}

// Sets the current function's float return value if it has one
void DarkFunction::ReturnFloat(double value)
{
	if (funcs.empty())
	{
		lastError = _T("Context is invalid for returning a value");
		fireEvent(0);
		return;
	}

	if (funcs.top().rType != 2)
	{
		lastError = _T("Return type is invalid for the current function");
		fireEvent(0);
		return;
	}

	funcs.top().floatReturn = value;
}

// Sets the current function's string return value if it has one
void DarkFunction::ReturnString(const std::tstring value)
{
	if (funcs.empty())
	{
		lastError = _T("Context is invalid for returning a value");
		fireEvent(0);
		return;
	}

	if (funcs.top().rType != 3)
	{
		lastError = _T("Return type is invalid for the current function");
		fireEvent(0);
		return;
	}

	funcs.top().stringReturn = value;
}

// Sets the current function's boolean return value if it has one
void DarkFunction::ReturnBoolean(int value)
{
	if (funcs.empty())
	{
		lastError = _T("Context is invalid for returning a value");
		fireEvent(0);
		return;
	}

	if (funcs.top().rType != 4)
	{
		lastError = _T("Return type is invalid for the current function");
		fireEvent(0);
		return;
	}

	if (value < 0 || value > 1)
	{
		lastError = _T("One or more parameters have invalid values");
		fireEvent(0);
		return;
	}

	funcs.top().boolReturn = value;
}
