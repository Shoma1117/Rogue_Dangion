#pragma once
#include <assert.h>
#include <string>
#include <unordered_map>
#include <memory>
#include <DxLib.h>
#include "Texture.h"
#include "DivTexture.h"

class ITextureManager
{
public:
	ITextureManager() = default;
	~ITextureManager() = default;

	virtual std::shared_ptr<Texture> GetTexture(std::string path) = 0;
	virtual std::shared_ptr<DivTexture> GetDivTexture(std::string path) = 0;
};

/// <summary>
/// テクスチャ管理クラス
/// </summary>
class TextureManager : public ITextureManager
{
public:
	TextureManager() = default;
	~TextureManager() = default;

	/// <summary>
	/// 画像がキャッシュされているか確認して返す
	/// </summary>
	/// <param name="path"></param>
	/// <returns></returns>
	std::shared_ptr<Texture> GetTexture(std::string path) override
	{
		// ファイル名で画像クラスを検索
		auto it = textureContainer.find(path);

		// コンテナ内にあれば、その画像クラスを返す
		if (it != textureContainer.end())
		{
			return it->second;
		}

		// コンテナ内に無ければ、新しく画像クラスを作成してコンテナに登録
		auto newTexture = createTexture(path);
		textureContainer.insert(std::make_pair(path, newTexture));

		// 作成した画像クラスを返す
		return newTexture;
	}

	/// <summary>
	/// 分割ver
	/// </summary>
	/// <param name="path"></param>
	/// <returns></returns>
	std::shared_ptr<DivTexture> GetDivTexture(std::string path) override
	{
		// ファイル名で画像クラスを検索
		auto it = textureDivContainer.find(path);

		// コンテナ内にあれば、その画像クラスを返す
		if (it != textureDivContainer.end())
		{
			return it->second;
		}

		// コンテナ内に無ければ、新しく画像クラスを作成してコンテナに登録
		auto newTexture = createDivTexture(path);
		textureDivContainer.insert(std::make_pair(path, newTexture));

		// 作成した画像クラスを返す
		return newTexture;
	}

private:
	/// <summary>
	/// 画像クラスを生成
	/// </summary>
	/// <param name="path"></param>
	/// <returns></returns>
	std::shared_ptr<Texture> createTexture(std::string path)
	{
		// 画像の読込処理
		int handle = LoadGraph(path.c_str());

		assert(handle != -1);
		
		// 画像クラスの作成
		auto newTexture = std::make_shared<Texture>(handle);

		// 作成した画像クラスを返す
		return newTexture;
	};

	std::shared_ptr<DivTexture> createDivTexture(std::string path)
	{
		// 画像の読込処理
		int handle = LoadGraph(path.c_str());

		assert(handle != -1);

		//画像サイズを取得し、分割数を決める
		int graphicSizeX;
		int graphicSizeY;
		GetGraphSize(handle, &graphicSizeX, &graphicSizeY);
		DeleteGraph(handle);

		//左右の分割数、Chip１つ当たりの大きさ、全部のチップ数を決める
		int numX{}, numY{}, chipSize, allChipNum;
		if (graphicSizeX % 40 == 0 && graphicSizeY % 40 == 0)
		{
			numX = graphicSizeX / 40;
			numY = graphicSizeY / 40;
			chipSize = 40;
		}
		else if (graphicSizeX % 32 == 0 && graphicSizeY % 32 == 0)
		{
			numX = graphicSizeX / 32;
			numY = graphicSizeY / 32;
			chipSize = 32;
		}
		else if (graphicSizeX % 16 == 0 && graphicSizeY % 16 == 0)
		{
			numX = graphicSizeX / 16;
			numY = graphicSizeY / 16;
			chipSize = 16;
		}
		allChipNum = numX * numY;

		std::shared_ptr<DivTexture> divHandle = std::make_shared<DivTexture>(allChipNum, chipSize);
		
		LoadDivGraph(path.c_str(), allChipNum, numX, numY, chipSize, chipSize, divHandle->GetHandle().get(), true);

		// 作成した画像クラスを返す
		return divHandle;
	};

	std::unordered_map<std::string, std::shared_ptr<Texture>> textureContainer;
	std::unordered_map<std::string, std::shared_ptr<DivTexture>> textureDivContainer;
};