#pragma once
#include "Cross.h"
#include "Texture.h"
#include "Base/Map.h"

namespace cross {

/*	Configuration manager. This class provide interface
	for saving and loading data in non-volatile device memory. */
class Config {
public:
	/* If true engine execution will be held when window minimized (if supported) */
	bool suspend_on_focus_lost			= true;
	/* If true engine suppose to use compressed textures */
	bool use_compressed_textures		= false;
	/* If true current platform emulates mobile device */
	bool emulate_mobile					= false;

	Config();
	~Config();

	/* Save custom user property as String */
	void SetString(const String& key, const String& value);
	/* Save custom user property as integer value */
	void SetInt(const String& key, S32 value);
	/* Save custom user property as float value */
	void SetFloat(const String& key, float value);
	/* Save custom user property as boolean value */
	void SetBool(const String& key, bool value);
	/* Gets custom user property as String */
	String GetString(const String& key, const String& def) const;
	/* Gets custom user property as integer */
	S32 GetInt(const String& key, S32 def) const;
	/* Gets custom user property as float */
	float GetFloat(const String& key, float def) const;
	/* Gets custom user property as bool */
	bool GetBool(const String& key, bool def) const;

	/* Returns texture filter that should be applied by default */
	Texture::Filter GetTextureFilter() const;

    void SaveGameConfig();
    void SaveUserConfig();

	void LoadGameConfig();
	void LoadUserConfig();

protected:
	Texture::Filter texture_filter		= Texture::Filter::NEAREST;

	Map<String, String> user_prefs = Map<String, String>();

	const String& GetString(const String& key) const;

private:
	const String empty = "";
};

}
