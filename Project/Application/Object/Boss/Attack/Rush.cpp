#include "Rush.h"
#include "../../../Config/SoundConfig.h"
#include "../../../../Engine/Audio/Audio.h"
#include <algorithm>

using namespace RyoEngine;

namespace App {
	void Rush::Start(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning) {
        // 初期化
        origin_ = bossPos;
        position_ = bossPos;
        traveled_ = 0.0f;
        hasHit_ = false;
        isFellThisTick_ = false;
		
        //向きはプレイヤーへの横向き。進む距離はプレイヤーの位置まで
        forward_ = { 0.0f, 0.0f, 1.0f };
        Aim(target, tuning);

        //始めた時点のルートで警告を出す
        reach_ = BuildRoute(floor, origin_, origin_ + forward_, limit_, tuning.rushBodyRadius, route_, tuning.rushFallsIntoHole);
        StoreRouteCenters(floor);

        announcementTime_ = tuning.rushWindup;
        //コンボの途中なら硬直は1フレームで終わらせる
        recoveryTime_ = skipRecovery_ ? 0.0f : tuning.rushRecovery;
        skipRecovery_ = false;
        phase_ = AttackPhase::Announcement;
	}

	int32_t Rush::Update(const Floor& floor, [[maybe_unused]] const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& target, const BossTuning& tuning, float deltaTime) {
		isFellThisTick_ = false;
		switch (phase_) {
		case AttackPhase::Announcement:
            //ためている間はプレイヤーを追いかけて、向きと距離を合わせ直す
            if (tuning.rushIsTracking) {
                Aim(target, tuning);
            }
            //ためている間に穴をあけられたら、ルートも短くなる
            reach_ = BuildRoute(floor, origin_, origin_ + forward_, limit_, tuning.rushBodyRadius, route_, tuning.rushFallsIntoHole);
            StoreRouteCenters(floor);
            // 予告時間の減少
			TimeDecrease(announcementTime_, AttackPhase::Attack);
			if (phase_ == AttackPhase::Attack) {
				RyoEngine::Audio::PlaySE(SoundConfig::kBossCharge, SoundConfig::kSeVolume);
			}
			break;

        case AttackPhase::Attack: {
            //途中で穴があいたら、進める距離を短くする
            std::vector<Cell> route;
            reach_ = std::min(reach_, BuildRoute(floor, origin_, origin_ + forward_, limit_, tuning.rushBodyRadius, route, tuning.rushFallsIntoHole));

            //進めるだけ進む
            traveled_ = std::min(traveled_ + tuning.rushSpeed * deltaTime, reach_);
            position_ = origin_ + forward_ * traveled_;

            //穴に落ちる形態なら、体の真ん中が穴のマスに入ったところで止まって落ちる
            if (tuning.rushFallsIntoHole && floor.IsHole(floor.GetCellAt(position_))) {
                isFellThisTick_ = true;
                route_.clear();
                routeCenters_.clear();
                phase_ = AttackPhase::None;
                return 0;
            }

            //1回の突進で当たるのは1回だけ
            int32_t damage = 0;
            Vector3 toTarget = target - position_;
            toTarget.y = 0.0f;
            if (!hasHit_ && Length(toTarget) <= tuning.rushHitRadius) {
                hasHit_ = true;
                damage = tuning.damage;

                return damage;
            }

            //行けるところまで行ったら止まる
            if (traveled_ >= reach_) {
                phase_ = AttackPhase::Recovery;
            }
            break;
        }

		case AttackPhase::Recovery:
			// 硬直時間の減少
			TimeDecrease(recoveryTime_, AttackPhase::None);
            //終わったら警告を消す
            if (phase_ == AttackPhase::None) {
                route_.clear();
                routeCenters_.clear();
            }
			break;

		default:
			break;
		}
        return 0;
	}

	//プレイヤーの方を向いて、進む距離をプレイヤーの位置までにする
	void Rush::Aim(const Vector3& target, const BossTuning& tuning) {
		Vector3 toTarget = target - origin_;
		toTarget.y = 0.0f;
		//ほぼ同じ位置なら今の向きのまま
		if (Dot(toTarget, toTarget) >= 0.0001f) {
			forward_ = Normalize(toTarget);
		}
		//プレイヤーを通り過ぎないように、最大の距離とプレイヤーまでの距離の短いほう
		limit_ = std::min(tuning.rushMaxDistance, Length(toTarget));
	}

	float Rush::BuildRoute(const Floor& floor, const RyoEngine::Vector3& bossPos, const RyoEngine::Vector3& targetPos, float maxDistance, float bodyRadius, std::vector<Cell>& route, bool canFall) {
        // 古い道を削除
        route.clear();

        //横の向きだけ見る
        Vector3 toTarget = targetPos - bossPos;
        toTarget.y = 0.0f;
        if (Dot(toTarget, toTarget) < 0.0001f) {
            return 0.0f;
        }
        const Vector3 forward = Normalize(toTarget);
        //体の幅を調べるための横向き
        const Vector3 side = Cross(Vector3{ 0.0f, 1.0f, 0.0f }, forward);

        //1マスの1/4ずつ進めて調べる
        const float step = std::min(floor.GetTileSizeX(), floor.GetTileSizeZ()) * 0.25f;
        const Cell startCell = floor.GetCellAt(bossPos);

        float distance = 0.0f;
        while (distance + step <= maxDistance) {
            const float next = distance + step;
            const Vector3 center = bossPos + forward * next;

            //体の真ん中と左右の端が触るマス
            const Cell cells[3] = {
                floor.GetCellAt(center),
                floor.GetCellAt(center + side * bodyRadius),
                floor.GetCellAt(center - side * bodyRadius),
            };

            //どれか1つでも穴か外なら、ここで止める。落ちる形態なら外のときだけ止める
            bool isBlocked = false;
            for (const Cell& cell : cells) {
                if (!floor.Contains(cell)) {
                    isBlocked = true;
                    break;
                }
                if (!canFall && !floor.IsSolid(cell)) {
                    isBlocked = true;
                    break;
                }
            }
            if (isBlocked){
                break;
            }

            //まだ入れていないマスだけ記録する。ボスが今いるマスは入れない
            for (const Cell& cell : cells) {
                if (cell == startCell || std::find(route.begin(), route.end(), cell) != route.end()) {
                    continue;
                }
                //穴のマスには警告を出さない
                if (!floor.IsSolid(cell)) {
                    continue;
                }
                route.push_back(cell);
            }
            distance = next;
        }
        return distance;
	}

    void Rush::Cancel() {
        AttackBase::Cancel();
        routeCenters_.clear();
    }

    void Rush::StoreRouteCenters(const Floor& floor) {
        routeCenters_.clear();
        for (const Cell& cell : route_) {
            routeCenters_.push_back(floor.GetCellCenter(cell));
        }
        tileSize_ = { floor.GetTileSizeX(), floor.GetTileSizeZ() };
    }
}