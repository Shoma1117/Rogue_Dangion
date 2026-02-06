#pragma once
#include <string>
#include <map>
#include <vector>

class IInputable
{
public:
	virtual ~IInputable() = default;

	/// <summary>
	/// 入力情報の更新
	/// </summary>
	virtual void Update() = 0;

	/// <summary>
	/// 今のフレームでボタンが押されたか
	/// </summary>
	/// <param name="actionName"></param>
	/// <returns></returns>
	virtual bool IsPressedThisFrame(const std::string& actionName) = 0;

	/// <summary>
	/// ボタンが押されているか
	/// </summary>
	/// <param name="actionName"></param>
	/// <returns></returns>
	virtual bool IsPressed(const std::string& actionName) = 0;

	/// <summary>
	/// 今のフレームでボタンが離されたか
	/// </summary>
	/// <param name="actionName"></param>
	/// <returns></returns>
	virtual bool IsReleasedThisFrame(const std::string& actionName) = 0;
};

class InputManager : public IInputable
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	InputManager();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~InputManager() = default;

	void Update() override;

	bool IsPressedThisFrame(const std::string& actionName) override;

	bool IsPressed(const std::string& actionName) override;

	bool IsReleasedThisFrame(const std::string& actionName) override;

private:
	std::map<std::string, std::vector<int>>	inputActionMap;		//入力とアクションの対応テーブル
	std::map<std::string, bool> currentActionState;				//現在のフレームのキーの状態
	std::map<std::string, bool> prevActionState;				//前のフレームのキーの状態
};