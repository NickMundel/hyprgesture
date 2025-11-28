#pragma once

enum Algorithm {
    STRICT,
    SHAPE_INDEPENDENT,
    COMBINED

};

class IGestureMatcher {
public:
    virtual ~IGestureMatcher() = default;
    virtual double match() = 0;
};
