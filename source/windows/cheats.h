#ifndef CHEATS_H
#define CHEATS_H

#include <list>
#include <string>

#include "../../common/core/libraries/clowncommon/clowncommon.h"

#include "../emulator-instance.h"
#include "common/window-popup.h"

class Cheats : public WindowPopup<Cheats>
{
public:
	struct CodeSlot
	{
		enum class Status
		{
			Invalid,
			Error,
			Pending,
			Applied,
		};

		std::string code;
		CheatManager_DecodedCheat decoded_cheat;
		Status status;
		bool enabled;

		CodeSlot(std::string code, bool enabled);
	};

	using CodeSlots = std::list<CodeSlot>;

private:
	using Base = WindowPopup<Cheats>;

	static constexpr Uint32 window_flags = 0;

	CodeSlots &codes;

	void DisplayInternal(EmulatorInstance &emulator);

public:
	friend Base;

	Cheats(const char* const window_title, Window &parent_window, WindowWithDearImGui* const host_window, const std::pair<int, int> &default_window_size, CodeSlots &codes)
		: Base(window_title, parent_window, host_window, default_window_size)
		, codes(codes)
	{}
};

#endif /* CHEATS_H */
