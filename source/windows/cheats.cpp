#include "cheats.h"

#include <fmt/format.h>

#include "../../libraries/imgui/misc/cpp/imgui_stdlib.h"

#include "../../common/cheat.h"

Cheats::CodeSlot::CodeSlot(std::string code, const bool enabled)
	: code(std::move(code))
	, enabled(enabled)
{
	if (!CheatManagerCXX::DecodeCheat(&decoded_cheat, this->code.c_str()))
		status = Status::Invalid;
	else
		status = Status::Pending;
}

void Cheats::DisplayInternal(EmulatorInstance &emulator)
{
	const auto &ApplyCode = [&](const int index, CodeSlot &slot)
	{
		if (slot.status != CodeSlot::Status::Invalid)
		{
			if (emulator.AddDecodedCheat(index, slot.enabled, slot.decoded_cheat))
				slot.status = CodeSlot::Status::Applied;
			else
				slot.status = CodeSlot::Status::Error;
		}
	};

	if (ImGui::BeginTable("Cheats", 3, ImGuiTableFlags_Borders))
	{
		ImGui::TableSetupColumn("Code");
		ImGui::TableSetupColumn("Enabled", ImGuiTableColumnFlags_WidthFixed);
		ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed, 60 * GetWindow().GetDPIScale());
		ImGui::TableHeadersRow();

		const auto &DisplayCode = [](const char* const hint, std::string &code)
		{
			ImGui::TableNextColumn();
			ImGui::SetNextItemWidth(-FLT_MIN);
			return ImGui::InputTextWithHint("##Code", hint, &code, ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_EnterReturnsTrue);
		};

		// For making sure that ImGui keeps the correct input selected, even as new inputs are created.
		int index = 0;

		for (auto &slot : codes)
		{
			ImGui::PushID(index);

			bool changed = false;

			ImGui::PushFont(GetMonospaceFont());

			if (DisplayCode("This cheat will be deleted.", slot.code))
				ApplyCode(index, slot);

			changed |= ImGui::IsItemEdited();

			if (slot.status != CodeSlot::Status::Invalid)
			{
				if (ImGui::BeginItemTooltip())
				{
					ImGui::TextFormatted("Address: {:06X}\nValue:     {:04X}\nSize:      {}", slot.decoded_cheat.address, slot.decoded_cheat.value, slot.decoded_cheat.address >= 0xE00000 && slot.decoded_cheat.value < 0x100 ? "Byte" : "Word");
					ImGui::EndTooltip();
				}
			}

			ImGui::PopFont();

			ImGui::TableNextColumn();
			ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (ImGui::GetContentRegionAvail().x - ImGui::GetFrameHeight()) / 2);
			changed |= ImGui::Checkbox("##Enabled", &slot.enabled);

			ImGui::TableNextColumn();
			switch (slot.status)
			{
				case CodeSlot::Status::Invalid:
					ImGui::TextUnformatted("Invalid");
					break;
				case CodeSlot::Status::Error:
					ImGui::TextUnformatted("Error");
					break;
				case CodeSlot::Status::Pending:
					ImGui::TextUnformatted("Pending");
					break;
				case CodeSlot::Status::Applied:
					ImGui::TextUnformatted("Applied");
					break;
			}

			if (changed)
				slot = CodeSlot(slot.code, slot.enabled);

			ImGui::PopID();

			++index;
		}

		ImGui::PushID(index);

		ImGui::PushFont(GetMonospaceFont());

		std::string new_code;
		DisplayCode("Input cheat code here.", new_code);

		if (ImGui::IsItemEdited())
			if (!new_code.empty())
				codes.emplace_back(new_code, true);

		ImGui::PopFont();

		ImGui::PopID();

		ImGui::EndTable();
	}

	if (ImGui::Button("Apply All"))
	{
		// Remove empty codes.
		codes.remove_if([](const auto &slot){return slot.code.empty();});

		emulator.ResetCheats();

		int index = 0;
		for (auto &slot : codes)
			ApplyCode(index++, slot);
	}
}
