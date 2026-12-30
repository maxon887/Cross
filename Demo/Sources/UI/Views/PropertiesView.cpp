#include "PropertiesView.h"
#include "FilesView.h"
#include "Demo.h"
#include "UI/MenuBar.h"
#include "System.h"
#include "Game.h"

#include "ThirdParty/ImGui/imgui.h"

PropertiesView::PropertiesView(FilesView* fv) :
	View("Properties", true), shaderVB(fv), materialVB(fv)
{
	game->ScreenChanged.Connect(&materialVB, &MaterialVisualBox::OnScreenChanged);
}

PropertiesView::~PropertiesView() {
	game->ScreenChanged.Disconnect(&materialVB, &MaterialVisualBox::OnScreenChanged);
}

void PropertiesView::PreUpdate() {
	if(os->IsMobile()) {
		ImGui::PushFont(demo->big_font);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
		ImGui::SetNextWindowSize(ImVec2((float)os->GetWindowWidth(), (float)os->GetWindowHeight() - demo->GetMenuBar()->GetHeight()));
		ImGui::SetNextWindowPos(ImVec2(0, demo->GetMenuBar()->GetHeight()));
		SetFlags(	ImGuiWindowFlags_NoCollapse |
					ImGuiWindowFlags_NoMove |
					ImGuiWindowFlags_NoResize);
	}
}

void PropertiesView::Update(float sec) {
	if(os->IsMobile()) {
		ImGui::PushFont(demo->small_font);
	}
	shaderVB.Update();
	materialVB.Update();
	if(os->IsMobile()) {
		ImGui::PopFont();
	}
}

void PropertiesView::PostUpdate() {
	if(os->IsMobile()) {
		ImGui::PopStyleVar();
		ImGui::PopFont();
	}
}
