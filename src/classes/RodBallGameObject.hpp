#pragma once

class RodBallGameObject : public GameObject {
public:
    static RodBallGameObject* create(const char* frame);
    std::string getSaveString(GJBaseGameLayer*) override;
};