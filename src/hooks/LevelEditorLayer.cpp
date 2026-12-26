#include "LevelEditorLayer.hpp"
#include "../classes/RodGameObject.hpp"

bool MyLevelEditorLayer::init(GJGameLevel* level, bool noUI) {
    m_fields->m_rodBallIndex = utils::random::generate(1, 4);

	if (LevelEditorLayer::init(level, noUI)) {
        setupAudioEffects();
        return true;
    }

    return false;
}

void MyLevelEditorLayer::updateEditor(float dt) {
    LevelEditorLayer::updateEditor(dt);

    const auto fields = m_fields.self();
    if (!m_editorUI->m_isPlayingMusic && m_playbackMode != PlaybackMode::Playing) {
        if (fields->m_wasPulsing) {
            for (const auto& object : m_objects->asExt<GameObject*>()) {
                if (object->m_usesAudioScale) {
                    object->resetRScaleForced();
                }
            }

            fields->m_wasPulsing = false;
        }

        return;
    }

    fields->m_wasPulsing = true;

    const auto fmod = FMODAudioEngine::get();
    auto scale = 0.0f;

    if (fmod->m_metering) {
        scale = fmod->getMeteringValue();
    } else if (fields->m_AEL) {
        fields->m_AEL->audioStep(dt);
        scale = fields->m_AEL->m_audioScale;
    }

    for (const auto& object : m_activeObjects) {
        if (object->m_usesAudioScale && !object->m_unk3F8 && !object->m_hasNoAudioScale) {
            object->m_customAudioScale
                ? object->setRScale(object->m_minAudioScale + ((scale - 0.1f) * (object->m_maxAudioScale - object->m_minAudioScale)))
                : object->setRScale(scale);
        }
    }
}

void MyLevelEditorLayer::levelSettingsUpdated() {
    LevelEditorLayer::levelSettingsUpdated();
    setupAudioEffects();
}

void MyLevelEditorLayer::addSpecial(GameObject* object) {
    LevelEditorLayer::addSpecial(object);

    if (!isRod(object->m_objectID))
        return;

    auto& ball = static_cast<RodGameObject*>(object)->m_rodBall;
    ball = static_cast<RodBallGameObject*>(createObject(
        ROD_BALL_ID, object->convertToWorldSpace({object->m_obRect.size.width * 0.5f, object->m_obRect.size.height + 10.0f}), true));
    ball->copyGroups(object);

    if (object->m_groupCount > 0) {
        for (auto i = 0; i < object->m_groupCount; i++) {
            ball->addToGroup(object->getGroupID(i));
        }
    }
}

void MyLevelEditorLayer::removeSpecial(GameObject* object) {
    LevelEditorLayer::removeSpecial(object);
    if (isRod(object->m_objectID)) {
        removeObject(static_cast<RodGameObject*>(object)->m_rodBall, true);
    }
}

void MyLevelEditorLayer::setupAudioEffects() {
    const auto fmod = FMODAudioEngine::get();
    const auto fields = m_fields.self();

    if (fields->m_AEL) {
        fields->m_AEL->removeFromParent();
        fields->m_AEL = nullptr;
    }

    if (m_level->m_songID > 0 || m_level->m_audioTrack > 19) {
        fmod->enableMetering();
    } else {
        fmod->disableMetering();
        m_objectLayer->addChild(fields->m_AEL = AudioEffectsLayer::create(LevelTools::getAudioString(m_level->m_audioTrack)));
    }
}