#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <cctype>
#include <filesystem>

using namespace geode::prelude;

namespace {
    // These callbacks are provisional signals, not a complete one-frame
    // timing-window detector. Keep the UI/audio path independent of detection.
    bool s_candidateReady = false;

    void markInteraction() {
        s_candidateReady = true;
    }

    void playDing() {
        if (!Mod::get()->getSettingValue<bool>("enable-sound")) {
            return;
        }

        auto customPath = Mod::get()->getSettingValue<std::filesystem::path>("custom-ding-sound");
        std::filesystem::path soundPath;

        if (!customPath.empty() && std::filesystem::exists(customPath)) {
            soundPath = customPath;
        } else {
            soundPath = Mod::get()->getResourcesDir() / "ding.wav";
        }

        if (!std::filesystem::exists(soundPath)) {
            log::warn("Ding sound file not found: {}", soundPath.string());
            return;
        }

        auto result = FMODAudioEngine::sharedEngine()->playEffect(soundPath.string());
        if (result == 0) {
            log::warn("Geometry Dash could not start the FramePerfect Ding sound: {}", soundPath.string());
        }
    }

    void showFramePerfectNotification(float fps) {
        if (!Mod::get()->getSettingValue<bool>("enable-notification")) {
            return;
        }

        const auto duration = Mod::get()->getSettingValue<float>("notification-duration");
        const auto safeDuration = std::clamp(duration, 0.2f, 5.0f);
        const auto message = fmt::format("FRAME PERFECT?  ({} FPS)", static_cast<int>(std::lround(fps)));

        Notification::create(message, NotificationIcon::Success, safeDuration)->show();
    }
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
