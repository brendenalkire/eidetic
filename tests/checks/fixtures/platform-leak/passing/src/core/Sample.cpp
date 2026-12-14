// SPDX-License-Identifier: MIT
#include "core/Sample.h"

#include <QString>
#include <QtCore/qglobal.h>

#include <vector>

// windows.h is not included here
const char *sampleName = "windows.h";

int sampleValue()
{
    return 1'000;
}

#include "Sample.moc"
