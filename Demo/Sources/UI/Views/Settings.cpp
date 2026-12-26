#include "Settings.h"
#include "Demo.h"
#include "System.h"
#include "Config.h"

#include "ThirdParty/ImGui/imgui.h"

void Settings::Update(float sec) {
	ImGui::PushFont(demo->big_font);
	ImGui::SetCursorPosX(SCALED(100.f));
	ImGui::Text("Engine Settings");
	ImGui::PopFont();

	if(ImGui::Checkbox("Suspend on Focus Lost", &config->suspend_on_focus_lost)) {
		config->SaveGameConfig();
	}

	if(ImGui::Checkbox("Use Compressed Textures", &config->use_compressed_textures)) {
		config->SaveGameConfig();
	}

	if(ImGui::Checkbox("Emulate Mobile", &config->emulate_mobile)) {
		config->SaveGameConfig();
	}
}