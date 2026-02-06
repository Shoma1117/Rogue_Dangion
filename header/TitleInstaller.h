#pragma once
#include "Installer.h"
#include "TextureManager.h"
#include "SceneContext.h"

class TitleInstaller : public IInstaller
{
public:
	void InstallBindings() override
	{
		SceneContext::instance().Bind<ITextureManager, TextureManager>();
	}
};