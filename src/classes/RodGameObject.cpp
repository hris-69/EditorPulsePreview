#include "RodGameObject.hpp"

RodGameObject* RodGameObject::create(const char* frame) {
    const auto ret = new (std::nothrow) RodGameObject();
    if (ret->init(frame)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

cocos2d::CCPoint RodGameObject::getOffsetPosition() {
    return m_rodBall->getParent()->convertToNodeSpace(convertToWorldSpace({m_obRect.size.width * 0.5f, m_obRect.size.height + 10.0f}));
}

void RodGameObject::setStartPos(cocos2d::CCPoint position) {
    GameObject::setStartPos(position);
    if (m_rodBall && m_rodBall->getParent()) m_rodBall->setStartPos(getOffsetPosition());
}

void RodGameObject::setPosition(const cocos2d::CCPoint& position) {
    GameObject::setPosition(position);
    if (m_rodBall && m_rodBall->getParent()) m_rodBall->setPosition(getOffsetPosition());
}

int RodGameObject::addToGroup(int id) {
    const auto ret = GameObject::addToGroup(id);
    if (m_rodBall) m_rodBall->addToGroup(id);
    return ret;
}

void RodGameObject::removeFromGroup(int id) {
    GameObject::removeFromGroup(id);
    if (m_rodBall) m_rodBall->removeFromGroup(id);
}

void RodGameObject::selectObject(cocos2d::ccColor3B color) {
    GameObject::selectObject(color);
    if (m_rodBall) m_rodBall->selectObject(color);
}

void RodGameObject::setObjectColor(const cocos2d::ccColor3B& color) {
    GameObject::setObjectColor(color);
    if (m_rodBall) {
        m_rodBall->setObjectColor(color);
        m_rodBall->setMainColorMode(getMainColorMode());
        m_rodBall->m_updateParents = true;
    }
}