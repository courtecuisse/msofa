#include <core/BaseObject.h>

// Scene metadata used by full SOFA but intentionally outside microSOFA's
// mechanical subset. Keeping these objects inert lets one scene describe both.
class IgnoredSofaComponent : public BaseObject {
public:
    void setAttribute(const char*, const char*) {}
};

DECLARE_ALIAS(RequiredPlugin, IgnoredSofaComponent)
DECLARE_ALIAS(VisualStyle, IgnoredSofaComponent)
DECLARE_ALIAS(DefaultVisualManagerLoop, IgnoredSofaComponent)
