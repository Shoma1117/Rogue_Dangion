#pragma once
#include "ServiceLocator.h"

/// <summary>
///　シーンごとのサービスロケータ
/// </summary>
class SceneContext : public ServiceLocator
{
public:
    //シングルトン
    static SceneContext& instance() {
        static SceneContext instance;
        return instance;
    }

    SceneContext(const SceneContext&) = delete;
    SceneContext& operator=(const SceneContext&) = delete;

private:
    SceneContext() = default;
};