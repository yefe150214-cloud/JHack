#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

namespace {
    bool s_menuOpen = false;

    class JHackMenu final : public CCLayer {
    protected:
        CCNode* m_panel = nullptr;

        void addLabel(
            const char* value,
            CCPoint pos,
            float size,
            ccColor3B color
        ) {
            auto label = CCLabelBMFont::create(value, "bigFont.fnt");
            label->setScale(size / 30.f);
            label->setColor(color);
            label->setPosition(pos);
            m_panel->addChild(label);
        }

        void addToggle(const char* title, const char* setting, float y) {
            bool enabled = Mod::get()->getSettingValue<bool>(setting);

            auto label = CCLabelBMFont::create(title, "bigFont.fnt");
            label->setScale(.42f);
            label->setAnchorPoint({0.f, .5f});
            label->setPosition({-205.f, y});
            label->setColor({225, 235, 255});
            m_panel->addChild(label);

            auto state = CCLabelBMFont::create(
                enabled ? "ON" : "OFF",
                "bigFont.fnt"
            );

            state->setScale(.42f);
            state->setColor(
                enabled
                    ? ccColor3B{50, 235, 170}
                    : ccColor3B{255, 95, 115}
            );

            auto button = CCMenuItemExt::createSpriteExtra(
                state,
                [setting, state](CCMenuItemSpriteExtra*) {
                    bool next =
                        !Mod::get()->getSettingValue<bool>(setting);

                    Mod::get()->setSettingValue<bool>(setting, next);

                    state->setString(next ? "ON" : "OFF");
                    state->setColor(
                        next
                            ? ccColor3B{50, 235, 170}
                            : ccColor3B{255, 95, 115}
                    );
                }
            );

            auto menu = CCMenu::create();
            menu->setPosition({185.f, y});
            menu->addChild(button);
            m_panel->addChild(menu);
        }

        bool init() {
            if (!CCLayer::init())
                return false;

            auto win = CCDirector::get()->getWinSize();
            this->setContentSize(win);

            auto dim = CCLayerColor::create({0, 0, 0, 150});
            dim->setContentSize(win);
            this->addChild(dim);

            m_panel = CCNode::create();
            m_panel->setPosition({
                win.width / 2.f,
                win.height / 2.f
            });
            this->addChild(m_panel);

            auto shadow = CCLayerColor::create(
                {5, 10, 25, 245},
                500.f,
                390.f
            );
            shadow->setPosition({-250.f, -195.f});
            m_panel->addChild(shadow, 0);

            auto top = CCLayerColor::create(
                {15, 115, 185, 255},
                500.f,
                5.f
            );
            top->setPosition({-250.f, 190.f});
            m_panel->addChild(top, 1);

            addLabel(
                "JHACK",
                {-185.f, 155.f},
                43.f,
                {65, 205, 255}
            );

            addLabel(
                "GEOMETRY DASH MOD MENU",
                {25.f, 155.f},
                17.f,
                {170, 195, 220}
            );

            addLabel(
                "GAMEPLAY",
                {-185.f, 112.f},
                17.f,
                {75, 180, 255}
            );

            addToggle("Noclip", "noclip", 75.f);
            addToggle("Practice Music", "practice-music", 30.f);
            addToggle("Speedhack", "speedhack", -15.f);
            addToggle("No Particles", "no-particles", -60.f);
            addToggle("Instant Complete", "instant-complete", -105.f);
            addToggle("FPS Counter", "fps-counter", -150.f);

            auto close = CCLabelBMFont::create(
                "TAB  -  CLOSE",
                "bigFont.fnt"
            );

            close->setScale(.42f);
            close->setColor({130, 155, 180});
            close->setPosition({0.f, -178.f});
            m_panel->addChild(close);

            return true;
        }

    public:
        static JHackMenu* create() {
            auto ret = new JHackMenu();

            if (ret && ret->init()) {
                ret->autorelease();
                return ret;
            }

            CC_SAFE_DELETE(ret);
            return nullptr;
        }
    };

    void toggleMenu() {
        auto scene = CCDirector::get()->getRunningScene();

        if (!scene)
            return;

        if (s_menuOpen) {
            if (auto old = scene->getChildByID("jhack-menu")) {
                old->removeFromParentAndCleanup(true);
            }

            s_menuOpen = false;
        }
        else {
            auto menu = JHackMenu::create();

            if (menu) {
                menu->setID("jhack-menu");
                scene->addChild(menu, 9999);
                s_menuOpen = true;
            }
        }
    }
}

$on_game(Loaded) {
    listenForKeybindSettingPresses(
        "menu-key",
        [](Keybind const&, bool down, bool repeat, double) {
            if (down && !repeat) {
                toggleMenu();
            }
        }
    );
}

// Noclip
class $modify(JHackPlayerObject, PlayerObject) {
    void playerDestroyed(bool p0) {
        if (Mod::get()->getSettingValue<bool>("noclip")) {
            return;
        }

        PlayerObject::playerDestroyed(p0);
    }
};
