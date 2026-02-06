#include <string>
#include "Player.h"
#include "SceneContext.h"
#include "TextureManager.h"
#include "PlayerMove.h"
#include "Idle.h"
#include "MoveDown.h"
#include "MoveUp.h"
#include "MoveRight.h"
#include "MoveLeft.h"
#include "SingleGridAttack.h"
#include "Attack.h"
#include "SceneContext.h"
#include "UseItem.h"
#include "Use.h"

using namespace CharacterState;

Player::Player(CharacterData data
	, std::weak_ptr<Map> map
	, std::shared_ptr<IInputable> input
	, std::shared_ptr<ISoundManagerable> soundManager
	, std::shared_ptr<FieldManager> fieldManager
	, std::shared_ptr<Inventory> inventory
	, std::shared_ptr<_MessageBox> messageBox)
	:anim(std::make_unique<Animation>(data.graphicPath, SceneContext::instance().GetClass<ITextureManager>()))
	,map(map)
	,input(input)
	,soundManager(soundManager)
	,fieldManager(fieldManager)
	,inventory(inventory)
	,messageBox(messageBox)
	,scrollX(0)
	,scrollY(0)
	,maxHp(data.hp)
{
	parametor = data;
}

void Player::Init()
{
	move = std::make_shared<PlayerMove>(shared_from_this());
	attack = std::make_shared<SingleGridAttack>(shared_from_this(), SceneContext::instance().GetClass<_MessageBox>());
	useItem = std::make_shared<UseItem>(inventory);

	//アニメーション初期化
	AnimationInit();

	//行動完了したなら待機状態に戻す
	actionFinished.Where([&]() 
		{
			return (actionFinished == false) ? true : false;
		})
		.Subscribe([&](bool x)
		{
			//アニメーション停止
			anim->StopAnimation();

			ChangeState("idle");
		});

	//状態を登録
	RegisterState();
}

