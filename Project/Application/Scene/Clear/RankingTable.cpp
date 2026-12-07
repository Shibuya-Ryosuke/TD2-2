#include "RankingTable.h"
#include <RyoEngine.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>

#pragma warning(disable: 4866)
#include <json.hpp>

using namespace RyoEngine;

namespace App
{
	namespace
	{
		//100分の1秒で数えたときの、いちばん長いタイムで、99分59秒99
		constexpr int32_t kMaxTime = 99 * 6000 + 59 * 100 + 99;
	}

	//保存するフォルダ
	void RankingTable::SetFolderPath(const std::string& folderPath)
	{
		GetInstance().folderPath_ = folderPath;
	}

	std::string RankingTable::GetFullPath() const
	{
		return folderPath_ + kFileName;
	}

	//ファイルから読む。数でないものと、はみ出したタイムは捨てて、速い順に並べる
	bool RankingTable::Load()
	{
		using json = nlohmann::json;
		RankingTable& instance = GetInstance();
		instance.times_.clear();
		std::ifstream file(instance.GetFullPath());
		if (!file.is_open())
		{
			return false;
		}
		try
		{
			json j;
			file >> j;
			if (j.contains("times") && j["times"].is_array())
			{
				for (const json& time : j["times"])
				{
					if (time.is_number_integer())
					{
						instance.times_.push_back(std::clamp(time.get<int32_t>(), 0, kMaxTime));
					}
				}
			}
		}
		catch (const json::exception& e)
		{
			Logger::LogError("[RankingTable] Load: 読めませんでした: {}\n", e.what());
			instance.times_.clear();
			return false;
		}
		std::sort(instance.times_.begin(), instance.times_.end());
		if (static_cast<int32_t>(instance.times_.size()) > kKeepCount)
		{
			instance.times_.resize(static_cast<size_t>(kKeepCount));
		}
		return true;
	}

	//ファイルに書く
	void RankingTable::Save()
	{
		using json = nlohmann::json;
		RankingTable& instance = GetInstance();
		std::error_code error;
		std::filesystem::create_directories(instance.folderPath_, error);
		json j;
		j["times"] = instance.times_;
		std::ofstream file(instance.GetFullPath());
		if (!file.is_open())
		{
			Logger::LogError("[RankingTable] Save: ファイルを開けませんでした: {}\n", instance.GetFullPath());
			return;
		}
		file << j.dump(4);
	}

	//同じタイムなら前からある記録を上にして入れ、保存する数を超えた分は捨てる
	int32_t RankingTable::Add(int32_t time)
	{
		RankingTable& instance = GetInstance();
		const int32_t clamped = std::clamp(time, 0, kMaxTime);
		const auto place = std::upper_bound(instance.times_.begin(), instance.times_.end(), clamped);
		const int32_t rank = static_cast<int32_t>(place - instance.times_.begin());
		if (rank >= kKeepCount)
		{
			return kNoRank;
		}
		instance.times_.insert(place, clamped);
		if (static_cast<int32_t>(instance.times_.size()) > kKeepCount)
		{
			instance.times_.resize(static_cast<size_t>(kKeepCount));
		}
		Save();
		return rank;
	}

	//記録を全部消して保存する
	void RankingTable::ClearAll()
	{
		GetInstance().times_.clear();
		Save();
	}

	//秒数を100分の1秒の数にする
	int32_t RankingTable::ToTime(float seconds)
	{
		const float clamped = std::clamp(seconds, 0.0f, static_cast<float>(kMaxTime) / 100.0f);
		return static_cast<int32_t>(std::lround(clamped * 100.0f));
	}
}
