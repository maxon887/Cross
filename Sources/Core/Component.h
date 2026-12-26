#pragma once
#include "Cross.h"
#include "Property.h"

namespace tinyxml2 {
	class XMLElement;
	class XMLDocument;
}

namespace cross{

/*	Components used for create Entity special behavior. For example components can be renderable, physic behavior, sound etc.
	User components must be registered by ComponentFactory. Components have save lifetime as an Entity */
class Component {
public:
	Component(String name);
	virtual ~Component() = default;

	/* Will be called every game cycle. WARNING! Components update order unpredictable */
	virtual void Update(float sec) { }

	/* Clone whole component. Must be implemented in order to support Entity copy and spawn operations */
	virtual Component* Clone() const;
	/* Load Component from XML document. Must be implemented to support Component loading from Scene file */
	virtual bool Load(tinyxml2::XMLElement* parent);
	/* Save Component into XML document. Must be implemented to support Component save to Scene file */
	virtual bool Save(tinyxml2::XMLElement* parent, tinyxml2::XMLDocument* doc);

	/* Returns true if Component enabled */
	bool IsEnabled() const;
	/* Enables Component behavior */
	void Enable();
	/* Disables Component behaviour */
	void Disable();

	/* Returns Component's name */
	String GetName() const;
	/* Returns Entity that owns this Component */
	Entity* GetEntity();
	/* Returns component properties which will be saved on scene file */
	const Array<BaseProperty*>& GetProperties() const;
	/* Returns Entity's Transform Component if it has some */
	Transform* GetTransform();
	/* Returns Entity's Transform's position vector */
	Vector3D GetPosition() const;
	/* Set position into Entity's Transform Component */
	void SetPosition(const Vector3D& pos);

engineonly:
	Entity* entity		= nullptr;
	Array<BaseProperty*> properties;

	void TryActivateComponent();
	void TryDeactivateComponent();

protected:
	/* Will be called once at the first Activation. At this time we already have a Scene (unlike in constructor) */
	virtual bool Initialize() { return true; }
	/* Activation happens every time this component being enabled while on active Scene */
	virtual bool Activate() { return true; }
	/* Opposite to Activate. If any of 3 condition not met Deactivate will be called */
	virtual void Deactivate() { }

private:
	bool initialized	= false;
	bool enabled		= true;
	String name = "noname";

};

}