#include <Geode/modify/EditorUI.hpp>
#include "LevelEditorLayer.hpp"

class $modify(EditorUI) {
    void onPlayback(CCObject* sender) {
        EditorUI::onPlayback(sender);
        updateAudioEffects();
    }

    void onPlaytest(CCObject* sender) {
        EditorUI::onPlaytest(sender);
        updateAudioEffects();
    }

    void selectObjects(CCArray* objects, bool ignoreFilter) {
        if (objects) {
            for (auto i = static_cast<int>(objects->count()) - 1; i >= 0; --i) {
                if (static_cast<GameObject*>(objects->objectAtIndex(i))->m_objectID == ROD_BALL_ID) {
                    objects->removeObjectAtIndex(i);
                }
            }
        }

        EditorUI::selectObjects(objects, ignoreFilter);
    }

    bool canSelectObject(GameObject* object) {
        return object->m_objectID == ROD_BALL_ID ? false : EditorUI::canSelectObject(object);
    }

    bool shouldDeleteObject(GameObject* object) {
        return object->m_objectID == ROD_BALL_ID ? false : EditorUI::shouldDeleteObject(object);
    }

    void updateAudioEffects() {
        const auto fields = modify_cast<MyLevelEditorLayer*>(m_editorLayer)->m_fields.self();
        const auto& ael = fields->m_AEL;
        if (!ael) return;

        auto songOffset = 0.0f;
        if (m_editorLayer->m_playbackMode == PlaybackMode::Playing) {
            songOffset = m_editorLayer->m_gameState.m_levelTime;
        } else if (m_isPlayingMusic) {
            songOffset = m_playbackStartTime;
        }

        ael->resetAudioVars();
        ael->m_timeElapsed = songOffset;

        // NOTE: Pulsing using AEL will be out of sync if playback
        // isn't started from the beginning, so the
        // skipped audio vars must be removed manually
        while (ael->m_tickArray->count() >= 2) {
            if (static_cast<CCString*>(ael->m_tickArray->objectAtIndex(0))->floatValue() >= songOffset) break;
            ael->m_tickArray->removeObjectAtIndex(0, true);
            ael->m_tickArray->removeObjectAtIndex(0, true);
        }
    }
};