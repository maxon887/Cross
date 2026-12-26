#pragma once
#include "Cross.h"
#include "UI/Views/View.h"

class Settings : public View {
public:
	Settings() : View("Settings") { }

	virtual void Update(float sec) override;
};