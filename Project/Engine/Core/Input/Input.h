#pragma once
#define DIRECTINPUT_VERSION 0x0800  // DirectInputのバージョン指定
#include <Windows.h>
#include <dinput.h>
#include <wrl.h>
#include <Xinput.h>
#include <cmath>

#include "../Base/WinApp.h"
#include "../../Core/Math/Math.h"

#pragma comment(lib,"dinput8.lib")
#pragma comment(lib,"dxguid.lib")
#pragma comment(lib,"xinput.lib")

namespace RyoEngine {
    class Input {
    public:
        enum class DeviceType {
            Keyboard,
            Gamepad,
        };

        static void Initialize(HINSTANCE hInstance, HWND hwnd);

        static void Update();

        // --- キーボード ---
        static bool PushKey(BYTE keyNumber) {
            return GetInstance()->keys_[keyNumber] & 0x80;
        }

        static bool TriggerKey(BYTE keyNumber) {
            return (GetInstance()->keys_[keyNumber] & 0x80) && !(GetInstance()->preKeys_[keyNumber] & 0x80);
        }

        // --- マウス ---
        // 0:左, 1:右, 2:中
        static bool IsMousePush(int buttonNumber) {
            return GetInstance()->mouseState_.rgbButtons[buttonNumber] & 0x80;
        }
        static bool IsMouseTrigger(int buttonNumber) {
            Input* instance = GetInstance();
            bool current = instance->mouseState_.rgbButtons[buttonNumber] & 0x80;
            bool previous = instance->preMouseState_.rgbButtons[buttonNumber] & 0x80;

            return current && !previous;
        }

        static long GetMouseRelX() {
            return GetInstance()->mouseState_.lX;
        }

        static long GetMouseRelY() {
            return GetInstance()->mouseState_.lY;
        }

        static long GetMouseWheel() {
            return GetInstance()->mouseState_.lZ;
        }

        static Vector2 GetMouseScreenPos() {
            POINT cursolPos;
            GetCursorPos(&cursolPos);

            HWND hwnd = WinApp::GetHwnd();
            ScreenToClient(hwnd, &cursolPos);

            return { static_cast<float>(cursolPos.x),static_cast<float>(cursolPos.y) };
        }

        // --- コントローラー (ボタン) ---
        static bool GetJoystickButton(WORD button) {
            if (!GetInstance()->isConnected_) return false;
            return (GetInstance()->joyState_.Gamepad.wButtons & button);
        }

        static bool GetJoystickTrigger(WORD button) {
            Input* instance = GetInstance();
            if (!instance->isConnected_) return false;
            return (instance->joyState_.Gamepad.wButtons & button) &&
                !(instance->joyStatePrevious_.Gamepad.wButtons & button);
        }

        // --- コントローラー (スティック) ---
        static float GetLeftStickX() { return GetLeftStick().x; }
        static float GetLeftStickY() { return GetLeftStick().y; }
        static float GetRightStickX() { return GetRightStick().x; }
        static float GetRightStickY() { return GetRightStick().y; }

        // X と Y をまとめて取る (デッドゾーンより内側なら {0, 0})
        static Vector2 GetLeftStick() {
            Input* instance = GetInstance();
            if (!instance->isConnected_) return { 0.0f, 0.0f };
            // 弾いて離した直後の戻りは無視する
            if (instance->leftStickIgnoreFrames_ > 0) return { 0.0f, 0.0f };
            return ApplyDeadZone(instance->joyState_.Gamepad.sThumbLX, instance->joyState_.Gamepad.sThumbLY, instance->leftStickDeadZone_);
        }
        static Vector2 GetRightStick() {
            Input* instance = GetInstance();
            if (!instance->isConnected_) return { 0.0f, 0.0f };
            // 弾いて離した直後の戻りは無視する
            if (instance->rightStickIgnoreFrames_ > 0) return { 0.0f, 0.0f };
            return ApplyDeadZone(instance->joyState_.Gamepad.sThumbRX, instance->joyState_.Gamepad.sThumbRY, instance->rightStickDeadZone_);
        }

        // デッドゾーンの変更 (0〜1。スティックを倒した距離がこれより小さいと反応しない)
        static void SetLeftStickDeadZone(float value) { GetInstance()->leftStickDeadZone_ = value; }
        static void SetRightStickDeadZone(float value) { GetInstance()->rightStickDeadZone_ = value; }

        // 弾いて離した直後に、反対側への戻りを何フレーム無視するか
        static void SetStickSnapbackFrames(int frames) { GetInstance()->stickSnapbackFrames_ = frames; }

        // デバイスタイプ
        static DeviceType GetDeviceType() {
            return GetInstance()->deviceType_;
        }

    private:
        Input() = default;
        ~Input() = default;
        Input(const Input&) = delete;
        Input& operator=(const Input&) = delete;

        static Input* GetInstance();

        Microsoft::WRL::ComPtr<IDirectInput8> directInput_;

        Microsoft::WRL::ComPtr<IDirectInputDevice8> keyboard_;
        BYTE keys_[256] = {};
        BYTE preKeys_[256] = {};

        Microsoft::WRL::ComPtr<IDirectInputDevice8> mouse_;
        DIMOUSESTATE mouseState_ = {};
        DIMOUSESTATE preMouseState_ = {};

        XINPUT_STATE joyState_ = {};
        XINPUT_STATE joyStatePrevious_ = {};
        bool isConnected_ = false;

        // スティックのデッドゾーン (倒した距離がこれより小さいと 0 にする)
        float leftStickDeadZone_ = 0.25f;
        float rightStickDeadZone_ = 0.25f;

        // 弾いて離した直後の、反対側への戻りを無視するための状態
        Vector2 leftStickPrev_ = { 0.0f, 0.0f };
        Vector2 rightStickPrev_ = { 0.0f, 0.0f };
        int leftStickIgnoreFrames_ = 0;
        int rightStickIgnoreFrames_ = 0;
        // 反対側に向いたとき、何フレーム無視するか
        int stickSnapbackFrames_ = 3;
        // 前のフレームでこれ以上倒していたら「しっかり倒していた」とみなす
        float stickSnapbackThreshold_ = 0.5f;

        // スティックの値を -1〜1 にして、デッドゾーンを当てる
        static Vector2 ApplyDeadZone(SHORT rawX, SHORT rawY, float deadZone) {
            Vector2 stick = { (float)rawX / 32768.0f, (float)rawY / 32768.0f };
            float length = std::sqrt(stick.x * stick.x + stick.y * stick.y);
            if (length < deadZone) {
                return { 0.0f, 0.0f };
            }
            return stick;
        }

        // 前のフレームでしっかり倒していて、今のフレームで反対側を向いていたら、しばらく無視する
        static void UpdateSnapback(Vector2& prev, int& ignoreFrames, Vector2 now, int snapbackFrames, float threshold) {
            if (ignoreFrames > 0) {
                --ignoreFrames;
            }
            float prevLength = std::sqrt(prev.x * prev.x + prev.y * prev.y);
            float dot = prev.x * now.x + prev.y * now.y;
            if (prevLength >= threshold && dot < 0.0f) {
                ignoreFrames = snapbackFrames;
            }
            prev = now;
        }

        DeviceType deviceType_ = DeviceType::Keyboard;
    };
}