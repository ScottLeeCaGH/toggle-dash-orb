#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(MyPlayerObject, PlayerObject) {
    struct Fields {
        bool m_toggleDashActive = false;
        bool m_allowStop = false;
    };

    // 1. Click 1 on dash orb: only activate toggle mode if the checkbox is checked
    void startDashing(DashRingObject* object) {
        PlayerObject::startDashing(object);
        if (Mod::get()->getSettingValue<bool>("enabled")) {
            m_fields->m_toggleDashActive = true;
            m_fields->m_allowStop = false;
        }
    }

    // 2. Click 2 anywhere while dashing: unlock and stop dashing
    bool pushButton(PlayerButton button) {
        if (button == PlayerButton::Jump && m_fields->m_toggleDashActive && this->m_isDashing) {
            m_fields->m_allowStop = true;
            this->stopDashing();
            return true;
        }
        return PlayerObject::pushButton(button);
    }

    // 3. Block normal button-release stopDashing unless Click 2, S block, or reset allowed it
    void stopDashing() {
        if (m_fields->m_toggleDashActive && !m_fields->m_allowStop) {
            return;
        }
        m_fields->m_toggleDashActive = false;
        m_fields->m_allowStop = false;
        PlayerObject::stopDashing();
    }

    // 4. Reset cleanly on level restart or death
    void resetObject() {
        m_fields->m_toggleDashActive = false;
        m_fields->m_allowStop = true;
        PlayerObject::resetObject();
    }

    void playerDestroyed(bool p0) {
        m_fields->m_toggleDashActive = false;
        m_fields->m_allowStop = true;
        PlayerObject::playerDestroyed(p0);
    }
};

class $modify(MyGJBaseGameLayer, GJBaseGameLayer) {
    // 5. Auto-stop when touching an S block (ID 1829)
    void collisionCheckObjects(PlayerObject* player, std::vector<GameObject*>* objs, int count, float dt) {
        if (player && player->m_isDashing) {
            auto* myPlayer = static_cast<MyPlayerObject*>(player);
            if (myPlayer->m_fields->m_toggleDashActive && objs) {
                for (int i = 0; i < count; i++) {
                    GameObject* obj = (*objs)[i];
                    if (obj && obj->m_objectID == 1829) {
                        myPlayer->m_fields->m_allowStop = true;
                        break;
                    }
                }
            }
        }
        GJBaseGameLayer::collisionCheckObjects(player, objs, count, dt);
    }
};
