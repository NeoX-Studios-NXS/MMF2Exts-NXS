#include "Common.hpp"

bool Extension::OnError()
{
	return zline.LastError() != ZError::None;
}
