//
// Created by Blaizi on 19.05.2026.
//

#ifndef PROJECT17_PLACEHOLDERUPDATOR_H
#define PROJECT17_PLACEHOLDERUPDATOR_H

namespace Quark {
    class PlaceholderUpdator {
    public:
        virtual ~PlaceholderUpdator() = default;

        virtual void init() = 0;
        virtual void update() = 0;
    };
}

#endif //PROJECT17_PLACEHOLDERUPDATOR_H
