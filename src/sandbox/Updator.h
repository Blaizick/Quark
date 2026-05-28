//
// Created by Blaizi on 25.05.2026.
//

#ifndef PROJECT17_UPDATOR_H
#define PROJECT17_UPDATOR_H

#include "core/PlaceholderUpdator.h"
#include "core/gl/GLFramebuffer.h"

using namespace Quark;

namespace QuarkSandbox {
    class Updator : public PlaceholderUpdator {
    public:
        void init() override;
        void update() override;
    };
} // Quark

#endif //PROJECT17_UPDATOR_H
