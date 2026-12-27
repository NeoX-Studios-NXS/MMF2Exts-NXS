#include "Common.hpp"
#include "ZLine.hpp"

ZLine zline;

bool Extension::OnError()
{
	return zline.LastError() != ZError::None;
}
