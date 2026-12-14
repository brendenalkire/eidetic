// SPDX-License-Identifier: MIT
#include "core/DataRoot.h"

#include <utility>

namespace eidetic::core {

using namespace Qt::StringLiterals;

DataRoot::DataRoot(QString path, DataLocationKind kind) : m_path(std::move(path)), m_kind(kind) { }

QString DataRoot::path() const
{
    return m_path;
}

DataLocationKind DataRoot::kind() const
{
    return m_kind;
}

bool DataRoot::isPortable() const
{
    return m_kind == DataLocationKind::Portable;
}

QString DataRoot::settingsFilePath() const
{
    return m_path + u"/settings.ini"_s;
}

QString DataRoot::capturesPath() const
{
    return m_path + u"/captures"_s;
}

QString DataRoot::indexFilePath() const
{
    return m_path + u"/index/index.sqlite"_s;
}

QString DataRoot::thumbnailsPath() const
{
    return m_path + u"/cache/thumbnails"_s;
}

QString DataRoot::tempPath() const
{
    return m_path + u"/temp"_s;
}

QString DataRoot::logsPath() const
{
    return m_path + u"/logs"_s;
}

QString DataRoot::layoutVersionFilePath() const
{
    return m_path + u"/layout-version"_s;
}

} // namespace eidetic::core
