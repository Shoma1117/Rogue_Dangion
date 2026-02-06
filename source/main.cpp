#include <DxLib.h>
#include <memory>
#include "FpsControll.h"
#include "GameManager.h"
#include "ProjectInstaller.h"
#include "ProjectContext.h"
#include "GameCommon.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
#ifdef _DEBUG
    ChangeWindowMode(true);
#else
    ChangeWindowMode(false);
#endif
    //DxLib初期化
    if (DxLib_Init() == -1) return -1;

    // 画面モードの設定
    SetGraphMode(SCREEN_WIDTH, SCREEN_HEIGHT, COLOR_BIT);
    
    // 裏画面に描画するように設定する
    SetDrawScreen(DX_SCREEN_BACK);

    //フォント設定
    FontSetting("./res/DotFont.otf");

    //サービスロケータ設定
    ProjectInstaller projectInstaller;
    projectInstaller.InstallBindings();

    //インスタンス生成
    std::unique_ptr<FpsControll> fpsControll = std::make_unique<FpsControll>();
    std::unique_ptr<GameManager> gameManager = std::make_unique<GameManager>(ProjectContext::instance().GetClass<ISceneManagerable>()
                                                                            ,ProjectContext::instance().GetClass<IInputable>());

    //ゲームループ
    while ((ProcessMessage() == 0) && (CheckHitKey(KEY_INPUT_ESCAPE) == 0))		// ESCが押されたかどうか
    {
        //fpsを記録する
        fpsControll->Update();

        // 裏画面に描かれているものを一旦全部消す（黒塗りつぶし）
        ClearDrawScreen();

        {
            //更新
            gameManager->Update();
            //描画
            gameManager->Draw();
        }

        // 裏画面の内容を表画面に反映
        ScreenFlip();

        //60f以上なら待機する
        fpsControll->Wait();
    }

    //Dxlib終了処理
    DxLib_End();

    return 0;
}