#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    // Correlate input and interaction callbacks during one collision step.
    bool s_inputPressedThisStep = false;
    bool s_interactionThisStep = false;
    bool s_candidateReady = false;

    void markInteraction() {
        s_interactionThisStep = true;
    }
}

class $modify(FramePerfectGameLayer, GJBaseGameLayer) {
    void playerButton(bool down, bool player1) {
        GJBaseGameLayer::playerButton(down, player1);
        if (down && player1) {
            s_inputPressedThisStep = true;
        }
    }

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

    void playerTouchedObject(PlayerObject* player, GameObject* object) {
        GJBaseGameLayer::playerTouchedObject(player, object);
        if (player == m_player1 || player == m_player2) {
            markInteraction();
        }
    }

    void postCollisionCheck() {
        GJBaseGameLayer::postCollisionCheck();

        if (s_inputPressedThisStep && s_interactionThisStep) {
            s_candidateReady = true;
        }

        s_inputPressedThisStep = false;
        s_interactionThisStep = false;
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
                // Temporary built-in SFX; replace with the custom ding after CI
                // confirms the project builds against the current SDK.
                FMODAudioEngine::sharedEngine()->playEffect("click_01.ogg");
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
