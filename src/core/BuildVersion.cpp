// SPDX-License-Identifier: MIT
#include "core/BuildVersion.h"

#include <QLatin1StringView>

namespace eidetic::core {

QVersionNumber buildVersion()
{
    return QVersionNumber::fromString(QLatin1StringView(EIDETIC_PROJECT_VERSION));
}

} // namespace eidetic::core
