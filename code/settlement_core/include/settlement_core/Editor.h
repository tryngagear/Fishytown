#ifndef CORE_EDITOR_H
#define CORE_EDITOR_H

#include "types.h"

namespace core {
	enum class EditorState
	{
		Standby,
		Running,
		Stopped,
		Playing,
		Paused,
		Terminated
	};

	struct EditorConfig
	{
		cstring editorTitle; //prolly just make this a constant
		u32 width, height;
	};

	class Editor
	{

	};
}

#endif // !CORE_EDITOR_H
