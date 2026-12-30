#include "Log.h"
#include "Demo.h"
#include "UI/MenuBar.h"
#include "System.h"

void Log::PreUpdate() {
	if(!os->IsMobile()) {
		ImGui::SetNextWindowSize(ImVec2(500, 400), ImGuiCond_FirstUseEver);
	} else {
		ImGui::PushFont(demo->big_font);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
		ImGui::SetNextWindowSize(ImVec2((float)os->GetWindowWidth(), (float)os->GetWindowHeight() - demo->GetMenuBar()->GetHeight()));
		ImGui::SetNextWindowPos(ImVec2(0, demo->GetMenuBar()->GetHeight()));
		SetFlags(	ImGuiWindowFlags_NoCollapse |
					ImGuiWindowFlags_NoMove |
					ImGuiWindowFlags_NoResize);
	}
}

void Log::Update(float sec) {
	if(os->IsMobile()) {
		ImGui::PushFont(demo->small_font);
	}
	if(ImGui::Button("Clear")) Clear();
	ImGui::SameLine();
	if(ImGui::Button("Copy")) {
		const String& logBuffer = os->GetLogBuffer();
		os->SetClipboard(logBuffer);
	}
	ImGui::SameLine();
	filter.Draw("Filter", -100.0f);
	ImGui::Separator();
	ImGui::BeginChild("scrolling", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);

	if(filter.IsActive()) {
		const char* line_start = os->GetLogBuffer();
		const char* current = line_start;
		while(*current != 0) {
			if(*current == '\n') {
				if(filter.PassFilter(line_start, current)) {
					ImGui::TextUnformatted(line_start, current);
				}
				line_start = current + 1;
			}
			current++;
		}
	} else {
		if(os->GetLogBuffer().Length() > 0) {
			ImGui::TextUnformatted(os->GetLogBuffer());
		}
	}

	if(log_size != os->GetLogBuffer().Length()) {
		scroll_to_bottom = true;
		log_size = os->GetLogBuffer().Length();
	}

	if(scroll_to_bottom) {
		ImGui::SetScrollHereY(1.0f);
	}
	scroll_to_bottom = false;
	ImGui::EndChild();
	if(os->IsMobile()) {
		ImGui::PopFont();
	}
}

void Log::PostUpdate() {
	if(os->IsMobile()) {
		ImGui::PopStyleVar();
		ImGui::PopFont();
	}
}

void Log::Clear() {
	os->GetLogBuffer().Clear();
}
