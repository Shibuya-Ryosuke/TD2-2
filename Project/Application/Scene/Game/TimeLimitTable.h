#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace App {
	//「何層から何秒」の1行
	struct TimeLimitEntry {
		int32_t fromLayer = 1; //この層から。画面の表示と同じ1から数える
		float seconds = 60.0f; //制限時間の秒数
	};

	//層ごとの制限時間をJSONに保存して読み、専用のエディタで直す
	//「1層から60秒、3層から45秒」なら、1〜2層は60秒、3層から先は45秒
	class TimeLimitTable {
	public:
		//保存するフォルダ
		static void SetFolderPath(const std::string& folderPath);
		//ファイルから読む。ファイルがなければ行なしのまま
		static bool Load();
		//ファイルに書く
		static void Save();
		//その層の制限時間の秒数。layerは0から数えた層。当てはまる行がなければ0で、制限時間なし
		static float GetSeconds(int32_t layer);
		//残り秒数で、ボスの落下ダメージに加える量。制限時間なしなら0
		static int32_t GetFallDamageBonus(float timeLeft, float timeLimit);
		//制限時間のエディタ。デバッグのときだけ出る
		//layerは0から数えた今の層、timeLeftとtimeLimitは今の層の残り秒数と制限時間の秒数で、いちばん上に出す
		static void DrawEditor(int32_t layer, float timeLeft, float timeLimit);

	private:
		static TimeLimitTable& GetInstance() {
			static TimeLimitTable instance;
			return instance;
		}
		std::string GetFullPath() const;

		std::vector<TimeLimitEntry> entries_; // 何層から何秒の行
		std::string folderPath_;              // 保存するフォルダ
		static constexpr float kDefaultFallDamageBonusPerSecond = 2.0f;
		static constexpr float kMaxFallDamageBonusPerSecond = 20.0f;
		static constexpr int32_t kDefaultMaxFallDamageBonus = 120;
		static constexpr int32_t kMaxFallDamageBonus = 9999; //追加ダメージの数字は4桁まで表示できる
		float fallDamageBonusPerSecond_ = kDefaultFallDamageBonusPerSecond;
		int32_t maxFallDamageBonus_ = kDefaultMaxFallDamageBonus; //残り秒数で加える量の上限
		bool isDirty_ = false;                // 保存していない変更があるか
		static inline const std::string kFileName = "TimeLimit.json";
	};
}
