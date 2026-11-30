#include "RodBallGameObject.hpp"

RodBallGameObject* RodBallGameObject::create(const char* frame) {
    const auto ret = new (std::nothrow) RodBallGameObject();
    if (ret && ret->init(frame)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

// NOTE: getSaveString is overridden to prevent the
// ball object from being saved in the level string
std::string RodBallGameObject::getSaveString(GJBaseGameLayer*)  { return ""; }