#pragma once

#include "RodBallGameObject.hpp"

class RodGameObject : public GameObject {
public:
    RodBallGameObject* m_rodBall = nullptr;

    static RodGameObject* create(const char* frame);
    cocos2d::CCPoint getOffsetPosition();
    void setPosition(const cocos2d::CCPoint& position) override;
    void setStartPos(cocos2d::CCPoint position) override;
    int addToGroup(int id) override;
    void removeFromGroup(int id) override;
    void selectObject(cocos2d::ccColor3B color) override;
    void setObjectColor(const cocos2d::ccColor3B& color) override;
};