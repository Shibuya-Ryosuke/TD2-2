#include "TimeLimitTable.h"
#include <RyoEngine.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>

#ifdef NRELEASE
#include <imgui.h>
#endif

#pragma warning(disable: 4866)
#include <json.hpp>

using namespace RyoEngine;

namespace App {
	//保存するフォルダ
	void TimeLimitTable::SetFolderPath(const std::string& folderPath) {
		GetInstance().folderPath_ = folderPath;
	}

	std::string TimeLimitTable::GetFullPath() const {
		return folderPath_ + kFileName;
	}

	//ファイルから読む
	bool TimeLimitTable::Load() {
		using json = nlohmann::json;
		TimeLimitTable& instance = GetInstance();
		instance.entries_.clear();
		instance.maxFallDamageBonus_ = kDefaultMaxFallDamageBonus;
		instance.isDirty_ = false;
		std::ifstream file(instance.GetFullPath());
		if (!file.is_open()) {
			return false;
		}
		try {
			json j;
			file >> j;
			if (j.contains("limits") && j["limits"].is_array()) {
				for (const json& limit : j["limits"]) {
					TimeLimitEntry entry{};
					entry.fromLayer = limit.value("fromLayer", entry.fromLayer);
					entry.seconds = limit.value("seconds", entry.seconds);
					instance.entries_.push_back(entry);
				}
			}
			instance.maxFallDamageBonus_ = std::clamp(j.value("maxFallDamageBonus", kDefaultMaxFallDamageBonus), 0, kMaxFallDamageBonus);
		} catch (const json::exception& e) {
			Logger::LogError("[TimeLimitTable] Load: 読めませんでした: {}\n", e.what());
			instance.entries_.clear();
			return false;
		}
		return true;
	}

	//ファイルに書く
	void TimeLimitTable::Save() {
		using json = nlohmann::json;
		TimeLimitTable& instance = GetInstance();
		std::error_code error;
		std::filesystem::create_directories(instance.folderPath_, error);

		json j;
		j["maxFallDamageBonus"] = instance.maxFallDamageBonus_;
		j["limits"] = json::array();
		for (const TimeLimitEntry& entry : instance.entries_) {
			j["limits"].push_back({ { "fromLayer", entry.fromLayer }, { "seconds", entry.seconds } });
		}
		std::ofstream file(instance.GetFullPath());
		if (!file.is_open()) {
			Logger::LogError("[TimeLimitTable] Save: ファイルを開けませんでした: {}\n", instance.GetFullPath());
			return;
		}
		file << j.dump(4);
		instance.isDirty_ = false;
	}

	//その層の制限時間の秒数
	float TimeLimitTable::GetSeconds(int32_t layer) {
		// 行は1から数えるので合わせる
		const int32_t layerNumber = layer + 1;
		// その層以下で、いちばん大きい「何層から」の行を使う
		int32_t bestFromLayer = 0;
		float seconds = 0.0f;
		for (const TimeLimitEntry& entry : GetInstance().entries_) {
			if (entry.fromLayer <= layerNumber && entry.fromLayer > bestFromLayer) {
				bestFromLayer = entry.fromLayer;
				seconds = entry.seconds;
			}
		}
		return seconds;
	}

	int32_t TimeLimitTable::GetFallDamageBonus(float timeLeft, float timeLimit) {
		if (timeLimit <= 0.0f) {
			return 0;
		}
		//残り1秒で1ダメージ。時計の表示と同じく小数点以下は切り上げ、上限を超えないようにする
		const int32_t seconds = static_cast<int32_t>(std::ceil(std::max(timeLeft, 0.0f)));
		return std::min(seconds, GetInstance().maxFallDamageBonus_);
	}

	//制限時間のエディタ
	void TimeLimitTable::DrawEditor(int32_t layer, float timeLeft, float timeLimit) {
#ifdef NRELEASE
		TimeLimitTable& instance = GetInstance();
		//保存していない変更があればタイトルに*を付ける。###の後ろで窓を見分ける
		const char* title = instance.isDirty_ ? "制限時間 *###TimeLimitEditor" : "制限時間###TimeLimitEditor";
		if (!ImGui::Begin(title)) {
			ImGui::End();
			return;
		}

		// 今の層と残り時間。層は画面と同じ1から数える
		if (timeLimit > 0.0f) {
			ImGui::Text("現在の情報  %d層  %.1f/%.1f", layer + 1, timeLeft, timeLimit);
		} else {
			ImGui::Text("現在の情報  %d層  制限時間なし", layer + 1);
		}
		ImGui::Separator();

		instance.isDirty_ |= ImGui::DragInt("残り時間による落下ダメージ加算の上限", &instance.maxFallDamageBonus_,
			1.0f, 0, kMaxFallDamageBonus, "%d", ImGuiSliderFlags_AlwaysClamp);
		ImGui::Text("今の残り時間で落とすと +%d", GetFallDamageBonus(timeLeft, timeLimit));
		ImGui::Separator();

		if (ImGui::Button("保存")) {
			Save();
		}
		ImGui::SameLine();
		if (ImGui::Button("ファイルから読み直す")) {
			Load();
		}
		ImGui::TextUnformatted("その層以下でいちばん大きい「何層から」の行が使われる。行がない層は制限時間なし");
		ImGui::Separator();

		// 1行ずつ。消すボタンを押した行は、ループのあとで消す
		int32_t removeIndex = -1;
		for (size_t i = 0; i < instance.entries_.size(); ++i) {
			TimeLimitEntry& entry = instance.entries_[i];
			ImGui::PushID(static_cast<int32_t>(i));
			ImGui::SetNextItemWidth(100.0f);
			instance.isDirty_ |= ImGui::DragInt("層から", &entry.fromLayer, 0.1f, 1, 999);
			ImGui::SameLine();
			ImGui::SetNextItemWidth(100.0f);
			instance.isDirty_ |= ImGui::DragFloat("秒", &entry.seconds, 0.5f, 1.0f, 9999.0f, "%.1f");
			ImGui::SameLine();
			if (ImGui::Button("消す")) {
				removeIndex = static_cast<int32_t>(i);
			}
			ImGui::PopID();
		}
		if (removeIndex >= 0) {
			instance.entries_.erase(instance.entries_.begin() + removeIndex);
			instance.isDirty_ = true;
		}

		// 新しい行は、いちばん大きい層の次の層から始める
		if (ImGui::Button("行を足す")) {
			TimeLimitEntry entry{};
			for (const TimeLimitEntry& other : instance.entries_) {
				if (other.fromLayer >= entry.fromLayer) {
					entry.fromLayer = other.fromLayer + 1;
					entry.seconds = other.seconds;
				}
			}
			instance.entries_.push_back(entry);
			instance.isDirty_ = true;
		}
		ImGui::End();
#else
		(void)layer;
		(void)timeLeft;
		(void)timeLimit;
#endif
	}
}
