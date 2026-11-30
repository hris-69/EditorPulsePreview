#pragma once

#include <Geode/modify/LevelEditorLayer.hpp>
#include "../common.hpp"

using namespace geode::prelude;

struct MyLevelEditorLayer : Modify<MyLevelEditorLayer, LevelEditorLayer> {
    struct Fields {
        std::vector<GameObject*> m_pulsingObjects {};
		AudioEffectsLayer* m_AEL = nullptr;
        uint8_t m_rodBallIndex = 1;
        bool m_wasPulsing = false;

        Fields() { enableHooks(true); }
        ~Fields() { enableHooks(false); }
	};

    bool init(GJGameLevel* level, bool noUI);
    void updateEditor(float dt);
    void levelSettingsUpdated();
    void addSpecial(GameObject* object);
    void removeSpecial(GameObject* object);
    GameObject* createObject(int key, CCPoint position, bool noUndo);
    void removeObject(GameObject* object, bool noUndo);
    void setupAudioEffects();
};