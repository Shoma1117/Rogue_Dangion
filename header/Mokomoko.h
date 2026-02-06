#pragma once
#include "IEnemyActor.h"
#include "Map.h"
#include "Animation.h"
#include "_MessageBox.h"
#include "SoundManager.h"

class Mokomoko : public IEnemyActor
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Mokomoko(CharacterData data
		, std::shared_ptr<Map> map
		, std::weak_ptr<Player> player
		, std::shared_ptr<_MessageBox> messageBox
		, std::shared_ptr<ISoundManagerable> soundManager);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~Mokomoko() = default;

	/// <summary>
	/// 初期化
	/// </summary>
	void Init() override;

	/// <summary>
	/// 状態遷移
	/// </summary>
	void StateSelect() override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update() override;

	/// <summary>
	/// 描画
	/// </summary>
	void Draw() override;

	/// <summary>
	/// スポーン
	/// </summary>
	void Spawn() override;

	/// <summary>
	/// 死亡
	/// </summary>
	void Death() override;

	/// <summary>
	/// ダメージ処理
	/// </summary>
	/// <param name="damege"></param>
	void GetDamege(int damege) override;

private:
	/// <summary>
	/// 状態を登録する
	/// </summary>
	void RegisterState() override;

	/// <summary>
	/// アニメーション設定
	/// </summary>
	void AnimationInit();

private:
	//アニメーション管理クラス
	std::unique_ptr<Animation> anim;

	//マップ管理クラス
	std::shared_ptr<Map> map;

	//プレイヤークラス
	std::weak_ptr<Player> player;

	//サウンド管理クラス
	std::shared_ptr<ISoundManagerable> soundManager;
};
