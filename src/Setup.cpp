#include "VitraePluginEffects/Setup.hpp"
#include "VitraePluginEffects/tasks/effectNormalMaps.hpp"

namespace VitraePluginEffects
{

void setup(Vitrae::ComponentRoot &root) {
    setupEffectNormalMaps(root);
}

} // namespace VitraePluginEffects