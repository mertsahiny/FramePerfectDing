#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <algorithm>
#include <cmath>
#include <filesystem>

using namespace geode::prelude;

namespace {
    // Provisional interaction signals; this is not yet a verified
    // one-frame timing-window detector.
    bool s_candidateReady = false;

    void markInteraction() {
        s_candidateReady = true;
    }

    void playDing() {
        if (!Mod::get()->getSettingValue<bool>("enable-sound")) {
            return;
        }

        const auto customPath = Mod::get()->getSettingValue<std::string>("custom-ding-sound");
        if (!customPath.empty() && std::filesystem::exists(customPath)) {
            FMODAudioEngine::sharedEngine()->playEffect(customPath);
        } else {
            FMODAudioEngine::sharedEngine()->playEffect("click_01.ogg");
        }
    }

    void showNotification(std::string const& message) {
        if (!Mod::get()->getSettingValue<bool>("enable-notification")) {
            return;
        }

        const auto duration = Mod::get()->getSettingValue<float>("notification-duration");
        const auto safeDuration = std::clamp(duration, 0.2f, 5.0f);
        Notification::create(message, NotificationIcon::Success, safeDuration)->show();
    }

    void showFramePerfectNotification(float fps) {
        showNotification(fmt::format(
            "FRAME PERFECT?  ({} FPS)",
            static_cast<int>(std::lround(fps))
        ));
    }

    void showDebugNotification() {
        showNotification("DEBUG TEST - FramePerfect Ding is working!");
        playDing();
    }
}

// Global Geode keybind: works independently of gameplay interactions.
$on_game(Loaded) {
    listenForKeybindSettingPresses(
        "debug-notification-keybind",
        [](Keybind const& keybind, bool down, bool repeat, double timestamp) {
            if (!down || repeat) {
                return;
            }
            if (!Mod::get()->getSettingValue<bool>("debug-mode")) {
                return;
            }
            showDebugNotification();
        }
    );
}

class $modify(FramePerfectGameLayer, GJBaseGameLayer) {
    void playerTouchedRing(PlayerObject* player, RingObject* ring) {
        GJBaseGameLayer::playerTouchedRing(player, ring);
        if (player == m_player1 || player == m_player2) {
            markInteraction();
        }
    }

    void playerWillSwitchMode(PlayerObject* player, GameObject* object) {
        GJBaseGameLayer::playerWillSwitchMode(player, object);
        if (player == m_player1 || player == m_player2) {
            markInteraction();
        }
    }
};

class $modify(FramePerfectPlayLayer, PlayLayer) {
    struct Fields {
        float lastFrameRate = 0.f;
    };

    void update(float dt) {
        PlayLayer::update(dt);

        auto fields = m_fields.self();
        if (dt > 0.f) {
            fields->lastFrameRate = 1.f / dt;
        }

        if (s_candidateReady) {
            s_candidateReady = false;
            showFramePerfectNotification(fields->lastFrameRate);
            playDing();
        }
    }
};
