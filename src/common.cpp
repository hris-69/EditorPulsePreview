#include <Geode/modify/AudioEffectsLayer.hpp>
#include <Geode/modify/ObjectToolbox.hpp>
#include <Geode/modify/GameObject.hpp>
#include "hooks/LevelEditorLayer.hpp"
#include "classes/RodGameObject.hpp"

// NOTE: AudioEffectsLayer::audioStep has to be hooked because
// Robtop didn't add a null check for PlayLayer, causing the game
// to crash when AEL is added elsewhere. Thanks, Robtop
class $modify(AudioEffectsLayer) {
    static void onModify(auto& self) {
        self.setHookPriorityPre("AudioEffectsLayer::audioStep", Priority::Replace)
            ? log::info("Successfully set hook priority for AudioEffectsLayer::audioStep")
            : log::error("Failed to set hook priority for AudioEffectsLayer::audioStep");
    }

	void audioStep(float dt) {
		m_timeElapsed += dt;

        if (!m_tickArray || m_tickArray->count() < 2)
            return;

        if (static_cast<CCString*>(m_tickArray->objectAtIndex(0))->floatValue() >= m_timeElapsed)
            return;

        if (const auto playLayer = PlayLayer::get())
            if (playLayer->m_isPracticeMode) return;

        const auto effect = static_cast<CCString*>(m_tickArray->objectAtIndex(1))->floatValue();
        m_tickArray->removeObjectAtIndex(0, true);
        m_tickArray->removeObjectAtIndex(0, true);
        triggerEffect(effect);
	}
};

class $modify(GameObject) {
    static void onModify(auto& self) {
        g_hkCreateWithKey = self.getHook("GameObject::createWithKey").unwrap();
        g_hkCreateWithKey->setAutoEnable(false);
    }

    static GameObject* createWithKey(int key) {
        GameObject* ret = nullptr;
        const auto frame = ObjectToolbox::sharedState()->intKeyToFrame(key);

        if (isRod(key)) {
            ret = RodGameObject::create(frame);
        } else if (key == ROD_BALL_ID) {
            ret = RodBallGameObject::create(frame);
        } else {
            return GameObject::createWithKey(key);
        }

        ret->m_objectID = key;
        if (ret->m_unk390 == 7) ret->m_unk390 = std::to_underlying(ret->m_objectType);
        return ret;
    }
};

class $modify(ObjectToolbox) {
    static void onModify(auto& self) {
        g_hkIntKeyToFrame = self.getHook("ObjectToolbox::intKeyToFrame").unwrap();
        g_hkIntKeyToFrame->setAutoEnable(false);
    }

    const char* intKeyToFrame(int key) {
        if (key != ROD_BALL_ID)
            return ObjectToolbox::intKeyToFrame(key);

        static std::string s_rodBallFrame;
        const auto lel = modify_cast<MyLevelEditorLayer*>(LevelEditorLayer::get());
        return (s_rodBallFrame = fmt::format("rod_ball_{:02}_001.png", lel ? lel->m_fields->m_rodBallIndex : 1)).c_str();
    }
};

void enableHooks(bool enable) {
    for (const auto& hook : {g_hkCreateWithKey, g_hkIntKeyToFrame}) {
        if (enable) {
            hook->enable()
                ? log::info("Successfully enabled the {} hook", hook->getDisplayName())
                : log::error("Failed to enable the {} hook", hook->getDisplayName());
        } else {
            hook->disable()
                ? log::info("Successfully disabled the {} hook", hook->getDisplayName())
                : log::error("Failed to disable the {} hook", hook->getDisplayName());
        }
    }
}

bool isRod(int id) {
    return id >= SHORT_ROD_ID && id <= TALL_ROD_ID;
}