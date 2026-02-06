#pragma once
#include "SceneContext.h"
#include "Installer.h"
#include "Map.h"
#include "TextureManager.h"
#include "_MessageBox.h"
#include "FieldManager.h"
#include "Inventory.h"

class MainInstaller : public IInstaller
{
public:
	void InstallBindings() override
	{
		SceneContext::instance().Bind<ITextureManager, TextureManager>();
		SceneContext::instance().Bind<Map>();
		SceneContext::instance().Bind<_MessageBox>();
		SceneContext::instance().Bind<Inventory>();
		SceneContext::instance().Bind<FieldManager>();
	}
};