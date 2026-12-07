#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace App
{
	//クリアタイムのランキングをJSONに保存して読む。タイムは100分の1秒の数で持ち、速い順に並べる
	//ゲームで測ったタイムを預かって、クリアシーンでランキングに入れる
	//あとでオンラインのランキングにするときは、LoadとSaveの中身を差し替える
	class RankingTable
	{
	public:
		static constexpr int32_t kKeepCount = 10; //保存しておく記録の数
		static constexpr int32_t kShownCount = 3; //リザルトに出す上位の数
		static constexpr int32_t kNoRank = -1; //ランキングに入らなかったときの順位

		static void SetFolderPath(const std::string& folderPath); //保存するフォルダ
		static bool Load(); //ファイルから読む。ファイルがなければ記録なしから始める
		static void Save(); //ファイルに書く
		//timeをランキングに入れて保存し、0から数えた順位を返す。保存する数に入らなければkNoRank
		static int32_t Add(int32_t time);
		static void ClearAll(); //記録を全部消して保存する
		static const std::vector<int32_t>& GetTimes() { return GetInstance().times_; } //速い順の記録

		//ゲームで測ったタイムを預かる。クリアシーンで受け取ったら消す
		static void SetLastTime(int32_t time) { GetInstance().lastTime_ = time; }
		static bool HasLastTime() { return GetInstance().lastTime_ >= 0; }
		static int32_t GetLastTime() { return GetInstance().lastTime_; }
		static void ForgetLastTime() { GetInstance().lastTime_ = -1; }

		//秒数を100分の1秒の数にする
		static int32_t ToTime(float seconds);

	private:
		static RankingTable& GetInstance()
		{
			static RankingTable instance;
			return instance;
		}
		std::string GetFullPath() const;

		std::vector<int32_t> times_; //速い順の記録
		std::string folderPath_; //保存するフォルダ
		int32_t lastTime_ = -1; //ゲームで測ったタイムで、なければ-1
		static inline const std::string kFileName = "Ranking.json";
	};
}
