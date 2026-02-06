#pragma once
#include <thread>
#include <atomic>
#include <future>
#include <chrono>

class FadeManager
{
public:
    FadeManager();
    ~FadeManager();

    /// <summary>
    /// フェードインを開始
    /// </summary>
    void FadeIn();

    /// <summary>
    /// フェードアウトを開始
    /// </summary>
    void FadeOut();

private:
    /// <summary>
    /// フェード処理
    /// </summary>
    void RunFadeIn();

    /// <summary>
    /// フェードアウト処理
    /// </summary>
    void RunFadeOut();

private:
    /// <summary>
    /// アルファ値
    /// </summary>
    std::atomic<int> alpha;

    /// <summary>
    /// フェード中かどうか
    /// </summary>
    std::atomic<bool> fading;

    /// <summary>
    /// 非同期でおこなうためのやつ
    /// </summary>
    std::future<void> fadeFuture;
};