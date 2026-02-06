#include "FieldManager.h"
#include "Character.h"

void FieldManager::Init()
{
	characterList.clear();
	itemList.clear();
}

void FieldManager::RegisterDamegableObject(std::shared_ptr<Character> character)
{
	characterList.push_back(character);
}

void FieldManager::RegisterItem(std::shared_ptr<FieldItem> item)
{
	itemList.push_back(item);
}

std::shared_ptr<IDamegable> FieldManager::IsThisPosInDamege(int x, int y)
{
	//€‚ñ‚Å‚¢‚é‚È‚çÁ‚·
	characterList.remove_if([](std::shared_ptr<Character> character)
		{
			return character->GetCahracterData().hp <= 0 ? true : false;
		});

	//ŒŸõ‚µ‚Ä•Ô‚·
	for (auto itr : characterList)
	{
		if (itr->GetPosX() == x && itr->GetPosY() == y)
		{
			return itr;
		}
	}

	//Œ©‚Â‚©‚ç‚È‚©‚Á‚½ê‡
	return nullptr;
}

std::shared_ptr<FieldItem> FieldManager::IsThisPosInItem(int x, int y)
{
	//ŒŸõ‚µ‚Ä•Ô‚·
	for (auto itr : itemList)
	{
		if (itr->GetPosX() == x && itr->GetPosY() == y)
		{
			return itr;
		}
	}

	//Œ©‚Â‚©‚ç‚È‚©‚Á‚½ê‡
	return nullptr;
}

void FieldManager::DeleteItem(std::shared_ptr<FieldItem> item)
{
	itemList.remove(item);
}

std::string FieldManager::GetTargetName(int x, int y)
{
	//ŒŸõ‚µ‚Ä•Ô‚·
	for (auto itr : characterList)
	{
		if (itr->GetPosX() == x && itr->GetPosY() == y)
		{
			return itr->GetCahracterData().name;
		}
	}

	return "null";
}

void FieldManager::DrawItem()
{
	for (auto itr : itemList)
	{
		itr->Draw();
	}
}