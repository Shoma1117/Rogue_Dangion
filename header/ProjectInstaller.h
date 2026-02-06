#pragma once
#include "Installer.h"
#include "ProjectContext.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "ResourceManager.h"
#include "SoundManager.h"
#include "FadeManager.h"

class ProjectInstaller : public IInstaller
{
public:
	void InstallBindings() override
	{
		ProjectContext::instance().Bind<ISceneManagerable, SceneManager>();
		ProjectContext::instance().Bind<IInputable, InputManager>();
		ProjectContext::instance().Bind<IResouceLoadable, ResouceManager>();
		ProjectContext::instance().Bind<ISoundManagerable, SoundManager>();
		ProjectContext::instance().Bind<FadeManager>();
	}
};