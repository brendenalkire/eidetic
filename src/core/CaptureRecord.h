// SPDX-License-Identifier: MIT
#pragma once

#include "core/Annotation.h"
#include "core/CaptureId.h"
#include "core/CaptureMode.h"
#include "core/Origin.h"

#include <QByteArray>
#include <QDateTime>
#include <QString>
#include <QStringList>

#include <optional>

namespace eidetic::core {

// Every capture field of sidecar schema version 1 (PRD decision R04).
// CaptureRecord flows to HistoryIndex, HistoryModel, and the viewer, so it
// holds no opaque sidecar JSON: unknown top-level fields and the schema value
// live in PreservedFields (SidecarCodec.h). Unknown shapes stay in
// annotation.shapes, at their position in the drawing order.
struct CaptureRecord
{
    CaptureId id;
    QDateTime createdAt;
    QDateTime lastCapturedAt;
    int width = 0;
    int height = 0;
    // The 32 raw bytes of the SHA-256 digest. CaptureStore computes it (R01).
    QByteArray contentHash;
    Origin origin = Origin::Eidetic;
    // std::nullopt for origin clipboard (R04) and for a recovered capture.
    std::optional<CaptureMode> captureMode;
    bool recovered = false;
    QStringList tags;
    bool pinned = false;
    QString note;
    Annotation annotation;

    friend bool operator==(const CaptureRecord &lhs, const CaptureRecord &rhs) = default;
};

} // namespace eidetic::core
