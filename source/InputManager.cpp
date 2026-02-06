#include <Dxlib.h>
#include "InputManager.h"

InputManager::InputManager()
{
	inputActionMap["up"] = { KEY_INPUT_UP };		//上移動
	inputActionMap["down"] = { KEY_INPUT_DOWN };		//下移動
	inputActionMap["left"] = { KEY_INPUT_LEFT };		//左移動
	inputActionMap["right"] = { KEY_INPUT_RIGHT };		//右移動

	inputActionMap["decision"] = { KEY_INPUT_Z };		//決定

	inputActionMap["attack"] = { KEY_INPUT_Z };		//攻撃

	inputActionMap["direction"] = { KEY_INPUT_LSHIFT };		//方向転換

	inputActionMap["item1"] = { KEY_INPUT_1 };		//アイテム使用
	inputActionMap["item2"] = { KEY_INPUT_2 };
	inputActionMap["item3"] = { KEY_INPUT_3 };
	inputActionMap["item4"] = { KEY_INPUT_4 };
	inputActionMap["item5"] = { KEY_INPUT_5 };
	inputActionMap["item6"] = { KEY_INPUT_6 };
	inputActionMap["item7"] = { KEY_INPUT_7 };
	inputActionMap["item8"] = { KEY_INPUT_8 };
	inputActionMap["item9"] = { KEY_INPUT_9 };
	inputActionMap["item0"] = { KEY_INPUT_0 };
}

void InputManager::Update()
{
	//前回のキーの情報を保存
	prevActionState = currentActionState;

	//すべてのキーの入力状態を取得する
	char keyState[256];
	GetHitKeyStateAll(keyState);

	//割り当てているアクションのキーの入力をチエック
	for (const auto& mapInfo : inputActionMap)
	{
		bool isPressed = false;
		for (const auto& inputInfo : mapInfo.second)
		{
			isPressed = keyState[inputInfo];

			//ヒットしたら抜ける
			if (isPressed)
			{
				break;
			}
		}
		currentActionState[mapInfo.first] = isPressed;
	}
}

bool InputManager::IsPressedThisFrame(const std::string& actionName)
{
	if (IsPressed(actionName))
	{
		return !prevActionState[actionName];
	}
	else
	{
		return false;
	}
}

bool InputManager::IsPressed(const std::string& actionName)
{
	return currentActionState[actionName];
}

bool InputManager::IsReleasedThisFrame(const std::string& actionName)
{
	if (!IsPressed(actionName))
	{
		return prevActionState[actionName];
	}
	else
	{
		return false;
	}
}