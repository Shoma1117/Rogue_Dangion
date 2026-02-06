#include "Mokomoko.h"
#include "SingleGridMove.h"
#include "SceneContext.h"
#include "Idle.h"
#include "MoveDown.h"
#include "MoveUp.h"
#include "MoveRight.h"
#include "MoveLeft.h"
#include "Player.h"
#include "GameCommon.h"
#include "_MessageBox.h"
#include "Attack.h"
#include "SingleGridAttack.h"

using namespace CharacterState;

/// <summary>
/// コンストラクタ
/// </summary>
Mokomoko::Mokomoko(CharacterData data
	, std::shared_ptr<Map> map
	, std::weak_ptr<Player> player
	, std::shared_ptr<_MessageBox> messageBox
	, std::shared_ptr<ISoundManagerable> soundManager)
	: map(map)
	, anim(std::make_unique<Animation>(data.graphicPath, SceneContext::instance().GetClass<ITextureManager>()))
	, player(player)
	, soundManager(soundManager)
{
	parametor = data;
	this->messageBox = messageBox;
	seachRange = 5;
	isValid = true;

	Spawn();
}

/// <summary>
/// 初期化
/// </summary>
void Mokomoko::Init()
{
	move = std::make_shared<SingleGridMove>(shared_from_this(), map);
	attack = std::make_shared<SingleGridAttack>(shared_from_this(), SceneContext::instance().GetClass<_MessageBox>());

	AnimationInit();

	RegisterState();

	//行動完了したなら待機状態に戻す
	actionFinished.Where([&]()
		{
			return (actionFinished == false) ? true : false;
		})
		.Subscribe([&](bool x)
			{
				ChangeState("idle");
			});
}

/// <summary>
/// 状態遷移
/// </summary>
void Mokomoko::StateSelect()
{
	//死亡しているなら何もしない
	if (!isValid)
	{
		actionFinished = true;
		return;
	}

	// 隣接する場所にプレイヤーがいた場合攻撃
	bool sidePlayer = (std::abs(player.lock()->GetPosX() - x) == 1 && player.lock()->GetPosY() == y) ||
		(std::abs(player.lock()->GetPosY() - y) == 1 && player.lock()->GetPosX() == x);

	//攻撃処理
	if (sidePlayer)
	{
		//プレイヤーの方向を向かせる
		if (player.lock()->GetPosX() < x)
		{
			currentDirection = Direction::left;
			anim->ChangeAnimation("left");
		}
		else if (player.lock()->GetPosX() > x)
		{
			currentDirection = Direction::right;
			anim->ChangeAnimation("right");
		}
		else if (player.lock()->GetPosY() < y)
		{
			currentDirection = Direction::up;
			anim->ChangeAnimation("up");
		}
		else if (player.lock()->GetPosY() > y)
		{
			currentDirection = Direction::down;
			anim->ChangeAnimation("down");
		}

		//サウンド処理
		soundManager->PlaySe("mokomokoAttack");

		//状態変化
		ChangeState("attack");
	}
	//移動処理
	else if (player.lock()->GetPosX() < x)
	{
		//移動可能なら移動する
		if (map->IsMoveOk(x, y, Direction::left))
		{
			//方向転換
			currentDirection = Direction::left;

			//当たり判定を移動させる
			map->SetDestinationCollison(x, y, currentDirection);

			//アニメーション切り替え
			anim->ChangeAnimation("left");

			//状態切り替え
			currentState = stateMap["left"];
		}
	}
	else if (player.lock()->GetPosX() > x)
	{
		if (map->IsMoveOk(x, y, Direction::right))
		{
			currentDirection = Direction::right;

			map->SetDestinationCollison(x, y, currentDirection);

			anim->ChangeAnimation("right");

			currentState = stateMap["right"];
		}
	}
	else if (player.lock()->GetPosY() < y)
	{
		if (map->IsMoveOk(x, y, Direction::up))
		{
			currentDirection = Direction::up;

			map->SetDestinationCollison(x, y, currentDirection);

			anim->ChangeAnimation("up");

			currentState = stateMap["up"];
		}
	}
	else if (player.lock()->GetPosY() > y)
	{
		if (map->IsMoveOk(x, y, Direction::down))
		{
			currentDirection = Direction::down;

			map->SetDestinationCollison(x, y, currentDirection);

			anim->ChangeAnimation("down");

			currentState = stateMap["down"];
		}
	}

	//動いてないなら、なにも出来なかったということで行動完了にする
	if (currentState == stateMap["idle"])
	{
		actionFinished = true;
	}
}

/// <summary>
/// 更新
/// </summary>
void Mokomoko::Update()
{
	currentState->Update(shared_from_this());
}

/// <summary>
/// 描画
/// </summary>
void Mokomoko::Draw()
{
	//複数回使うものをキャッシュしておく
	int drawMapChipNumX = map->GetDrawMapChipNumX();
	int drawMapChipNumY = map->GetDrawMapChipNumY();

	int mapDrawPointX = map->GetMapDrawPointX();
	int mapDrawPointY = map->GetMapDrawPointY();

	int mapChipSize = map->GetMapChipSize();

	int scrollX = player.lock()->GetScrollX();
	int scrollY = player.lock()->GetScrollY();

	for (int i = -1; i < drawMapChipNumY; ++i)
	{
		for (int j = -1; j < drawMapChipNumX; ++j)
		{
			if (j + mapDrawPointX < 0 || i + mapDrawPointY < 0 ||
				j + mapDrawPointX >= map->GetMapWidth() || i + mapDrawPointY >= map->GetMapHeight()) continue;

			if ((i + mapDrawPointY == y) && (j + mapDrawPointX == x))
			{
				anim->Draw(j * mapChipSize + scrollX - drawPointX,
					i * mapChipSize + scrollY - drawPointY,
					j * mapChipSize + mapChipSize + scrollX - drawPointX,
					i * mapChipSize + mapChipSize + scrollY - drawPointY
				);
			}
		}
	}
}

/// <summary>
/// 状態を登録する
/// </summary>
void Mokomoko::RegisterState()
{
	//ステートマップ登録
	stateMap["idle"] = std::make_shared<Idle>();
	stateMap["right"] = std::make_shared<MoveRight>();
	stateMap["left"] = std::make_shared<MoveLeft>();
	stateMap["up"] = std::make_shared<MoveUp>();
	stateMap["down"] = std::make_shared<MoveDown>();
	stateMap["attack"] = std::make_shared<Attack>();

	currentState = stateMap["idle"];
}

/// <summary>
/// アニメーション設定
/// </summary>
void Mokomoko::AnimationInit()
{
	//アニメーション登録
	anim->RegisterAnimation("up", 9, 11);
	anim->RegisterAnimation("left", 3, 5);
	anim->RegisterAnimation("right", 6, 8);
	anim->RegisterAnimation("down", 0, 2);

	anim->SetAnimationSpeed(500);

	anim->ChangeAnimation("up");
}

void Mokomoko::Spawn()
{
	//ランダムな座標を取得し、スポーン可能ならスポーン
	while (true)
	{
		x = GetRand(map->GetMapWidth() - 1);
		y = GetRand(map->GetMapHeight() - 1);

		if (map->IsMoveOk(x, y, Direction::non))
		{
			break;
		}
	}

	map->SetDestinationCollison(x, y, Direction::non);
}

void Mokomoko::Death()
{
	map->ClearCollision(x, y);

	isValid = false;

	messageBox->AddDestroyMessage(parametor.name);
}

void Mokomoko::GetDamege(int damege)
{
	parametor.hp -= damege;
}