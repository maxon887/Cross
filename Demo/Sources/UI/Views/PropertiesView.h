#pragma once
#include "Cross.h"
#include "View.h"
#include "UI/ShaderVisualBox.h"
#include "UI/MaterialVisualBox.h"

class FilesView;

class PropertiesView : public View {
public:
	PropertiesView(FilesView* fv);
	~PropertiesView() override;

	void PreUpdate() override;
	void Update(float sec) override;
	void PostUpdate() override;

	DockPosition GetDefaultDockPosition() const override { return DockPosition::RIGHT; }

private:
	ShaderVisualBox shaderVB;
	MaterialVisualBox materialVB;
};
