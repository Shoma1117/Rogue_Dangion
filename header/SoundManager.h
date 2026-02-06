#pragma once
#include <string>
#include <unordered_map>

class ISoundManagerable
{
public:
	/// <summary>
	/// Œø‰Ê‰¹‚ð–Â‚ç‚·
	/// </summary>
	/// <param name="seIndex"></param>
	virtual void PlaySe(std::string seName) = 0;

	/// <summary>
	/// BGM‚ð–Â‚ç‚·
	/// </summary>
	/// <param name="bgmPath"></param>
	virtual void PlayBGM(std::string bgmPath) = 0;

	/// <summary>
	/// BGM‚ðŽ~‚ß‚é
	/// </summary>
	virtual void StopBGM() = 0;
};

class SoundManager : public ISoundManagerable
{
public:
	SoundManager();
	~SoundManager();

public:
	void PlaySe(std::string seName) override;
	void PlayBGM(std::string bgmPath) override;
	void StopBGM() override;
private:
	int bgmHandle;
	std::unordered_map<std::string, int> seHandleMap;
};