void Player::StateSelect()
{
	if (currentState != stateMap["idle"])	return;

	//入力判定

	//攻撃
	{
		if (input->IsPressedThisFrame("attack"))
		{
			soundManager->PlaySe("playerAttack");
			ChangeState("attack");

			return;
		}
	}

	//アイテム使用
	{
		if (input->IsPressedThisFrame("item1"))
		{
			inventoryIndex = 0;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item2"))
		{
			inventoryIndex = 1;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item3"))
		{
			inventoryIndex = 2;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item4"))
		{
			inventoryIndex = 3;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item5"))
		{
			inventoryIndex = 4;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item6"))
		{
			inventoryIndex = 5;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item7"))
		{
			inventoryIndex = 6;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item8"))
		{
			inventoryIndex = 7;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item9"))
		{
			inventoryIndex = 8;

			ChangeState("item");

			return;
		}
		if (input->IsPressedThisFrame("item0"))
		{
			inventoryIndex = 9;

			ChangeState("item");

			return;
		}
	}

	//方向転換
	{
		if (input->IsPressed("right") && input->IsPressed("direction"))
		{
			//方向転換
			currentDirection = Direction::right;

			//アニメーション切り替え
			anim->ChangeAnimation("right");

			return;
		}
		if (input->IsPressed("left") && input->IsPressed("direction"))
		{
			currentDirection = Direction::left;

			anim->ChangeAnimation("left");

			return;
		}
		if (input->IsPressed("up") && input->IsPressed("direction"))
		{
			currentDirection = Direction::up;

			anim->ChangeAnimation("up");

			return;
		}
		if (input->IsPressed("down") && input->IsPressed("direction"))
		{
			currentDirection = Direction::down;

			anim->ChangeAnimation("down");

			return;
		}
	}
	 
	//移動
	{
		if (input->IsPressed("right"))
		{
			//方向転換
			currentDirection = Direction::right;

			//アニメーション切り替え
			anim->ChangeAnimation("right");


			//移動可能なら移動する
			if (map.lock()->IsMoveOk(x, y, currentDirection))
			{
				//当たり判定を移動させる
				map.lock()->SetDestinationCollison(x, y, currentDirection);

				//アニメーションスタート
				anim->StartAnimation();

				//状態切り替え
				ChangeState("right");

				return;
			}
		}
		if (input->IsPressed("left"))
		{
			currentDirection = Direction::left;

			anim->ChangeAnimation("left");

			if (map.lock()->IsMoveOk(x, y, currentDirection))
			{
				map.lock()->SetDestinationCollison(x, y, currentDirection);

				anim->StartAnimation();

				ChangeState("left");

				return;
			}
		}
		if (input->IsPressed("up"))
		{
			currentDirection = Direction::up;

			anim->ChangeAnimation("up");

			if (map.lock()->IsMoveOk(x, y, currentDirection))
			{
				map.lock()->SetDestinationCollison(x, y, currentDirection);

				anim->StartAnimation();

				ChangeState("up");

				return;
			}
		}
		if (input->IsPressed("down"))
		{
			currentDirection = Direction::down;

			anim->ChangeAnimation("down");

			if (map.lock()->IsMoveOk(x, y, currentDirection))
			{
				map.lock()->SetDestinationCollison(x, y, currentDirection);

				anim->StartAnimation();

				ChangeState("down");

				return;
			}
		}
	}
}

void Player::Update()
{
	currentState->Update(shared_from_this());
}

void Player::Draw()
{
	//複数回使うものをキャッシュしておく
	int mapDrawPointX = map.lock()->GetMapDrawPointX();
	int mapDrawPointY = map.lock()->GetMapDrawPointY();
	int mapChipSize = map.lock()->GetMapChipSize();

	//描画
	anim->Draw((x - mapDrawPointX) * mapChipSize,
		(y - mapDrawPointY) * mapChipSize,
		(x - mapDrawPointX + 1) * mapChipSize,
		(y - mapDrawPointY + 1) * mapChipSize);
}

void Player::AnimationInit()
{
	//アニメーション登録
	anim->RegisterAnimation("down", 0, 2);
	anim->RegisterAnimation("left", 3, 5);
	anim->RegisterAnimation("right", 6, 8);
	anim->RegisterAnimation("up", 9, 11);

	anim->SetAnimationSpeed(100);

	anim->ChangeAnimation("down");

	anim->StopAnimation();
}

void Player::RegisterState()
{
	//ステートマップ登録
	stateMap["idle"]	= std::make_shared<Idle>();
	stateMap["right"]	= std::make_shared<MoveRight>();
	stateMap["left"]	= std::make_shared<MoveLeft>();
	stateMap["up"]		= std::make_shared<MoveUp>();
	stateMap["down"]	= std::make_shared<MoveDown>();
	stateMap["attack"]	= std::make_shared<Attack>();
	stateMap["item"]	= std::make_shared<Use>();

	currentState = stateMap["idle"];
}

void Player::OnScroll(int scrollX, int scrollY)
{
	this->scrollX -= scrollX;
	this->scrollY -= scrollY;
}

void Player::StopScroll()
{
	scrollX = 0;
	scrollY = 0;
}

void Player::Spawn()
{
	//ランダムな座標を取得し、スポーン可能ならスポーン
	while (true)
	{
		x = GetRand(map.lock()->GetMapWidth() - 1);
		y = GetRand(map.lock()->GetMapHeight() - 1);

		if (map.lock()->IsMoveOk(x, y, Direction::non))
		{
			break;
		}
	}

	map.lock()->SetDestinationCollison(x, y, Direction::non);
}

void Player::Death()
{

}

void Player::GetDamege(int damege)
{
	parametor.hp -= damege;
	if (parametor.hp < 0)
	{
		parametor.hp = 0;
	}
}

void Player::GetHeel(int value)
{
	parametor.hp += value;
	if (parametor.hp > maxHp)
	{
		parametor.hp = maxHp;
	}
}

void Player::GetItem()
{
	std::shared_ptr<FieldItem> item = fieldManager->IsThisPosInItem(x, y);
	if (item != nullptr)
	{
		//インベントリがいっぱいなら持たない
		if (!inventory->IsInventoryFull())
		{
			//インベントリにアイテムを加え、フィールド上から消す
			inventory->AddItem(item->AddInventoryItem());
			fieldManager->DeleteItem(item);

			//メッセージ追加
			messageBox->AddGetItemMessage(item->GetItemName());

			//音を鳴らす
			soundManager->PlaySe("getItem");
		}
		else
		{
			messageBox->AddFullInventoryMessage();
		}
	}
}

bool Player::IsThisPosStairs()
{
	if (map.lock()->IsStairs(x, y))
	{
		return true;
	}

	return false;
}