#pragma once
#include <string>
#include <unordered_map>
#include <stack>
#include <functional>
#include <vector>

class Function
{
public:
	std::tstring name;

	std::unordered_map<std::tstring, int> intParams;
	std::unordered_map<std::tstring, double> floatParams;
	std::unordered_map<std::tstring, std::tstring> stringParams;
	std::unordered_map<std::tstring, int> boolParams;

	int intReturn;
	double floatReturn;
	std::tstring stringReturn;
	int boolReturn;

	int rType;
};

// A call waiting for its delay to run out
class PendingCall
{
public:
	std::tstring name;
	size_t returnType = 0;
	size_t loopCount = 0;
	bool clear = false;
	int framesLeft = 0;
};

class DarkFunction
{
public:
	std::function<void(int)> fireEvent; // Workaround for calling Runtime.GenerateEvent() from DarkFunction.cpp

	std::stack<Function> temps;
	std::stack<Function> funcs;

	std::tstring lastError;
	int funcLoopIndex = 0;
	int delay;

	std::vector<PendingCall> pending;

	void AddIntParam(const std::tstring& paramName, int value);
	void AddFloatParam(const std::tstring& paramName, double value);
	void AddStringParam(const std::tstring& paramName, const std::tstring& value);
	void AddBoolParam(const std::tstring& paramName, int value);
	void RemoveParameter(const std::tstring& paramName);
	void FunctionRun(const std::tstring& name, size_t returnType, bool clear);
	void CallFunction(const std::tstring& name, size_t returnType, size_t loopCount, bool clear);
	void DelayCall(const std::tstring& name, size_t returnType, size_t loopCount, bool clear, size_t delayFrames);
	bool ProcessPending();
	void ReturnInteger(int value);
	void ReturnFloat(double value);
	void ReturnString(const std::tstring value);
	void ReturnBoolean(int value);
};
