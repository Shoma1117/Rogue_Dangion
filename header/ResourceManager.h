#pragma once
#include <DxLib.h>
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <assert.h>
#include "CharacterData.h"
#include "ItemData.h"

class IResouceLoadable
{
public:
	virtual ~IResouceLoadable() = default;

	/// <summary>
	/// リソース読み込み
	/// </summary>
	/// <param name="filePath"></param>
	/// <param name="characterId"></param>
	/// <returns></returns>
	virtual CharacterData LoadCharacterData(std::string filePath, int characterId) = 0;

	/// <summary>
	/// アイテムデータ読み込み
	/// </summary>
	/// <param name="filrPath"></param>
	/// <param name="itemId"></param>
	/// <returns></returns>
	virtual ItemData LoadItemData(std::string filrPath, int itemId) = 0;
};

class ResouceManager : public IResouceLoadable
{
public:
	CharacterData LoadCharacterData(std::string filePath, int characterId) override
	{
		//ファイルを開く
		std::ifstream file(filePath);

		assert(file.is_open());
		
		//読み込んだテキスト
		std::string text;

		//データの格納先
		CharacterData data;

		//一行ずつ読み込んでいき
		while (std::getline(file, text)) 
		{
		// "{" が来たら
			if (text.find('{') != std::string::npos)
			{
			// "}" が来るまで読み込む
				while (std::getline(file, text) && text.find('}') == std::string::npos)
				{
					std::istringstream iss(text);

					std::string key;
					std::string value;

					iss >> key >> value;
					if (key == "id:")
					{
					// idが一致しなかった場合は次の "{" まで抜ける
						if(std::stoi(value) != characterId)	break;

						data.id = std::stoi(value);
					}
					else if (key == "name:")
					{
						data.name = value;
					}
					else if (key == "graphic:")
					{
						data.graphicPath = value;
					}
					else if (key == "hp:")
					{
						data.hp = std::stoi(value);
					}
					else if (key == "atk:")
					{
						data.atk = std::stoi(value);
					}
					else if (key == "def:")
					{
						data.def = std::stoi(value);
					}
				}
			}
		}

		return data;
	}

	ItemData LoadItemData(std::string filePath, int itemId) override
	{
		//ファイルを開く
		std::ifstream file(filePath);

		assert(file.is_open());

		//読み込んだテキスト
		std::string text;

		//データの格納先
		ItemData data;

		//一行ずつ読み込んでいき
		while (std::getline(file, text))
		{
			// "{" が来たら
			if (text.find('{') != std::string::npos)
			{
				// "}" が来るまで読み込む
				while (std::getline(file, text) && text.find('}') == std::string::npos)
				{
					std::istringstream iss(text);

					std::string key;
					std::string value;

					iss >> key >> value;
					if (key == "id:")
					{
						// idが一致しなかった場合は次の "{" まで抜ける
						if (std::stoi(value) != itemId)	break;

						data.id = std::stoi(value);
					}
					else if (key == "name:")
					{
						data.name = value;
					}
					else if (key == "graphic:")
					{
						data.graphicPath = value;
					}
					else if (key == "value:")
					{
						data.value = std::stoi(value);
					}
				}
			}
		}

		return data;
	}
};