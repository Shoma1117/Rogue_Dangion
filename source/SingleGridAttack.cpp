#include "SingleGridAttack.h"
#include "SceneContext.h"
#include "Character.h"

SingleGridAttack::SingleGridAttack(std::weak_ptr<Character> character, std::shared_ptr<_MessageBox> messageBox)
	:attackCounter(0)
	,attackFrame(20)
	,character(character)
	,fieldManager(SceneContext::instance().GetClass<FieldManager>())
	,messageBox(messageBox)
{

}

bool SingleGridAttack::Attack(int currentPosX, int currentPosY)
{
	++attackCounter;

	//攻撃が終わったらダメージを与える
	if (attackCounter == attackFrame)
	{
		attackCounter = 0;

		//攻撃対象取得
		std::shared_ptr<IDamegable> target = fieldManager->IsThisPosInDamege(currentPosX, currentPosY);

		//対象の名前取得
		std::string targetName = fieldManager->GetTargetName(currentPosX, currentPosY);

		//nullチェック
		if (target == nullptr)	return true;
		
		//ダメージを与える
		target->GetDamege(character.lock()->GetCahracterData().atk);

		//メッセージ出力
		messageBox->AddDamegeMessage(character.lock()->GetCahracterData().name, targetName, character.lock()->GetCahracterData().atk);

		return true;
	}
	else
	{
		return false;
	}
}