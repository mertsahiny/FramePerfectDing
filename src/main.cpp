#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <cctype>
#include <filesystem>

using namespace geode::prelude;

namespace {
    // Interaction callbacks are used as provisional events until the
    // dedicated timing-window detector is implemented.
    bool s_candidateReady = false;

    void markInteraction() {
        s_candidateReady = true;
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
        CCLabelBMFont* notification = nullptr;
        float notificationTimer = 0.f;
        float lastFrameRate = 0.f;
    };

    void update(float dt) {
        PlayLayer::update(dt);

        auto fields = m_fields.self();
        if (dt > 0.f) {
            fields->lastFrameRate = 1.f / dt;
        }

        if (!fields->notification) {
            fields->notification = CCLabelBMFont::create("", "bigFont.fnt");
            if (fields->notification) {
                fields->notification->setAnchorPoint({0.f, 1.f});
                fields->notification->setPosition({
                    12.f,
                    CCDirector::sharedDirector()->getWinSize().height - 12.f
                });
                fields->notification->setScale(0.45f);
                fields->notification->setZOrder(10000);
                fields->notification->setVisible(false);
                this->addChild(fields->notification);
            }
        }

        if (s_candidateReady) {
            s_candidateReady = false;

            if (fields->notification &&
                Mod::get()->getSettingValue<bool>("enable-notification")) {
                const auto fps = static_cast<int>(std::lround(fields->lastFrameRate));
                fields->notification->setString(
                    fmt::format("{} FPS FRAME PERFECT?", fps).c_str()
                );
                fields->notification->setVisible(true);
                fields->notificationTimer = static_cast<float>(
                    Mod::get()->getSettingValue<double>("notification-duration")
                );
            }

            if (Mod::get()->getSettingValue<bool>("enable-sound")) {
                auto soundPath = Mod::get()->getSettingValue<std::filesystem::path>("custom-ding-sound");
                if (!soundPath.empty() && std::filesystem::exists(soundPath)) {
                    auto extension = soundPath.extension().string();
                    std::transform(extension.begin(), extension.end(), extension.begin(),
                        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                    if (extension == ".mp3") {
                        FMODAudioEngine::sharedEngine()->playEffect(soundPath.string().c_str());
                    }
                }
            }
        }

        if (fields->notificationTimer > 0.f) {
            fields->notificationTimer -= dt;
            if (fields->notificationTimer <= 0.f && fields->notification) {
                fields->notification->setVisible(false);
            }
        }
    }
};
